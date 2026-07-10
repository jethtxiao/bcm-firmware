/**
 *
 * @file    capi_lw_internal.c
 * @author  Firmware Team
 * @date    03/01/2018
 * @version 0.2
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
#include "millenio_memory_map.h"
#include "utils/hr_time.h"
#include "indirectmdio.h"
#include "capi.h"
#include "regs_common.h"
#include "utils/logger.h"
#include "chal_wrapper.h"
#include "capi_cw_portmap.h"
#include "capi_port_mode.h"
#include "capi_cmd_intf.h"
#include "capi_lw_internal.h"
#include "capi_lw.h"
#include "capi_log.h"
#include "common_util.h"
    
extern return_result_t plp_millenio_lw_get_port_entry(capi_phy_info_t *capi_phy_info_ptr, uint8_t lane_mask, capi_port_entry_t* capi_get_port_entry);
/**
 * @brief      plp_millenio_lw_internal_set_lt_disable_timer(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to config the LT disable timer setting. 0 -- default enable LT timer; 1 -- disable LT timer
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
return_result_t plp_millenio_lw_internal_set_lt_disable_timer(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                CAPI_DEBUG_PRINTF("\n plp_millenio_lw_internal_set_lt_disable_timer -- lane_config_ptr->lt_disable_timer: %d,  \n ", lane_config_ptr->lt_disable_timer);
                if(lane_config_ptr->lt_disable_timer>1)
                    return RR_ERROR_WRONG_INPUT_VALUE;
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_DISABLE_TIMER, lane_config_ptr->lt_disable_timer);
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
            }
        }
    }

    return (return_result);
}


/**
 * @brief      plp_millenio_lw_internal_get_lt_disable_timer(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to get the LT disable timer setting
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
return_result_t plp_millenio_lw_internal_get_lt_disable_timer(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                ERR_HSIP(lane_config_ptr->lt_disable_timer = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_DISABLE_TIMER));

                return_result = RR_SUCCESS;
            }
            break;
        }
    }

    return (return_result);
}

/**
 * @brief      plp_millenio_lw_internal_set_lt_disable_timer(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to config the LT (LT first case) PPM converge step by step. 0 -- default disable this feature; 1 -- enable this feature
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
return_result_t plp_millenio_lw_internal_set_lt_ppm_step_converge(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                CAPI_DEBUG_PRINTF("\n lw_internal_set_lt_1st_ppm_step_converge -- lane_config_ptr->lt_1st_ppm_step_converge: %d,  \n ", lane_config_ptr->lt_1st_ppm_step_converge);
                if(lane_config_ptr->lt_1st_ppm_step_converge>1)
                    return RR_ERROR_WRONG_INPUT_VALUE;
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_LNKTRN_PPM_CONVERGE, lane_config_ptr->lt_1st_ppm_step_converge);
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
            }
        }
    }

    return (return_result);
}


/**
 * @brief      plp_millenio_lw_internal_get_lt_ppm_step_converge(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to get the status of the LT (LT first case) PPM converge step by step.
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
return_result_t plp_millenio_lw_internal_get_lt_ppm_step_converge(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                ERR_HSIP(lane_config_ptr->lt_1st_ppm_step_converge = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_LNKTRN_PPM_CONVERGE));

                return_result = RR_SUCCESS;
            }
            break;
        }
    }

    return (return_result);
}




/**
 * @brief      plp_millenio_lw_internal_set_lt_ppm_compare(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to config to enable LW TX PPM conveger compare between BH CDR PPM and LW JF PPM.
 *                      0 -- default disable this feature; 1 -- enable this feature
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
return_result_t plp_millenio_lw_internal_set_lt_ppm_compare(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                CAPI_DEBUG_PRINTF("\n plp_millenio_lw_internal_set_lt_ppm_compare -- lane_config_ptr->tx_ppm_converge_en: %d,  \n ", lane_config_ptr->tx_ppm_converge_en);
                if(lane_config_ptr->tx_ppm_converge_en>1)
                    return RR_ERROR_WRONG_INPUT_VALUE;
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_TXPI_PPM, lane_config_ptr->tx_ppm_converge_en);
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
            }
        }
    }

    return (return_result);
}


/**
 * @brief      plp_millenio_lw_internal_get_lt_ppm_compare(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to get the status of "LW TX PPM conveger compare between BH CDR PPM and LW JF PPM"..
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
return_result_t plp_millenio_lw_internal_get_lt_ppm_compare(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                ERR_HSIP(lane_config_ptr->tx_ppm_converge_en = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_TXPI_PPM));

                return_result = RR_SUCCESS;
            }
            break;
        }
    }

    return (return_result);
}




/**
 * @brief      plp_millenio_lw_internal_set_disable_lt_bh_txfir_lmt(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to config to disable LW LT BH TXFIR LMT. 
 *             if this feature is enabled, then NRZ LT will don't use IEEE standard setting;
 *                      0 -- default disable this feature; 1 -- enable this feature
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
return_result_t plp_millenio_lw_internal_set_disable_lt_bh_txfir_lmt(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                CAPI_DEBUG_PRINTF("\n plp_millenio_lw_internal_set_disable_lt_bh_txfir_lmt -- lane_config_ptr->disable_lt_bh_txfir_lmt: %d,  \n ", lane_config_ptr->disable_lt_bh_txfir_lmt);
                if(lane_config_ptr->disable_lt_bh_txfir_lmt>1)
                    return RR_ERROR_WRONG_INPUT_VALUE;
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_DISABLE_LNKTRN_BH_TXFIR_LMT, lane_config_ptr->disable_lt_bh_txfir_lmt);
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
            }
        }
    }

    return (return_result);
}


/**
 * @brief      plp_millenio_lw_internal_get_disable_lt_bh_txfir_lmt(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to get the status of "disable LW LT BH TXFIR LMT".
 *             if this feature is enabled, then NRZ LT will don't use IEEE standard setting;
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
return_result_t plp_millenio_lw_internal_get_disable_lt_bh_txfir_lmt(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                ERR_HSIP(lane_config_ptr->disable_lt_bh_txfir_lmt = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_DISABLE_LNKTRN_BH_TXFIR_LMT));

                return_result = RR_SUCCESS;
            }
            break;
        }
    }

    return (return_result);
}




/**
 * @brief      plp_millenio_lw_internal_set_disable_lt_rx_tx_sync(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to config to disable LW LT RX & TX FSM sync-up. 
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
return_result_t plp_millenio_lw_internal_set_disable_lt_rx_tx_sync(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                CAPI_DEBUG_PRINTF("\n plp_millenio_lw_internal_set_disable_lt_rx_tx_sync -- disable_lt_rxflt_restart_tx: %d disable_lt_rxlos_restart_tx %d  \n ", lane_config_ptr->disable_lt_rxflt_restart_tx, lane_config_ptr->disable_lt_rxlos_restart_tx);
                if(lane_config_ptr->disable_lt_rxflt_restart_tx>1 || lane_config_ptr->disable_lt_rxlos_restart_tx>1)
                    return RR_ERROR_WRONG_INPUT_VALUE;
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_LT_DIS_RXFLT_RESTART_TX, lane_config_ptr->disable_lt_rxflt_restart_tx);
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_LT_DIS_RXLOS_RESTART_TX, lane_config_ptr->disable_lt_rxlos_restart_tx);
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
            }
        }
    }

    return (return_result);
}


/**
 * @brief      plp_millenio_lw_internal_get_disable_lt_rx_tx_sync(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to get the status of "disable LW LT RX & TX FSM sync-up".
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
return_result_t plp_millenio_lw_internal_get_disable_lt_rx_tx_sync(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                ERR_HSIP(lane_config_ptr->disable_lt_rxflt_restart_tx = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_LT_DIS_RXFLT_RESTART_TX));
                ERR_HSIP(lane_config_ptr->disable_lt_rxlos_restart_tx = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_LT_DIS_RXLOS_RESTART_TX));

                return_result = RR_SUCCESS;
            }
            break;
        }
    }

    return (return_result);
}




/**
 * @brief      plp_millenio_lw_internal_set_txpi_ppm_override(capi_phy_info_t* phy_info_ptr, lane_txpi_override_t txpi_ovrd)
 * @details    This API is used to config to LW PPM offset value to the txPI integ override
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  lane_txpi_override_s: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_set_txpi_ppm_override(capi_phy_info_t* phy_info_ptr, lane_txpi_override_t txpi_ovrd)
{
    uint8_t lane_index;
    capi_phy_info_t lw_phy,octal_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    int16_t ovrd_val;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &octal_phy, lane_index);
                octal_phy.base_addr = OCTAL_TOP_REGS + 4*lane_index;
                ovrd_val = (int16_t)(txpi_ovrd.ppm * 10.485);
     
                /*program PPM offset value to the txPI integ override*/
                if (txpi_ovrd.txpi_override_en) {
                    hsip_wr_field_(&lw_phy, TX_PI_PAM_TX_PI_CONTROL_1, TX_PI_FREQ_OVERRIDE_VAL, ovrd_val & 0xFFFE);
                }
                hsip_wr_field_(&lw_phy, TX_PI_PAM_TX_PI_CONTROL_0, TX_PI_FREQ_OVERRIDE_EN, txpi_ovrd.txpi_override_en);
                /*turn on LW TXPI bit*/
                if (txpi_ovrd.txpi_override_en) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGC_REG, CFG_TXPI_EN_OVERRIDE_VAL, 1);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGC_REG, CFG_TXPI_EN_OVERRIDE, 1);

                    hsip_wr_field_(&lw_phy, TX_PI_PAM_TX_PI_CONTROL_0, TX_PI_EN, 1);
                }else {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGC_REG, CFG_TXPI_EN_OVERRIDE, 0);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGC_REG, CFG_TXPI_EN_OVERRIDE_VAL, 0);
                    hsip_wr_field_(&lw_phy, TX_PI_PAM_TX_PI_CONTROL_0, TX_PI_EN, 0);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_RESTART_TXPI, 1);
                    plp_millenio_delay_ms(1000);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_RESTART_TXPI, 0);
                }
                
                hsip_wr_field_(&lw_phy, TX_FED_PAM_TXFIR_MISC_CONTROL0, SDK_TX_DISABLE, 1);
                plp_millenio_delay_ms(100);
                hsip_wr_field_(&lw_phy, TX_FED_PAM_TXFIR_MISC_CONTROL0, SDK_TX_DISABLE, 0);
            } else {
                return RR_ERROR_FEATURE_NOT_SUPPORTED;
            }
        }
    }

    return (RR_SUCCESS);
}



