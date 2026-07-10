/**
 * @file     capi_rclk.h
 * @author   FW Team
 * @date     09-26-2018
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
#ifndef CAPI_RCLK_H
#define CAPI_RCLK_H

#include "capi.h"

/**
 * @brief  uint8_t rclk_get_laneid_from_mask(uint16_t lane_mask)
 * @detail - this routine take the lane mask and return lane number
 *
 * @public  : no
 * @private : yes - intenal used only
 *
 * @param[in] lane: lane mask
 * @return : lane number
 */
uint8_t plp_millenio_get_laneid_from_mask(uint16_t lane_mask);
return_result_t plp_millenio_rclk_p0 (phy_info_t* capi_phy_ptr, capi_rclk_cfg_t* recclk_ptr );
return_result_t plp_millenio_rclk_p1 (phy_info_t* capi_phy_ptr, capi_rclk_cfg_t* recclk_ptr );
return_result_t plp_millenio_rclk_p2 (phy_info_t* capi_phy_ptr, capi_rclk_cfg_t* recclk_ptr );
return_result_t plp_millenio_rclk_p0_squelch (phy_info_t* capi_phy_ptr, capi_squelch_rclk_cfg_t* recclk_ptr );
return_result_t plp_millenio_rclk_p1_squelch (phy_info_t* capi_phy_ptr, capi_squelch_rclk_cfg_t* recclk_ptr );
return_result_t plp_millenio_rclk_p2_squelch (phy_info_t* capi_phy_ptr, capi_squelch_rclk_cfg_t* recclk_ptr );

#endif
