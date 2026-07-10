/**
 *
 * @file    chal_wrapper.h
 * @author  Firmware Team
 * @date    01/18/2017
 * @version 0.2
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief    brief description of the block source file, sequences/flow/etc.
 *
 * @section    description
 * 
 */

/** @file chal_wrapper.h
 *  cAPI prototype definition
 */

#ifndef CHAL_WRAPPER_H
#define CHAL_WRAPPER_H
#include "common_def.h"
#include "capi_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/*Data mode */
typedef enum {

    DMODE_NRZ = 0, /**< NRZ data mode */
    DMODE_EPAM2, /**< EPAM2 data mode */
    DMODE_PAM4, /**< PAM4 data mode */
    DMODE_EPAM4 /**< EPAM4 data mode */
} capi_dmode_e;

/**
 * @brief  plp_millenio_get_bbaddr_top_pam(uint8_t lane_id)
 *
 * Get TOP PAM base address
 * @param[in] lane_id     LW lane ID
 * @return base address
 */
ubaddr_t plp_millenio_get_bbaddr_top_pam(uint8_t lane_id);

/**
 * @brief  plp_millenio_get_bbaddr_coretop_wrapper(uint32_t dcw_id)
 *
 * Get CORETOP wrapper base address
 * @param[in] lane_id     DCW lane ID
 * @return base address
 */
ubaddr_t plp_millenio_get_bbaddr_coretop_wrapper(uint32_t dcw_id);

/**
 * @brief  plp_millenio_capi_lw_get_lane_id( uint32_t bbaddr)
 *
 * Get LW lane ID based on base address
 * @param[in] bbaddr     LW based address
 * @return base address
 */
uint8_t plp_millenio_capi_lw_get_lane_id(uint32_t bbaddr);

/**
 * @brief   plp_millenio_get_bbaddr_dw_chan(uint8_t lane_id)
 *
 *  Get dual wrapper base address
 * @param[in] lane_id     DW lane ID
 * @return base address
 */
ubaddr_t plp_millenio_get_bbaddr_dw_chan(uint8_t lane_id);

/**
 * @brief  plp_millenio_signext_p(uint16_t val, uint8_t msb, uint8_t lsb)
 *
 * get external signed processing
 * @param[in] val     unsigned value
 * @param[in] msb     msb bit location
 * @param[in] lsb     lsb bit location
 * @return base address
 */
int16_t plp_millenio_signext_p(uint16_t val, uint8_t msb, uint8_t lsb);

#ifndef FPGA_PLATFORM
int16_t plp_millenio_signext(uint16_t val, uint16_t msb_mask);
#endif

