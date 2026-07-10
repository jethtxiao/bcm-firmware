/*
 *         
 * $Id: millenio_cfg_seq.h Exp $
 * 
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$ 
 *         
 */
 
#ifndef __MILLENIO_CFG_SEQ_H__
#define __MILLENIO_CFG_SEQ_H__
#include "millenio_common.h"

int _plp_millenio_get_chip_id(const millenio_phy_access_t *phy, uint32_t *chip_id);
int _plp_millenio_get_phy_id(millenio_phy_access_t *phy, uint32_t *chip_id, uint8_t *no_of_dies);
int _plp_millenio_get_chip_rev(const millenio_phy_access_t *phy, uint32_t *chip_rev);
int _plp_millenio_pre_mdio_download(const millenio_phy_access_t* phy);
int _plp_millenio_eeprom_ready(const millenio_phy_access_t *phy);
int _plp_millenio_phy_broadcast_set(const millenio_phy_access_t* phy, uint32_t enable);
int _plp_millenio_phy_broadcast_get(const millenio_phy_access_t* phy, uint32_t *enable);
int _plp_millenio_check_download(const millenio_phy_access_t *phy);
int _plp_millenio_firmware_download(const millenio_phy_access_t *phy, plp_millenio_phymod_firmware_load_method_t firmware_load_method, const millenio_fw_init_params_t *fw_init_params);
int _plp_millenio_firmware_info_get(const millenio_phy_access_t *phy, millenio_core_firmware_info_t* fw_info);
int _plp_millenio_core_reset_set(const millenio_phy_access_t *phy, plp_millenio_phymod_reset_mode_t reset_mode);
int _plp_millenio_phy_interface_config_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_phy_inf_config_t *mode_config);
int _plp_millenio_phy_interface_config_get(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_inf_config_t *mode_config);
int _plp_millenio_phy_polarity_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_polarity_t* polarity);
int _plp_millenio_phy_polarity_get(const millenio_phy_access_t* phy, plp_millenio_phymod_polarity_t* polarity);
int _plp_millenio_phy_power_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_phy_power_t* power);
int _plp_millenio_phy_power_get(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_power_t* power);
int _plp_millenio_phy_loopback_set(const millenio_phy_access_t* phy, plp_millenio_phymod_loopback_mode_t loopback, uint32_t enable);
int _plp_millenio_phy_loopback_get(const millenio_phy_access_t* phy, plp_millenio_phymod_loopback_mode_t loopback, uint32_t *enable);
int _plp_millenio_phy_link_status_get(const millenio_phy_access_t* phy, uint32_t* link_status);
int _plp_millenio_phy_rx_pmd_locked_get(const millenio_phy_access_t* phy, uint32_t* rx_pmd_locked);
int _plp_millenio_phy_reg_read(const millenio_phy_access_t* phy, uint32_t reg_addr, uint32_t* val);
int _plp_millenio_phy_reg_write(const millenio_phy_access_t* phy, uint32_t reg_addr, uint32_t val);
int _plp_millenio_phy_status_dump(const millenio_phy_access_t* phy);
int _plp_millenio_phy_pam4_tx_set(const millenio_phy_access_t* phy, const phymod_pam4_tx_t* tx);
int _plp_millenio_phy_pam4_tx_get(const millenio_phy_access_t* phy, phymod_pam4_tx_t* tx);
int _plp_millenio_phy_rx_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_rx_t* rx);
int _plp_millenio_phy_rx_get(const millenio_phy_access_t* phy, plp_millenio_phymod_rx_t* rx);
int _plp_millenio_phy_tx_lane_control_set(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_tx_lane_control_t tx_control);
int _plp_millenio_phy_tx_lane_control_get(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_tx_lane_control_t* tx_control);
int _plp_millenio_phy_rx_lane_control_set(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_rx_lane_control_t rx_control);
int _plp_millenio_phy_rx_lane_control_get(const millenio_phy_access_t* phy, plp_millenio_phymod_phy_rx_lane_control_t* rx_control);
int _plp_millenio_phy_firmware_lane_config_set(const millenio_phy_access_t* phy, phymod_firmware_lane_config_t fw_lane_config);
int _plp_millenio_phy_firmware_lane_config_get(const millenio_phy_access_t* phy, phymod_firmware_lane_config_t* fw_lane_config);
int _plp_millenio_phy_dsrds_firmware_lane_config_set(const millenio_phy_access_t* phy, phymod_dsrds_firmware_lane_config_t fw_lane_config);
int _plp_millenio_phy_dsrds_firmware_lane_config_get(const millenio_phy_access_t* phy, phymod_dsrds_firmware_lane_config_t* fw_lane_config);
int _millenio_phy_rx_adaptation_resume(const millenio_phy_access_t* phy);
int _millenio_phy_repeater_mode_set(const millenio_phy_access_t* phy, plp_millenio_phymod_operation_mode_t op_mode);
int _millenio_phy_repeater_mode_get(const millenio_phy_access_t* phy, plp_millenio_phymod_operation_mode_t *op_mode);
int _plp_millenio_phy_reset_set(const millenio_phy_access_t* phymod_phy, const plp_millenio_phymod_phy_reset_t* reset);
int _plp_millenio_phy_reset_get(const millenio_phy_access_t* phymod_phy, plp_millenio_phymod_phy_reset_t* reset);
int _millenio_phy_rx_restart(const millenio_phy_access_t* phy);
int _millenio_phy_media_type_tx_get(const millenio_phy_access_t* phy, plp_millenio_phymod_media_typed_t media, plp_millenio_phymod_tx_t* tx);
int _plp_millenio_phy_cl72_set(const millenio_phy_access_t* phy, uint32_t cl72_en);
int _plp_millenio_phy_cl72_get(const millenio_phy_access_t* phy, uint32_t* cl72_en);
int _plp_millenio_phy_cl72_status_get(const millenio_phy_access_t* phy, plp_millenio_phymod_cl72_status_t* status);
int _millenio_phy_kp4_config_set(const millenio_phy_access_t* phy, phymod_kp4_config_t kp4_lane_config, uint32_t fec_type);
int _millenio_phy_kp4_config_get(const millenio_phy_access_t* phy, phymod_kp4_config_t* kp4_lane_config, uint32_t fec_type);
int _plp_millenio_phy_avs_config_set(const millenio_phy_access_t* phy, phymod_avs_config_t avs_config);
int _plp_millenio_phy_avs_config_get(const millenio_phy_access_t* phy, phymod_avs_config_t* avs_config);
int _plp_millenio_phy_avs_status_get(const millenio_phy_access_t* phy, phymod_avs_config_status_t* avs_status);
int _plp_millenio_phy_pcs_status_get(const millenio_phy_access_t* phy, phymod_pcs_status_t* pcs_dump_status);
int _plp_millenio_phy_pam4_fec_status_get(const millenio_phy_access_t* phy, phymod_phy_fec_dump_status_t* fec_sts);
int _plp_millenio_phy_autoneg_ability_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_autoneg_ability_t* an_ability_set_type);
int _plp_millenio_phy_autoneg_ability_get(const millenio_phy_access_t* phy, plp_millenio_phymod_autoneg_ability_t* an_ability_get_type);
int _plp_millenio_phy_autoneg_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_autoneg_control_t* an);
int _plp_millenio_phy_autoneg_get(const millenio_phy_access_t* phy, plp_millenio_phymod_autoneg_control_t* an, uint32_t* an_done);
int _plp_millenio_phy_autoneg_restart_set(const millenio_phy_access_t* phy, const plp_millenio_phymod_autoneg_control_t* an);
int _plp_millenio_phy_16b_reg_read(const millenio_phy_access_t* phy, uint32_t reg_addr, uint32_t* val);
int _plp_millenio_phy_16b_reg_write(const millenio_phy_access_t* phy, uint32_t reg_addr, uint32_t val);
int _plp_millenio_synce_config_set(const millenio_phy_access_t* phy, const phymod_synce_cfg_t* synce_cfg);
int _plp_millenio_synce_config_get(const millenio_phy_access_t* phy, phymod_synce_cfg_t* synce_cfg);
int _plp_millenio_firmware_eeprom_upgrade(const millenio_phy_access_t *phy);
int _plp_millenio_phy_fw_init_params_get(const millenio_phy_access_t* phy, millenio_fw_init_params_t* fw_init_params);
int _plp_millenio_phy_autoneg_remote_ability_get(const millenio_phy_access_t* phy, plp_millenio_phymod_autoneg_ability_t* phymod_an_ability);
int _plp_millenio_phy_intr_enable_set(const millenio_phy_access_t* phy, uint32_t enable);
int _plp_millenio_phy_intr_enable_get(const millenio_phy_access_t* phy, uint32_t* enable);
int _plp_millenio_phy_intr_status_get(const millenio_phy_access_t* phy, uint32_t* intr_status);
int _plp_millenio_phy_intr_status_clear(const millenio_phy_access_t* phy, uint32_t intr_clr);
int _plp_millenio_phy_irq_status_dump(const millenio_phy_access_t* phy);
int _plp_millenio_failover_mode_set(const millenio_phy_access_t* phy, plp_millenio_phymod_failover_mode_t failover_mode);
int _plp_millenio_failover_mode_get(const millenio_phy_access_t* phy, plp_millenio_phymod_failover_mode_t* failover_mode);
int _plp_millenio_failover_config_set(const millenio_phy_access_t* phy, phymod_failover_config_t failover_config);
int _plp_millenio_failover_config_get(const millenio_phy_access_t* phy, phymod_failover_config_t* failover_config);
#ifdef PHYMOD_MILLENIOB_SUPPORT
int _millenio_phy_gpio_pin_value_set(const millenio_phy_access_t* phy, int pin_number, plp_millenio_phymod_gpio_mode_t gpio_mode, int value);
int _millenio_phy_gpio_pin_value_get(const millenio_phy_access_t* phy, int pin_number, int* value);
int _millenio_phy_gpio_config_get(const millenio_phy_access_t* phy, int pin_number, plp_millenio_phymod_gpio_mode_t* gpio_mode);
#endif

#endif