/**
 * @brief    plp_millenio_lw_send_ignore_fault_cmd(capi_phy_info_t* phy_info_ptr, uint8_t enable)
 * @details  This API is used to set the LW fault ignore 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * 
 * @return     returns the result of the called methode/function, RR_SUCCESS
 */
return_result_t plp_millenio_lw_send_ignore_fault_cmd(capi_phy_info_t* phy_info_ptr, uint8_t enable)
{
    return_result_t return_result;
    if(enable)
        return_result = plp_millenio_lw_send_cmd_to_fw(phy_info_ptr, MODE_CHG_CMD_ENABLE_LW_IGNORE_FAULT);
    else
        return_result = plp_millenio_lw_send_cmd_to_fw(phy_info_ptr, MODE_CHG_CMD_DISABLE_LW_IGNORE_FAULT);

    return (return_result);
}


/**
 * @brief      plp_millenio_lw_internal_set_rx_info(capi_phy_info_t* phy_info_ptr, lw_lane_rx_config_t* lane_rx_config_ptr)
 * @details    This API is used to config to LW RX parameters:  <BR>
 *             eq_tap_sel: eq tap type selection.  <BR>
 *                       0 No Override  (default) 1 24 taps 2 15 taps 3 9 taps  <BR>
 *             symbol swap: swap MSB and LSB within a symbol.  <BR>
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
return_result_t plp_millenio_lw_internal_set_rx_info(capi_phy_info_t* phy_info_ptr, lw_lane_rx_config_t* lane_rx_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                CAPI_DEBUG_PRINTF("\n plp_millenio_lw_internal_set_rx_info  \n ");
                /*Parameter checkup*/
                if(lane_rx_config_ptr->eq_tap_sel.enable && (lane_rx_config_ptr->eq_tap_sel.value>3 || lane_rx_config_ptr->eq_tap_sel.value<0)) {
                    CAPI_LOG_ERROR("LW wrong RX eq_tap_sel %d --%d  \n ", lane_rx_config_ptr->eq_tap_sel.enable, lane_rx_config_ptr->eq_tap_sel.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*rx_symbol_swap*/
                if(lane_rx_config_ptr->rx_symbol_swap.enable && (lane_rx_config_ptr->rx_symbol_swap.value>1 || lane_rx_config_ptr->rx_symbol_swap.value<0)) {
                    CAPI_LOG_ERROR("LW wrong RX rx_symbol_swap %d --%d  \n ", lane_rx_config_ptr->rx_symbol_swap.enable, lane_rx_config_ptr->rx_symbol_swap.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*snr_threshold*/
                if(lane_rx_config_ptr->snr_threshold.enable && (lane_rx_config_ptr->snr_threshold.value>7 || lane_rx_config_ptr->snr_threshold.value<0)) {
                    CAPI_LOG_ERROR("LW wrong RX snr_threshold %d --%d  \n ", lane_rx_config_ptr->snr_threshold.enable, lane_rx_config_ptr->snr_threshold.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*phbias_tune_max*/
                if(lane_rx_config_ptr->phbias_tune_max.enable && (lane_rx_config_ptr->phbias_tune_max.value>15 || lane_rx_config_ptr->phbias_tune_max.value<-16)) {
                    CAPI_LOG_ERROR("LW wrong RX phbias_tune_max %d --%d  \n ", lane_rx_config_ptr->phbias_tune_max.enable, lane_rx_config_ptr->phbias_tune_max.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*phbias_tune_min*/
                if(lane_rx_config_ptr->phbias_tune_min.enable && (lane_rx_config_ptr->phbias_tune_min.value>15 || lane_rx_config_ptr->phbias_tune_min.value<-16)) {
                    CAPI_LOG_ERROR("LW wrong RX phbias_tune_min %d --%d  \n ", lane_rx_config_ptr->phbias_tune_min.enable, lane_rx_config_ptr->phbias_tune_min.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*disable_static_auto_ph_tune*/
                if(lane_rx_config_ptr->disable_static_auto_ph_tune.enable && (lane_rx_config_ptr->disable_static_auto_ph_tune.value>1 || lane_rx_config_ptr->disable_static_auto_ph_tune.value<0)) {
                    CAPI_LOG_ERROR("LW wrong RX disable_static_auto_ph_tune %d --%d  \n ", lane_rx_config_ptr->disable_static_auto_ph_tune.enable, lane_rx_config_ptr->disable_static_auto_ph_tune.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*disable_dynamic_auto_ph_tune*/
                if(lane_rx_config_ptr->disable_dynamic_auto_ph_tune.enable && (lane_rx_config_ptr->disable_dynamic_auto_ph_tune.value>1 || lane_rx_config_ptr->disable_dynamic_auto_ph_tune.value<0)) {
                    CAPI_LOG_ERROR("LW wrong RX disable_dynamic_auto_ph_tune %d --%d  \n ", lane_rx_config_ptr->disable_dynamic_auto_ph_tune.enable, lane_rx_config_ptr->disable_dynamic_auto_ph_tune.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if(lane_rx_config_ptr->disable_static_auto_ph_tune.enable && lane_rx_config_ptr->disable_dynamic_auto_ph_tune.enable &&
                      (lane_rx_config_ptr->disable_static_auto_ph_tune.value==1 && lane_rx_config_ptr->disable_dynamic_auto_ph_tune.value==0)) {
                    CAPI_LOG_ERROR("LW wrong disable_static_auto_ph_tune %d disable_dynamic_auto_ph_tune %d  \n ", lane_rx_config_ptr->disable_static_auto_ph_tune.value, lane_rx_config_ptr->disable_dynamic_auto_ph_tune.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*dynamic_auto_ph_tune_type*/
                if(lane_rx_config_ptr->dynamic_auto_ph_tune_type.enable && (lane_rx_config_ptr->dynamic_auto_ph_tune_type.value>1 || lane_rx_config_ptr->dynamic_auto_ph_tune_type.value<0)) {
                    CAPI_LOG_ERROR("LW wrong RX dynamic_auto_ph_tune_type %d --%d  \n ", lane_rx_config_ptr->dynamic_auto_ph_tune_type.enable, lane_rx_config_ptr->dynamic_auto_ph_tune_type.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*dynamic_auto_ph_tune_shift*/
                if(lane_rx_config_ptr->dynamic_auto_ph_tune_shift.enable && (lane_rx_config_ptr->dynamic_auto_ph_tune_shift.value>7 || lane_rx_config_ptr->dynamic_auto_ph_tune_shift.value<0)) {
                    CAPI_LOG_ERROR("LW wrong RX dynamic_auto_ph_tune_shift %d --%d  \n ", lane_rx_config_ptr->dynamic_auto_ph_tune_shift.enable, lane_rx_config_ptr->dynamic_auto_ph_tune_shift.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*dpam_cu_adcclip_en*/
                if(lane_rx_config_ptr->dpam_cu_adcclip_en.enable && (lane_rx_config_ptr->dpam_cu_adcclip_en.value>1 || lane_rx_config_ptr->dpam_cu_adcclip_en.value<0)) {
                    CAPI_LOG_ERROR("LW wrong RX dpam_cu_adcclip_en %d --%d  \n ", lane_rx_config_ptr->dpam_cu_adcclip_en.enable, lane_rx_config_ptr->dpam_cu_adcclip_en.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*dpam_cu_adcclip_th*/
                if(lane_rx_config_ptr->dpam_cu_adcclip_th.enable && (lane_rx_config_ptr->dpam_cu_adcclip_th.value>3 || lane_rx_config_ptr->dpam_cu_adcclip_th.value<0)) {
                    CAPI_LOG_ERROR("LW wrong RX dpam_cu_adcclip_th %d --%d  \n ", lane_rx_config_ptr->dpam_cu_adcclip_th.enable, lane_rx_config_ptr->dpam_cu_adcclip_th.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*cfg_nrzc_dcoffset_skew_ctrl*/
                if(lane_rx_config_ptr->cfg_nrzc_dcoffset_skew_ctrl.enable && (lane_rx_config_ptr->cfg_nrzc_dcoffset_skew_ctrl.value>3 || lane_rx_config_ptr->cfg_nrzc_dcoffset_skew_ctrl.value<0)) {
                    CAPI_LOG_ERROR("LW wrong RX cfg_nrzc_dcoffset_skew_ctrl %d --%d  \n ", lane_rx_config_ptr->cfg_nrzc_dcoffset_skew_ctrl.enable, lane_rx_config_ptr->cfg_nrzc_dcoffset_skew_ctrl.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }

                /*eq_tap_sel*/
                if(lane_rx_config_ptr->eq_tap_sel.enable)
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG4_REG, LW_EQ_TAP_SEL, lane_rx_config_ptr->eq_tap_sel.value);
                /*rx_symbol_swap*/
                if(lane_rx_config_ptr->rx_symbol_swap.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_RX_SYMBOL_SWAP, lane_rx_config_ptr->rx_symbol_swap.value);
                /*snr_threshold*/
                if(lane_rx_config_ptr->snr_threshold.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_SNR_LVL, lane_rx_config_ptr->snr_threshold.value);
                /*mtap_coefficient*/
                if(lane_rx_config_ptr->mtap_coefficient.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG6_REG, LW_MTAP_COEF, (lane_rx_config_ptr->mtap_coefficient.value&0xFF));
                /*pp_mtap_coefficient*/
                if(lane_rx_config_ptr->pp_mtap_coefficient.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG6_REG, LW_PP_MTAP_COEF, (lane_rx_config_ptr->pp_mtap_coefficient.value&0xFF));
                /*phbias_tune_max*/
                if(lane_rx_config_ptr->phbias_tune_max.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, LW_PHBIAS_MAX, (lane_rx_config_ptr->phbias_tune_max.value&0xFF));
                /*phbias_tune_min*/
                if(lane_rx_config_ptr->phbias_tune_min.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, LW_PHBIAS_MIN, (lane_rx_config_ptr->phbias_tune_min.value&0xFF));
                /*disable_static_auto_ph_tune*/
                if(lane_rx_config_ptr->disable_static_auto_ph_tune.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, LW_DISABLE_S_PHBIAS, (lane_rx_config_ptr->disable_static_auto_ph_tune.value&0xFF));
                /*disable_dynamic_auto_ph_tune*/
                if(lane_rx_config_ptr->disable_dynamic_auto_ph_tune.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, LW_DISABLE_D_PHBIAS, (lane_rx_config_ptr->disable_dynamic_auto_ph_tune.value&0xFF));
                /*dynamic_auto_ph_tune_type*/
                if(lane_rx_config_ptr->dynamic_auto_ph_tune_type.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, LW_D_PHBIAS_TYPE, (lane_rx_config_ptr->dynamic_auto_ph_tune_type.value&0xFF));
                /*dynamic_auto_ph_tune_shift*/
                if(lane_rx_config_ptr->dynamic_auto_ph_tune_shift.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, LW_DBIAS_TH_SHIFT, (lane_rx_config_ptr->dynamic_auto_ph_tune_shift.value&0xFF));
                /*dpam_cu_adcclip_en*/
                if(lane_rx_config_ptr->dpam_cu_adcclip_en.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG13_REG, CFG_DPAM_AP_ADCCLIP_EN, (lane_rx_config_ptr->dpam_cu_adcclip_en.value&0x1));
                /*dpam_cu_adcclip_th*/
                if(lane_rx_config_ptr->dpam_cu_adcclip_th.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG13_REG, CFG_DPAM_AP_ADCCLIP_TH, (lane_rx_config_ptr->dpam_cu_adcclip_th.value&0x3));
                /*cfg_nrzc_dcoffset_skew_ctrl*/
                if(lane_rx_config_ptr->cfg_nrzc_dcoffset_skew_ctrl.enable)
                      hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG13_REG, CFG_NRZC_DCOFF_SKEW_CTRL, (lane_rx_config_ptr->cfg_nrzc_dcoffset_skew_ctrl.value&0x3));

                if(lane_rx_config_ptr->eq_tap_sel.enable || lane_rx_config_ptr->rx_symbol_swap.enable || lane_rx_config_ptr->snr_threshold.enable ||
                    lane_rx_config_ptr->mtap_coefficient.enable || lane_rx_config_ptr->pp_mtap_coefficient.enable ||
                    lane_rx_config_ptr->phbias_tune_max.enable || lane_rx_config_ptr->phbias_tune_min.enable ||
                    lane_rx_config_ptr->disable_static_auto_ph_tune.enable || lane_rx_config_ptr->disable_dynamic_auto_ph_tune.enable||
                    lane_rx_config_ptr->dynamic_auto_ph_tune_type.enable || lane_rx_config_ptr->dynamic_auto_ph_tune_shift.enable ||
                    lane_rx_config_ptr->dpam_cu_adcclip_en.enable || lane_rx_config_ptr->dpam_cu_adcclip_th.enable || lane_rx_config_ptr->cfg_nrzc_dcoffset_skew_ctrl.enable)
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
            }
        }
    }

    return (return_result);
}


/**
 * @brief      plp_millenio_lw_internal_get_rx_info(capi_phy_info_t* phy_info_ptr, lw_lane_rx_config_t* lane_rx_config_ptr)
 * @details    This API is used to get  LW RX parameters:  <BR>
 *             eq_tap_sel: eq tap type selection.  <BR>
 *                  0 No Override  (default) 1 24 taps 2 15 taps 3 9 taps
 *             symbol swap: swap MSB and LSB within a symbol.  <BR>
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
return_result_t plp_millenio_lw_internal_get_rx_info(capi_phy_info_t* phy_info_ptr, lw_lane_rx_config_t* lane_rx_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    common_lw_cfg_st_dump_2_t lw_cfg_dump_2;
    common_lw_cfg_st_dump_5_t lw_cfg_dump_5;
    common_lw_cfg_st_dump_4_t lw_cfg_dump_4;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                memset((void*)lane_rx_config_ptr, 0, sizeof(lw_lane_rx_config_t));
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                /*Dump FW config profile*/ 
                ERR_HSIP(lw_cfg_dump_2.words = (uint16_t)hsip_rd_reg_(&lw_phy, COMMON_LW_CFG_ST_DUMP_2));
                ERR_HSIP(lw_cfg_dump_5.words = (uint16_t)hsip_rd_reg_(&lw_phy, COMMON_LW_CFG_ST_DUMP_5));
                ERR_HSIP(lw_cfg_dump_4.words = (uint16_t)hsip_rd_reg_(&lw_phy, COMMON_LW_CFG_ST_DUMP_4));

                /*EQ TAP select*/
                lane_rx_config_ptr->eq_tap_sel.valid = 1;
                lane_rx_config_ptr->eq_tap_sel.value = lw_cfg_dump_4.fields.eq_tap_sel;
                /*rx_symbol_swap*/
                lane_rx_config_ptr->rx_symbol_swap.valid = 1;
                lane_rx_config_ptr->rx_symbol_swap.value = lw_cfg_dump_4.fields.rx_symbol_swap;
                /*snr_threshold*/
                lane_rx_config_ptr->snr_threshold.valid = 1;
                lane_rx_config_ptr->snr_threshold.value = lw_cfg_dump_4.fields.snr_threshold;

                /*mtap_coefficient*/
                lane_rx_config_ptr->mtap_coefficient.valid = 1;
                lane_rx_config_ptr->mtap_coefficient.value = plp_millenio_capi_ml_signext(lw_cfg_dump_5.fields.mtap_coefficient, msbmask(7));
                /*pp_mtap_coefficient*/
                lane_rx_config_ptr->pp_mtap_coefficient.valid = 1;
                lane_rx_config_ptr->pp_mtap_coefficient.value = plp_millenio_capi_ml_signext(lw_cfg_dump_5.fields.pp_mtap_coefficient, msbmask(7));

                /*phbias_tune_max*/
                lane_rx_config_ptr->phbias_tune_max.valid = 1;
                lane_rx_config_ptr->phbias_tune_max.value = plp_millenio_capi_ml_signext(lw_cfg_dump_2.fields.phbias_max, msbmask(4));
                /*phbias_tune_min*/
                lane_rx_config_ptr->phbias_tune_min.valid = 1;
                lane_rx_config_ptr->phbias_tune_min.value =plp_millenio_capi_ml_signext(lw_cfg_dump_2.fields.phbias_min, msbmask(4));

                /*disable_static_auto_ph_tune*/
                lane_rx_config_ptr->disable_static_auto_ph_tune.valid = 1;
                lane_rx_config_ptr->disable_static_auto_ph_tune.value = lw_cfg_dump_2.fields.phbias_tune_static_dis;
                /*disable_dynamic_auto_ph_tune*/
                lane_rx_config_ptr->disable_dynamic_auto_ph_tune.valid = 1;
                lane_rx_config_ptr->disable_dynamic_auto_ph_tune.value = lw_cfg_dump_2.fields.phbias_tune_dync_dis;
                /*dynamic_auto_ph_tune_type*/
                lane_rx_config_ptr->dynamic_auto_ph_tune_type.valid = 1;
                lane_rx_config_ptr->dynamic_auto_ph_tune_type.value = lw_cfg_dump_2.fields.phbias_dync_type;
                /*dynamic_auto_ph_tune_shift*/
                lane_rx_config_ptr->dynamic_auto_ph_tune_shift.valid = 1;
                lane_rx_config_ptr->dynamic_auto_ph_tune_shift.value = lw_cfg_dump_2.fields.phbias_dync_tune_shift;
                /*dpam_cu_adcclip_en*/
                lane_rx_config_ptr->dpam_cu_adcclip_en.valid = 1;
                lane_rx_config_ptr->dpam_cu_adcclip_en.value = lw_cfg_dump_4.fields.dpam_cu_adcclip_en;
                /*dpam_cu_adcclip_th*/
                lane_rx_config_ptr->dpam_cu_adcclip_th.valid = 1;
                lane_rx_config_ptr->dpam_cu_adcclip_th.value = lw_cfg_dump_4.fields.dpam_cu_adcclip_th;
                /*cfg_nrzc_dcoffset_skew_ctrl*/
                lane_rx_config_ptr->cfg_nrzc_dcoffset_skew_ctrl.valid = 1;
                ERR_HSIP(lane_rx_config_ptr->cfg_nrzc_dcoffset_skew_ctrl.value = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG13_REG, CFG_NRZC_DCOFF_SKEW_CTRL));
                return_result = RR_SUCCESS;
            }
            break;
        }
    }

    return (return_result);
}



/**
 * @brief      plp_millenio_lw_internal_set_tx_info(capi_phy_info_t* phy_info_ptr, lw_lane_tx_config_t* lane_tx_config_ptr)
 * @details    This API is used to config to LW TX parameters:  <BR>
 *             symbol swap: swap MSB and LSB within a symbol.  <BR>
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
return_result_t plp_millenio_lw_internal_set_tx_info(capi_phy_info_t* phy_info_ptr, lw_lane_tx_config_t* lane_tx_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy, octal_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);


    plp_millenio_util_memcpy((void*)&octal_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    octal_phy.base_addr = OCTAL_TOP_REGS;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                CAPI_DEBUG_PRINTF("\n plp_millenio_lw_internal_set_tx_info \n ");
                if(lane_tx_config_ptr->tx_symbol_swap.enable && (lane_tx_config_ptr->tx_symbol_swap.value>1 || lane_tx_config_ptr->tx_symbol_swap.value<0)){
                    CAPI_LOG_ERROR("\n tx_symbol_swap %d --%d  \n ", lane_tx_config_ptr->tx_symbol_swap.enable, lane_tx_config_ptr->tx_symbol_swap.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if(lane_tx_config_ptr->tx_prbs_or_squelch.enable && (lane_tx_config_ptr->tx_prbs_or_squelch.value>1 || lane_tx_config_ptr->tx_prbs_or_squelch.value<0)){
                    CAPI_LOG_ERROR("\n tx_prbs_or_squelch  %d --%d  \n ", lane_tx_config_ptr->tx_prbs_or_squelch.enable, lane_tx_config_ptr->tx_prbs_or_squelch.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if(lane_tx_config_ptr->tx_datapath_sel.enable && (lane_tx_config_ptr->tx_datapath_sel.value>2 || lane_tx_config_ptr->tx_datapath_sel.value<0)){
                    CAPI_LOG_ERROR("\n tx_datapath_sel  %d --%d  \n ", lane_tx_config_ptr->tx_datapath_sel.enable, lane_tx_config_ptr->tx_datapath_sel.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if(lane_tx_config_ptr->tx_datapath_prbs.enable && (lane_tx_config_ptr->tx_datapath_prbs.value>7 || lane_tx_config_ptr->tx_datapath_prbs.value<0)){
                    CAPI_LOG_ERROR("\n tx_datapath_prbs  %d --%d  \n ", lane_tx_config_ptr->tx_datapath_prbs.enable, lane_tx_config_ptr->tx_datapath_prbs.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if(lane_tx_config_ptr->tx_txpi_cnvrg_time.enable && (lane_tx_config_ptr->tx_txpi_cnvrg_time.value<0)){
                    CAPI_LOG_ERROR("\n tx_txpi_cnvrg_time  %d --%d  \n ", lane_tx_config_ptr->tx_txpi_cnvrg_time.enable, lane_tx_config_ptr->tx_txpi_cnvrg_time.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }

                /*tx_symbol_swap*/
                if(lane_tx_config_ptr->tx_symbol_swap.enable)
                     hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_SYMBOL_SWAP, lane_tx_config_ptr->tx_symbol_swap.value);
                /*tx_prbs_or_squelch*/
                if(lane_tx_config_ptr->tx_prbs_or_squelch.enable)
                     hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_PRBS_OR_SQUELCH, lane_tx_config_ptr->tx_prbs_or_squelch.value);
                /*tx_datapath_sel*/
                if(lane_tx_config_ptr->tx_datapath_sel.enable)
                     hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_DATAPATH_SEL, lane_tx_config_ptr->tx_datapath_sel.value);
                /*tx_datapath_prbs*/
                if(lane_tx_config_ptr->tx_datapath_prbs.enable)
                     hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_PRBS_SELECT, lane_tx_config_ptr->tx_datapath_prbs.value);
                /*tx_txpi_cnvrg_time*/
                if(lane_tx_config_ptr->tx_txpi_cnvrg_time.enable)
                     hsip_wr_field_(&octal_phy, CHIP_LW_FORCE_REGULAR_SLICER, TXPI_CONVERGE_TIME, lane_tx_config_ptr->tx_txpi_cnvrg_time.value);

                if(lane_tx_config_ptr->tx_symbol_swap.enable || lane_tx_config_ptr->tx_prbs_or_squelch.enable ||
                    lane_tx_config_ptr->tx_datapath_sel.enable || lane_tx_config_ptr->tx_datapath_prbs.enable || lane_tx_config_ptr->tx_txpi_cnvrg_time.enable)
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
            }
        }
    }

    return (return_result);
}


/**
 * @brief      plp_millenio_lw_internal_get_tx_info(capi_phy_info_t* phy_info_ptr, lw_lane_tx_config_t* lane_tx_config_ptr)
 * @details    This API is used to get the LW TX parameters:  <BR>
 *             symbol swap: swap MSB and LSB within a symbol.  <BR>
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
return_result_t plp_millenio_lw_internal_get_tx_info(capi_phy_info_t* phy_info_ptr, lw_lane_tx_config_t* lane_tx_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy, octal_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    plp_millenio_util_memcpy((void*)&octal_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    octal_phy.base_addr = OCTAL_TOP_REGS;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                memset((void*)lane_tx_config_ptr, 0, sizeof(lw_lane_tx_config_t));
                /*TX symbol swap*/
                lane_tx_config_ptr->tx_symbol_swap.valid = 1;
                ERR_HSIP(lane_tx_config_ptr->tx_symbol_swap.value = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_SYMBOL_SWAP));
                /*tx_prbs_or_squelch*/
                lane_tx_config_ptr->tx_prbs_or_squelch.valid = 1;
                ERR_HSIP(lane_tx_config_ptr->tx_prbs_or_squelch.value = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_PRBS_OR_SQUELCH));
                /*tx_datapath_sel*/
                lane_tx_config_ptr->tx_datapath_sel.valid = 1;
                ERR_HSIP(lane_tx_config_ptr->tx_datapath_sel.value = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_DATAPATH_SEL));
                /*tx_datapath_prbs*/
                lane_tx_config_ptr->tx_datapath_prbs.valid = 1;
                ERR_HSIP(lane_tx_config_ptr->tx_datapath_prbs.value = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_PRBS_SELECT));
                /*tx_txpi_cnvrg_time*/
                lane_tx_config_ptr->tx_txpi_cnvrg_time.valid = 1;
                ERR_HSIP(lane_tx_config_ptr->tx_txpi_cnvrg_time.value = hsip_rd_field_(&octal_phy, CHIP_LW_FORCE_REGULAR_SLICER, TXPI_CONVERGE_TIME));

                return_result = RR_SUCCESS;
            }
            break;
        }
    }

    return (return_result);
}