/**
 * @brief  plp_millenio_capi_lw_pgen_conf (phy_info_t* phy_info_ptr, uint8_t pgen_prbs, uint8_t pgen_inv)
 *
 * Enable LW PGEN.
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param[in] pgen_prbs     PGEN PRBS select (PRBS7=0, PRBS9=1, PRBS11=2, PRBS15=3, PRBS23=4, PRBS31=5, PRBS58=6, PRBS49=7) 
 * @param[in] pgen_inv      PGEN PRBS invert (0: no inverted; 1: inverted)
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_pgen_conf(phy_info_t* phy_info_ptr, uint8_t pgen_prbs, uint8_t pgen_inv);

/**
 * @brief  plp_millenio_capi_lw_pam4_pmon_cfg (phy_info_t* phy_info_ptr, uint8_t polysel, uint8_t pmon_inv)
 * @detail Enable PMON and start checking PRBS.
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param[in] polysel: polymonial set (note that FEC PMONs only support polysel = 0 & 1)
 *              0:  PRBS58   1: PRBS31
 *              2:  PRBS7    3: PRBS9
 *              4:  PRBS10   5: PRBS11
 *              6:  PRBS13   7: PRBS15
 *              8:  PRBS20   9: PRBS23
 *              10: PRBS49   11-15: RSVD
 * @param[in] pmon_inv: pmon data inverted
 * @param[in] is_1g: is 1G mode or not
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_pam4_pmon_cfg(phy_info_t* phy_info_ptr, uint8_t polysel, uint8_t pmon_inv, uint8_t is_1g);

/**
 * @brief  plp_millenio_capi_lw_pam4_pgen_get_cfg (phy_info_t* phy_info_ptr, void *pgen_cfg_ptr)
 * @detail get lw pgen configuration
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param[out] pmon_cfg_ptr: get pgen configuration
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_pam4_pgen_get_cfg(phy_info_t* phy_info_ptr, void* pgen_cfg_ptr);

/**
 * @brief  plp_millenio_capi_lw_pam4_pmon_get_cfg (phy_info_t* phy_info_ptr, void *pmon_cfg_ptr)
 * @detail get lw pmon configuration
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param[out] pmon_cfg_ptr: get pmon configuration
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_pam4_pmon_get_cfg(phy_info_t* phy_info_ptr, void* pmon_cfg_ptr);


/**
 * @brief plp_millenio_chal_lw_rx_pwr_disable_wrapper(phy_info_t* phy_info_ptr,  uint8_t onoff)
 * @details     Reset RX datapath
 * @public
 * @private
 *
 *
 * 
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param[in]  onoff  1 - on, 0 - off 
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */

return_result_t plp_millenio_chal_lw_rx_pwr_disable_wrapper(phy_info_t* phy_info_ptr,  uint8_t onoff);


/**
 * @brief return_result_t plp_millenio_chal_lw_tx_pwr_disable_wrapper(phy_info_t* phy_info_ptr, uint8_t onoff)
 *
 * @details  Disable the Line Wrapper TX. with power operation
 * @public   
 * @private
 * 
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param [in] onoff  1 - on,  0 - off
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_chal_lw_tx_pwr_disable_wrapper(phy_info_t* phy_info_ptr, uint8_t onoff);

/**
 * @brief  plp_millenio_capi_lw_ndfe_lms_lut_rd (phy_info_t* phy_info_ptr, uint8_t raddr)
 *
 * Read NDFE LMS LUT 0 Value
 *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  raddr  0 => LMS LUT[0], 1=> LMS LUT[1]
 * @return DFE value
 */
int32_t plp_millenio_capi_lw_ndfe_lms_lut_rd(phy_info_t* phy_info_ptr, uint8_t raddr);


/**
 * @brief  plp_millenio_capi_lw_set_rx_polarity(phy_info_t* phy_info_ptr, uint8_t pol_flip)
 *
 * Set LW rx polarity
 *
 * @param[in]  phy_info_ptr  phy info having base_addr & port
 * @param[in]  pol_flip polarity value
 * @return  return_result_t
 */
return_result_t plp_millenio_capi_lw_set_rx_polarity(phy_info_t* phy_info_ptr, uint8_t pol_flip);

/**
 * @brief  plp_millenio_capi_lw_get_rx_polarity (phy_info_t* phy_info_ptr)
 *
 * Get LW rx polarity
 *
 * @param[in]  phy_info_ptr  phy info having base_addr & port
 * @return polarity
 */
uint8_t plp_millenio_capi_lw_get_rx_polarity(phy_info_t* phy_info_ptr);

/**
 * @brief  plp_millenio_capi_lw_rd_integ_ppm(phy_info_t* phy_info_ptr)
 *
 * Get Integ PPM
 *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @return int32 integ PPM value
 */
int32_t plp_millenio_capi_lw_rd_integ_ppm(phy_info_t* phy_info_ptr);

