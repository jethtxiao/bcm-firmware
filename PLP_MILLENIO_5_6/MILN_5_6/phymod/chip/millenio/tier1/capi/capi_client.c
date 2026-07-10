/**
 *
 * @file    capi_client.c
 * @author  Firmware Team
 * @date    01/08/2018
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
#include "chal_bh_wrapper.h"
#include "indirectmdio.h"
#include "capi.h"
#include "chal_wrapper.h"
#include "regs_common.h"
#include "utils/logger.h"
#include "millenio_memory_map.h"
#include "capi_platform_adaptor.h"
#include "capi_cmd_intf.h"
#include "capi_client.h"
#include "capi_log.h"

extern return_result_t plp_millenio_get_port_status(capi_phy_info_t* phy_info_ptr, uint32_t pkg_id, uint8_t port_idx, octal_port_mode_status1_reg_t* pmode_st1, octal_port_mode_status2_reg_t* pmode_st2,octal_port_mode_status3_reg_t* pmode_st3, octal_port_mode_status4_reg_t* pmode_st4);

#define CMD_GAP_DELAY 10

/* Error-check a blackhawk function call, returning RR_ERROR if it fails. */
#define CAPI_CLIENT_EFUN(expr)                      \
    do {                                            \
    err_code_t __err = (err_code_t)expr;        \
    if (__err != ERR_CODE_NONE)                 \
    return RR_ERROR;             \
    } while (0)

/*static capi_context_t capi_ctx = { 200, 3000, { 0x00, 0x00 } };*/

const static uint16_t plp_millenio_client_polarity[][2] = {{0x6D2A, 0xAAD5},  /*Pkg ID 81724*/
                                          {0xB9, 0x44},  /*Pkg ID 59850, Millenio test chip*/
                                          {0xA9, 0x54},  /*Pkg ID 81358*/
                                          {0x55, 0x55},  /*Pkg ID 81181*/
                                          {0x51, 0x02},  /*Pkg ID 81356, die0*/
                                          {0x30, 0x00},  /*Pkg ID 81356, die1*/
                                          {0x55, 0x54},  /*Pkg ID 81182 */
                                          {0x00, 0x00}};  /*Pkg ID otherwise*/

return_result_t plp_millenio_client_util_error_code_2_return_result(const err_code_t client_error_code)
{
    switch (client_error_code) {
    case ERR_CODE_NONE:
        return (RR_SUCCESS);

    case ERR_CODE_INVALID_RAM_ADDR:
        return (RR_ERROR);

    case ERR_CODE_SERDES_DELAY:
        return (RR_ERROR);

    case ERR_CODE_POLLING_TIMEOUT:
        return (RR_ERROR);

    case ERR_CODE_CFG_PATT_INVALID_PATTERN:
        return (RR_ERROR);

    case ERR_CODE_CFG_PATT_INVALID_PATT_LENGTH:
        return (RR_ERROR);

    case ERR_CODE_CFG_PATT_LEN_MISMATCH:
        return (RR_ERROR);

    case ERR_CODE_CFG_PATT_PATTERN_BIGGER_THAN_MAXLEN:
        return (RR_ERROR);

    case ERR_CODE_CFG_PATT_INVALID_HEX:
        return (RR_ERROR);

    case ERR_CODE_CFG_PATT_INVALID_BIN2HEX:
        return (RR_ERROR);

    case ERR_CODE_CFG_PATT_INVALID_SEQ_WRITE:
        return (RR_ERROR);

    case ERR_CODE_PATT_GEN_INVALID_MODE_SEL:
        return (RR_ERROR);

    case ERR_CODE_INVALID_UCODE_LEN:
        return (RR_ERROR);

    case ERR_CODE_MICRO_INIT_NOT_DONE:
        return (RR_ERROR);

    case ERR_CODE_UCODE_LOAD_FAIL:
        return (RR_ERROR);

    case ERR_CODE_UCODE_VERIFY_FAIL:
        return (RR_ERROR);

    case ERR_CODE_INVALID_TEMP_IDX:
        return (RR_ERROR);

    case ERR_CODE_INVALID_PLL_CFG:
        return (RR_ERROR);

    case ERR_CODE_TX_HPF_INVALID:
        return (RR_ERROR);

    case ERR_CODE_VGA_INVALID:
        return (RR_ERROR);

    case ERR_CODE_PF_INVALID:
        return (RR_ERROR);

    case ERR_CODE_TX_AMP_CTRL_INVALID:
        return (RR_ERROR);

    case ERR_CODE_INVALID_EVENT_LOG_WRITE:
        return (RR_ERROR);

    case ERR_CODE_INVALID_EVENT_LOG_READ:
        return (RR_ERROR);

    case ERR_CODE_UC_CMD_RETURN_ERROR:
        return (RR_ERROR);

    case ERR_CODE_DATA_NOTAVAIL:
        return (RR_ERROR);

    case ERR_CODE_BAD_PTR_OR_INVALID_INPUT:
        return (RR_ERROR);

    case ERR_CODE_UC_NOT_STOPPED:
        return (RR_ERROR);

    case ERR_CODE_UC_CRC_NOT_MATCH:
        return (RR_ERROR);

    case ERR_CODE_CORE_DP_NOT_RESET:
        return (RR_ERROR);

    case ERR_CODE_LANE_DP_NOT_RESET:
        return (RR_ERROR);

    case ERR_CODE_EXCEPTION:
        return (RR_ERROR);

    case ERR_CODE_INFO_TABLE_ERROR:
        return (RR_ERROR);

    case ERR_CODE_REFCLK_FREQUENCY_INVALID:
        return (RR_ERROR);

    case ERR_CODE_PLL_DIV_INVALID:
        return (RR_ERROR);

    case ERR_CODE_VCO_FREQUENCY_INVALID:
        return (RR_ERROR);

    case ERR_CODE_INSUFFICIENT_PARAMETERS:
        return (RR_ERROR);

    case ERR_CODE_CONFLICTING_PARAMETERS:
        return (RR_ERROR);

    case ERR_CODE_BAD_LANE_COUNT:
        return (RR_ERROR);

    case ERR_CODE_BAD_LANE:
        return (RR_ERROR);

    case ERR_CODE_UC_NOT_RESET:
        return (RR_ERROR);

    case ERR_CODE_FFE_TAP_INVALID:
        return (RR_ERROR);

    case ERR_CODE_FFE_NOT_AVAILABLE:
        return (RR_ERROR);

    case ERR_CODE_INVALID_RX_PAM_MODE:
        return (RR_ERROR);

    case ERR_CODE_INVALID_PRBS_ERR_ANALYZER_FEC_SIZE:
        return (RR_ERROR);

    case ERR_CODE_INVALID_PRBS_ERR_ANALYZER_ERR_THRESH:
        return (RR_ERROR);

    case ERR_CODE_INVALID_PRBS_ERR_ANALYZER_HIST_ERR_THRESH:
        return (RR_ERROR);

    case ERR_CODE_CFG_PATT_INVALID_PAM4:
        return (RR_ERROR);

    case ERR_CODE_INVALID_TDT_PATTERN_FOR_HW_MODE:
        return (RR_ERROR);

    case ERR_CODE_ODD_PRE_OR_POST_TAP_INPUT:
        return (RR_ERROR);

    case ERR_CODE_TXFIR:
        return (RR_ERROR);

    case ERR_CODE_DFE_TAP:
        return (RR_ERROR);

    case ERR_CODE_DIAG:
        return (RR_ERROR);

    case ERR_TDT_PATTERN_LENGTH_WR_FAILED:
        return (RR_ERROR);

    default:
        return (RR_ERROR);
    }
};

static const uint32_t plp_millenio_bh_bbaddr[4] = { BLACKHAWL_LANE_REGS_CH0, BLACKHAWL_LANE_REGS_CH1, BLACKHAWL_LANE_REGS_CH2, BLACKHAWL_LANE_REGS_CH3 };
static const uint32_t plp_millenio_pll_bbaddr[2] = { BLACKHAWK_PLL_0, BLACKHAWK_PLL_1 };

srds_access_t plp_millenio_capi_util_get_client_access_address(capi_phy_info_t* phy_info_ptr, uint8_t lane_index)
{
    srds_access_t capi_client_sa = { 0, 0, 0, 0, BLACKHAWL_LANE_REGS_CH0 };
    srds_access_t*   cl_acc_addr_ptr = &capi_client_sa;
    /* Note: phy_info pointer is modified here.
     * make sure that local copy of epdm's phy_info_ptr is passed to this function */

    cl_acc_addr_ptr->core_id     = 0;
    cl_acc_addr_ptr->lane_id     = GET_LOCAL_LANE_ID(lane_index); /* lane_index % 4 */
    cl_acc_addr_ptr->bbaddr      = plp_millenio_bh_bbaddr[cl_acc_addr_ptr->lane_id]; /* local lane bbAddr */
    phy_info_ptr->phy_id        += plp_millenio_capi_util_get_prtad(phy_info_ptr, CORE_IP_CLIENT, lane_index); /* add prtad */
    phy_info_ptr->base_addr      = cl_acc_addr_ptr->bbaddr;
    cl_acc_addr_ptr->die_port_id = phy_info_ptr->phy_id;

    cl_acc_addr_ptr->cl_ref_ptr  = (void*)phy_info_ptr;
    cl_acc_addr_ptr->pll_id      = 0;

    return (capi_client_sa);
}

void plp_millenio_capi_util_get_client_phy_info(capi_phy_info_t* capi_phy_info_ptr,
    phy_info_t*      phy_info_ptr,
    uint8_t          lane_index)
{
    memcpy(phy_info_ptr, capi_phy_info_ptr, sizeof(phy_info_t));

    phy_info_ptr->phy_id   += plp_millenio_capi_util_get_prtad(capi_phy_info_ptr, CORE_IP_CLIENT, lane_index);
    phy_info_ptr->base_addr = plp_millenio_bh_bbaddr[GET_LOCAL_LANE_ID(lane_index)];

}

uint32_t plp_millenio_get_bh_lane_base_addr(uint8_t lane_id)
{
    return plp_millenio_bh_bbaddr[GET_LOCAL_LANE_ID(lane_id)];
}

return_result_t plp_millenio_capi_util_get_client_lane_register_address(capi_phy_info_t* phy_info_ptr,
    uint8_t*         lane_index_ptr,
    capi_reg_info_t* reg_info_ptr)
{
    reg_info_ptr->reg_address = 0;
    switch (GET_LOCAL_LANE_ID(*lane_index_ptr)) {
    case 0x00:
        reg_info_ptr->reg_address |= BLACKHAWL_LANE_REGS_CH0;
        break;

    case 0x01:
        reg_info_ptr->reg_address |= BLACKHAWL_LANE_REGS_CH1;
        break;

    case 0x02:
        reg_info_ptr->reg_address |= BLACKHAWL_LANE_REGS_CH2;
        break;

    case 0x03:
        reg_info_ptr->reg_address |= BLACKHAWL_LANE_REGS_CH3;
        break;

    default:
        return (RR_ERROR_FEATURE_NOT_SUPPORTED);
    }

    return (RR_SUCCESS);
}

static uint8_t plp_millenio_client_util_get_default_polarity(capi_phy_info_t* phy_info_ptr, uint8_t lane_index, capi_direction_t direction)
{
    uint8_t         client_polarity_idx;
    capi_phy_info_t capi_phy;
    uint32_t        pkg_id;
    uint8_t tx_dir = (direction == DIR_INGRESS) ? 1 : 0;  /* Rx is Egress, Tx is Ingress */

    memset((void *)&capi_phy, 0, sizeof(capi_phy_info_t));
    memcpy(&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.base_addr = OCTAL_TOP_REGS;
    pkg_id = plp_millenio_util_get_package_id(&capi_phy);

    if( pkg_id == 0x81724)
       client_polarity_idx = 0; 
    else if(pkg_id == 0x59850)
       client_polarity_idx = 1;
    else if(pkg_id == 0x81358)
       client_polarity_idx = 2;
    else if(pkg_id == 0x81181)
       client_polarity_idx = 3;
    else if(pkg_id == 0x81356)
       if (capi_phy.phy_id & 0x2) /* prtad[1] */
           client_polarity_idx = 5;
       else 
           client_polarity_idx = 4;
    else if(pkg_id == 0x81182)
       client_polarity_idx = 6;
    else
       client_polarity_idx = 7;

    /* the first array of default polarity is Rx, second array is Tx */
    return (plp_millenio_client_polarity[client_polarity_idx][tx_dir]&(1<<lane_index)) ? 1 : 0;
}

/**
 * @brief       plp_millenio_client_set_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr)
 * @details     This API is used to set the client polarity configuration 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  polarity_info_ptr: this pointer carries the necessary information to set polarity
 * 
 * @return       returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_set_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr)
{
    uint16_t        rd_reg = 0;
    uint8_t         lane_index, polarity_default;
    return_result_t return_result = RR_SUCCESS;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t capi_phy;
    srds_access_t*  sa__;
    srds_access_t capi_client_sa;    
    err_code_t      __err;
           
    CAPI_LOG_INFO("plp_millenio_client_set_polarity: lane 0x%x dir %d polarity %d\n", phy_info_ptr->lane_mask,
        polarity_info_ptr->direction, polarity_info_ptr->polarity);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
            {
                memcpy(&capi_phy, phy_info_ptr, sizeof(phy_info_t));
                capi_client_sa = plp_millenio_capi_util_get_client_access_address(&capi_phy, lane_index);
                sa__ = &capi_client_sa;

                if (polarity_info_ptr->direction == DIR_INGRESS || polarity_info_ptr->direction == DIR_BOTH) {
                    /*get default package TX polarity setting*/
                    polarity_default = plp_millenio_client_util_get_default_polarity(phy_info_ptr, lane_index, DIR_INGRESS);
                    rd_reg = rd_blackhawk_millenio_tx_pmd_dp_invert(sa__);

                    switch (polarity_info_ptr->polarity ) {
                    case POLARITY_SWAP:
                        if (ERR_CODE_NONE != wr_blackhawk_millenio_tx_pmd_dp_invert(sa__, (rd_reg^1)))
                        {
                            return_result = RR_ERROR_SYSTEM_UNAVAILABLE;
                            CAPI_LOG_ERROR("BH tx pmd dp invert failed\n");
                        }
                    break;
                    case POLARITY_NOT_INVERT:
                        if (ERR_CODE_NONE != wr_blackhawk_millenio_tx_pmd_dp_invert(sa__, polarity_default))
                        {
                            return_result = RR_ERROR_SYSTEM_UNAVAILABLE;
                            CAPI_LOG_ERROR("BH tx pmd dp invert failed\n");
                        }
                    break;
                    case POLARITY_INVERT:
                        if (ERR_CODE_NONE != wr_blackhawk_millenio_tx_pmd_dp_invert(sa__, (polarity_default^1)))
                        {
                            return_result = RR_ERROR_SYSTEM_UNAVAILABLE;
                            CAPI_LOG_ERROR("BH tx pmd dp invert failed\n");
                        }
                    break;
                    default:
                        return_result = RR_ERROR_WRONG_INPUT_VALUE;
                        break;
                    }
                }
                if (polarity_info_ptr->direction == DIR_EGRESS || polarity_info_ptr->direction == DIR_BOTH) {
                    /*get default package RX polarity setting*/
                    polarity_default = plp_millenio_client_util_get_default_polarity(phy_info_ptr, lane_index, DIR_EGRESS);
                    rd_reg = rd_blackhawk_millenio_rx_pmd_dp_invert(sa__);

                    switch (polarity_info_ptr->polarity ) {
                    case POLARITY_SWAP:
                        if (ERR_CODE_NONE != wr_blackhawk_millenio_rx_pmd_dp_invert(sa__, (rd_reg^1)))
                        {
                            return_result = RR_ERROR_SYSTEM_UNAVAILABLE;
                            CAPI_LOG_ERROR("BH rx pmd dp invert failed\n");
                        }
                    break;
                    case POLARITY_NOT_INVERT:
                        if (ERR_CODE_NONE != wr_blackhawk_millenio_rx_pmd_dp_invert(sa__, polarity_default))
                        {
                            return_result = RR_ERROR_SYSTEM_UNAVAILABLE;
                            CAPI_LOG_ERROR("BH rx pmd dp invert failed\n");
                        }
                    break;
                    case POLARITY_INVERT:
                        if (ERR_CODE_NONE != wr_blackhawk_millenio_rx_pmd_dp_invert(sa__, (polarity_default^1)))
                        {
                            return_result = RR_ERROR_SYSTEM_UNAVAILABLE;
                            CAPI_LOG_ERROR("BH rx pmd dp invert failed\n");
                        }
                    break;
                    default:
                        return_result = RR_ERROR_WRONG_INPUT_VALUE;
                        break;
                    }
                }
            } /*core_ip*/
        } /*if lane_mask*/
    } /*for lane_idx loop*/

    return (return_result);
}

