/*
 * $Id: phymod.xml,v 1.1.2.5 Broadcom SDK $
 *
 *
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 */

#include <phymod/phymod.h>
#include <phymod/phymod_dispatch.h>
#include <phymod/phymod_util.h>
#ifdef PHYMOD_MILLENIO_SUPPORT
#include <millenio_cfg_seq.h>
#include <millenio_common_adapter.h>
#include <millenio_common.h>
#include <phymod/chip/millenio.h>

plp_millenio_phymod_gpio_mode_t _plp_millenio_gpio_mode[2];

int plp_millenio_core_identify(const plp_millenio_phymod_core_access_t* core, uint32_t core_id, uint32_t* is_identified)
{
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(core, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_chip_id(&phy, &chip_id));
    if (chip_id == MILLENIO_CHIP_81356 || chip_id == MILLENIO_CHIP_81724 ||
        chip_id == MILLENIO_CHIP_81358 || chip_id == MILLENIO_CHIP_81181 ||
        chip_id == MILLENIO_CHIP_81359 || chip_id == MILLENIO_CHIP_81725 ||
        chip_id == MILLENIO_CHIP_59181) {
        *is_identified = 0x80000001;
    } else {
        *is_identified = 0;
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_warmboot_init(const plp_millenio_phymod_core_access_t* core, void* init_data)
{
    return PHYMOD_E_NONE;
}

int plp_millenio_core_info_get(const plp_millenio_phymod_core_access_t* core, plp_millenio_phymod_core_info_t* info)
{
    info->core_version = phymodCoreVersionMillenio;
#ifdef PHYMOD_MILLENIOB_SUPPORT
    PHYMOD_STRNCPY(info->name, "MILB", 5);
#else
    PHYMOD_STRNCPY(info->name, "MILN", 5);
#endif

    return PHYMOD_E_NONE;
}

int plp_millenio_core_reset_set(const plp_millenio_phymod_core_access_t* core, plp_millenio_phymod_reset_mode_t reset_mode, plp_millenio_phymod_reset_direction_t direction)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(core, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
        PHYMOD_IF_ERR_RETURN(_plp_millenio_core_reset_set(&phy, reset_mode));
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_core_reset_get(const plp_millenio_phymod_core_access_t* core, plp_millenio_phymod_reset_mode_t reset_mode, plp_millenio_phymod_reset_direction_t* direction)
{
    PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, (_PHYMOD_MSG("API support is not available")));
}

int plp_millenio_core_firmware_info_get(const plp_millenio_phymod_core_access_t* core, plp_millenio_phymod_core_firmware_info_t* fw_info)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(core, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        millenio_core_firmware_info_t fw_info_internal;

        PHYMOD_MEMSET(&fw_info_internal, 0, sizeof(millenio_core_firmware_info_t));
        /* Die addr and Lane map based on die number */
        MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
        PHYMOD_IF_ERR_RETURN(_plp_millenio_firmware_info_get(&phy, &fw_info_internal));
        fw_info->fw_version = fw_info_internal.fw_version;
        fw_info->fw_crc = fw_info_internal.fw_crc;
        if(!(fw_info_internal.result)) {
            if (((fw_info_internal.fw_version >> 12) == 0xD) || (((fw_info_internal.fw_version >> 12) == 0xE))) {
                return PHYMOD_E_NONE;
            } else {
                PHYMOD_RETURN_WITH_ERR(PHYMOD_E_INTERNAL, (_PHYMOD_MSG("Invalid Firmware version or CRC")));
            }
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_firmware_lane_config_set(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_firmware_lane_config_t fw_lane_config)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_firmware_lane_config_set(&phy, fw_lane_config));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_firmware_lane_config_get(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_firmware_lane_config_t* fw_lane_config)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_firmware_lane_config_get(&phy, fw_lane_config));
            break;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_dsrds_firmware_lane_config_get(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_dsrds_firmware_lane_config_t* fw_lane_config)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_dsrds_firmware_lane_config_get(&phy, fw_lane_config));
            break;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_dsrds_firmware_lane_config_set(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_dsrds_firmware_lane_config_t fw_lane_config)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_dsrds_firmware_lane_config_set(&phy, fw_lane_config));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_polarity_set(const plp_millenio_phymod_phy_access_t* phymod_phy, const plp_millenio_phymod_polarity_t* polarity)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        plp_millenio_phymod_polarity_t pol;
        int max_lanes = _plp_millenio_get_max_lanes(&phy);
        PHYMOD_MEMSET(&pol, 0, sizeof(plp_millenio_phymod_polarity_t));
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            pol.tx_polarity = (polarity->tx_polarity >> (max_lanes * i));
            pol.rx_polarity = (polarity->rx_polarity >> (max_lanes * i));
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_polarity_set(&phy, &pol));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_polarity_get(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_polarity_t* polarity)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        plp_millenio_phymod_polarity_t pol;
        int max_lanes = _plp_millenio_get_max_lanes(&phy);
        PHYMOD_MEMSET(&pol, 0, sizeof(plp_millenio_phymod_polarity_t));
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_polarity_get(&phy, &pol));
            polarity->rx_polarity |= (pol.rx_polarity << (i * max_lanes));
            polarity->tx_polarity |= (pol.tx_polarity << (i * max_lanes));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_pam4_tx_set(const plp_millenio_phymod_phy_access_t* phymod_phy, const phymod_pam4_tx_t* tx)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_pam4_tx_set(&phy, tx));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_pam4_tx_get(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_pam4_tx_t* tx)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_pam4_tx_get(&phy, tx));
            break;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_rx_set(const plp_millenio_phymod_phy_access_t* phymod_phy, const plp_millenio_phymod_rx_t* rx)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_rx_set(&phy, rx));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_rx_get(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_rx_t* rx)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    PHYMOD_MEMSET(rx, 0, sizeof(plp_millenio_phymod_rx_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_rx_get(&phy, rx));
            break;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_reset_set(const plp_millenio_phymod_phy_access_t* phymod_phy, const plp_millenio_phymod_phy_reset_t* reset)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reset_set(&phy, reset));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_reset_get(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_phy_reset_t* reset)
{
    uint8_t no_of_dies = 0, i = 0;
    millenio_phy_access_t phy;
    uint32_t chip_id = 0;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    reset->tx = 1;
    reset->rx = 1;

    for (i = 0; i < no_of_dies; i++) {
        plp_millenio_phymod_phy_reset_t _reset;
        _reset.tx = 1;
        _reset.rx = 1;
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reset_get(&phy, &_reset));
            reset->tx &= _reset.tx;
            reset->rx &= _reset.rx;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_power_set(const plp_millenio_phymod_phy_access_t* phymod_phy, const plp_millenio_phymod_phy_power_t* power)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_power_set(&phy, power));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_power_get(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_phy_power_t* power)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    power->tx = phymodPowerOn;
    power->rx = phymodPowerOn;

    for (i = 0; i < no_of_dies; i++) {
        plp_millenio_phymod_phy_power_t _power;
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            int max_lanes = _plp_millenio_get_max_lanes(&phy);
            unsigned int lane_mask = phy.access.lane_mask, lane = 0;
            for (lane = 0; lane < max_lanes; lane++) {
                phy.access.lane_mask = (lane_mask & (0x01 << lane));
                if (phy.access.lane_mask) {
                    PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_power_get(&phy, &_power));
                    power->tx &= _power.tx;
                    power->rx &= _power.rx;
                }
            }
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_tx_lane_control_set(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_phy_tx_lane_control_t tx_control)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_tx_lane_control_set(&phy, tx_control));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_tx_lane_control_get(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_phy_tx_lane_control_t* tx_control)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_tx_lane_control_get(&phy, tx_control));
            break;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_rx_lane_control_set(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_phy_rx_lane_control_t rx_control)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_rx_lane_control_set(&phy, rx_control));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_rx_lane_control_get(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_phy_rx_lane_control_t* rx_control)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_rx_lane_control_get(&phy, rx_control));
            break;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_interface_config_set(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t flags, const plp_millenio_phymod_phy_inf_config_t* config)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    for (i = 0; i < no_of_dies; i++) {
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if(phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_interface_config_set(&phy, config));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_interface_config_get(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t flags, plp_millenio_phymod_ref_clk_t ref_clock, plp_millenio_phymod_phy_inf_config_t* config)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    for (i = 0; i < no_of_dies; i++) {
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if(phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_interface_config_get(&phy, config));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_init(const plp_millenio_phymod_phy_access_t* phymod_phy, const plp_millenio_phymod_phy_init_config_t* init_config)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;
    millenio_fw_init_params_t fw_init_params;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    PHYMOD_MEMSET(&fw_init_params, 0, sizeof(millenio_fw_init_params_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    if (init_config->interface.device_aux_modes) {
        PHYMOD_MEMCPY(&fw_init_params, init_config->interface.device_aux_modes, sizeof(fw_init_params));
    }
    MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
    /* Reverse mode config */
    if (chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {
        PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_16b_reg_write(&phy, 0x1EB1C3, fw_init_params.phy_mode_reverse));
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_core_init(const plp_millenio_phymod_core_access_t* core, const plp_millenio_phymod_core_init_config_t* init_config, const plp_millenio_phymod_core_status_t* core_status)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    int rv = 0;
    millenio_phy_access_t phy;
    millenio_core_firmware_info_t fw_info;
    millenio_fw_init_params_t fw_init_params;
    uint8_t fw_version_change=0;
    PHYMOD_MEMSET(&fw_info, 0, sizeof(millenio_core_firmware_info_t));
    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    PHYMOD_MEMSET(&fw_init_params, 0, sizeof(millenio_fw_init_params_t));
    MILLENIO_PHY_ACCESS(core, phy);
    /* EEPROM FW updgrade */
    if (PHYMOD_CORE_INIT_F_FW_EEPROM_UPGRADE_GET(init_config)) {
        PHYMOD_IF_ERR_RETURN(_plp_millenio_firmware_eeprom_upgrade(&phy));
        return PHYMOD_E_NONE;
    }

    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    if (init_config->interface.device_aux_modes) {
        PHYMOD_MEMCPY(&fw_init_params, init_config->interface.device_aux_modes, sizeof(fw_init_params));
    }
    if (fw_init_params.avs_enable) {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, (_PHYMOD_MSG("avs_enable during firmware download is not supported")));
    }
    if (PHYMOD_CORE_INIT_F_FW_AUTO_DOWNLOAD_GET(init_config)) {
        PHYMOD_IF_ERR_RETURN(_plp_millenio_firmware_info_get(&phy, &fw_info));
        if(!(fw_info.result)){
            fw_version_change = 1;
        }
    }
    switch(init_config->firmware_load_method)
    {
        case phymodFirmwareLoadMethodProgEEPROM:
             if (PHYMOD_CORE_INIT_F_FW_FORCE_DOWNLOAD_GET(init_config)){
                 if (PHYMOD_CORE_INIT_F_RESET_CORE_FOR_FW_LOAD_GET(init_config)) {
                     for (i = 0; i < no_of_dies; i++) {
                         /* Hard reset */
                         /* Die addr and Lane map based on die number */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_core_reset_set(&phy, phymodResetModeHard));
                         PHYMOD_USLEEP(10 * 1000);
                     }
                     MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, 0);
                     /* Reverse mode config */
                     if (chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_16b_reg_write(&phy, 0x1EB1C3, fw_init_params.phy_mode_reverse));
                     }
                 } else if (PHYMOD_CORE_INIT_F_EXECUTE_FW_LOAD_GET(init_config)) {
                     MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, 0);
                     rv = _plp_millenio_eeprom_ready(&phy);
                     if(rv){
                         PHYMOD_RETURN_WITH_ERR(rv, (_PHYMOD_MSG("CANNOT ACCESS EEPROM..\n")));
                     }
                     PHYMOD_IF_ERR_RETURN(_plp_millenio_firmware_download(&phy, phymodFirmwareLoadMethodProgEEPROM, &fw_init_params));
                 } else if (PHYMOD_CORE_INIT_F_FW_LOAD_END_GET(init_config)) {
                 } else if (PHYMOD_CORE_INIT_F_RESUME_AFTER_FW_LOAD_GET(init_config)) {
                     for (i = 0; i < no_of_dies; i++) {
                         /* Verify Firmware download and print firmware version */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_check_download(&phy));

                         PHYMOD_IF_ERR_RETURN(_plp_millenio_firmware_info_get(&phy, &fw_info));
                         PHYMOD_CRIT_INFO(("FW version: 0x%x\n", fw_info.fw_version));
                     }
                 }
            } else if(PHYMOD_CORE_INIT_F_FW_AUTO_DOWNLOAD_GET(init_config) && (fw_version_change == 1)){
                 if (PHYMOD_CORE_INIT_F_RESET_CORE_FOR_FW_LOAD_GET(init_config)) {
                     for (i = 0; i < no_of_dies; i++) {
                         /* Hard reset */
                         /* Die addr and Lane map based on die number */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_core_reset_set(&phy, phymodResetModeHard));
                         PHYMOD_USLEEP(10 * 1000);
                     }
                     MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, 0);
                     /* Reverse mode config */
                     if (chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_16b_reg_write(&phy, 0x1EB1C3, fw_init_params.phy_mode_reverse));
                     }
                 } else if (PHYMOD_CORE_INIT_F_EXECUTE_FW_LOAD_GET(init_config)) {
                     MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, 0);
                     rv = _plp_millenio_eeprom_ready(&phy);
                     if(rv){
                         PHYMOD_RETURN_WITH_ERR(rv, (_PHYMOD_MSG("CANNOT ACCESS EEPROM..\n")));
                     }
                     PHYMOD_IF_ERR_RETURN(_plp_millenio_firmware_download(&phy, phymodFirmwareLoadMethodProgEEPROM, &fw_init_params));
                 } else if (PHYMOD_CORE_INIT_F_FW_LOAD_END_GET(init_config)) {
                 } else if (PHYMOD_CORE_INIT_F_RESUME_AFTER_FW_LOAD_GET(init_config)) {
                     for (i = 0; i < no_of_dies; i++) {
                         /* Verify Firmware download and print firmware version */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_check_download(&phy));

                         PHYMOD_IF_ERR_RETURN(_plp_millenio_firmware_info_get(&phy, &fw_info));
                         PHYMOD_CRIT_INFO(("FW version: 0x%x\n", fw_info.fw_version));
                     }
                 }
            }
        break;
        case phymodFirmwareLoadMethodInternal:
             if (PHYMOD_CORE_INIT_F_FW_FORCE_DOWNLOAD_GET(init_config)){
                 if (PHYMOD_CORE_INIT_F_RESET_CORE_FOR_FW_LOAD_GET(init_config)) {
                     /* which resets all the registers and keeps the micro processors in reset once per die */
                     for (i = 0; i < no_of_dies; i++) {
                         /* Die addr and Lane map based on die number */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_pre_mdio_download(&phy));
                     }
                 } else if (PHYMOD_CORE_INIT_F_UNTIL_FW_LOAD_GET(init_config)) {
                     for (i = 0; i < no_of_dies; i++) {
                         /* Enable Broadcast */
                         /* Die addr and Lane map based on die number */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_broadcast_set(&phy, 1));
                     }
                 } else if (PHYMOD_CORE_INIT_F_EXECUTE_FW_LOAD_GET(init_config)) {
                     if (init_config->firmware_load_method == phymodFirmwareLoadMethodInternal) {
                         uint32_t enable = 0;
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, 0);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_broadcast_get(&phy, &enable));
                         if (!enable) {
                             for (i = 0; i < no_of_dies; i++) {
                                 /* Enable Broadcast */
                                 /* Die addr and Lane map based on die number */
                                 MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                                 PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_broadcast_set(&phy, 1));
                             }
                         }
                         /* Download Firmware */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, 0);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_firmware_download(&phy, phymodFirmwareLoadMethodInternal, &fw_init_params));
                     }
                     /* Disable the Broadcast */
                     for (i = 0; i < no_of_dies; i++) {
                         /* Die addr and Lane map based on die number */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_broadcast_set(&phy, 0));
                     }
                 } else if (PHYMOD_CORE_INIT_F_FW_LOAD_END_GET(init_config)) {
                     /* Disable the Broadcast */
                     for (i = 0; i < no_of_dies; i++) {
                         /* Die addr and Lane map based on die number */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_broadcast_set(&phy, 0));
                     }
                 } else if (PHYMOD_CORE_INIT_F_RESUME_AFTER_FW_LOAD_GET(init_config)) {
                     for (i = 0; i < no_of_dies; i++) {
                         /* Verify Firmware download and print firmware version */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);

                         PHYMOD_IF_ERR_RETURN(_plp_millenio_check_download(&phy));

                         PHYMOD_IF_ERR_RETURN(_plp_millenio_firmware_info_get(&phy, &fw_info));
                         PHYMOD_CRIT_INFO(("FW version: 0x%x\n", fw_info.fw_version));
                     }
                 }
         } else if(PHYMOD_CORE_INIT_F_FW_AUTO_DOWNLOAD_GET(init_config) && (fw_version_change == 1)) {
                 if (PHYMOD_CORE_INIT_F_RESET_CORE_FOR_FW_LOAD_GET(init_config)) {
                     /* which resets all the registers and keeps the micro processors in reset once per die */
                     for (i = 0; i < no_of_dies; i++) {
                         /* Die addr and Lane map based on die number */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_pre_mdio_download(&phy));
                     }
                 } else if (PHYMOD_CORE_INIT_F_UNTIL_FW_LOAD_GET(init_config)) {
                     for (i = 0; i < no_of_dies; i++) {
                         /* Enable Broadcast */
                         /* Die addr and Lane map based on die number */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_broadcast_set(&phy, 1));
                     }
                 } else if (PHYMOD_CORE_INIT_F_EXECUTE_FW_LOAD_GET(init_config)) {
                     if (init_config->firmware_load_method == phymodFirmwareLoadMethodInternal) {
                         uint32_t enable = 0;
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, 0);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_broadcast_get(&phy, &enable));
                         if (!enable) {
                             for (i = 0; i < no_of_dies; i++) {
                                 /* Enable Broadcast */
                                 /* Die addr and Lane map based on die number */
                                 MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                                 PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_broadcast_set(&phy, 1));
                             }
                         }
                         /* Download Firmware */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, 0);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_firmware_download(&phy, phymodFirmwareLoadMethodInternal, &fw_init_params));
                     }
                     /* Disable the Broadcast */
                     for (i = 0; i < no_of_dies; i++) {
                         /* Die addr and Lane map based on die number */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_broadcast_set(&phy, 0));
                     }
                 } else if (PHYMOD_CORE_INIT_F_FW_LOAD_END_GET(init_config)) {
                     /* Disable the Broadcast */
                     for (i = 0; i < no_of_dies; i++) {
                         /* Die addr and Lane map based on die number */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                         PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_broadcast_set(&phy, 0));
                     }
                 } else if (PHYMOD_CORE_INIT_F_RESUME_AFTER_FW_LOAD_GET(init_config)) {
                     for (i = 0; i < no_of_dies; i++) {
                         /* Verify Firmware download and print firmware version */
                         MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);

                         PHYMOD_IF_ERR_RETURN(_plp_millenio_check_download(&phy));

                         PHYMOD_IF_ERR_RETURN(_plp_millenio_firmware_info_get(&phy, &fw_info));
                         PHYMOD_CRIT_INFO(("FW version: 0x%x\n", fw_info.fw_version));
                     }
                 }
         }
        break;
        case phymodFirmwareLoadMethodExternal:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, (_PHYMOD_MSG("External FW load method not available")));
        break;
        case phymodFirmwareLoadMethodNone:
            for (i = 0; i < no_of_dies; i++) {
                MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
                PHYMOD_IF_ERR_RETURN(_plp_millenio_check_download(&phy));
            }
        break;
        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_CONFIG, (_PHYMOD_MSG("Invalid FW load method")));
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_loopback_set(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_loopback_mode_t loopback, uint32_t enable)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_loopback_set(&phy, loopback, enable));
            /* As per SDK, We need to disable the tx on other side to block the traffic. This will checked with CHIP Team */
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_loopback_get(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_loopback_mode_t loopback, uint32_t* enable)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    *enable = 1;

    for (i = 0; i < no_of_dies; i++) {
        uint32_t _enable = 0;
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_loopback_get(&phy, loopback, &_enable));
            *enable &= _enable;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_rx_pmd_locked_get(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t* rx_pmd_locked)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    *rx_pmd_locked = 1;

    for (i = 0; i < no_of_dies; i++) {
        uint32_t locked = 0;
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            unsigned int lane_mask = phy.access.lane_mask, lane = 0;
            int max_lanes = _plp_millenio_get_max_lanes(&phy);
            for (lane = 0; lane < max_lanes; lane++) {
                phy.access.lane_mask = (lane_mask & (0x01 << lane));
                if (phy.access.lane_mask) {
                    PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_rx_pmd_locked_get(&phy, &locked));
                    *rx_pmd_locked &= locked;
                }
            }
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_link_status_get(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t* link_status)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    *link_status = 1;

    for (i = 0; i < no_of_dies; i++) {
        uint32_t status = 0;
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            int max_lanes = _plp_millenio_get_max_lanes(&phy);
            unsigned int lane_mask = phy.access.lane_mask, lane = 0;
            for (lane = 0; lane < max_lanes; lane++) {
                phy.access.lane_mask = (lane_mask & (0x01 << lane));
                if (phy.access.lane_mask) {
                    PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_link_status_get(&phy, &status));
                    *link_status &= status;
                }
            }
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_status_dump(const plp_millenio_phymod_phy_access_t* phymod_phy)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_status_dump(&phy));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_reg_read(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t reg_addr, uint32_t* val)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&phy, reg_addr, val));
            break;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_reg_write(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t reg_addr, uint32_t val)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&phy, reg_addr, val));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_rev_id(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t* rev_id)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));


    for (i = 0; i < no_of_dies; i++) {
        uint32_t _rev_id = 0;

        phy.chip_id = chip_id;
        if ((chip_id == MILLENIO_CHIP_81356) || (chip_id == MILLENIO_CHIP_81358) ||
            (chip_id == MILLENIO_CHIP_81359) || (chip_id == MILLENIO_CHIP_81181) ||
            (chip_id == MILLENIO_CHIP_59181)) {
            phy.access.addr = (phymod_phy->access.addr + i * 2);
        } else if (chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {
            phy.access.addr = (phymod_phy->access.addr + i);
        } else {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, ("Invalid chip_id: 0x%x", chip_id));
        }
        PHYMOD_IF_ERR_RETURN(_plp_millenio_get_chip_rev(&phy, &_rev_id));
        if (i && (*rev_id != _rev_id)) {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_INTERNAL, (_PHYMOD_MSG("rev_id is not matching")));
        }
        *rev_id = _rev_id;
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_cl72_set(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t cl72_en)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_cl72_set(&phy, cl72_en));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_cl72_get(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t* cl72_en)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;
    *cl72_en = 0xFFFFFFFF;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        uint32_t _cl72_en = 0;
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_cl72_get(&phy, &_cl72_en));
            *cl72_en &= _cl72_en;
            break;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_cl72_status_get(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_cl72_status_t* status)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;
    status->enabled = 0xFFFFFFFF;
    status->locked = 0xFFFFFFFF;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        plp_millenio_phymod_cl72_status_t sts;
        uint32_t lnktrn_err = 0;
        PHYMOD_MEMSET(&sts, 0, sizeof(plp_millenio_phymod_cl72_status_t));
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            int max_lanes = _plp_millenio_get_max_lanes(&phy);
            unsigned int lane_mask = phy.access.lane_mask, lane = 0;
            for (lane = 0; lane < max_lanes; lane++) {
                phy.access.lane_mask = (lane_mask & (0x01 << lane));
                if (phy.access.lane_mask) {
                    PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_cl72_status_get(&phy, &sts));
                    status->enabled &= sts.enabled;
                    status->locked &= (sts.locked & 0xF);
                    lnktrn_err |= (sts.locked >> 4);
                }
            }
            status->locked |= (lnktrn_err << 4);
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_pam4_fec_status_get(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_phy_fec_dump_status_t* fec_sts)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_pam4_fec_status_get(&phy, fec_sts));
            break;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_avs_config_set(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_avs_config_t avs_config)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;
    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));

    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    /* This below sequence is not applicable for 81724 */
    /* AVS config set for enable: First Die-1(Slave), then Die-0(Master) */
    if(chip_id == MILLENIO_CHIP_81356){
        if (avs_config.enable != 0) {
            for (i = 0; i < no_of_dies; i++) {
                uint8_t j = (no_of_dies - 1) - i;
                /* Die addr and Lane map based on die number */
                MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, j);
                if (phy.access.lane_mask) {
                    PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_avs_config_set(&phy, avs_config));
                }
            }
        } else { /* AVS config set for disable: First Die-0(Master), then Die-1(Slave) */
            for (i = 0; i < no_of_dies; i++) {
                /* Die addr and Lane map based on die number */
                MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
                if (phy.access.lane_mask) {
                    PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_avs_config_set(&phy, avs_config));
                }
            }
        }
    }else{

        for (i = 0; i < no_of_dies; i++) {
            /* Die addr and Lane map based on die number */
            MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
            if (phy.access.lane_mask) {
                PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_avs_config_set(&phy, avs_config));
            }
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_avs_config_get(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_avs_config_t* avs_config)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;
    phymod_avs_config_t _avs_config;
    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    PHYMOD_MEMSET(&_avs_config, 0, sizeof(phymod_avs_config_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    PHYMOD_MEMSET(avs_config, 0xFF, sizeof(phymod_avs_config_t));
    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_avs_config_get(&phy, &_avs_config));
            avs_config->enable &= _avs_config.enable;
            avs_config->avs_ctrl &= _avs_config.avs_ctrl;
            avs_config->avs_disable_type &= _avs_config.avs_disable_type;
            avs_config->avs_pkg_share &= _avs_config.avs_pkg_share;
            avs_config->avs_dc_margin &= _avs_config.avs_dc_margin;
            avs_config->avs_regulator &= _avs_config.avs_regulator;
            avs_config->external_ctrl_step &= _avs_config.external_ctrl_step;
            avs_config->regulator_legs &= _avs_config.regulator_legs;
            avs_config->ref_clock &= _avs_config.ref_clock;
            /* I2C slave Address is common for chip */
            avs_config->i2c_slave_address[0] &= _avs_config.i2c_slave_address[0];
            avs_config->i2c_slave_address[1] &= _avs_config.i2c_slave_address[1];
            avs_config->i2c_slave_address[2] &= _avs_config.i2c_slave_address[2];
            avs_config->regulator_i2c_address &= _avs_config.regulator_i2c_address;
#ifdef PHYMOD_MILLENIOB_SUPPORT
            avs_config->internal_master_slave_package &= _avs_config.internal_master_slave_package;
#endif
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_avs_status_get(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_avs_config_status_t* avs_status)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;
    phymod_avs_config_status_t _avs_status;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    PHYMOD_MEMSET(&_avs_status, 0, sizeof(phymod_avs_config_status_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    avs_status->enable = 0xFFFFFFFF;
    avs_status->avs_status = 0xFFFFFFFF;

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_avs_status_get(&phy, &_avs_status));
            avs_status->enable &= _avs_status.enable;
            avs_status->avs_status &= _avs_status.avs_status;
        }
    }

    return PHYMOD_E_NONE;
}
/*Set\Get autoneg*/
int plp_millenio_phy_autoneg_ability_set(const plp_millenio_phymod_phy_access_t* phymod_phy, const plp_millenio_phymod_autoneg_ability_t* an_ability_set_type)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_autoneg_ability_set(&phy, an_ability_set_type));
        }
    }

    return PHYMOD_E_NONE;
}
int plp_millenio_phy_autoneg_ability_get(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_autoneg_ability_t* an_ability_get_type)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_autoneg_ability_get(&phy, an_ability_get_type));
            if ((phy.chip_id == MILLENIO_CHIP_81356) && (phy.phymod_lanemask & 0xFF) && (phy.phymod_lanemask & 0xFF00) &&
                (an_ability_get_type->an_cap == 0)) {
                continue;
            }
            break;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_autoneg_remote_ability_get(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_autoneg_ability_t* an_ability_get_type)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_autoneg_remote_ability_get(&phy, an_ability_get_type));
            if ((phy.chip_id == MILLENIO_CHIP_81356) && (phy.phymod_lanemask & 0xFF) && (phy.phymod_lanemask & 0xFF00) &&
                (an_ability_get_type->an_cap == 0)) {
                continue;
            }
            break;
        }
    }

    return PHYMOD_E_NONE;
}

