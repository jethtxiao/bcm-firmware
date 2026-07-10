/**
 * @file     capi_test_pattern.c 
 * @author   FW Team
 * @date     09-17-2018
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   
 *
 * @section
 * 
 */

#include "capi_test_pattern.h"
#include "capi_log.h"
#include "chal_spec_gen.h"
#include "capi_cmd_intf.h"
#include "regs_common.h"
#include "type_defns.h"



/**
 * @brief      plp_millenio_get_bbaddr_qcw(core_ip_t core_ip, uint8_t lane_id)
 * @details    Get base address of CW for given lane_id on respective quad
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      core_ip : CORE_IP_LW or CORE_IP_CLIENT
 * @param      lane_id : lane index
 *
 * @return     ubaddr_t : qcw base address
 */
ubaddr_t plp_millenio_get_bbaddr_qcw(core_ip_t core_ip, uint8_t lane_id)
{
    ubaddr_t bbaddr = 0x0;
    static uint32_t qcw_bbaddr_line[MAX_HOST_LINE_LANES] = {
                                                    CORE_WRAPPER_CHAN_0_REGS,
                                                    CORE_WRAPPER_CHAN_1_REGS,
                                                    CORE_WRAPPER_CHAN_2_REGS,
                                                    CORE_WRAPPER_CHAN_3_REGS,
                                                    CORE_WRAPPER_CHAN_4_REGS,
                                                    CORE_WRAPPER_CHAN_5_REGS,
                                                    CORE_WRAPPER_CHAN_6_REGS,
                                                    CORE_WRAPPER_CHAN_7_REGS };

    if ((core_ip == CORE_IP_LW) && (lane_id < MAX_HOST_LINE_LANES))
    {
        bbaddr = qcw_bbaddr_line[lane_id];
    }

    return bbaddr;
}

/**
 * @brief      plp_millenio_line_util_set_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
 * @details    Enable or Disable SSPRQ, QPRBS13 test pattern on line side
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr : phy info containing port
 * @param      patt_cfg_ptr : test pattern configuration
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_line_util_set_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
{
    return_result_t ret_code  = RR_SUCCESS;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    uint8_t         lane_index;
    capi_phy_info_t capi_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            /* Disable or enable fault handling based on config option */
            if (patt_cfg_ptr->enable)
                ret_code = plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 1<<lane_index, MODE_CHG_CMD_ENABLE_LW_IGNORE_FAULT);
            else
                ret_code = plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 1<<lane_index, MODE_CHG_CMD_DISABLE_LW_IGNORE_FAULT);
            if (ret_code != RR_SUCCESS) {
                CAPI_LOG_ERROR("test pattern IGNORE_FAULT command failed\n");
            }

            switch(patt_cfg_ptr->type)
            {
                case SSPRQ:
                    CAPI_LOG_INFO("SSPRQ test pattern gen. enable : %d\n", patt_cfg_ptr->enable);
                    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_qcw(CORE_IP_LW, lane_index);
                    ret_code = plp_millenio_chal_line_tx_ssprq_gen_enable(phy_info_ptr, (onoff_t) patt_cfg_ptr->enable, 1, 1);
                    break;

                case QPRBS13:
                    CAPI_LOG_INFO("QPRBS13 test pattern gen. enable : %d\n", patt_cfg_ptr->enable);
                    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_qcw(CORE_IP_LW, lane_index);
                    ret_code = plp_millenio_chal_line_tx_cl94_pgen_enable(phy_info_ptr, (onoff_t) patt_cfg_ptr->enable, 1, 1);
                    break;

                case SQUARE_WAVE:
                    CAPI_LOG_INFO("SQUARE WAVE test pattern gen. enable : %d\n", patt_cfg_ptr->enable);
                    plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &capi_phy, lane_index);
                    plp_millenio_chal_line_square_wave_gen_enable(&capi_phy, (onoff_t) patt_cfg_ptr->enable, patt_cfg_ptr->sq_patt_mode);
                    break;

                default:
                    /* revert back LW Fault handling config */
                    if (!patt_cfg_ptr->enable)
                        plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 1<<lane_index, MODE_CHG_CMD_ENABLE_LW_IGNORE_FAULT);
                    else
                        plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 1<<lane_index, MODE_CHG_CMD_DISABLE_LW_IGNORE_FAULT);

                    ret_code = RR_ERROR_WRONG_INPUT_VALUE;
                    break;
            }
        }
    }

    return ret_code;
}

