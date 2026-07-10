/**
 *
 * @file    chal_clk_ovrd.h
 * @author  Firmware Team
 * @date    09/5/2018
 * @version 1.0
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
#include "regs_common.h"
#include "capi.h"

/**
* Use QUAD_SLV01_TOP_1_REGS / QUAD_SLV01_TOP_0_REGS for base_addr
*/
return_result_t plp_millenio_chal_clkovrd_clrcv_clk66_enable (const phy_info_t* phy_info_ptr, uint8_t bndl_mask, uint8_t enable);


/**
* Use QUAD_SLV01_TOP_1_REGS / QUAD_SLV01_TOP_0_REGS for base_addr
*/
return_result_t plp_millenio_chal_clkovrd_litmt_clk66_enable (const phy_info_t* phy_info_ptr, uint8_t bndl_mask, uint8_t enable);


/**
* Use QUAD_SLV01_TOP_1_REGS / QUAD_SLV01_TOP_0_REGS for base_addr
*/
return_result_t plp_millenio_chal_clkovrd_cltmt_clk66_enable (const phy_info_t* phy_info_ptr, uint8_t bndl_mask, uint8_t enable);


/**
* Use QUAD_SLV01_TOP_1_REGS / QUAD_SLV01_TOP_0_REGS for base_addr
*/
return_result_t plp_millenio_chal_clkovrd_lircv_clk66_enable (const phy_info_t* phy_info_ptr, uint8_t bndl_mask, uint8_t enable);


/**
* Use QUAD_SLV01_TOP_1_REGS / QUAD_SLV01_TOP_0_REGS for base_addr
*/
return_result_t plp_millenio_chal_clkovrd_muxswitch_clk66_muxsel (const phy_info_t* phy_info_ptr, uint8_t bndl_mask, capi_function_mode_t func_mode, uint8_t enable);


/**
* Use QUAD_SLV01_TOP_1_REGS / QUAD_SLV01_TOP_0_REGS for base_addr
*/
return_result_t plp_millenio_chal_clkovrd_premux_clk66_enable (const phy_info_t* phy_info_ptr, uint8_t inst, uint8_t bndl_mask, uint8_t enable);