/**
 * @brief      plp_millenio_lw_internal_set_tx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
 * @details    This API is used to squelch or unsquelch line transmit
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : squelch (1) or unsquelch (0) for line transmit.
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_set_tx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_lane_ctrl_info_t capi_ctrl;
    return_result_t return_result = RR_SUCCESS;
    
    capi_ctrl.lane_ctrl = (enable==CAPI_ENABLE) ? LANE_SQUELCH_ON : LANE_SQUELCH_OFF;
    capi_ctrl.direction = DIR_EGRESS;
    
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            return_result = plp_millenio_lw_set_lane_ctrl_info(phy_info_ptr, &capi_ctrl);
            if (return_result) {
                CAPI_LOG_ERROR("plp_millenio_lw_internal_set_tx_squelch %s failed for lane_index=%d \n", ((enable==CAPI_ENABLE)?"SQUELCH_ON":"SQUELCH_OFF"), lane_index);
                return return_result;
            }
        }
    }
    return return_result;   
}

/**
 * @brief      plp_millenio_lw_internal_set_rx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
 * @details    This API is used to squelch or unsquelch line receive
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : squelch (1) or unsquelch (0) for line receive.
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_set_rx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
{
    /* uint8_t lane_index; */
    uint16_t wmask, wdata;
    /* uint16_t max_lanes = MAX_LANES(phy_info_ptr); */
    /* capi_lane_ctrl_info_t capi_ctrl; */
    return_result_t return_result = RR_SUCCESS;
    capi_phy_info_t capi_phy;

    plp_millenio_util_memcpy((void*)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.base_addr = OCTAL_TOP_REGS;


    /* Enable RX Electrical Idle*/
    capi_phy.base_addr = OCTAL_TOP_REGS;
    wmask = capi_phy.lane_mask & 0xFF;
    wdata = (enable==CAPI_ENABLE) ? wmask : 0;
    hsip_wr_fields ((&capi_phy), GP0_FW_GP_REGS0_29_REG, wmask, wdata);

    return return_result;   
}