/**
 * @brief  plp_millenio_capi_lw_rd_dc_offset (phy_info_t* phy_info_ptr, int8_t *rdptr)
 *
 * Get DC Offset value over channel 0~47
 *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  rdptr:pointer storing 48 channel dc_offset array
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_rd_dc_offset(phy_info_t* phy_info_ptr, int8_t* rdptr);

/**
 * @brief  plp_millenio_capi_lw_get_snr(phy_info_t* phy_info_ptr, uint8_t mode, CAPI_DOUBLE* snr)
 * Calculate SNR value
 * Equation :  SNR = 10 log (signal_value) 10 log (MSE/2^28)
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  snr: store snr value
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_get_snr(phy_info_t* phy_info_ptr, uint8_t mode, CAPI_DOUBLE* snr);

/** Convert the register value to CAPI_FLOAT value
 */
CAPI_FLOAT plp_millenio_format_convert(uint32_t reg_val, uint8_t int_len, uint8_t fract_len);

/** 
 * @brief  plp_millenio_capi_lw_read_tap_all(phy_info_t* phy_info_ptr, uint8_t rd_acc, CAPI_FLOAT* ffe_ptr)
 * Return all 24 FFE TAP coefficient value in one read
 * If rd_acc==0:
 *     COEFF to FFE
 *     Co-efficient = LMS_MFFE_RD_DATA_L (16bit) / 2^4;  (Sxx.4)
 * 
 * Else rd_acc==1 , 
 *     COEFF from LMS 
 *     Co-efficient = LMS_MFFE_RD_DATA_L (32bit) / 2^26;   (S5.26)
 * 
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  rd_acc 1: select rd lms coeff accumulator value; 0: rd lms values on ffe
 * @param[out] ffe_ptr:  piointer to 24*CAPI_FLOAT variants array which will be used to store the read-out FFE coefficients
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_read_tap_all(phy_info_t* phy_info_ptr, uint8_t rd_acc, CAPI_FLOAT* ffe_ptr);

/**
 * @brief  plp_millenio_capi_lw_get_tr_skew(phy_info_t* phy_info_ptr, uint8_t* data_ptr)
 * Read TR SKEW value 
  *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  data_ptr: 8 bit TR skew value
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_get_tr_skew(phy_info_t* phy_info_ptr, uint8_t* data_ptr);

/**
 * @brief  plp_millenio_capi_lw_get_tr_phase(phy_info_t* phy_info_ptr, int16_t* tr_phase)
 * Read TR SKEW value 
  *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  tr_phase: 16 bit TR phase value
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_get_tr_phase(phy_info_t* phy_info_ptr, int16_t* tr_phase);

/**
 * @brief  plp_millenio_capi_lw_get_linkup_time(phy_info_t* phy_info_ptr, uint32_t* linktup_time)
 * Read LW linkup time. If still is not in linkup, then linkup_time=0; unit is ms
  *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  linkup_time: 16 bit ms times
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_get_linkup_time(phy_info_t* phy_info_ptr, uint32_t* linktup_time);

/**
 * @brief  plp_millenio_capi_lw_get_slice_historgram(phy_info_t* phy_info_ptr, CAPI_FLOAT* slice_histogram)
 * Read histogram value: Slice Historgram S3.5
  *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  slice_histogram: CAPI_FLOAT value
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_get_slice_historgram(phy_info_t* phy_info_ptr, CAPI_FLOAT* slice_histogram);
/**
 * @brief plp_millenio_capi_lw_get_chip_pll_info(phy_info_t* phy_info_ptr, void* pll_cfg_ptr)
 *
 * Get LW PLL config information from the chip
 *
 * @param[in]  phy_info_ptr device info
 * @param[in]  pll_cfg pointer to store the PLL configuration 
 * @return return_result_t
 */

return_result_t plp_millenio_capi_lw_get_chip_pll_info(phy_info_t* phy_info_ptr, void* pll_cfg_ptr);

