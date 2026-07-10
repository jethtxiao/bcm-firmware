/*
 * BCM81724 P400_RED forward-gearbox bring-up for the m300 host.
 *
 * Datapath under phy_mode_reverse == 0:
 *   EPDM line side   (if_side=0): FPGA, 16 x 26.5625G NRZ
 *   EPDM system side (if_side=1): module, 8 x 53.125G PAM4
 *
 * The enabled test loop is Remote PMD on the line side.  It connects the
 * FPGA-facing receiver directly to the FPGA-facing transmitter (RX -> TX).
 */

#include "millenio_common.h"
#include "epdm.h"

#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define DEV_NAME                    "millenio"
#define FORWARD_MODE_REG_DEVAD      0x1E
#define FORWARD_MODE_REG_ADDR       0x1EB1C3
#define LINE_LANE_MASK              0xFFFFU
#define SYSTEM_LANE_MASK            0x00FFU
#define PORT_SPEED_MBPS             400000
#define LINE_REMOTE_LOOPBACK        bcmplpLpbkModeRemoteLoopback
#define DIGITAL_LOOPBACK            bcmplpLpbkModeDigitalLoopback
#define DEFAULT_MONITOR_INTERVAL_S  2U

/* Polarity values carried by the existing 81724 reference configuration. */
#define LINE_TX_POLARITY             0x8F0FU
#define LINE_RX_POLARITY             0x44FFU
#define SYSTEM_TX_POLARITY           0x00FCU
#define SYSTEM_RX_POLARITY           0x0000U

static volatile sig_atomic_t stop_requested;

static void log_message(const char *level, const char *format, ...)
{
    char stamp[32];
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);
    va_list args;

    if (tm_now != NULL) {
        (void)strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", tm_now);
    } else {
        (void)snprintf(stamp, sizeof(stamp), "time-unavailable");
    }

    printf("[%s] [81724] [%-5s] ", stamp, level);
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    putchar('\n');
    fflush(stdout);
}

static void stop_handler(int signo)
{
    (void)signo;
    stop_requested = 1;
}

static int check_result(int rv, const char *operation)
{
    if (rv != 0) {
        log_message("ERROR", "%s failed: rv=%d (0x%x)", operation, rv,
                    (unsigned int)rv);
        return rv;
    }

    log_message("OK", "%s", operation);
    return 0;
}

static void select_side(bcm_plp_access_t *phy, unsigned int side)
{
    phy->if_side = side;
    phy->lane_map = (side == BCM_LINE_SIDE) ? LINE_LANE_MASK :
                                                 SYSTEM_LANE_MASK;
    phy->flags = 0;
}

static int raw_forward_mode_get(bcm_plp_access_t *phy, unsigned int *value)
{
    select_side(phy, BCM_LINE_SIDE);
    phy->lane_map = 1;
    return bcm_plp_reg_value_get(DEV_NAME, *phy, FORWARD_MODE_REG_DEVAD,
                                 FORWARD_MODE_REG_ADDR, value);
}

static int verify_forward_mode(bcm_plp_access_t *phy, const char *stage)
{
    unsigned int value = 0xFFFFFFFFU;
    int rv = raw_forward_mode_get(phy, &value);

    if (rv != 0) {
        return check_result(rv, "raw read of 0x1EB1C3");
    }

    log_message("INFO", "%s: raw 0x1E.B1C3=0x%04x (%s)", stage,
                value & 0xFFFFU, value == 0 ? "forward" : "REVERSE");
    if (value != 0) {
        log_message("ERROR",
                    "refusing side-targeted calls: phy_mode_reverse is nonzero");
        return -1;
    }

    return 0;
}