/**
 * @brief  plp_millenio_lw_ngen_err_inj_mode (capi_phy_info_t* phy_info_ptr, ngen_mode_cfg_s* cfg_ptr)
 * @detail mode setup for NGEN
 * @public
 * @private
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  cfg_ptr: a pointer to ngen mode config
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_lw_ngen_err_inj_mode(capi_phy_info_t* phy_info_ptr, ngen_mode_cfg_s* cfg_ptr)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                /* 1). path bypass */
                hsip_wr_field_(&lw_phy, NGEN_NGEN_CTRL, MD_BYPASS_NGEN, cfg_ptr->bypass_ngen);

                /* 2). LSB/MSB combo */
                if (cfg_ptr->lsb_msb_mode == LSB_ONLY)
                    hsip_wr_field_(&lw_phy, NGEN_NGEN_CTRL, MD_ERR_INJ_MODE, 0x2);
                else if (cfg_ptr->lsb_msb_mode == MSB_ONLY)
                    hsip_wr_field_(&lw_phy, NGEN_NGEN_CTRL, MD_ERR_INJ_MODE, 0x1);
                else if (cfg_ptr->lsb_msb_mode == NGEN_NO_ERROR)
                    hsip_wr_field_(&lw_phy, NGEN_NGEN_CTRL, MD_ERR_INJ_MODE, 0x0);
                else
                    hsip_wr_field_(&lw_phy, NGEN_NGEN_CTRL, MD_ERR_INJ_MODE, 0x3);

                /* 3). error type */
                hsip_wr_field_(&lw_phy, NGEN_NGEN_CTRL, MD_DET_NOISE, cfg_ptr->err_type);
            }
        }
    }
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_lw_ngen_reset (capi_phy_info_t* phy_info_ptr)
 * @detail reset the NGEN
 * @public
 * @private
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 *
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_lw_ngen_reset(capi_phy_info_t* phy_info_ptr)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                /* ngen block reset */
                hsip_wr_field_(&lw_phy, TX_TX_CLOCK_CONTROL, TXG_NGEN_CLK_EN, 0x0);
                hsip_wr_field_(&lw_phy, TX_TX_RESET_CONTROL, TXG_NGEN_RST, 0x1);
            }
        }
    }
    return (RR_SUCCESS);
}
/**
 * @brief      plp_millenio_lw_inject_ngen_error(capi_phy_info_t* phy_info_ptr, capi_ngen_err_inject_t* ngen_err_inj_ptr)
 * @details    This API is used to inject ngen error
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  capi_ngen_err_inject_t: this parameter indicate the ngen error structure
 *
 * @return     returns the performance result of the called method/function
 */
