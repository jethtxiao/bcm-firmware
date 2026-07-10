/**
 *
 * @file    capi_cmd_intf.c
 * @author  Firmware Team
 * @date    12/28/2017
 * @version 0.1
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief    brief description of the block source file, sequences/flow/etc.
 *
 * @section  description
 *
 */
#include "access.h"
#include "utils/hr_time.h"
#include "millenio2_fw_regs_public.h"
#include "millenio2_regs_public.h"
#include "millenio2_pp_regs_public.h"
#include "capi.h"
#include "capi_platform_adaptor.h"
#include "capi_cmd_intf.h"
#include "capi_log.h"

#define COMMAND_TIMEOUT_MS 2000

static const ubaddr_t plp_millenio_lw_bbaddr[4] = { TOP_PAM_AMBA_CH0, TOP_PAM_AMBA_CH1, TOP_PAM_AMBA_CH2, TOP_PAM_AMBA_CH3 };

static return_result_t plp_millenio_send_fw_command(capi_phy_info_t* phy_info_ptr, uint16_t bh_lane_mask, uint16_t lw_lane_mask, uint16_t command_id, common_lane_status_reg_t *lane_status);
static common_lane_status_reg_t plp_millenio_get_command_status(capi_phy_info_t* phy_info_ptr, uint8_t lane_id);
static return_result_t plp_millenio_wait_for_command_ack(capi_phy_info_t* phy_info_ptr, uint16_t bh_lane_mask,
    uint16_t lw_lane_mask, uint8_t expected_command_accept_flag, common_lane_status_reg_t *lane_status);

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
uint32_t plp_millenio_util_get_package_id(capi_phy_info_t* phy_info_ptr)
{
    uint32_t package_id = 0;
    uint32_t pkg_id_msb, pkg_id_lsb;

    if (plp_millenio_has_valid_chip_id(phy_info_ptr))
    {
        package_id = plp_millenio_chip_id_to_package_id(phy_info_ptr->chip_id);
    }

    /* if package id is not arrived from phy_info_ptr->chip_id */
    if (!package_id)
    {
        phy_info_ptr->base_addr = OCTAL_TOP_REGS;
        ERR_HSIP(pkg_id_msb = hsip_rd_reg_(phy_info_ptr, OTP_PKG_ID_REG_MSB));
        ERR_HSIP(pkg_id_lsb = hsip_rd_reg_(phy_info_ptr, OTP_PKG_ID_REG_LSB));
        package_id = pkg_id_msb << 16 | pkg_id_lsb;
    }

    return(package_id);
}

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
* @return     returns the package id value
*/
uint32_t plp_millenio_util_get_chip_id(capi_phy_info_t* phy_info_ptr)
{
    uint32_t chip_id;
    uint32_t chip_id_msb, chip_id_lsb;

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    ERR_HSIP(chip_id_msb = hsip_rd_reg_(phy_info_ptr, OTP_CHIP_ID_REG_MSB));
    ERR_HSIP(chip_id_lsb = hsip_rd_reg_(phy_info_ptr, OTP_CHIP_ID_REG_LSB));
    chip_id = chip_id_msb << 16 | chip_id_lsb;

    return(chip_id);
}

