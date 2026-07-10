/*
 * BCM81724 P400_RED forward-gearbox bring-up for the m300 host.
 *
 * Datapath under phy_mode_reverse == 0:
 *   EPDM line side   (if_side=0): FPGA, 16 x 26.5625G NRZ
 *   EPDM system side (if_side=1): module, 8 x 53.125G PAM4
 *
 * Staged test flow:
 *   1: Remote PMD on the 16-lane FPGA side (direct RX -> TX electrical test)
 *   2: Digital PMD on the 8-lane module side (deep loop through the gearbox)
 *   3: No loopback (two identical boards/modules connected for interflow)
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
#define APP_VERSION                 "2.0.0"
#ifndef APP_GIT_VERSION
#define APP_GIT_VERSION             "unknown"
#endif
#define FORWARD_MODE_REG_DEVAD      0x1E
#define FORWARD_MODE_REG_ADDR       0x1EB1C3
#define LINE_LANE_MASK              0xFFFFU
#define SYSTEM_LANE_MASK            0x00FFU
#define PORT_SPEED_MBPS             400000
#define LINE_REMOTE_LOOPBACK        bcmplpLpbkModeRemoteLoopback
#define DIGITAL_LOOPBACK            bcmplpLpbkModeDigitalLoopback
#define DEFAULT_MONITOR_INTERVAL_S  2U
#define DEFAULT_STAGE               1U
#define STAGE_FPGA_DIRECT_LOOP       1U
#define STAGE_GEARBOX_DEEP_LOOP      2U
#define STAGE_TWO_BOARD_INTERFLOW    3U
#define LOCK_GRACE_POLLS             10U
#define PERIODIC_FULL_AUDIT_POLLS    30U

/* Polarity values carried by the existing 81724 reference configuration. */
#define LINE_TX_POLARITY             0x8F0FU
#define LINE_RX_POLARITY             0x44FFU
#define SYSTEM_TX_POLARITY           0x00FCU
#define SYSTEM_RX_POLARITY           0x0000U

static volatile sig_atomic_t stop_requested;
static const char *board_label = "local";

static const char *stage_name(unsigned int stage)
{
    switch (stage) {
    case STAGE_FPGA_DIRECT_LOOP:
        return "stage1-fpga-direct-rloop";
    case STAGE_GEARBOX_DEEP_LOOP:
        return "stage2-gearbox-deep-gloop";
    case STAGE_TWO_BOARD_INTERFLOW:
        return "stage3-two-board-interflow";
    default:
        return "invalid-stage";
    }
}

static void print_usage(const char *program)
{
    fprintf(stderr,
            "Usage: %s [stage] [monitor_interval_seconds] [board_label]\n"
            "  stage 1: 16x26.5625G FPGA-side Remote PMD direct loop\n"
            "  stage 2: 8x53.125G PAM4-side Digital PMD deep gearbox loop\n"
            "  stage 3: no loopback; two-board/module interflow\n",
            program);
}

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

    printf("[%s] [81724:%s] [%-5s] ", stamp, board_label, level);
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
    log_message("INFO", "line/FPGA polarity tx=0x%04x rx=0x%04x",
                tx_readback, rx_readback);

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
    log_message("INFO", "system/module polarity tx=0x%02x rx=0x%02x",
                tx_readback, rx_readback);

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

static unsigned int expected_loopback_mask(unsigned int stage,
                                           unsigned int side,
                                           unsigned int mode)
{
    if (stage == STAGE_FPGA_DIRECT_LOOP && side == BCM_LINE_SIDE &&
        mode == LINE_REMOTE_LOOPBACK) {
        return LINE_LANE_MASK;
    }
    if (stage == STAGE_GEARBOX_DEEP_LOOP && side == BCM_SYSTEM_SIDE &&
        mode == DIGITAL_LOOPBACK) {
        return SYSTEM_LANE_MASK;
    }
    return 0;
}

static int audit_loopbacks(bcm_plp_access_t *phy, unsigned int stage)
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
            expected_mask = expected_loopback_mask(stage, side, mode);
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