return_result_t plp_millenio_lw_inject_ngen_error(capi_phy_info_t* phy_info_ptr, capi_ngen_err_inject_t* ngen_err_inj_ptr)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;
    ngen_framing_cfg_s ngen_framing_cfg;
    ngen_rand_cfg_s ngen_rand_cfg;
    ngen_mode_cfg_s ngen_mode_cfg;

    uint64_t err_thres, max_err;
    uint16_t err_thres_hi, err_thres_lo;

    memset((void*)&ngen_mode_cfg, 0, sizeof(ngen_mode_cfg));
    memset((void*)&ngen_framing_cfg, 0, sizeof(ngen_framing_cfg));

    if (ngen_err_inj_ptr->inject_err_num == 0) {
        ngen_mode_cfg.lsb_msb_mode = NGEN_NO_ERROR;
        plp_millenio_lw_ngen_err_inj_mode(phy_info_ptr, &ngen_mode_cfg);
        return RR_SUCCESS;
    }

    /* each lane is configured same */
    ngen_mode_cfg.bypass_ngen = 0;
    ngen_mode_cfg.err_type = RAND_NOISE;
    ngen_mode_cfg.lsb_msb_mode = LSB_MSB_BOTH;

    /* each lane is configured same */
    ngen_framing_cfg.frame_len = 5440;
    ngen_framing_cfg.max_frame_hi = 65535;
    ngen_framing_cfg.max_frame_lo = 65535;
    ngen_framing_cfg.max_frame_md = 65535;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                /* ngen block disable and enable */
                hsip_wr_field_(&lw_phy, TX_TX_CLOCK_CONTROL, TXG_NGEN_CLK_EN, 0x0);
                hsip_wr_field_(&lw_phy, TX_TX_RESET_CONTROL, TXG_NGEN_RST, 0x1);
                hsip_wr_field_(&lw_phy, TX_TX_CLOCK_CONTROL, TXG_NGEN_CLK_EN, 0x1);
                hsip_wr_field_(&lw_phy, TX_TX_RESET_CONTROL, TXG_NGEN_RST, 0x0);

                plp_millenio_lw_ngen_err_inj_mode(phy_info_ptr, &ngen_mode_cfg);

                hsip_wr_field_(&lw_phy, NGEN_NGEN_MAX_FRAME_LO, MD_ERR_INJ_MAX_FRAME_LO, ngen_framing_cfg.max_frame_lo);
                hsip_wr_field_(&lw_phy, NGEN_NGEN_MAX_FRAME_MD, MD_ERR_INJ_MAX_FRAME_MD, ngen_framing_cfg.max_frame_md);
                hsip_wr_field_(&lw_phy, NGEN_NGEN_MAX_FRAME_HI, MD_ERR_INJ_MAX_FRAME_HI, ngen_framing_cfg.max_frame_hi);
                hsip_wr_field_(&lw_phy, NGEN_NGEN_FRAME_LEN, MD_ERR_INJ_FRAME_LEN, ngen_framing_cfg.frame_len);

                ngen_rand_cfg.avg_err_per_1m = ngen_err_inj_ptr->inject_err_num;
                ngen_rand_cfg.fec_frame_size = 1000000;
                ngen_rand_cfg.max_err_per_1m = ngen_err_inj_ptr->inject_err_num * 3;

                /* NGEN_NGEN_ERR_THRES_HI_LSB & NGEN_NGEN_ERR_THRES_LO_LSB setting */
                err_thres = (uint64_t)ngen_rand_cfg.avg_err_per_1m * 13155 / 10000;
                err_thres_hi = (uint16_t)(err_thres >> 16);
                err_thres_lo = (uint16_t)(err_thres);

                hsip_wr_reg_(&lw_phy, NGEN_NGEN_ERR_THRES_HI_LSB, err_thres_hi);
                hsip_wr_reg_(&lw_phy, NGEN_NGEN_ERR_THRES_LO_LSB, err_thres_lo);

                /* NGEN_NGEN_MAX_ERROR_LSB setting */
                max_err = ((uint64_t)ngen_rand_cfg.max_err_per_1m) * ((uint64_t)ngen_rand_cfg.fec_frame_size);
                max_err = max_err / 1000000;
                hsip_wr_reg_(&lw_phy, NGEN_NGEN_MAX_ERROR_LSB, (uint16_t) max_err);

                /* NGEN_NGEN_ERR_THRES_HI_MSB & NGEN_NGEN_ERR_THRES_LO_MSB setting */
                err_thres = (uint64_t)ngen_rand_cfg.avg_err_per_1m * 13155 / 10000;
                err_thres_hi = (uint16_t)(err_thres >> 16);
                err_thres_lo = (uint16_t)(err_thres);
                hsip_wr_reg_(&lw_phy, NGEN_NGEN_ERR_THRES_HI_MSB, err_thres_hi);
                hsip_wr_reg_(&lw_phy, NGEN_NGEN_ERR_THRES_LO_MSB, err_thres_lo);
                /* NGEN_NGEN_MAX_ERROR_MSB setting */
                max_err = ((uint64_t)ngen_rand_cfg.max_err_per_1m) * ((uint64_t)ngen_rand_cfg.fec_frame_size);
                max_err = max_err / 1000000;
                hsip_wr_reg_(&lw_phy, NGEN_NGEN_MAX_ERROR_MSB, (uint16_t) max_err);

                hsip_wr_field_(&lw_phy, NGEN_NGEN_CTRL, MD_ERR_INJ_EN, 1);
                /* need this transition to start */
                hsip_wr_field_(&lw_phy, NGEN_NGEN_CTRL, MD_ERR_INJ_EN, 0);
                plp_millenio_delay_ms(2000);
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (RR_SUCCESS);
}

/**
 * @brief      plp_millenio_lw_get_ngen_ber(capi_phy_info_t* phy_info_ptr, capi_ngen_err_cnt_t* ngen_err)
 * @details    This API is used to get ngen ber
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  capi_ngen_err_cnt_t: this parameter indicate the ngen ber structure
 *
 * @return     returns the performance result of the called method/function
 */
return_result_t plp_millenio_lw_get_ngen_ber(capi_phy_info_t* phy_info_ptr, capi_ngen_err_cnt_t* ngen_err)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;
    uint16_t cntr_lo, cntr_md, cntr_hi;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                if (ngen_err->clr) {
                    hsip_wr_field_(&lw_phy, NGEN_NGEN_CTRL, MD_CNTR_CLR_ALL, 0x1);
                    hsip_wr_field_(&lw_phy, NGEN_NGEN_CTRL, MD_CNTR_CLR_ALL, 0x0);
                }
                hsip_wr_field_(&lw_phy, NGEN_NGEN_CTRL, MD_STAT_LATCH_ALL, 0x1);
                hsip_wr_field_(&lw_phy, NGEN_NGEN_CTRL, MD_STAT_LATCH_ALL, 0x0);
                /* calulate BER */
                ERR_HSIP(cntr_lo = (uint16_t)hsip_rd_reg_(&lw_phy, NGEN_NGEN_TOT_BIT0S_INJ_LO));
                ERR_HSIP(cntr_md = (uint16_t)hsip_rd_reg_(&lw_phy, NGEN_NGEN_TOT_BIT0S_INJ_MD));
                ERR_HSIP(cntr_hi = (uint16_t)hsip_rd_reg_(&lw_phy, NGEN_NGEN_TOT_BIT0S_INJ_HI));

                ERR_HSIP(ngen_err->ngen_tot_bit0s_inj_cnt = ((((uint64_t)cntr_md << 16)) | ((uint64_t)cntr_lo)));
                ERR_HSIP(ngen_err->ngen_tot_bit0s_inj_cnt = (((uint64_t)cntr_hi << 32)) | (uint64_t)ngen_err->ngen_tot_bit0s_inj_cnt);

                ERR_HSIP(cntr_lo = (uint16_t)hsip_rd_reg_(&lw_phy, NGEN_NGEN_TOT_BIT1S_INJ_LO));
                ERR_HSIP(cntr_md = (uint16_t)hsip_rd_reg_(&lw_phy, NGEN_NGEN_TOT_BIT1S_INJ_MD));
                ERR_HSIP(cntr_hi = (uint16_t)hsip_rd_reg_(&lw_phy, NGEN_NGEN_TOT_BIT1S_INJ_HI));

                ERR_HSIP(ngen_err->ngen_tot_bit1s_inj_cnt = ((uint64_t)cntr_hi << 32) | ((uint64_t)cntr_md << 16) | ((uint64_t)cntr_lo));

                ERR_HSIP(cntr_lo = (uint16_t)hsip_rd_reg_(&lw_phy, NGEN_NGEN_TOT_FRAMES_INJ_LO));
                ERR_HSIP(cntr_md = (uint16_t)hsip_rd_reg_(&lw_phy, NGEN_NGEN_TOT_FRAMES_INJ_MD));
                ERR_HSIP(cntr_hi = (uint16_t)hsip_rd_reg_(&lw_phy, NGEN_NGEN_TOT_FRAMES_INJ_HI));

                ngen_err->ngen_tot_frames_inj_cnt = ((uint64_t)cntr_hi << 32) | ((uint64_t)cntr_md << 16) | ((uint64_t)cntr_lo);
                if (ngen_err->ngen_tot_frames_inj_cnt == 0)
                    ngen_err->ngen_ber = 0.;
                else
                    ngen_err->ngen_ber =  (ngen_err->ngen_tot_bit0s_inj_cnt + ngen_err->ngen_tot_bit1s_inj_cnt) / ( ngen_err->ngen_tot_frames_inj_cnt  * 80 * 5440./*ngen_rand_cfg.fec_frame_size*/);
            }
        }
    }
    return RR_SUCCESS;
}

