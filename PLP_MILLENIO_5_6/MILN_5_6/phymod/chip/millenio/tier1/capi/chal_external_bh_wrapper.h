/****************************************************************************
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
****************************************************************************/

/**
 *        Millenio CHAL Sample Block header file 
 *
 * @file chal_external_bh_wrapper.h
 * @author 
 * @date 12-01-2016
 * @brief Millenio CHAL Sample Block header file 
 */
#ifndef CHAL_EXTERNAL_BH_WRAPPER_H
#define CHAL_EXTERNAL_BH_WRAPPER_H

#include "common/srds_api_err_code.h"
#include "common/srds_api_types.h"
#include "blackhawk_millenio_types.h"

typedef struct pll_setting_s {
    uint32_t pll_div_ratio;
    uint32_t pll_vco_freq_khz;
    uint32_t refclk_freq_code;
    uint16_t chip_master_mode;
    uint8_t pam_nrzb;
    uint8_t osr_mode;

    /*additional variable for selfcheck */
    uint8_t ams_pll_vco2_15g;
    uint8_t pll_mode;
    uint8_t ams_pll_fracn_sel;
    uint8_t ams_pll_fracn_bypass;
    uint8_t ams_pll_fracn_divrange;
    uint8_t ams_pll_ditheren;
    uint8_t ams_pll_fp3_rh;
    uint8_t ams_pll_fp3_ctrl;
    uint16_t ams_pll_fracn_ndiv_int;
    uint32_t ams_pll_fracn_div;
    uint8_t micro_clk_div;
    uint32_t micro_clk_freq;

} pll_setting_t;

err_code_t plp_millenio_blackhawk_millenio_wrapper_selfcheck_pll(srds_access_t* sa__, pll_setting_t* real_setting);

err_code_t plp_millenio_blackhawk_millenio_wrapper_selfcheck_lane(srds_access_t* sa__, pll_setting_t* real_setting);

err_code_t plp_millenio_blackhawk_millenio_check_pll_lock(srds_access_t* sa__);

/**
 * @brief  ATE version of prbs script
 *
 */
/** 
 * get sys side TX stataus
 * PMD_STATUS, bit9 = tx_diable_ov_val, 1=tx_disabled. 0=tx_enabled
 */
void plp_millenio_bh_link_train_disable_tx_ov(srds_access_t *sa__, uint8_t lane_id);
void plp_millenio_bh_set_txpi(srds_access_t *sa__, uint8_t lane_id, uint8_t val);
void plp_millenio_bh_prbs_gen_enable(srds_access_t *sa__, uint8_t lane_id, uint8_t enable);
void plp_millenio_bh_prbs_chk_enable(srds_access_t *sa__, uint8_t lane_id, uint8_t enable);
void plp_millenio_bh_prbs_gen_config(srds_access_t *sa__, uint8_t lane_id, uint8_t poly);
void plp_millenio_bh_prbs_chk_config(srds_access_t *sa__, uint8_t lane_id, uint8_t poly);
uint8_t plp_millenio_bh_check_prbs_lock(srds_access_t *sa__, uint8_t lane_id);
uint32_t plp_millenio_bh_read_prbs_error_cnt(srds_access_t *sa__, uint8_t lane_id, uint8_t* prbs_lock_loss_lh);

uint16_t plp_millenio_bh_read_bank(srds_access_t *sa__, uint8_t lane_id, uint8_t bank_id);

/** 
 * check sys side LOS
 * Per design team, use !sigdetect for LOS, return 1=LOS; 0=Good_sigdet
 */
uint16_t plp_millenio_blackhawk_millenio_warpper_check_sys_los(srds_access_t* sa__);

/** 
 * Set sys side afe_sigdet_pwdn
 * Per design team, use afe_sigdet_pwdn for RX squelch, 1=pwr_down, 0=pwr_up
 */
void plp_millenio_blackhawk_millenio_warpper_set_afe_sidget_pwdn(srds_access_t* sa__, uint8_t enable);
uint8_t plp_millenio_blackhawk_millenio_warpper_check_afe_sidget_pwdn(srds_access_t* sa__);

/**
 * @brief void plp_millenio_blackhawk_millenio_warpper_rx_pwrdn (srds_access_t *sa__, uint8_t enable)
 * Power down blackhawk Rx lane
 *
 * @param bbaddr - device base address, add this base to access different lane
 * @param enable 
 *       0 - disable pwrdn, turn on 
 *       1 - enable pwrdn, turn off 
 */
err_code_t plp_millenio_blackhawk_millenio_warpper_rx_pwrdn(srds_access_t* sa__, uint8_t enable);

/**
 * @brief void plp_millenio_blackhawk_millenio_warpper_tx_pwrdn (srds_access_t *sa__, uint8_t enable)
 * Power down blackhawk tx lane
 *
 * @param bbaddr - device base address, add this base to access different lane
 * @param enable 
 *       0 - disable pwrdn, turn on 
 *       1 - enable pwrdn, turn off 
 */
err_code_t plp_millenio_blackhawk_millenio_warpper_tx_pwrdn(srds_access_t* sa__, uint8_t enable);

/**
 * @brief void plp_millenio_blackhawk_millenio_rx_restart_oneshot (srds_access_t *sa__, uint8_t enable)
 * Retsrat Rx on one shot
 *
 * @param bbaddr - device base address, add this base to access different lane
 * @param enable 
 */
err_code_t plp_millenio_blackhawk_millenio_rx_restart_oneshot(srds_access_t *sa__, uint8_t enable);

#define rd_ams_rx_dc_offset()                                   _plp_millenio_blackhawk_millenio_pmd_rde_field_byte(sa__, 0xd0c7,8,8,__ERR)
#define wr_ams_rx_dc_offset(wr_val)                             _plp_millenio_blackhawk_millenio_pmd_mwr_reg_byte(sa__, 0xd0c7,0x00ff,0,wr_val)

#endif