/*Set\Get autoneg*/
int plp_millenio_phy_autoneg_set(const plp_millenio_phymod_phy_access_t* phymod_phy, const plp_millenio_phymod_autoneg_control_t* an)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_autoneg_set(&phy, an));
        }
    }

    return PHYMOD_E_NONE;
}
int plp_millenio_phy_autoneg_get(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_autoneg_control_t* an, uint32_t* an_done)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_autoneg_get(&phy, an, an_done));
            if ((phy.chip_id == MILLENIO_CHIP_81356) && (phy.phymod_lanemask & 0xFF) && (phy.phymod_lanemask & 0xFF00) && (an->enable == 0)) {
                continue;
            }
            break;
        }
    }

    return PHYMOD_E_NONE;
}

/*Set\Get autoneg restart*/
int plp_millenio_phy_autoneg_restart_set(const plp_millenio_phymod_phy_access_t* phymod_phy, const plp_millenio_phymod_autoneg_control_t* an)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_autoneg_restart_set(&phy, an));
        }
    }

    return PHYMOD_E_NONE;
}


int plp_millenio_phy_pcs_status_get(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_pcs_status_t* pcs_status)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_pcs_status_get(&phy, pcs_status));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_synce_config_set(const plp_millenio_phymod_phy_access_t* phymod_phy, const phymod_synce_cfg_t* synce_cfg)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;
    phymod_synce_cfg_t synce_config;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    PHYMOD_MEMSET(&synce_config, 0, sizeof(phymod_synce_cfg_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    PHYMOD_MEMCPY(&synce_config, synce_cfg, sizeof(phymod_synce_cfg_t));

    if ((no_of_dies == 2)  && (synce_cfg->clkGenSquelchCfg == phymodClkGenSquelchNone)) {
        /* Disable the rclk on die which is not associated with recoveredClkLane */
        if ((0x1 << synce_cfg->recoveredClkLane) & 0xFF) {
            synce_config.clkGenSquelchCfg = phymodClkGenSquelchDisable;
            synce_config.recoveredClkLane = phymodRecoveredClkLane0;
            MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, 1);
            PHYMOD_IF_ERR_RETURN(_plp_millenio_synce_config_set(&phy, &synce_config));
        } else if ((0x1 << synce_cfg->recoveredClkLane) & 0xFF00) {
            synce_config.clkGenSquelchCfg = phymodClkGenSquelchDisable;
            synce_config.recoveredClkLane = phymodRecoveredClkLane0;
            MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, 0);
            PHYMOD_IF_ERR_RETURN(_plp_millenio_synce_config_set(&phy, &synce_config));
        }
    }

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number and recoveredClkLane */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if ((chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) &&
           ((phy.phy_mode_reverse && (phymod_phy->port_loc == phymodPortLocSys)) ||
           ((!phy.phy_mode_reverse) && (phymod_phy->port_loc == phymodPortLocLine)))) {
            if ((0x1 << synce_cfg->recoveredClkLane) & (0xFFFF << (i * 16))) {
                synce_config.clkGenSquelchCfg = synce_cfg->clkGenSquelchCfg;
                synce_config.recoveredClkLane = (synce_cfg->recoveredClkLane - (i * 16));
                PHYMOD_IF_ERR_RETURN(_plp_millenio_synce_config_set(&phy, &synce_config));
            }
        } else if ((0x1 << synce_cfg->recoveredClkLane) & (0xFF << (i * 8))) {
            synce_config.clkGenSquelchCfg = synce_cfg->clkGenSquelchCfg;
            synce_config.recoveredClkLane = (synce_cfg->recoveredClkLane - (i * 8));
            PHYMOD_IF_ERR_RETURN(_plp_millenio_synce_config_set(&phy, &synce_config));
        }
    }

    return PHYMOD_E_NONE;
}
int plp_millenio_synce_config_get(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_synce_cfg_t* synce_cfg)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        phymod_synce_cfg_t synce_config;
        PHYMOD_MEMSET(&synce_config, 0, sizeof(phymod_synce_cfg_t));
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        PHYMOD_MEMCPY(&synce_config, synce_cfg, sizeof(phymod_synce_cfg_t));
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_synce_config_get(&phy, &synce_config));
            if (synce_config.recoveredClkLane != 0xDEAD) {
                PHYMOD_MEMCPY(synce_cfg, &synce_config, sizeof(phymod_synce_cfg_t));
                synce_cfg->recoveredClkLane = synce_config.recoveredClkLane + (i * 8);
                if (chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {
                    if ((phy.phy_mode_reverse && (phymod_phy->port_loc == phymodPortLocSys)) ||
                       ((!phy.phy_mode_reverse) && (phymod_phy->port_loc == phymodPortLocLine))) {
                        synce_cfg->recoveredClkLane = synce_config.recoveredClkLane + (i * 16);
                    }
                }
                break;
             }
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_fw_init_params_get(const plp_millenio_phymod_core_access_t* core, void* fw_init_params)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;
    millenio_fw_init_params_t* fw_params;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(core, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    phy.access.lane_mask = 0xFF;
    fw_params = fw_init_params;

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_CORE_ADDR_CONFIG(phy, core, chip_id, i);
        phy.access.lane_mask = 0xFF;
        PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_fw_init_params_get(&phy, fw_params));
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_intr_enable_set(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t enable)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_intr_enable_set(&phy, enable));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_intr_enable_get(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t* enable)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_intr_enable_get(&phy, enable));
            break;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_intr_status_get(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t* intr_status)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_intr_status_get(&phy, intr_status));
            break;
        }
    }

    return PHYMOD_E_NONE;
}
int plp_millenio_phy_intr_status_clear(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t intr_clr)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_intr_status_clear(&phy, intr_clr));
        }
    }

    return PHYMOD_E_NONE;
}


