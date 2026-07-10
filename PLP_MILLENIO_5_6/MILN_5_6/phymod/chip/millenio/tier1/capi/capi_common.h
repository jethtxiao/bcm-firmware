/**
 *
 * @file    capi_common.h
 * @author  Firmware Team
 * @date      02/01/2017
 * @version   0.2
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

/** @file capi_common.h
 *  cAPI prototype definition
 */

#ifndef CAPI_COMMON_H
#define CAPI_COMMON_H

#ifndef EXCLUDE_STD_HEADERS
#include <stdio.h>
#endif

#include "type_defns.h"
#include "common_def.h"
#include "capi_port_mode.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __linux
#ifndef __KERNEL__
#include <math.h>
#endif /* #ifndef __KERNEL__ */

#endif


#ifdef __linux
#define CAPI_DEBUG_PRINTF plp_millenio_capi_printf
#else
#define CAPI_DEBUG_PRINTF printf
#endif
int plp_millenio_capi_printf(const char * format, ...);

#ifndef __linux
#ifdef DLL_PROJECT
#define PHYMOD_DIAG_OUT(stuff_)     logger_write_direc stuff_ ;
#else
#define PHYMOD_DIAG_OUT(stuff_)     printf stuff_ ;
#endif
#endif

#define PRINT_ERR_RETURN(expr)  \
    do  { \
        int __hsip_err; \
        *(__HSIP_ERR) = 0; \
        PHYMOD_DIAG_OUT(expr); \
        if (*(__HSIP_ERR) != 0) \
            {   return  RR_ERROR_MDIO; }\
        (void)__hsip_err; \
    }   while(0)

#define PRINT_DIAG_OUT(expr)  \
    do  { \
        int __hsip_err; \
        *(__HSIP_ERR) = 0; \
        PHYMOD_DIAG_OUT(expr); \
        (void)__hsip_err; \
    }   while(0)


#ifdef __linux
#ifndef boolean
#define boolean unsigned char
#endif
#endif

/**
 * The enumeration of Transceiver Mode
 */
typedef enum capi_trans_mode_e {
    TRANS_MODE_DUPLEX, /*!< Duplex mode */
    TRANS_MODE_RX, /*!< Rx mode */
    TRANS_MODE_TX /*!< Tx mode */
} capi_trans_mode_t; /*!< Transceiver mode type */


/**
 * The union used for the lanes masks
 */
typedef union lane_mask_u{
    uint16_t mask; /*!< lane masks */

    struct {
#ifdef CAPI_IS_BIG_ENDIAN
        uint16_t lane15 : 1; /*!< Lane 15 */
        uint16_t lane14 : 1; /*!< Lane 14 */
        uint16_t lane13 : 1; /*!< Lane 13 */
        uint16_t lane12 : 1; /*!< Lane 12 */
        uint16_t lane11 : 1; /*!< Lane 11 */
        uint16_t lane10 : 1; /*!< Lane 10 */
        uint16_t lane9 : 1; /*!< Lane 9 */
        uint16_t lane8 : 1; /*!< Lane 8 */
        uint16_t lane7 : 1; /*!< Lane 7 */
        uint16_t lane6 : 1; /*!< Lane 6 */
        uint16_t lane5 : 1; /*!< Lane 5 */
        uint16_t lane4 : 1; /*!< Lane 4 */
        uint16_t lane3 : 1; /*!< Lane 3 */
        uint16_t lane2 : 1; /*!< Lane 2 */
        uint16_t lane1 : 1; /*!< Lane 1 */
        uint16_t lane0 : 1; /*!< Lane 0 */
#else /* CAPI_IS_LITTLE_ENDIAN */
        uint16_t lane0 : 1; /*!< Lane 0 */
        uint16_t lane1 : 1; /*!< Lane 1 */
        uint16_t lane2 : 1; /*!< Lane 2 */
        uint16_t lane3 : 1; /*!< Lane 3 */
        uint16_t lane4 : 1; /*!< Lane 4 */
        uint16_t lane5 : 1; /*!< Lane 5 */
        uint16_t lane6 : 1; /*!< Lane 6 */
        uint16_t lane7 : 1; /*!< Lane 7 */
        uint16_t lane8 : 1; /*!< Lane 8 */
        uint16_t lane9 : 1; /*!< Lane 9 */
        uint16_t lane10 : 1; /*!< Lane 10 */
        uint16_t lane11 : 1; /*!< Lane 11 */
        uint16_t lane12 : 1; /*!< Lane 12 */
        uint16_t lane13 : 1; /*!< Lane 13 */
        uint16_t lane14 : 1; /*!< Lane 14 */
        uint16_t lane15 : 1; /*!< Lane 15 */
#endif
    } is;

} capi_lane_mask_t; /*!< Lane Mask type */

/**
 * The structure of function mode configuration
 */
typedef struct func_mode_conf_e {
    capi_lane_mask_t client_side_lane; /*!<  Client side lane mask */
    capi_modulation_t clinet_modul_mode; /*!<  Client side modulation mode */

    capi_lane_mask_t line_side_lane; /*!< Line side lane mask */
    capi_modulation_t line_modul_mode; /*!< Line side modulation mode */

} capi_func_mode_conf_t; /*!< Function Mode Configuration type */

uint8_t plp_millenio_capi_util_get_prtad(phy_info_t* phy_info_ptr, core_ip_t core_ip, uint8_t lane_index);
void plp_millenio_capi_util_get_client_phy_info(phy_info_t* capi_phy_info_ptr,
                                   phy_info_t* phy_info_ptr,
                                   uint8_t     lane_index);
void plp_millenio_capi_util_get_lw_phy_info(phy_info_t* capi_phy_info_ptr,
                               phy_info_t* phy_info_ptr,
                               uint8_t     lane_index);
/**< returns true if the phy_info has valid chip id */
bool     plp_millenio_has_valid_chip_id(phy_info_t* phy_info_ptr);
/**< returns corresponding package id for the given chip id */
uint32_t plp_millenio_chip_id_to_package_id(uint32_t chip_id);

#ifdef __cplusplus
}
#endif


#endif /**< CAPI_COMMON_H*/