static int configure_test_stage(bcm_plp_access_t *phy, unsigned int stage)
{
    int rv;

    rv = clear_all_loopbacks(phy);
    if (rv != 0) {
        return rv;
    }

    switch (stage) {
    case STAGE_FPGA_DIRECT_LOOP:
        select_side(phy, BCM_LINE_SIDE);
        rv = bcm_plp_loopback_set(DEV_NAME, *phy, LINE_REMOTE_LOOPBACK, 1);
        if (check_result(rv,
                "stage 1: line/FPGA Remote PMD loop enable (RX->TX)") != 0) {
            return rv;
        }

        /* A dark module may cross-squelch the FPGA-facing transmitter. */
        rv = bcm_plp_tx_lane_control_set(DEV_NAME, *phy, bcmpmTxSquelchOff);
        if (check_result(rv,
                "stage 1: line/FPGA TX squelch override off") != 0) {
            return rv;
        }
        log_message("TEST",
                    "stage 1 path: FPGA TX -> 81724 16-lane RX -> Remote PMD "
                    "loop -> 81724 16-lane TX -> FPGA RX");
        break;

    case STAGE_GEARBOX_DEEP_LOOP:
        select_side(phy, BCM_SYSTEM_SIDE);
        rv = bcm_plp_loopback_set(DEV_NAME, *phy, DIGITAL_LOOPBACK, 1);
        if (check_result(rv,
                "stage 2: system/module Digital PMD loop enable (TX->RX)") != 0) {
            return rv;
        }
        log_message("TEST",
                    "stage 2 path: FPGA 16xNRZ TX -> forward gearbox -> "
                    "8xPAM4 TX -> Digital PMD loop -> 8xPAM4 RX -> reverse "
                    "gearbox -> FPGA 16xNRZ RX");
        log_message("ACTION",
                    "stage 2 authenticity check: pull the QSFP-DD/cable for "
                    "30 seconds; FPGA locks must survive the internal G-loop");
        log_message("HINT",
                    "idle-only FPGA lanes are bit-identical and may show a "
                    "valid two-level PAM4 eye; enable pkt_gen before judging "
                    "PAM4 level occupancy");
        break;

    case STAGE_TWO_BOARD_INTERFLOW:
        log_message("TEST",
                    "stage 3 path: all loops off; local FPGA -> local 81724 -> "
                    "module/cable -> remote identical board, and return traffic");
        break;

    default:
        log_message("ERROR", "invalid stage %u", stage);
        return -1;
    }

    rv = audit_loopbacks(phy, stage);
    if (rv == 0) {
        log_message("ACTION",
                    "pulse FPGA gt_reset_all now: every loopback change "
                    "requires a fresh GT reset before lock/packet testing");
    }
    return rv;
}

static int read_pmd_lock_mask(bcm_plp_access_t *phy, unsigned int side,
                              unsigned int *lock_mask)
{
    unsigned int lane;
    unsigned int lane_count = side == BCM_LINE_SIDE ? 16U : 8U;
    unsigned int locked;
    int rv;

    *lock_mask = 0;
    select_side(phy, side);
    for (lane = 0; lane < lane_count; ++lane) {
        phy->lane_map = 1U << lane;
        locked = 0;
        rv = bcm_plp_rx_pmd_lock_get(DEV_NAME, *phy, &locked);
        if (rv != 0) {
            log_message("ERROR",
                        "rx_pmd_lock_get side=%s lane=%u failed rv=%d",
                        side == BCM_LINE_SIDE ? "line/FPGA" : "system/module",
                        lane, rv);
            return rv;
        }
        if (locked != 0) {
            *lock_mask |= 1U << lane;
        }
    }

    return 0;
}

static int read_loopback_first_lanes(bcm_plp_access_t *phy,
                                     unsigned int *line_g,
                                     unsigned int *line_r,
                                     unsigned int *system_g,
                                     unsigned int *system_r)
{
    int rv;

    select_side(phy, BCM_LINE_SIDE);
    rv = bcm_plp_loopback_get(DEV_NAME, *phy, DIGITAL_LOOPBACK, line_g);
    if (rv != 0) {
        return rv;
    }
    rv = bcm_plp_loopback_get(DEV_NAME, *phy, LINE_REMOTE_LOOPBACK, line_r);
    if (rv != 0) {
        return rv;
    }

    select_side(phy, BCM_SYSTEM_SIDE);
    rv = bcm_plp_loopback_get(DEV_NAME, *phy, DIGITAL_LOOPBACK, system_g);
    if (rv != 0) {
        return rv;
    }
    return bcm_plp_loopback_get(DEV_NAME, *phy, LINE_REMOTE_LOOPBACK,
                                system_r);
}