/**
 * @brief      plp_millenio_line_util_get_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
 * @details    Line side test pattern get function
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr[in]   : phy info containing phy_id, lane_mask and core_ip
 * @param      patt_cfg_ptr       :
 *                    type [in]  : test pattern type input
 *                   enable[out] : test pattern enable status output
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_line_util_get_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
{
    return_result_t ret_code  = RR_SUCCESS;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    uint8_t         lane_index;
    capi_phy_info_t capi_phy  = { 0 };
    uint32_t        ones_pattern  = 0;
    uint32_t        zeros_pattern = 0;

    patt_cfg_ptr->enable = CAPI_DISABLE;
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            phy_info_ptr->base_addr = plp_millenio_get_bbaddr_qcw(CORE_IP_LW, lane_index);
            if (patt_cfg_ptr->type == SSPRQ)
            {
                /* check for SSPRQ enable config */
                ERR_HSIP(patt_cfg_ptr->enable = (capi_enable_t) hsip_rd_field_(phy_info_ptr,
                                       CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER, TX_SSPRQ_GEN_ENABLE));
            }
            else if (patt_cfg_ptr->type == QPRBS13)
            {
                /* check for QPRBS13 enable config */
                ERR_HSIP(patt_cfg_ptr->enable = (capi_enable_t) hsip_rd_field_(phy_info_ptr,
                                                  CORE_WRAPPER_TX_PGEN_CL94_CSR0, PGEN_CL94_ENABLE));
            }
            else if (patt_cfg_ptr->type == SQUARE_WAVE)
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &capi_phy, lane_index);
                ERR_HSIP(patt_cfg_ptr->enable = (capi_enable_t) hsip_rd_field_(&capi_phy,
                        TLB_TX_PAM_PATT_GEN_CONFIG, PATT_GEN_EN));

                /* If square wave pattern is enabled, read one of the pattern
                 * register to get the pattern type */
                if (patt_cfg_ptr->enable)
                {
                    /* Get square pattern type */
                    ERR_HSIP(ones_pattern  = (uint32_t) hsip_rd_reg_(&capi_phy, TX_BH_CTRL_8));
                    ERR_HSIP(zeros_pattern = (uint32_t) hsip_rd_reg_(&capi_phy, TX_BH_CTRL_9));
                    if ((ones_pattern == 0xCCCC) && (zeros_pattern == 0xCCCC))
                        patt_cfg_ptr->sq_patt_mode = ONE_2_CONSECUTIVE;
                    else if ((ones_pattern == 0xF0F0) && (zeros_pattern == 0xF0F0))
                        patt_cfg_ptr->sq_patt_mode = ONE_4_CONSECUTIVE;
                    else if ((ones_pattern == 0xFF00) && (zeros_pattern == 0xFF00))
                        patt_cfg_ptr->sq_patt_mode = ONE_8_CONSECUTIVE;
                    else if ((ones_pattern == 0xFFFF) && (zeros_pattern == 0x0))
                        patt_cfg_ptr->sq_patt_mode = ONE_16_CONSECUTIVE;
                    else
                        patt_cfg_ptr->sq_patt_mode = ONE_PATTERN_NONE;
                }
            }
            else {
                ret_code = RR_ERROR_FEATURE_NOT_SUPPORTED;
                break;
            }

            /* if any one lane found enabled, return to the upper layer */
            if (patt_cfg_ptr->enable)
                break;
        }
    }

    return ret_code;
}

/**
 * @brief      plp_millenio_client_util_set_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
 * @details    test pattern enable for client
 *
 * @param      phy_info_ptr : phy info contains phy_id, base_address
 * @param      patt_cfg_ptr : pattern config input
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_client_util_set_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
{
    return_result_t ret_code  = RR_SUCCESS;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    uint8_t         lane_index;
    capi_phy_info_t capi_phy = { 0 };

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if ((patt_cfg_ptr->type == SSPRQ) || (patt_cfg_ptr->type == SQUARE_WAVE)) {
                ret_code = plp_millenio_capi_send_fw_command(phy_info_ptr,
                                                0x01 << lane_index,
                                                0x00, 
                                                patt_cfg_ptr->enable ? CAPI_FW_CMD_ENABLE_BH_IGNORE_FAULT : CAPI_FW_CMD_DISABLE_BH_IGNORE_FAULT);
            }

            switch(patt_cfg_ptr->type)
            {
                case SSPRQ:
                    CAPI_LOG_INFO("Client: SSPRQ test pattern gen. enable : %d\n", patt_cfg_ptr->enable);
                    if (ret_code == RR_SUCCESS) {
                        if ((0x1 << lane_index) & 0xFF)
                            phy_info_ptr->base_addr = QUAD_SLV01_TOP_0_REGS; /* Lane 0 to 7 */
                        else
                            phy_info_ptr->base_addr = QUAD_SLV01_TOP_1_REGS; /* Lane 8 to 15 */

                        ret_code = plp_millenio_chal_client_tx_ssprq_gen_enable(phy_info_ptr, (lane_index%8), (onoff_t) patt_cfg_ptr->enable, 0, 1, 1);
                    }
                    break;

                case QPRBS13:
                    ret_code = RR_ERROR_FEATURE_NOT_SUPPORTED;
                    break;

                case SQUARE_WAVE:
                    CAPI_LOG_INFO("Client: Square wave test pattern gen. enable : %d\n", patt_cfg_ptr->enable);
                    if (ret_code == RR_SUCCESS) {
                        plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &capi_phy, lane_index);
                        plp_millenio_chal_client_square_wave_gen_enable(&capi_phy, (onoff_t) patt_cfg_ptr->enable, patt_cfg_ptr->sq_patt_mode);
                    }
                    break;

                default:
                    ret_code = RR_ERROR_WRONG_INPUT_VALUE;
                    break;
            }
        }
    }

    return ret_code;
}