/**
* @brief      plp_millenio_util_base_add_update(capi_phy_info_t* phy_info_ptr, uint8_t lane_id)
* @details    This utility function is to update the base_add as per core_ip
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  lane_id: Lane identifier (0-7 for LW), (0-15 for Client), (0-7 for CW)
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_util_base_add_update(capi_phy_info_t* phy_info_ptr, uint8_t lane_id)
{
    if (phy_info_ptr->core_ip == CORE_IP_DW) {
        phy_info_ptr->base_addr = OCTAL_TOP_REGS + COMMON_CW_STATUS_REG;
    } else if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
        phy_info_ptr->base_addr = BLACKHAWK_COM + BH_LANE_STATUS_REG_0 + (lane_id * 4);
    }
    else if (phy_info_ptr->core_ip == CORE_IP_LW) {
        phy_info_ptr->base_addr = plp_millenio_lw_bbaddr[lane_id] + LW_LANE_STATUS_REG;
    } else {
        CAPI_LOG_ERROR("plp_millenio_util_base_add_update() : Invalid core_ip %d\n", phy_info_ptr->core_ip);
        return(RR_ERROR_WRONG_INPUT_VALUE);
    }
    return(RR_SUCCESS);
}

/**
* @brief      plp_millenio_util_phy_id_update(capi_phy_info_t* phy_info_ptr, uint8_t lane_id)
* @details    This utility function is to update the phy_id as per package id
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  lane_id: Lane identifier (0-7 for LW), (0-15 for Client), (0-7 for CW)
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_util_phy_id_update(capi_phy_info_t* phy_info_ptr, uint8_t lane_id)
{

    if (plp_millenio_util_get_package_id(phy_info_ptr) == 0x81724) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                if ((lane_id >= 4) && (lane_id < 8)) {
                   phy_info_ptr->phy_id |= 2;
                }
            } else if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
                if ((lane_id >= 4) && (lane_id < 8)) {
                   phy_info_ptr->phy_id |= 1;
                } else if ((lane_id >= 8) && (lane_id < 12)) {
                   phy_info_ptr->phy_id |= 2;
                } else if ((lane_id >= 12) && (lane_id < 16)) {
                   phy_info_ptr->phy_id |= 3;
                }
            } 
    } else { /* all other products */
            if ((lane_id >= 4) && (lane_id < 8)) {
               phy_info_ptr->phy_id |= 1;
            }
    }

    return(RR_SUCCESS);
}


return_result_t plp_millenio_capi_send_fw_command(capi_phy_info_t* phy_info_ptr, uint16_t bh_lane_mask, uint16_t lw_lane_mask, uint16_t command_id)
{
    return plp_millenio_send_fw_command(phy_info_ptr, bh_lane_mask, lw_lane_mask, command_id, NULL);
}

return_result_t plp_millenio_capi_send_fw_lane_command(capi_phy_info_t* phy_info_ptr, uint8_t lane_id, uint16_t command_id, common_lane_status_reg_t *lane_status)
{
    uint16_t bh_lane_mask = 0, lw_lane_mask = 0;

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        bh_lane_mask = 1 << lane_id;
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        lw_lane_mask = 1 << lane_id;
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);

    return plp_millenio_send_fw_command(phy_info_ptr, bh_lane_mask, lw_lane_mask, command_id, lane_status);        
}

/* Millenio 81358 PRTAD Mapping
* BH and DSP core registers for lane 0-3 use PRTAD = 0. Lane 4-7 use PRTAD = 1.
* Octal Core registers can be accessed by both PRTAD = 0 or 1
* PRTAD mentioned here are offset w.r.t. base address formed by PRTAD[4:1] input.
*   Millenio 81724 PRTAD Mapping
* DSP core registers for lane 0..3 use PRTAD = 0, and Lane 4-7 use PRTAD = 2.
* BH core registers lane0-3 use PRTAD=0, lane4-7 use PRTAD=1, lane8-11 use PRTAD=2, lane11-15 use PRTAD=3
* Octal Core registers can be accessed by any of the 4 PRTADs.
* PRTAD mentioned here are offset w.r.t. base address PRTAD[4:2]
*/
static uint8_t plp_millenio_bh_lane_to_prtad_81358[] = {
    0, 0, 0, 0,
    1, 1, 1, 1};
static uint8_t plp_millenio_lw_lane_to_prtad_81358[] = {
    0, 0, 0, 0,
    1, 1, 1, 1};
static uint8_t plp_millenio_bh_lane_to_prtad_81724[] = {
    0, 0, 0, 0,
    1, 1, 1, 1,
    2, 2, 2, 2,
    3, 3, 3, 3};
static uint8_t plp_millenio_lw_lane_to_prtad_81724[] = {
    0, 0, 0, 0,
    2, 2, 2, 2};


