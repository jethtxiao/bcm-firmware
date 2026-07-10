/**
 *
 * @file       chal_lw_afe.c
 * @author  Darren
 * @date     12/01/2016
 * @version 1.0
 *
 * @property	$ Copyright: (c) 2020 Broadcom All Rights Reserved $
 *       No portions of this material may be reproduced in any form without the
 *       written permission of: 
 *               Broadcom
 *               1320 Ridder Park Drive
 *               San Jose, California 95131
 *               United States
 * All information contained in this document/file is Broadcom Limit company
 * private proprietary, trade secret, and remains the property of Broadcom
 * Limited. The intellectual and technical concepts contained herein are
 * proprietary to Broadcom and may be covered by U.S. and Foreign Patents,
 * patents in process, and are protected by trade secret or copyright law.
 * Dissemination of this information or reproduction of this material is strictly
 * forbidden unless prior written permission is obtained from Bloadcom Limited.
 *
 * @brief   this file includes LINE WRAPPER AFE IP block cHAL function implementation.
 *
 * @section
 * 
 */

#ifndef CHAL_LW_AFE_H
#define CHAL_LW_AFE_H

#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************************************
 *
 * Definition -- enum, structure
 *
******************************************************************************/

typedef struct {
    uint8_t ref_freq;
    uint16_t div_int_ratio;
    uint32_t div_frac_ratio;
    uint8_t os_mode;
} lw_pll_cfg_s;



typedef struct {
    uint16_t refclk_ratio_low;
    uint16_t refclk_ratio_high;
} lw_refclk_high_band_t;


typedef struct {
    uint8_t peakn;
} lw_afe_usr_s;

typedef struct lw_pll_inf_s {

    uint32_t div_ratio : 10;
    uint32_t os_mode : 3;
    uint32_t is_shared : 1;
    uint32_t shared_rm : 6;
    uint32_t is_per : 1;
    uint32_t div_frac_ratio;
    uint16_t lw_data_rate;
} lw_pll_inf_t;

/*plp_millenio_refclk and modulation will be used to adapt to different information structure;*/
typedef struct lw_cmode_inf_s {

    uint8_t modulation : 1;

    void** lw_pll;
} lw_cmode_inf_t;

/*plp_millenio_refclk and modulation will be used to adapt to different information structure;*/
typedef struct lw_cmode_single_inf_s {

    uint8_t modulation : 1;

    lw_pll_inf_t lw_pll_cfg;
} lw_cmode_single_inf_t;

/*****************************************************************************
 *
 * Definition -- function prototype
 *
******************************************************************************/

/**
 * @brief chal_lw_pll_config (ubaddr_t bbaddr, uint8_t ref_freq, uint16_t div_int_ratio, unit32_t div_frac_ratio uint8_t port)
 * @details     Configure the PLL based on the reference clock frequency and the divide ratio.
 * @public	
 * @private
 *
 *
 * @param[in]  bbaddr         device base address 
 * @param[in]  ref_freq       Frequency of the reference clock ( only need the integer portion)
 * @param[in]  div_int_ratio  PLL divide ratio (integer part)
 * @param[in]  div_frac_ratio PLL divide ratio (fraction part, 18bits)
 * @param[in]  port           parameter for general purpose
 * @return enum return_result_t
 */

return_result_t chal_lw_pll_config(ubaddr_t bbaddr, uint8_t ref_freq, uint16_t div_int_ratio, uint32_t div_frac_ratio, uint8_t port);

/**
 * @brief chal_lw_pll_cal (ubaddr_t bbaddr, uint8_t port)
 *
 * Run PLL calibration
 *
 * @param[in] bbaddr device base address 
 * @param[in]  port  8bit parameter for general purpose
 * @return enum return_result_t
 */
return_result_t chal_lw_pll_cal(ubaddr_t bbaddr, uint8_t port);

