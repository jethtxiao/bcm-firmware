/*
*
* $Id: millenio_cfg_seq.c,  $
*
*
* $Copyright: (c) 2020 Broadcom.
* Broadcom Proprietary and Confidential. All rights reserved.$
*
*/

#include <phymod/phymod.h>
#include <phymod/phymod_dispatch.h>
#include "millenio_cfg_seq.h"
#include "millenio_common_adapter.h"
#include "millenio_cfg_seq_adapter.h"
#include "millenio_reg_access.h"

int _plp_millenio_get_chip_id(const millenio_phy_access_t *phy, uint32_t *chip_id)
{
    capi_phy_info_t phy_info;
    uint32_t chip_id_lsb = 0;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_chip_id_LSB(&phy_info, &chip_id_lsb));
    *chip_id = (0x8 << 16 | chip_id_lsb);
    PHYMOD_DEBUG_INFO(("chip_id = 0x%x \n", *chip_id));

    return PHYMOD_E_NONE;
}

int _plp_millenio_get_chip_rev(const millenio_phy_access_t *phy, uint32_t *chip_rev)
{
    capi_phy_info_t phy_info;
    capi_chip_info_t chip_info;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_MEMSET(&chip_info, 0, sizeof(capi_chip_info_t));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_chip_info(&phy_info, &chip_info));
    PHYMOD_DEBUG_INFO(("chip_revision = 0x%x \n", chip_info.chip_revision));
    *chip_rev = chip_info.chip_revision;

    return PHYMOD_E_NONE;
}

/* MDIO Pre FW Download */
int _plp_millenio_pre_mdio_download(const millenio_phy_access_t* phy)
{

    capi_phy_info_t phy_info;
    PHYMOD_DEBUG_INFO(("MDIO pre download\n"));

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_pre_mdio_download(&phy_info));

    return PHYMOD_E_NONE;
}

/* MDIO broadcast enable and disable */
int _plp_millenio_phy_broadcast_set(const millenio_phy_access_t* phy, uint32_t enable)
{
    capi_phy_info_t phy_info;
    capi_broadcast_intf_t bcast_enable;
    PHYMOD_DEBUG_INFO(("enable = %d\n", enable));

    PHYMOD_MEMSET(&bcast_enable, 0, sizeof(capi_broadcast_intf_t));
    bcast_enable.bus = CAPI_ACCESS_MODE_MDIO;
    bcast_enable.enable = enable;
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_broadcast(&phy_info, &bcast_enable));

    return PHYMOD_E_NONE;
}

/* MDIO broadcast enable and disable */
int _plp_millenio_phy_broadcast_get(const millenio_phy_access_t* phy, uint32_t *enable)
{
    capi_phy_info_t phy_info;
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    *enable = plp_millenio_capi_get_broadcast(&phy_info) ? BROADCAST_ENABLE : BROADCAST_DISABLE;
    PHYMOD_DEBUG_INFO(("enable = %d\n", *enable));

    return PHYMOD_E_NONE;
}

int _plp_millenio_check_download(const millenio_phy_access_t* phy)
{
    capi_phy_info_t phy_info;
    capi_download_info_t download_info;
    uint16_t retry_cnt = 10;
    return_result_t rv = 0;

    PHYMOD_MEMSET(&download_info, 0, sizeof(download_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    do {
        rv = plp_millenio_capi_get_download_status(&phy_info, &download_info);
        if ((download_info.status.result == 0x1) || (rv == RR_ERROR_MDIO)) {
           break;
        }
        PHYMOD_USLEEP(1000 * 500);
        --retry_cnt;
    } while (retry_cnt > 0);
    if ((retry_cnt == 0) || rv != 0) {
        PHYMOD_DEBUG_ERROR(("FW Download status : 0x%x\n", download_info.status.result));
        if(RR_ERROR_FW_VERSION_MISMATCH == rv){
            PHYMOD_DEBUG_ERROR(("FW version mismatch \n"));
        }
        return rv;
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_eeprom_ready(const millenio_phy_access_t *phy)
{
    capi_phy_info_t phy_info;

    PHYMOD_DEBUG_INFO(("SPI EEPROM ready\n"));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_spi_eeprom_ready(&phy_info));

    return PHYMOD_E_NONE;
}

int _plp_millenio_firmware_download(const millenio_phy_access_t *phy, plp_millenio_phymod_firmware_load_method_t load_method, const millenio_fw_init_params_t *fw_init_params)
{
    capi_phy_info_t phy_info;
    capi_download_info_t download_info;
    millenio_static_config_t static_config;

    PHYMOD_DEBUG_INFO(("Firmware load_method = %d\n", load_method));
    PHYMOD_MEMSET(&download_info, 0, sizeof(download_info));
    PHYMOD_MEMSET(&static_config, 0, sizeof(static_config));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_download_mode(load_method, &download_info.mode));
#ifdef PHYMOD_MILLENIOB_SUPPORT
    download_info.burst_write_mode = CAPI_BURST_WRITE_MODE_MDIO;
    if (load_method == phymodFirmwareLoadMethodProgEEPROM) {
        download_info.spi_program_mode = CAPI_SPI_PROGRAM_FAST;
    } else {
        download_info.sram_program_mode = CAPI_SRAM_PROGRAM_FAST;
    }
#endif
    static_config.avs_enable = fw_init_params->avs_enable;
    static_config.chip_default_mode = CAPI_NO_DEFAULT_MODE;
    download_info.millenio_static_config_ptr = &static_config;
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_download(&phy_info, &download_info));

    return PHYMOD_E_NONE;
}

int _plp_millenio_firmware_eeprom_upgrade(const millenio_phy_access_t *phy)
{
    capi_phy_info_t phy_info;
    capi_download_info_t download_info;

    PHYMOD_DEBUG_INFO(("EEPROM Firmware upgrade\n"));
    PHYMOD_MEMSET(&download_info, 0, sizeof(download_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    download_info.mode = CAPI_DOWNLOAD_MODE_MDIO_EEPROM;
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_fw_upgrade(&phy_info, &download_info));

    return PHYMOD_E_NONE;
}

int _plp_millenio_firmware_info_get(const millenio_phy_access_t *phy, millenio_core_firmware_info_t* fw_info)
{
    capi_phy_info_t phy_info;
    capi_status_info_t status_info;

    PHYMOD_MEMSET(&status_info, 0, sizeof(capi_status_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_firmware_status(&phy_info, &status_info));
    fw_info->fw_version = status_info.version;
    fw_info->fw_sub_version = status_info.sub_version;
    fw_info->fw_crc = status_info.crc_check;
    fw_info->result = status_info.result;
    PHYMOD_DEBUG_INFO(("fw_info->fw_version = 0x%x\n", fw_info->fw_version));
    PHYMOD_DEBUG_INFO(("fw_info->fw_sub_version = 0x%x\n", fw_info->fw_sub_version));
    PHYMOD_DEBUG_INFO(("fw_info->fw_crc = 0x%x\n", fw_info->fw_crc));
    PHYMOD_DEBUG_INFO(("fw_info->result = 0x%x\n", fw_info->result));

    return PHYMOD_E_NONE;
}


int _plp_millenio_core_reset_set(const millenio_phy_access_t *phy, plp_millenio_phymod_reset_mode_t reset_mode)
{
    capi_phy_info_t phy_info;
    capi_reset_mode_t capi_reset_mode;

    PHYMOD_DEBUG_INFO(("Core reset_mode = %d\n", reset_mode));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (reset_mode == phymodResetModeHard) {
        capi_reset_mode = CAPI_HARD_RESET_MODE;
        PHYMOD_IF_ERR_RETURN(plp_millenio_capi_reset(&phy_info, &capi_reset_mode));
    } else if (reset_mode == phymodResetModeSoft) {
        capi_reset_mode = CAPI_SOFT_RESET_MODE;
        PHYMOD_IF_ERR_RETURN(plp_millenio_capi_reset(&phy_info, &capi_reset_mode));
    } else {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, ("Invalid core reset mode = %d\n", reset_mode));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_get_phy_id(millenio_phy_access_t *phy, uint32_t *chip_id, uint8_t *no_of_dies)
{
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_chip_id(phy, chip_id));
    if (*chip_id == MILLENIO_CHIP_81724 || *chip_id == MILLENIO_CHIP_81725) {
        PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_16b_reg_read(phy, 0x1EB1C3, &phy->phy_mode_reverse));
    }
    switch (*chip_id) {
        case MILLENIO_CHIP_81356:
            *no_of_dies = 2;
        break;
        case MILLENIO_CHIP_81358:
        case MILLENIO_CHIP_81359:
        case MILLENIO_CHIP_81181:
        case MILLENIO_CHIP_59181:
        case MILLENIO_CHIP_81724:
        case MILLENIO_CHIP_81725:
            *no_of_dies = 1;
        break;
        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, ("Chip is not available chip_id = 0x%x\n", *chip_id));
    }
    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_media_type_get(const millenio_phy_access_t* phy, plp_millenio_phymod_interface_t interface_type, millenio_firmware_media_type_t *media_type)
{
    switch (interface_type) {
        case phymodInterfaceKR:
        case phymodInterfaceKR2:
        case phymodInterfaceKR4:
            *media_type = millenioFirmwareMediaTypePcbTraceBackPlane;
        break;
        case phymodInterfaceXLAUI2:
        case phymodInterfaceCAUI4_C2C:
        case phymodInterfaceAUI_C2C:
            *media_type = millenioFirmwareMediaTypePcbTraceC2C;
        break;
        case phymodInterfaceXFI:
        case phymodInterfaceXLAUI:
            *media_type = millenioFirmwareMediaTypePcbTrace10G;
        break;
        case phymodInterfaceCAUI4_C2M:
        case phymodInterfaceAUI_C2M:
        case phymodInterfaceVSR:
            *media_type = millenioFirmwareMediaTypePcbTraceC2M;
        break;
        case phymodInterfaceCR:
        case phymodInterfaceCR2:
        case phymodInterfaceCR4:
        case phymodInterfaceSFPDAC:
            *media_type = millenioFirmwareMediaTypeCopperCable;
        break;
        case phymodInterfaceSR:
        case phymodInterfaceSR2:
        case phymodInterfaceSR4:
        case phymodInterfaceLR:
        case phymodInterfaceLR2:
        case phymodInterfaceLR4:
        case phymodInterfaceER:
        case phymodInterfaceER2:
        case phymodInterfaceER4:
        case phymodInterfaceSFI:
        case phymodInterfaceXLPPI:
            *media_type = millenioFirmwareMediaTypeOptics;
        break;
        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, ("Invalid media type\n"));
    }
    PHYMOD_DEBUG_INFO(("media_type = %d\n", *media_type));

    return PHYMOD_E_NONE;
}

int _plp_millenio_scratch_reg_read(const millenio_phy_access_t *phy, uint32_t *sys_lane_map, millenio_firmware_media_type_t *media_type , millenio_device_aux_modes_t *aux_mode)
{
    capi_lane_data_rate_t lane_data_rate = 0;
    capi_modulation_t lane_modulation = 0;
    capi_fec_type_t lane_fec_type = 0;
    uint32_t data = 0;
    millenio_phy_access_t loc_phy;

    PHYMOD_MEMSET(&loc_phy, 0, sizeof(millenio_phy_access_t));
    PHYMOD_MEMCPY(&loc_phy, phy, sizeof(millenio_phy_access_t));
    loc_phy.access.lane_mask = 0xF; /* This mask setting required to read the LW Registers */

    PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x58002184, &data));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x58006184, sys_lane_map));
    lane_data_rate = (data & 0x7F); /* Bits 0-6 for lane data rate */
    lane_fec_type = ((data >> 7) & 0x7); /* Bits 7-9  for fec type */
    *media_type = ((data >> 10) & 0x7); /* Bits 10-12  for media type type */
    lane_modulation = ((data >> 13) & 0x1); /* Bit 13 for lane modulation 0 - NRZ, 1 - PAM4  */
    aux_mode->hitless_mux_mode = ((data >> 14) & 0x3); /* Bit 14-15  for hitless mux mode */
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_fec_type(lane_fec_type, &aux_mode->fec_type));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_lane_modulation(lane_modulation, &aux_mode->modulation_mode));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_lane_data_rate(lane_data_rate, &aux_mode->lane_data_rate));
    PHYMOD_DEBUG_INFO(("sys_lane_map = 0x%x\n", *sys_lane_map));
    PHYMOD_DEBUG_INFO(("media_type = 0x%x\n", *media_type));
    PHYMOD_DEBUG_INFO(("aux_mode->fec_type = 0x%x\n", aux_mode->fec_type));
    PHYMOD_DEBUG_INFO(("aux_mode->modulation_mode = 0x%x\n", aux_mode->modulation_mode));
    PHYMOD_DEBUG_INFO(("aux_mode->lane_data_rate = 0x%x\n", aux_mode->lane_data_rate));

    return PHYMOD_E_NONE;
}

