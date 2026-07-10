/**
 *
 * @file    capi_client_internal.c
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
#include "capi_cmd_intf.h"
#include "capi_client.h"
#include "capi_log.h"
#include "capi_client_internal.h"



/**
 * @brief      bh_internal_set_txpi_ppm_overrid(capi_phy_info_t* phy_info_ptr, lane_txpi_override_t txpi_ovrd)
 * @details    This API is used to config to BH PPM offset value to the txPI integ override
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
return_result_t plp_millenio_bh_internal_set_txpi_ppm_override(capi_phy_info_t* phy_info_ptr, lane_txpi_override_t txpi_ovrd)
{
    uint8_t lane_index;
    capi_phy_info_t cl_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    int16_t ovrd_val;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
                 plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &cl_phy, lane_index);
                ovrd_val = (int16_t)(txpi_ovrd.ppm * 10.485);
     
                /*program PPM offset value to the txPI integ override*/
                if (txpi_ovrd.txpi_override_en) {
                    hsip_wr_field_(&cl_phy, TX_PI_MILLENIO_TX_PI_CONTROL_1, TX_PI_FREQ_OVERRIDE_VAL, ovrd_val & 0xFFFE);
                }
                hsip_wr_field_(&cl_phy, TX_PI_MILLENIO_TX_PI_CONTROL_0, TX_PI_FREQ_OVERRIDE_EN,  txpi_ovrd.txpi_override_en);
                /*turn on LW TXPI bit*/
                if (txpi_ovrd.txpi_override_en) {
                    hsip_wr_field_(&cl_phy, TX_PI_MILLENIO_TX_PI_CONTROL_0, TX_PI_EN, 1);
                }
            } else {
				return RR_ERROR_FEATURE_NOT_SUPPORTED;
            }
        }
    }

    return (RR_SUCCESS);
}


/**
 * @brief      plp_millenio_client_internal_set_tx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
 * @details    This API is used to squelch or unsquelch client transmit
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : squelch (1) or unsquelch (0) for client transmit.
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_internal_set_tx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_lane_ctrl_info_t capi_ctrl;
    return_result_t return_result = RR_SUCCESS;
    
    capi_ctrl.lane_ctrl = (enable==CAPI_ENABLE) ? LANE_SQUELCH_ON : LANE_SQUELCH_OFF;
    capi_ctrl.direction = DIR_INGRESS;
    
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            return_result = plp_millenio_client_set_lane_ctrl_info(phy_info_ptr, &capi_ctrl);
            if (return_result) {
                CAPI_LOG_ERROR("client_set_tx_squelch %s failed for lane_index=%d \n", ((enable==CAPI_ENABLE)?"SQUELCH_ON":"SQUELCH_OFF"), lane_index);
                return return_result;
            }
        }
    }
    return RR_SUCCESS;   
}


/**
 * @brief      plp_millenio_client_internal_set_rx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
 * @details    This API is used to squelch or unsquelch client receive
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : squelch (1) or unsquelch (0) for client receive.
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_internal_set_rx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_lane_ctrl_info_t capi_ctrl;
    return_result_t return_result = RR_SUCCESS;
    
    capi_ctrl.lane_ctrl = (enable==CAPI_ENABLE) ? LANE_SQUELCH_ON : LANE_SQUELCH_OFF;
    capi_ctrl.direction = DIR_EGRESS;
    
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            return_result = plp_millenio_client_set_lane_ctrl_info(phy_info_ptr, &capi_ctrl);
            if (return_result) {
                CAPI_LOG_ERROR("client_set_rx_squelch %s failed for lane_index=%d \n", ((enable==CAPI_ENABLE)?"SQUELCH_ON":"SQUELCH_OFF"), lane_index);
                return return_result;
            }
        }
    }
    return RR_SUCCESS;   
}

