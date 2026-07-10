/**
 *
 * @file    capi_platform_adaptor.h
 * @author  Firmware Team
 * @date      06/24/2017
 * @version   0.1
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

#ifndef CAPI_PLATFORM_ADAPTOR_H
#define CAPI_PLATFORM_ADAPTOR_H

#ifdef __cplusplus
extern "C" {
#endif


#ifdef __linux

#include "../millenio_reg_access.h"

#define CAPI_DELAY_MS(ms)   plp_millenio_delay_ms(ms)
#ifndef CAPI_DEBUG_PRINTF
#define CAPI_DEBUG_PRINTF plp_millenio_capi_printf
#endif

#elif _WIN32

#include "logger.h"
#define CAPI_DELAY_MS(ms)   Sleep(ms)

/*#ifndef CAPI_DEBUG_PRINTF
#ifndef CAPI_WIN_NO_PRINT
#define CAPI_DEBUG_PRINTF dprintf
#else
#define CAPI_DEBUG_PRINTF plp_millenio_capi_printf
#endif
#endif*/

#else

#define CAPI_DELAY_MS(ms)
#define CAPI_DEBUG_PRINTF printf   

#endif

#ifdef _WIN32

#define capi_wr_reg_(bbAddr, REG, value, port) (wr_reg_(bbAddr, REG, value, ((capi_phy_info_t*)port)->phy_id))
#define capi_rd_reg_(bbAddr, REG, port) (rd_reg_(bbAddr, REG, ((capi_phy_info_t*)port)->phy_id))
#define capi_wr_field_(bbAddr, REG, FIELD, value, port) (writereg32field(((bbAddr) + (REG)), REG##_##FIELD##_SHIFT, REG##_##FIELD##_MASK, value, ((capi_phy_info_t*)port)->phy_id))
#define capi_rd_field_(bbAddr, REG, FIELD, port) (readreg32field(((bbAddr) + (REG)), REG##_##FIELD##_SHIFT, REG##_##FIELD##_MASK, ((capi_phy_info_t*)port)->phy_id))

#else

#define capi_wr_reg_ wr_reg_
#define capi_rd_reg_ rd_reg_
#define capi_wr_field_ wr_field_
#define capi_rd_field_ rd_field_

#endif

#ifdef __cplusplus
}
#endif

#endif /**< CAPI_PLATFORM_ADAPTOR_H*/