uint8_t plp_millenio_get_prtad_from_laneid(uint8_t lane_id, core_ip_t core_ip, uint32_t package_id)
{
    uint8_t prtad = 0;

   if (package_id == 0x81724) {
        if (core_ip == CORE_IP_CLIENT)
            prtad = plp_millenio_bh_lane_to_prtad_81724[lane_id];
        else if (core_ip == CORE_IP_LW)
            prtad = plp_millenio_lw_lane_to_prtad_81724[lane_id];
    } else{
        if (core_ip == CORE_IP_CLIENT)
            prtad = plp_millenio_bh_lane_to_prtad_81358[lane_id];
        else if (core_ip == CORE_IP_LW)
            prtad = plp_millenio_lw_lane_to_prtad_81358[lane_id];
    }

    return prtad;
}

return_result_t plp_millenio_send_fw_command(capi_phy_info_t* phy_info_ptr, uint16_t bh_lane_mask, uint16_t lw_lane_mask, uint16_t command_id, common_lane_status_reg_t *lane_status)
{
    common_lane_command_reg_t common_lane_command_reg;
    return_result_t ret = RR_SUCCESS;   

    if (command_id >= CAPI_FW_CMD_LAST_CMD) {
        CAPI_LOG_ERROR("Invalid command %u\n", command_id);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    common_lane_command_reg.words = 0;
    common_lane_command_reg.fields.command = command_id;
    common_lane_command_reg.fields.command_change = 1;

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    hsip_wr_reg_(phy_info_ptr, COMMON_BH_LANE_MASK_REG, bh_lane_mask);
    hsip_wr_reg_(phy_info_ptr, COMMON_LW_LANE_MASK_REG, lw_lane_mask);
    hsip_wr_reg_(phy_info_ptr, COMMON_CW_COMMAND_REG, common_lane_command_reg.words);

    /* wait for command is accepted and get lane status for single lane command */
    if (plp_millenio_wait_for_command_ack(phy_info_ptr, bh_lane_mask, lw_lane_mask, 1, lane_status) != RR_SUCCESS) {
        CAPI_LOG_ERROR("Timeout waiting for command %u ACK\n", command_id);
        ret = RR_ERROR;
    }

    common_lane_command_reg.fields.command_change = 0;

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    hsip_wr_reg_(phy_info_ptr, COMMON_CW_COMMAND_REG, common_lane_command_reg.words);

    if (plp_millenio_wait_for_command_ack(phy_info_ptr, bh_lane_mask, lw_lane_mask, 0, NULL) != RR_SUCCESS) {
        CAPI_LOG_ERROR("Timeout waiting for command %u ACK\n", command_id);
        ret = RR_ERROR;
    }

    return ret;
}

return_result_t plp_millenio_wait_for_command_ack(capi_phy_info_t* phy_info_ptr, uint16_t bh_lane_mask,
    uint16_t lw_lane_mask, uint8_t expected_command_accept_flag, common_lane_status_reg_t *lane_status)
{
    capi_phy_info_t phy_info;
    uint8_t lane_id;
    uint16_t bh_command_accepted_mask = 0, lw_command_accepted_mask = 0;
    uint8_t dw_command_accepted = ~expected_command_accept_flag;
    int timeout;

    common_lane_status_reg_t common_lane_status;
    uint32_t pkg_id;
    uint16_t max_lanes;
    memcpy((void*)&phy_info, phy_info_ptr, sizeof(capi_phy_info_t));
    
    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    pkg_id = plp_millenio_util_get_package_id(phy_info_ptr);

    for (timeout = 0; timeout < COMMAND_TIMEOUT_MS; timeout++) {
        plp_millenio_delay_ms(1);

        phy_info.core_ip = CORE_IP_CLIENT;
        max_lanes = MAX_LANES(&phy_info);
        for (lane_id = 0; lane_id < max_lanes; lane_id++) {
            if (bh_lane_mask & (1 << lane_id)) {
                phy_info.phy_id = phy_info_ptr->phy_id + plp_millenio_get_prtad_from_laneid(lane_id, phy_info.core_ip, pkg_id);
                common_lane_status = plp_millenio_get_command_status(&phy_info, lane_id % 4);
                if (common_lane_status.fields.command_accepted == expected_command_accept_flag) {
                    bh_command_accepted_mask |= (1 << lane_id);
                    if (lane_status)
                        *lane_status = common_lane_status;
                }
                (void) common_lane_status;
            }
        }

        phy_info.phy_id = phy_info_ptr->phy_id;
        phy_info.core_ip = CORE_IP_LW;
        max_lanes = MAX_LANES(&phy_info);
        for (lane_id = 0; lane_id < max_lanes; lane_id++) {
            if (lw_lane_mask & (1 << lane_id)) {
                phy_info.phy_id = phy_info_ptr->phy_id + plp_millenio_get_prtad_from_laneid(lane_id, phy_info.core_ip, pkg_id);
                common_lane_status = plp_millenio_get_command_status(&phy_info, lane_id % 4);
                if (common_lane_status.fields.command_accepted == expected_command_accept_flag) {
                    lw_command_accepted_mask |= (1 << lane_id);
                    if (lane_status)
                        *lane_status = common_lane_status;                   
                }
                (void) common_lane_status;
            }
        }

        if (dw_command_accepted != expected_command_accept_flag) {
            phy_info.core_ip = CORE_IP_DW;
            phy_info.phy_id = phy_info_ptr->phy_id;
            common_lane_status = plp_millenio_get_command_status(&phy_info, lane_id % 4);
            dw_command_accepted = (uint8_t)common_lane_status.fields.command_accepted;
            (void) common_lane_status;
        }

        if (bh_command_accepted_mask == bh_lane_mask &&
            lw_command_accepted_mask == lw_lane_mask && 
            dw_command_accepted == expected_command_accept_flag) {
            break;
        }
    }

    if (timeout >= COMMAND_TIMEOUT_MS) {
        CAPI_LOG_ERROR("Timeout waiting for command ACK %d, bh_lane_mask %x %x lw_lane_mask %x %x dw %d\n",
            expected_command_accept_flag,
            bh_lane_mask, bh_command_accepted_mask,
            lw_lane_mask, lw_command_accepted_mask,
            dw_command_accepted);
        if (lane_status)
            lane_status->words = 0;
        return RR_ERROR;
    }
    else
        return RR_SUCCESS;
}

common_lane_status_reg_t plp_millenio_get_command_status(capi_phy_info_t* phy_info_ptr, uint8_t lane_id)
{
    common_lane_status_reg_t common_lane_status_reg;
    /*uint16_t try_counter = 0;
    return_result_t ret = RR_SUCCESS; */
    uint32_t cmd_status_reg_addr = 0;
    
    if (lane_id >= 4 ) {
        CAPI_LOG_ERROR("Invalid lane %d\n", lane_id);
        common_lane_status_reg.words = 0;
        return common_lane_status_reg;
    }

    if (phy_info_ptr->core_ip == CORE_IP_DW) {
        cmd_status_reg_addr = OCTAL_TOP_REGS + COMMON_CW_STATUS_REG;
    }
    else if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
        cmd_status_reg_addr = BLACKHAWK_COM + BH_LANE_STATUS_REG_0 + lane_id * 4;
    }
    else if (phy_info_ptr->core_ip == CORE_IP_LW) {
        cmd_status_reg_addr = plp_millenio_lw_bbaddr[lane_id] + LW_LANE_STATUS_REG;
    }
    else {
        /*assert(false); */
        CAPI_LOG_ERROR("Invalid core_ip %d\n", phy_info_ptr->core_ip);
    }

    phy_info_ptr->base_addr = cmd_status_reg_addr;
    ERR_HSIP_NO_CHK(common_lane_status_reg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, 0));
    return common_lane_status_reg;
    /*return (common_lane_status_reg.fields.command_accepted == 1); */
    /* TO DO: check common_lane_status_reg.fields.error_code? */
}