/**
 * @brief       plp_millenio_client_get_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* config_info_ptr)
 * @details       This API is used to get the client polarity configuration information
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] polarity_info_ptr: this pointer return polarity information
 * 
 * @return       returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_get_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr)
{
    uint8_t lane_index, polarity_default, polarity_current;
    return_result_t err = RR_SUCCESS;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t capi_phy;
    srds_access_t*  sa__;
    srds_access_t capi_client_sa;    
    err_code_t      __err;
    
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
            {
                memcpy(&capi_phy, phy_info_ptr, sizeof(phy_info_t));                
                capi_client_sa = plp_millenio_capi_util_get_client_access_address(&capi_phy, lane_index);
                sa__ = &capi_client_sa;

                if (polarity_info_ptr->direction == DIR_EGRESS) {
                    polarity_default = plp_millenio_client_util_get_default_polarity(phy_info_ptr, lane_index, DIR_EGRESS);                    
                    polarity_current = rd_blackhawk_millenio_rx_pmd_dp_invert(sa__);
                    polarity_info_ptr->polarity = (capi_polarity_t)(polarity_current ^ polarity_default);
                } else if (polarity_info_ptr->direction == DIR_INGRESS) {
                    polarity_default = plp_millenio_client_util_get_default_polarity(phy_info_ptr, lane_index, DIR_INGRESS);
                    polarity_current = rd_blackhawk_millenio_tx_pmd_dp_invert(sa__);
                    polarity_info_ptr->polarity = (capi_polarity_t)(polarity_current ^ polarity_default);
                } else {
                    err = RR_ERROR_WRONG_INPUT_VALUE;
                }
                return (err);
            } else {
                err = RR_ERROR_WRONG_INPUT_VALUE;
            }
            return (err);
        }
    }
    return (RR_ERROR_WRONG_INPUT_VALUE);
}

return_result_t plp_millenio_set_client_disable_command(capi_phy_info_t* phy_info_ptr, client_rx_tx_t cl_rx_tx, bool disable_enable, uint8_t lane_id)
{
    return_result_t ret;
    phy_info_t fw_phy;
    plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_id);

    if (cl_rx_tx == CLIENT_RX)
        hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_RX_DISABLE, disable_enable);
    else if (cl_rx_tx == CLIENT_TX)
        hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_TX_DISABLE, disable_enable);

    ret = plp_millenio_capi_send_fw_command(phy_info_ptr, 1<<lane_id, 0, CAPI_FW_CMD_SET_BLACKHAWK_MODE);
    return ret;
}

return_result_t plp_millenio_set_client_pwr_down_config(capi_phy_info_t* phy_info_ptr, client_rx_tx_t client_rx_tx, bool disable_enable, uint8_t lane_id)
{
    return_result_t ret;
    phy_info_t fw_phy;
    plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_id);

    if (client_rx_tx == CLIENT_RX)
        hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_RX_DISABLE, disable_enable);
    else
        hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_TX_DISABLE, disable_enable);

    ret = plp_millenio_capi_send_fw_command(phy_info_ptr, 1<<lane_id, 0, CAPI_FW_CMD_SET_BLACKHAWK_MODE);
    return ret;
}

/**
* @brief      plp_millenio_client_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
* @details    This API is used to turn, turn off and toggle the power switch
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  capi_phy_power_ptr: this pointer carries the necessary information to turn on and turn on the power switch
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_SUCCESS;
    srds_access_t* client_access_ptr;
    srds_access_t capi_client_sa;    
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;

            switch (capi_phy_power_ptr->rx) {
            case CAPI_SWITCH_OFF:
                return_result = plp_millenio_set_client_pwr_down_config(phy_info_ptr, CLIENT_RX, true, lane_index);
                if (return_result != RR_SUCCESS)
                    return return_result;  
                /* SWITCH_OFF = pwrdn_rx = 1 */
                CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_warpper_rx_pwrdn(client_access_ptr, true));
                break;

            case CAPI_SWITCH_ON:
                /* SWITCH_ON = pwrdn_rx = 0 */
                CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_warpper_rx_pwrdn(client_access_ptr, false));
                return_result = plp_millenio_set_client_pwr_down_config(phy_info_ptr, CLIENT_RX, false, lane_index);
                break;

            case CAPI_SWITCH_TOGGLE:
                return_result = plp_millenio_set_client_pwr_down_config(phy_info_ptr, CLIENT_RX, true, lane_index);

                if (return_result == RR_SUCCESS) {
                    CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_warpper_rx_pwrdn(client_access_ptr, true));
                    plp_millenio_delay_ms(CMD_GAP_DELAY);
                    CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_warpper_rx_pwrdn(client_access_ptr, false));

                    return_result = plp_millenio_set_client_pwr_down_config(phy_info_ptr, CLIENT_RX, false,  lane_index);
                }

                break;

            case CAPI_SWITCH_NONE:
                return_result = RR_SUCCESS;
                break;

            default:
                break;
            }

            switch (capi_phy_power_ptr->tx) {
            case CAPI_SWITCH_OFF:
                return_result = plp_millenio_set_client_pwr_down_config(phy_info_ptr, CLIENT_TX, true, lane_index);
                if (return_result != RR_SUCCESS)
                    return return_result;                
                /* SWITCH_OFF = pwrdn_tx = 1 */
                CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_warpper_tx_pwrdn(client_access_ptr, true));
                break;

            case CAPI_SWITCH_ON:
                /* SWITCH_ON = pwrdn_tx = 0 */
                CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_warpper_tx_pwrdn(client_access_ptr, false));
                return_result = plp_millenio_set_client_pwr_down_config(phy_info_ptr, CLIENT_TX, false, lane_index);
                break;

            case CAPI_SWITCH_TOGGLE:
                return_result = plp_millenio_set_client_pwr_down_config(phy_info_ptr, CLIENT_TX, true, lane_index);

                if (return_result == RR_SUCCESS) {
                    CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_warpper_tx_pwrdn(client_access_ptr, true));
                    plp_millenio_delay_ms(CMD_GAP_DELAY);
                    CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_warpper_tx_pwrdn(client_access_ptr, false));

                    return_result = plp_millenio_set_client_pwr_down_config(phy_info_ptr, CLIENT_TX, false,  lane_index);
                }

                break;

            case CAPI_SWITCH_NONE:
                return_result = RR_SUCCESS;
                break;

            default:
                break;
            }
#endif
        }
    }
    return (return_result);
}

/**
* @brief      plp_millenio_client_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr);
* @details    This API is used to get the configuration information
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] capi_phy_power_ptr: this pointer return status of powr switch
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
{
    uint8_t lane_index;
    uint16_t tx_enable;
    uint16_t rx_enable;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy;

#ifdef ENABLE_BH
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);
            ERR_HSIP(rx_enable = !hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_RX_DISABLE));
            ERR_HSIP(tx_enable = !hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_TX_DISABLE));
            capi_phy_power_ptr->rx = (capi_switch_t)rx_enable;
            capi_phy_power_ptr->tx = (capi_switch_t)tx_enable;
            return (RR_SUCCESS);
        }
    }
#endif
    return (RR_ERROR_WRONG_INPUT_VALUE);
}

/**
* @brief      plp_millenio_client_set_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
* @details    This API is used to set the loopback mode
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  loopback_ptr: this pointer carries the necessary information to set the loopback mode
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_set_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
{            
    uint8_t lane_index;
    return_result_t return_result = RR_SUCCESS;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy;

#ifdef ENABLE_BH
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);

            if (loopback_ptr->mode == CAPI_SYSTEM_GLOBAL_PMD_LOOPBACK_MODE) /* serdes dig or deep loop */
            {
                hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_DIG_LPBK, loopback_ptr->enable);
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 1<<lane_index, 0, CAPI_FW_CMD_SET_BLACKHAWK_MODE);
                if (return_result != RR_SUCCESS)
                    printf("Failed to send lane %d digital loopback command to fw\n", lane_index);
            } 
            else if (loopback_ptr->mode == CAPI_SYSTEM_REMOTE_PMD_LOOPBACK_MODE) /* serdes R-LOOP */
            {
                hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_RMT_LPBK, loopback_ptr->enable);
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 1<<lane_index, 0, CAPI_FW_CMD_SET_BLACKHAWK_MODE);
                if (return_result != RR_SUCCESS)
                    printf("Failed to send lane %d remote loopback command to fw\n", lane_index);
            }
            else
            {
                return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;    
            }
        }
    }
#endif

    return return_result;
}


/**
 * @brief      plp_millenio_client_get_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
 * @details    This API is used to get the loopback mode <BR>
 *             Note: This function support either Line Side or Client side <BR>
 *                   This funcion only support single-lane operation. <BR>
 *                   If multi-lane mask is passed in, then first valid lane status will be returned. <BR>
 *             when core_ip is CORE_IP_LW, the "mode" value is: <BR>
 *             CAPI_GLOBAL_PMD_LOOPBACK_MODE: digital global loopback from Line side transmitter to receiver <BR>
 *             CAPI_REMOTE_PMD_LOOPBACK_MODE: digital remote loopback from line side receiver to transmitter <BR>
 *             when core_ip is CORE_IP_CLIENT, the "mode" value is: <BR>
 *             CAPI_SYSTEM_GLOBAL_PMD_LOOPBACK_MODE: digital global loopback from System side transmitter to receiver <BR>
 *             CAPI_SYSTEM_REMOTE_PMD_LOOPBACK_MODE: digital remote loopback from System side receiver to transmitter <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] loopback_ptr: this pointer return loopback mode
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_get_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
{
    uint8_t lane_index;
    err_code_t __err;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            sa__ = &capi_client_sa;

            if (loopback_ptr->mode == CAPI_SYSTEM_GLOBAL_PMD_LOOPBACK_MODE) /* serdes dig or deep loop */
            {
                loopback_ptr->enable = rd_dig_lpbk_en();
            } else if (loopback_ptr->mode == CAPI_SYSTEM_REMOTE_PMD_LOOPBACK_MODE) /* serdes R-LOOP */
            {
                loopback_ptr->enable = rd_rmt_lpbk_en();
            } else /* Rest are not supported */
            {
                return (RR_ERROR_FEATURE_NOT_SUPPORTED);
            }
#endif
            break;
        }
    }
    return (RR_SUCCESS);
}

static return_result_t plp_millenio_capi_util_get_line_index(uint32_t* line_mask_ptr, uint8_t* line_index_ptr)
{
    for (*line_index_ptr = 0; *line_index_ptr < MAX_81724_BH_LANES; (*line_index_ptr)++) {
        if (*line_mask_ptr & (0x01 << *line_index_ptr)) {
            return (RR_SUCCESS);
        }
    }
    return (RR_WARNING_NOT_INITIALIZED);
}

/**
* @brief      plp_millenio_client_get_cdr_lock_status (capi_phy_info_t* phy_info_ptr, uint8_t* lane_cdr_lock_status_ptr)
* @details    This API is used to get the lane cdr lock live status
* information
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] lane_cdr_lock_status_ptr: this pointer return lane cdr lock live status information
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_cdr_lock_status (capi_phy_info_t* phy_info_ptr, uint8_t* lane_cdr_lock_status_ptr)
{
    uint8_t rd_reg = 0x00;
    uint8_t lane_index;
    srds_access_t* client_access_ptr;
    srds_access_t capi_client_sa;    
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;
            cl_phy.base_addr = client_access_ptr->bbaddr;

            /*bh_cdr */
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_pmd_lock_status(client_access_ptr, &rd_reg));
            *(lane_cdr_lock_status_ptr) = (rd_reg) ? CAPI_CDR_LOCKED : CAPI_CDR_UNLOCKED;            

            return (RR_SUCCESS);
#endif
        }
    }
    return (RR_ERROR_WRONG_INPUT_VALUE);
}


/**
 * @brief      plp_millenio_client_get_lane_status_info(capi_phy_info_t* phy_info_ptr, capi_lane_status_info_t* lane_status_info_ptr)
 * @details    This API is used to get the lane status information
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] lane_status_info_ptr: this pointer return lane status information, refer to capi_lane_status_info_t
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_get_lane_status_info(capi_phy_info_t* phy_info_ptr, capi_lane_status_info_t* lane_status_info_ptr)
{
    uint8_t lane_index;
    return_result_t return_result;
    common_lane_status_reg_t lane_status_reg;
    capi_lane_status_reg_t capi_lane_status;

    uint8_t rd_reg = 0x00;
    phy_info_t cl_phy;
    srds_access_t* client_access_ptr;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    err_code_t __err = ERR_CODE_NONE;
    uint8_t pll_idx;

    return_result = plp_millenio_capi_util_get_line_index(&phy_info_ptr->lane_mask, &lane_index);

    if (RR_SUCCESS == return_result) {
#ifdef ENABLE_BH
        memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
        capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
        client_access_ptr = &capi_client_sa;
        sa__ = client_access_ptr;
        cl_phy.base_addr = client_access_ptr->bbaddr;

        /*bh_cdr */
        CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_pmd_lock_status(client_access_ptr, &rd_reg));
        lane_status_info_ptr->cdr_lock = (rd_reg) ? CAPI_CDR_LOCKED : CAPI_CDR_UNLOCKED;

        /*pll_lock */
        pll_idx = rd_pll_select();
        CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_set_pll_idx(sa__, pll_idx));

        lane_status_info_ptr->pll_lock = (capi_pll_lock_t)rdc_pll_lock();

        /* sys_LOS */
        lane_status_info_ptr->los = (capi_los_t)plp_millenio_blackhawk_millenio_warpper_check_sys_los(client_access_ptr);

        /* status */
        return_result = plp_millenio_capi_send_fw_lane_command(phy_info_ptr,
                lane_index,
                CAPI_LANE_CMD_READ_STATUS_BLACKHAWK_LANE,
                &lane_status_reg);

        capi_lane_status.content = lane_status_reg.words;

        lane_status_info_ptr->line_lock = (capi_line_lock_t)capi_lane_status.client.line_lock; /*Planned */
        lane_status_info_ptr->error_code = (uint16_t)capi_lane_status.client.error_code;
#endif
    }
    return return_result;
}

/**
* @brief      plp_millenio_client_get_pmd_info(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
* @details    This API is used to get the PMD information
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] pmd_info_ptr: this pointer return PMD information
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_pmd_info(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
{
    uint8_t rd_reg = 0x00;
    uint8_t lane_index;
    srds_access_t* client_access_ptr;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    err_code_t __err = ERR_CODE_NONE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;
    uint8_t pll_idx;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;
            sa__ = client_access_ptr;            
            cl_phy.base_addr = client_access_ptr->bbaddr;
            /*bh_cdr */
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_pmd_lock_status(client_access_ptr, &rd_reg));
            pmd_info_ptr->cdr_lock = (rd_reg) ? CAPI_CDR_LOCKED : CAPI_CDR_UNLOCKED;            

            pll_idx = rd_pll_select();
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_set_pll_idx(sa__, pll_idx));
            
            pmd_info_ptr->pll_lock = rdc_pll_lock();

            /* sys_LOS */
            pmd_info_ptr->los = plp_millenio_blackhawk_millenio_warpper_check_sys_los(client_access_ptr);

            /* Tx squelch status indicate tx disable status */
            pmd_info_ptr->tx_squelch = rd_tx_elec_idle_status() | rd_tx_disable_status();

            return (RR_SUCCESS); /* polling one lane at a time. */
#endif
        }
    }
    return (RR_ERROR_WRONG_INPUT_VALUE);
}


/*#ifdef ENABLE_TRIVIAL */