static int loopback_first_lanes_match(unsigned int stage,
                                      unsigned int line_g,
                                      unsigned int line_r,
                                      unsigned int system_g,
                                      unsigned int system_r)
{
    return line_g == 0 &&
           line_r == (stage == STAGE_FPGA_DIRECT_LOOP ? 1U : 0U) &&
           system_g == (stage == STAGE_GEARBOX_DEEP_LOOP ? 1U : 0U) &&
           system_r == 0;
}

static int stage_locks_ready(unsigned int stage, unsigned int line_lock,
                             unsigned int system_lock)
{
    if (line_lock != LINE_LANE_MASK) {
        return 0;
    }
    if (stage == STAGE_FPGA_DIRECT_LOOP) {
        return 1;
    }
    return system_lock == SYSTEM_LANE_MASK;
}

static void diagnostic_side_snapshot(bcm_plp_access_t *phy, unsigned int side,
                                     unsigned int stage)
{
    bcm_plp_millenio_device_aux_modes_t aux;
    unsigned int lane;
    unsigned int lane_count = side == BCM_LINE_SIDE ? 16U : 8U;
    unsigned int link = 0;
    unsigned int tx_pol = 0;
    unsigned int rx_pol = 0;
    unsigned int lock = 0;
    unsigned int lock_mask = 0;
    unsigned int expected_mask;
    unsigned int missing_mask;
    bcm_pm_phy_tx_lane_control_t tx_control;
    bcm_pm_phy_rx_lane_control_t rx_control;
    int speed = 0;
    int if_type = 0;
    int ref_clk = 0;
    int if_mode = 0;
    int rv;

    memset(&aux, 0, sizeof(aux));
    select_side(phy, side);
    rv = bcm_plp_mode_config_get(DEV_NAME, *phy, &speed, &if_type, &ref_clk,
                                 &if_mode, &aux);
    log_message(rv == 0 ? "DIAG" : "ERROR",
                "side=%s mode rv=%d speed=%d rate=%d modulation=%d fec=%d "
                "if_type=%d ref_clk=%d if_mode=%d",
                side == BCM_LINE_SIDE ? "line/FPGA" : "system/module", rv,
                speed, aux.lane_data_rate, aux.modulation_mode,
                aux.fec_mode_sel, if_type, ref_clk, if_mode);

    select_side(phy, side);
    rv = bcm_plp_polarity_get(DEV_NAME, *phy, &tx_pol, &rx_pol);
    log_message(rv == 0 ? "DIAG" : "ERROR",
                "side=%s polarity rv=%d tx=0x%04x rx=0x%04x",
                side == BCM_LINE_SIDE ? "line/FPGA" : "system/module", rv,
                tx_pol, rx_pol);

    rv = bcm_plp_link_status_get(DEV_NAME, *phy, &link);
    log_message(rv == 0 ? "DIAG" : "ERROR",
                "side=%s aggregate_link rv=%d link=%u",
                side == BCM_LINE_SIDE ? "line/FPGA" : "system/module",
                rv, link);

    for (lane = 0; lane < lane_count; ++lane) {
        select_side(phy, side);
        phy->lane_map = 1U << lane;
        lock = 0;
        tx_control = bcmpmTxTrafficEnable;
        rx_control = bcmpmRxSquelchOff;
        rv = bcm_plp_rx_pmd_lock_get(DEV_NAME, *phy, &lock);
        if (rv == 0) {
            rv = bcm_plp_tx_lane_control_get(DEV_NAME, *phy, &tx_control);
        }
        if (rv == 0) {
            rv = bcm_plp_rx_lane_control_get(DEV_NAME, *phy, &rx_control);
        }
        if (lock != 0) {
            lock_mask |= 1U << lane;
        }
        log_message(rv == 0 ? "DIAG" : "ERROR",
                    "side=%s lane=%02u mask=0x%04x rv=%d pmd_lock=%u "
                    "tx_control=%d rx_control=%d",
                    side == BCM_LINE_SIDE ? "line/FPGA" : "system/module",
                    lane, phy->lane_map, rv, lock, (int)tx_control,
                    (int)rx_control);
    }

    expected_mask = side == BCM_LINE_SIDE ? LINE_LANE_MASK :
                    (stage == STAGE_FPGA_DIRECT_LOOP ? 0 : SYSTEM_LANE_MASK);
    missing_mask = expected_mask & ~lock_mask;
    if (side == BCM_LINE_SIDE && missing_mask != 0) {
        log_message("HINT",
                    "line/FPGA missing_pmd_lock=0x%04x: check FPGA TX/reset, "
                    "refclk, and per-lane P/N; isolate with one-hot PRBS31",
                    missing_mask);
    } else if (side == BCM_LINE_SIDE) {
        log_message("HINT",
                    "81724 CDR locks all FPGA TX lanes; if FPGA packets still "
                    "fail, verify gt_reset_all was pulsed and inspect FPGA "
                    "block_lock/am_lock/deskew and TX packet counters");
        log_message("HINT",
                    "FPGA block_lock=1 with am_lock=0 on a lane is the "
                    "signature of inversion: toggle that lane's FPGA "
                    "RXPOLARITY and retest");
    } else if (stage == STAGE_FPGA_DIRECT_LOOP) {
        log_message("HINT",
                    "system/module PMD lock is not required in stage 1; the "
                    "direct 16-lane R-loop bypasses this side");
    } else if (missing_mask != 0) {
        log_message("HINT",
                    "system/module missing_pmd_lock=0x%02x: stage=%u; check "
                    "%s and use one-hot PAM4 PRBS only after saving packet logs",
                    missing_mask, stage,
                    stage == STAGE_GEARBOX_DEEP_LOOP ?
                    "8-lane G-loop/LOS state" :
                    "module, cable, and remote-board TX");
    }
}