/**
 * @brief  void  plp_millenio_pam4_pgen_get_cfg(capi_phy_info_t* phy_info_ptr, pam4_pgen_cfg_t* pam4_pgen_cfg)
 * @detail Get PGEN Configuration
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: Carries device base address
 * @param[in] pgen_cfg:     Pointer to PAM4 PGEN Config Type
 * @return    void:
*/
return_result_t plp_millenio_pam4_pgen_get_cfg(capi_phy_info_t* phy_info_ptr, pam4_pgen_cfg_t* pam4_pgen_cfg)
{
    uint16_t reg_rdata;

    ERR_HSIP(pam4_pgen_cfg->pam4_pgen_poly_sel = hsip_rd_field_(phy_info_ptr, PGEN_CSR1, MD_PGEN_POLY_SEL));
    ERR_HSIP(pam4_pgen_cfg->pam4_pgen_dout_inv = hsip_rd_field_(phy_info_ptr, PGEN_CSR1, MD_PGEN_DOUT_INV));
    ERR_HSIP(pam4_pgen_cfg->pam4_pgen_seed_id  = hsip_rd_field_(phy_info_ptr, PGEN_CSR1, MD_PGEN_SEED_ID));

    ERR_HSIP(reg_rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, PGEN_CSR0));
    pam4_pgen_cfg->pam4_pgen_fec_mode = reg_rdata & 0x0020; /* md_pgen_fec_mode = PGEN_CSR0[5] if it exists */

    return (RR_SUCCESS);
}