/**
* @brief      plp_millenio_client_status_dump(capi_phy_info_t* phy_info_ptr, capi_dump_info_t* dump_info_ptr)
* @details    This API is used to dump and retrieve the data based on phy_info_ptr and capi_dump_info_t
*             Depreciated, replaced by plp_millenio_capi_display_config, plp_millenio_capi_display_state and plp_millenio_capi_dsc_dump
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  dump_info_ptr: this pointer contains the information for different dump purpose defined by
*                             capi_dump_info_t
* 
* @return     returns the result of the called methode/function
*/
return_result_t plp_millenio_client_status_dump(capi_phy_info_t* phy_info_ptr, capi_dump_info_t* dump_info_ptr)
{
    uint8_t lane_index;
    err_code_t client_error_code;
    srds_access_t* client_access_ptr;
    srds_access_t capi_client_sa;    
    return_result_t ret = RR_SUCCESS;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;
            client_error_code = plp_millenio_blackhawk_millenio_display_core_config(client_access_ptr);
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;
            client_error_code |= plp_millenio_blackhawk_millenio_display_lane_config(client_access_ptr);

            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;
            /* Get serdes pointer first */
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(client_access_ptr));
            client_error_code |= plp_millenio_blackhawk_millenio_display_core_state(client_access_ptr);

            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;
            /* Get serdes pointer first */
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(client_access_ptr));

            client_error_code |= plp_millenio_blackhawk_millenio_display_lane_state_hdr();
            client_error_code |= plp_millenio_blackhawk_millenio_display_lane_state(client_access_ptr);
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_display_lane_state_legend());

            if (client_error_code) {
                ret = RR_ERROR;
            }
        }
    }
    return ret;
}
/*#endif */

/**
* @brief      plp_millenio_client_set_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  tx_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_set_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr)
{
    uint8_t lane_index;
    err_code_t client_error_code;
    srds_access_t* client_access_ptr;
    srds_access_t capi_client_sa;    
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy, fw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;
            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);

            /* Validation and Apply value in one call */
            client_error_code = plp_millenio_blackhawk_millenio_apply_txfir_cfg(client_access_ptr,
                (enum blackhawk_millenio_txfir_tap_enable_enum)tx_info_ptr->enable_taps,
                tx_info_ptr->pre2,
                tx_info_ptr->pre1,
                tx_info_ptr->main,
                tx_info_ptr->post1,
                tx_info_ptr->post2,
                tx_info_ptr->post3);

            return_result = plp_millenio_client_util_error_code_2_return_result(client_error_code);
            if (RR_SUCCESS == return_result) {
                /* set custom TXFIR flag so firmware won't overwrite default TXFIR */
                hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_CUSTOM_TXFIR, 1);
            }
#endif
        }
    }
    return (return_result);
}

/**
* @brief      plp_millenio_client_get_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] tx_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr)
{
    uint8_t lane_index, ii;
    err_code_t client_error_code;
    srds_access_t* client_access_ptr;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    err_code_t __err = ERR_CODE_NONE;
    int16_t tap_val[6];
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy, fw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;
            sa__ = client_access_ptr;

            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);

            /* Read all taps */
            for (ii = 0; ii < 6; ii++) {
                tx_info_ptr->tap_index = ii;
                client_error_code = plp_millenio_blackhawk_millenio_read_tx_afe(client_access_ptr,
                    (enum blackhawk_millenio_tx_afe_settings_enum)(tx_info_ptr->tap_index),
                    &(tx_info_ptr->tap_value));
                tap_val[ii] = tx_info_ptr->tap_value;
            }
            /* Load up tap value */
            tx_info_ptr->enable_taps = (capi_bh_txfir_tap_enable_t)rd_txfir_tap_en();
            /* NRZ_LP_3TAP and PAM_LP_3TAP */
            if (tx_info_ptr->enable_taps == 0) {
                tx_info_ptr->pre1 = tap_val[0];
                tx_info_ptr->main = tap_val[1];
                tx_info_ptr->post1 = tap_val[2];
                tx_info_ptr->pre2 = 0;
                tx_info_ptr->post2 = 0;
                tx_info_ptr->post3 = 0;
            } else { /* NRZ_6TAP and PAM_6TAP */
                tx_info_ptr->pre2 = tap_val[0];
                tx_info_ptr->pre1 = tap_val[1];
                tx_info_ptr->main = tap_val[2];
                tx_info_ptr->post1 = tap_val[3];
                tx_info_ptr->post2 = tap_val[4];
                tx_info_ptr->post3 = tap_val[5];
            }

            /* Check NRZ or PAM4 */
            if (rd_rx_pam4_mode()) {
                tx_info_ptr->enable_taps |= (1 << 1); /* PAM4 = 2/3 */
            }

            return (plp_millenio_client_util_error_code_2_return_result(client_error_code));
#endif
        }
    }

    return (RR_ERROR_WRONG_INPUT_VALUE);
}

/**
* @brief      plp_millenio_client_get_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] rx_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr)
{
    uint8_t lane_index, ii;
    err_code_t client_error_code;
    srds_access_t* client_access_ptr;
    srds_access_t capi_client_sa;    
    uint8_t tap_val[18];
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;
    enum blackhawk_millenio_rx_pam_mode_enum bh_mode = NRZ;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;
            client_error_code = plp_millenio_blackhawk_millenio_INTERNAL_get_rx_pam_mode(client_access_ptr, &bh_mode);

            /* Validation and Apply value in one call */
            for(ii = 0; ii < 18; ii++)
            {
                if (!(ii == ((uint8_t) RX_AFE_DFE1) && bh_mode != NRZ))
                {
                    client_error_code = plp_millenio_blackhawk_millenio_read_rx_afe(client_access_ptr,
                            (enum plp_millenio_srds_rx_afe_settings_enum)ii,
                            &(rx_info_ptr->tap_value) );
                    tap_val[ii] = rx_info_ptr->tap_value;
                    CAPI_LOG_INFO("rx_tap[%d]=%d\n", ii, tap_val[ii]);
                }
            }
            rx_info_ptr->peaking_filter.value = tap_val[0];
            rx_info_ptr->peaking_filter.enable = 0;

            rx_info_ptr->low_freq_peaking_filter.value = tap_val[1];
            rx_info_ptr->low_freq_peaking_filter.enable = 0;

            rx_info_ptr->high_freq_peaking_filter.value = tap_val[17];
            rx_info_ptr->high_freq_peaking_filter.enable = 0;

            rx_info_ptr->vga.value = tap_val[2];
            rx_info_ptr->vga.enable = 0;

            for (ii = 0; ii < CAPI_NUM_DFE_TAPS; ii++) {
                rx_info_ptr->dfe[ii].value = tap_val[ii + 3];
                rx_info_ptr->dfe[ii].enable = 0;
            }
            rx_info_ptr->num_of_dfe_taps = CAPI_NUM_DFE_TAPS; /* Millenio 14 taps */

            /* FFE value is removed from Blackhawk API ver A106_01 */

            return (plp_millenio_client_util_error_code_2_return_result(client_error_code));
#endif
        }
    }
    return (return_result);
}

/**
* @brief      plp_millenio_client_get_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  lane_ctrl_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
{
    uint8_t lane_index, bh_tx_status, bh_rx_status;
    srds_access_t* client_access_ptr;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    err_code_t __err;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t fw_phy, cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;
            sa__ = client_access_ptr;

            /* egress, sw->bh->lane, Blackhawk_rx */
            if (lane_ctrl_info_ptr->direction == DIR_EGRESS) {
                switch (lane_ctrl_info_ptr->lane_ctrl) {
                case LANE_RESET:
                    bh_rx_status = rd_rx_ln_dp_s_rstb();
                    /*bit0=0, rx_disable, squelch_on, rx_in_reset, stop */
                    lane_ctrl_info_ptr->yes_or_nob = bh_rx_status ? 0 : 1;
                    return_result = RR_SUCCESS;
                    break;

                case LANE_SQUELCH_ON:
                    /* blackhawk lane afe_sigdet_pwdn, 1=pwrdn, RX_in_squelch */
                    bh_rx_status = plp_millenio_blackhawk_millenio_warpper_check_afe_sidget_pwdn(client_access_ptr);
                    lane_ctrl_info_ptr->yes_or_nob = bh_rx_status ? 1 : 0;
                    return_result = RR_SUCCESS;
                    break;

                case LANE_SQUELCH_OFF:
                    /* blackhawk lane afe_sigdet_pwdn, 0=NOT_pwrdn, RX_squelch_off */
                    bh_rx_status = plp_millenio_blackhawk_millenio_warpper_check_afe_sidget_pwdn(client_access_ptr);
                    lane_ctrl_info_ptr->yes_or_nob = bh_rx_status ? 0 : 1;
                    return_result = RR_SUCCESS;
                    break;

                default:
                    return (RR_ERROR_WRONG_INPUT_VALUE);
                } /* switch */
            } /* cl_egress_bh_rx */

            /* inress, sw<-bh<-lane, Blackhawk_tx */
            else {
                plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);                
                switch (lane_ctrl_info_ptr->lane_ctrl) {
                case LANE_RESET:
                    bh_tx_status = rd_tx_ln_dp_s_rstb();
                    /*bit0=0, tx_disable, squelch_on, tx_in_reset, stop */
                    lane_ctrl_info_ptr->yes_or_nob = bh_tx_status ? 0 : 1;
                    return_result = RR_SUCCESS;
                    break;

                case LANE_TX_TRAFFIC_DISABLE:
                    ERR_HSIP(bh_tx_status = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_TX_DISABLE));
                    lane_ctrl_info_ptr->yes_or_nob = bh_tx_status ? 1 : 0;
                    return_result = RR_SUCCESS;
                    break;

                case LANE_TX_TRAFFIC_ENABLE:
                    ERR_HSIP(bh_tx_status = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_TX_DISABLE));
                    lane_ctrl_info_ptr->yes_or_nob = bh_tx_status ? 0 : 1;
                    return_result = RR_SUCCESS;
                    break;

                case LANE_SQUELCH_ON:
                case LANE_TX_ELECTRICAL_IDLE_ENABLE: /* = squelch_ON */
                    bh_tx_status = rd_sdk_tx_disable();
                    lane_ctrl_info_ptr->yes_or_nob = bh_tx_status ? 1 : 0;
                    return_result = RR_SUCCESS;
                    break;

                case LANE_SQUELCH_OFF:
                case LANE_TX_ELECTRICAL_IDLE_DISABLE: /* = squelch_off */
                    bh_tx_status = rd_sdk_tx_disable();
                    lane_ctrl_info_ptr->yes_or_nob = bh_tx_status ? 0 : 1;
                    return_result = RR_SUCCESS;
                    break;

                default:
                    return (RR_ERROR_WRONG_INPUT_VALUE);
                } /* switch */
            } /* cl_ingress_bh_tx */
#endif
            break;
        } /*1st valid lane_idx */
    } /*for loop for lane_idx */
    return (return_result);
}

/**
* @brief      plp_millenio_client_set_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] lane_ctrl_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_set_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
{
    uint8_t lane_index;
    srds_access_t* client_access_ptr;
    srds_access_t* sa__;    
    srds_access_t capi_client_sa;    
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy, cl_phy;
    err_code_t __err;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;
            sa__ = client_access_ptr;

            /* egress, sw->bh->lane, Blackhawk_rx */
            if ((lane_ctrl_info_ptr->direction == DIR_EGRESS) || (lane_ctrl_info_ptr->direction == DIR_BOTH)) {
                switch (lane_ctrl_info_ptr->lane_ctrl) {
                case LANE_RESET:
                    if (ERR_CODE_NONE == plp_millenio_blackhawk_millenio_rx_dp_reset(client_access_ptr, 1)) {
                        if (ERR_CODE_NONE != plp_millenio_blackhawk_millenio_rx_dp_reset(client_access_ptr, 0))
                            return_result = RR_ERROR;
                        else
                            return_result = RR_SUCCESS;
                    } else
                        return_result = RR_ERROR;
                    break;

                case LANE_SQUELCH_ON:
                    /* blackhawk lane afe_sigdet_pwdn, 1=pwrdn, RX_in_squelch */
                    plp_millenio_blackhawk_millenio_warpper_set_afe_sidget_pwdn(client_access_ptr, 1);
                    return_result = RR_SUCCESS;
                    break;

                case LANE_SQUELCH_OFF:
                    plp_millenio_blackhawk_millenio_warpper_set_afe_sidget_pwdn(client_access_ptr, 0);
                    return_result = RR_SUCCESS;
                    break;

                default:
                    return (RR_ERROR_WRONG_INPUT_VALUE);
                } /* switch */
            }

            else if ((lane_ctrl_info_ptr->direction == DIR_INGRESS) || (lane_ctrl_info_ptr->direction == DIR_BOTH)) { /* inress, sw<-bh<-lane, Blackhawk_tx */
                plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);
                switch (lane_ctrl_info_ptr->lane_ctrl) {
                case LANE_RESET:
                    if (ERR_CODE_NONE == plp_millenio_blackhawk_millenio_tx_dp_reset(client_access_ptr, 1)) {
                        if (ERR_CODE_NONE != plp_millenio_blackhawk_millenio_tx_dp_reset(client_access_ptr, 0))
                            return_result = RR_ERROR;
                        else
                            return_result = RR_SUCCESS;
                    } else
                        return_result = RR_ERROR;
                    break;

                case LANE_TX_TRAFFIC_DISABLE:
                    hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_TX_DISABLE, 1);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 1<<lane_index, 0, CAPI_FW_CMD_SET_BLACKHAWK_MODE);
                    break;

                case LANE_TX_TRAFFIC_ENABLE:
                    hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_TX_DISABLE, 0);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 1<<lane_index, 0, CAPI_FW_CMD_SET_BLACKHAWK_MODE);
                    break;

                case LANE_SQUELCH_ON:
                case LANE_TX_ELECTRICAL_IDLE_ENABLE: /* electrical_idle = squelch */
                    if (ERR_CODE_NONE != wr_sdk_tx_disable(1))
                    {
                        return_result = RR_ERROR;
                        CAPI_LOG_ERROR("BH squelch on/tx electrical idle enable failed\n");
                    }
                    else
                        return_result = RR_SUCCESS;
                    break;

                case LANE_SQUELCH_OFF:
                case LANE_TX_ELECTRICAL_IDLE_DISABLE:
                    if (ERR_CODE_NONE != wr_sdk_tx_disable(0))
                    {
                        return_result = RR_ERROR;
                        CAPI_LOG_ERROR("BH squelch off/tx electrical idle disable failed\n");
                    }
                    else
                        return_result = RR_SUCCESS;
                    break;

                default:
                    return (RR_ERROR_WRONG_INPUT_VALUE);
                } /* switch */

                CAPI_LOG_INFO("\nCL_lane_%d: INGRESS-BH_TX: tx_disable = %d\n", lane_index, rd_sdk_tx_disable());
                (void) __err;
            } /* else ingress */
#endif
        } /**< valid lane index  */
    } /**< for loop  */
    return (return_result);
}

/**
* @brief      capi_get_bin(capi_phy_info_t* phy_info_ptr, capi_sfec_bin_vals_t* val, uint8_t port)
* @details    This API is used to retrieve binning status and statistics;
*             Note:
*                   This funcion support single-lane operation. <BR>
*             The config paramters include: <BR>
*                      total frame count from last retrival, current total frame count <BR> 
*                      val[12] :  individual bin statistics <BR>
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  val: this pointer carries capi_sfec_bin_vals_t config parameters
* @param[in]  port: part of phy_info_ptr
*
* @return     returns the performance result of the called method/function
*/

/**
* @brief      plp_millenio_client_get_core_info(capi_phy_info_t* phy_info_ptr, capi_core_info_t* core_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  core_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_core_info(capi_phy_info_t* phy_info_ptr, capi_core_info_t* core_info_ptr)
{
    srds_access_t* sa__;
    srds_access_t* client_access_ptr;
    srds_access_t capi_client_sa;    
    err_code_t __err;
    uint16_t uc_ver_major, uc_ver_minor, db_loss, ii;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;

#ifdef ENABLE_BH
    memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
    capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, 0);
    client_access_ptr = &capi_client_sa;
    CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(client_access_ptr));

    uc_ver_major = rdcv_blackhawk_millenio_common_ucode_version(client_access_ptr);
    uc_ver_minor = rdcv_blackhawk_millenio_common_ucode_minor_version(client_access_ptr);
    PRINT_DIAG_OUT(("\n Serdes uc_ver_major=0x%04x, uc_ver_minor=0x%04x\n", uc_ver_major, uc_ver_minor));

    memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
    capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, 0);
    sa__ = &capi_client_sa;
    core_info_ptr->serdes_id = rdc_revid_rev_number();
    core_info_ptr->core_version = CORE_VERSION_A0;
    strcpy(&core_info_ptr->name[0], "Blackhawk core ver_A0");
    core_info_ptr->phy_id0 = 0;
    core_info_ptr->phy_id1 = 0; /* Millenio serdes core only has one port. */

    /* DB_loss check */
    for (ii = 0; ii < max_lanes; ii++) {
        memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
        capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, (uint8_t)ii);
        sa__ = &capi_client_sa;
        db_loss = rdv_blackhawk_millenio_usr_ctrl_pam4_chn_loss(sa__);
        PRINT_DIAG_OUT(("\n Serdes_lane_%d db_loss=%d,\n", ii, db_loss));
    }
    return (RR_SUCCESS);