/**
 * @brief chal_lw_pll_chk_lock (ubaddr_t bbaddr, uint8_t *pll_lock, uint8_t port)
 *
 * Check for PLL lock state
 *
 * @param[in] bbaddr device base address 
 * @param[out] pll_lock pointer to store the pll_lock polling state
 * @param[in]  port  8bit parameter for general purpose
 * @return enum return_result_t
 */
return_result_t chal_lw_pll_chk_lock(ubaddr_t bbaddr, uint8_t* pll_lock, uint8_t port);

/**
 * @brief chal_lw_ana_set_peakc ( ubaddr_t bbaddr, uint8_t bin_val , uint8_t port)
 *
 * Set PGA coarse peaking control;
 *
 * @param[in]  bbaddr device base address
 * @param[in]  bin_val value is from 1 to 31
 * @param[in]  port  8bit parameter for general purpose
 * @return enum return_result_t
 */

return_result_t chal_lw_ana_set_peakc(ubaddr_t bbaddr, uint8_t bin_val, uint8_t port);


/**
 * @brief chal_lw_ana_set_peak2c(ubaddr_t bbaddr, uint8_t bin_val , uint8_t port)
 *
 * Set PGA coarse peaking control;
 *
 * @param[in]  bbaddr device base address
 * @param[in]  bin_val value is from 0 to 7
 * @param[in]  port  8bit parameter for general purpose
 * @return enum return_result_t
 */

return_result_t chal_lw_ana_set_peak2c(ubaddr_t bbaddr, uint8_t bin_val , uint8_t port);


/**
 * @brief chal_lw_ana_reset_adcdiv ( ubaddr_t bbaddr, uint8_t port )
 *
 * Reset ADC divider;
 *
 * @param[in]  bbaddr device base address
 * @param[in]  port  8bit parameter for general purpose
 * @return enum return_result_t
 */
return_result_t chal_lw_ana_reset_adcdiv(ubaddr_t bbaddr, uint8_t port);

/**
 * @brief chal_lw_ana_override_pgac ( ubaddr_t bbaddr, uint8_t bin_val, uint8_t port )
 *
 * Override PGA coarse gain value
 * Enter a binary number from 0 to 64 and the function will convert to gray code
 * before sending to Analog
 *
 * @param[in]  bbaddr device base address
 * @param[in]  port  8bit parameter for general purpose
 * @return enum return_result_t
 */

return_result_t chal_lw_ana_override_pgac(ubaddr_t bbaddr, uint8_t bin_val, uint8_t port);

/**
 * @brief chal_lw_ana_powerdown_rx_pi ( ubaddr_t bbaddr, onoff_t on_off, uint8_t port ) 
 *
 * Power down the PI block
 *
 * @param[in]  bbaddr device base address
 * @param[in]  on_off  0:power down; 1:power up
 * @param [in] port  8bit parameter for general purpose
 * @return enum return_result_t
 */

return_result_t chal_lw_ana_powerdown_rx_pi(ubaddr_t bbaddr, onoff_t on_off, uint8_t port);

/**
 * @brief chal_lw_get_pll_info ( ubaddr_t bbaddr, lw_pll_cfg_s *pll_cfg, uint8_t port ) 
 *
 * Get PLL config information from the chip
 *
 * @param[in]  bbaddr device base address
 * @param[in]  pll_cfg pointer to store the PLL configuration 
 * @param [in] port  8bit parameter for general purpose
 * @return void
 */

void chal_lw_get_chip_pll_info(ubaddr_t bbaddr, lw_pll_cfg_s* pll_cfg, uint8_t port);



/**
 * @brief chal_lw_is_nrz_10g(ubaddr_t bbaddr, uint8_t port)
 *
 * check current rate is NRZ 10G or not
 *
 * @param[in]  bbaddr device base address
 * @param [in] port  8bit parameter for general purpose
 * @return 1:rate mode is NRZ 10G; 0:other rate mode
 */

uint8_t chal_lw_is_nrz_10g(ubaddr_t bbaddr, uint8_t port);

#ifdef __cplusplus
}
#endif

#endif