/**
 * @brief  void  plp_millenio_pam4_pmon_get_cfg(capi_phy_info_t* phy_info_ptr, pam4_pmon_cfg_t* pam4_pmon_cfg)
 * @detail Get PMON Configuration
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: Carries device base address
 * @param[in] pmon_cfg:   Pointer to PAM4 PMON Config Type
 * @return    void:
*/
return_result_t plp_millenio_pam4_pmon_get_cfg(capi_phy_info_t* phy_info_ptr, pam4_pmon_cfg_t* pam4_pmon_cfg)
{
    uint16_t reg_rdata;

    ERR_HSIP(pam4_pmon_cfg->pam4_pmon_poly_sel   = hsip_rd_field_(phy_info_ptr, PMON_CSR1, MD_PMON_POLY_SEL));
    ERR_HSIP(pam4_pmon_cfg->pam4_pmon_din_inv    = hsip_rd_field_(phy_info_ptr, PMON_CSR1, MD_PMON_DIN_INV));
    ERR_HSIP(pam4_pmon_cfg->pam4_pmon_lock_thr   = hsip_rd_field_(phy_info_ptr, PMON_CSR1, MD_PMON_LOCK_THR));
    ERR_HSIP(pam4_pmon_cfg->pam4_pmon_unlock_thr = hsip_rd_field_(phy_info_ptr, PMON_CSR2, MD_PMON_UNLOCK_THR));
    ERR_HSIP(pam4_pmon_cfg->pam4_pmon_unlock_tol = hsip_rd_field_(phy_info_ptr, PMON_CSR2, MD_PMON_UNLOCK_TOL));
    ERR_HSIP(pam4_pmon_cfg->pam4_pmon_relock_ena = hsip_rd_field_(phy_info_ptr, PMON_CSR2, MD_PMON_RELOCK_ENA));

    ERR_HSIP(reg_rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, PMON_CSR1));
    pam4_pmon_cfg->pam4_pmon_os_mode = reg_rdata & 0x8000; /* md_pmon_os_mode   = PMON_CSR1[15] if it exists */
    pam4_pmon_cfg->pam4_pmon_even_oddn = reg_rdata & 0x4000; /* md_pmon_even_oddn = PMON_CSR1[14] if it exists */
    return (RR_SUCCESS);
}

/**
 * @brief  return_result_t plp_millenio_pam4_pmon_cfg_wr (capi_phy_info_t *phy_info_ptr)
 * @detail Write configuration into PMON CDC registers
 * @public 
 * @private 
 * 
 * @param[in] bbaddr:  device base address
 * @param[in] port:    8-bit parameter for general purpose
 * @return    void:
*/
return_result_t plp_millenio_pam4_pmon_cfg_wr(capi_phy_info_t* phy_info_ptr)
{
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_CFG_WSTB, 0x1);
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_CFG_WSTB, 0x0);
    plp_millenio_pam4_pmon_stat_updt(phy_info_ptr); /* update status */

    return (RR_SUCCESS);
}

