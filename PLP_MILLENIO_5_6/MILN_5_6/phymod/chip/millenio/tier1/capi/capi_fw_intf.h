/**
 *
 * @file    capi_fw_intf.h
 * @author  Firmware Team
 * @date	12/28/2017
 * @version	0.1
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief	this file contains the definitions of CAPI-firmware interface
 *
 * @section	description
 * 
 */

/** @file capi_fw_intf.h
 *  This file contains definitions of CAPI-FW interface
 */

#ifndef CAPI_FW_INTF_H
#define CAPI_FW_INTF_H

#include "common_def.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Same as phy_info_t
 */
typedef phy_info_t capi_phy_info_t;

/**
 * The enumeration of user command
 */
typedef enum capi_fw_cmd_e {
    CAPI_FW_CMD_SET_ALL_MODES = 0x0, /**< Set All Modes (Apply globally, Set lane, Blackhawk and line modes together) */
    CAPI_FW_CMD_SET_PER_PLL_MODES = 0x1, /**< Set All Modes (Apply globally, apply on per PLL range, such as: lane0 & lane1; lane2 & lane3*/
    /*CAPI_FW_CMD_SET_LANE_MODE = 0x2,*/ /**< Set Lane Mode (Apply globally) */
    CAPI_FW_CMD_SET_BLACKHAWK_MODE = 0x3, /**< Set Blackhawk Mode (Apply only to Blackhawk Side) */
    CAPI_FW_CMD_SET_LINE_MODE = 0x4, /**< Set Line Mode (Apply only to Line side) */

    /*CAPI_FW_CMD_ASSERT_GLOBAL_LANE_RESET = 0x5,*/ /**< Assert Global Lane Reset (Apply globally)  */
    /*CAPI_FW_CMD_RELEASE_GLOBAL_LANE_RESET = 0x6,*/ /**< Release Global Lane Reset (Apply globally) */
    CAPI_FW_CMD_ASSERT_RESET_BLACKHAWK_LANE = 0x7, /**< Assert Reset Blackhawk Lane (Rx & Tx) */
    CAPI_FW_CMD_RELEASE_RESET_BLACKHAWK_LANE = 0x8, /**< Release Reset Blackhawk Lane (Rx & Tx) */
    CAPI_FW_CMD_ASSERT_RESET_LINE_LANE = 0x9, /**< Assert Reset Line Lane (Rx & Tx) */
    CAPI_FW_CMD_RELEASE_RESET_LINE_LANE = 0xA, /**< Release Reset Line Lane (Rx & Tx) */

    CAPI_FW_CMD_READ_STATUS_BLACKHAWK_LANE = 0xB, /**< Read Status Blackhawk Lane (LOS, CDR Lock, PLL Lock, SW State) */
    CAPI_FW_CMD_READ_STATUS_LINE_LANE = 0xC, /**< Read Status Line Lane (LOS, CDR Lock, PLL Lock, SW State) */

    CAPI_FW_CMD_SUSPEND_LINE_LANE_INGRESS = 0xD,
    CAPI_FW_CMD_RESUME_LINE_LANE_INGRESS = 0xE,
    CAPI_FW_CMD_SUSPEND_LINE_LANE_EGRESS = 0xF,
    CAPI_FW_CMD_RESUME_LINE_LANE_EGRESS = 0x10,
    /*CAPI_FW_CMD_SUSPEND_DUAL_WRAPPER_INGRESS = 0x11, */
    /*CAPI_FW_CMD_RESUME_DUAL_WRAPPER_INGRESS = 0x12, */
    /*CAPI_FW_CMD_SUSPEND_DUAL_WRAPPER_EGRESS = 0x13, */
    /*CAPI_FW_CMD_RESUME_DUAL_WRAPPER_EGRESS = 0x14, */
    CAPI_FW_CMD_SUSPEND_BH_LANE_INGRESS = 0x15,
    CAPI_FW_CMD_RESUME_BH_LANE_INGRESS = 0x16,
    CAPI_FW_CMD_SUSPEND_BH_LANE_EGRESS = 0x17,
    CAPI_FW_CMD_RESUME_BH_LANE_EGRESS = 0x18,

    CAPI_FW_CMD_ENABLE_LW_BH_IGNORE_FAULT = 0x19,
    CAPI_FW_CMD_ENABLE_BH_IGNORE_FAULT = 0x20,
    CAPI_FW_CMD_ENABLE_LW_IGNORE_FAULT = 0x21,

    CAPI_FW_CMD_DISABLE_LW_BH_IGNORE_FAULT = 0x22,
    CAPI_FW_CMD_DISABLE_BH_IGNORE_FAULT = 0x23,
    CAPI_FW_CMD_DISABLE_LW_IGNORE_FAULT = 0x24,

    /*CAPI_FW_CMD_SET_JFEC_INGRESS_MODE = 0x25, */
    /*CAPI_FW_CMD_SET_JFEC_EGRESS_MODE = 0x26, */
    /*CAPI_FW_CMD_READ_JFEC_INGRESS_PRBS = 0x27, */
    /*CAPI_FW_CMD_READ_JFEC_EGRESS_PRBS = 0x28, */

    /*CAPI_FW_CMD_SET_KP4_CONFIG = 0x29, */
    /*CAPI_FW_CMD_SET_JFEC_INGRESS_PRBS_GEN = 0x2A, */
    /*CAPI_FW_CMD_SET_JFEC_EGRESS_PRBS_GEN = 0x2B, */
    /*CAPI_FW_CMD_SET_JFEC_INGRESS_PRBS_MON = 0x2C, */
    /*CAPI_FW_CMD_SET_JFEC_EGRESS_PRBS_MON = 0x2D, */

    CAPI_FW_CMD_GET_LW_STICKY_STATUS = 0x2E,

    CAPI_FW_CMD_SET_PORT_FUNC_MODE = 0x30,
    CAPI_FW_CMD_ADD_PORT = 0x31,
    CAPI_FW_CMD_DROP_PORT = 0x32,
    CAPI_FW_CMD_DROP_ALL_PORTS = 0x33,
    CAPI_FW_CMD_ASSERT_PORT_RESET = 0x34,
    CAPI_FW_CMD_RELEASE_PORT_RESET = 0x35,
    CAPI_FW_CMD_ASSERT_PORT_POWER_DOWN = 0x36,
    CAPI_FW_CMD_RELEASE_PORT_POWER_DOWN = 0x37,
    CAPI_FW_CMD_GET_PORT = 0x38,
    CAPI_FW_CMD_ADD_PORT_LPM = 0x39,
    CAPI_FW_CMD_ENABLE_PATT_GEN = 0x3A,
    CAPI_FW_CMD_DISABLE_PATT_GEN = 0x3B,
    CAPI_FW_CMD_OVERRIDE_FEC = 0x3C,
    CAPI_FW_CMD_LAST_CMD
} capi_fw_cmd_t; /**< FW-CAPI lane command type */

#ifdef __cplusplus
}
#endif

#endif /**< CAPI_FW_INTF_H  */