/**
 * @brief plp_millenio_capi_lw_set_chip_pll_ratio(phy_info_t* phy_info_ptr, uint16_t div_int_ratio, uint32_t div_frac_ratio)
 *
 * Config LW PLL ratio
 *
 * @param[in]  phy_info_ptr device info
 * @param[in]  div_int_ratio PLL ratio integer part 
 * @param[in]  div_frac_ratio PLL ratio fraction part 
 * @return return_result_t
 */

return_result_t plp_millenio_capi_lw_set_chip_pll_ratio(phy_info_t* phy_info_ptr, uint16_t div_int_ratio, uint32_t div_frac_ratio);
/**
 * @brief plp_millenio_capi_lw_dump_info ( (void* phy_info_ptr, capi_display_cfg_level_t dump_level ) 
 *
 * Dump LW config information from the chip
 *
 * @param[in]  bbaddr device base address
  * @param [in] port  8bit parameter for general purpose
 * @return void
 */
return_result_t plp_millenio_capi_lw_dump_info(void* phy_info_ptr, capi_cfg_dump_level_t dump_level);

/**
 * @brief plp_millenio_capi_lw_tx_fir_coef_rd(phy_info_t* phy_info_ptr, uint8_t tap_sel, int16_t* coef)
 * @details     Read the FIR coefficient from the select tap
 * @public
 * @private
 *
 *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  tap_sel        Select the tap, posibble value is 0 - 11
 * @param[out] coef           the TXFI coefficient value to program to.
 * @return enum return_result_t
 */
return_result_t plp_millenio_capi_lw_tx_fir_coef_rd(phy_info_t* phy_info_ptr, uint8_t tap_sel, int16_t* coef);

/**
  * @brief        plp_millenio_capi_ml_signext(uint32_t val, uint32_t msb_mask)
  * @details      This function processing signal
  *
  * @ property  None
  * @ public      None
  * @ private    None
  * @ example  None
  *
  * @param[in]  
  * 
  * @return    
  */
int32_t plp_millenio_capi_ml_signext(uint32_t val, uint32_t msb_mask);


/**
 * @brief plp_millenio_capi_lw_config_lnktraining_info (phy_info_t* phy_info_ptr, void* link_trn_info)
 *
 * Config LW link training GP interface
 *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  link_trn_info link training information structure 
 * @return void
 */

return_result_t plp_millenio_capi_lw_config_lnktraining_info(phy_info_t* phy_info_ptr, void* link_trn_info);


/**
 * @brief  plp_millenio_capi_lw_rd_dpga(phy_info_t* phy_info_ptr, int8_t* rdptr)
 *
 * Get DPGA value over channel 0~47
 *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  rdptr:pointer storing 48 channel dpga array
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_rd_dpga(phy_info_t* phy_info_ptr, int8_t* rdptr);

/**
 * @brief  plp_millenio_capi_lw_get_channel_id(phy_info_t* phy_info_ptr, int32_t* channel_id)
 * Read channel ID 
  *
 * @param[in]  bbaddr: device base address
 * @param[in]  channel_id: 32 bit channel ID value
 * @param[in]  phy_info_ptr: capi_phy_info_t pointer
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_get_channel_id(phy_info_t* phy_info_ptr, int32_t* channel_id);


/**
 * @brief      plp_millenio_capi_lw_cfg_adc_clip_start(capi_phy_info_t* phy_info_ptr)
 * @details    This API is used to start to do adc_clip, need wait for at least 20ms, then start to read the adc_clip counter
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_lw_cfg_adc_clip_start(capi_phy_info_t* phy_info_ptr);


/**
 * @brief      plp_millenio_capi_lw_cfg_adc_clip_read(capi_phy_info_t* phy_info_ptr, uint32_t *adc_clip_cnt)
 * @details    This API is used to read the adc_clip counter
 *             Note: This function include the suspend and resume; Don't apply the suspend & resume sequence external;
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_lw_cfg_adc_clip_read(capi_phy_info_t* phy_info_ptr, uint32_t *adc_clip_cnt);

#ifdef __cplusplus
}
#endif
#endif