int plp_millenio_failover_mode_set(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_failover_mode_t failover_mode)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_failover_mode_set(&phy, failover_mode));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_failover_mode_get(const plp_millenio_phymod_phy_access_t* phymod_phy, plp_millenio_phymod_failover_mode_t* failover_mode)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_failover_mode_get(&phy, failover_mode));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_failover_config_set(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_failover_config_t failover_config)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_failover_config_set(&phy, failover_config));
        }
    }

    return PHYMOD_E_NONE;
}
int plp_millenio_failover_config_get(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_failover_config_t* failover_config)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_failover_config_get(&phy, failover_config));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_pai_info_get(const plp_millenio_phymod_phy_access_t* phy, phymod_pai_phy_op_t operation, phymod_pai_phy_config_t* pai_phy_config, void* epdm_data)
{
    int no_of_lanes = 0, ldr = 0;
    if (pai_phy_config->config_type == phymodConfigTypeFw_init) {
        phymod_pai_fw_init_config_t *pai_fw_init_config = (phymod_pai_fw_init_config_t*)(pai_phy_config->config_data);
        millenio_fw_init_params_t *phy_fw_init_param = (millenio_fw_init_params_t *)(epdm_data);
        if (operation != phymodOperationPai_to_phy) { 
            return PHYMOD_E_NONE;
        }
        phy_fw_init_param->phy_mode_reverse = pai_fw_init_config->phy_reverse_mode;
    } else if (pai_phy_config->config_type == phymodConfigTypePort_config) {
        phymod_pai_port_config_t *port_cfg = (phymod_pai_port_config_t*)(pai_phy_config->config_data);
        millenio_device_aux_modes_t *millenio_aux_mode = (millenio_device_aux_modes_t*) epdm_data;
        if (operation == phymodOperationPai_to_phy) {
            PHYMOD_MEMSET(millenio_aux_mode, 0, sizeof(millenio_device_aux_modes_t));
            millenio_aux_mode->hitless_mux_mode = port_cfg->hitless_mux_mode;
            no_of_lanes = plp_millenio_phymod_count_set_bits(phy->access.lane_mask);
            if (millenio_aux_mode->hitless_mux_mode && (phy->port_loc == phymodPortLocSys)) {
                no_of_lanes /= 2;
            }
            ldr = (port_cfg->speed/no_of_lanes);
            if (ldr == MILLENIO_SPD_10G) {
                millenio_aux_mode->lane_data_rate = millenioLaneDataRate_10P3125G;
                millenio_aux_mode->modulation_mode = millenioModulationNRZ;
            } else if (ldr == MILLENIO_SPD_20G) {
                millenio_aux_mode->lane_data_rate = millenioLaneDataRate_20P625G;
                millenio_aux_mode->modulation_mode = millenioModulationNRZ;
            } else if (ldr == MILLENIO_SPD_25G) {
                millenio_aux_mode->lane_data_rate = millenioLaneDataRate_25P78125G;
                millenio_aux_mode->modulation_mode = millenioModulationNRZ;
            } else if (ldr == MILLENIO_SPD_50G) {
                millenio_aux_mode->lane_data_rate = millenioLaneDataRate_53P125G;
                millenio_aux_mode->modulation_mode = millenioModulationPAM4;
            } else {
                PHYMOD_DEBUG_ERROR(("Invalid lane data rate : %d number of lane:%d speed:%d\n", 
                            ldr,no_of_lanes, port_cfg->speed));
                return PHYMOD_E_PARAM;
            }
            if ((port_cfg->fec_mode >> 8) & 0xFF) {
                if ((port_cfg->fec_mode & 0xFF) == phymodPaiFecModeExtendedRS528)  {
                    millenio_aux_mode->fec_type = millenioKR4FEC;
                } else if ((port_cfg->fec_mode & 0xFF) == phymodPaiFecModeExtendedRS544) {
                    millenio_aux_mode->fec_type = millenioKP4FEC;
                } else if ((port_cfg->fec_mode & 0xFF) == phymodPaiFecModeExtendedFC) {
                    millenio_aux_mode->fec_type = millenioFCFEC;
                } else {
                    millenio_aux_mode->fec_type = millenioNoFEC;
                }
            } else {
                if (port_cfg->fec_mode == phymodPaiFecModeRS)  {
                    if (millenio_aux_mode->modulation_mode == millenioModulationPAM4) {
                        millenio_aux_mode->fec_type = millenioKP4FEC;
                    } else {
                        millenio_aux_mode->fec_type = millenioKR4FEC;
                    }
                } else if (port_cfg->fec_mode == phymodPaiFecModeFC) {
                    millenio_aux_mode->fec_type = millenioFCFEC;
                } else {
                    millenio_aux_mode->fec_type = millenioNoFEC;
                }
            }
        } else {
            port_cfg->hitless_mux_mode = millenio_aux_mode->hitless_mux_mode;
            if ((port_cfg->fec_mode >> 8) & 0xFF) {
                if (millenio_aux_mode->fec_type == millenioKR4FEC) {
                    port_cfg->fec_mode = phymodPaiFecModeExtendedRS528;
                } else if (millenio_aux_mode->fec_type == millenioKP4FEC) {
                    port_cfg->fec_mode = phymodPaiFecModeExtendedRS544;
                } else if (millenio_aux_mode->fec_type == millenioFCFEC) {
                    port_cfg->fec_mode = phymodPaiFecModeExtendedFC;
                } else {
                    port_cfg->fec_mode = phymodPaiFecModeExtendedNone;
                }
            } else {
                if ((millenio_aux_mode->fec_type == millenioKP4FEC) ||
                    (millenio_aux_mode->fec_type == millenioKR4FEC)) {
                    port_cfg->fec_mode = phymodPaiFecModeRS;
                } else if (millenio_aux_mode->fec_type == millenioFCFEC) {
                    port_cfg->fec_mode = phymodPaiFecModeFC;
                } else {
                    port_cfg->fec_mode = phymodPaiFecModeNone;
                }
            }
        }
    } else if (pai_phy_config->config_type == phymodConfigTypeTraining) {
        phymod_pai_tx_training_t *pai_training_enable = (phymod_pai_tx_training_t*)(pai_phy_config->config_data);
        uint32_t *millenio_training_enable = (uint32_t*)(epdm_data);
        if (operation == phymodOperationPai_to_phy) {
            if (pai_training_enable->training_enable) {
                *millenio_training_enable = 1;
            } else {
                *millenio_training_enable = 0;
            }
        } else {
            if (*millenio_training_enable) {
                pai_training_enable->training_enable = 1;
            } else {
                pai_training_enable->training_enable = 0;
            }
        }
    } else {
        return PHYMOD_E_NONE;
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_gpio_config_set(const plp_millenio_phymod_phy_access_t* phymod_phy, int pin_no, plp_millenio_phymod_gpio_mode_t gpio_mode)
{
#ifdef PHYMOD_MILLENIOB_SUPPORT
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            _plp_millenio_gpio_mode[i]= gpio_mode;
        }
    }

    return PHYMOD_E_NONE;
#else
    return PHYMOD_E_UNAVAIL;
#endif
}