int _plp_millenio_scratch_reg_write(const millenio_phy_access_t *phy, millenio_firmware_media_type_t media_type, const millenio_device_aux_modes_t *aux_mode)
{
    capi_lane_data_rate_t lane_data_rate = 0;
    capi_modulation_t lane_modulation = 0;
    capi_fec_type_t lane_fec_type = 0;
    uint32_t data = 0;
    millenio_phy_access_t loc_phy;
    unsigned char hitless_mux_mode = 0;

    PHYMOD_MEMSET(&loc_phy, 0, sizeof(millenio_phy_access_t));
    PHYMOD_MEMCPY(&loc_phy, phy, sizeof(millenio_phy_access_t));
    loc_phy.access.lane_mask = 0xF; /* This mask setting required to write the LW Registers */
    hitless_mux_mode = aux_mode->hitless_mux_mode;
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_lane_data_rate(aux_mode->lane_data_rate, &lane_data_rate));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_lane_modulation(aux_mode->modulation_mode, &lane_modulation));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_fec_type(aux_mode->fec_type, &lane_fec_type));

    data = (lane_data_rate & 0x7F);  /* 0-6 bits for lane data rate */
    data |= ((lane_fec_type & 0x7) << 7); /* 7-9 bits for fec type */
    data |= ((media_type & 0x7) << 10); /* 10-12 bits for media type type */
    data |= ((lane_modulation & 0x1) << 13); /* 13 bit for lane modeulation 0 - NRZ, 1 - PAM4  */
    data |= ((hitless_mux_mode & 0x3) << 14); /* 14-15 bits for hitless mux mode */
    PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x58002184, data));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x58006184, (phy->access.lane_mask & 0xFFFF)));
    PHYMOD_DEBUG_INFO(("sys_lane_map = 0x%x\n", (phy->access.lane_mask & 0xFFFF)));
    PHYMOD_DEBUG_INFO(("media_type = 0x%x\n", media_type));
    PHYMOD_DEBUG_INFO(("aux_mode->fec_type = 0x%x\n", aux_mode->fec_type));
    PHYMOD_DEBUG_INFO(("aux_mode->modulation_mode = 0x%x\n", aux_mode->modulation_mode));
    PHYMOD_DEBUG_INFO(("aux_mode->lane_data_rate = 0x%x\n", aux_mode->lane_data_rate));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_interface_config_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_phy_inf_config_t* config)
{
    uint32_t sys_lane_map = 0xFFFF;
    uint32_t line_lane_map = 0xFFFF;
    uint32_t lane_mask = 0;
    millenio_phy_access_t loc_phy;
    capi_phy_info_t phy_info;
    capi_config_info_t chip_config;
    millenio_device_aux_modes_t sys_aux_mode;
    millenio_device_aux_modes_t line_aux_mode;
    millenio_firmware_media_type_t media_type = 0;
    millenio_firmware_media_type_t sys_media_type = 0;
    phymod_firmware_lane_config_t fw_lane_config;
    phymod_dsrds_firmware_lane_config_t fw_dsrds_lane_config;

    PHYMOD_MEMSET(&loc_phy, 0, sizeof(millenio_phy_access_t));
    PHYMOD_MEMSET(&fw_lane_config, 0, sizeof(phymod_firmware_lane_config_t));
    PHYMOD_MEMSET(&fw_dsrds_lane_config, 0, sizeof(phymod_dsrds_firmware_lane_config_t));
    PHYMOD_MEMSET(&chip_config, 0, sizeof(capi_config_info_t));
    PHYMOD_MEMSET(&sys_aux_mode, 0, sizeof(millenio_device_aux_modes_t));
    PHYMOD_MEMSET(&line_aux_mode, 0, sizeof(millenio_device_aux_modes_t));
    PHYMOD_MEMCPY(&loc_phy, phy, sizeof(millenio_phy_access_t));

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_media_type_get(phy, config->interface_type, &media_type));
    if ((phy->chip_id == MILLENIO_CHIP_81356) || (phy->chip_id == MILLENIO_CHIP_81358) || (phy->phy_mode_reverse)) {
        loc_phy.port_loc = phymodPortLocLine;
    } else {
        loc_phy.port_loc = phymodPortLocSys;
    }
    if (phy_info.core_ip == CORE_IP_CLIENT) {
        if ((media_type == millenioFirmwareMediaTypeOptics) && (config->data_rate != MILLENIO_SPD_40G) && (config->data_rate != MILLENIO_SPD_10G)) {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid interface type...\n"));
        } else if ((media_type == millenioFirmwareMediaTypePcbTrace10G) && (config->data_rate != MILLENIO_SPD_40G) && (config->data_rate != MILLENIO_SPD_10G)) {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid interface type...\n"));
        }
        loc_phy.access.lane_mask = 0xF; /* This mask setting required to read the LW Registers */
        if (media_type == millenioFirmwareMediaTypePcbTraceC2C) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x5800A184, &lane_mask));
            lane_mask |= phy->access.lane_mask;
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x5800A184, lane_mask));
        } else {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x5800A184, &lane_mask));
            lane_mask &= ~(phy->access.lane_mask);
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x5800A184, lane_mask));
        }
        loc_phy.access.lane_mask = 0xF; /* This mask setting required to read the LW Registers */
        if (media_type == millenioFirmwareMediaTypePcbTraceC2M) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x5800E184, &lane_mask));
            lane_mask |= phy->access.lane_mask;
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x5800E184, lane_mask));
        } else {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x5800E184, &lane_mask));
            lane_mask &= ~(phy->access.lane_mask);
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x5800E184, lane_mask));
        }
        loc_phy.access.lane_mask = 0xF0; /* This mask setting required to read the LW Registers */
        if (media_type == millenioFirmwareMediaTypePcbTrace10G) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x58002184, &lane_mask));
            lane_mask |= phy->access.lane_mask;
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x58002184, lane_mask));
        } else {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x58002184, &lane_mask));
            lane_mask &= ~(phy->access.lane_mask);
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x58002184, lane_mask));
        }
    } else {
        loc_phy.access.lane_mask = 0xF0; /* This mask setting required to read the LW Registers */
        if (media_type == millenioFirmwareMediaTypePcbTraceC2C) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x58006184, &lane_mask));
            lane_mask |= phy->access.lane_mask;
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x58006184, lane_mask));
        } else {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x58006184, &lane_mask));
            lane_mask &= ~(phy->access.lane_mask);
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x58006184, lane_mask));
        }
        loc_phy.access.lane_mask = 0xF0; /* This mask setting required to read the LW Registers */
        if (media_type == millenioFirmwareMediaTypePcbTraceC2M) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x5800A184, &lane_mask));
            lane_mask |= phy->access.lane_mask;
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x5800A184, lane_mask));
        } else {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x5800A184, &lane_mask));
            lane_mask &= ~(phy->access.lane_mask);
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x5800A184, lane_mask));
        }
        loc_phy.access.lane_mask = 0xF0; /* This mask setting required to read the LW Registers */
        if (media_type == millenioFirmwareMediaTypePcbTrace10G) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x5800E184, &lane_mask));
            lane_mask |= phy->access.lane_mask;
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x5800E184, lane_mask));
        } else {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x5800E184, &lane_mask));
            lane_mask &= ~(phy->access.lane_mask);
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x5800E184, lane_mask));
        }
    }

    if (phy->port_loc == phymodPortLocSys) {
        PHYMOD_MEMCPY(&sys_aux_mode, config->device_aux_modes, sizeof(millenio_device_aux_modes_t));
        /* Write to chip scratch registers */
        PHYMOD_IF_ERR_RETURN(_plp_millenio_scratch_reg_write(phy, media_type, &sys_aux_mode));
        if ((phy->chip_id == MILLENIO_CHIP_81356) && ((config->data_rate == MILLENIO_SPD_400G) || (config->data_rate == MILLENIO_SPD_200G)) &&
            (phy->phymod_lanemask & 0xFF) && (phy->phymod_lanemask & 0xFF00)) {
            loc_phy.access.lane_mask = 0xF; /* This mask setting required to write the LW Registers */
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_write(&loc_phy, 0x58006184, (phy->phymod_lanemask & 0xFFFF)));
        }
        return PHYMOD_E_NONE;
    } else {
        /* Get system side scratch registers and pass mode config */
        PHYMOD_MEMSET(&sys_aux_mode, 0, sizeof(millenio_device_aux_modes_t));
        PHYMOD_IF_ERR_RETURN(_plp_millenio_scratch_reg_read(phy, &sys_lane_map, &sys_media_type, &sys_aux_mode));
        if ((phy->chip_id == MILLENIO_CHIP_81356) && ((config->data_rate == MILLENIO_SPD_400G) || (config->data_rate == MILLENIO_SPD_200G)) &&
            (phy->phymod_lanemask & 0xFF) && (phy->phymod_lanemask & 0xFF00)) {
            loc_phy.access.lane_mask = 0xF; /* This mask setting required to write the LW Registers */
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x58006184, &sys_lane_map));
        }
        if (phy->phy_mode_reverse) {
            /* swap lane_map incase of reverse mode */
            line_lane_map = sys_lane_map;
            sys_lane_map = phy->access.lane_mask;
            PHYMOD_MEMCPY(&line_aux_mode, &sys_aux_mode, sizeof(millenio_device_aux_modes_t));
            PHYMOD_MEMCPY(&sys_aux_mode, config->device_aux_modes, sizeof(millenio_device_aux_modes_t));
        } else {
            line_lane_map = phy->access.lane_mask;
            PHYMOD_MEMCPY(&line_aux_mode, config->device_aux_modes, sizeof(millenio_device_aux_modes_t));
        }

        if (phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725) {
            chip_config.hitless_mux_mode = 0;
#ifdef PHYMOD_MILLENIOB_SUPPORT
            chip_config.hybrid_port_mode = 0;
#endif
            chip_config.host_lane.lane_mask = line_lane_map;
            chip_config.line_lane.lane_mask = sys_lane_map;
            PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_lane_modulation(line_aux_mode.modulation_mode, &chip_config.host_lane.modulation));
            PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_lane_modulation(sys_aux_mode.modulation_mode, &chip_config.line_lane.modulation));
            PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_lane_data_rate(line_aux_mode.lane_data_rate, &chip_config.host_lane.data_rate));
            PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_lane_data_rate(sys_aux_mode.lane_data_rate, &chip_config.line_lane.data_rate));
            PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_fec_type(line_aux_mode.fec_type, &chip_config.host_lane.fec_type));
            PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_fec_type(sys_aux_mode.fec_type, &chip_config.line_lane.fec_type));
        } else {
#ifdef PHYMOD_MILLENIOB_SUPPORT
            chip_config.hybrid_port_mode = line_aux_mode.hybrid_port_mode;
#endif
            chip_config.host_lane.lane_mask = (sys_lane_map & 0xFF);
            chip_config.line_lane.lane_mask = phy->access.lane_mask;
            chip_config.hitless_mux_mode = (line_aux_mode.hitless_mux_mode) & (sys_aux_mode.hitless_mux_mode);
            if ((phy->chip_id == MILLENIO_CHIP_81356) && ((config->data_rate == MILLENIO_SPD_400G) || (config->data_rate == MILLENIO_SPD_200G)) &&
                (sys_lane_map & 0xFF) && (sys_lane_map & 0xFF00)) {
                chip_config.host_lane.lane_mask = phy->die_nu ? ((sys_lane_map >> 8) & 0xFF): (sys_lane_map & 0xFF);
#ifdef PHYMOD_MILLENIOB_SUPPORT
                chip_config.other_die_line_lanemask = phy->die_nu ? (phy->phymod_lanemask & 0xFF) : ((phy->phymod_lanemask >> 8) & 0xFF);
                chip_config.other_die_client_lanemask = phy->die_nu ? (sys_lane_map & 0xFF) : ((sys_lane_map >> 8) & 0xFF);
#endif
            }
            PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_lane_modulation(line_aux_mode.modulation_mode, &chip_config.line_lane.modulation));
            PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_lane_modulation(sys_aux_mode.modulation_mode, &chip_config.host_lane.modulation));
            PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_lane_data_rate(line_aux_mode.lane_data_rate, &chip_config.line_lane.data_rate));
            PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_lane_data_rate(sys_aux_mode.lane_data_rate, &chip_config.host_lane.data_rate));
            PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_fec_type(line_aux_mode.fec_type, &chip_config.line_lane.fec_type));
            PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_fec_type(sys_aux_mode.fec_type, &chip_config.host_lane.fec_type));
        }

        PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_port_speed(config->data_rate, &chip_config.func_mode));
        PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_ref_clk(config->ref_clock, &chip_config.ref_clk));
        PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_config(&phy_info, &chip_config));
        /* Change the media type based on interface type */
        {
            /* System side phy info */
            loc_phy.port_loc = phymodPortLocSys;
            if ((phy->chip_id == MILLENIO_CHIP_81356) || (phy->chip_id == MILLENIO_CHIP_81358) || (phy->phy_mode_reverse)) {
                loc_phy.access.lane_mask = chip_config.host_lane.lane_mask;
                PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_dsrds_firmware_lane_config_get(phy, &fw_dsrds_lane_config));
                PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_firmware_lane_config_get(&loc_phy, &fw_lane_config));
            } else {
                loc_phy.access.lane_mask = chip_config.line_lane.lane_mask;
                PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_firmware_lane_config_get(phy, &fw_lane_config));
                PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_dsrds_firmware_lane_config_get(&loc_phy, &fw_dsrds_lane_config));
            }

            /* init to default values */
            fw_dsrds_lane_config.MediaType = 0;
            fw_lane_config.MediaType = 0;
            fw_dsrds_lane_config.DfeOn = 0;
            fw_lane_config.DfeOn = 1;
            fw_dsrds_lane_config.LpDfeOn = 0;
            fw_lane_config.LpDfeOn = 0;

            if ((phy->chip_id == MILLENIO_CHIP_81356) || (phy->chip_id == MILLENIO_CHIP_81358) || (phy->phy_mode_reverse)) {
                PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_media_type(media_type, &fw_dsrds_lane_config.MediaType));
                PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_media_type(sys_media_type, &fw_lane_config.MediaType));
                if ((sys_media_type == millenioFirmwareMediaTypeOptics) || (sys_media_type == millenioFirmwareMediaTypePcbTrace10G)) {
                    fw_lane_config.DfeOn = 0;
                }
                if ((sys_media_type == millenioFirmwareMediaTypePcbTraceC2M) && (chip_config.host_lane.modulation == CAPI_MODULATION_NRZ)) {
                    fw_lane_config.LpDfeOn = 1;
                }
                if ((media_type == millenioFirmwareMediaTypePcbTraceC2M) && (chip_config.line_lane.modulation == CAPI_MODULATION_PAM4)) {
                    fw_dsrds_lane_config.LpDfeOn = 1;
                }
            } else {
                PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_media_type(media_type, &fw_lane_config.MediaType));
                PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_media_type(sys_media_type, &fw_dsrds_lane_config.MediaType));
                if ((media_type == millenioFirmwareMediaTypeOptics) || (media_type == millenioFirmwareMediaTypePcbTrace10G)) {
                    fw_lane_config.DfeOn = 0;
                }
                if ((media_type == millenioFirmwareMediaTypePcbTraceC2M) && (chip_config.host_lane.modulation == CAPI_MODULATION_NRZ)) {
                        fw_lane_config.LpDfeOn = 1;
                }
                if ((sys_media_type == millenioFirmwareMediaTypePcbTraceC2M) && (chip_config.line_lane.modulation == CAPI_MODULATION_PAM4)) {
                    fw_dsrds_lane_config.LpDfeOn = 1;
                }
            }
            if ((phy->chip_id == MILLENIO_CHIP_81356) || (phy->chip_id == MILLENIO_CHIP_81358) || (phy->phy_mode_reverse)) {
                PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_dsrds_firmware_lane_config_set(phy, fw_dsrds_lane_config));
                PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_firmware_lane_config_set(&loc_phy, fw_lane_config));
            } else {
                PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_firmware_lane_config_set(phy, fw_lane_config));
                PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_dsrds_firmware_lane_config_set(&loc_phy, fw_dsrds_lane_config));
            }
        }
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_interface_config_get(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_inf_config_t *mode_config)
{
    uint32_t intf_mask = 0;
    millenio_phy_access_t loc_phy;
    capi_phy_info_t phy_info;
    capi_config_info_t chip_config;
    millenio_device_aux_modes_t *aux_mode;
    phymod_firmware_lane_config_t fw_lane_config;
    phymod_dsrds_firmware_lane_config_t fw_dsrds_lane_config;

    PHYMOD_MEMSET(&loc_phy, 0, sizeof(millenio_phy_access_t));
    PHYMOD_MEMCPY(&loc_phy, phy, sizeof(millenio_phy_access_t));
    PHYMOD_MEMSET(&chip_config, 0, sizeof(capi_config_info_t));
    PHYMOD_MEMSET(&fw_lane_config, 0, sizeof(phymod_firmware_lane_config_t));
    PHYMOD_MEMSET(&fw_dsrds_lane_config, 0, sizeof(phymod_dsrds_firmware_lane_config_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    if (mode_config->device_aux_modes == NULL) {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("device_aux_modes should not be null..\n"));
    }
    aux_mode = (millenio_device_aux_modes_t *)mode_config->device_aux_modes;
    if (phy_info.core_ip == CORE_IP_LW) {
        chip_config.line_lane.lane_mask = phy->access.lane_mask;
#ifdef PHYMOD_MILLENIOB_SUPPORT
        if ((phy->chip_id == MILLENIO_CHIP_81356) && (phy->phymod_lanemask & 0xFF) && (phy->phymod_lanemask & 0xFF00)) {
            chip_config.other_die_line_lanemask = phy->die_nu ? (phy->phymod_lanemask & 0xFF) : ((phy->phymod_lanemask >> 8) & 0xFF);
        }
#endif
    } else {
        chip_config.host_lane.lane_mask = phy->access.lane_mask;
#ifdef PHYMOD_MILLENIOB_SUPPORT
        if ((phy->chip_id == MILLENIO_CHIP_81356) && (phy->phymod_lanemask & 0xFF) && (phy->phymod_lanemask & 0xFF00)) {
            chip_config.other_die_line_lanemask = phy->die_nu ? (phy->phymod_lanemask & 0xFF) : ((phy->phymod_lanemask >> 8) & 0xFF);
        }
#endif
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_config(&phy_info, &chip_config));
    if (chip_config.func_mode == 0) {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid config mode. Mode config get should be called only after mode config set on line side.\n"));
    }

    aux_mode->hitless_mux_mode = chip_config.hitless_mux_mode;
#ifdef PHYMOD_MILLENIOB_SUPPORT
    aux_mode->hybrid_port_mode = chip_config.hybrid_port_mode;
#endif
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_port_speed(chip_config.func_mode, &mode_config->data_rate));
    if (phy_info.core_ip == CORE_IP_LW) {
        PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_fec_type(chip_config.line_lane.fec_type, &aux_mode->fec_type));
        PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_lane_modulation(chip_config.line_lane.modulation, &aux_mode->modulation_mode));
        PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_lane_data_rate(chip_config.line_lane.data_rate, &aux_mode->lane_data_rate));
    } else {
        PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_fec_type(chip_config.host_lane.fec_type, &aux_mode->fec_type));
        PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_lane_modulation(chip_config.host_lane.modulation, &aux_mode->modulation_mode));
        PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_lane_data_rate(chip_config.host_lane.data_rate, &aux_mode->lane_data_rate));
    }

    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_ref_clk(chip_config.ref_clk, &mode_config->ref_clock));
    if ((phy->chip_id == MILLENIO_CHIP_81356) || (phy->chip_id == MILLENIO_CHIP_81358) || (phy->phy_mode_reverse)) {
        loc_phy.port_loc = phymodPortLocLine;
    } else {
        loc_phy.port_loc = phymodPortLocSys;
    }
    if (phy_info.core_ip == CORE_IP_LW) {
        PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_dsrds_firmware_lane_config_get(phy, &fw_dsrds_lane_config));
        if (fw_dsrds_lane_config.MediaType == phymodFirmwareMediaTypePcbTraceBackPlane) {
            mode_config->interface_type = phymodInterfaceKR;
        } else if (fw_dsrds_lane_config.MediaType == phymodFirmwareMediaTypeCopperCable) {
            mode_config->interface_type = phymodInterfaceCR;
        } else if (fw_dsrds_lane_config.MediaType == phymodFirmwareMediaTypeOptics) {
            mode_config->interface_type = phymodInterfaceLR;
        } else {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid media type = %d\n", fw_dsrds_lane_config.MediaType));
        }
        if (fw_dsrds_lane_config.MediaType == phymodFirmwareMediaTypePcbTraceBackPlane) {
            loc_phy.access.lane_mask = 0xF0; /* This mask setting required to read the LW Registers */
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x58006184, &intf_mask));
            if (intf_mask & phy->access.lane_mask) {
                mode_config->interface_type = phymodInterfaceAUI_C2C;
            }
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x5800A184, &intf_mask));
            if (intf_mask & phy->access.lane_mask) {
                mode_config->interface_type = phymodInterfaceAUI_C2M;
            }
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x5800E184, &intf_mask));
        if (intf_mask & phy->access.lane_mask) {
            mode_config->interface_type = phymodInterfaceXFI;
        }
        }
    } else {
        PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_firmware_lane_config_get(phy, &fw_lane_config));
        if (fw_lane_config.MediaType == phymodFirmwareMediaTypePcbTraceBackPlane) {
            mode_config->interface_type = phymodInterfaceKR;
        } else if (fw_lane_config.MediaType == phymodFirmwareMediaTypeCopperCable) {
            mode_config->interface_type = phymodInterfaceCR;
        } else if (fw_lane_config.MediaType == phymodFirmwareMediaTypeOptics) {
            mode_config->interface_type = phymodInterfaceLR;
        } else {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid media type = %d\n", fw_lane_config.MediaType));
        }
        if (fw_lane_config.MediaType == phymodFirmwareMediaTypePcbTraceBackPlane) {
            loc_phy.access.lane_mask = 0xF; /* This mask setting required to read the LW Registers */
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x5800A184, &intf_mask));
            if (intf_mask & phy->access.lane_mask) {
                mode_config->interface_type = phymodInterfaceAUI_C2C;
            }
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x5800E184, &intf_mask));
            if (intf_mask & phy->access.lane_mask) {
                mode_config->interface_type = phymodInterfaceAUI_C2M;
            }
            loc_phy.access.lane_mask = 0xF0; /* This mask setting required to read the LW Registers */
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_reg_read(&loc_phy, 0x58002184, &intf_mask));
            if (intf_mask & phy->access.lane_mask) {
                mode_config->interface_type = phymodInterfaceXFI;
            }
        }
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_polarity_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_polarity_t* polarity)
{
    capi_phy_info_t phy_info;
    capi_polarity_info_t polarity_info;
    uint8_t lane = 0;
    int max_lanes = _plp_millenio_get_max_lanes(phy);

    PHYMOD_DEBUG_INFO(("tx_polarity = 0x%x rx_polarity = 0x%x\n", polarity->tx_polarity, polarity->rx_polarity));
    PHYMOD_MEMSET(&polarity_info, 0, sizeof(capi_polarity_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    for (lane = 0; lane < max_lanes; lane++) {
        if (phy->access.lane_mask & (0x01 << lane)) {
            phy_info.lane_mask = (0x01 << lane);
            if (phy_info.core_ip == CORE_IP_CLIENT) {
                polarity_info.polarity = ((polarity->rx_polarity & (0x01 << lane)) ? 1 : 0);
                polarity_info.direction = DIR_EGRESS;
                PHYMOD_DEBUG_INFO(("RX polarity = 0x%x Direction = %d\n", polarity_info.polarity, polarity_info.direction));
                PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_polarity(&phy_info, &polarity_info));

                polarity_info.polarity = ((polarity->tx_polarity & (0x01 << lane)) ? 1 : 0);
                polarity_info.direction = DIR_INGRESS;
                PHYMOD_DEBUG_INFO(("TX polarity = 0x%x Direction = %d\n", polarity_info.polarity, polarity_info.direction));
                PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_polarity(&phy_info, &polarity_info));
            } else if (phy_info.core_ip == CORE_IP_LW) {
                polarity_info.polarity = ((polarity->rx_polarity & (0x01 << lane)) ? 1 : 0);
                polarity_info.direction = DIR_INGRESS;
                PHYMOD_DEBUG_INFO(("RX polarity = 0x%x Direction = %d\n", polarity_info.polarity, polarity_info.direction));
                PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_polarity(&phy_info, &polarity_info));

                polarity_info.polarity = ((polarity->tx_polarity & (0x01 << lane)) ? 1 : 0);
                polarity_info.direction = DIR_EGRESS;
                PHYMOD_DEBUG_INFO(("TX polarity = 0x%x Direction = %d\n", polarity_info.polarity, polarity_info.direction));
                PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_polarity(&phy_info, &polarity_info));
            }
        }
    }

    return PHYMOD_E_NONE;
}


