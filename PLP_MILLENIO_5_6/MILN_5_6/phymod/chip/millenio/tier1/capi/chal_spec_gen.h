/** 
 * @file   chal_spec_gen.h
 * @author FW Team
 * @date   9/14/2018
 * @version 1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief  This file includes Millenio2 Line Side SSPRQ & QPRBS13 Generator IP blocks cHAL function implementation
 *
 */

#ifndef CHAL_SPEC_GEN_H
#define CHAL_SPEC_GEN_H

/**
 * @brief  return_result_t plp_millenio_chal_line_tx_ssprq_gen_enable (phy_info_t* phy_info_ptr, onoff_t onoff, uint8_t nogray, uint8_t noswap)
 *
 * @details  Enable/Disable Line Side TX SSPRQ Pattern Generator Block
 *
 * @param[in]  phy_info_ptr  : phy_info containing port and device base address 
 * @param[in]  onoff         : ON:  SSPRQ Pattern Generator On
 *                           : OFF: SSPRQ Pattern Generator Off
 * @param[in] nogray         : 1 => Do not gray code  SSPRQ generator output, 0 => Do Gray Code
 * @param[in] noswap         : 1 => Do not 2-bit swap SSPRQ generator output, 0 => Do Bit Swap
 *                           :    Set these two to 1 if you are doing swap/gray in the LW TX
 * @return void
 */
return_result_t plp_millenio_chal_line_tx_ssprq_gen_enable (phy_info_t* phy_info_ptr, onoff_t onoff, uint8_t nogray, uint8_t noswap);

/**
 * @brief  return_result_t plp_millenio_chal_line_tx_cl94_pgen_enable (phy_info_t* phy_info_ptr, onoff_t onoff, uint8_t tfrm_disab, uint8_t pinv_disab)
 *
 * @details  Enable/Disable Line Side TX QPRBS13 (CL94) Pattern Generator Block
 *
 * @param[in]  phy_info_ptr  : phy_info containing port and device base address 
 * @param[in]  onoff         : ON:  CL94 QPRBS13 Pattern Generator On
 *                           : OFF: CL94 QPRBS13 Pattern Generator Off
 * @param[in] tfrm_disab     : 0: Generate 31096 bit long training frame, 1=> Don't
 * @param[in] pinv_disab     : 0: Invert PRBS data every 8191 bits, 1=> Don't
 *                           :    Both of these should normally be set to 0
 * @return void
 */
return_result_t plp_millenio_chal_line_tx_cl94_pgen_enable (phy_info_t* phy_info_ptr, onoff_t onoff, uint8_t tfrm_disab, uint8_t pinv_disab);

/**
 * @brief  void plp_millenio_chal_client_tx_ssprq_gen_enable (ubaddr_t bbaddr, unit8_t chsel, onoff_t onoff, unit8_t halfspeed, uint8_t nogray, uint8_t noswap, uint8_t port)
 *
 * @details  Enable/Disable Client Side TX SSPRQ Pattern Generator Block
 *
 * @param[in]  bbaddr        : device base address
 * @param[in]  chsel         : channel select (0-7)
 * @param[in]  onoff         : ON:  SSPRQ Pattern Generator On
 *                           : OFF: SSPRQ Pattern Generator Off
 * @param[in] halfspeed      : 0=> Normal/Full Speed (PAM4) Mode, 1=> Half-Speed (NRZ) Mode, 
 * @param[in] nogray         : 1 => Do not gray code  SSPRQ generator output, 0 => Do Gray Code
 * @param[in] noswap         : 1 => Do not 2-bit swap SSPRQ generator output, 0 => Do Bit Swap
 *                           :    Set these two to 1 if you are doing swap/gray in the LW TX
 * @param  port              : 8-bit parameter for general purpose
 * @return void
 */
return_result_t plp_millenio_chal_client_tx_ssprq_gen_enable (phy_info_t* phy_info_ptr, uint8_t lane_id,
                          onoff_t onoff, uint8_t halfspeed, uint8_t nogray, uint8_t noswap);

uint32_t plp_millenio_get_ssprq_gen_reg_offset(uint16_t lane_id);

/**
 * @brief      plp_millenio_chal_line_square_wave_gen_enable (phy_info_t* phy_info_ptr, onoff_t onoff, square_wave_pattern_t patt_mode)
 * @details    Generates square wave for the given pattern on line side
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr[in]  : phy info containing base_addr and phy_id
 * @param      onoff[in]         : enable/disable
 * @param      patt_mode[in]     : square wave pattern mode
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_chal_line_square_wave_gen_enable (phy_info_t*           phy_info_ptr,
                                                  onoff_t               onoff,
                                                  square_wave_pattern_t patt_mode);

/**
 * @brief      plp_millenio_chal_client_square_wave_gen_enable (phy_info_t* phy_info_ptr, onoff_t onoff, square_wave_pattern_t patt_mode)
 * @details    Generates square wave pattern for given mode on line side
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr[in]  : phy info containing base_addr and phy_id
 * @param      onoff[in]         : enable/disable
 * @param      patt_mode[in]     : square wave pattern mode
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_chal_client_square_wave_gen_enable (phy_info_t*           phy_info_ptr,
                                                    onoff_t               onoff,
                                                    square_wave_pattern_t patt_mode);

#endif  /*CHAL_SPEC_GEN_H*/
