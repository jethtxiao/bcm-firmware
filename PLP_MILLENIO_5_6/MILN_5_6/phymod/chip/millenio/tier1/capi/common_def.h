/****************************************************************************
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
****************************************************************************/

/**
 *       Millenio chip common header file
 *
 * @file common_def.h
 * @author $Id$
 * @date 12-4-2017
 * @brief This file includes common type defines
 */

#ifndef COMMON_DEF_H
#define COMMON_DEF_H

#include "type_defns.h"
#ifdef __cplusplus
extern "C" {
#endif

#ifdef CAPI_FLOATING_POINT_DISABLED
#define CAPI_DOUBLE int
#define CAPI_FLOAT int
#define double undefined
#define float undefined
#else
#define CAPI_DOUBLE double
#define CAPI_FLOAT float
#endif /* CAPI_FLOATING_POINT */


/**
 * The enumeration of Core IPs
 */
typedef enum core_ip_e {
    CORE_IP_ALL = 0,         /*!< Core IP ALL*/
    CORE_IP_DW,              /*!< Core IP Dual Wrapper */
    CORE_IP_LW,              /*!< Core IP Line Wrapper */
    CORE_IP_CLIENT,          /*!< Core IP SerDes */
    CORE_IP_PCS_RCV,         /*!< Core IP PCS Receive */
    CORE_IP_PCS_TMT,         /*!< Core IP PCS Transmit */
    CORE_IP_AM_LOCK_DSKW,    /*!< Core IP AM Lock Deskew */
    CORE_IP_KP4_KR4_FEC_DEC, /*!< Core IP KP4, KR4 Encoder Decoder */
    CORE_IP_DGBOX,           /*!< Core IP DGBOX */
    CORE_IP_XDEC_200G,       /*!< Core IP XDEC 200G */
    CORE_IP_XDEC,            /*!< Core IP XDEC */
    CORE_IP_FEC_ENC_TOP,     /*!< Core IP FEC Encoder */
    CORE_IP_FEC_DEC_TOP,     /*!< Core IP FEC Decoder */
    CORE_IP_PCS_PREMUX,      /*!< Core IP PCS Premux */
    CORE_IP_PCS_POSTMUX,     /*!< Core IP PCS Postmux */
    CORE_IP_PCS_DMUX_ING,    /*!< Core IP PCS Demux Ingress */
    CORE_IP_TX_LNWRAP,       /*!< Core IP TX LANE WRAPPER */
    CORE_IP_RX_LNWRAP,       /*!< Core IP RX LANE WRAPPER */
    CORE_IP_FECENC_DMUX_ING, /*!< Core IP FEC Encoder Demux Ingress */
    CORE_IP_QUAD_SLV01,      /*!< Quad based registers */
    CORE_IP_SLV2,            /*!< OCTAL_TOP_REGS */
    CORE_IP_PEN_CFG          /*!< Port Enabler */
} core_ip_t; /*!< Core IP type */

/**
 * A structure to represent Phy information
 */
typedef struct phy_info_s {
    uint32_t phy_id; /**< This element identifies the Phy Id */
    core_ip_t core_ip; /**< This element identifies the core IP (FW, LW, DW, etc. ) */
    uint32_t lane_mask; /**< This element identifiesspecific lanes bitmap: */
    /**< Represents the Lane mapping of a port */
    /**< LSB Bit 0 represents lane 0 */
    /**< LSB Bit 1 represents lane 1 */
    /**< Fore instance: */
    /**< 0x3 represents lane 0 and 1 */
    /**< 0xF represents lane 0 to lane 3 */
    void* ref_ptr; /**< Courtesy pointer for the API client to use */
    uint32_t base_addr; /**< This element identifies the register's base address */
    uint32_t chip_id;   /**< When chip ID is populated by upper layer, cAPI functions
                             can use it for enabling chip specific functionality without
                             reading the register (for better performance) */

} phy_info_t; /**< Phy Information Type */

typedef union uint16_u {
    uint16_t words;
    struct {
#ifdef CAPI_IS_BIG_ENDIAN
        uint16_t bit15: 1;    /**< Bit 15 */
        uint16_t bit14: 1;    /**< Bit 14 */
        uint16_t bit13: 1;    /**< Bit 13 */
        uint16_t bit12: 1;    /**< Bit 12 */
        uint16_t bit11: 1;    /**< Bit 11 */
        uint16_t bit10: 1;    /**< Bit 10 */
        uint16_t bit9:  1;    /**< Bit 9 */
        uint16_t bit8:  1;    /**< Bit 8 */
        uint16_t bit7:  1;    /**< Bit 7 */
        uint16_t bit6:  1;    /**< Bit 6 */
        uint16_t bit5:  1;    /**< Bit 5 */
        uint16_t bit4:  1;    /**< Bit 4 */
        uint16_t bit3:  1;    /**< Bit 3 */
        uint16_t bit2:  1;    /**< Bit 2 */
        uint16_t bit1:  1;    /**< Bit 1 */
        uint16_t bit0:  1;    /**< Bit 0 */
#else
        uint16_t bit0:  1;    /**< Bit 0 */
        uint16_t bit1:  1;    /**< Bit 1 */
        uint16_t bit2:  1;    /**< Bit 2 */
        uint16_t bit3:  1;    /**< Bit 3 */
        uint16_t bit4:  1;    /**< Bit 4 */
        uint16_t bit5:  1;    /**< Bit 5 */
        uint16_t bit6:  1;    /**< Bit 6 */
        uint16_t bit7:  1;    /**< Bit 7 */
        uint16_t bit8:  1;    /**< Bit 8 */
        uint16_t bit9:  1;    /**< Bit 9 */
        uint16_t bit10: 1;    /**< Bit 10 */
        uint16_t bit11: 1;    /**< Bit 11 */
        uint16_t bit12: 1;    /**< Bit 12 */
        uint16_t bit13: 1;    /**< Bit 13 */
        uint16_t bit14: 1;    /**< Bit 14 */
        uint16_t bit15: 1;    /**< Bit 15 */
#endif
    } fields;
} uint16_u_t;



#ifdef __cplusplus
}
#endif
#endif /*COMMON_DEF_H*/