/**
 * @brief  return_result_t plp_millenio_pam4_pgen_stat_updt (capi_phy_info_t* phy_info_ptr)
 * @detail Update PGEN status CDC registers.
 * @public 
 * @private 
 * 
 * @param[in] bbaddr:  device base address
 * @param[in] port:    8-bit parameter for general purpose
 * @return    void:
*/
return_result_t plp_millenio_pam4_pgen_stat_updt(capi_phy_info_t* phy_info_ptr)
{
    hsip_wr_field_(phy_info_ptr, PGEN_CSR0, MD_PGEN_STAT_UPDT, 0x0);
    hsip_wr_field_(phy_info_ptr, PGEN_CSR0, MD_PGEN_STAT_UPDT, 0x1);
    hsip_wr_field_(phy_info_ptr, PGEN_CSR0, MD_PGEN_STAT_UPDT, 0x0);
    return (RR_SUCCESS);
}

/**
 * @brief  return_result_t plp_millenio_pam4_pgen_cfg_wr (capi_phy_info_t *phy_info_ptr)
 * @detail Write configuration into PGEN CDC registers.
 * @public 
 * @private 
 * 
 * @param[in] bbaddr:  device base address
 * @param[in] port:    8-bit parameter for general purpose
 * @return    return_result_t:
*/
return_result_t plp_millenio_pam4_pgen_cfg_wr(capi_phy_info_t *phy_info_ptr)
{
    hsip_wr_field_(phy_info_ptr, PGEN_CSR0, MD_PGEN_CFG_WSTB, 0x0);
    hsip_wr_field_(phy_info_ptr, PGEN_CSR0, MD_PGEN_CFG_WSTB, 0x1);
    hsip_wr_field_(phy_info_ptr, PGEN_CSR0, MD_PGEN_CFG_WSTB, 0x0);
    plp_millenio_pam4_pgen_stat_updt(phy_info_ptr); /* update status */
    return (RR_SUCCESS);
}

/**
 * @brief  void plp_millenio_pam4_pgen_init (capi_phy_info_t* phy_info_ptr)
 * @detail Initialize the PGEN block: Places the PGEN registers into their power-up reset states
 *           When onoff = OFF: Exit with PGEN disabled, clock off, and S/W reset active.
 *           When onoff = ON:  Exit with PGEN disabled, clock on,  and S/W reset inactive.
 * @public 
 * @private 
 * 
 * @param[in] bbaddr:  device base address
 * @param[in] port:    8-bit parameter for general purpose
 * @return    return_result_t:
*/
return_result_t plp_millenio_pam4_pgen_init(capi_phy_info_t* phy_info_ptr)
{
    hsip_wr_reg_(phy_info_ptr, PGEN_CSR0, 0x0001); /* enable=0, sw_rstn=0, clk_dis=1 */
    hsip_wr_reg_(phy_info_ptr, PGEN_CSR1, 0x0000); /* Poly=PRBS58 */
    hsip_wr_reg_(phy_info_ptr, PGEN_CSR2, 0x0000); /* Don't Generate Any Err-ors */
    plp_millenio_pam4_pgen_cfg_wr(phy_info_ptr); /* update config & status */
    return (RR_SUCCESS);
}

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
return_result_t plp_millenio_pam4_pgen_cfg_2(capi_phy_info_t* phy_info_ptr, uint8_t polysel, uint8_t pgen_inv, uint8_t pgen_init)
{
    /* Optionally Initialize PGEN First */
    if (pgen_init) plp_millenio_pam4_pgen_init(phy_info_ptr);

    /* Configure PGEN */
    hsip_wr_field_(phy_info_ptr, PGEN_CSR0, MD_PGEN_CLK_DIS, 0x0); /* Turn on Clock (in case it's off) */
    hsip_wr_field_(phy_info_ptr, PGEN_CSR0, MD_PGEN_SW_RSTN, 0x1); /* Un-reset (in case it's reset) */
    hsip_wr_field_(phy_info_ptr, PGEN_CSR1, MD_PGEN_POLY_SEL, (0xf && polysel)); /* Set poly */
    hsip_wr_field_(phy_info_ptr, PGEN_CSR1, MD_PGEN_DOUT_INV, (0x1 && pgen_inv)); /* Set/Clear Dout Invert */
    plp_millenio_pam4_pgen_cfg_wr(phy_info_ptr); /* write config */
    plp_millenio_pam4_pgen_stat_updt(phy_info_ptr); /* Update status */
    return RR_SUCCESS;
}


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
return_result_t plp_millenio_pam4_pmon_lock_cfg_2(capi_phy_info_t* phy_info_ptr, uint8_t relock_ena, uint8_t unlock_thr, uint8_t unlock_tol, uint8_t lock_thr)
{
    hsip_wr_field_(phy_info_ptr, PMON_CSR2, MD_PMON_UNLOCK_TOL, unlock_tol & 0x7f); /* Set Unlock Tolerance */
    hsip_wr_field_(phy_info_ptr, PMON_CSR2, MD_PMON_UNLOCK_THR, unlock_thr & 0x0f); /* Set Unlock Threshold */
    hsip_wr_field_(phy_info_ptr, PMON_CSR2, MD_PMON_RELOCK_ENA, relock_ena & 0x01); /* Set Relock Enable */
    hsip_wr_field_(phy_info_ptr, PMON_CSR1, MD_PMON_LOCK_THR, lock_thr & 0xf); /* lock thr */
    plp_millenio_pam4_pmon_cfg_wr(phy_info_ptr); /* write config */
    plp_millenio_pam4_pmon_stat_updt(phy_info_ptr); /* Update status */
    return (RR_SUCCESS);
}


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
return_result_t plp_millenio_pam4_pmon_lock_rd(capi_phy_info_t* phy_info_ptr)
{
    uint8_t reg_val = 0, loop_cnt = 0;
    /* Lock flag should set in just a few clock cycles if it's going to set so only loop 8 times */
    while (loop_cnt < 8) {
        plp_millenio_pam4_pmon_stat_updt(phy_info_ptr); /* Update status */
        ERR_HSIP(reg_val = hsip_rd_field_(phy_info_ptr, PMON_CSR0, PMON_MD_LOCK_F));
        if (reg_val == 0x01)
            break;
        else
            loop_cnt++;
    }
    if (reg_val == 0x01)
        return RR_SUCCESS;
    else
        return RR_ERROR;
}