/**
 * @brief      plp_millenio_lw_internal_cfg_disable_los_adcdiv_rst(capi_phy_info_t* phy_info_ptr, uint8_t disable)
 * @details    This API is used to set to disable adcdiv_reset during LOS state
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  disable: 1: disable this feature; 0 : enable this feature (firmware default mode)
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_cfg_disable_los_adcdiv_rst(capi_phy_info_t* phy_info_ptr, uint8_t disable)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;

    if(disable>1)
        return RR_ERROR_WRONG_INPUT_VALUE;
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW || phy_info_ptr->core_ip==CORE_IP_ALL ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                hsip_wr_field_(&lw_phy,  COMMON_LW_LANE_CONFIG13_REG, ENABLE_LOS_ADCDIV_RST, !disable);
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (RR_SUCCESS);
}




/**
 * @brief      plp_millenio_lw_internal_cfg_adc_clip_start(capi_phy_info_t* phy_info_ptr)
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
return_result_t plp_millenio_lw_internal_cfg_adc_clip_start(capi_phy_info_t* phy_info_ptr)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;


    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW  ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                plp_millenio_capi_lw_cfg_adc_clip_start(&lw_phy);
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (RR_SUCCESS);
}


/**
 * @brief      plp_millenio_lw_internal_cfg_adc_clip_read(capi_phy_info_t* phy_info_ptr, uint32_t *adc_clip_cnt)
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
return_result_t plp_millenio_lw_internal_cfg_adc_clip_read(capi_phy_info_t* phy_info_ptr, uint32_t *adc_clip_cnt)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;
    uint16_t reg_val;
    return_result_t return_result;
    
    *adc_clip_cnt = 0;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW  ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                
                ERR_HSIP(reg_val = hsip_rd_field_(&lw_phy, RX_CLIP_DET_STAT_2, ADC_CLP_TIMER_MAXED));
                if (reg_val) {
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SUSPEND_LINE_LANE_INGRESS);
                    if (return_result != RR_SUCCESS)
                       return return_result;
                    return_result = plp_millenio_capi_lw_cfg_adc_clip_read(&lw_phy, adc_clip_cnt);
                    return_result |= plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_RESUME_LINE_LANE_INGRESS);
                    if (return_result != RR_SUCCESS)
                       return return_result;
                    return RR_SUCCESS;
                } else
                    return RR_ERROR;
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (RR_SUCCESS);
}




/**
 * @brief      plp_millenio_lw_internal_get_lvl_snr(capi_phy_info_t* phy_info_ptr, CAPI_DOUBLE *dsnrptr)
 * @details    This API is used to read SNR leveled
 *             Note: This function include the suspend and resume; Don't apply the suspend & resume sequence external;
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out]  dsnrptr: {SNR level number: N, level0 SNR value, level1 SNR value, level N-1 SNR value}
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_get_lvl_snr(capi_phy_info_t* phy_info_ptr, CAPI_DOUBLE *dsnrptr)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;
    return_result_t return_result;
    uint8_t mode, mval, lvl, i, modulation;
    uint32_t mse_val, rd_32val;
    CAPI_DOUBLE tmp;
    capi_port_entry_t tport;
    uint16_t ffe2_en=0;
    
                
    if (dsnrptr == NULL)
        return RR_ERROR;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW  ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                /*get modulation type */
                return_result = plp_millenio_lw_get_port_entry(phy_info_ptr, (1<<(lane_index)), &tport);
                if(return_result!=RR_SUCCESS) {
                     CAPI_LOG_ERROR("LW failed to get valid port mode infor %d\n", lane_index);
                     return return_result;
                }
                modulation = tport.line_cfg.modulation;

                if (modulation) {
                   ERR_HSIP(rd_32val = hsip_rd_field_(&lw_phy, EQ_EQ_CTRL_0, ESLICING_MODE));
                   if (rd_32val)
                        mode = DMODE_EPAM4;
                   else
                        mode = DMODE_PAM4;
               } else {
                    ERR_HSIP(rd_32val = hsip_rd_field_(&lw_phy, EQ_EQ_CTRL_0, EXTENDED_PAM2_MODE));
                    if (rd_32val)
                        mode = DMODE_EPAM2;
                    else
                        mode = DMODE_NRZ;
               }
                switch (mode) {
                case DMODE_NRZ:
                    mval = 9;
                    lvl = 2;
                    break;
                case DMODE_EPAM2:
                    mval = 9;
                    lvl = 3;
                    break;
                case DMODE_PAM4:
                    mval = 5;
                    lvl = 4;
                    ERR_HSIP(ffe2_en = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGD_REG, FFE2_CFG_VALID));
                    if(ffe2_en)
                        mval = 20;
                    break;
                case DMODE_EPAM4:
                    mval = 5;
                    lvl = 7;
                    break;
                }

                *(dsnrptr) = lvl;
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SUSPEND_LINE_LANE_INGRESS);
                if (return_result != RR_SUCCESS)
                    return return_result;
                
                for (i = 0; i < lvl; i++) {
                    hsip_wr_field_(&lw_phy, EQ_EQ_MSE_CTRL_0, MSE_STROBE, 0);
                    hsip_wr_field_(&lw_phy, EQ_EQ_MSE_CTRL_0, MSE_STROBE, 1);
                    hsip_wr_field_(&lw_phy, EQ_EQ_MSE_CTRL_1, MSE_LV, i);

                    ERR_HSIP(mse_val = (uint32_t)hsip_rd_reg_(&lw_phy, EQ_SLICE_SLICE_MSE_STAT_1));
                    ERR_HSIP(mse_val = ((mse_val << 16) | hsip_rd_reg_(&lw_phy, EQ_SLICE_SLICE_MSE_STAT_0)));

                    tmp = ((CAPI_DOUBLE)mse_val) / (1 << 28);
                    if (tmp == 0)
                        tmp = 0.0000001;

                    *(dsnrptr + i + 1) = 10 * log10(mval) - 10 * log10(tmp);
                }
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_RESUME_LINE_LANE_INGRESS);
                if (return_result != RR_SUCCESS)
                    return return_result;
                else
                    return RR_SUCCESS;
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (RR_SUCCESS);
}


/**
 * @brief      plp_millenio_lw_internal_adc_cal_latch_vcode(capi_phy_info_t* phy_info_ptr)
 * @details    This API is used to generate adc cal latch vcode pulse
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
return_result_t plp_millenio_lw_internal_adc_cal_latch_vcode(capi_phy_info_t* phy_info_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                CAPI_DEBUG_PRINTF("\n plp_millenio_lw_internal_adc_cal_latch_vcode on lane %d,  \n ", lane_index);

                hsip_wr_field_(&lw_phy, ADC_CAL_ADC_CAL_CTRL_REG, LATCH_VCODES, 0);
                hsip_wr_field_(&lw_phy, ADC_CAL_ADC_CAL_CTRL_REG, LATCH_VCODES, 1);
                hsip_wr_field_(&lw_phy, ADC_CAL_ADC_CAL_CTRL_REG, LATCH_VCODES, 0);
            }
        }
    }

    return (return_result);
}



/**
 * @brief      plp_millenio_lw_internal_adc_cal_get_exceed(capi_phy_info_t* phy_info_ptr, uint32_t *adc_clip_cnt)
 * @details    This API is used to get the number of exceed bits
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in] pos: POS or NEG
 * @param[out] exceed_num exceed bit number 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_adc_cal_get_exceed(capi_phy_info_t* phy_info_ptr, capi_pos_or_neg pos, uint32_t* exceed_num )
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;    
    uint16_t reg_val = 0;
    uint32_t* reg_array_ptr;
    uint32_t reg_array_pos[3] = { ADC_CAL_ADC_POS_EXCEED_STAT_0_REG, ADC_CAL_ADC_POS_EXCEED_STAT_1_REG, ADC_CAL_ADC_POS_EXCEED_STAT_2_REG };
    uint32_t reg_array_neg[3] = { ADC_CAL_ADC_NEG_EXCEED_STAT_0_REG, ADC_CAL_ADC_NEG_EXCEED_STAT_1_REG, ADC_CAL_ADC_NEG_EXCEED_STAT_2_REG };
    uint8_t i, j;


    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW  ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                *exceed_num = 0;                
                reg_array_ptr = (pos==CAPI_ADC_CAL_POS)? reg_array_pos : reg_array_neg;
                for (i = 0; i < 3; ++i) {
                    ERR_HSIP(reg_val = (uint16_t)hsip_rd_reg_(&lw_phy, reg_array_ptr[i]));
                    j = 16;
                    while (j-- > 0) {
                        *exceed_num += (reg_val & 0x0001);
                        reg_val >>= 1;
                    }
                }
                return RR_SUCCESS;
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (RR_ERROR_WRONG_INPUT_VALUE);
}


/**
 * @brief     plp_millenio_lw_internal_adc_cal_get_vcode(capi_phy_info_t* phy_info_ptr, capi_adc_cal_rslt_t* vcode_ptr )
 * @details    This API is used to get latched code
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] vcode_ptr pointer to vcode stored structure
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_adc_cal_get_vcode(capi_phy_info_t* phy_info_ptr, capi_adc_cal_rslt_t* vcode_ptr )
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;
    uint8_t i, j;
    uint16_t reg_val;
    uint32_t reg_addr = ADC_CAL_ADC_STAT_0_REG;
    uint16_t mask = 0x00000007; 


    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW  ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                for (i = 0; i < 12; ++i) {
                    ERR_HSIP(reg_val = (uint16_t)hsip_rd_reg_(&lw_phy, (reg_addr + 4 * i)));
                    for (j = 0; j < 4; ++j) {
                        vcode_ptr->vcode[4 * i + j] = (reg_val >> (4 * j)) & mask;
                    }
                }
                return RR_SUCCESS;
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (RR_ERROR_WRONG_INPUT_VALUE);
}

/**
 * @brief     _plp_millenio_lw_get_ffe_slicer_mean_value(phy_info_t* phy_info_ptr, uint32_t *lw_slicer_histogram, capi_ffe_slicer_t *ffes)
 * @details    This API is used to get ffe slicer info: threshold, symbol value and mean value
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] capmem_count pointer to vcode stored structure
 * 
 * @return     returns the performance result of the called methode/function
 */