static void detailed_diagnostic_dump(bcm_plp_access_t *phy, unsigned int stage,
                                     const char *reason)
{
    unsigned int reverse_reg = 0xFFFFFFFFU;
    int rv;

    log_message("DIAG", "BEGIN detailed dump: stage=%u (%s), reason=%s",
                stage, stage_name(stage), reason);
    rv = raw_forward_mode_get(phy, &reverse_reg);
    log_message(rv == 0 ? "DIAG" : "ERROR",
                "orientation raw_read_rv=%d reg_0x1E.B1C3=0x%04x",
                rv, reverse_reg & 0xFFFFU);

    diagnostic_side_snapshot(phy, BCM_LINE_SIDE, stage);
    diagnostic_side_snapshot(phy, BCM_SYSTEM_SIDE, stage);
    (void)audit_loopbacks(phy, stage);

    select_side(phy, BCM_LINE_SIDE);
    phy->flags = BCM_PLP_INTERNAL_DUMP | BCM_PLP_INTERNAL_DUMP_L1 |
                 BCM_PLP_INTERNAL_DUMP_L2 | BCM_PLP_INTERNAL_DUMP_L3;
    rv = bcm_plp_phy_status_dump(DEV_NAME, *phy);
    log_message(rv == 0 ? "DIAG" : "ERROR",
                "line/FPGA detailed PHY dump rv=%d", rv);

    select_side(phy, BCM_SYSTEM_SIDE);
    phy->flags = BCM_PLP_INTERNAL_DUMP | BCM_PLP_INTERNAL_DUMP_L1 |
                 BCM_PLP_INTERNAL_DUMP_L2 | BCM_PLP_INTERNAL_DUMP_L3;
    rv = bcm_plp_phy_status_dump(DEV_NAME, *phy);
    log_message(rv == 0 ? "DIAG" : "ERROR",
                "system/module detailed PHY dump rv=%d", rv);
    log_message("DIAG", "END detailed dump");
}

