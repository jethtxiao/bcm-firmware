/**
 *
 * @file    capi_cmd_intf.h
 * @author  Firmware Team
 * @date     12/01/2016
 * @version 1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   this file includes cHAL function implementation.
 *
 * @section
 *
 */
#ifndef CAPI_CMD_INTF_H
#define CAPI_CMD_INTF_H

#ifdef __cplusplus
extern "C" {
#endif

#include "millenio2_fw_regs_public.h"
#include "capi_fw_intf.h"

typedef struct {
    /* Note: FEC PGENs only support PRBS58 & PRBS31 */
    uint8_t pam4_pgen_poly_sel; /* 0=PRBS58, 1=PRBS31, 2=PRBS7, 3=PRBS9, 4=PRBS10, 5=PRBS11, 6=PRBS13, 7=PRBS15, 8=PRBS20, 9=PRBS23, 10=PRBS49,rest=RSVD */
    uint8_t pam4_pgen_dout_inv; /* 1=> Invert PGEN Dout, 0=>Don't */
    uint8_t pam4_pgen_seed_id; /* LFSR Seed = {'d0, 1'b1, pgen_seed_id, 1'b1} */
    uint8_t pam4_pgen_fec_mode; /* 0=>T8, 1=>T12 (JFEC Only) */
} pam4_pgen_cfg_t;

typedef struct {
    /* Note: FEC PMONs only support PRBS58 & PRBS31 */
    uint8_t pam4_pmon_poly_sel; /* 0=PRBS58, 1=PRBS31, 2=PRBS7, 3=PRBS9, 4=PRBS10, 5=PRBS11, 6=PRBS13, 7=PRBS15, 8=PRBS20, 9=PRBS23, 10=PRBS49,rest=RSVD */
    uint8_t pam4_pmon_din_inv; /* 1=> Invert PMON Din, 0=>Don't */
    uint8_t pam4_pmon_lock_thr; /* PMON lock threshold   (0-15) */
    uint8_t pam4_pmon_unlock_thr; /* PMON unlock threshold (0-15) */
    uint8_t pam4_pmon_unlock_tol; /* PMON unlock tolerance (0-127) */
    uint8_t pam4_pmon_relock_ena; /* PMON relock enable (1=>Relock is enabled) */

    uint16_t pam4_pmon_os_mode; /* 0=>T8, 1=>T12 (Line Wrapper RX PMON Only) */
    uint16_t pam4_pmon_even_oddn; /* 0=>T8, 1=>T12 (Line Wrapper RX PMON Only) */
} pam4_pmon_cfg_t;

typedef struct {
    uint32_t pam4_pmon_acc_odd; /* Odd/Burst  BER Accumulator */
    uint32_t pam4_pmon_acc_even; /* Even/Total BER Accumulator */
    uint8_t pam4_pmon_lock_flag; /* Lock Flag */
    uint8_t pam4_pmon_lol_flag; /* LOL Flag */
} pam4_pmon_stat_t;

/**
* @brief      plp_millenio_util_get_package_id(capi_phy_info_t* phy_info_ptr)
* @details    This utility function is to get the package id
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* 
* @return     returns the package id value
*/
uint32_t plp_millenio_util_get_package_id(capi_phy_info_t* phy_info_ptr);

/**
* @brief      plp_millenio_util_get_chip_id(capi_phy_info_t* phy_info_ptr)
* @details    This utility function is to get the chip id
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
*
* @return     returns the chip id value
*/
uint32_t plp_millenio_util_get_chip_id(capi_phy_info_t* phy_info_ptr);

/**
* @brief      plp_millenio_util_phy_id_update(capi_phy_info_t* phy_info_ptr)
* @details    This utility function is to update the phy_id as per package id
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
return_result_t plp_millenio_util_phy_id_update(capi_phy_info_t* phy_info_ptr, uint8_t lane_id);

/**
 * @brief      plp_millenio_capi_send_fw_command(capi_phy_info_t* phy_info_ptr, uint16_t bh_lane_mask, uint16_t lw_lane_mask, uint16_t command_id)
 * @details    This API is used to send CAPI command to firmware
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  bh_lane_mask: client lane mask
 * @param[in]  lw_lane_mask: LW lane mask
 * @param[in]  command_id: command ID
 * 
 * @return     returns the result of the called methode/function
 */
return_result_t plp_millenio_capi_send_fw_command(capi_phy_info_t* phy_info_ptr, uint16_t bh_lane_mask, uint16_t lw_lane_mask, uint16_t command_id);

/**
 * @brief      plp_millenio_capi_send_fw_lane_command(capi_phy_info_t* phy_info_ptr, uint8_t lane_id, uint16_t command_id, common_lane_status_reg_t *lane_status);
 * @details    This API is used to send CAPI lane command to firmware and get lane status
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  lane_id: lane ID
 * @param[in]  lw_lane_mask: LW lane mask
 * @param[in]  command_id: command ID
 * @param[out]  lane_status: lane status output
 * 
 * @return     returns the result of the called methode/function
 */
return_result_t plp_millenio_capi_send_fw_lane_command(capi_phy_info_t* phy_info_ptr, uint8_t lane_id, uint16_t command_id, common_lane_status_reg_t *lane_status);



/**
 * @brief  return_result_t  plp_millenio_pam4_pgen_get_cfg(capi_phy_info_t* phy_info_ptr, pam4_pgen_cfg_t* pam4_pgen_cfg)
 * @detail Get PGEN Configuration
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: Carries device base address
 * @param[in] pgen_cfg:     Pointer to PAM4 PGEN Config Type
 * @return    return_result_t:
*/
return_result_t plp_millenio_pam4_pgen_get_cfg(capi_phy_info_t* phy_info_ptr, pam4_pgen_cfg_t* pam4_pgen_cfg);


/**
 * @brief  return_result_t  plp_millenio_pam4_pmon_get_cfg(capi_phy_info_t* phy_info_ptr, pam4_pmon_cfg_t* pam4_pmon_cfg)
 * @detail Get PMON Configuration
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: Carries device base address
 * @param[in] pmon_cfg:   Pointer to PAM4 PMON Config Type
 * @return    return_result_t:
*/
return_result_t plp_millenio_pam4_pmon_get_cfg(capi_phy_info_t* phy_info_ptr, pam4_pmon_cfg_t* pam4_pmon_cfg);


/**
 * @brief  return_result_t plp_millenio_pam4_pgen_cfg_2(capi_phy_info_t* phy_info_ptr, uint8_t polysel, uint8_t pgen_inv, uint8_t pgen_init)
 * @detail Enable PGEN and start generating PRBS (with PGEN init and invert option).
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: Carries device base address
 * @param[in] polysel: polymonial select (note that FEC PGENs only support polysel = 0 & 1)
 *                       0:  PRBS58   1: PRBS31
 *                       2:  PRBS7    3: PRBS9
 *                       4:  PRBS10   5: PRBS11
 *                       6:  PRBS13   7: PRBS15
 *                       8:  PRBS20   9: PRBS23
 *                       10: PRBS49   11-15: RSVD
 * @param[in] pgen_inv:  1=>pgen data inverted
 * @param[in] pgen_init  1=>initialize PGEN first (will shut off PGEN)
 * @return return_result (Success => PGEN is locked, Error => PGEN is not locked)
*/
return_result_t plp_millenio_pam4_pgen_cfg_2(capi_phy_info_t* phy_info_ptr, uint8_t polysel, uint8_t pgen_inv, uint8_t pgen_init);

/**
 * @brief  return_result_t pam4_pmon_lock_cfg(capi_phy_info_t* phy_info_ptr, uint8_t polysel, uint8_t pmon_inv)
 * @detail Configure PMON lock/unlock/relock
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: Carries device base address
 * @param[in] relock_ena:  0/1:   Relock enable (0=>Disable relock, 1=> Enable relock)
 * @param[in] unlock_tol:  0-127: Number of bit err-ors per clock cycle required to unlock
 * @param[in] unlock_thr:  0-16:  Number of consequtive clocks that unlock_tol must be exceeded to cause unlock (0=> never unlock)
 * @return return_result_t
 */
return_result_t plp_millenio_pam4_pmon_lock_cfg_2(capi_phy_info_t* phy_info_ptr, uint8_t relock_ena, uint8_t unlock_thr, uint8_t unlock_tol, uint8_t lock_thr);

/**
 * @brief  return_result_t plp_millenio_pam4_pmon_lock_rd(capi_phy_info_t* phy_info_ptr)
 * @detail 
 *    Read pmon Lock Flag. Note that the pmon lock flag will never
 *    set if link is down or the BER is too high so do not wait forever.
 *    Just read the lock flag and return its value to the calling function.
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: Carries device base address
 * @return return_result (RR_SUCCESS => locked, RR_ERROR => not locked)
*/
return_result_t plp_millenio_pam4_pmon_lock_rd(capi_phy_info_t* phy_info_ptr);


/**
 * @brief  return_result_t plp_millenio_pam4_pmon_stat_updt(capi_phy_info_t* phy_info_ptr)
 * @detail Update PMON status CDC registers.
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: Carries device base address
 * @return    return_result_t:
*/
return_result_t plp_millenio_pam4_pmon_stat_updt(capi_phy_info_t* phy_info_ptr);


/**
 * @brief  uint32_t pmon_read_err(capi_phy_info_t* phy_info_ptr, uint8_t errsel)
 * @detail Read selected PMON bit err-or accumulator
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: Carries device base address
 * @param[in] errsel:  Err-or accumulator select
 *                        0 = Read LSB/Even Bit Error Accumulator
 *                        1 = Read MSB/Odd  Bit Error Accumulator
 *                        3 = Read Bit Error Accumulator Overflow Flags
 *                        Others = RSVD
 * @return uint32_t:   register read data
*/
uint32_t plp_millenio_pam4_pmon_read_err(capi_phy_info_t* phy_info_ptr, uint8_t errsel);


#ifdef __cplusplus
}
#endif

#endif