/**
 * @brief      plp_millenio_client_util_get_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
 * @details    Client utility function for get test pattern
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr[in]   : phy info containing phy_id, lane_mask and core_ip
 * @param      patt_cfg_ptr       :
 *                    type [in]  : test pattern type input
 *                   enable[out] : test pattern enable status output
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_client_util_get_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
{
    return_result_t ret_code  = RR_SUCCESS;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    uint8_t         lane_index;
    uint16_t        reg_addr;
    uint16_t        reg_val;
    capi_phy_info_t capi_phy = { 0 };
    uint32_t        ones_pattern  = 0;
    uint32_t        zeros_pattern = 0;

    patt_cfg_ptr->enable = CAPI_DISABLE;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (patt_cfg_ptr->type == SSPRQ)
            {
                if ((0x1 << lane_index) & 0xFF)
                    phy_info_ptr->base_addr = QUAD_SLV01_TOP_0_REGS; /* Lane 0 to 7 */
                else
                    phy_info_ptr->base_addr = QUAD_SLV01_TOP_1_REGS; /* Lane 8 to 15 */

                reg_addr = plp_millenio_get_ssprq_gen_reg_offset(lane_index%8);
                ERR_HSIP(reg_val  = (uint16_t)hsip_rd_fields(phy_info_ptr, reg_addr,
                         QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_ENABLE_MASK)); /* MASK is common for all lanes */
                if (reg_val) {
                    patt_cfg_ptr->enable = CAPI_ENABLE;
                }
            }
            else if (patt_cfg_ptr->type == SQUARE_WAVE)
            {
                plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &capi_phy, lane_index);
                ERR_HSIP(patt_cfg_ptr->enable = (capi_enable_t) hsip_rd_field_(&capi_phy,
                        TLB_TX_MILLENIO_PATT_GEN_CONFIG, PATT_GEN_EN));

                /* If square wave pattern is enabled, read one of the pattern
                 * register to get the pattern type */
                if (patt_cfg_ptr->enable)
                {
                    /* Get square pattern type */
                    ERR_HSIP(ones_pattern  = (uint32_t) hsip_rd_reg_(&capi_phy, PATT_GEN_COM_PATT_GEN_SEQ_0));
                    ERR_HSIP(zeros_pattern = (uint32_t) hsip_rd_reg_(&capi_phy, PATT_GEN_COM_PATT_GEN_SEQ_1));
                    if ((ones_pattern == 0xCCCC) && (zeros_pattern == 0xCCCC))
                        patt_cfg_ptr->sq_patt_mode = ONE_2_CONSECUTIVE;
                    else if ((ones_pattern == 0xF0F0) && (zeros_pattern == 0xF0F0))
                        patt_cfg_ptr->sq_patt_mode = ONE_4_CONSECUTIVE;
                    else if ((ones_pattern == 0xFF00) && (zeros_pattern == 0xFF00))
                        patt_cfg_ptr->sq_patt_mode = ONE_8_CONSECUTIVE;
                    else if ((ones_pattern == 0xFFFF) && (zeros_pattern == 0x0))
                        patt_cfg_ptr->sq_patt_mode = ONE_16_CONSECUTIVE;
                    else
                        patt_cfg_ptr->sq_patt_mode = ONE_PATTERN_NONE;
                }
            }
            else {
                ret_code = RR_ERROR_FEATURE_NOT_SUPPORTED;
                break;
            }

            /* if any one lane is enabled, return to the upper layer */
            if (patt_cfg_ptr->enable)
                break;
        }
    }

    return ret_code;
}