#endif
}

/**
* @brief      plp_millenio_client_get_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] core_config_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr)
{
    err_code_t __err;
    srds_access_t* client_access_ptr;
    srds_access_t capi_client_sa;    
    phy_info_t cl_phy;

    memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
    capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, 0);
    client_access_ptr = &capi_client_sa;
    core_config_ptr->vco_rate = rdc_blackhawk_millenio_pll_uc_core_config_vco_rate(client_access_ptr);

    return (RR_SUCCESS);
}

/**
* @brief      plp_millenio_client_set_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  lane_config_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_set_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);

            /* Load up proper parameter */
            CAPI_LOG_INFO("\n Serdes_lane_%d set_fw_lane_config: \n", lane_index);
            CAPI_LOG_INFO("\n -- lane_config_ptr->media_type: %d \n", lane_config_ptr->media_type);

            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_DFE, lane_config_ptr->dfe_on);
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_MEDIUM, lane_config_ptr->media_type);
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_PRECODE, lane_config_ptr->lp_has_prec_en);
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_DB_LOST, lane_config_ptr->bh_db_loss);
            
            /* Millenio A0 client side supports up to 20dB so it supports normal slicer only */
            if (lane_config_ptr->force_ns == 0) {
                CAPI_LOG_ERROR("Invalid force_ns %d config\n", lane_config_ptr->force_ns);
                return RR_ERROR;
            }
            else
                hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_FORCE_NS, lane_config_ptr->force_ns);
                
            if (lane_config_ptr->force_es) {
                CAPI_LOG_ERROR("Invalid force_es %d config\n", lane_config_ptr->force_es);
                return RR_ERROR;
            }
            else
                hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_FORCE_ES, lane_config_ptr->force_es);
                
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_LINK_TRAINING, lane_config_ptr->bh_link_training);
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_LINKTRN_RESTART_TIMOUT_EN,
                lane_config_ptr->linktrn_restart_timeout_en);
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_LNK_TRN_LW_CDR_FIRST,
                lane_config_ptr->opposite_cdr_first);            
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_DFE_LP_MODE,
                lane_config_ptr->low_power_dfe_on);
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_UNRELIABLE_LOS,
                lane_config_ptr->unreliable_los);
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_SCRAMBLING_DIS,
                lane_config_ptr->scrambling_off);
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_FORCE_BRDFE_ON,
                lane_config_ptr->force_baud_rate_dfe);

            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_TX_PRBS_OR_SQUELCH,
                lane_config_ptr->tx_prbs_or_squelch);

            return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 1<<lane_index, 0, MODE_CHG_CMD_SET_BLACKHAWK_MODE);
#endif
        }
    }
    return (return_result);
}

/**
* @brief      plp_millenio_client_get_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] lane_config_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);

            ERR_HSIP(lane_config_ptr->dfe_on = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_DFE));
            ERR_HSIP(lane_config_ptr->media_type = (capi_media_type_t)hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_MEDIUM));
            ERR_HSIP(lane_config_ptr->lp_has_prec_en = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_PRECODE));
            ERR_HSIP(lane_config_ptr->bh_db_loss = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_DB_LOST));
            ERR_HSIP(lane_config_ptr->force_es = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_FORCE_ES));
            ERR_HSIP(lane_config_ptr->force_ns = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_FORCE_NS));
            ERR_HSIP(lane_config_ptr->bh_link_training = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_LINK_TRAINING));
            ERR_HSIP(lane_config_ptr->linktrn_restart_timeout_en = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG,
                BH_LINKTRN_RESTART_TIMOUT_EN));
            ERR_HSIP(lane_config_ptr->opposite_cdr_first = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG,
                BH_LNK_TRN_LW_CDR_FIRST));
            ERR_HSIP(lane_config_ptr->low_power_dfe_on = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG,
                BH_DFE_LP_MODE));
            ERR_HSIP(lane_config_ptr->unreliable_los = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG,
                BH_UNRELIABLE_LOS));
            ERR_HSIP(lane_config_ptr->scrambling_off = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG,
                BH_SCRAMBLING_DIS));
            ERR_HSIP(lane_config_ptr->auto_neg_on = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, 
                BH_AUTONEG_ENABLED));
            ERR_HSIP(lane_config_ptr->force_baud_rate_dfe = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG,
                BH_FORCE_BRDFE_ON));
            ERR_HSIP(lane_config_ptr->tx_prbs_or_squelch = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG,
                BH_TX_PRBS_OR_SQUELCH));

            /* These parameter are not applible to client side or can't be changed in repeater mode */
            lane_config_ptr->Lane_config_from_pcs = 0;
            /*lane_config_ptr->media_type             = 0;*/  /* backplane */
            lane_config_ptr->cl72_auto_pol_en = 0;
            lane_config_ptr->cl72_rest_to = 0;

            return_result = RR_SUCCESS;
#endif
            break;
        }
    }
    return (return_result);
}

/**
* @brief      plp_millenio_client_set_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t*  cmd_inf_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  cmd_inf_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_set_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t* cmd_inf_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

#ifdef ENABLE_BH
            switch (cmd_inf_ptr->command) {
            case COMMAND_TYPE_ADAPTATION_RESUME:
                return (RR_ERROR_FEATURE_NOT_SUPPORTED); /*Planned*/
                /*break; */

            case COMMAND_TYPE_RESET: /* Restart config_lane and cdr */
                {
                    /* INGRESS direction */
                    if (cmd_inf_ptr->type.reset.direction == DIR_INGRESS) {
                        switch (cmd_inf_ptr->type.reset.off_on) {
                        case CAPI_SWITCH_OFF:
                            return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_TX, true, lane_index);
                            break;

                        case CAPI_SWITCH_ON:
                            return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_TX, false, lane_index);
                            break;

                        case CAPI_SWITCH_TOGGLE:
                            return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_TX, true, lane_index);

                            if (return_result == RR_SUCCESS) {
                                plp_millenio_delay_ms(CMD_GAP_DELAY);
                                return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_TX, false, lane_index);
                            }
                            break;

                        case CAPI_SWITCH_NONE:
                            return_result = RR_SUCCESS;
                            break;
                        default:
                            break;
                        } /* switch */
                    } /* ingress */
                    /* EGRESS direction */
                    if (cmd_inf_ptr->type.reset.direction == DIR_EGRESS) {
                        switch (cmd_inf_ptr->type.reset.off_on) {
                        case CAPI_SWITCH_OFF:
                            return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_RX, true, lane_index);
                            break;

                        case CAPI_SWITCH_ON:
                            return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_RX, false, lane_index);
                            break;

                        case CAPI_SWITCH_TOGGLE:
                            return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_RX, true, lane_index);

                            if (return_result == RR_SUCCESS) {
                                plp_millenio_delay_ms(CMD_GAP_DELAY);
                                return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_RX, false, lane_index);
                            }
                            break;

                        case CAPI_SWITCH_NONE:
                            return_result = RR_SUCCESS;
                            break;
                        default:
                            break;
                        } /* switch */
                    } /* egress  */

                    /* BOTH direction */
                    if (cmd_inf_ptr->type.reset.direction == DIR_BOTH) {
                        switch (cmd_inf_ptr->type.reset.off_on) {
                        case CAPI_SWITCH_OFF:
                            /* set the command to request client lane reset */
                            return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_RX, true, lane_index);
                            if (return_result != RR_SUCCESS)
                                return return_result;
                            return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_TX, true, lane_index);
                            break;

                        case CAPI_SWITCH_ON:
                            return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_RX, false, lane_index);
                            if (return_result != RR_SUCCESS)
                                return return_result;
                            return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_TX, false, lane_index);
                            break;

                        case CAPI_SWITCH_TOGGLE:
                            /* set the command to request client lane reset */
                            return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_RX, true, lane_index);
                            if (return_result != RR_SUCCESS)
                                return return_result;
                            return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_TX, true, lane_index);

                            if (return_result == RR_SUCCESS) {
                                plp_millenio_delay_ms(CMD_GAP_DELAY);
                                if (plp_millenio_capi_util_wait_for_uc_ready(phy_info_ptr) != RR_SUCCESS){
                                    return  RR_ERROR;
                                }
                                
                                return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_RX, false, lane_index);
                                if (return_result != RR_SUCCESS)
                                    return return_result;
                                return_result = plp_millenio_set_client_disable_command(phy_info_ptr, CLIENT_TX, false, lane_index);
                            }
                            break;

                        case CAPI_SWITCH_NONE:
                            return_result = RR_SUCCESS;
                            break;
                        default:
                            break;
                        } /* switch */
                    } /* both direction */
                    break;
                }

            case COMMAND_TYPE_REPEATER_MODE:
                return (RR_ERROR_FEATURE_NOT_SUPPORTED);
                /*break; */

            case COMMAND_TYPE_RETIMER_MODE:
                return (RR_ERROR_FEATURE_NOT_SUPPORTED);
                /*break; */

            default:
                break;
            }
#endif
        }
    }
    return (return_result);
}

/**
* @brief      plp_millenio_client_get_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t*  cmd_inf_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  cmd_inf_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t* cmd_inf_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy;
    uint32_t        reg_bh_tx_disable, reg_bh_rx_disable;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);

            switch (cmd_inf_ptr->command) {
            case COMMAND_TYPE_ADAPTATION_RESUME:
                return (RR_ERROR_FEATURE_NOT_SUPPORTED); /*Planned*/
                /*break; */

            case COMMAND_TYPE_RESET:
                /* EGRESS = CL_RX, INGRESS = CL_TX */
                if (cmd_inf_ptr->type.reset.direction == DIR_INGRESS) {
                    ERR_HSIP(reg_bh_tx_disable = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_TX_DISABLE));
                    if (reg_bh_tx_disable)
                        cmd_inf_ptr->type.reset.off_on = CAPI_SWITCH_OFF;
                    else
                        cmd_inf_ptr->type.reset.off_on = CAPI_SWITCH_ON;
                    return_result = RR_SUCCESS;
                } else if (cmd_inf_ptr->type.reset.direction == DIR_EGRESS) {
                    ERR_HSIP(reg_bh_rx_disable = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_RX_DISABLE));
                    if (reg_bh_rx_disable)
                        cmd_inf_ptr->type.reset.off_on = CAPI_SWITCH_OFF;
                    else
                        cmd_inf_ptr->type.reset.off_on = CAPI_SWITCH_ON;
                    return_result = RR_SUCCESS;
                } else if (cmd_inf_ptr->type.reset.direction == DIR_BOTH) {
                    ERR_HSIP(reg_bh_rx_disable = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_RX_DISABLE));
                    ERR_HSIP(reg_bh_tx_disable = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_TX_DISABLE));
                    if (reg_bh_rx_disable && reg_bh_tx_disable)
                        cmd_inf_ptr->type.reset.off_on = CAPI_SWITCH_OFF;
                    else
                        cmd_inf_ptr->type.reset.off_on = CAPI_SWITCH_ON;
                    return_result = RR_SUCCESS;
                }
                break;

            case COMMAND_TYPE_REPEATER_MODE:
                return (RR_ERROR_FEATURE_NOT_SUPPORTED); /*Planned*/
                /*break; */

            case COMMAND_TYPE_RETIMER_MODE:
                return (RR_ERROR_FEATURE_NOT_SUPPORTED); /*Planned*/
                /*break; */

            default:
                return_result = RR_ERROR_WRONG_INPUT_VALUE;
                break;
            }
#endif
            break; /* get the first valid value, return; */
        }
    }

    return (return_result);
}

/**
* @brief      plp_millenio_client_set_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
* @details    This API is used to set the PRBS configuration
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  prbs_info_ptr: this pointer contain PRBS config info
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_set_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    uint8_t lane_index, rx_pam4_mode;
    srds_access_t* cl_acc_addr_ptr;
    srds_access_t capi_client_sa;    
    enum plp_millenio_srds_prbs_polynomial_enum bh_prbs_poly_mode;
    enum plp_millenio_srds_prbs_checker_mode_enum bh_prbs_checker_mode;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;
    err_code_t err_code;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            if (phy_info_ptr->core_ip == CORE_IP_CLIENT && prbs_info_ptr->ptype == CAPI_PRBS_BLACKHAWK) {
                memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
                capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
                cl_acc_addr_ptr = &capi_client_sa;
                /* coverity[mixed_enums] */
                bh_prbs_poly_mode = (enum plp_millenio_srds_prbs_polynomial_enum)(prbs_info_ptr->op.pcfg.poly.bh_poly);
                /* bh_prbs_checker_mode = (enum plp_millenio_srds_prbs_checker_mode_enum)(prbs_info_ptr->op.pcfg.bh_checker_mode); */

                /* Per Blackhawk team, NRZ use prbs_chk_mode = 1, initial seed mode w/ hysteresis */
                /* Per Blackhawk team, PAM use prbs_chk_mode = 2, initial seed mode w/o hysteresis */
                rx_pam4_mode = _plp_millenio_blackhawk_millenio_pmd_rde_field_byte(cl_acc_addr_ptr, 0xd1cb, 9, 13, &err_code);
                if (rx_pam4_mode)
                    bh_prbs_checker_mode = PRBS_INITIAL_SEED_NO_HYSTERESIS;
                else
                    bh_prbs_checker_mode = PRBS_INITIAL_SEED_HYSTERESIS;

                if (prbs_info_ptr->direction == DIR_EGRESS || prbs_info_ptr->direction == DIR_BOTH) /**< Egress, SW -> Serdes_rx */
                {
                    return_result = plp_millenio_client_util_error_code_2_return_result(
                        plp_millenio_blackhawk_millenio_config_rx_prbs(cl_acc_addr_ptr,
                        bh_prbs_poly_mode,
                        bh_prbs_checker_mode,
                        (uint8_t)prbs_info_ptr->op.pcfg.rx_invert));
                    if (return_result != RR_SUCCESS)
                        return (return_result);
                }

                if (prbs_info_ptr->direction == DIR_INGRESS || prbs_info_ptr->direction == DIR_BOTH) /**< Ingress, Serdes_tx -> SW */
                {
                    return_result = plp_millenio_client_util_error_code_2_return_result(
                        plp_millenio_blackhawk_millenio_config_tx_prbs(cl_acc_addr_ptr,
                        bh_prbs_poly_mode,
                        (uint8_t)prbs_info_ptr->op.pcfg.tx_invert));
                    if (return_result != RR_SUCCESS)
                        return (return_result);
                }

            }
#endif
        }
    }
    return (return_result);
}

/**
* @brief      plp_millenio_client_get_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
* @details    This API is used to get the PRBS status information
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] prbs_info_ptr: this pointer return PRBS config information
* 
* @return    returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    uint8_t lane_index;
    srds_access_t* cl_acc_addr_ptr;
    srds_access_t capi_client_sa;    
    enum plp_millenio_srds_prbs_polynomial_enum bh_prbs_poly_mode;
    enum plp_millenio_srds_prbs_checker_mode_enum bh_prbs_checker_mode;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;
    uint8_t prbs_inv = 0x0;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            if (phy_info_ptr->core_ip == CORE_IP_CLIENT && prbs_info_ptr->ptype == CAPI_PRBS_BLACKHAWK) {
                memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
                capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
                cl_acc_addr_ptr = &capi_client_sa;
                /* Egress, SW -> Serdes_rx */
                if (prbs_info_ptr->direction == DIR_EGRESS) {
                    return_result = plp_millenio_client_util_error_code_2_return_result(
                        plp_millenio_blackhawk_millenio_get_rx_prbs_config(cl_acc_addr_ptr,
                        &bh_prbs_poly_mode,
                        &bh_prbs_checker_mode,
                        &prbs_inv));
                    prbs_info_ptr->op.pcfg.rx_invert = prbs_inv;
                    /* coverity[mixed_enums] */
                    prbs_info_ptr->op.pcfg.poly.bh_poly = (capi_bh_prbs_poly_t) bh_prbs_poly_mode;
                }
                /* Ingress, Serdes_tx -> SW */
                if (prbs_info_ptr->direction == DIR_INGRESS) {
                    return_result = plp_millenio_client_util_error_code_2_return_result(
                        plp_millenio_blackhawk_millenio_get_tx_prbs_config(cl_acc_addr_ptr,
                        &bh_prbs_poly_mode,
                        &prbs_inv));
                    prbs_info_ptr->op.pcfg.tx_invert = prbs_inv;
                    /* coverity[mixed_enums] */
                    prbs_info_ptr->op.pcfg.poly.bh_poly = (capi_bh_prbs_poly_t) bh_prbs_poly_mode;
                }

                return (return_result); /*only could get the first lane PRBS information; */
            }
