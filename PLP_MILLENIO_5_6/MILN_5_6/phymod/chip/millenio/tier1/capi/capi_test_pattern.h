/**
 * @file     capi_test_pattern.h
 * @author   FW Team
 * @date     09-17-2018
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   Test pattern generation implementation for line and client side
 *
 * @section
 * 
 */
#ifndef CAPI_TEST_PATTERN_H
#define CAPI_TEST_PATTERN_H

#include "capi.h"

/**
 * @brief      plp_millenio_line_util_set_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
 * @details    Enable or Disable SSPRQ, QPRBS13 test pattern on line side
 *
 * @param      phy_info_ptr : phy info containing port
 * @param      patt_cfg_ptr : test pattern configuration
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_line_util_set_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr);

/**
 * @brief      plp_millenio_line_util_get_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
 * @details    Get test pattern enable config status
 *
 * @param      phy_info_ptr : containing phy_id, lane_mask and core_ip
 * @param      patt_cfg_ptr : enable status and type will be set
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_line_util_get_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr);

/**
 * @brief      plp_millenio_client_util_set_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
 * @details    test pattern enable for client
 *
 * @param      phy_info_ptr : phy info contains phy_id, base_address
 * @param      patt_cfg_ptr : pattern config input
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_client_util_set_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr);

/**
 * @brief      plp_millenio_client_util_get_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
 * @details    Get client test pattern config status
 *
 * @param      phy_info_ptr : phy_info containing phy_id, lane_mask and core_ip
 * @param      patt_cfg_ptr : enable status and type will be set
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_client_util_get_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr);

#endif /* ifndef CAPI_TEST_PATTERN_H */
