/**
 *
 * @file chal_quad_slv01.h 
 * @author  
 * @date     11/17/2017
 * @version 1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief    brief description of the block source file, sequences/flow/etc.
 *
 * @section
 * 
 */
#ifndef CHAL_QUAD_SLV01_XBAR_H
#define CHAL_QUAD_SLV01_XBAR_H

#ifdef __cplusplus
extern "C" {
#endif

#define XBAR_H815    0x8000
#define XBAR_H914    0x4000
#define XBAR_H1013   0x2000
#define XBAR_H1112   0x1000
#define XBAR_L47     0x0800
#define XBAR_L56     0x0400
#define XBAR_H07     0x0080
#define XBAR_H16     0x0040
#define XBAR_H25     0x0020
#define XBAR_H34     0x0010
#define XBAR_L03     0x0008
#define XBAR_L12     0x0004

#define XBAR_SET    1
#define XBAR_CLR    0

#define IS_LINE_SIDE_XBAR_ENABLED(a) (a & (XBAR_L47|XBAR_L12|XBAR_L03|XBAR_L56))
#define IS_SYSTEM_SIDE_XBAR_ENABLED(a) (a & (XBAR_H25|XBAR_H16|XBAR_H34|XBAR_H07|XBAR_H1112|XBAR_H1013|XBAR_H914|XBAR_H815))

 

/**
 * @brief    return_result_t misc_quad_set_xbar ( phy_info_t* phy_info_ptr, uint16_t xbar_ctrl)
 * @details  this function set cross bar lane swap  
 * @property
 * @public
 * @private
 * @example
 *
 * @param    phy_info_ptr: phy info pointer
 * @param    xbar_ctrl[15:0]:
 * bit15 : XBAR_H815  = 1 to swap
 * bit14 : XBAR_H914  = 1 to swap
 * bit13 : XBAR_H1013 = 1 to swap
 * bit12 : XBAR_H1112 = 1 to swap
 * bit11 : XBAR_L47   = 1 to swap
 * bit10 : XBAR_L56   = 1 to swap
 * bit9  : reserved
 * bit8  : reserved
 *
 * bit7  : XBAR_H07   = 1 to swap
 * bit6  : XBAR_H16   = 1 to swap
 * bit5  : XBAR_H25   = 1 to swap
 * bit4  : XBAR_H34   = 1 to swap
 * bit3  : reserved
 * bit2  : reserved
 * bit1  : XBAR_L03   = 1 to swap
 * bit0  : XBAR_L12   = 1 to swap
 * @return   return_result_t
 */
return_result_t misc_quad_set_xbar ( phy_info_t* phy_info_ptr, uint16_t xbar_ctrl);


#ifdef __cplusplus
}
#endif

#endif