#endif
        }
    }
    return (return_result);
}

/**
* @brief      plp_millenio_client_set_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
* @details    This API is used to set PRBS enable/disable
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  prbs_info_ptr: this pointer contain PRBS enable information
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_set_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    uint8_t lane_index;
    srds_access_t* cl_acc_addr_ptr;
    srds_access_t capi_client_sa;    
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
#ifdef ENABLE_FEC /* millenio: JFEC not supported */
    jfec_txrx_t jfec_txrx;

    uint32_t counter = 0;
    uint8_t poly_pgen = 0;
    uint8_t poly_pmon = 0;
    common_lane_status_reg_t lane_status_reg;
    dw_line_st_t dw_line_st;
    common_jfec_prbs_reg_t common_jfec_prbs_reg;
#endif
    /*uint8_t inv_pgen =0, inv_pmon=0; */
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;
    bool bh_pgen_mode_changed = false;;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            phy_info_ptr->base_addr = plp_millenio_get_bbaddr_top_pam(lane_index);
#ifdef ENABLE_BH
            if ((phy_info_ptr->core_ip == CORE_IP_CLIENT) && (prbs_info_ptr->ptype == CAPI_PRBS_BLACKHAWK)) {
                memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
                capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
                cl_acc_addr_ptr = &capi_client_sa;

                if (prbs_info_ptr->direction == DIR_EGRESS || prbs_info_ptr->direction == DIR_BOTH) /*  Egress, SW -> Serdes_rx */
                {
                    /* Prbs_checker, rx is checker */
                    return_result = plp_millenio_client_util_error_code_2_return_result(
                        plp_millenio_blackhawk_millenio_rx_prbs_en(cl_acc_addr_ptr, (uint8_t)prbs_info_ptr->op.pen.enable));
                }

                if (prbs_info_ptr->direction == DIR_INGRESS || prbs_info_ptr->direction == DIR_BOTH) /*  Ingress, Serdes_tx -> SW */
                {
                    /* Prbs_gen */
                    return_result = plp_millenio_client_util_error_code_2_return_result(
                        plp_millenio_blackhawk_millenio_tx_prbs_en(cl_acc_addr_ptr, (uint8_t)prbs_info_ptr->op.pen.enable));
                    bh_pgen_mode_changed = true;
                }
                if (return_result != RR_SUCCESS) {
                    CAPI_LOG_ERROR("Failed to enable/disable client PRBS\n");
                    return (return_result);
                }
            }
#endif
        }
    }

    if (bh_pgen_mode_changed) {
        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, phy_info_ptr->lane_mask, 0, prbs_info_ptr->op.pen.enable ?
            CAPI_FW_CMD_ENABLE_BH_IGNORE_FAULT : CAPI_FW_CMD_DISABLE_BH_IGNORE_FAULT);
        if (return_result != RR_SUCCESS)
            CAPI_LOG_ERROR("Failed to send BH ignore fault command to FW to enable/disable PRBS\n");  
    }
    return (return_result);
}

/**
* @brief      plp_millenio_capi_client_get_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
* @details    This API is used to get the PRBS enable/disable status
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] prbs_info_ptr: this pointer return PRBS status information
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_client_get_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    uint8_t lane_index;
    srds_access_t* cl_acc_addr_ptr;
    srds_access_t capi_client_sa;    
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    /*jfec_txrx_t jfec_txrx; */
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;
    uint8_t is_enabled = 0x0;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            if ((phy_info_ptr->core_ip == CORE_IP_CLIENT) && (prbs_info_ptr->ptype == CAPI_PRBS_BLACKHAWK)) {
                memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
                capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
                cl_acc_addr_ptr = &capi_client_sa;

                if (prbs_info_ptr->direction == DIR_EGRESS) /* Egress, SW -> Serdes_rx */
                {
                    /* Prbs_checker, rx is checker */
                    return_result = plp_millenio_client_util_error_code_2_return_result(
                        plp_millenio_blackhawk_millenio_get_rx_prbs_en(cl_acc_addr_ptr, &is_enabled));
                    prbs_info_ptr->op.pen.enable = (capi_enable_t)is_enabled;
                } else if (prbs_info_ptr->direction == DIR_INGRESS) /* Ingress, Serdes_tx -> SW */
                {
                    /* Prbs_gen */
                    return_result = plp_millenio_client_util_error_code_2_return_result(
                        plp_millenio_blackhawk_millenio_get_tx_prbs_en(cl_acc_addr_ptr, &is_enabled));
                    prbs_info_ptr->op.pen.enable = (capi_enable_t)is_enabled;
                }
                return (return_result);
            }
#endif
        }
    }
    return (return_result);
}

/**
* @brief      capi_client_get_prbs_status(capi_phy_info_t*    phy_info_ptr,
*                                 capi_prbs_status_t* prbs_st_ptr)
* @details    This API is used to get the PRBS  status
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] prbs_st_ptr: this pointer return PRBS status information
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_status_t* prbs_st_ptr)
{
    uint8_t chk_lock = 1;
    uint8_t lane_index;
    uint32_t prbs_err_cnt;
    srds_access_t  capi_client_sa;    
    srds_access_t* cl_acc_addr_ptr = &capi_client_sa;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint8_t prbs_lock_loss_lh = 0;
    /*const uint64_t lw_ecnt_th = 0xFFFFFFFF; */
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;

    prbs_st_ptr->lock = 0;
    prbs_st_ptr->lock_loss = 0;
    prbs_st_ptr->err.s_err = 0xFFFFFFFF;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            
            chk_lock &= plp_millenio_bh_check_prbs_lock(cl_acc_addr_ptr, GET_LOCAL_LANE_ID(lane_index));

            prbs_st_ptr->lock = chk_lock;

            prbs_err_cnt = plp_millenio_bh_read_prbs_error_cnt(cl_acc_addr_ptr, GET_LOCAL_LANE_ID(lane_index), &prbs_lock_loss_lh);

            if (chk_lock) {
                if (prbs_st_ptr->err.s_err == 0xFFFFFFFF) {
                    prbs_st_ptr->err.s_err = prbs_err_cnt;
                }
                else {
                    prbs_st_ptr->err.s_err += prbs_err_cnt;
                }
            }
            else {
                prbs_st_ptr->err.s_err = 0xFFFFFFFF;
            }

            prbs_st_ptr->lock_loss = prbs_lock_loss_lh;

            return_result = RR_SUCCESS;
#endif
        }
    }
    return (return_result);
}

/**
* @brief      plp_millenio_capi_client_clear_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_type_t ptype)
* @details    This API is used to clear the PRBS  status
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  ptype: this parameter indicate the PRBS type
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_client_clear_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_type_t ptype)
{
    uint8_t lane_index;
    srds_access_t* cl_acc_addr_ptr;
    srds_access_t capi_client_sa;    
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    /*jfec_txrx_t jfec_txrx; */
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;
    uint8_t prbs_lock_loss_lh = 0;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            cl_acc_addr_ptr = &capi_client_sa;

            /* Toggle prbs_checker to clear the status, 0=disable, 1=enable */
            return_result = plp_millenio_client_util_error_code_2_return_result(
                plp_millenio_blackhawk_millenio_rx_prbs_en(cl_acc_addr_ptr, CAPI_DISABLE));

            if (return_result != RR_SUCCESS)
                return (return_result);

            return_result = plp_millenio_client_util_error_code_2_return_result(
                plp_millenio_blackhawk_millenio_rx_prbs_en(cl_acc_addr_ptr, CAPI_ENABLE));

            /* clear sticky bits of PRBS error counter */
            plp_millenio_bh_read_prbs_error_cnt(cl_acc_addr_ptr, GET_LOCAL_LANE_ID(lane_index), &prbs_lock_loss_lh);
#endif
        }
    }
    return (return_result);
}

/**
* @brief      plp_millenio_client_eyescan(capi_phy_info_t* phy_info_ptr, capi_eyescan_info_t* eyescan_info_ptr)
* @details    This API is used to get eye diagram
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  ptype: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_eyescan(capi_phy_info_t* phy_info_ptr, capi_eyescan_info_t* eyescan_info_ptr)
{
    uint8_t lane_index;
    srds_access_t* cl_acc_addr_ptr;
    srds_access_t capi_client_sa;    
    err_code_t __err;
    uint16_t uc_ver_major, uc_ver_minor;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            /* Get serdes pointer first */
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, 0);
            cl_acc_addr_ptr = &capi_client_sa;

            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(cl_acc_addr_ptr));
            uc_ver_major = rdcv_blackhawk_millenio_common_ucode_version(cl_acc_addr_ptr);
            uc_ver_minor = rdcv_blackhawk_millenio_common_ucode_minor_version(cl_acc_addr_ptr);
            CAPI_DEBUG_PRINTF("Serdes uc_ver_major=0x%04x, uc_ver_minor=0x%04x\n", uc_ver_major, uc_ver_minor);

            /* Now do eye scan, how to do it lane by lane */
            CAPI_DEBUG_PRINTF("Serdes Lane_%d Eye Scan\n", lane_index);
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, (uint8_t)lane_index);
            cl_acc_addr_ptr = &capi_client_sa;
            return_result = plp_millenio_client_util_error_code_2_return_result(plp_millenio_blackhawk_millenio_display_eye_scan(cl_acc_addr_ptr));
        }
    }
    return (return_result);
}

return_result_t plp_millenio_client_eye_margin_proj(capi_phy_info_t* phy_info_ptr, capi_eye_margin_proj_info_t *eye_proj_info_ptr)
{
    uint8_t lane_index;
    srds_access_t* cl_acc_addr_ptr;
    srds_access_t capi_client_sa;    
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    capi_eye_margin_proj_info_t eye_proj_info;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;

    CAPI_LOG_INFO("plp_millenio_capi_eye_margin_proj: core_ip = %d, lane_mask=%x\n",
        phy_info_ptr->core_ip, phy_info_ptr->lane_mask);

    /* pause BH uC */
    plp_millenio_capi_rx_adaptation_resume(phy_info_ptr, CAPI_ENABLE);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            /* Get serdes pointer first */
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, 0);
            cl_acc_addr_ptr = &capi_client_sa;
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(cl_acc_addr_ptr));

            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            cl_acc_addr_ptr = &capi_client_sa;

            if (eye_proj_info_ptr) {
                eye_proj_info = *eye_proj_info_ptr;
                if (eye_proj_info.rate == 0) {
                    uint32_t num_bits_per_ms = 0;
                    
                    if (plp_millenio_blackhawk_millenio_INTERNAL_get_num_bits_per_ms(cl_acc_addr_ptr, &num_bits_per_ms) != ERR_CODE_NONE)
                    {
                        CAPI_LOG_ERROR("Failed to get BH rate, lane %d\n", lane_index);                      
                        return RR_ERROR_DIAGNOSTIC;
                    }
                    eye_proj_info.rate = (uint64_t)num_bits_per_ms * 1000;
                }
            }
            else {
                uint32_t num_bits_per_ms = 0;
                
                if (plp_millenio_blackhawk_millenio_INTERNAL_get_num_bits_per_ms(cl_acc_addr_ptr, &num_bits_per_ms) != ERR_CODE_NONE)
                {
                    CAPI_LOG_ERROR("Failed to get BH rate, lane %d\n", lane_index);                      
                    return RR_ERROR_DIAGNOSTIC;
                }
                eye_proj_info.rate = (uint64_t)num_bits_per_ms * 1000;
                eye_proj_info.ber_scan_mode = CAPI_EYE_DIAG_BER_VERT | CAPI_EYE_DIAG_BER_NEG;
                eye_proj_info.timer_control = (uint8_t)(120 / 1.3);       /* 120 seconds */
                eye_proj_info.max_error_control = 100 / 16; /* 100 errors */
            }

            CAPI_LOG_INFO("Serdes Lane_%d Eye Margin Projection, rate %llu ber 0x%x timer %d max_err %d\n",
                lane_index, eye_proj_info.rate, eye_proj_info.ber_scan_mode,
                eye_proj_info.timer_control, eye_proj_info.max_error_control);

            return_result = plp_millenio_client_util_error_code_2_return_result(
                plp_millenio_blackhawk_millenio_eye_margin_proj(cl_acc_addr_ptr,
                (CAPI_DOUBLE)eye_proj_info.rate,
                eye_proj_info.ber_scan_mode,
                eye_proj_info.timer_control,
                eye_proj_info.max_error_control));
        }
    }

    /* resume BH uC */
    plp_millenio_capi_rx_adaptation_resume(phy_info_ptr, CAPI_DISABLE);
    return return_result; 
}



/**
* @brief      plp_millenio_client_get_core_diagnostics(capi_phy_info_t* phy_info_ptr, capi_core_diagnostics_t* capi_core_diag_ptr)
* @details    This API is used to get client core diagnostics
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] capi_core_diag_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_core_diagnostics(capi_phy_info_t* phy_info_ptr, capi_core_diagnostics_t* capi_core_diag_ptr)
{
    uint8_t lane_index;
    srds_access_t* cl_acc_addr_ptr;
    srds_access_t capi_client_sa;    
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            cl_acc_addr_ptr = &capi_client_sa;
            return_result = plp_millenio_client_util_error_code_2_return_result(
                plp_millenio_blackhawk_millenio_display_diag_data(cl_acc_addr_ptr, (0x01 << 1))); /* bit  1 - display core state */

            if (return_result != RR_SUCCESS)
                return (return_result);
        }
    }
    return (return_result);
}