int _plp_millenio_phy_polarity_get(const millenio_phy_access_t* phy, plp_millenio_phymod_polarity_t* polarity)
{
    capi_phy_info_t phy_info;
    capi_polarity_info_t polarity_info;
    uint8_t lane = 0;
    int max_lanes = _plp_millenio_get_max_lanes(phy);

    PHYMOD_MEMSET(&polarity_info, 0, sizeof(capi_polarity_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    polarity->rx_polarity = 0;
    polarity->tx_polarity = 0;

    for (lane = 0; lane < max_lanes; lane++) {
        if (phy->access.lane_mask & (0x01 << lane)) {
            phy_info.lane_mask = (0x01 << lane);
            if (phy_info.core_ip == CORE_IP_CLIENT) {
                polarity_info.direction = DIR_EGRESS;
                PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_polarity(&phy_info, &polarity_info));
                PHYMOD_DEBUG_INFO(("RX polarity = %d direction = %d\n", polarity_info.polarity, polarity_info.direction));
                if (polarity_info.polarity) {
                    polarity->rx_polarity |= (0x01 << lane);
                }
                PHYMOD_DEBUG_INFO(("rx_polarity = 0x%x lane_mask = %d\n", polarity->rx_polarity, phy_info.lane_mask));

                polarity_info.direction = DIR_INGRESS;
                PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_polarity(&phy_info, &polarity_info));
                PHYMOD_DEBUG_INFO(("TX polarity = %d direction = %d\n", polarity_info.polarity, polarity_info.direction));
                if (polarity_info.polarity) {
                    polarity->tx_polarity |= (0x01 << lane);
                }
                PHYMOD_DEBUG_INFO(("tx_polarity = 0x%x lane_mask = %d\n", polarity->tx_polarity, phy_info.lane_mask));
            } else if (phy_info.core_ip == CORE_IP_LW) {
                polarity_info.direction = DIR_INGRESS;
                PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_polarity(&phy_info, &polarity_info));
                PHYMOD_DEBUG_INFO(("RX polarity = %d direction = %d\n", polarity_info.polarity, polarity_info.direction));
                if (polarity_info.polarity) {
                    polarity->rx_polarity |= (0x01 << lane);
                }
                PHYMOD_DEBUG_INFO(("rx_polarity = 0x%x lane_mask = %d\n", polarity->rx_polarity, phy_info.lane_mask));

                polarity_info.direction = DIR_EGRESS;
                PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_polarity(&phy_info, &polarity_info));
                PHYMOD_DEBUG_INFO(("TX polarity = %d direction = %d\n", polarity_info.polarity, polarity_info.direction));
                if (polarity_info.polarity) {
                    polarity->tx_polarity |= (0x01 << lane);
                }
                PHYMOD_DEBUG_INFO(("tx_polarity = 0x%x lane_mask = %d\n", polarity->tx_polarity, phy_info.lane_mask));
            }
        }
    }
    PHYMOD_DEBUG_INFO(("tx_polarity = 0x%x rx_polarity = 0x%x\n", polarity->tx_polarity, polarity->rx_polarity));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_power_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_phy_power_t* power)
{
    capi_phy_info_t phy_info;
    capi_phy_power_t capi_power_info;

    PHYMOD_DEBUG_INFO(("power->tx = %d power->rx = %d\n", power->tx, power->rx));
    PHYMOD_MEMSET(&capi_power_info, 0, sizeof(capi_phy_power_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_power(power, &capi_power_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_phy_power(&phy_info, &capi_power_info));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_power_get(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_power_t* power)
{
    capi_phy_info_t phy_info;
    capi_phy_power_t capi_power_info;

    PHYMOD_MEMSET(&capi_power_info, 0, sizeof(capi_phy_power_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_phy_power(&phy_info, &capi_power_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_power(&capi_power_info, power));
    PHYMOD_DEBUG_INFO(("power->tx = %d power->rx = %d\n", power->tx, power->rx));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_loopback_set(const millenio_phy_access_t* phy, plp_millenio_phymod_loopback_mode_t loopback, uint32_t enable)
{
    capi_phy_info_t phy_info;
    capi_loopback_t loopback_info;
    plp_millenio_phymod_loopback_mode_t lpbk = phymodLoopbackGlobal;

    PHYMOD_DEBUG_INFO(("loopback = %d enable = %d\n", loopback, enable));
    PHYMOD_MEMSET(&loopback_info, 0, sizeof(capi_loopback_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_CLIENT) {
        if ((loopback == phymodLoopbackGlobalPMD) || (loopback == phymodLoopbackGlobal)) {
            lpbk = phymodLoopbackSysGlobalPMD;
        } else if(loopback == phymodLoopbackRemotePMD) {
            lpbk = phymodLoopbackSysRemotePMD;
        }
    } else {
        lpbk = loopback;
    }
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_loopback(lpbk, &loopback_info.mode));
    loopback_info.enable = enable;
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_loopback(&phy_info, &loopback_info));

    return PHYMOD_E_NONE;
}


int _plp_millenio_phy_loopback_get(const millenio_phy_access_t* phy, plp_millenio_phymod_loopback_mode_t loopback, uint32_t *enable)
{
    capi_phy_info_t phy_info;
    capi_loopback_t loopback_info;
    plp_millenio_phymod_loopback_mode_t lpbk = phymodLoopbackGlobal;

    PHYMOD_DEBUG_INFO(("loopback = %d\n", loopback));
    PHYMOD_MEMSET(&loopback_info, 0, sizeof(capi_loopback_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_CLIENT) {
        if ((loopback == phymodLoopbackGlobalPMD) || (loopback == phymodLoopbackGlobal)) {
            lpbk = phymodLoopbackSysGlobalPMD;
        } else if(loopback == phymodLoopbackRemotePMD) {
            lpbk = phymodLoopbackSysRemotePMD;
        }
    } else {
        lpbk = loopback;
    }
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_loopback(lpbk, &loopback_info.mode));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_loopback(&phy_info, &loopback_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_loopback(loopback_info.mode, &loopback));
    *enable = loopback_info.enable;
    PHYMOD_DEBUG_INFO(("loopback = %d enable = %d\n", loopback, *enable));

    return PHYMOD_E_NONE;
}


int _plp_millenio_phy_link_status_get(const millenio_phy_access_t* phy, uint32_t* link_status)
{
    capi_phy_info_t phy_info;
    capi_lane_status_info_t lane_status_info;
    uint8_t link_sts = 0;

    PHYMOD_MEMSET(&lane_status_info, 0, sizeof(capi_lane_status_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_lane_cdr_lock_status(&phy_info, &link_sts));
    *link_status = link_sts;
    PHYMOD_DEBUG_INFO(("link_status = %d\n", *link_status));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_rx_pmd_locked_get(const millenio_phy_access_t* phy, uint32_t* rx_pmd_locked)
{
    capi_phy_info_t phy_info;
    capi_lane_status_info_t lane_status_info;
    uint8_t rx_pmd = 0;

    PHYMOD_MEMSET(&lane_status_info, 0, sizeof(capi_lane_status_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_lane_cdr_lock_status(&phy_info, &rx_pmd));
    PHYMOD_DEBUG_INFO(("rx_pmd_locked = %d\n", *rx_pmd_locked));
    *rx_pmd_locked = rx_pmd;

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_reg_read(const millenio_phy_access_t* phy, uint32_t reg_addr, uint32_t* val)
{
    capi_phy_info_t phy_info;
    capi_reg_info_t reg_info;

    PHYMOD_MEMSET(&reg_info, 0, sizeof(capi_reg_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    reg_info.reg_address = reg_addr;
    reg_info.content = 0x0;
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_read_register(&phy_info, &reg_info));
    *val = reg_info.content;
    PHYMOD_DEBUG_INFO(("reg_addr = 0x%x val = 0x%x\n", reg_addr, *val));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_reg_write(const millenio_phy_access_t* phy, uint32_t reg_addr, uint32_t val)
{
    capi_phy_info_t phy_info;
    capi_reg_info_t reg_info;

    PHYMOD_MEMSET(&reg_info, 0, sizeof(capi_reg_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    reg_info.reg_address = reg_addr;
    reg_info.content = (uint16_t)val;
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_write_register(&phy_info, &reg_info));
    PHYMOD_DEBUG_INFO(("reg_addr = 0x%x val = 0x%x\n", reg_addr, val));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_irq_status_dump(const millenio_phy_access_t* phy)
{
    capi_phy_info_t phy_info;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    /* IRQ Dump 81356 */
    if ((phy->phy_mode_reverse) || (phy->chip_id == MILLENIO_CHIP_81356) || (phy->chip_id == MILLENIO_CHIP_81358)) {
        plp_millenio_capi_get_allports_irq_dump_info(&phy_info, DIR_BOTH, 0);
    } else {
        plp_millenio_capi_get_allports_irq_dump_info(&phy_info, DIR_BOTH, 1);
    }

    return PHYMOD_E_NONE;
}


int _plp_millenio_phy_status_dump(const millenio_phy_access_t* phy)
{
    capi_phy_info_t phy_info;
    capi_dsc_dump_cfg_t dsc_dump_cfg;

    PHYMOD_DEBUG_INFO(("flags = 0x%x\n", phy->access.flags));
    PHYMOD_MEMSET(&dsc_dump_cfg, 0, sizeof(capi_dsc_dump_cfg_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    /* Status dump flags
     * No falgs = Default output
     * 0x8 = Core and Lane state information
     * 0x10 = Chip config
     * 0x20 = Core and Lane config
     * 0x40 = CHIP DSC Dump
     * 0x80 = Serdes Diag and Reg Dump
     * 0x100 = Event and UC info
     */

    if (phy->access.flags & MILLENIO_CHIP_DUMP) { /* Chip config */
        /* Config dump */
        phy_info.core_ip = CORE_IP_ALL;
        PHYMOD_DIAG_OUT(("****************** CHIP Configuration************************\n"));
        plp_millenio_capi_display_config(&phy_info, CAPI_DISPLAY_CFG_LEVEL_1);
        PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_port_loc(phy, &phy_info.core_ip, phy->chip_id));
    }

    if (phy_info.core_ip == CORE_IP_CLIENT) {
        if (phy->access.flags & MILLENIO_INTERNAL_DUMP) { /* Core and Lane state */
            plp_millenio_capi_display_core_state(&phy_info);
            plp_millenio_capi_display_lane_state(&phy_info);
            plp_millenio_capi_display_diag_data(&phy_info, CAPI_DIAG_INTERNAL);
        } else if (phy->access.flags & MILLENIO_DUMP_L1) {
            plp_millenio_capi_display_diag_data(&phy_info, CAPI_DIAG_LEVEL_1);
            _plp_millenio_phy_irq_status_dump(phy);
        } else if (phy->access.flags & MILLENIO_DUMP_L2) {
            plp_millenio_capi_display_diag_data(&phy_info, CAPI_DIAG_LEVEL_2);
        } else if (phy->access.flags & MILLENIO_DUMP_L3) {
            plp_millenio_capi_display_diag_data(&phy_info, CAPI_DIAG_LEVEL_3);
        } else {
            plp_millenio_capi_display_diag_data(&phy_info, CAPI_DIAG_MINIMAL);
        }
    } else {
        if (phy->access.flags & MILLENIO_INTERNAL_DUMP) {
            PHYMOD_DEBUG_INFO(("Line Wrapper side status dump is not available for flag = 0x%x\n", (phy->access.flags & MILLENIO_INTERNAL_DUMP)));
        } else if (phy->access.flags & MILLENIO_DUMP_L1) {
            plp_millenio_capi_display_config(&phy_info, CAPI_DISPLAY_CFG_LEVEL_1);
            _plp_millenio_phy_irq_status_dump(phy);
        } else if (phy->access.flags & MILLENIO_DUMP_L2) {
            plp_millenio_capi_display_config(&phy_info, CAPI_DISPLAY_CFG_LEVEL_2);
        } else if (phy->access.flags & MILLENIO_DUMP_L3) {
            plp_millenio_capi_display_config(&phy_info, CAPI_DISPLAY_CFG_LEVEL_3);
        } else {
            plp_millenio_capi_display_config(&phy_info, CAPI_DISPLAY_CFG_LEVEL_1);
        }
    }
    if (phy->access.flags & MILLENIO_CORE_LANE_DUMP) { /* Core and Lane config */
        plp_millenio_capi_display_config(&phy_info, CAPI_DISPLAY_CFG_LEVEL_2);
        _plp_millenio_phy_irq_status_dump(phy);
    }
    if (phy->access.flags & MILLENIO_DSC_DUMP) { /* CHIP DSC Dump */
        /* DSC Dump */
        dsc_dump_cfg.dump_filter = CAPI_DSC_DUMP_REGS | CAPI_DSC_DUMP_PROFILES | CAPI_DSC_DUMP_DIAG | CAPI_DSC_DUMP_TRACEBUF;
        plp_millenio_capi_dsc_dump(&phy_info, &dsc_dump_cfg);
    }
    if (phy->access.flags & MILLENIO_DIAG_REG_DUMP) { /* Serdes Diag and Reg Dump */
        if (phy_info.core_ip == CORE_IP_CLIENT) {
            plp_millenio_capi_display_diag_data(&phy_info, CAPI_DIAG_LANE | CAPI_DIAG_CORE | CAPI_DIAG_REG_CORE | CAPI_DIAG_REG_LANE | CAPI_DIAG_LANE_DEBUG);
        } else {
            PHYMOD_DEBUG_INFO(("Line Wrapper side status dump is not available for flag = 0x%x\n", (phy->access.flags & MILLENIO_DIAG_REG_DUMP)));
        }
    }
    if (phy->access.flags & MILLENIO_EVENT_UC_DUMP) { /* Event and UC info */
        if (phy_info.core_ip == CORE_IP_CLIENT) {
            plp_millenio_capi_display_diag_data(&phy_info, CAPI_DIAG_EVENT |  CAPI_DIAG_UC_CORE | CAPI_DIAG_UC_LANE);
        } else {
            PHYMOD_DEBUG_INFO(("Line Wrapper side status dump is not available for flag = 0x%x\n", (phy->access.flags & MILLENIO_EVENT_UC_DUMP)));
        }
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_pam4_tx_set(const millenio_phy_access_t* phy, const phymod_pam4_tx_t* tx)
{
    capi_phy_info_t phy_info;
    capi_tx_info_t tx_info;

    PHYMOD_MEMSET(&tx_info, 0, sizeof(capi_tx_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    /* TX Get called before TX Set */
    switch (tx->serdes_tx_tap_mode) {
        case phymodTxTapModeNRZ_LP_3TAP:   /* NRZ LP 3Taps */
            tx_info.enable_taps = CAPI_NRZ_LP_3TAP;
        break;
        case phymodTxTapModeNRZ_6TAP:      /* NRZ 6Taps */
            tx_info.enable_taps = CAPI_NRZ_6TAP;
        break;
        case phymodTxTapModePAM4_LP_3TAP:  /* PAM4 LP 3Taps */
            tx_info.enable_taps = CAPI_PAM4_LP_3TAP;
        break;
        case phymodTxTapModePAM4_6TAP:     /* PAM4 6Taps */
            tx_info.enable_taps = CAPI_PAM4_6TAP;
        break;
        default:
           PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid serdes tx tap mode\n"));
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_tx_info(&phy_info, &tx_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_tx_fir(tx, &tx_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_tx_info(&phy_info, &tx_info));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_pam4_tx_get(const millenio_phy_access_t* phy, phymod_pam4_tx_t* tx)
{
    capi_phy_info_t phy_info;
    capi_tx_info_t tx_info;

    PHYMOD_MEMSET(&tx_info, 0, sizeof(capi_tx_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    switch (tx->serdes_tx_tap_mode) {
        case phymodTxTapModeNRZ_LP_3TAP:   /* NRZ LP 3Taps */
            tx_info.enable_taps = CAPI_NRZ_LP_3TAP;
        break;
        case phymodTxTapModeNRZ_6TAP:      /* NRZ 6Taps */
            tx_info.enable_taps = CAPI_NRZ_6TAP;
        break;
        case phymodTxTapModePAM4_LP_3TAP:  /* PAM4 LP 3Taps */
            tx_info.enable_taps = CAPI_PAM4_LP_3TAP;
        break;
        case phymodTxTapModePAM4_6TAP:     /* PAM4 6Taps */
            tx_info.enable_taps = CAPI_PAM4_6TAP;
        break;
        default:
           PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid serdes tx tap mode\n"));
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_tx_info(&phy_info, &tx_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_tx_fir(&tx_info, tx));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_rx_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_rx_t* rx)
{
    capi_phy_info_t phy_info;
    capi_rx_info_t rx_info;
    int i = 0;

    PHYMOD_MEMSET(&rx_info, 0, sizeof(capi_rx_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    PHYMOD_MEMCPY(&rx_info.vga, &rx->vga, sizeof(capi_value_override_t));
    PHYMOD_MEMCPY(&rx_info.peaking_filter, &rx->peaking_filter, sizeof(capi_value_override_t));
    PHYMOD_MEMCPY(&rx_info.low_freq_peaking_filter, &rx->low_freq_peaking_filter, sizeof(capi_value_override_t));
    PHYMOD_MEMCPY(&rx_info.high_freq_peaking_filter, &rx->high_freq_peaking_filter, sizeof(capi_value_override_t));
    PHYMOD_MEMCPY(&rx_info.ffe1, &rx->ffe1, sizeof(capi_value_override_t));
    PHYMOD_MEMCPY(&rx_info.ffe2, &rx->ffe2, sizeof(capi_value_override_t));
    rx_info.rx_adaptation_on = rx->rx_adaptation_on;
    rx_info.num_of_dfe_taps = rx->num_of_dfe_taps;
    for (i = 0; i < rx->num_of_dfe_taps; i++){
        rx_info.dfe[i].value = rx->dfe[i].value;
        rx_info.dfe[i].enable = rx->dfe[i].enable;
    }

    PHYMOD_DEBUG_INFO(("vga.enable = %d    vga.value = %d \n", rx_info.vga.enable, rx_info.vga.value));
    PHYMOD_DEBUG_INFO(("rx_ptr->num_of_dfe_taps = %d \n", rx_info.num_of_dfe_taps));
    PHYMOD_DEBUG_INFO(("peaking_filter.enable = %d    peaking_filter.value = %d \n", rx_info.peaking_filter.enable, rx_info.peaking_filter.value));
    PHYMOD_DEBUG_INFO(("low_freq_peaking_filter.enable = %d    low_freq_peaking_filter.value = %d \n", rx_info.low_freq_peaking_filter.enable, rx_info.low_freq_peaking_filter.value));
    PHYMOD_DEBUG_INFO(("rx_ptr->rx_adaptation_on = %d \n", rx_info.rx_adaptation_on));
    PHYMOD_DEBUG_INFO(("high_freq_peaking_filter.enable = %d    high_freq_peaking_filter.value = %d \n", rx_info.low_freq_peaking_filter.enable, rx_info.low_freq_peaking_filter.value));
    PHYMOD_DEBUG_INFO(("ffe1.enable = %d    ffe1.value = %d \n", rx_info.ffe1.enable, rx_info.ffe1.value));
    PHYMOD_DEBUG_INFO(("ffe2.enable = %d    ffe2.value = %d \n", rx_info.ffe2.enable, rx_info.ffe2.value));
    PHYMOD_DEBUG_INFO(("dfe[0].enable = %d  dfe[0].value = %d \n", rx_info.dfe[0].enable, rx_info.dfe[0].value));
    PHYMOD_DEBUG_INFO(("dfe[1].enable = %d  dfe[1].value = %d \n", rx_info.dfe[1].enable, rx_info.dfe[1].value));

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_rx_info(&phy_info, &rx_info));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_rx_get(const millenio_phy_access_t* phy, plp_millenio_phymod_rx_t* rx)
{
    capi_phy_info_t phy_info;
    capi_rx_info_t rx_info;
    int i = 0;

    PHYMOD_MEMSET(&rx_info, 0, sizeof(capi_rx_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_rx_info(&phy_info, &rx_info));

    PHYMOD_MEMCPY(&rx->vga, &rx_info.vga, sizeof(capi_value_override_t));
    PHYMOD_MEMCPY(&rx->peaking_filter, &rx_info.peaking_filter, sizeof(capi_value_override_t));
    PHYMOD_MEMCPY(&rx->low_freq_peaking_filter, &rx_info.low_freq_peaking_filter, sizeof(capi_value_override_t));
    PHYMOD_MEMCPY(&rx->high_freq_peaking_filter, &rx_info.high_freq_peaking_filter, sizeof(capi_value_override_t));
    PHYMOD_MEMCPY(&rx->ffe1, &rx_info.ffe1, sizeof(capi_value_override_t));
    PHYMOD_MEMCPY(&rx->ffe2, &rx_info.ffe2, sizeof(capi_value_override_t));
    rx->rx_adaptation_on = rx_info.rx_adaptation_on;
    rx->num_of_dfe_taps = rx_info.num_of_dfe_taps;
    for (i = 0; i < rx->num_of_dfe_taps; i++){
        rx->dfe[i].value = rx_info.dfe[i].value;
    }

    PHYMOD_DEBUG_INFO(("vga.enable = %d    vga.value = %d \n", rx_info.vga.enable, rx_info.vga.value));
    PHYMOD_DEBUG_INFO(("rx_ptr->num_of_dfe_taps = %d \n", rx_info.num_of_dfe_taps));
    PHYMOD_DEBUG_INFO(("peaking_filter.enable = %d    peaking_filter.value = %d \n", rx_info.peaking_filter.enable, rx_info.peaking_filter.value));
    PHYMOD_DEBUG_INFO(("low_freq_peaking_filter.enable = %d    low_freq_peaking_filter.value = %d \n", rx_info.low_freq_peaking_filter.enable, rx_info.low_freq_peaking_filter.value));
    PHYMOD_DEBUG_INFO(("rx_ptr->rx_adaptation_on = %d \n", rx_info.rx_adaptation_on));
    PHYMOD_DEBUG_INFO(("high_freq_peaking_filter.enable = %d    high_freq_peaking_filter.value = %d \n", rx_info.low_freq_peaking_filter.enable, rx_info.low_freq_peaking_filter.value));
    PHYMOD_DEBUG_INFO(("ffe1.enable = %d    ffe1.value = %d \n", rx_info.ffe1.enable, rx_info.ffe1.value));
    PHYMOD_DEBUG_INFO(("ffe2.enable = %d    ffe2.value = %d \n", rx_info.ffe2.enable, rx_info.ffe2.value));
    PHYMOD_DEBUG_INFO(("dfe[0].enable = %d  dfe[0].value = %d \n", rx_info.dfe[0].enable, rx_info.dfe[0].value));
    PHYMOD_DEBUG_INFO(("dfe[1].enable = %d  dfe[1].value = %d \n", rx_info.dfe[1].enable, rx_info.dfe[1].value));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_tx_lane_control_set(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_tx_lane_control_t tx_control)
{
    capi_phy_info_t phy_info;
    capi_lane_ctrl_info_t lane_ctrl_info;

    PHYMOD_DEBUG_INFO(("tx_control = %d\n", tx_control));
    PHYMOD_MEMSET(&lane_ctrl_info, 0, sizeof(capi_lane_ctrl_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_LW) {
        lane_ctrl_info.direction = DIR_EGRESS;
    } else {
        lane_ctrl_info.direction = DIR_INGRESS;
    }
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_tx_lane_control(&tx_control, &lane_ctrl_info.lane_ctrl));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_lane_ctrl_info(&phy_info, &lane_ctrl_info));

    return PHYMOD_E_NONE;
}


int _plp_millenio_phy_tx_lane_control_get(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_tx_lane_control_t *tx_control)
{
    capi_phy_info_t phy_info;
    capi_lane_ctrl_info_t lane_ctrl_info;

    PHYMOD_DEBUG_INFO(("tx_control = %d\n", *tx_control));
    PHYMOD_MEMSET(&lane_ctrl_info, 0, sizeof(capi_lane_ctrl_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_LW) {
        lane_ctrl_info.direction = DIR_EGRESS;
    } else {
        lane_ctrl_info.direction = DIR_INGRESS;
    }
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_tx_lane_control(tx_control, &lane_ctrl_info.lane_ctrl));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_lane_ctrl_info(&phy_info, &lane_ctrl_info));
    if (*tx_control == phymodTxSquelchOn) {
        *tx_control = lane_ctrl_info.yes_or_nob ? phymodTxSquelchOn : phymodTxSquelchOff;
    } else if (*tx_control == phymodTxSquelchOff) {
        *tx_control = lane_ctrl_info.yes_or_nob ? phymodTxSquelchOff : phymodTxSquelchOn;
    } else {
        *tx_control = phymodTxReset;
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_rx_lane_control_set(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_rx_lane_control_t rx_control)
{
    capi_phy_info_t phy_info;
    capi_lane_ctrl_info_t lane_ctrl_info;

    PHYMOD_DEBUG_INFO(("rx_control = %d\n", rx_control));
    PHYMOD_MEMSET(&lane_ctrl_info, 0, sizeof(capi_lane_ctrl_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_LW) {
        lane_ctrl_info.direction = DIR_INGRESS;
    } else {
        lane_ctrl_info.direction = DIR_EGRESS;
    }
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_rx_lane_control(&rx_control, &lane_ctrl_info.lane_ctrl));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_lane_ctrl_info(&phy_info, &lane_ctrl_info));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_rx_lane_control_get(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_rx_lane_control_t *rx_control)
{
    capi_phy_info_t phy_info;
    capi_lane_ctrl_info_t lane_ctrl_info;

    PHYMOD_DEBUG_INFO(("rx_control = %d\n", *rx_control));
    PHYMOD_MEMSET(&lane_ctrl_info, 0, sizeof(capi_lane_ctrl_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_LW) {
        lane_ctrl_info.direction = DIR_INGRESS;
    } else {
        lane_ctrl_info.direction = DIR_EGRESS;
    }
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_rx_lane_control(rx_control, &lane_ctrl_info.lane_ctrl));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_lane_ctrl_info(&phy_info, &lane_ctrl_info));
    if (*rx_control == phymodRxSquelchOn) {
        *rx_control = lane_ctrl_info.yes_or_nob ? phymodRxSquelchOn : phymodRxSquelchOff;
    } else if (*rx_control == phymodRxSquelchOff) {
        *rx_control = lane_ctrl_info.yes_or_nob ? phymodRxSquelchOff : phymodRxSquelchOn;
    } else {
        *rx_control = phymodRxReset;
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_firmware_lane_config_set(const millenio_phy_access_t* phy, phymod_firmware_lane_config_t fw_lane_config)
{
    capi_phy_info_t phy_info;
    capi_fw_lane_config_t lane_config;

    PHYMOD_MEMSET(&lane_config, 0, sizeof(capi_fw_lane_config_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_LW) {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, (_PHYMOD_MSG("API support is not available")));
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_fw_lane_config(&phy_info, &lane_config));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_fw_lane_config(fw_lane_config, &lane_config));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_fw_lane_config(&phy_info, &lane_config));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_firmware_lane_config_get(const millenio_phy_access_t* phy, phymod_firmware_lane_config_t* fw_lane_config)
{
    capi_phy_info_t phy_info;
    capi_fw_lane_config_t lane_config;

    PHYMOD_MEMSET(&lane_config, 0, sizeof(capi_fw_lane_config_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_LW) {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, (_PHYMOD_MSG("API support is not available")));
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_fw_lane_config(&phy_info, &lane_config));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_fw_lane_config(&lane_config, fw_lane_config));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_dsrds_firmware_lane_config_set(const millenio_phy_access_t* phy, phymod_dsrds_firmware_lane_config_t fw_lane_config)
{
    capi_phy_info_t phy_info;
    capi_fw_lane_config_t lane_config;
    capi_rx_info_t rx_info;

    PHYMOD_MEMSET(&lane_config, 0, sizeof(capi_fw_lane_config_t));
    PHYMOD_MEMSET(&rx_info, 0, sizeof(capi_rx_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_CLIENT) {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, (_PHYMOD_MSG("API support is not available")));
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_fw_lane_config(&phy_info, &lane_config));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_dsrds_fw_lane_config(fw_lane_config, &lane_config));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_fw_lane_config(&phy_info, &lane_config));
    /* Rx info set called to update the below params */
    rx_info.dc_wander_mu.enable = 1;
    rx_info.dc_wander_mu.value = fw_lane_config.DcWanderMu;
    rx_info.exslicer.enable = 1;
    rx_info.exslicer.value = fw_lane_config.ExSlicer;
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_rx_info(&phy_info, &rx_info));
    PHYMOD_DEBUG_INFO(("fw_lane_config.DcWanderMu = %d\n",fw_lane_config.DcWanderMu));
    PHYMOD_DEBUG_INFO(("fw_lane_config.ExSlicer = %d\n", fw_lane_config.ExSlicer));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_dsrds_firmware_lane_config_get(const millenio_phy_access_t* phy, phymod_dsrds_firmware_lane_config_t* fw_lane_config)
{
    capi_phy_info_t phy_info;
    capi_fw_lane_config_t lane_config;
    capi_rx_info_t rx_info;

    PHYMOD_MEMSET(&lane_config, 0, sizeof(capi_fw_lane_config_t));
    PHYMOD_MEMSET(&rx_info, 0, sizeof(capi_rx_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_CLIENT) {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, (_PHYMOD_MSG("API support is not available")));
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_fw_lane_config(&phy_info, &lane_config));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_dsrds_fw_lane_config(&lane_config, fw_lane_config));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_rx_info(&phy_info, &rx_info));
    fw_lane_config->DcWanderMu = rx_info.dc_wander_mu.value;
    fw_lane_config->ExSlicer = rx_info.exslicer.value;
    PHYMOD_DEBUG_INFO(("fw_lane_config->DcWanderMu = %d\n",fw_lane_config->DcWanderMu));
    PHYMOD_DEBUG_INFO(("fw_lane_config->ExSlicer = %d\n", fw_lane_config->ExSlicer));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_reset_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_phy_reset_t* reset)
{
    capi_phy_info_t phy_info;
    capi_command_info_t cmd_info;

    PHYMOD_MEMSET(&cmd_info, 0, sizeof(capi_command_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    /* RX Reset */
    if (phy_info.core_ip == CORE_IP_LW) {
        cmd_info.type.reset.direction = DIR_INGRESS;
    } else {
        cmd_info.type.reset.direction = DIR_EGRESS;
    }
    cmd_info.command = COMMAND_TYPE_RESET;
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_reset(reset->rx, &cmd_info.type.reset.off_on));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_command_info(&phy_info, &cmd_info));

    /* TX Reset */
    if (phy_info.core_ip == CORE_IP_LW) {
        cmd_info.type.reset.direction = DIR_EGRESS;
    } else {
        cmd_info.type.reset.direction = DIR_INGRESS;
    }
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_reset(reset->tx, &cmd_info.type.reset.off_on));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_command_info(&phy_info, &cmd_info));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_reset_get(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_reset_t* reset)
{
    capi_phy_info_t phy_info;
    capi_command_info_t cmd_info;

    PHYMOD_MEMSET(&cmd_info, 0, sizeof(capi_command_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    /* RX Reset */
    if (phy_info.core_ip == CORE_IP_LW) {
        cmd_info.type.reset.direction = DIR_INGRESS;
    } else {
        cmd_info.type.reset.direction = DIR_EGRESS;
    }
    cmd_info.command = COMMAND_TYPE_RESET;
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_command_info(&phy_info, &cmd_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_phy_reset(cmd_info.type.reset.off_on, &reset->rx));

    /* TX Reset */
    if (phy_info.core_ip == CORE_IP_LW) {
        cmd_info.type.reset.direction = DIR_EGRESS;
    } else {
        cmd_info.type.reset.direction = DIR_INGRESS;
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_command_info(&phy_info, &cmd_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_phy_reset(cmd_info.type.reset.off_on, &reset->tx));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_cl72_set(const millenio_phy_access_t* phy, uint32_t cl72_en)
{
    capi_phy_info_t phy_info;
    capi_lnktrn_info_t training_info;

    PHYMOD_DEBUG_INFO(("cl72_en = 0x%x\n", cl72_en));
    PHYMOD_MEMSET(&training_info, 0, sizeof(capi_lnktrn_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_training_info(phy, cl72_en, &training_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_link_training_info(&phy_info, &training_info));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_cl72_get(const millenio_phy_access_t* phy, uint32_t* cl72_en)
{
    capi_phy_info_t phy_info;
    capi_lnktrn_info_t training_info;

    PHYMOD_MEMSET(&training_info, 0, sizeof(capi_lnktrn_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_link_training_info(&phy_info, &training_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_training_info(phy, &training_info, cl72_en));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_cl72_status_get(const millenio_phy_access_t* phy, plp_millenio_phymod_cl72_status_t* status)
{
    capi_phy_info_t phy_info;
    capi_lnktrn_status_t training_st;

    PHYMOD_MEMSET(&training_st, 0, sizeof(capi_lnktrn_status_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_link_training_status(&phy_info, &training_st));
    status->enabled = training_st.lnktrn_en;
    status->locked = training_st.lnktrn_done;
    status->locked |= (training_st.lnktrn_err << 4);
    PHYMOD_DEBUG_INFO(("training_st.lnktrn_en = %d\n",training_st.lnktrn_en));
    PHYMOD_DEBUG_INFO(("training_st.lnktrn_done = %d\n", training_st.lnktrn_done));
    PHYMOD_DEBUG_INFO(("training_st.lnktrn_err = %d\n", training_st.lnktrn_err));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_avs_config_set(const millenio_phy_access_t* phy, phymod_avs_config_t avs_config)
{
    capi_phy_info_t phy_info;
    capi_avs_mode_config_info_t capi_avs_config;

    PHYMOD_MEMSET(&capi_avs_config, 0, sizeof(capi_avs_mode_config_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_avs_config(avs_config, &capi_avs_config));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_avs_config(&phy_info, &capi_avs_config));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_avs_config_get(const millenio_phy_access_t* phy, phymod_avs_config_t* avs_config)
{
    capi_phy_info_t phy_info;
    capi_avs_mode_config_info_t capi_avs_config;

    PHYMOD_MEMSET(&capi_avs_config, 0, sizeof(capi_avs_mode_config_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_avs_config(&phy_info, &capi_avs_config));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_avs_config(capi_avs_config, avs_config));

    return PHYMOD_E_NONE;
}
int _plp_millenio_phy_avs_status_get(const millenio_phy_access_t* phy, phymod_avs_config_status_t* avs_status)
{
    capi_phy_info_t phy_info;
    capi_avs_status_t capi_avs_status;

    PHYMOD_MEMSET(&capi_avs_status, 0, sizeof(capi_avs_status_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_avs_status(&phy_info, &capi_avs_status));
    /* coverity[mixed_enums] */
    avs_status->enable = capi_avs_status.avs_enable;
    /* coverity[mixed_enums] */
    avs_status->avs_status = capi_avs_status.avs_result;
    PHYMOD_DEBUG_INFO(("avs_status->enable = %d\n",avs_status->enable));
    PHYMOD_DEBUG_INFO(("avs_status->avs_status = %d\n", avs_status->avs_status));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_pcs_status_get(const millenio_phy_access_t* phy, phymod_pcs_status_t* pcs_status)
{
    capi_phy_info_t phy_info;
    capi_config_info_t chip_config;
    capi_pcs_dump_status_t capi_pcs_dump_status;

    PHYMOD_MEMSET(&capi_pcs_dump_status, 0, sizeof(capi_pcs_dump_status_t));
    PHYMOD_MEMSET(&chip_config, 0, sizeof(capi_config_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_LW) {
        chip_config.line_lane.lane_mask = phy->access.lane_mask;
        capi_pcs_dump_status.pcs_mode = CAPI_PCS_LINE;
    } else {
        chip_config.host_lane.lane_mask = phy->access.lane_mask;
        capi_pcs_dump_status.pcs_mode = CAPI_PCS_CLIENT;
    }

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_pcs_info(&phy_info, &capi_pcs_dump_status));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_pcs_status(&capi_pcs_dump_status, pcs_status));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_pam4_fec_status_get(const millenio_phy_access_t* phy, phymod_phy_fec_dump_status_t* fec_status)
{
    capi_phy_info_t phy_info;
    capi_config_info_t chip_config;
    capi_fec_dump_status_t capi_fec_dump_status;
    phymod_fec_dump_status_t fec_dump_status;

    PHYMOD_MEMSET(&chip_config, 0, sizeof(capi_config_info_t));
    PHYMOD_MEMSET(&capi_fec_dump_status, 0, sizeof(capi_fec_dump_status_t));
    PHYMOD_MEMSET(&fec_dump_status, 0, sizeof(phymod_fec_dump_status_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_LW) {
        chip_config.line_lane.lane_mask = phy->access.lane_mask;
        capi_fec_dump_status.fec_mode = CAPI_FEC_LINE;
    } else {
        chip_config.host_lane.lane_mask = phy->access.lane_mask;
        capi_fec_dump_status.fec_mode = CAPI_FEC_CLIENT;
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_fec_info(&phy_info, &capi_fec_dump_status));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_fec_dump_status(&capi_fec_dump_status, &fec_dump_status));
    PHYMOD_MEMCPY(&fec_status->fec_dump_status, &fec_dump_status, sizeof(phymod_fec_dump_status_t));

    if (fec_status->fec_status_clear) {
        PHYMOD_DEBUG_INFO(("plp_millenio_capi_clear_fec_mon"));
        PHYMOD_IF_ERR_RETURN(plp_millenio_capi_clear_fec_mon(&phy_info, &capi_fec_dump_status));
    }

    return PHYMOD_E_NONE;
}
int _plp_millenio_phy_autoneg_ability_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_autoneg_ability_t* phymod_an_ability)
{
    capi_phy_info_t phy_info;
    capi_an_config_t an_config;
    capi_config_info_t chip_config;

    PHYMOD_MEMSET(&an_config, 0, sizeof(capi_an_config_t));
    PHYMOD_MEMSET(&chip_config, 0, sizeof(capi_config_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    an_config.an_master_lane = phymod_an_ability->an_master_lane;
#ifndef PHYMOD_MILLENIOB_SUPPORT
    an_config.an_opposite_side_cdrlock = 1;
#endif
    an_config.pause = 0;
    an_config.linkt_training_dis = phymod_an_ability->an_cl72 ? 0 : 1; /* 0- AN+LT, 1-AN only */

    if (PHYMOD_AN_CAP_SYMM_PAUSE_GET(phymod_an_ability) && !PHYMOD_AN_CAP_ASYM_PAUSE_GET(phymod_an_ability)) {
        an_config.pause = CAPI_AN73_PAUSE_1;
    }
    if (PHYMOD_AN_CAP_ASYM_PAUSE_GET(phymod_an_ability) && !PHYMOD_AN_CAP_SYMM_PAUSE_GET(phymod_an_ability)) {
        an_config.pause = CAPI_AN73_PAUSE_2;
    }
    if (PHYMOD_AN_CAP_ASYM_PAUSE_GET(phymod_an_ability) && PHYMOD_AN_CAP_SYMM_PAUSE_GET(phymod_an_ability)) {
        an_config.pause = CAPI_AN73_PAUSE_3;
    }

    /* Tech Ability to AN Mode */
    if (PHYMOD_AN_CAP_10G_KR_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_IEEE_10G_KR; /* 10G_KR */
    } else if (PHYMOD_AN_CAP_40G_KR4_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_IEEE_40G_KR4; /* 40G_KR4 */
    } else if (PHYMOD_AN_CAP_40G_CR4_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_IEEE_40G_CR4; /* 40G_CR4 */
    } else if (PHYMOD_AN_CAP_100G_KR4_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_IEEE_100G_KR4; /* 100G_KR4 */
    } else if (PHYMOD_AN_CAP_100G_CR4_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_IEEE_100G_CR4; /* 100G_CR4 */
    } else if (PHYMOD_AN_CAP_25G_KRS1_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_CRS1_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_IEEE_25G_CRSKRS; /* 25G_CRS1KRS1 */
    } else if (PHYMOD_AN_CAP_25G_KR_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_CR_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_IEEE_25G_CR1KR1; /* 25G_CRKR */
    } else if (PHYMOD_AN_CAP_25G_KR1_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_CR1_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_C50G_25G_CR1KR1; /* 25G_CR1KR1[Consortium] */
    } else if (PHYMOD_AN_CAP_50G_KR2_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_50G_CR2_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_C50G_50G_CR2KR2; /* 50G_CR2,50G_KR2[Consortium] */
    } else if (PHYMOD_AN_CAP_50G_CR_KR_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_IEEE_50GKRCR; /* 50GKRCR */
    } else if (PHYMOD_AN_CAP_100G_CR2_KR2_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_IEEE_100GKR2CR2; /* 100GKR2CR2 */
    } else if (PHYMOD_AN_CAP_200G_CR4_KR4_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_IEEE_200GKR4CR4; /* 200GKR4CR4 */
    } else if ((PHYMOD_AN_CAP_BAM_50G_CR2_KR2_GET(phymod_an_ability->an_cap))  && PHYMOD_AN_FEC_RS544_GET(phymod_an_ability->an_fec)) {
        an_config.an_req = CAPI_R_BAM_50G_BRCM_FEC_544_CR2_KR2; /* BAM 50GKR2CR2 */
    } else if (PHYMOD_AN_CAP_BAM_50G_CR2_KR2_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_BAM_50G_BRCM_FEC_544_CR2_KR2; /* BAM 50GKR2CR2 */
    } else if ((PHYMOD_AN_CAP_BAM_100G_CR2_KR2_GET(phymod_an_ability->an_cap)) && PHYMOD_AN_FEC_NONE_GET(phymod_an_ability->an_fec)) {
        an_config.an_req = CAPI_R_BAM_100G_BRCM_NO_FEC_KR2_CR2; /* BAM 100GKR2CR2 No Fec*/
    } else if ((PHYMOD_AN_CAP_BAM_100G_CR2_KR2_GET(phymod_an_ability->an_cap)) && PHYMOD_AN_FEC_RS528_GET(phymod_an_ability->an_fec)) {
        an_config.an_req = CAPI_R_BAM_100G_BRCM_FEC_528_KR2_CR2; /* BAM 100GKR2CR2 */
    } else if (PHYMOD_AN_CAP_BAM_100G_CR2_KR2_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_BAM_100G_BRCM_FEC_528_KR2_CR2; /* BAM 100GKR2CR2 */
    } else if ((PHYMOD_AN_CAP_BAM_100G_CR4_KR4_GET(phymod_an_ability->an_cap)) && PHYMOD_AN_FEC_NONE_GET(phymod_an_ability->an_fec)) {
        an_config.an_req = CAPI_R_BAM_100G_BRCM_NO_FEC_X4; /* BAM 100GKR4CR4 No FEC*/
    } else if (PHYMOD_AN_CAP_BAM_100G_CR4_KR4_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_BAM_100G_BRCM_KR4_CR4; /* BAM 100GKR4CR4 */
    } else if (PHYMOD_AN_CAP_BAM_200G_CR4_KR4_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_BAM_200G_BRCM_KR4_CR4; /* BAM 200GKR4CR4 */
    } else if (PHYMOD_AN_CAP_400G_CR8_KR8_GET(phymod_an_ability->an_cap)) {
        an_config.an_req = CAPI_R_C50G_50G_X8; /* 400GKR8CR8 */
    } else {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid AN Tech ability\n"));
    }

    if (((an_config.an_req == CAPI_R_IEEE_50GKRCR) || (an_config.an_req == CAPI_R_IEEE_100GKR2CR2) ||
         (an_config.an_req == CAPI_R_IEEE_200GKR4CR4)) && (phymod_an_ability->an_fec == 0x8000)) {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("NO_FEC ability is not supported for PAM4 AN Modes \n"));
    }

    /* FEC Aability */
    /* coverity[dead_error_condition] */
    if (PHYMOD_AN_FEC_OFF_GET(phymod_an_ability->an_fec)) { /* HW Defaults */
        if (PHYMOD_AN_CAP_10G_KR_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_40G_KR4_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_40G_CR4_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_25G_KR_GET(phymod_an_ability->an_cap) ||  PHYMOD_AN_CAP_25G_CR_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_25G_KR1_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_CR1_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_25G_KRS1_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_CRS1_GET(phymod_an_ability->an_cap)) {
            an_config.an_fec |= CAPI_AN_FEC_NO_FEC; /* CAPI_AN_FEC_NO_FEC */
        } else if (PHYMOD_AN_CAP_50G_KR2_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_50G_CR2_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_400G_CR8_KR8_GET(phymod_an_ability->an_cap)) {
            an_config.an_fec |= CAPI_AN_FEC_CG50_RSFEC_CAPABLE; /* CG50_RSFEC_CAPABLE */
            an_config.an_fec |= CAPI_AN_FEC_CG50_RSFEC_REQUESTED; /* CG50_RSFEC_REQUESTED) */
        } else if (PHYMOD_AN_CAP_100G_CR4_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_100G_KR4_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_50G_CR_KR_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_100G_CR2_KR2_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_200G_CR4_KR4_GET(phymod_an_ability->an_cap)) {
            an_config.an_fec |= CAPI_AN_FEC_IEEE25G_RSFEC_REQUESTED; /* IEEE25G_RSFEC_REQUESTED */
        } else {
            an_config.an_fec |= CAPI_AN_FEC_NO_FEC; /* CAPI_AN_FEC_NO_FEC */
        }
    }
    if (PHYMOD_AN_FEC_CL74_GET(phymod_an_ability->an_fec)) { /* Fec Ability/ Capable */
        if (PHYMOD_AN_CAP_10G_KR_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_40G_KR4_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_40G_CR4_GET(phymod_an_ability->an_cap)) {
            an_config.an_fec |= CAPI_AN_FEC_IEEE10G40G_CAPABLE; /* IEEE10G40G_CAPABLE  */
        } else if (PHYMOD_AN_CAP_25G_KR1_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_CR1_GET(phymod_an_ability->an_cap)) {
            an_config.an_fec |= CAPI_AN_FEC_CG50_FIRECODEFEC_CAPABLE; /* CG50_FIRECODEFEC_CAPABLE */
        } else {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid AN Fec ability\n"));
        }
    }
    if (PHYMOD_AN_FEC_CL74_REQUESTED_GET(phymod_an_ability->an_fec)) { /* FEC Requested*/
        if (PHYMOD_AN_CAP_10G_KR_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_40G_KR4_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_40G_CR4_GET(phymod_an_ability->an_cap)) {
            an_config.an_fec |= CAPI_AN_FEC_IEEE10G40G_REQUESTED; /* IEEE10G40G_REQUESTED */
        } else if (PHYMOD_AN_CAP_25G_KRS1_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_CRS1_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_25G_KR_GET(phymod_an_ability->an_cap) ||  PHYMOD_AN_CAP_25G_CR_GET(phymod_an_ability->an_cap)) {
            an_config.an_fec |= CAPI_AN_FEC_IEEE25G_BASERFEC_REQUESTED; /* IEEE25G_BASERFEC_REQUESTED */
        } else if (PHYMOD_AN_CAP_25G_KR1_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_CR1_GET(phymod_an_ability->an_cap)) { 
            an_config.an_fec |= CAPI_AN_FEC_CG50_FIRECODEFEC_REQUESED; /* CG50_FIRECODEFEC_REQUESED */
        } else {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid AN Fec ability\n"));
        }
    }
    if (PHYMOD_AN_FEC_CL91_GET(phymod_an_ability->an_fec)) { /* RS FEC Ability/Capable */
        if (PHYMOD_AN_CAP_25G_KR1_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_CR1_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_50G_KR2_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_50G_CR2_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_400G_CR8_KR8_GET(phymod_an_ability->an_cap)) { 
            an_config.an_fec |= CAPI_AN_FEC_CG50_RSFEC_CAPABLE; /* CG50_RSFEC_CAPABLE */
        } else {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid AN Fec ability\n"));
        }
    }
    if (PHYMOD_AN_FEC_CL91_REQUESTED_GET(phymod_an_ability->an_fec)) { /* RS FEC Requested */
       if (PHYMOD_AN_CAP_25G_KR_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_CR_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_50G_CR_KR_GET(phymod_an_ability->an_cap) ||
           PHYMOD_AN_CAP_100G_CR4_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_100G_KR4_GET(phymod_an_ability->an_cap) ||
           PHYMOD_AN_CAP_100G_CR2_KR2_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_200G_CR4_KR4_GET(phymod_an_ability->an_cap)) {
            an_config.an_fec |= CAPI_AN_FEC_IEEE25G_RSFEC_REQUESTED; /* IEEE25G_RSFEC_REQUESTED */
        } else if (PHYMOD_AN_CAP_25G_KR1_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_CR1_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_50G_KR2_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_50G_CR2_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_400G_CR8_KR8_GET(phymod_an_ability->an_cap)) {
            an_config.an_fec |= CAPI_AN_FEC_CG50_RSFEC_REQUESTED; /* CG50_RSFEC_REQUESTED) */
        } else {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid AN Fec ability\n"));
        }
    }
    if (PHYMOD_AN_FEC_NONE_GET(phymod_an_ability->an_fec)) {
        if (PHYMOD_AN_CAP_10G_KR_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_KR_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_25G_CR_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_KRS1_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_25G_CRS1_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_40G_KR4_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_40G_CR4_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_25G_KR1_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_25G_CR1_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_50G_KR2_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_50G_CR2_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_BAM_100G_CR2_KR2_GET(phymod_an_ability->an_cap) ||
            PHYMOD_AN_CAP_BAM_100G_CR4_KR4_GET(phymod_an_ability->an_cap) || PHYMOD_AN_CAP_400G_CR8_KR8_GET(phymod_an_ability->an_cap)) {
            an_config.an_fec |= CAPI_AN_FEC_NO_FEC; /* CAPI_AN_FEC_NO_FEC */
        } else {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid AN Fec ability\n"));
        }
    }

    PHYMOD_DEBUG_INFO(("an_config.auto_neg_on = 0x%x\n", an_config.auto_neg_on));
    PHYMOD_DEBUG_INFO(("an_config.an_req = 0x%x\n", an_config.an_req));
    PHYMOD_DEBUG_INFO(("an_config.an_fec = 0x%x\n", an_config.an_fec));
#ifndef PHYMOD_MILLENIOB_SUPPORT
    PHYMOD_DEBUG_INFO(("an_config.an_opposite_side_cdrlock = 0x%x\n", an_config.an_opposite_side_cdrlock));
#endif
    PHYMOD_DEBUG_INFO(("an_config.an_master_lane = 0x%x\n", an_config.an_master_lane));
    PHYMOD_DEBUG_INFO(("an_config.an_only_endis = 0x%x\n", an_config.an_only_endis));
    PHYMOD_DEBUG_INFO(("an_config.linkt_training_dis = 0x%x\n", an_config.linkt_training_dis));
    PHYMOD_DEBUG_INFO(("an_config.pause = 0x%x\n", an_config.pause));
    if ((phy->chip_id == MILLENIO_CHIP_81356) && (phy->phymod_lanemask & 0xFF) && (phy->phymod_lanemask & 0xFF00)) {
        if (phy->die_nu == _plp_millenio_get_master_lane_die(phy->phymod_lanemask,  an_config.an_master_lane)) {
            if (phy_info.core_ip == CORE_IP_LW) {
                chip_config.line_lane.lane_mask = phy->access.lane_mask;
#ifdef PHYMOD_MILLENIOB_SUPPORT
                chip_config.other_die_line_lanemask = phy->die_nu ? (phy->phymod_lanemask & 0xFF) : ((phy->phymod_lanemask >> 8) & 0xFF);
#endif
            } else {
                chip_config.host_lane.lane_mask = phy->access.lane_mask;
#ifdef PHYMOD_MILLENIOB_SUPPORT
                chip_config.other_die_client_lanemask = phy->die_nu ? (phy->phymod_lanemask & 0xFF) : ((phy->phymod_lanemask >> 8) & 0xFF);
#endif
            }
            PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_config(&phy_info, &chip_config));
#ifdef PHYMOD_MILLENIOB_SUPPORT
            an_config.other_die_line_lanemask = chip_config.other_die_line_lanemask;
            an_config.other_die_client_lanemask = chip_config.other_die_client_lanemask;
            an_config.die_no = phy->die_nu;
#endif
            PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_an_config(&phy_info, &an_config));
        }
    } else {
        PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_an_config(&phy_info, &an_config));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_autoneg_ability_get(const millenio_phy_access_t* phy, plp_millenio_phymod_autoneg_ability_t* phymod_an_ability)
{
    capi_phy_info_t phy_info;
    capi_an_config_t an_config;
    capi_fw_lane_config_t lane_config;
    unsigned int phymod_tech_ability = 0;
    unsigned int phymod_an_fec = 0;
    plp_millenio_phymod_interface_t interface_type = 0;

    PHYMOD_MEMSET(&an_config, 0, sizeof(capi_an_config_t));
    PHYMOD_MEMSET(&lane_config, 0, sizeof(capi_fw_lane_config_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_fw_lane_config(&phy_info, &lane_config));
    if (lane_config.media_type == CAPI_MEDIA_TYPE_PCB_TRACE_BACK_PLANE) {
        interface_type = phymodInterfaceKR;
    } else if (lane_config.media_type == CAPI_MEDIA_TYPE_COPPER_CABLE) {
        interface_type = phymodInterfaceCR;
    } else if (lane_config.media_type == CAPI_MEDIA_TYPE_OPTICAL) {
        interface_type = phymodInterfaceLR;
    }

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_an_config(&phy_info, &an_config));


    PHYMOD_DEBUG_INFO(("an_config.auto_neg_on = 0x%x\n", an_config.auto_neg_on));
    PHYMOD_DEBUG_INFO(("an_config.an_req = 0x%x\n", an_config.an_req));
    PHYMOD_DEBUG_INFO(("an_config.an_fec = 0x%x\n", an_config.an_fec));
#ifndef PHYMOD_MILLENIOB_SUPPORT
    PHYMOD_DEBUG_INFO(("an_config.an_opposite_side_cdrlock = 0x%x\n", an_config.an_opposite_side_cdrlock));
#endif
    PHYMOD_DEBUG_INFO(("an_config.an_master_lane = 0x%x\n", an_config.an_master_lane));
    PHYMOD_DEBUG_INFO(("an_config.an_only_endis = 0x%x\n", an_config.an_only_endis));
    PHYMOD_DEBUG_INFO(("an_config.linkt_training_dis = 0x%x\n", an_config.linkt_training_dis));
    PHYMOD_DEBUG_INFO(("an_config.pause = 0x%x\n", an_config.pause));

    if (an_config.pause == CAPI_AN73_PAUSE_1) {
        PHYMOD_AN_CAP_SYMM_PAUSE_SET(phymod_an_ability);
    }
    if (an_config.pause == CAPI_AN73_PAUSE_2) {
        PHYMOD_AN_CAP_ASYM_PAUSE_SET(phymod_an_ability);
    }
    if (an_config.pause == CAPI_AN73_PAUSE_3) {
        PHYMOD_AN_CAP_ASYM_PAUSE_SET(phymod_an_ability);
        PHYMOD_AN_CAP_SYMM_PAUSE_SET(phymod_an_ability);
    }

    /* Tech Ability to AN Mode */
    if (an_config.an_req == CAPI_R_IEEE_10G_KR) { /* 10G_KR */
        PHYMOD_AN_CAP_10G_KR_SET(phymod_tech_ability);
    } else if (an_config.an_req == CAPI_R_IEEE_40G_KR4) { /* 40G_KR4 */
        PHYMOD_AN_CAP_40G_KR4_SET(phymod_tech_ability);
    } else if (an_config.an_req == CAPI_R_IEEE_40G_CR4) {  /* 40G_CR4 */
        PHYMOD_AN_CAP_40G_CR4_SET(phymod_tech_ability);
    } else if (an_config.an_req == CAPI_R_IEEE_100G_KR4) { /* 100G_KR4 */
        PHYMOD_AN_CAP_100G_KR4_SET(phymod_tech_ability);
    } else if (an_config.an_req == CAPI_R_IEEE_100G_CR4) { /* 100G_CR4 */
        PHYMOD_AN_CAP_100G_CR4_SET(phymod_tech_ability);
    } else if (an_config.an_req == CAPI_R_IEEE_25G_CRSKRS) { /* 25G_CRS1KRS1 */
        if (interface_type == phymodInterfaceKR) {
            PHYMOD_AN_CAP_25G_KRS1_SET(phymod_tech_ability);
        } else {
            PHYMOD_AN_CAP_25G_CRS1_SET(phymod_tech_ability);
        }
    } else if (an_config.an_req == CAPI_R_IEEE_25G_CR1KR1) { /* 25G_CRKR */
        if (interface_type == phymodInterfaceKR) {
            PHYMOD_AN_CAP_25G_KR_SET(phymod_tech_ability);
        } else {
            PHYMOD_AN_CAP_25G_CR_SET (phymod_tech_ability);
        }
    } else if (an_config.an_req == CAPI_R_C50G_25G_CR1KR1) { /* 25G_CR1KR1[Consortium] */
        if (interface_type == phymodInterfaceKR) {
            PHYMOD_AN_CAP_25G_KR1_SET(phymod_tech_ability);
        } else {
            PHYMOD_AN_CAP_25G_CR1_SET (phymod_tech_ability);
        }
    } else if (an_config.an_req == CAPI_R_C50G_50G_CR2KR2) { /* 50G_CR2,50G_KR2[Consortium] */
        if (interface_type == phymodInterfaceKR) {
            PHYMOD_AN_CAP_50G_KR2_SET(phymod_tech_ability);
        } else {
            PHYMOD_AN_CAP_50G_CR2_SET(phymod_tech_ability);
        }
    } else if (an_config.an_req == CAPI_R_IEEE_50GKRCR) {
        PHYMOD_AN_CAP_50G_CR_KR_SET(phymod_tech_ability); /* 50GKRCR */
    } else if (an_config.an_req == CAPI_R_IEEE_100GKR2CR2) { /* 100G_KR2_CR2 */
        PHYMOD_AN_CAP_100G_CR2_KR2_SET(phymod_tech_ability);
    } else if (an_config.an_req == CAPI_R_IEEE_200GKR4CR4) { /* 200G_KR4_CR4 */
        PHYMOD_AN_CAP_200G_CR4_KR4_SET(phymod_tech_ability);
    } else if (an_config.an_req == CAPI_R_BAM_50G_BRCM_FEC_544_CR2_KR2) { /* BAM 50GKR2CR2 */
        PHYMOD_AN_CAP_BAM_50G_CR2_KR2_SET(phymod_tech_ability);
        PHYMOD_AN_FEC_RS544_SET(phymod_an_fec);
    } else if (an_config.an_req == CAPI_R_BAM_100G_BRCM_NO_FEC_KR2_CR2) { /* BAM 100GKR2CR2 No FEC*/
        PHYMOD_AN_CAP_BAM_100G_CR2_KR2_SET(phymod_tech_ability);
        PHYMOD_AN_FEC_NONE_SET(phymod_an_fec);
    } else if (an_config.an_req == CAPI_R_BAM_100G_BRCM_FEC_528_KR2_CR2) { /* BAM 100GKR2CR2 */
        PHYMOD_AN_CAP_BAM_100G_CR2_KR2_SET(phymod_tech_ability);
        PHYMOD_AN_FEC_RS528_SET(phymod_an_fec);
    } else if (an_config.an_req == CAPI_R_BAM_100G_BRCM_NO_FEC_X4) { /* BAM 100GKR4CR4 No FEC */
        PHYMOD_AN_CAP_BAM_100G_CR4_KR4_SET(phymod_tech_ability);
        PHYMOD_AN_FEC_NONE_SET(phymod_an_fec);
    } else if (an_config.an_req == CAPI_R_BAM_100G_BRCM_KR4_CR4) { /* BAM 100GKR4CR4 */
        PHYMOD_AN_CAP_BAM_100G_CR4_KR4_SET(phymod_tech_ability);
        PHYMOD_AN_FEC_RS544_SET(phymod_an_fec);
    } else if (an_config.an_req == CAPI_R_BAM_200G_BRCM_KR4_CR4) { /*BAM 200GKR4CR4 */
        PHYMOD_AN_CAP_BAM_200G_CR4_KR4_SET(phymod_tech_ability);
        PHYMOD_AN_FEC_RS544_SET(phymod_an_fec);
    } else if (an_config.an_req == CAPI_R_C50G_50G_X8) {  /* 400G */
        PHYMOD_AN_CAP_400G_CR8_KR8_SET(phymod_tech_ability);
    }

    /* FEC Ability */
    if (PHYMOD_AN_CAP_10G_KR_GET(phymod_tech_ability) || PHYMOD_AN_CAP_40G_KR4_GET(phymod_tech_ability) ||
        PHYMOD_AN_CAP_40G_CR4_GET(phymod_tech_ability)) {
        if (an_config.an_fec & (1 << 1)) {
            PHYMOD_AN_FEC_CL74_SET(phymod_an_fec);
            PHYMOD_AN_FEC_CL74_REQUESTED_SET(phymod_an_fec);
        }
        if (an_config.an_fec & CAPI_AN_FEC_IEEE10G40G_CAPABLE) { /* CAPI_AN_FEC_IEEE10G40G_CAPABLE  */
            PHYMOD_AN_FEC_CL74_SET(phymod_an_fec);
        }
        if (an_config.an_fec & CAPI_AN_FEC_IEEE10G40G_REQUESTED) { /* CAPI_AN_FEC_IEEE10G40G_REQUESTED */
            PHYMOD_AN_FEC_CL74_REQUESTED_SET(phymod_an_fec);
        }
        if (an_config.an_fec == CAPI_AN_FEC_NO_FEC) {
            PHYMOD_AN_FEC_NONE_SET(phymod_an_fec);
        }
    } else if (PHYMOD_AN_CAP_25G_KRS1_GET(phymod_tech_ability) || PHYMOD_AN_CAP_25G_CRS1_GET(phymod_tech_ability) ||
        PHYMOD_AN_CAP_25G_KR_GET(phymod_tech_ability) ||  PHYMOD_AN_CAP_25G_CR_GET(phymod_tech_ability)) {
        if (an_config.an_fec & CAPI_AN_FEC_IEEE25G_BASERFEC_REQUESTED) { /* CAPI_AN_FEC_IEEE25G_BASERFEC_REQUESTED */
            PHYMOD_AN_FEC_CL74_REQUESTED_SET(phymod_an_fec);
        }
        if (an_config.an_fec & CAPI_AN_FEC_IEEE10G40G_CAPABLE) { /* CAPI_AN_FEC_IEEE10G40G_CAPABLE */
            PHYMOD_AN_FEC_CL74_SET(phymod_an_fec);
        }
        if (an_config.an_fec & CAPI_AN_FEC_IEEE10G40G_REQUESTED) { /* IEEE10G40G_REQUESTED */
            PHYMOD_AN_FEC_CL74_REQUESTED_SET(phymod_an_fec);
        }
        if (an_config.an_fec & CAPI_AN_FEC_IEEE25G_RSFEC_REQUESTED) { /* CAPI_AN_FEC_IEEE25G_RSFEC_REQUESTED */
            PHYMOD_AN_FEC_CL91_REQUESTED_SET(phymod_an_fec);
        }
        if (an_config.an_fec == CAPI_AN_FEC_NO_FEC) {
            PHYMOD_AN_FEC_NONE_SET(phymod_an_fec);
        }
    } else if (PHYMOD_AN_CAP_25G_KR1_GET(phymod_tech_ability) || PHYMOD_AN_CAP_25G_CR1_GET(phymod_tech_ability) ||
        PHYMOD_AN_CAP_50G_KR2_GET(phymod_tech_ability) || PHYMOD_AN_CAP_50G_CR2_GET(phymod_tech_ability) ||
        PHYMOD_AN_CAP_400G_CR8_KR8_GET(phymod_tech_ability)) {
        if (an_config.an_fec & CAPI_AN_FEC_CG50_FIRECODEFEC_CAPABLE) { /* CG50_FIRECODEFEC_CAPABLE */
            PHYMOD_AN_FEC_CL74_SET(phymod_an_fec);
        }
        if (an_config.an_fec & CAPI_AN_FEC_CG50_FIRECODEFEC_REQUESED) { /* CG50_FIRECODEFEC_REQUESED */
            PHYMOD_AN_FEC_CL74_REQUESTED_SET(phymod_an_fec);
        }
        if (an_config.an_fec & CAPI_AN_FEC_CG50_RSFEC_CAPABLE) { /* CG50_RSFEC_CAPABLE */
            PHYMOD_AN_FEC_CL91_SET(phymod_an_fec);
        }
        if (an_config.an_fec & CAPI_AN_FEC_CG50_RSFEC_REQUESTED) { /* CG50_RSFEC_REQUESTED */
            PHYMOD_AN_FEC_CL91_REQUESTED_SET(phymod_an_fec);
        }
        if (an_config.an_fec == CAPI_AN_FEC_NO_FEC) {
            PHYMOD_AN_FEC_NONE_SET(phymod_an_fec);
        }
    } else if (PHYMOD_AN_CAP_100G_CR4_GET(phymod_tech_ability) || PHYMOD_AN_CAP_100G_KR4_GET(phymod_tech_ability) || PHYMOD_AN_CAP_50G_CR_KR_GET(phymod_tech_ability) ||
        PHYMOD_AN_CAP_100G_CR2_KR2_GET(phymod_tech_ability) || PHYMOD_AN_CAP_200G_CR4_KR4_GET(phymod_tech_ability)) {
        if (an_config.an_fec & CAPI_AN_FEC_IEEE25G_RSFEC_REQUESTED) { /* CAPI_AN_FEC_IEEE25G_RSFEC_REQUESTED */
            PHYMOD_AN_FEC_CL91_REQUESTED_SET(phymod_an_fec);
        }
    }

    phymod_an_ability->an_cap = phymod_tech_ability;
    phymod_an_ability->an_fec = phymod_an_fec;
    phymod_an_ability->an_master_lane = an_config.an_master_lane;
    phymod_an_ability->an_cl72 = an_config.linkt_training_dis ? 0 : 1; /* cAPi 0- AN+LT, 1-AN only */

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_autoneg_remote_ability_get(const millenio_phy_access_t* phy, plp_millenio_phymod_autoneg_ability_t* phymod_an_ability)
{
    capi_phy_info_t phy_info;
    capi_an_status_info_t an_status;

    PHYMOD_MEMSET(&an_status, 0, sizeof(capi_an_status_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_an_status(&phy_info, &an_status));

    PHYMOD_DEBUG_INFO(("an_config.lp_ability1 = 0x%x\n", an_status.lp_ability1));
    PHYMOD_DEBUG_INFO(("an_config.lp_ability2 = 0x%x\n", an_status.lp_ability2));
    PHYMOD_DEBUG_INFO(("an_config.lp_ability3 = 0x%x\n", an_status.lp_ability3));
    PHYMOD_DEBUG_INFO(("an_config.lp_fec_ability = 0x%x\n", an_status.lp_fec_ability));
    PHYMOD_DEBUG_INFO(("an_config.lp_pause_ability = 0x%x\n", an_status.lp_pause_ability));

    if (an_status.lp_ability1 != CAPI_AN73_NO_ABILITY1) {
        if (an_status.lp_ability1 & CAPI_AN73_IEEE_10G_KR) {
             PHYMOD_AN_CAP_10G_KR_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_IEEE_40G_KR4) {
             PHYMOD_AN_CAP_40G_KR4_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_IEEE_40G_CR4) {
             PHYMOD_AN_CAP_40G_CR4_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_IEEE_100G_KR4) {
             PHYMOD_AN_CAP_100G_KR4_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_IEEE_100G_CR4) {
             PHYMOD_AN_CAP_100G_CR4_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_IEEE_25G_CRSKRS) {
            PHYMOD_AN_CAP_25G_KRS1_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_CAP_25G_CRS1_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_IEEE_25G_CR1KR1) {
            PHYMOD_AN_CAP_25G_KR_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_CAP_25G_CR_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_IEEE_50GKRCR) {
            PHYMOD_AN_CAP_50G_CR_KR_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_IEEE_100GKR2CR2) {
            PHYMOD_AN_CAP_100G_CR2_KR2_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_IEEE_200GKR4CR4) {
            PHYMOD_AN_CAP_200G_CR4_KR4_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_C50G_NONE) {
            PHYMOD_AN_CAP_50G_CR1_KR1_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_C50G_25G_KR1) {
            PHYMOD_AN_CAP_25G_KR1_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_C50G_25G_CR1) {
            PHYMOD_AN_CAP_25G_CR1_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability1 & CAPI_AN73_C50G_50G_KR2) {
            PHYMOD_AN_CAP_50G_KR2_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_fec_ability == CAPI_AN_FEC_NO_FEC) {
            PHYMOD_AN_FEC_NONE_SET(phymod_an_ability->an_fec);
        }
    }
    if (an_status.lp_ability2 != CAPI_AN73_NO_ABILITY2) {
        if (an_status.lp_ability2 & CAPI_AN73_C50G_50G_CR2) {
            PHYMOD_AN_CAP_50G_CR2_SET(phymod_an_ability->an_cap);
            if (an_status.lp_fec_ability == CAPI_AN_FEC_NO_FEC) {
                PHYMOD_AN_FEC_NONE_SET(phymod_an_ability->an_fec);
            }
        }
        if (an_status.lp_ability2 & CAPI_AN73_C50G_50G_X8) {
            PHYMOD_AN_CAP_400G_CR8_KR8_SET(phymod_an_ability->an_cap);
            if (an_status.lp_fec_ability == CAPI_AN_FEC_NO_FEC) {
                PHYMOD_AN_FEC_NONE_SET(phymod_an_ability->an_fec);
            }
        }
        if (an_status.lp_ability2 & CAPI_AN73_BRCM_NONE) {
            PHYMOD_AN_FEC_OFF_SET(phymod_an_ability->an_cap);
        }
        if (an_status.lp_ability2 & CAPI_AN73_BAM_50G_BRCM_FEC_544_CR2_KR2) {
            PHYMOD_AN_CAP_BAM_50G_CR2_KR2_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_FEC_RS544_SET(phymod_an_ability->an_fec);
        }
        if (an_status.lp_ability2 & CAPI_AN73_BAM_200G_BRCM_KR4_CR4) {
            PHYMOD_AN_CAP_BAM_200G_CR4_KR4_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_FEC_RS544_SET(phymod_an_ability->an_fec);
        }
        if (an_status.lp_ability2 & CAPI_AN73_BAM_100G_BRCM_KR4_CR4) {
            PHYMOD_AN_CAP_BAM_100G_CR4_KR4_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_FEC_RS544_SET(phymod_an_ability->an_fec);
        }
        if (an_status.lp_ability2 & CAPI_AN73_BAM_100G_BRCM_FEC_528_KR2_CR2) {
            PHYMOD_AN_CAP_BAM_100G_CR2_KR2_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_FEC_RS528_SET(phymod_an_ability->an_fec);
        }
        if (an_status.lp_ability2 & CAPI_AN73_BAM_100G_BRCM_NO_FEC_KR2_CR2) {
            PHYMOD_AN_CAP_BAM_100G_CR2_KR2_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_FEC_NONE_SET(phymod_an_ability->an_fec);
        }
        if (an_status.lp_ability2 & CAPI_AN73_BAM_100G_BRCM_NO_FEC_X4) {
            PHYMOD_AN_CAP_BAM_100G_CR4_KR4_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_FEC_NONE_SET(phymod_an_ability->an_fec);
        }
        if (an_status.lp_ability2 & CAPI_AN73_BAM_50G_BRCM_FEC_544_CR1_KR1) {
            PHYMOD_AN_CAP_BAM_50G_CR1_KR1_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_FEC_RS544_SET(phymod_an_ability->an_fec);
        }
        if (an_status.lp_ability2 & CAPI_AN73_BAM_50G_BRCM_NO_FEC_CR1_KR1) {
            PHYMOD_AN_CAP_BAM_50G_CR1_KR1_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_FEC_NONE_SET(phymod_an_ability->an_fec);
        }
        if (an_status.lp_ability2 & CAPI_AN73_BAM_50G_BRCM_FEC_528_CR1_KR1) {
            PHYMOD_AN_CAP_BAM_50G_CR1_KR1_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_FEC_RS528_SET(phymod_an_ability->an_fec);
        }
        if (an_status.lp_ability2 & CAPI_AN73_BAM_50G_CR4) {
            PHYMOD_AN_CAP1_BAM_50G_CR4_SET(phymod_an_ability->an_cap_ext);
        }
        if (an_status.lp_ability2 & CAPI_AN73_BAM_50G_KR4) {
            PHYMOD_AN_CAP1_BAM_50G_KR4_SET(phymod_an_ability->an_cap_ext);
        }
        if (an_status.lp_ability2 & CAPI_AN73_BAM_50G_CR2) {
            PHYMOD_AN_CAP_BAM_50G_CR2_KR2_SET(phymod_an_ability->an_cap);
        }
    }
    if (an_status.lp_ability3 != CAPI_AN73_NO_ABILITY3) {
        if (an_status.lp_ability3 & CAPI_AN73_BAM_400G_BRCM_NO_FEC_KR8_CR8) {
            PHYMOD_AN_CAP_BAM_400G_CR8_KR8_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_FEC_NONE_SET(phymod_an_ability->an_fec);
        }
        if (an_status.lp_ability3 & CAPI_AN73_BAM_400G_BRCM_FEC_KR8_CR8) {
            PHYMOD_AN_CAP_BAM_400G_CR8_KR8_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_FEC_RS544_SET(phymod_an_ability->an_fec);
        }
        if (an_status.lp_ability3 & CAPI_AN73_BAM_40G_CR2) {
            PHYMOD_AN_CAP1_BAM_40G_CR2_SET(phymod_an_ability->an_cap_ext);
        }
        if (an_status.lp_ability3 & CAPI_AN73_BAM_40G_KR2) {
            PHYMOD_AN_CAP1_BAM_40G_KR2_SET(phymod_an_ability->an_cap_ext);
        }
        if (an_status.lp_ability3 & CAPI_AN73_BAM_20G_CR2) {
            PHYMOD_AN_CAP1_BAM_20G_CR2_SET(phymod_an_ability->an_cap_ext);
        }
        if (an_status.lp_ability3 & CAPI_AN73_BAM_20G_KR2) {
            PHYMOD_AN_CAP1_BAM_20G_KR2_SET(phymod_an_ability->an_cap_ext);
        }
        if (an_status.lp_ability3 & CAPI_AN73_BAM_200G_BRCM_NO_FEC_KR4_CR4) {
            PHYMOD_AN_CAP_BAM_200G_CR4_KR4_SET(phymod_an_ability->an_cap);
            PHYMOD_AN_FEC_RS544_SET(phymod_an_ability->an_fec);
        }
        if (an_status.lp_ability3 & CAPI_AN73_BAM_25G_CR1) {
            PHYMOD_AN_CAP1_BAM_25G_CR1_SET(phymod_an_ability->an_cap_ext);
        }
        if (an_status.lp_ability3 & CAPI_AN73_BAM_25G_KR1) {
            PHYMOD_AN_CAP1_BAM_25G_KR1_SET(phymod_an_ability->an_cap_ext);
        }
        if (an_status.lp_ability3 & CAPI_AN73_BAM_20G_CR1) {
            PHYMOD_AN_CAP1_BAM_20G_CR1_SET(phymod_an_ability->an_cap_ext);
        }
        if (an_status.lp_ability3 & CAPI_AN73_BAM_20G_KR1) {
            PHYMOD_AN_CAP1_BAM_20G_KR1_SET(phymod_an_ability->an_cap_ext);
        }
    }
    if ((an_status.lp_fec_ability & 0xFF) & CAPI_AN_FEC_IEEE10G40G_CAPABLE) {
        PHYMOD_AN_FEC_CL74_SET(phymod_an_ability->an_fec);
    }
    if ((an_status.lp_fec_ability & 0xFF) & CAPI_AN_FEC_IEEE10G40G_REQUESTED) {
        PHYMOD_AN_FEC_CL74_REQUESTED_SET(phymod_an_ability->an_fec);
    }
    if ((an_status.lp_fec_ability & 0xFF) & CAPI_AN_FEC_IEEE25G_RSFEC_REQUESTED) {
        PHYMOD_AN_FEC_CL91_REQUESTED_SET(phymod_an_ability->an_fec);
    }
    if ((an_status.lp_fec_ability & 0xFF) & CAPI_AN_FEC_IEEE25G_BASERFEC_REQUESTED) {
        PHYMOD_AN_FEC_CL74_REQUESTED_SET(phymod_an_ability->an_fec);
    }
    if (((an_status.lp_fec_ability & 0xFF00)>>8) & CAPI_AN_FEC_CG50_RSFEC_CAPABLE) {
        PHYMOD_AN_FEC_CL91_SET(phymod_an_ability->an_fec);
    }
    if (((an_status.lp_fec_ability & 0xFF00)>>8) & CAPI_AN_FEC_CG50_FIRECODEFEC_CAPABLE) {
        PHYMOD_AN_FEC_CL74_SET(phymod_an_ability->an_fec);
    }
    if (((an_status.lp_fec_ability & 0xFF00)>>8) & CAPI_AN_FEC_CG50_RSFEC_REQUESTED) {
        PHYMOD_AN_FEC_CL91_REQUESTED_SET(phymod_an_ability->an_fec);
    }
    if (((an_status.lp_fec_ability & 0xFF00)>>8) & CAPI_AN_FEC_CG50_FIRECODEFEC_REQUESED) {
        PHYMOD_AN_FEC_CL74_REQUESTED_SET(phymod_an_ability->an_fec);
    }

    if (an_status.lp_pause_ability == CAPI_AN73_PAUSE_1) {
        PHYMOD_AN_CAP_SYMM_PAUSE_SET(phymod_an_ability);
    }
    if (an_status.lp_pause_ability == CAPI_AN73_PAUSE_2) {
        PHYMOD_AN_CAP_ASYM_PAUSE_SET(phymod_an_ability);
    }
    if (an_status.lp_pause_ability == CAPI_AN73_PAUSE_3) {
        PHYMOD_AN_CAP_ASYM_PAUSE_SET(phymod_an_ability);
        PHYMOD_AN_CAP_SYMM_PAUSE_SET(phymod_an_ability);
    }
 
    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_autoneg_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_autoneg_control_t* an)
{
    capi_phy_info_t phy_info;
    capi_an_config_t an_config;
    capi_config_info_t chip_config;

    PHYMOD_MEMSET(&an_config, 0, sizeof(capi_an_config_t));
    PHYMOD_MEMSET(&chip_config, 0, sizeof(capi_config_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_an_config(&phy_info, &an_config));
    an_config.an_only_endis = 1;
    an_config.auto_neg_on = an->enable;
    PHYMOD_DEBUG_INFO(("an_config.auto_neg_on = 0x%x\n", an_config.auto_neg_on));
    PHYMOD_DEBUG_INFO(("an_config.an_req = 0x%x\n", an_config.an_req));
    PHYMOD_DEBUG_INFO(("an_config.an_fec = 0x%x\n", an_config.an_fec));
#ifndef PHYMOD_MILLENIOB_SUPPORT
    PHYMOD_DEBUG_INFO(("an_config.an_opposite_side_cdrlock = 0x%x\n", an_config.an_opposite_side_cdrlock));
#endif
    PHYMOD_DEBUG_INFO(("an_config.an_master_lane = 0x%x\n", an_config.an_master_lane));
    PHYMOD_DEBUG_INFO(("an_config.an_only_endis = 0x%x\n", an_config.an_only_endis));
    PHYMOD_DEBUG_INFO(("an_config.linkt_training_dis = 0x%x\n", an_config.linkt_training_dis));
    PHYMOD_DEBUG_INFO(("an_config.pause = 0x%x\n", an_config.pause));

    if ((phy->chip_id == MILLENIO_CHIP_81356) && (phy->phymod_lanemask & 0xFF) && (phy->phymod_lanemask & 0xFF00)) {
        if ((phy->die_nu == _plp_millenio_get_master_lane_die(phy->phymod_lanemask,  an_config.an_master_lane)) &&
            (an_config.an_req != CAPI_R_INCOMPATIBLE)) {
            if (phy_info.core_ip == CORE_IP_LW) {
                chip_config.line_lane.lane_mask = phy->access.lane_mask;
#ifdef PHYMOD_MILLENIOB_SUPPORT
                chip_config.other_die_line_lanemask = phy->die_nu ? (phy->phymod_lanemask & 0xFF) : ((phy->phymod_lanemask >> 8) & 0xFF);
#endif
            } else {
                chip_config.host_lane.lane_mask = phy->access.lane_mask;
#ifdef PHYMOD_MILLENIOB_SUPPORT
                chip_config.other_die_client_lanemask = phy->die_nu ? (phy->phymod_lanemask & 0xFF) : ((phy->phymod_lanemask >> 8) & 0xFF);
#endif
            }
            PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_config(&phy_info, &chip_config));
#ifdef PHYMOD_MILLENIOB_SUPPORT
            an_config.other_die_line_lanemask = chip_config.other_die_line_lanemask;
            an_config.other_die_client_lanemask = chip_config.other_die_client_lanemask;
            an_config.die_no = phy->die_nu;
#endif
            PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_an_config(&phy_info, &an_config));
        }
    } else {
        PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_an_config(&phy_info, &an_config));
    }

    return PHYMOD_E_NONE;
}
int _plp_millenio_phy_autoneg_get(const millenio_phy_access_t* phy, plp_millenio_phymod_autoneg_control_t* an, uint32_t* an_done)
{
    capi_phy_info_t phy_info;
    capi_an_status_info_t an_status;
    uint32_t an_sts = 0;

    PHYMOD_MEMSET(&an_status, 0, sizeof(capi_an_status_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    an->enable = 0xFF;
    *an_done = 0xFF;

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_an_status(&phy_info, &an_status));
    an->enable &= an_status.auto_neg_en;
    an_sts = an_status.an_state;
    if (an_sts == 0x80) {
        *an_done &=  0x1;
        *an_done |= (an_status.neg_fec << 8);
    } else if (an_sts == 0x1) {
        PHYMOD_DIAG_OUT(("AN status : AN_ENABLE \n"));
        *an_done &=  0x0;
    } else if (an_sts == 0x2) {
        PHYMOD_DIAG_OUT(("AN status : TRANSMIT_DISABLE\n"));
        *an_done &=  0x0;
    } else if (an_sts == 0x4) {
        PHYMOD_DIAG_OUT(("AN status : ABILITY_DETECT\n"));
        *an_done &=  0x0;
    } else if (an_sts == 0x8) {
        PHYMOD_DIAG_OUT(("AN status : ACKNOWLEDGE_DETECT\n"));
        *an_done &=  0x0;
    } else if (an_sts == 0x10) {
        PHYMOD_DIAG_OUT(("AN status : COMPLETE_ACKNOWLEDGE\n"));
        *an_done &=  0x0;
    } else if (an_sts == 0x20) {
        PHYMOD_DIAG_OUT(("AN status : NEXT_PAGE_WAIT\n"));
        *an_done &=  0x0;
    } else if (an_sts == 0x40) {
        PHYMOD_DIAG_OUT(("AN status : AN_GOOD_CHECK\n"));
        *an_done &=  0x0;
    } else {
        *an_done &=  0x0;
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_autoneg_restart_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_autoneg_control_t* an)
{
    capi_phy_info_t phy_info;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_restart_an(&phy_info));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_16b_reg_read(const millenio_phy_access_t* phy, uint32_t reg_addr, uint32_t* val)
{
    capi_phy_info_t phy_info;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    ERR_HSIP(*val = plp_millenio_rd16_reg_ex(reg_addr, &phy_info));
    PHYMOD_DEBUG_INFO(("reg_addr = 0x%x val = 0x%x\n", reg_addr, *val));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_16b_reg_write(const millenio_phy_access_t* phy, uint32_t reg_addr, uint32_t val)
{
    capi_phy_info_t phy_info;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_wr16_reg_ex(reg_addr, val, &phy_info));
    PHYMOD_DEBUG_INFO(("reg_addr = 0x%x val = 0x%x\n", reg_addr, val));

    return PHYMOD_E_NONE;
}
int _plp_millenio_synce_config_set(const millenio_phy_access_t* phy, const phymod_synce_cfg_t* synce_cfg)
{
    capi_phy_info_t phy_info;
    capi_rclk_cfg_t rclk_cfg;
    capi_squelch_rclk_cfg_t rclk_squelch;

    PHYMOD_MEMSET(&rclk_cfg, 0, sizeof(capi_rclk_cfg_t));
    PHYMOD_MEMSET(&rclk_squelch, 0, sizeof(capi_squelch_rclk_cfg_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    rclk_cfg.rclk_out_pin_sel = synce_cfg->rclk_out_pin_sel;
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_rclk_cnfg(&phy_info, &rclk_cfg));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_synce_config(synce_cfg, &rclk_cfg, &rclk_squelch));
    rclk_cfg.rclk_side = (phy_info.core_ip == CORE_IP_CLIENT) ? 1 : 0;
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_rclk_cnfg(&phy_info, &rclk_cfg));
    PHYMOD_USLEEP(2000);
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_rclk_squelch(&phy_info, &rclk_squelch));

    return PHYMOD_E_NONE;
}

int _plp_millenio_synce_config_get(const millenio_phy_access_t* phy, phymod_synce_cfg_t* synce_cfg)
{
    capi_phy_info_t phy_info;
    capi_rclk_cfg_t rclk_cfg;
    capi_squelch_rclk_cfg_t rclk_squelch;

    PHYMOD_MEMSET(&rclk_cfg, 0, sizeof(capi_rclk_cfg_t));
    PHYMOD_MEMSET(&rclk_squelch, 0, sizeof(capi_squelch_rclk_cfg_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    rclk_cfg.rclk_out_pin_sel = synce_cfg->rclk_out_pin_sel;
    rclk_squelch.rclk_out_pin_sel = synce_cfg->rclk_out_pin_sel;
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_rclk_cnfg(&phy_info, &rclk_cfg));
    PHYMOD_USLEEP(2000);
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_rclk_squelch(&phy_info, &rclk_squelch));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_synce_config(&rclk_cfg, &rclk_squelch, synce_cfg));
    if (phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725) {
        synce_cfg->rclk_if_side =  rclk_cfg.rclk_side ? 0 : 1;
        if (phy->phy_mode_reverse) {
            synce_cfg->rclk_if_side =  rclk_cfg.rclk_side;
        }
    } else {
        synce_cfg->rclk_if_side =  rclk_cfg.rclk_side;
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_fw_init_params_get(const millenio_phy_access_t* phy, millenio_fw_init_params_t* fw_init_params)
{
    uint32_t chip_id = 0;
    uint32_t phy_mode_reverse = 0;
    capi_phy_info_t phy_info;
    capi_avs_mode_config_info_t capi_avs_config;

    PHYMOD_MEMSET(&capi_avs_config, 0, sizeof(capi_avs_mode_config_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_chip_id(phy, &chip_id));
    if (chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {
        PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_16b_reg_read(phy, 0x1EB1C3, &phy_mode_reverse));
        fw_init_params->phy_mode_reverse = phy_mode_reverse;
    } else {
        fw_init_params->phy_mode_reverse = 0;
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_avs_config(&phy_info, &capi_avs_config));
    fw_init_params->avs_enable = capi_avs_config.avs;

    return PHYMOD_E_NONE;
}
int _plp_millenio_phy_intr_enable_set(const millenio_phy_access_t* phy, uint32_t enable)
{
    capi_phy_info_t phy_info;
    uint32_t ena_dis = 0;

    PHYMOD_DEBUG_INFO(("enable = 0x%x\n", enable));
    ena_dis = (enable >> 31) & 0x1;
    enable &= (CAPI_INTR_TYPE_CHIP | CAPI_INTR_TYPE_PORT);
    if ((phy->phy_mode_reverse == 0) && (phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725)) {
        enable = (((enable & 0xF00) << 8) | ((enable & 0xF0000) >> 8) | (enable & CAPI_INTR_TYPE_CHIP));
    }
    ena_dis = ena_dis ? enable : 0;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_DEBUG_INFO(("intr_type = 0x%x enable = 0x%x\n", enable, ena_dis));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_intr_enable_set(&phy_info, enable, ena_dis));

    return PHYMOD_E_NONE;
}
int _plp_millenio_phy_intr_enable_get(const millenio_phy_access_t* phy, uint32_t* enable)
{
    capi_phy_info_t phy_info;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_DEBUG_INFO(("intr_type = 0x%x\n", *enable));
    *enable = (CAPI_INTR_TYPE_CHIP | CAPI_INTR_TYPE_PORT);

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_intr_enable_get(&phy_info, *enable, enable));
    if ((phy->phy_mode_reverse == 0) && (phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725)) {
        *enable = (((*enable & 0xF00) << 8) | ((*enable & 0xF0000) >> 8) | (*enable & CAPI_INTR_TYPE_CHIP));
    }
    PHYMOD_DEBUG_INFO(("intr_type enable = 0x%x\n", *enable));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_intr_status_get(const millenio_phy_access_t* phy, uint32_t* intr_status)
{
    capi_phy_info_t phy_info;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_DEBUG_INFO(("intr_type = 0x%x\n", *intr_status));
    if ((phy->phy_mode_reverse == 0) && (phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725)) {
        *intr_status = (((*intr_status & 0xF00) << 8) | ((*intr_status & 0xF0000) >> 8) | (*intr_status & CAPI_INTR_TYPE_CHIP));
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_intr_status_get(&phy_info, *intr_status, intr_status));
    if ((phy->phy_mode_reverse == 0) && (phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725)) {
        *intr_status = (((*intr_status & 0xF00) << 8) | ((*intr_status & 0xF0000) >> 8) | (*intr_status & CAPI_INTR_TYPE_CHIP));
    }
    PHYMOD_DEBUG_INFO(("intr_status = 0x%x\n", *intr_status));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_intr_status_clear(const millenio_phy_access_t* phy, uint32_t intr_clr)
{
    capi_phy_info_t phy_info;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if ((phy->phy_mode_reverse == 0) && (phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725)) {
        intr_clr = (((intr_clr & 0xF00) << 8) | ((intr_clr & 0xF0000) >> 8) | (intr_clr & CAPI_INTR_TYPE_CHIP));
    }
    PHYMOD_DEBUG_INFO(("intr_type = 0x%x\n", intr_clr));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_intr_status_clear(&phy_info, intr_clr));

    return PHYMOD_E_NONE;
}
int _plp_millenio_failover_mode_set(const millenio_phy_access_t* phy, plp_millenio_phymod_failover_mode_t failover_mode)
{
#ifdef PHYMOD_MILLENIOB_SUPPORT
    capi_phy_info_t phy_info;
    capi_hmux_active_context_info_t hmux_context;
    capi_config_info_t chip_config;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_MEMSET(&hmux_context, 0, sizeof(capi_hmux_active_context_info_t));
    PHYMOD_MEMSET(&chip_config, 0, sizeof(capi_config_info_t));

    if (phy_info.core_ip == CORE_IP_LW) {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, (_PHYMOD_MSG("API support is not available")));
    }

    if (phy_info.core_ip == CORE_IP_LW) {
        chip_config.line_lane.lane_mask = phy->access.lane_mask;
    } else {
        chip_config.host_lane.lane_mask = phy->access.lane_mask;
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_config(&phy_info, &chip_config));
    hmux_context.port_host_lanemask = chip_config.host_lane.lane_mask;
    hmux_context.is_secondary_active = failover_mode ? 1 : 0;  
    PHYMOD_IF_ERR_RETURN(capi_set_hmux_context(&phy_info, &hmux_context));

    return PHYMOD_E_NONE;
#else
    return PHYMOD_E_UNAVAIL;
#endif
}
int _plp_millenio_failover_mode_get(const millenio_phy_access_t* phy, plp_millenio_phymod_failover_mode_t* failover_mode)
{
#ifdef PHYMOD_MILLENIOB_SUPPORT
    capi_phy_info_t phy_info;
    capi_config_info_t chip_config;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_MEMSET(&chip_config, 0, sizeof(capi_config_info_t));

    if (phy_info.core_ip == CORE_IP_LW) {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, (_PHYMOD_MSG("API support is not available")));
    }

    if (phy_info.core_ip == CORE_IP_LW) {
        chip_config.line_lane.lane_mask = phy->access.lane_mask;
    } else {
        chip_config.host_lane.lane_mask = phy->access.lane_mask;
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_config(&phy_info, &chip_config));
    *failover_mode = chip_config.is_hmux_secondary_context ? phymodFailovermodeEnable : 0;

    return PHYMOD_E_NONE;
#else
    return PHYMOD_E_UNAVAIL;
#endif
}

int _plp_millenio_failover_config_set(const millenio_phy_access_t* phy, phymod_failover_config_t failover_config)
{
#ifdef PHYMOD_MILLENIOB_SUPPORT
    capi_phy_info_t phy_info;
    capi_hmux_gconfig_info_t hmux_gcfg;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_MEMSET(&hmux_gcfg, 0, sizeof(capi_hmux_gconfig_info_t));
    /* coverity[mixed_enums] */
    hmux_gcfg.mode = failover_config.failover_mode;
    /* coverity[mixed_enums] */
    hmux_gcfg.standby_mode = failover_config.standby_mode;
    /* coverity[mixed_enums] */
    hmux_gcfg.operation_mode = failover_config.switch_mode;
    PHYMOD_IF_ERR_RETURN(capi_set_hmux_global_config(&phy_info, &hmux_gcfg));

    return PHYMOD_E_NONE;
#else
    return PHYMOD_E_UNAVAIL;
#endif
}
int _plp_millenio_failover_config_get(const millenio_phy_access_t* phy, phymod_failover_config_t* failover_config)
{
#ifdef PHYMOD_MILLENIOB_SUPPORT
    capi_phy_info_t phy_info;
    capi_hmux_gconfig_info_t hmux_gcfg;

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    PHYMOD_MEMSET(&hmux_gcfg, 0, sizeof(capi_hmux_gconfig_info_t));
    PHYMOD_IF_ERR_RETURN(capi_get_hmux_global_config(&phy_info, &hmux_gcfg));
    /* coverity[mixed_enums] */
    failover_config->failover_mode = hmux_gcfg.mode;
    /* coverity[mixed_enums] */
    failover_config->standby_mode = hmux_gcfg.standby_mode;
    /* coverity[mixed_enums] */
    failover_config->switch_mode = hmux_gcfg.operation_mode;

    return PHYMOD_E_NONE;
#else
    return PHYMOD_E_UNAVAIL;
#endif
}

#ifdef PHYMOD_MILLENIOB_SUPPORT
int _millenio_phy_gpio_pin_value_set(const millenio_phy_access_t* phy, int pin_number, plp_millenio_phymod_gpio_mode_t gpio_mode, int value)
{
    capi_phy_info_t phy_info;
    capi_gpio_info_t gpio_config;

    PHYMOD_MEMSET(&gpio_config, 0, sizeof(capi_gpio_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    switch (gpio_mode) {
        case phymodGpioModeDisabled:
            return PHYMOD_E_NONE;
        case phymodGpioModeOutput:
            gpio_config.cfg_direction = 0;
            break;
        case phymodGpioModeInput:
            gpio_config.cfg_direction = 1;
            break;
        default:
            PHYMOD_DEBUG_ERROR(("Invalid parameter\n"));
            return PHYMOD_E_PARAM;
    }
    gpio_config.gpio_pin_number = pin_number;
    gpio_config.pin_value = (value & 1) ? 1 : 0;
    PHYMOD_IF_ERR_RETURN(capi_set_gpio_pin(&phy_info, &gpio_config));

    return PHYMOD_E_NONE;
}

int _millenio_phy_gpio_pin_value_get(const millenio_phy_access_t* phy, int pin_number, int* value)
{
    capi_phy_info_t phy_info;
    capi_gpio_info_t gpio_config;

    PHYMOD_MEMSET(&gpio_config, 0, sizeof(capi_gpio_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    gpio_config.gpio_pin_number = pin_number;
    PHYMOD_IF_ERR_RETURN(capi_get_gpio_pin(&phy_info, &gpio_config));
    *value = gpio_config.pin_value ? 1 : 0;

    return PHYMOD_E_NONE;
}

int _millenio_phy_gpio_config_get(const millenio_phy_access_t* phy, int pin_number, plp_millenio_phymod_gpio_mode_t* gpio_mode)
{
    capi_phy_info_t phy_info;
    capi_gpio_info_t gpio_config;

    PHYMOD_MEMSET(&gpio_config, 0, sizeof(capi_gpio_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    gpio_config.gpio_pin_number = pin_number;
    PHYMOD_IF_ERR_RETURN(capi_get_gpio_pin(&phy_info, &gpio_config));
    *gpio_mode = gpio_config.cfg_direction ? phymodGpioModeInput : phymodGpioModeOutput;

    return PHYMOD_E_NONE;
}
#endif