/**
 * @brief  return_result_t plp_millenio_pam4_pmon_stat_updt(capi_phy_info_t* phy_info_ptr)
 * @detail Update PMON status CDC registers.
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: Carries device base address
 * @return    return_result_t:
*/
return_result_t plp_millenio_pam4_pmon_stat_updt(capi_phy_info_t* phy_info_ptr)
{
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_STAT_UPDT, 0x1);
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_STAT_UPDT, 0x0);
    return (RR_SUCCESS);
}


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
uint32_t plp_millenio_pam4_pmon_read_err(capi_phy_info_t* phy_info_ptr, uint8_t errsel)
{
    uint16_t reg_data_lo, reg_data_hi;
    uint32_t reg_data;

    if (errsel == 0) {
        ERR_HSIP(reg_data_lo = hsip_rd_field_(phy_info_ptr, PMON_CHK_CSR5, PMON_MD_BERR_VALUE_EVEN_LO)); /* LSB BERs */
        ERR_HSIP(reg_data_hi = hsip_rd_field_(phy_info_ptr, PMON_CHK_CSR6, PMON_MD_BERR_VALUE_EVEN_HI));
        reg_data = (reg_data_hi << 16) | reg_data_lo;
    } else if (errsel == 1) {
        ERR_HSIP(reg_data_lo = hsip_rd_field_(phy_info_ptr, PMON_CHK_CSR3, PMON_MD_BERR_VALUE_ODD_LO)); /* MSB BERs */
        ERR_HSIP(reg_data_hi = hsip_rd_field_(phy_info_ptr, PMON_CHK_CSR4, PMON_MD_BERR_VALUE_ODD_HI));
        reg_data = (reg_data_hi << 16) | reg_data_lo;
    } else {
        ERR_HSIP(reg_data_lo = hsip_rd_field_(phy_info_ptr, PMON_CHK_CSR0, PMON_MD_BERR_OFLOW_EVEN)); /* LSB BER Acc Overflow */
        ERR_HSIP(reg_data_hi = hsip_rd_field_(phy_info_ptr, PMON_CHK_CSR0, PMON_MD_BERR_OFLOW_ODD)); /* MSB BER Acc Overflow */
        reg_data = ((0x01 & reg_data_hi) << 1) | (0x01 & reg_data_lo); /* [1:0] = {MSB_OFLOW, LSB_OFLOW} */
    }
    return reg_data;
}