int plp_millenio_phy_gpio_config_get(const plp_millenio_phymod_phy_access_t* phymod_phy, int pin_no, plp_millenio_phymod_gpio_mode_t* gpio_mode)
{
#ifdef PHYMOD_MILLENIOB_SUPPORT
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_millenio_phy_gpio_config_get(&phy, (pin_no - (i * 6)), gpio_mode));
        }
    }

    return PHYMOD_E_NONE;
#else
    return PHYMOD_E_UNAVAIL;
#endif
}

int plp_millenio_phy_gpio_pin_value_set(const plp_millenio_phymod_phy_access_t* phymod_phy, int pin_no, int value)
{
#ifdef PHYMOD_MILLENIOB_SUPPORT
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_millenio_phy_gpio_pin_value_set(&phy, (pin_no - (i * 6)), _plp_millenio_gpio_mode[i], value));
        }
    }

    return PHYMOD_E_NONE;
#else
    return PHYMOD_E_UNAVAIL;
#endif
}

int plp_millenio_phy_gpio_pin_value_get(const plp_millenio_phymod_phy_access_t* phymod_phy, int pin_no, int* value)
{
#ifdef PHYMOD_MILLENIOB_SUPPORT
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_millenio_phy_gpio_pin_value_get(&phy, (pin_no - (i * 6)), value));
        }
    }

    return PHYMOD_E_NONE;
#else
    return PHYMOD_E_UNAVAIL;
#endif
}

#endif /* PHYMOD_MILLENIO_SUPPORT */