static int configure_mode(bcm_plp_access_t *phy)
{
    bcm_plp_millenio_device_aux_modes_t aux;
    int rv;

    memset(&aux, 0, sizeof(aux));

    /* The system call writes the 8x50G scratch configuration and must be first. */
    select_side(phy, BCM_SYSTEM_SIDE);
    aux.lane_data_rate = bcmpLplaneDataRate_53P125G;
    aux.modulation_mode = bcmplpModulationPAM4;
    aux.fec_mode_sel = bcmplpNoFEC;
    log_message("INFO",
                "mode set: system/module side mask=0x%02x, 8x53.125G PAM4",
                phy->lane_map);
    rv = bcm_plp_mode_config_set(DEV_NAME, *phy, PORT_SPEED_MBPS,
                                 bcm_pm_InterfaceCR, bcm_pm_RefClk156Mhz, 0,
                                 &aux);
    if (check_result(rv, "system-side 8x50G mode_config_set") != 0) {
        return rv;
    }

    /* This second call consumes the scratch values and selects LUT row 109. */
    select_side(phy, BCM_LINE_SIDE);
    aux.lane_data_rate = bcmpLplaneDataRate_26P5625G;
    aux.modulation_mode = bcmplpModulationNRZ;
    aux.fec_mode_sel = bcmplpNoFEC;
    log_message("INFO",
                "mode set: line/FPGA side mask=0x%04x, 16x26.5625G NRZ",
                phy->lane_map);
    rv = bcm_plp_mode_config_set(DEV_NAME, *phy, PORT_SPEED_MBPS,
                                 bcm_pm_InterfaceAUI_C2C,
                                 bcm_pm_RefClk156Mhz, 0, &aux);
    if (check_result(rv, "line-side 16x25G mode_config_set") != 0) {
        return rv;
    }

    return verify_forward_mode(phy, "after mode configuration");
}

static int verify_one_side_mode(bcm_plp_access_t *phy, unsigned int side,
                                int expected_rate, int expected_modulation)
{
    bcm_plp_millenio_device_aux_modes_t aux;
    int speed = 0;
    int if_type = 0;
    int ref_clk = 0;
    int if_mode = 0;
    int rv;

    memset(&aux, 0, sizeof(aux));
    select_side(phy, side);
    rv = bcm_plp_mode_config_get(DEV_NAME, *phy, &speed, &if_type, &ref_clk,
                                 &if_mode, &aux);
    if (rv != 0) {
        return check_result(rv, side == BCM_LINE_SIDE ?
                            "line-side mode_config_get" :
                            "system-side mode_config_get");
    }

    log_message("INFO",
                "mode get side=%s mask=0x%x speed=%d rate=%d modulation=%d "
                "fec=%d if_type=%d ref_clk=%d if_mode=%d",
                side == BCM_LINE_SIDE ? "line/FPGA" : "system/module",
                phy->lane_map, speed, aux.lane_data_rate,
                aux.modulation_mode, aux.fec_mode_sel, if_type, ref_clk,
                if_mode);

    if (speed != PORT_SPEED_MBPS || aux.lane_data_rate != expected_rate ||
        aux.modulation_mode != expected_modulation ||
        aux.fec_mode_sel != bcmplpNoFEC) {
        log_message("ERROR", "mode readback mismatch on side=%u", side);
        return -1;
    }

    return 0;
}