static uint32_t plp_millenio_g_lw_slicer_histogram[256];
#define SLICER_VALUE_OFFSET 128 /* slicer value is {-128, 127], add 128 offset as the index of hisgram*/
typedef struct capi_ffe_slicer_s {
    int slicer_threshold[3]; /* FFE slicer threshold */
    int slicer_target[4]; /* FFE slicer symbol value */
    int32_t slicer_mean_value[4]; /* slicer mean value */
} capi_ffe_slicer_t; /**< Core Info type */

static return_result_t _plp_millenio_lw_get_ffe_slicer_mean_value(phy_info_t* phy_info_ptr, uint32_t *lw_slicer_histogram, capi_ffe_slicer_t *ffes)
{
    int i, idx, level;
    int64_t slicer_value, slicer_value_count, slicer_value_sum, slicer_value_count_sum;
    
    /* convert from S3.6 to S3.4 format to match slicer value in cap memory*/
    ERR_HSIP(ffes->slicer_threshold[0] = (hsip_rd_field_(phy_info_ptr, EQ_SLICE_SLICE_SLICER_THRES_0, SLICER_THRES_0))>>2);
    ERR_HSIP(ffes->slicer_threshold[1] = (hsip_rd_field_(phy_info_ptr, EQ_SLICE_SLICE_SLICER_THRES_1, SLICER_THRES_1))>>2);
    ERR_HSIP(ffes->slicer_threshold[2] =  (hsip_rd_field_(phy_info_ptr, EQ_SLICE_SLICE_SLICER_THRES_2, SLICER_THRES_2))>>2);
    
    ERR_HSIP(ffes->slicer_target[0] = (hsip_rd_field_(phy_info_ptr, EQ_SLICE_SLICE_SLICER_SYM0_VAL, SLICER_SYM0_VAL))>>2);
    ERR_HSIP(ffes->slicer_target[1] = (hsip_rd_field_(phy_info_ptr, EQ_SLICE_SLICE_SLICER_SYM1_VAL, SLICER_SYM1_VAL))>>2);
    ERR_HSIP(ffes->slicer_target[2] = (hsip_rd_field_(phy_info_ptr, EQ_SLICE_SLICE_SLICER_SYM2_VAL, SLICER_SYM2_VAL))>>2);
    ERR_HSIP(ffes->slicer_target[3] = (hsip_rd_field_(phy_info_ptr, EQ_SLICE_SLICE_SLICER_SYM3_VAL, SLICER_SYM3_VAL))>>2);
    
    for(idx=0; idx<3; idx++)
        ffes->slicer_threshold[idx] = plp_millenio_capi_ml_signext(ffes->slicer_threshold[idx], 1<<7);
    
    for(idx=0; idx<3; idx++)
        ffes->slicer_target[idx] = plp_millenio_capi_ml_signext(ffes->slicer_target[idx], 1<<7);

    /* calculate mean value of FFE soft decision of 4 levels*/
    for (level = 0; level < 4; level++) {
        int low_bound = (level == 0) ? -128 : ffes->slicer_threshold[level-1];
        int upper_bound = (level == 3) ? 128 : ffes->slicer_threshold[level];
            
        slicer_value_sum = 0;
        slicer_value_count_sum = 0;
        for (i = low_bound; i < upper_bound; i++) {
            slicer_value = i;
            slicer_value_count = lw_slicer_histogram[i + SLICER_VALUE_OFFSET];    /* add 128 offset for histogram index*/
            
            slicer_value_sum += (slicer_value * slicer_value_count);
            slicer_value_count_sum += slicer_value_count;
        }
        /*fprintf(dump_handle, "FFE slicer sum %lld count %lld\n", slicer_value_sum, slicer_value_count_sum);*/
        if (slicer_value_count_sum == 0)
            ffes->slicer_mean_value[level] = 256;    /* invalid value to prevent crash*/
        else
            ffes->slicer_mean_value[level] = (int32_t)(slicer_value_sum / slicer_value_count_sum);
    }

    return RR_SUCCESS;
}


/**
 * @brief     _plp_millenio_lw_display_ffe_slicer_mean_value(phy_info_t* phy_info_ptr, FILE* dump_handle)
 * @details    This API is used to display ffe slicer info: threshold, symbol value and mean value
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] capmem_count pointer to vcode stored structure
 * 
 * @return     returns the performance result of the called methode/function
 */
static void _plp_millenio_lw_display_ffe_slicer_mean_value(phy_info_t* phy_info_ptr, FILE* dump_handle,  uint32_t *lw_slicer_histogram)
{
    capi_ffe_slicer_t ffe_slicer;

    _plp_millenio_lw_get_ffe_slicer_mean_value(phy_info_ptr, lw_slicer_histogram, &ffe_slicer);
    fprintf(dump_handle, "FFE config: slicer threshold:  %d %d %d, slicer target  %d %d %d %d\n", 
        ffe_slicer.slicer_threshold[0], ffe_slicer.slicer_threshold[1], ffe_slicer.slicer_threshold[2],
        ffe_slicer.slicer_target[0], ffe_slicer.slicer_target[1], ffe_slicer.slicer_target[2], ffe_slicer.slicer_target[3]);
    fprintf(dump_handle, "FFE slicer mean values: %d %d %d %d\n", 
        ffe_slicer.slicer_mean_value[0], ffe_slicer.slicer_mean_value[1], ffe_slicer.slicer_mean_value[2], ffe_slicer.slicer_mean_value[3]);
    


    

}
/**
 * @brief     _plp_millenio_lw_get_ffe_slicer_histogram(phy_info_t* phy_info_ptr, uint16_t capmem_count, uint32_t *lw_slicer_histogram)
 * @details    This API is used to get ffe slicer histogram
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] capmem_count pointer to vcode stored structure
 * 
 * @return     returns the performance result of the called methode/function
 */
static return_result_t _plp_millenio_lw_get_ffe_slicer_histogram(phy_info_t* phy_info_ptr, uint16_t capmem_count, uint32_t *lw_slicer_histogram)
{
    uint16_t i, ffe_slice_en;
    uint32_t lw_slicer_histogram_uc_addr;
    phy_info_t capi_phy={0};

    memset(lw_slicer_histogram, 0, 4*256);
    hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG14_REG, FFE_HISTOGRAM_CAPTURE_EN, 1);

    ERR_HSIP(ffe_slice_en = hsip_rd_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG14_REG, GET_FFE_SLICE_HIST));
    if (ffe_slice_en == 1) {
        printf("stale historam command\n");
    }
    lw_slicer_histogram_uc_addr = FM_LW_PROFILE_START_ADDRESS+8;

    /* send get FFE hist request*/
    hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG14_REG, CAP_MEM_CNT, capmem_count);
    hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG14_REG, GET_FFE_SLICE_HIST, 1);
    /* wait until the request is processed by FW*/
    for (i = 0; i < 3000; i++) {
        ERR_HSIP(ffe_slice_en = hsip_rd_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG14_REG, GET_FFE_SLICE_HIST));
        if (ffe_slice_en == 0)
            break;
        else
            plp_millenio_delay_ms(1);
    }
    ERR_HSIP(ffe_slice_en = hsip_rd_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG14_REG, GET_FFE_SLICE_HIST));
    if (ffe_slice_en == 1) {
    printf("firmware is not responding to FFE histogram request \n");
    return RR_ERROR;
    }
    
    /* read FFE histgram from UC RAM */
    memcpy(&capi_phy, phy_info_ptr, sizeof(phy_info_t));
    capi_phy.base_addr = 0;
    for (i = 0; i < 256; i++) {     
        ERR_HSIP(lw_slicer_histogram[i] = hsip_rd_reg_(&capi_phy, (lw_slicer_histogram_uc_addr + i * 4)));
    /*  printf("uc_addr 0x%x  id %d data %d\n", (lw_slicer_histogram_uc_addr + i * 4), i, plp_millenio_g_lw_slicer_histogram[i]);*/
    }
    return RR_SUCCESS;
}