/**
* @brief      plp_millenio_client_get_diagnostics(capi_phy_info_t* phy_info_ptr, capi_diag_info_t* diag_info_ptr)
* @details    This API is used to get client diagnostics info
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  diag_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_diagnostics(capi_phy_info_t* phy_info_ptr, capi_diag_info_t* diag_info_ptr)
{
    uint8_t lane_index, rd_reg, ii;
    int8_t rd_int8_val;
    srds_access_t* cl_acc_addr_ptr;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    err_code_t __err = ERR_CODE_NONE;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t rd_val, cl_bh_txfir_enable_taps;
    int16_t tap_val[6], cl_bh_txfir_tap_value;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            cl_acc_addr_ptr = &capi_client_sa;
            sa__ = cl_acc_addr_ptr;

            /*osr_mode*/
            rd_val = rd_rx_osr_mode();
            diag_info_ptr->osr_mode = 1 << rd_val;
            CAPI_LOG_INFO("\tCL_BH_diagnostics osr_mode \t--   %d\n", diag_info_ptr->osr_mode);

            /*pmd_mode, NRZ=0, PAM4_NS=1, */
            diag_info_ptr->pmd_mode = rd_rx_pam4_mode();
            CAPI_LOG_INFO("\tCL_BH_diagnostics pmd_mode \t--   %s\n", diag_info_ptr->pmd_mode ? "PAM" : "NRZ");

            if (plp_millenio_blackhawk_millenio_pmd_lock_status(cl_acc_addr_ptr, &rd_reg) != ERR_CODE_NONE)
                return RR_ERROR;
            else
                diag_info_ptr->rx_lock = (rd_reg) ? 1 : 0;
            CAPI_LOG_INFO("\tCL_BH_diagnostics cdr rx_lock \t--   %d\n", diag_info_ptr->rx_lock);

            /* signal dectct = !LOS */
            diag_info_ptr->signal_detect = !plp_millenio_blackhawk_millenio_warpper_check_sys_los(cl_acc_addr_ptr);
            CAPI_LOG_INFO("\tCL_BH_diagnostics signal_detect --   %d\n", diag_info_ptr->signal_detect);

            /*vga*/
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_read_rx_afe(cl_acc_addr_ptr, RX_AFE_VGA, &rd_int8_val));
            diag_info_ptr->vga = rd_int8_val;
            CAPI_LOG_INFO("\tCL_BH_diagnostics vga \t\t--   %d\n", diag_info_ptr->vga);

            /*dc_offset*/
            diag_info_ptr->dc_offset = rd_ams_rx_dc_offset();
            CAPI_LOG_INFO("\tCL_BH_diagnostics dc_offset \t--   %d\n", diag_info_ptr->dc_offset);

            /*pf*/
            __err |= plp_millenio_blackhawk_millenio_read_rx_afe(cl_acc_addr_ptr, RX_AFE_PF, &rd_int8_val);
            diag_info_ptr->pf_main = rd_int8_val;
            diag_info_ptr->peaking_filter = rd_int8_val;
            CAPI_LOG_INFO("\tCL_BH_diagnostics pf_main \t--   %d\n", diag_info_ptr->pf_main);
            CAPI_LOG_INFO("\tCL_BH_diagnostics peaking_filter \t--   %d\n", diag_info_ptr->peaking_filter);

            if (!diag_info_ptr->pmd_mode) {
                /*DFE1*/
                __err |= plp_millenio_blackhawk_millenio_read_rx_afe(cl_acc_addr_ptr, RX_AFE_DFE1, &rd_int8_val);
                diag_info_ptr->dfe1 = rd_int8_val;
                CAPI_LOG_INFO("\tCL_BH_diagnostics dfe1 \t\t--   %d\n", diag_info_ptr->dfe1);
            }
            
            /*DFE2*/
            __err |= plp_millenio_blackhawk_millenio_read_rx_afe(cl_acc_addr_ptr, RX_AFE_DFE2, &rd_int8_val);
            diag_info_ptr->dfe2 = rd_int8_val;
            CAPI_LOG_INFO("\tCL_BH_diagnostics dfe2 \t\t--   %d\n", diag_info_ptr->dfe2);
            /*DFE3*/
            __err |= plp_millenio_blackhawk_millenio_read_rx_afe(cl_acc_addr_ptr, RX_AFE_DFE3, &rd_int8_val);
            diag_info_ptr->dfe3 = rd_int8_val;
            CAPI_LOG_INFO("\tCL_BH_diagnostics dfe3 \t\t--   %d\n", diag_info_ptr->dfe3);
            /*DFE4*/
            __err |= plp_millenio_blackhawk_millenio_read_rx_afe(cl_acc_addr_ptr, RX_AFE_DFE4, &rd_int8_val);
            diag_info_ptr->dfe4 = rd_int8_val;
            CAPI_LOG_INFO("\tCL_BH_diagnostics dfe4 \t\t--   %d\n", diag_info_ptr->dfe4);
            /*DFE5*/
            __err |= plp_millenio_blackhawk_millenio_read_rx_afe(cl_acc_addr_ptr, RX_AFE_DFE5, &rd_int8_val);
            diag_info_ptr->dfe5 = rd_int8_val;
            CAPI_LOG_INFO("\tCL_BH_diagnostics dfe5 \t\t--   %d\n", diag_info_ptr->dfe5);
            /*DFE6*/
            __err |= plp_millenio_blackhawk_millenio_read_rx_afe(cl_acc_addr_ptr, RX_AFE_DFE6, &rd_int8_val);
            diag_info_ptr->dfe6 = rd_int8_val;
            CAPI_LOG_INFO("\tCL_BH_diagnostics dfe6 \t\t--   %d\n", diag_info_ptr->dfe6);

            /*rx ppm */
            diag_info_ptr->rx_ppm = rd_cdr_integ_reg()/84;
            CAPI_LOG_INFO("\tCL_BH_diagnostics rx_ppm  --   %d\n", diag_info_ptr->rx_ppm);

            /*tx ppm */
            diag_info_ptr->tx_ppm = ((int32_t)rd_tx_pi_integ2_reg())*3125/32768;
            CAPI_LOG_INFO("\tCL_BH_diagnostics tx_ppm  --   %d\n", diag_info_ptr->tx_ppm);

            /* txfir */
            for (ii = 0; ii < 6; ii++) {
                __err |= plp_millenio_blackhawk_millenio_read_tx_afe(cl_acc_addr_ptr,
                    (enum blackhawk_millenio_tx_afe_settings_enum)(ii),
                    &(cl_bh_txfir_tap_value));
                tap_val[ii] = cl_bh_txfir_tap_value;
            }
            /* Load up tap value, 0/2=3TAP, 1/3=6TAP */
            cl_bh_txfir_enable_taps = rd_txfir_tap_en();
            if ((cl_bh_txfir_enable_taps == 0) || (cl_bh_txfir_enable_taps == 2)) {
                diag_info_ptr->txfir_pre = tap_val[0];
                diag_info_ptr->txfir_main = tap_val[1];
                diag_info_ptr->txfir_post1 = tap_val[2];
                diag_info_ptr->txfir_pre2 = 0;
                diag_info_ptr->txfir_post2 = 0;
                diag_info_ptr->txfir_post3 = 0;
            } else {
                diag_info_ptr->txfir_pre2 = tap_val[0];
                diag_info_ptr->txfir_pre = tap_val[1];
                diag_info_ptr->txfir_main = tap_val[2];
                diag_info_ptr->txfir_post1 = tap_val[3];
                diag_info_ptr->txfir_post2 = tap_val[4];
                diag_info_ptr->txfir_post3 = tap_val[5];
            }

            CAPI_LOG_INFO("\tCL_BH_diagnostics txfir_pre2  --   %d  \n", diag_info_ptr->txfir_pre2);
            CAPI_LOG_INFO("\tCL_BH_diagnostics txfir_pre1  --   %d \n", diag_info_ptr->txfir_pre);
            CAPI_LOG_INFO("\tCL_BH_diagnostics txfir_main  --   %d \n", diag_info_ptr->txfir_main);
            CAPI_LOG_INFO("\tCL_BH_diagnostics txfir_post1  --   %d \n", diag_info_ptr->txfir_post1);
            CAPI_LOG_INFO("\tCL_BH_diagnostics txfir_post2  --   %d \n", diag_info_ptr->txfir_post2);
            CAPI_LOG_INFO("\tCL_BH_diagnostics txfir_post3  --   %d \n", diag_info_ptr->txfir_post3);

            /*tx_pll_select*/
            diag_info_ptr->tx_pll_select = rd_tx_pll_select();
            CAPI_LOG_INFO("\tCL_BH_diagnostics tx_pll_select --   %d\n", diag_info_ptr->tx_pll_select);
            /*rx_pll_select*/
            diag_info_ptr->rx_pll_select = rd_rx_pll_select();
            CAPI_LOG_INFO("\tCL_BH_diagnostics rx_pll_select --   %d\n", diag_info_ptr->rx_pll_select);

            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(sa__));
            diag_info_ptr->eyescan.heye_left = plp_millenio_blackhawk_millenio_INTERNAL_eye_to_mUI(sa__, rdv_usr_sts_heye_left());
            diag_info_ptr->eyescan.heye_right = plp_millenio_blackhawk_millenio_INTERNAL_eye_to_mUI(sa__, rdv_usr_sts_heye_right());
            diag_info_ptr->eyescan.veye_upper = plp_millenio_blackhawk_millenio_INTERNAL_eye_to_mV(sa__, rdv_usr_sts_veye_upper(), 0);
            diag_info_ptr->eyescan.veye_lower = plp_millenio_blackhawk_millenio_INTERNAL_eye_to_mV(sa__, rdv_usr_sts_veye_lower(), 0);
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_get_eye_size(sa__, &diag_info_ptr->rx_eye_size));

            return_result = RR_SUCCESS;
#endif
            break;
        }
    }
    CAPI_LOG_INFO("\tCL_BH_diagnostics err_code %d, %d \n", __err, return_result);    
    return (return_result);
}

/**
* @brief      plp_millenio_client_pmd_info_dump(capi_phy_info_t* phy_info_ptr, capi_pmd_info_type_t* pmd_info_ptr)
* @details    This API is used to dump PMD info
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  md_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_pmd_info_dump(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
{
    uint8_t lane_index;
    srds_access_t* cl_acc_addr_ptr;
    srds_access_t capi_client_sa;    
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            uint8_t core, lane;

            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            cl_acc_addr_ptr = &capi_client_sa;

            core = plp_millenio_blackhawk_millenio_get_core(cl_acc_addr_ptr);
            lane = plp_millenio_blackhawk_millenio_get_lane(cl_acc_addr_ptr);

            return_result = plp_millenio_client_util_error_code_2_return_result(
                plp_millenio_blackhawk_millenio_reg_dump(cl_acc_addr_ptr, core, lane, NULL));

            if (return_result == RR_SUCCESS) {
                return_result = plp_millenio_client_util_error_code_2_return_result(
                    plp_millenio_blackhawk_millenio_uc_core_var_dump(cl_acc_addr_ptr, core, NULL));

                if (return_result == RR_SUCCESS) {
                    return_result = plp_millenio_client_util_error_code_2_return_result(
                        plp_millenio_blackhawk_millenio_uc_lane_var_dump(cl_acc_addr_ptr, core, lane, NULL));
                } else {
                    return (return_result);
                }
            } else {
                return (return_result);
            }
        }
    }

    return (return_result);
}

/**
* @brief      plp_millenio_client_rx_adaptation_resume(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
* @details    This API is used 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  md_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_rx_adaptation_resume(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
{
    uint8_t lane_index;
    srds_access_t* cl_acc_addr_ptr;
    srds_access_t capi_client_sa;    
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            cl_acc_addr_ptr = &capi_client_sa;

            return_result = plp_millenio_client_util_error_code_2_return_result(
                plp_millenio_blackhawk_millenio_stop_rx_adaptation(cl_acc_addr_ptr, (uint8_t)enable));

            if (return_result != RR_SUCCESS)
                return (return_result);
        }
    }
    return (return_result);
}

/**
* @brief      plp_millenio_client_internal_restart_cdr(capi_phy_info_t* phy_info_ptr)
* @details    This API is used 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  md_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_internal_restart_cdr(capi_phy_info_t* phy_info_ptr)
{
    uint8_t lane_index;
    err_code_t error_code;
    srds_access_t* client_access_ptr;
    srds_access_t capi_client_sa;    
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            client_access_ptr = &capi_client_sa;

            error_code = plp_millenio_blackhawk_millenio_rx_restart_oneshot(client_access_ptr, 1); /* Oneshot vs HOLD */
            /*error_code = plp_millenio_blackhawk_millenio_rx_restart(client_access_ptr, 1);*/    /* HOLD */

            return (plp_millenio_client_util_error_code_2_return_result(error_code));
#endif
        }
    }
    return (RR_SUCCESS);
}

/**
* @brief      plp_millenio_client_set_link_training_info(capi_phy_info_t*           phy_info_ptr,
*                                         capi_lnktrn_info_t* link_trn_info_ptr)
* @details    This API is used to set the link training configuration parameters
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: this pointer carries detail information necessary to identify the Phy
* @param[in]  capi_lnktrn_info_t: pointer to the line side link training config parameters 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_set_link_training_info(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_info_t* link_trn_info_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy;
    bool bh_mode_changed = false;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);

            /*Config Link training interface*/
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_LINK_TRAINING,
                link_trn_info_ptr->lnktrn_en ? 1 : 0);
            
            bh_mode_changed = true;
#endif
        }
    }

    if (bh_mode_changed) {
        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, phy_info_ptr->lane_mask, 0, MODE_CHG_CMD_SET_BLACKHAWK_MODE);       
    }
    return (return_result);
}

/**
* @brief      plp_millenio_client_get_link_training_info(capi_phy_info_t*           phy_info_ptr,
*                                         capi_lnktrn_info_t* link_trn_info_ptr)
* @details    This API is used to get the link training configuration parameters
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: this pointer carries detail information necessary to identify the Phy
* @param[out] link_trn_info_ptr: this pointer contains link training config parameters
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_link_training_info(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_info_t* link_trn_info_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    err_code_t __err = ERR_CODE_NONE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy, cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);
            memset((void*)link_trn_info_ptr, 0, sizeof(capi_lnktrn_info_t));

            ERR_HSIP(link_trn_info_ptr->lnktrn_en = (capi_enable_t)hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_LINK_TRAINING));

            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            sa__ = &capi_client_sa;
            /* Check NRZ or PAM4 */
            if (rd_rx_pam4_mode()) {
                link_trn_info_ptr->lnktrn_type = LNKTRN_802_3CD; /* PAM4 */
            }
            else if(rd_rx_osr_mode()!=0) {
                link_trn_info_ptr->lnktrn_type = LNKTRN_CL72; /* 10G */
            }
            else
                link_trn_info_ptr->lnktrn_type = LNKTRN_CL93; /* 25G */
            return RR_SUCCESS;
#endif
        }
    }
    return (return_result);
}
/**
* @brief      plp_millenio_client_get_link_training_status(capi_phy_info_t*             phy_info_ptr,
*                                            capi_link_training_status_t* link_trn_status_ptr)
* @details    This API is used to get tx link training status.
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: this pointer carries detail information necessary to identify the Phy
* @param[out] link_trn_status_ptr: this pointer contains the line side link training status params
*             which needs to be populated
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_link_training_status(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_status_t* link_trn_status_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    err_code_t __err = ERR_CODE_NONE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            sa__ = &capi_client_sa;

            memset((void*)link_trn_status_ptr, 0, sizeof(capi_lnktrn_status_t));

            link_trn_status_ptr->lnktrn_en = (capi_enable_t)rd_linktrn_ieee_training_enable();
            if (link_trn_status_ptr->lnktrn_en) {
                link_trn_status_ptr->lnktrn_err      = (capi_lnktrn_err_t)rd_linktrn_ieee_training_failure();
                link_trn_status_ptr->lnktrn_done     = rd_pmd_rx_lock();
                link_trn_status_ptr->lnktrn_frm_lck  = rd_linktrn_ieee_frame_lock();
                link_trn_status_ptr->lnktrn_recv_rdy = rd_linktrn_ieee_receiver_status();
            }
            return (RR_SUCCESS);
#endif
        }
    }
    return (return_result);
}

return_result_t plp_millenio_client_prbs_inject_error(capi_phy_info_t* phy_info_ptr, capi_prbs_err_inject_t* prbs_err_inj_ptr)
{
    uint32_t i;
    uint8_t lane_index;
    err_code_t error_code = RR_SUCCESS;
    srds_access_t  capi_client_sa;    
    srds_access_t* client_access_ptr = &capi_client_sa;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t cl_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);

            for (i = 0; i < prbs_err_inj_ptr->inject_err_num; i++) {
                error_code = plp_millenio_blackhawk_millenio_tx_prbs_err_inject(client_access_ptr, 1);
            }
#endif
        }
    }
    return (plp_millenio_client_util_error_code_2_return_result(error_code));
}

/*******************************************/
/*  Diagnostic Functions                   */
/*******************************************/

return_result_t plp_millenio_client_display_config(capi_phy_info_t* phy_info_ptr)
{
    uint8_t laneid;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t cl_phy;
    capi_phy_info_t fw_phy;
    uint8_t an_enabled;

    for (laneid = 0; laneid < max_lanes; laneid++) {
        if (phy_info_ptr->lane_mask & (0x01 << laneid)) {
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, laneid);
            sa__ = &capi_client_sa;
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_display_core_config(sa__));
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, laneid);
            sa__ = &capi_client_sa;
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_display_lane_config(sa__));
            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, laneid);
            ERR_HSIP(an_enabled = (uint8_t) hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_AUTONEG_ENABLED));
            EFUN_PRINTF(("AN_ENABLED                          = %d  \n", an_enabled));
#endif
        }
    }
    return RR_SUCCESS;
}

return_result_t plp_millenio_client_display_state(capi_phy_info_t* phy_info_ptr)
{
    uint8_t laneid = 0;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t cl_phy;

    for (laneid = 0; laneid < max_lanes; laneid++) {
        if (phy_info_ptr->lane_mask & (0x01 << laneid)) { 
#ifdef ENABLE_BH
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, laneid);
            sa__ = &capi_client_sa;
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(sa__));
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_display_core_state(sa__));

            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, laneid);
            sa__ = &capi_client_sa;
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(sa__));
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_display_lane_state_hdr());
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_display_lane_state(sa__));
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_display_lane_state_legend());
#endif
        }
    }
    return RR_SUCCESS;
}

return_result_t plp_millenio_client_display_diag_data(capi_phy_info_t* phy_info_ptr, enum capi_diag_level_enum diag_level)
{
    uint8_t laneid;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t cl_phy;

    for (laneid = 0; laneid < max_lanes; laneid++) {
        if (phy_info_ptr->lane_mask & (0x01 << laneid)) {
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, laneid);
            sa__ = &capi_client_sa;
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(sa__));                
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_display_diag_data(sa__, (uint16_t)diag_level));
        }
    }
    return RR_SUCCESS;
}

return_result_t plp_millenio_client_diag_access(capi_phy_info_t* phy_info_ptr, enum capi_diag_access_enum type, uint16_t addr, uint16_t data, uint16_t param)
{
    uint8_t laneid;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t cl_phy;

    for (laneid = 0; laneid < max_lanes; laneid++) {
        if (phy_info_ptr->lane_mask & (0x01 << laneid)) {
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, laneid);
            sa__ = &capi_client_sa;
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(sa__));
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_diag_access(sa__, (enum plp_millenio_srds_diag_access_enum)type, addr, data, param));
        }
    }
    return RR_SUCCESS;
}