static int configure_polarity(bcm_plp_access_t *phy)
{
    unsigned int tx_readback = 0;
    unsigned int rx_readback = 0;
    int rv;

    select_side(phy, BCM_LINE_SIDE);
    rv = bcm_plp_polarity_set(DEV_NAME, *phy, LINE_TX_POLARITY,
                              LINE_RX_POLARITY);
    if (check_result(rv, "line-side polarity_set") != 0) {
        return rv;
    }
    rv = bcm_plp_polarity_get(DEV_NAME, *phy, &tx_readback, &rx_readback);
    if (rv != 0 || tx_readback != LINE_TX_POLARITY ||
        rx_readback != LINE_RX_POLARITY) {
        log_message("ERROR",
                    "line polarity readback rv=%d tx=0x%x rx=0x%x expected "
                    "tx=0x%x rx=0x%x", rv, tx_readback, rx_readback,
                    LINE_TX_POLARITY, LINE_RX_POLARITY);
        return rv != 0 ? rv : -1;
    }

    select_side(phy, BCM_SYSTEM_SIDE);
    rv = bcm_plp_polarity_set(DEV_NAME, *phy, SYSTEM_TX_POLARITY,
                              SYSTEM_RX_POLARITY);
    if (check_result(rv, "system-side polarity_set") != 0) {
        return rv;
    }
    rv = bcm_plp_polarity_get(DEV_NAME, *phy, &tx_readback, &rx_readback);
    if (rv != 0 || tx_readback != SYSTEM_TX_POLARITY ||
        rx_readback != SYSTEM_RX_POLARITY) {
        log_message("ERROR",
                    "system polarity readback rv=%d tx=0x%x rx=0x%x expected "
                    "tx=0x%x rx=0x%x", rv, tx_readback, rx_readback,
                    SYSTEM_TX_POLARITY, SYSTEM_RX_POLARITY);
        return rv != 0 ? rv : -1;
    }

    log_message("OK", "polarity readback matches both sides");
    return 0;
}

static int clear_all_loopbacks(bcm_plp_access_t *phy)
{
    unsigned int side;
    unsigned int mode;
    int rv;

    for (side = BCM_LINE_SIDE; side <= BCM_SYSTEM_SIDE; ++side) {
        select_side(phy, side);
        for (mode = DIGITAL_LOOPBACK; mode <= LINE_REMOTE_LOOPBACK; ++mode) {
            rv = bcm_plp_loopback_set(DEV_NAME, *phy, mode, 0);
            if (rv != 0) {
                log_message("ERROR",
                            "loopback clear failed side=%u mode=%u rv=%d",
                            side, mode, rv);
                return rv;
            }
        }
    }

    log_message("OK", "cleared Digital and Remote PMD loopbacks on both sides");
    return 0;
}

static int audit_loopbacks(bcm_plp_access_t *phy, int require_line_remote)
{
    unsigned int side;
    unsigned int mode;
    unsigned int lane;
    unsigned int lane_count;
    unsigned int enabled;
    unsigned int enabled_mask;
    unsigned int expected_mask;
    int rv;

    for (side = BCM_LINE_SIDE; side <= BCM_SYSTEM_SIDE; ++side) {
        select_side(phy, side);
        lane_count = side == BCM_LINE_SIDE ? 16U : 8U;
        for (mode = DIGITAL_LOOPBACK; mode <= LINE_REMOTE_LOOPBACK; ++mode) {
            enabled_mask = 0;
            for (lane = 0; lane < lane_count; ++lane) {
                phy->lane_map = 1U << lane;
                enabled = 0xFFFFFFFFU;
                rv = bcm_plp_loopback_get(DEV_NAME, *phy, mode, &enabled);
                if (rv != 0) {
                    log_message("ERROR",
                                "loopback get failed side=%u mode=%u lane=%u "
                                "rv=%d", side, mode, lane, rv);
                    return rv;
                }
                if (enabled != 0) {
                    enabled_mask |= 1U << lane;
                }
            }
            expected_mask = (require_line_remote && side == BCM_LINE_SIDE &&
                             mode == LINE_REMOTE_LOOPBACK) ? LINE_LANE_MASK : 0;
            log_message("INFO", "loopback side=%s mode=%s enabled_mask=0x%04x",
                        side == BCM_LINE_SIDE ? "line/FPGA" : "system/module",
                        mode == DIGITAL_LOOPBACK ? "Digital/G" : "Remote/R",
                        enabled_mask);
            if (enabled_mask != expected_mask) {
                log_message("ERROR",
                            "unexpected loopback readback: got=0x%x expected=0x%x",
                            enabled_mask, expected_mask);
                return -1;
            }
        }
    }

    return 0;
}