/**
 * @brief     plp_millenio_lw_display_ffe_slicer_histogram(phy_info_t* phy_info_ptr, uint16_t capmem_count, int display_hist, FILE* dump_handle)
 * @details    This API is used to display ffe slicer histogram
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] vcode_ptr pointer to vcode stored structure
 * 
 * @return     returns the performance result of the called methode/function
 */
void plp_millenio_lw_display_ffe_slicer_histogram(phy_info_t* phy_info_ptr, uint16_t capmem_count, int display_hist, FILE* dump_handle)
{
    uint16_t i, j;
    uint32_t hist_height = 0;   
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;

    
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                printf("Saving FFE hisgram to ffe_histogram.txt file\n");
                if (_plp_millenio_lw_get_ffe_slicer_histogram(&lw_phy, capmem_count, plp_millenio_g_lw_slicer_histogram) != RR_SUCCESS)
                    return;

                _plp_millenio_lw_display_ffe_slicer_mean_value(&lw_phy, dump_handle, plp_millenio_g_lw_slicer_histogram);

                /* display histgram raw data, 16 values in a row, */
                /* ex: first row is count of slicer value between {-128, 112},*/
                fprintf(dump_handle, "FFE histogram raw data: ");
                for (i = 0; i < 256; i++) {
                    if ((i % 16) == 0) fprintf(dump_handle, "\n%4d:    ", i - 128);
                    fprintf(dump_handle, "%8d, ", plp_millenio_g_lw_slicer_histogram[i]);
                    if (plp_millenio_g_lw_slicer_histogram[i] > hist_height)
                        hist_height = plp_millenio_g_lw_slicer_histogram[i];
                }    

                if (display_hist == 0)
                    return;

                /* print hisgram between -102 and 101 for now*/
                fprintf(dump_handle, "\n*****FFE histogram: {-102, 101}**********\n\n");
                fprintf(dump_handle, 
                "-100  -95  -90  -85  -80  -75  -70  -65  -60  -55  -50  -45  -40  -35  -30  -25  -20  -15  -10  -5    0    5   10   15   20   25   30   35   40   45   50   55   60   65   70   75   80   85   90   95   100\n");
                fprintf(dump_handle,
                "--|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|-\n");
    
                for (i = hist_height; i >= 1; --i)
                {
                    for (j = (-102 + 128); j < (102 + 128); j++)
                    {
                        if (i <= plp_millenio_g_lw_slicer_histogram[j])
                            fprintf(dump_handle, "*");
                        else  
                            fprintf(dump_handle, " ");
                    }
                    fprintf(dump_handle, "\n");
                }
 
                fprintf(dump_handle,
                "--|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|----|-\n");
                    fprintf(dump_handle,
                "-100  -95  -90  -85  -80  -75  -70  -65  -60  -55  -50  -45  -40  -35  -30  -25  -20  -15  -10  -5    0    5   10   15   20   25   30   35   40   45   50   55   60   65   70   75   80   85   90   95   100\n");

                return;
            } 
        }
    }
}


/**
 * @brief    plp_millenio_lw_internal_get_ffe_slicer_histogram(phy_info_t* phy_info_ptr, uint16_t capmem_count, uint32_t *lw_slicer_histogram, int32_t *slicer_mean_value)
 * @details  This API is used to get FFE slicer histogram and mean value
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  capmem_count: capture memeory count
 * @param[out]  lw_slicer_histogram: 256 array output FFE slicer histogram
 * @param[out]  slicer_mean_value: 4 slicer mean values (4 levels)
 * 
 * @return     returns the result of the called methode/function, RR_SUCCESS
 */
return_result_t plp_millenio_lw_internal_get_ffe_slicer_histogram(phy_info_t* phy_info_ptr, uint16_t capmem_count, uint32_t *lw_slicer_histogram, int32_t *slicer_mean_value)
{
    capi_ffe_slicer_t ffe_slicer;    
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    return_result_t return_result = RR_SUCCESS;
    capi_phy_info_t lw_phy;
        
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                return_result = _plp_millenio_lw_get_ffe_slicer_histogram(&lw_phy, capmem_count, lw_slicer_histogram);
                if (return_result != RR_SUCCESS)
                    return return_result;

                _plp_millenio_lw_get_ffe_slicer_mean_value(&lw_phy, lw_slicer_histogram, &ffe_slicer);
                memcpy(slicer_mean_value, ffe_slicer.slicer_mean_value, sizeof(int32_t)*4);
                return RR_SUCCESS;
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return return_result;   
    
}


/**
 * @brief      plp_millenio_lw_internal_enable_capture_memory(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
 * @details    This API is used to enable memory capture
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : enable capture (1) or disable capture (0) .
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_enable_capture_memory(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    return_result_t return_result = RR_SUCCESS;
    capi_phy_info_t lw_phy;
        
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                hsip_wr_field_(&lw_phy, RX_RX_CLOCK_CONTROL_2, RXG_CM_CLK_EN, ((enable==CAPI_ENABLE)?1:0));
                hsip_wr_field_(&lw_phy, RX_RX_RESET_CONTROL_2, RXG_CM_RST, ((enable==CAPI_ENABLE)?0:1));
                hsip_wr_field_(&lw_phy, EQ_LMS_CTRL_0, CAPTURE_MEMORY_EN, ((enable==CAPI_ENABLE)?1:0));
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return return_result;   
}

/**
 * @brief      plp_millenio_lw_internal_dump_capture_memory(capi_phy_info_t* phy_info_ptr, uint8_t src_sel, int8_t* cm_ptr)
 * @details    This API is used to dump memory capture
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : enable capture (1) or disable capture (0) .
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_dump_capture_memory(capi_phy_info_t* phy_info_ptr, uint8_t src_sel, int8_t* cm_ptr)
{
    uint8_t lane_index, idx;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    return_result_t return_result = RR_SUCCESS;
    capi_phy_info_t lw_phy;
    uint32_t rd_32val;

    if(cm_ptr==NULL)
        return RR_ERROR;
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                hsip_wr_field_(&lw_phy, CAPMEM_CM_CTRL, FRM_CAP_EN, 0);
                hsip_wr_field_(&lw_phy, CAPMEM_CM_CTRL, CAP_EN, 0);
                hsip_wr_field_(&lw_phy, CAPMEM_CM_CFG, SAMP_LEN, 683);
                hsip_wr_field_(&lw_phy, CAPMEM_CM_CFG, FRM_MODE, 0x11);
                hsip_wr_field_(&lw_phy, CAPMEM_CM_CFG, SRC_SEL, src_sel);
                hsip_wr_field_(&lw_phy, CAPMEM_CM_CTRL, CAP_EN, 1);
                hsip_wr_field_(&lw_phy, CAPMEM_CM_CTRL, FRM_CAP_EN, 1);

                for (idx = 0; idx < 144; idx++) {
                    ERR_HSIP(rd_32val = hsip_rd_reg_(&lw_phy, CAPMEM_CM_DATA));
                    cm_ptr[idx * 4] = (int8_t)(rd_32val & 0xFF);
                    cm_ptr[idx * 4 + 1] = (int8_t)((rd_32val >> 8) & 0xFF);
                    cm_ptr[idx * 4 + 2] = (int8_t)((rd_32val >> 16) & 0xFF);
                    cm_ptr[idx * 4 + 3] = (int8_t)((rd_32val >> 24) & 0xFF);
                }
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return return_result;   
}

/**
 * @brief      plp_millenio_lw_internal_get_phase_error(capi_phy_info_t* phy_info_ptr, int16_t *phs_err_ptr)
 * @details    This API is used to get phase error
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : enable capture (1) or disable capture (0) .
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_get_phase_error(capi_phy_info_t* phy_info_ptr, int16_t *phs_err_ptr)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    return_result_t return_result = RR_SUCCESS;
    capi_phy_info_t lw_phy;
    
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                hsip_wr_field_(&lw_phy, CDR_MD_CDR_PMD_CONTROL1_REG, DEBUG_LATCH, 0x1);
                hsip_wr_field_(&lw_phy, CDR_MD_CDR_PMD_CONTROL1_REG, DEBUG_LATCH, 0x0);
                ERR_HSIP((*phs_err_ptr) =  (int16_t)hsip_rd_field_(&lw_phy, CDR_MD_CDR_PMD_STAT5_REG, DBG_TOTAL_PH_ERR_VAL_LSB));
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return return_result;   
}


/**
 * @brief      plp_millenio_lw_internal_get_mse(capi_phy_info_t* phy_info_ptr, uint8_t lvl, uint32_t *mse_ptr)
 * @details    This API is used to read MSE value
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  lvl : SNR level.
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_get_mse(capi_phy_info_t* phy_info_ptr, uint8_t lvl, uint32_t *mse_ptr)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    return_result_t return_result = RR_SUCCESS;
    capi_phy_info_t lw_phy;
        
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                hsip_wr_field_(phy_info_ptr, EQ_EQ_MSE_CTRL_0, MSE_STROBE, 0);
                hsip_wr_field_(phy_info_ptr, EQ_EQ_MSE_CTRL_0, MSE_STROBE, 1);
                hsip_wr_field_(phy_info_ptr, EQ_EQ_MSE_CTRL_1, MSE_LV, lvl);

                ERR_HSIP((*mse_ptr) = (uint32_t)hsip_rd_reg_(phy_info_ptr, EQ_SLICE_SLICE_MSE_STAT_1));
                ERR_HSIP((*mse_ptr) = (((*mse_ptr) << 16) | hsip_rd_reg_(phy_info_ptr, EQ_SLICE_SLICE_MSE_STAT_0)));
    
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return return_result; 
}