return_result_t plp_millenio_client_display_core_state(capi_phy_info_t* phy_info_ptr)
{
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    capi_phy_info_t cl_phy;

    memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
    capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, 0);
    sa__ = &capi_client_sa;
    CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(sa__));
    CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_display_core_state(sa__));
    return RR_SUCCESS;
}

return_result_t plp_millenio_client_display_lane_state(capi_phy_info_t* phy_info_ptr)
{
    uint8_t laneid;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t cl_phy;

    CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_display_lane_state_hdr());
    for (laneid = 0; laneid < max_lanes; laneid++) {
        if (phy_info_ptr->lane_mask & (0x01 << laneid)) {
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, laneid);
            sa__ = &capi_client_sa;
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(sa__));            
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_display_lane_state(sa__));
        }
    }
    return RR_SUCCESS;
}

return_result_t plp_millenio_client_read_event_log(capi_phy_info_t* phy_info_ptr)
{
    uint8_t laneid;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;    
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t cl_phy;

    CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_display_lane_state_hdr());
    for (laneid = 0; laneid < max_lanes; laneid++) {
        if (phy_info_ptr->lane_mask & (0x01 << laneid)) {
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, laneid);
            sa__ = &capi_client_sa;
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(sa__));
            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_read_event_log(sa__));
        }
    }
    return RR_SUCCESS;
}

return_result_t plp_millenio_capi_client_prbs_error_analyzer_proj(capi_phy_info_t* phy_info_ptr, uint16_t prbs_err_fec_size, uint8_t hist_errcnt_thresh, uint32_t timeout_s)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t cl_phy;
    srds_access_t* cl_acc_addr_ptr;
    srds_access_t capi_client_sa;    

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
            capi_client_sa = plp_millenio_capi_util_get_client_access_address(&cl_phy, lane_index);
            cl_acc_addr_ptr = &capi_client_sa;
            if (plp_millenio_blackhawk_millenio_display_prbs_error_analyzer_proj(cl_acc_addr_ptr, prbs_err_fec_size, hist_errcnt_thresh, timeout_s) != ERR_CODE_NONE) {
                CAPI_LOG_ERROR("capi_prbs_error_proj: failed on lane %u\n", lane_index);
                return RR_ERROR_DIAGNOSTIC;
            }
        }
    }
    return RR_SUCCESS;   
}


/**
 * @brief      plp_millenio_capi_client_txpi_cnfg(capi_phy_info_t* phy_info_ptr, uint8_t txpi_en_val)
 * @details    This API is used to inject error into prbs
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  txpi_en_val : value to be written for txpi_en.
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_client_txpi_cnfg(capi_phy_info_t* phy_info_ptr, uint8_t txpi_en_val)   {
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    uint16_t wdata = 0, wmask = 0;
    capi_phy_info_t cl_phy;

    wdata = (uint16_t) (txpi_en_val & 0x1);
    wmask = (uint16_t) 0x1;
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &cl_phy, lane_index);
            hsip_wr_fields((&cl_phy),  TX_PI_MILLENIO_TX_PI_CONTROL_0, wmask, wdata);
        }
    }
    return RR_SUCCESS;   
}

/**
 * @brief      plp_millenio_capi_pick_bh_pll(capi_phy_info_t* phy_info_ptr, capi_port_entry_t *port_ptr, 
                               uint32_t pll_div,, octal_port_mode_config2_reg_t *pm_cfg2_ptr)
 * @details    This API is used to make decision for the BH PLL selection
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  port_ptr : a pointer which carries the mode config information
 * @param[out]  port_ptr : a pointer which carries the mode config2 register value
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_pick_bh_pll(capi_phy_info_t* phy_info_ptr,
                                 capi_port_entry_t *port_ptr,
                                 uint32_t port_cfg_plldiv,
                                  octal_port_mode_config2_reg_t *pm_cfg2_ptr)
{
    int8_t idx;
#if OLD_SET_CONFIG
    /**, port_st_phy; **/
#endif
    uint8_t idx_pll, port_idx;
    uint8_t bh_max_lane;
    uint32_t pkg_id;
    srds_access_t* client_access_ptr;
    srds_access_t capi_client_sa;    
    capi_phy_info_t capi_phy;
    bh_pll_st_t  bh_pll[4][2];
    bh_pll_pick_t bh_pll_pick[4];
    return_result_t return_result = RR_SUCCESS;
    const uint32_t bh_blk_mask[4] = {0xF, 0xF0, 0xF00, 0xF000};
    const uint8_t bh_blk_id_map0[2][4]={{12, 8, 4, 0}, {0, 4}};
    const uint8_t bh_pll_map0[2][4]={{3, 2, 1, 0}, {0, 1}};
    uint8_t bh_blk_id=0;
    octal_port_mode_status1_reg_t port_cfg1_ptr;
    octal_port_mode_status2_reg_t port_cfg2_ptr; 
    octal_port_mode_status3_reg_t port_cfg3_ptr;
    octal_port_mode_status4_reg_t port_cfg4_ptr;

    memset((void *)&capi_phy, 0, sizeof(capi_phy_info_t));
    memcpy((void *)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.base_addr = OCTAL_TOP_REGS;
    capi_phy.phy_id = phy_info_ptr->phy_id;

    capi_phy.base_addr = OCTAL_TOP_REGS;
    pkg_id = plp_millenio_util_get_package_id(&capi_phy);

    if(pkg_id==0x81724){
        bh_blk_id=0;
#if OLD_SET_CONFIG
         port_st_phy=2;
#endif
    } else{
        bh_blk_id=1;
#if OLD_SET_CONFIG
        port_st_phy=1;
#endif
    }
    memset(bh_pll, 0, sizeof(bh_pll));
    memset(bh_pll_pick, 0, sizeof(bh_pll_pick));
    
    capi_phy.core_ip = CORE_IP_CLIENT;
    bh_max_lane = MAX_LANES(&capi_phy);
    /* BH PLL Objective: 
       1) If all lanes of one BH require the same rate, we only need to turn on one PLL. This reduces power.
       2) BH3.PLL1 and BH2.PLL0 should be different rate. 
       3) BH2.PLL1 and BH1.PLL0 should be different rate
     */
    /*Get the BH PLL lock status, and if PLL locked, to get its PLL ratio*/
    for(idx=0; idx<GET_BLOCK_NBR(bh_max_lane); idx++) {
        capi_phy.phy_id = phy_info_ptr->phy_id;
        capi_client_sa = plp_millenio_capi_util_get_client_access_address(&capi_phy, bh_blk_id_map0[bh_blk_id][idx]);
        client_access_ptr = &capi_client_sa;
        for(idx_pll=0; idx_pll<2; idx_pll++) {
            if(idx_pll)
                client_access_ptr->bbaddr = BLACKHAWK_PLL_1;
            else
                client_access_ptr->bbaddr = BLACKHAWK_PLL_0;
            client_access_ptr->pll_id = idx_pll;
            /* EFUN(plp_millenio_blackhawk_millenio_INTERNAL_pll_lock_status(client_access_ptr, &bh_pll[idx][idx_pll].pll_use, &bh_pll[idx][idx_pll].pll_lol));
             if (bh_pll[idx][idx_pll].pll_use) */
             {
                CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_INTERNAL_read_pll_div(client_access_ptr, &bh_pll[idx][idx_pll].pll_div));
            }
        }
    }
    
    for(port_idx=0; port_idx<MAX_PORT; port_idx++){
#if OLD_SET_CONFIG
        capi_phy.core_ip = CORE_IP_DW;
        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<port_idx, CAPI_LANE_CMD_GET_PORT);
        if(return_result!=RR_SUCCESS) {
            CAPI_LOG_ERROR("Wrong command return for GET_PORT 0x%x \n", return_result);
            return return_result;
        }
        
        capi_phy.base_addr = TOP_PAM_AMBA_CH0;
        capi_phy.phy_id = phy_info_ptr->phy_id + port_st_phy;
        ERR_HSIP(port_cfg1_ptr.words = (uint16_t)hsip_rd_reg_(&capi_phy, OCTAL_PORT_MODE_STATUS_1_REG));
        ERR_HSIP(port_cfg2_ptr.words = (uint16_t)hsip_rd_reg_(&capi_phy, OCTAL_PORT_MODE_STATUS_2_REG));
        capi_phy.base_addr = TOP_PAM_AMBA_CH1;
        ERR_HSIP(port_cfg3_ptr.words = (uint16_t)hsip_rd_reg_(&capi_phy, OCTAL_PORT_MODE_STATUS_3_REG));
#else 
        plp_millenio_get_port_status(phy_info_ptr, pkg_id, port_idx, &port_cfg1_ptr, &port_cfg2_ptr, &port_cfg3_ptr, &port_cfg4_ptr);
#endif
        if(port_cfg1_ptr.fields.port_vld){
            for(idx=GET_BLOCK_NBR(bh_max_lane)-1; idx>=0; idx--){
                if((port_cfg3_ptr.words & bh_blk_mask[bh_pll_map0[bh_blk_id][idx]])==0)
                    continue;
                switch(bh_pll_map0[bh_blk_id][idx]){
                case 0:
                if(port_cfg2_ptr.fields.pll_id_bh0)
                   bh_pll[idx][1].pll_use = 1;
                else
                   bh_pll[idx][0].pll_use =1;
                break;
                case 1:
                if(port_cfg2_ptr.fields.pll_id_bh1)
                   bh_pll[idx][1].pll_use = 1;
                else
                   bh_pll[idx][0].pll_use =1;
                break;
                case 2:
                if(port_cfg2_ptr.fields.pll_id_bh2)
                   bh_pll[idx][1].pll_use = 1;
                else
                   bh_pll[idx][0].pll_use =1;
                break;
                case 3:
                if(port_cfg2_ptr.fields.pll_id_bh3)
                   bh_pll[idx][1].pll_use = 1;
                else
                   bh_pll[idx][0].pll_use =1;
                break;
                }
            }
        }

    }
    for(idx=0; idx<GET_BLOCK_NBR(bh_max_lane); idx++) {
        for(idx_pll=0; idx_pll<2; idx_pll++) {
            CAPI_LOG_INFO("BH %d PLL %d in use %d ratio %d\n", idx, idx_pll, bh_pll[idx][idx_pll].pll_use, bh_pll[idx][idx_pll].pll_div);
        }
    }
    for(idx=GET_BLOCK_NBR(bh_max_lane)-1; idx>=0; idx--) {
        if((port_ptr->host_cfg.lane_mask & bh_blk_mask[bh_pll_map0[bh_blk_id][idx]])==0)
            continue;
        switch(idx){
        case 3:{    
            if(pkg_id!=0x81724)
                break;
            /****************************************** For any lane config in BH3 **********************************************

                Use_BH3_PLL0 = (BH3.PLL0_is_same_rate) ||                  
                               i.e. use PLL0 if it is already being used and is the same rate 
                               (BH3.PLL0_is_not_busy && BH3.PLL1_is_diff_rate) ||   
                               i.e. use PLL0 if PLL0 is available and PLL1 is being used at a different rate 
                               (BH3.No_PLL_in_use && BH2.No_PLL_in_Use && BH1.PLL0_is_same_rate) ||  
                               no PLL is being used in BH3 and BH2 and BH1_PLL0 is same rate..     
                               this means BH2.PLL0_is_same_rate is potentially possible in future  
                               (BH3.No_PLL_in_use && (BH2.PLL0_is_same_rate || BH2.PLL1_is_diff_rate)) ;
                Use_BH3_PLL1 = ~Use_BH3_PLL0 && (
                               (BH3.PLL1_is_same_rate) ||
                               i.e. use PLL1 if it is already being used and is the same rate 
                               (BH3.PLL1_is_not_busy && BH3.PLL0_is_diff_rate) || 
                               i.e. use PLL1 if PLL1 is available and PLL0 is being used at a different rate 
                               Note : this decision may not be good, if BH2.PLL0_is_same_rate.. but there is no choice. 
                               (BH3.No_PLL_in_use && BH2.No_PLL_in_Use && BH1.PLL0_is_diff_rate) ||  
                               no PLL is being used in BH3 and BH2 and BH1_PLL0 is dif rate..     
                               this means BH2.PLL1_is_same_rate is potentially possible in future  
                               (BH3.No_PLL_in_use && (BH2.PLL0_is_diff_rate || BH2.PLL1_is_same_rate))
                               ) ;
        
                BH3_PLL_config_err       = ~(Use_BH3_PLL0 || Use_BH3_PLL1) ;
                BH3_PLL1_config_not_good = Use_BH3_PLL1 & BH2.PLL0_is_same_rate ;
            */
            bh_pll_pick[idx].use_pll0 = (bh_pll[idx][0].pll_div==port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_div!=port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_use==0 && bh_pll[2][0].pll_use==0 && bh_pll[2][1].pll_use==0 && bh_pll[1][0].pll_div==port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_use==0 && (bh_pll[2][0].pll_div==port_cfg_plldiv || bh_pll[2][1].pll_div!=port_cfg_plldiv));
            bh_pll_pick[idx].use_pll1 = (!bh_pll_pick[idx].use_pll0) &&
                                        ((bh_pll[idx][1].pll_div==port_cfg_plldiv) ||
                                        (bh_pll[idx][1].pll_use==0 && bh_pll[idx][0].pll_div!=port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_use==0 && bh_pll[2][0].pll_use==0 && bh_pll[2][1].pll_use==0 && bh_pll[1][0].pll_div!=port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_use==0 && (bh_pll[2][0].pll_div!=port_cfg_plldiv || bh_pll[2][1].pll_div==port_cfg_plldiv)));

            bh_pll_pick[idx].pll_cfg_err = !(bh_pll_pick[idx].use_pll0 || bh_pll_pick[idx].use_pll1);
            bh_pll_pick[idx].pll1_cfg_not_good = bh_pll_pick[idx].use_pll1 && (bh_pll[2][0].pll_div==port_cfg_plldiv);
        }
        break;
        case 2:{
            if(pkg_id!=0x81724)
                break;
            /****************************************** For any lane config in BH2 **********************************************

                Use_BH2_PLL0 = (BH2.PLL0_is_same_rate) ||                                            
                               i.e. use PLL0 if it is already being used and is the same rate 
                               (BH2.PLL0_is_not_busy && BH2.PLL1_is_diff_rate) ||                    
                               i.e. use PLL0 if PLL0 is available and PLL1 is being used at a different rate 
                               NOTE : this decision may be BAD, if BH3.PLL1_is_same_rate.. but there is no choice. 
                               BH2.No_PLL_in_use && BH3.PLL1_is_same_rate && BH1.PLL0_is_same_rate) || 
                               NOTE : BAD choice, but there is no option 
                               (BH2.No_PLL_in_use && BH3.No_PLL_in_use && BH1.No_PLL_in_use) || 
                               (BH2.No_PLL_in_use && 
                                  (BH3.PLL0_is_same_rate || BH3.PLL1_is_diff_rate || BH1.PLL0_is_same_rate || BH1.PLL1_is_diff_rate)) ;
                Use_BH2_PLL1 = ~Use_BH2_PLL0 && (
                               (BH2.PLL1_is_same_rate) ||                           
                               (BH2.PLL1_is_not_busy && BH2.PLL0_is_diff_rate) ||   
                               Note : this decision may not be good, if BH1.PLL0_is_same_rate.. but there is no choice. 
                               (BH2.No_PLL_in_use && 
                                  (BH3.PLL1_is_same_rate || BH3.PLL0_is_diff_rate || BH1.PLL1_is_same_rate || BH1.PLL0_is_diff_rate)) ;

                BH2_PLL_config_err       = ~(Use_BH2_PLL0 || Use_BH2_PLL1) ;
                BH2_PLL1_config_not_good = Use_BH2_PLL1 & BH1.PLL0_is_same_rate ;
                BH2_PLL0_config_not_good = Use_BH2_PLL0 & BH3.PLL1_is_same_rate ;
            */
            
            bh_pll_pick[idx].use_pll0 = (bh_pll[idx][0].pll_div==port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_div!=port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_use==0 && bh_pll[3][0].pll_use==0 && bh_pll[3][1].pll_use==0 && bh_pll[1][0].pll_use==0 && bh_pll[1][1].pll_use==0) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_use==0 && 
                                            (bh_pll[3][0].pll_div==port_cfg_plldiv || bh_pll[3][1].pll_div!=port_cfg_plldiv || bh_pll[1][0].pll_div==port_cfg_plldiv || bh_pll[1][1].pll_div!=port_cfg_plldiv));
            bh_pll_pick[idx].use_pll1 = (!bh_pll_pick[idx].use_pll0) &&
                                        ((bh_pll[idx][1].pll_div==port_cfg_plldiv) ||
                                        (bh_pll[idx][1].pll_use==0 && bh_pll[idx][0].pll_div!=port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_use==0 && 
                                        (bh_pll[3][1].pll_div==port_cfg_plldiv || bh_pll[3][0].pll_div!=port_cfg_plldiv || bh_pll[1][1].pll_div==port_cfg_plldiv || bh_pll[1][0].pll_div!=port_cfg_plldiv)));
            bh_pll_pick[idx].pll_cfg_err = !(bh_pll_pick[idx].use_pll0 || bh_pll_pick[idx].use_pll1);
            bh_pll_pick[idx].pll1_cfg_not_good = bh_pll_pick[idx].use_pll1 && (bh_pll[1][0].pll_div==port_cfg_plldiv);
            bh_pll_pick[idx].pll0_cfg_not_good = bh_pll_pick[idx].use_pll0 && (bh_pll[3][1].pll_div==port_cfg_plldiv);

        }
        break;
        case 1: {
            /****************************************** For any lane config in BH1 *********************************************

                Use_BH1_PLL0 = (BH1.PLL0_is_same_rate) ||        
                                i.e. use PLL0 if it is already being used and is the same rate 
                               (BH1.PLL0_is_not_busy && BH1.PLL1_is_diff_rate) ||     
                               i.e. use PLL0 if PLL0 is available and PLL1 is being used at a different rate 
                               NOTE : this decision may be BAD, if BH2.PLL1_is_same_rate.. but there is no choice. 
                               (BH1.No_PLL_in_use && (BH2.PLL0_is_same_rate || BH2.PLL1_is_diff_rate));
                               
                Use_BH1_PLL1 = ~Use_BH1_PLL0 && ((BH1.PLL1_is_same_rate) ||  
                               i.e. use PLL1 if it is already being used and is the same rate 
                               (BH1.PLL1_is_not_busy && BH1.PLL0_is_diff_rate) ||
                               i.e. use PLL1 if PLL1 is available and PLL0 is being used at a different rate 
                               (BH1.No_PLL_in_use && BH2.No_PLL_in_use ) ||      
                               No lane in BH1 and BH2 is configured 
                               (BH1.No_PLL_in_use && (BH2.PLL1_is_same_rate || BH2.PLL0_is_diff_rate)));
                BH1_PLL_config_err       = ~(Use_BH1_PLL0 || Use_BH1_PLL1) ;
                BH1_PLL0_config_not_good = Use_BH1_PLL0 & BH2.PLL1_is_same_rate ;
            */
            bh_pll_pick[idx].use_pll0 = (bh_pll[idx][0].pll_div==port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_div!=port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_use==0 && 
                                            (bh_pll[2][0].pll_div==port_cfg_plldiv || bh_pll[2][1].pll_div!=port_cfg_plldiv));
            bh_pll_pick[idx].use_pll1 = (!bh_pll_pick[idx].use_pll0) && ((bh_pll[idx][1].pll_div==port_cfg_plldiv) ||
                                        (bh_pll[idx][1].pll_use==0 && bh_pll[idx][0].pll_div!=port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_use==0 && bh_pll[2][0].pll_use==0 && bh_pll[2][1].pll_use==0) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_use==0 && 
                                            (bh_pll[2][1].pll_div==port_cfg_plldiv || bh_pll[2][0].pll_div!=port_cfg_plldiv)));
            bh_pll_pick[idx].pll_cfg_err = !(bh_pll_pick[idx].use_pll0 || bh_pll_pick[idx].use_pll1);
            bh_pll_pick[idx].pll0_cfg_not_good = bh_pll_pick[idx].use_pll0 && (bh_pll[2][1].pll_div==port_cfg_plldiv);

        }
        break;
        case 0: {
            /****************************************** For any lane config in BH0 *********************************************

                Use_BH0_PLL0 = (BH0.PLL0_is_same_rate) ||  
                               i.e. use PLL0 if it is already being used and is the same rate 
                               (BH0.PLL0_is_not_busy && BH0.PLL1_is_diff_rate) ||
                               i.e. use PLL0 if PLL0 is available and PLL1 is being used at a different rate 
                               (BH0.No_PLL_in_use) ;
                Use_BH0_PLL1 = ~Use_BH0_PLL0 && (
                               (BH0.PLL1_is_same_rate) ||        
                                i.e. use PLL1 if it is already being used and is the same rate 
                               (BH0.PLL1_is_not_busy && BH0.PLL0_is_diff_rate)     ;
                               i.e. use PLL1 if PLL1 is available and PLL0 is being used at a different rate *
               
                BH0_PLL_config_err       = ~(Use_BH0_PLL0 || Use_BH0_PLL1) ;
            */
            bh_pll_pick[idx].use_pll0 = (bh_pll[idx][0].pll_div==port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_div!=port_cfg_plldiv) ||
                                        (bh_pll[idx][0].pll_use==0 && bh_pll[idx][1].pll_use==0);
            bh_pll_pick[idx].use_pll1 = (!bh_pll_pick[idx].use_pll0) &&
                                        ((bh_pll[idx][1].pll_div==port_cfg_plldiv) ||
                                        (bh_pll[idx][1].pll_use==0 && bh_pll[idx][0].pll_div!=port_cfg_plldiv));
            bh_pll_pick[idx].pll_cfg_err = !(bh_pll_pick[idx].use_pll0 || bh_pll_pick[idx].use_pll1);
            
        }
        break;
        }
        if(bh_pll_pick[idx].pll_cfg_err) {
            CAPI_LOG_ERROR("PLL config error at block %d \n", idx);
            return RR_ERROR_FEATURE_NOT_SUPPORTED;
        }
        CAPI_LOG_INFO("BH PLL block %d pickup: pll0 %d pll1 %d; not good %d -- %d\n", idx, bh_pll_pick[idx].use_pll0, bh_pll_pick[idx].use_pll1, bh_pll_pick[idx].pll0_cfg_not_good, bh_pll_pick[idx].pll1_cfg_not_good );
    }
    
    for(idx=0; idx<GET_BLOCK_NBR(bh_max_lane); idx++) {
        switch(bh_pll_map0[bh_blk_id][idx]){
        case 0:
        pm_cfg2_ptr->fields.pll_id_bh0 = bh_pll_pick[idx].use_pll1;
        break;
        case 1:
        pm_cfg2_ptr->fields.pll_id_bh1 = bh_pll_pick[idx].use_pll1;
        break;
        case 2:
        pm_cfg2_ptr->fields.pll_id_bh2 = bh_pll_pick[idx].use_pll1;
        break;
        case 3:
        pm_cfg2_ptr->fields.pll_id_bh3 = bh_pll_pick[idx].use_pll1;
        break;
        }
    }

    CAPI_LOG_INFO("plp_millenio_capi_pick_bh_pll: pll_div 0x%x, PLL select %d %d %d %d result %d\n", port_cfg_plldiv, pm_cfg2_ptr->fields.pll_id_bh0,
        pm_cfg2_ptr->fields.pll_id_bh1, pm_cfg2_ptr->fields.pll_id_bh2, pm_cfg2_ptr->fields.pll_id_bh3, return_result);
    
    return return_result;
}