static int enable_direct_line_loopback(bcm_plp_access_t *phy)
{
    int rv;

    rv = clear_all_loopbacks(phy);
    if (rv != 0) {
        return rv;
    }

    select_side(phy, BCM_LINE_SIDE);
    rv = bcm_plp_loopback_set(DEV_NAME, *phy, LINE_REMOTE_LOOPBACK, 1);
    if (check_result(rv,
                     "line/FPGA-side Remote PMD loopback enable (RX->TX)") != 0) {
        return rv;
    }

    /* A dark module may otherwise cross-squelch the FPGA-facing transmitter. */
    rv = bcm_plp_tx_lane_control_set(DEV_NAME, *phy, bcmpmTxSquelchOff);
    if (check_result(rv, "line/FPGA-side TX squelch override off") != 0) {
        return rv;
    }

    return audit_loopbacks(phy, 1);
}

static int read_line_pmd_lock_mask(bcm_plp_access_t *phy,
                                   unsigned int *lock_mask)
{
    unsigned int lane;
    unsigned int locked;
    int rv;

    *lock_mask = 0;
    select_side(phy, BCM_LINE_SIDE);
    for (lane = 0; lane < 16; ++lane) {
        phy->lane_map = 1U << lane;
        locked = 0;
        rv = bcm_plp_rx_pmd_lock_get(DEV_NAME, *phy, &locked);
        if (rv != 0) {
            log_message("ERROR", "rx_pmd_lock_get lane=%u failed rv=%d",
                        lane, rv);
            return rv;
        }
        if (locked != 0) {
            *lock_mask |= 1U << lane;
        }
    }

    return 0;
}

static int running_status_dump(bcm_plp_access_t *phy, unsigned int sequence)
{
    unsigned int reverse_reg = 0xFFFFFFFFU;
    unsigned int link = 0;
    unsigned int lock_mask = 0;
    unsigned int loop_enabled = 0;
    bcm_pm_phy_tx_lane_control_t tx_control = bcmpmTxSquelchOff;
    int rv;

    rv = raw_forward_mode_get(phy, &reverse_reg);
    if (rv != 0) {
        return rv;
    }

    select_side(phy, BCM_LINE_SIDE);
    rv = bcm_plp_link_status_get(DEV_NAME, *phy, &link);
    if (rv != 0) {
        return rv;
    }
    rv = read_line_pmd_lock_mask(phy, &lock_mask);
    if (rv != 0) {
        return rv;
    }

    select_side(phy, BCM_LINE_SIDE);
    rv = bcm_plp_loopback_get(DEV_NAME, *phy, LINE_REMOTE_LOOPBACK,
                              &loop_enabled);
    if (rv != 0) {
        return rv;
    }
    rv = bcm_plp_tx_lane_control_get(DEV_NAME, *phy, &tx_control);
    if (rv != 0) {
        return rv;
    }

    log_message((reverse_reg == 0 && loop_enabled == 1 &&
                 lock_mask == LINE_LANE_MASK) ? "RUN" : "WARN",
                "dump=%u reverse_reg=0x%04x line_link=%u "
                "line_pmd_lock=0x%04x direct_rloop=%u tx_control=%d",
                sequence, reverse_reg & 0xFFFFU, link,
                lock_mask & LINE_LANE_MASK, loop_enabled, (int)tx_control);

    if (reverse_reg != 0 || loop_enabled != 1) {
        log_message("ERROR", "forward-mode or loopback state changed at runtime");
        return -1;
    }

    return 0;
}