static int running_status_dump(bcm_plp_access_t *phy, unsigned int stage,
                               unsigned int sequence, int *locks_ready)
{
    unsigned int reverse_reg = 0xFFFFFFFFU;
    unsigned int line_link = 0;
    unsigned int system_link = 0;
    unsigned int line_lock = 0;
    unsigned int system_lock = 0;
    unsigned int line_g = 0;
    unsigned int line_r = 0;
    unsigned int system_g = 0;
    unsigned int system_r = 0;
    bcm_pm_phy_tx_lane_control_t line_tx_control = bcmpmTxTrafficEnable;
    bcm_pm_phy_tx_lane_control_t system_tx_control = bcmpmTxTrafficEnable;
    int loops_match;
    int rv;

    rv = raw_forward_mode_get(phy, &reverse_reg);
    if (rv != 0) {
        return rv;
    }

    select_side(phy, BCM_LINE_SIDE);
    rv = bcm_plp_link_status_get(DEV_NAME, *phy, &line_link);
    if (rv != 0) {
        return rv;
    }
    select_side(phy, BCM_SYSTEM_SIDE);
    rv = bcm_plp_link_status_get(DEV_NAME, *phy, &system_link);
    if (rv != 0) {
        return rv;
    }
    rv = read_pmd_lock_mask(phy, BCM_LINE_SIDE, &line_lock);
    if (rv != 0) {
        return rv;
    }
    rv = read_pmd_lock_mask(phy, BCM_SYSTEM_SIDE, &system_lock);
    if (rv != 0) {
        return rv;
    }
    rv = read_loopback_first_lanes(phy, &line_g, &line_r,
                                   &system_g, &system_r);
    if (rv != 0) {
        return rv;
    }
    select_side(phy, BCM_LINE_SIDE);
    phy->lane_map = 1;
    rv = bcm_plp_tx_lane_control_get(DEV_NAME, *phy, &line_tx_control);
    if (rv != 0) {
        return rv;
    }
    select_side(phy, BCM_SYSTEM_SIDE);
    phy->lane_map = 1;
    rv = bcm_plp_tx_lane_control_get(DEV_NAME, *phy, &system_tx_control);
    if (rv != 0) {
        return rv;
    }

    loops_match = loopback_first_lanes_match(stage, line_g, line_r,
                                             system_g, system_r);
    *locks_ready = stage_locks_ready(stage, line_lock, system_lock);
    log_message((reverse_reg == 0 && loops_match && *locks_ready) ?
                "RUN" : "WARN",
                "stage=%u dump=%u reverse_reg=0x%04x "
                "line_link=%u line_pmd_lock=0x%04x "
                "system_link=%u system_pmd_lock=0x%02x "
                "loops={line_g:%u,line_r:%u,system_g:%u,system_r:%u} "
                "tx_ctrl={line:%d,system:%d} locks_ready=%d",
                stage, sequence, reverse_reg & 0xFFFFU,
                line_link, line_lock & LINE_LANE_MASK,
                system_link, system_lock & SYSTEM_LANE_MASK,
                line_g, line_r, system_g, system_r,
                (int)line_tx_control, (int)system_tx_control, *locks_ready);

    if (reverse_reg != 0 || !loops_match) {
        log_message("ERROR",
                    "orientation or stage loopback invariant changed at runtime");
        return -1;
    }

    return 0;
}