return_result_t plp_millenio_client_set_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy;
    common_bh_lane_config9_reg_t config9 = {0};
    uint8_t lane_port_base_index=0xff;
    /* Iterate for all BH lanes in the lane mask for the port */
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        /* want to just enable/disable AN without updating configuration */
        if(an_config_ptr->an_only_endis){
            /* Only if this is the lane in this port then 
            locate the master lane and set the AN Enable/Disable */
            if ( (phy_info_ptr->lane_mask & (0x01 << lane_index)) ){
                uint16_t master_lane = 0;
                plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);
                ERR_HSIP(master_lane = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_AUTONEG_MASTER_LANE));
                /* If this is the master lane then apply AN enable/disable */
                if(master_lane){
                    CAPI_LOG_INFO("\n Serdes_lane_%d plp_millenio_client_set_an_config en/dis: \n", lane_index);
                    hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_AUTONEG_ENABLED, an_config_ptr->auto_neg_on);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 1<<lane_index, 0, MODE_CHG_CMD_SET_BLACKHAWK_MODE);
                    break;
                }
            }
        } else {
            /* Locate the master lane and set the complete AN config */
            if ( (phy_info_ptr->lane_mask & (0x01 << lane_index)) )
            {
                /* Get the port base index since master lane is relative to the begining of the port */
                if(lane_port_base_index == 0xff)
                    lane_port_base_index= lane_index;
                /* If this is the master lane */
                if((lane_port_base_index + an_config_ptr->an_master_lane) == lane_index ){ 
                    CAPI_LOG_INFO("\n Serdes_lane_%d plp_millenio_client_set_an_config: \n", lane_index);
                    plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);
                    /* update the AN related lane configuration */
                    config9.fields.an_req = an_config_ptr->an_req;
                    config9.fields.an_fec = an_config_ptr->an_fec;
                    config9.fields.an_opp_side_cdr_lock = an_config_ptr->an_opposite_side_cdrlock;
                    config9.fields.an_pause = an_config_ptr->pause;
                    hsip_wr_reg_(&fw_phy, COMMON_BH_LANE_CONFIG9_REG, config9.words);
                    hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_AUTONEG_ENABLED, an_config_ptr->auto_neg_on);
                    hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_AUTONEG_MASTER_LANE, 1);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 1<<lane_index, 0, MODE_CHG_CMD_SET_BLACKHAWK_MODE);
                    break;
                }
            }
        }
    }
    return (return_result);
}

/* Initialize the AN GP rgs on the BH side */
return_result_t plp_millenio_client_init_an_config(capi_phy_info_t* phy_info_ptr, uint16_t bh_lane_mask)
{
    uint8_t lane_index;
    uint16_t        max_lanes;
    phy_info_t      fw_phy;
    phy_info_t      client_phy;

    /* Create a phy info object to initialize BH side AN config  */
    memcpy(&client_phy, phy_info_ptr, sizeof(phy_info_t));
    client_phy.core_ip = CORE_IP_CLIENT;
    client_phy.lane_mask = bh_lane_mask;
    max_lanes = MAX_LANES(&client_phy);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        /* If this lane is in the port */
        if ((client_phy.lane_mask & (0x01 << lane_index))) {
            plp_millenio_capi_util_get_client_phy_info(&client_phy, &fw_phy, lane_index);
            hsip_wr_reg_(&fw_phy, COMMON_BH_LANE_CONFIG9_REG, 0);
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_AUTONEG_ENABLED, 0);
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_AUTONEG_MASTER_LANE, 0);
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG_REG, BH_LINK_TRAINING, 0);
            /*hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_LINKTRN_RESTART_TIMOUT_EN, 0);*/
            hsip_wr_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_LNK_TRN_LW_CDR_FIRST, 0);
        }
    }
    return RR_SUCCESS;
}

return_result_t plp_millenio_client_get_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_SUCCESS;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    common_bh_lane_config9_reg_t config9 = {0};
    phy_info_t      fw_phy;
    uint16_t master_lane=0;
    uint8_t master_lane_index=0xff;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        /* If this lane is in the port */
        if ((phy_info_ptr->lane_mask & (0x01 << lane_index))) {
            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);
            ERR_HSIP(master_lane = hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_AUTONEG_MASTER_LANE));
            /* Is it the first lane in the port */
            if(master_lane_index == 0xff){
                master_lane_index = 0;
            } else {
                master_lane_index++;
            }
            /* Check if this is  the master lane  */
            if(master_lane){
                /* This is the master so read the abilities and pass it on */
                an_config_ptr->an_master_lane = master_lane_index;
                ERR_HSIP(an_config_ptr->auto_neg_on = (uint16_t)hsip_rd_field_(&fw_phy, COMMON_BH_LANE_CONFIG1_REG, BH_AUTONEG_ENABLED));
            
                ERR_HSIP(config9.words = (uint16_t)hsip_rd_reg_(&fw_phy, COMMON_BH_LANE_CONFIG9_REG));
                an_config_ptr->an_req =  (capi_lw_an_req_t)(config9.fields.an_req);
                an_config_ptr->an_fec =  (uint8_t)(config9.fields.an_fec);
                an_config_ptr->pause =  (capi_an73_pause_t)(config9.fields.an_pause);  
                return_result = RR_SUCCESS;
                break;
            }
        }
    }
    return (return_result);
}

static err_code_t _plp_millenio_client_configure_pll(srds_access_t* sa__, uint32_t pll_div_ratio, uint8_t refclk_freq_select,
    uint32_t vco_freq)
{
    enum blackhawk_millenio_pll_refclk_enum plp_millenio_refclk;
    uint16_t heartbeat_value;

    /* map plp_millenio_refclk select index to Blackhawk ref clock frequency value */
    switch (refclk_freq_select) {
    case CAPI_REF_CLK_FRQ_156_25_MHZ_ETHERNET:
        plp_millenio_refclk = BLACKHAWK_MILLENIO_PLL_REFCLK_156P25MHZ;
        heartbeat_value = 625;
        break;
    case CAPI_REF_CLK_FRQ_312_5_MHZ_ETHERNET:
        plp_millenio_refclk = BLACKHAWK_MILLENIO_PLL_REFCLK_312P5MHZ;
        heartbeat_value = 625;
        break;
    case CAPI_REF_CLK_FRQ_155_52_MHZ_WAN:
        plp_millenio_refclk = BLACKHAWK_MILLENIO_PLL_REFCLK_155P52MHZ;
        heartbeat_value = 622;
        break;
    case CAPI_REF_CLK_FRQ_311_04_MHZ_WAN:
        plp_millenio_refclk = BLACKHAWK_MILLENIO_PLL_REFCLK_311p04;
        heartbeat_value = 1244;
        break;
    case CAPI_REF_CLK_FRQ_106_25_MHZ_FIBER:
        plp_millenio_refclk = BLACKHAWK_MILLENIO_PLL_REFCLK_106P25MHZ;
        heartbeat_value = 425;
        break;
    case CAPI_REF_CLK_FRQ_212_5_MHZ_FIBER:
        plp_millenio_refclk = BLACKHAWK_MILLENIO_PLL_REFCLK_212P5MHZ;
        heartbeat_value = 425;
        break;
    case CAPI_REF_CLK_FRQ_425_MHZ_FIBER:
        plp_millenio_refclk = BLACKHAWK_MILLENIO_PLL_REFCLK_425MHZ;
        heartbeat_value = 425;
        break;
    case CAPI_REF_CLK_FRQ_167_41_MHZ_OTU4_4:
        plp_millenio_refclk = BLACKHAWK_MILLENIO_PLL_REFCLK_167P4107143MHZ;
        heartbeat_value = 670;
        break;
    default:
        plp_millenio_refclk = BLACKHAWK_MILLENIO_PLL_REFCLK_UNKNOWN;
        heartbeat_value = 100;
        break;
    }

    /* Set heartbeat timer count in comclk cycles to create 1us heartbeat_1us period.
     * It should be programmed to the nearest increment of 0.25Mhz value of the comclk frequency in Mhz.
     */
    CAPI_CLIENT_EFUN(wrc_heartbeat_count_1us(heartbeat_value));

    return plp_millenio_blackhawk_millenio_INTERNAL_configure_pll(sa__, plp_millenio_refclk, (enum blackhawk_millenio_pll_div_enum)pll_div_ratio, vco_freq, BLACKHAWK_MILLENIO_PLL_OPTION_NONE);
}

return_result_t plp_millenio_client_configure_pll(capi_phy_info_t* phy_info_ptr, const bh_pll_config_t *pll_config_ptr)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t capi_phy;
    srds_access_t capi_client_sa;
    srds_access_t* sa__;
    err_code_t __err = ERR_CODE_NONE;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
                memcpy(&capi_phy, phy_info_ptr, sizeof(phy_info_t));
                capi_client_sa = plp_millenio_capi_util_get_client_access_address(&capi_phy, lane_index);
                capi_client_sa.pll_id = pll_config_ptr->pll_id;
                capi_client_sa.bbaddr = plp_millenio_pll_bbaddr[pll_config_ptr->pll_id];

                sa__ = &capi_client_sa;
                if (!rdc_pll_lock()) {
                   /* Hold BH core in reset before configuring PLL */
                   CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_core_dp_reset(&capi_client_sa, 1));
                   CAPI_CLIENT_EFUN(_plp_millenio_client_configure_pll(&capi_client_sa, pll_config_ptr->div_ratio, pll_config_ptr->ref_clk_freq, pll_config_ptr->vco_freq));
                }
                /* only program one PLL */
                return RR_SUCCESS;
            }
        }
    }
    return RR_ERROR_WRONG_INPUT_VALUE;
}