int main(int argc, char **argv)
{
    bcm_plp_access_t phy;
    bcm_plp_firmware_load_type_t firmware_load_type;
    bcm_plp_millenio_fw_init_params_t fw_init_params;
    unsigned int fw_version = 0;
    unsigned int fw_crc = 0;
    unsigned int rev_id = 0;
    unsigned int interval_s = DEFAULT_MONITOR_INTERVAL_S;
    unsigned int sequence = 0;
    int platform_context = 5;
    int rv;

    if (argc > 1) {
        interval_s = (unsigned int)strtoul(argv[1], NULL, 0);
        if (interval_s == 0) {
            interval_s = DEFAULT_MONITOR_INTERVAL_S;
        }
    }

    memset(&phy, 0, sizeof(phy));
    memset(&firmware_load_type, 0, sizeof(firmware_load_type));
    memset(&fw_init_params, 0, sizeof(fw_init_params));
    phy.platform_ctxt = &platform_context;
    phy.phy_addr = PHY_ID;

    (void)signal(SIGINT, stop_handler);
    (void)signal(SIGTERM, stop_handler);

    log_message("INFO",
                "starting: forward gearbox 16x25G FPGA -> 8x50G module; "
                "direct loopback on 16x25G side; monitor interval=%us",
                interval_s);

    rv = device_init_open();
    if (rv != 0) {
        log_message("ERROR",
                    "MDIO platform open failed rv=%d; install the m300 MDIO "
                    "backend in millenio_common.c", rv);
        return EXIT_FAILURE;
    }

    firmware_load_type.firmware_load_method = bcmpmFirmwareLoadMethodInternal;
    firmware_load_type.force_load_method = bcmpmFirmwareLoadForce;
    fw_init_params.avs_enable = 0;
    fw_init_params.phy_mode_reverse = 0;
    firmware_load_type.fw_init_params = &fw_init_params;

    rv = bcm_plp_init_fw_bcast(DEV_NAME, phy, mdio_read, mdio_write,
                               &firmware_load_type,
                               bcmpmFirmwareBroadcastNone);
    if (check_result(rv, "firmware load + init with phy_mode_reverse=0") != 0) {
        goto fail;
    }

    rv = bcm_plp_rev_id(DEV_NAME, phy, &rev_id);
    if (check_result(rv, "revision ID read") != 0) {
        goto fail;
    }
    rv = bcm_plp_firmware_info_get(DEV_NAME, phy, &fw_version, &fw_crc);
    if (check_result(rv, "firmware info read") != 0) {
        goto fail;
    }
    log_message("INFO", "revision=0x%x firmware=0x%x crc=0x%x",
                rev_id, fw_version, fw_crc);

    rv = verify_forward_mode(&phy, "after firmware init");
    if (rv != 0) {
        goto fail;
    }
    rv = configure_mode(&phy);
    if (rv != 0) {
        goto fail;
    }
    rv = verify_one_side_mode(&phy, BCM_SYSTEM_SIDE,
                              bcmpLplaneDataRate_53P125G,
                              bcmplpModulationPAM4);
    if (rv != 0) {
        goto fail;
    }
    rv = verify_one_side_mode(&phy, BCM_LINE_SIDE,
                              bcmpLplaneDataRate_26P5625G,
                              bcmplpModulationNRZ);
    if (rv != 0) {
        goto fail;
    }
    rv = configure_polarity(&phy);
    if (rv != 0) {
        goto fail;
    }
    rv = enable_direct_line_loopback(&phy);
    if (rv != 0) {
        goto fail;
    }

    select_side(&phy, BCM_LINE_SIDE);
    phy.flags = BCM_PLP_INTERNAL_DUMP | BCM_PLP_INTERNAL_DUMP_L1;
    rv = bcm_plp_phy_status_dump(DEV_NAME, phy);
    if (rv != 0) {
        log_message("WARN", "initial detailed PHY dump failed rv=%d", rv);
    }

    log_message("RUN", "configuration complete; entering runtime monitor");
    while (!stop_requested) {
        rv = running_status_dump(&phy, sequence++);
        if (rv != 0) {
            log_message("ERROR", "runtime status dump failed rv=%d", rv);
            goto fail;
        }
        sleep(interval_s);
    }

    log_message("INFO", "stop requested; leaving PHY configured");
    (void)device_close();
    return EXIT_SUCCESS;

fail:
    log_message("ERROR", "bring-up aborted; last rv=%d", rv);
    (void)device_close();
    return EXIT_FAILURE;
}
