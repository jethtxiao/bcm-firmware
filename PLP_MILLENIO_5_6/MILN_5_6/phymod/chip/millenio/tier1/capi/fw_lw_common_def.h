/**
  *
  * @file   fw_lw_common_def.h
  * @author Lily
  * @date	12/19/2016
  * @version 1.0
  *
  * @property	 $ Copyright: (c) 2020 Broadcom All Rights Reserved $
  *     No portions of this material may be reproduced in any form without the
  *     written permission of: 
  *                Broadcom Inc
  *                1320 Ridder Park Drive
  *                San Jose, California 95131
  *                United States
  * All information contained in this document/file is Broadcom Limit company
  * private proprietary, trade secret, and remains the property of Broadcom
  * Limited. The intellectual and technical concepts contained herein are
  * proprietary to Broadcom and may be covered by U.S. and Foreign Patents,
  * patents in process, and are protected by trade secret or copyright law.
  * Dissemination of this information or reproduction of this material is strictly
  * forbidden unless prior written permission is obtained from Bloadcom Limited.
  *
  * @brief this file is generated for the post-processing for special case in RDB file
  *
  * @section
  * 
  */

#ifndef FW_LW_COMMON_DEF_H
#define FW_LW_COMMON_DEF_H

#ifdef __cplusplus
extern "C" {
#endif

#define G_C_PORT 0
#define LW_END_STATE 0xFF
#define LW_PPM_CONVERGE_TIMER  200  /*200ms*/

/*****************************************************************************
 *
 * Definition -- enum, structure
 *
******************************************************************************/

#define LW_LANE_NUM 4
#define LW_PLL_NUM 2
#define LW_PLL_LANE_NUM (LW_LANE_NUM/LW_PLL_NUM)

#define MAX_TAP_NUM 24
#define EQ_MSE_ALL_LVL 7

#define MAX_PORT 8

typedef enum {

    OPTICAL = 0,

    COPPER = 1
} channel_mode_e;

typedef enum {
    NRZ = 0,
    PAM4
} modulation_type_e;

typedef enum {
    REGULAR_MODE_EN = 0,
    EXTENDED_MODE_EN,
} extd_mode_e;
/*****************************************************************************
 *
 * Definition -- enum, structure
 *
******************************************************************************/

#ifdef __cplusplus
}
#endif

#endif /**< FW_LW_COMMON_DEF_H*/
