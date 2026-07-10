/**
 *
 * @file    capi_diag.h
 * @author  Firmware Team
 * @date     12/01/2016
 * @version 1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   this file includes cHAL function implementation.
 *
 * @section
 *
 */
#ifndef CAPI_DIAG_H
#define CAPI_DIAG_H

#ifdef __cplusplus
extern "C" {
#endif

return_result_t _plp_millenio_capi_dump_registers(capi_phy_info_t* phy_info_ptr, FILE* dump_handler);

return_result_t _plp_millenio_capi_dump_fw_profiles(capi_phy_info_t* phy_info_ptr, FILE* dump_handler);

return_result_t _plp_millenio_capi_dump_fw_traces(capi_phy_info_t* phy_info_ptr, FILE* dump_handler);

return_result_t plp_millenio_util_display_chip_config(capi_phy_info_t* phy_info_ptr);

#ifdef __cplusplus
}
#endif

#endif