int main(int argc, char **argv)
{
    bcm_plp_access_t phy;
    bcm_plp_firmware_load_type_t firmware_load_type;
    bcm_plp_millenio_fw_init_params_t fw_init_params;
    char chip_name[64];
    char *end = NULL;
    unsigned int fw_version = 0;
    unsigned int fw_crc = 0;
    unsigned int rev_id = 0;
    unsigned int stage = DEFAULT_STAGE;
    unsigned int interval_s = DEFAULT_MONITOR_INTERVAL_S;
    unsigned int sequence = 0;
    unsigned short driver_major = 0;
    unsigned short driver_minor = 0;
    int locks_ready = 0;
    int ever_ready = 0;
    int unlock_diagnostic_done = 0;
    int phy_initialized = 0;
    int failure_dump_done = 0;
    int platform_context = 5;
    int rv;

    if (argc > 1) {
        stage = (unsigned int)strtoul(argv[1], &end, 0);
        if (end == argv[1] || *end != '\0' ||
            stage < STAGE_FPGA_DIRECT_LOOP ||
            stage > STAGE_TWO_BOARD_INTERFLOW) {
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }
    if (argc > 2) {
        interval_s = (unsigned int)strtoul(argv[2], &end, 0);
        if (end == argv[2] || *end != '\0' || interval_s == 0) {
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }
    if (argc > 3) {
        board_label = argv[3];
    }
    if (argc > 4) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    memset(&phy, 0, sizeof(phy));
    memset(&firmware_load_type, 0, sizeof(firmware_load_type));
    memset(&fw_init_params, 0, sizeof(fw_init_params));
    memset(chip_name, 0, sizeof(chip_name));
    phy.platform_ctxt = &platform_context;
    phy.phy_addr = PHY_ID;

    (void)signal(SIGINT, stop_handler);
    (void)signal(SIGTERM, stop_handler);

    log_message("INFO",
                "application_version=%s source_git=%s build=%s_%s",
                APP_VERSION, APP_GIT_VERSION, __DATE__, __TIME__);
    log_message("INFO",
                "starting board=%s stage=%u (%s): forward gearbox "
                "16x26.5625G NRZ "
                "FPGA side <-> 8x53.125G PAM4 module side; interval=%us",
                board_label, stage, stage_name(stage), interval_s);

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
    phy_initialized = 1;

    rv = bcm_plp_rev_id(DEV_NAME, phy, &rev_id);
    if (check_result(rv, "revision ID read") != 0) {
        goto fail;
    }
    rv = bcm_plp_firmware_info_get(DEV_NAME, phy, &fw_version, &fw_crc);
    if (check_result(rv, "firmware info read") != 0) {
        goto fail;
    }
    rv = bcm_plp_driver_version_get(DEV_NAME, phy, chip_name,
                                    &driver_major, &driver_minor);
    if (check_result(rv, "PLP driver version read") != 0) {
        goto fail;
    }
    log_message("INFO",
                "silicon_revision=0x%x firmware_version=0x%x firmware_crc=0x%x "
                "driver_chip=%s driver_version=%u.%u",
                rev_id, fw_version, fw_crc, chip_name,
                driver_major, driver_minor);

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
    rv = configure_test_stage(&phy, stage);
    if (rv != 0) {
        detailed_diagnostic_dump(&phy, stage,
                                 "stage loopback configuration/audit failed");
        failure_dump_done = 1;
        goto fail;
    }

    select_side(&phy, BCM_LINE_SIDE);
    phy.flags = BCM_PLP_INTERNAL_DUMP | BCM_PLP_INTERNAL_DUMP_L1;
    rv = bcm_plp_phy_status_dump(DEV_NAME, phy);
    if (rv != 0) {
        log_message("WARN", "initial line/FPGA PHY dump failed rv=%d", rv);
    }
    select_side(&phy, BCM_SYSTEM_SIDE);
    phy.flags = BCM_PLP_INTERNAL_DUMP | BCM_PLP_INTERNAL_DUMP_L1;
    rv = bcm_plp_phy_status_dump(DEV_NAME, phy);
    if (rv != 0) {
        log_message("WARN", "initial system/module PHY dump failed rv=%d", rv);
    }

    log_message("RUN",
                "stage=%u configuration complete; entering runtime monitor",
                stage);
    while (!stop_requested) {
        rv = running_status_dump(&phy, stage, sequence, &locks_ready);
        if (rv != 0) {
            log_message("ERROR", "runtime status dump failed rv=%d", rv);
            detailed_diagnostic_dump(&phy, stage,
                                     "runtime orientation/loopback invariant failed");
            failure_dump_done = 1;
            goto fail;
        }

        if (locks_ready) {
            if (!ever_ready) {
                log_message("PASS",
                            "stage=%u PHY-level readiness reached; now confirm "
                            "FPGA block/AM/deskew locks and packet counters",
                            stage);
                log_message("ACTION",
                            "FPGA pass requires block_lock=am_lock=0xffff, "
                            "deskew=1, rx_pkts increasing, and zero sticky, "
                            "sequence-gap, payload, length, BIP, and overflow "
                            "errors");
            } else if (unlock_diagnostic_done) {
                log_message("PASS",
                            "stage=%u PHY locks recovered after diagnostic dump",
                            stage);
            }
            ever_ready = 1;
            unlock_diagnostic_done = 0;
        } else if (!unlock_diagnostic_done &&
                   (ever_ready || sequence + 1U >= LOCK_GRACE_POLLS)) {
            detailed_diagnostic_dump(&phy, stage,
                    ever_ready ? "PHY lock lost after reaching ready" :
                                 "PHY locks absent after startup grace period");
            unlock_diagnostic_done = 1;
        }

        if (sequence != 0 &&
            sequence % PERIODIC_FULL_AUDIT_POLLS == 0) {
            rv = audit_loopbacks(&phy, stage);
            if (rv != 0) {
                detailed_diagnostic_dump(&phy, stage,
                                         "periodic per-lane loop audit failed");
                failure_dump_done = 1;
                goto fail;
            }
        }
        ++sequence;
        sleep(interval_s);
    }

    log_message("INFO", "stop requested; leaving PHY configured");
    (void)device_close();
    return EXIT_SUCCESS;

fail:
    log_message("ERROR", "bring-up aborted; last rv=%d", rv);
    if (phy_initialized && !failure_dump_done) {
        detailed_diagnostic_dump(&phy, stage,
                                 "fatal API/configuration failure");
    }
    (void)device_close();
    return EXIT_FAILURE;
}
