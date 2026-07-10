 /*
  *
  * $Id: millenio_cfg_seq_adaptor.h,  $
  *
  *
  *
  * $Copyright: (c) 2020 Broadcom.
  * Broadcom Proprietary and Confidential. All rights reserved.$
  *
  */

#ifndef __MILLENIO_CFG_SEQ_ADAPTER_H__
#define __MILLENIO_CFG_SEQ_ADAPTER_H__
#include "millenio_common.h"

int _plp_millenio_epdm_to_capi_download_mode(plp_millenio_phymod_firmware_load_method_t load_method, capi_download_mode_t* download_mode);
int _plp_millenio_epdm_to_capi_power(const plp_millenio_phymod_phy_power_t *power, capi_phy_power_t* capi_power);
int _plp_millenio_capi_to_epdm_power(const capi_phy_power_t* capi_power, plp_millenio_phymod_phy_power_t *power);
int _plp_millenio_epdm_to_capi_loopback(plp_millenio_phymod_loopback_mode_t loopback, capi_loopback_mode_t *capi_loopback_mode);
int _plp_millenio_capi_to_epdm_loopback(capi_loopback_mode_t capi_loopback_mode, plp_millenio_phymod_loopback_mode_t *loopback);
int _plp_millenio_epdm_to_capi_tx_lane_control(const plp_millenio_phymod_phy_tx_lane_control_t *tx_control, capi_lane_ctrl_t *lane_ctrl);
int _plp_millenio_epdm_to_capi_rx_lane_control(const plp_millenio_phymod_phy_rx_lane_control_t *rx_control, capi_lane_ctrl_t *lane_ctrl);
int _plp_millenio_epdm_to_capi_fw_lane_config(phymod_firmware_lane_config_t fw_lane_config, capi_fw_lane_config_t *lane_config);
int _plp_millenio_capi_to_epdm_fw_lane_config(const capi_fw_lane_config_t *lane_config, phymod_firmware_lane_config_t *fw_lane_config);
int _plp_millenio_epdm_to_capi_dsrds_fw_lane_config(phymod_dsrds_firmware_lane_config_t fw_lane_config, capi_fw_lane_config_t *lane_config);
int _plp_millenio_capi_to_epdm_dsrds_fw_lane_config(const capi_fw_lane_config_t *lane_config, phymod_dsrds_firmware_lane_config_t *fw_lane_config);
int _plp_millenio_epdm_to_capi_phy_reset(plp_millenio_phymod_reset_direction_t reset, capi_switch_t *capi_switch);
int _plp_millenio_capi_to_epdm_phy_reset(capi_switch_t capi_switch, plp_millenio_phymod_reset_direction_t *reset);
int _plp_millenio_epdm_to_capi_training_info(const millenio_phy_access_t* phy, uint32_t cl72_en, capi_lnktrn_info_t *training_info);
int _plp_millenio_capi_to_epdm_training_info(const millenio_phy_access_t* phy, const capi_lnktrn_info_t *training_info, uint32_t *cl72_en);
int _plp_millenio_capi_to_epdm_fec_type(capi_fec_type_t capi_fec_mode, millenio_fec_type_t *fec_type);
int _plp_millenio_epdm_to_capi_fec_type(millenio_fec_type_t fec_type, capi_fec_type_t *capi_fec_mode);
int _plp_millenio_capi_to_epdm_ref_clk(capi_ref_clk_frq_mode_t ref_clk_freq, plp_millenio_phymod_ref_clk_t *ref_clk);
int _plp_millenio_epdm_to_capi_ref_clk(plp_millenio_phymod_ref_clk_t ref_clk, capi_ref_clk_frq_mode_t *ref_clk_freq);
int _plp_millenio_epdm_to_capi_lane_modulation(millenio_modulation_t lane_modulation, capi_modulation_t *lane_mod);
int _plp_millenio_capi_to_epdm_lane_modulation(capi_modulation_t lane_mod, millenio_modulation_t *lane_modulation);
int _plp_millenio_epdm_to_capi_lane_data_rate(millenio_lane_data_rate_t lane_data_rate, capi_lane_data_rate_t *lane_rate);
int _plp_millenio_capi_to_epdm_lane_data_rate(capi_lane_data_rate_t lane_rate, millenio_lane_data_rate_t *lane_data_rate);
int _plp_millenio_get_training_type (const millenio_phy_access_t* phy, capi_lnktrn_type_t *training_type);
int _plp_millenio_epdm_to_capi_training_info(const millenio_phy_access_t* phy, uint32_t cl72_en, capi_lnktrn_info_t *training_info);
int _plp_millenio_capi_to_epdm_pcs_status(const capi_pcs_dump_status_t *capi_pcs_dump_status, phymod_pcs_status_t* pcs_status);
int _plp_millenio_capi_to_epdm_fec_dump_status(const capi_fec_dump_status_t *capi_fec_dump_status, phymod_fec_dump_status_t* fec_dump_status);
int _plp_millenio_epdm_to_capi_tx_fir(const phymod_pam4_tx_t* tx, capi_tx_info_t* tx_info);
int _plp_millenio_capi_to_epdm_tx_fir(const capi_tx_info_t* tx_info, phymod_pam4_tx_t* tx);
int _plp_millenio_epdm_to_capi_avs_config(phymod_avs_config_t avs_config, capi_avs_mode_config_info_t *capi_avs_config);
int _plp_millenio_capi_to_epdm_avs_config(capi_avs_mode_config_info_t capi_avs_config, phymod_avs_config_t* avs_config);
int _plp_millenio_epdm_to_capi_synce_config(const phymod_synce_cfg_t* synce_cfg, capi_rclk_cfg_t* rclk_cfg, capi_squelch_rclk_cfg_t* rclk_squelch);
int _plp_millenio_capi_to_epdm_synce_config(capi_rclk_cfg_t* rclk_cfg, capi_squelch_rclk_cfg_t* rclk_squelch, phymod_synce_cfg_t* synce_cfg);
int _plp_millenio_epdm_media_type(millenio_firmware_media_type_t media_type, plp_millenio_phymod_firmware_media_type_t *phymod_media_type);
int _plp_millenio_epdm_to_capi_port_speed(uint32_t data_rate, capi_function_mode_t *func_mode);
int _plp_millenio_capi_to_epdm_port_speed(capi_function_mode_t func_mode, uint32_t *data_rate);
int _plp_millenio_get_master_lane_die(uint32_t lanemask, uint16_t master_lane);

#endif
