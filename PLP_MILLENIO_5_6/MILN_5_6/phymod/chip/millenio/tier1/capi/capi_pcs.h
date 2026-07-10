/**
 *
 * @file    capi_pcs.h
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
#ifndef CAPI_PCS_H
#define CAPI_PCS_H

#ifdef __cplusplus
extern "C" {
#endif

return_result_t plp_millenio_pcs_get_pcsrx_info (capi_phy_info_t* phy_info_ptr, capi_pcs_dump_status_t* capi_pcs_dump_status_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode);

#ifdef __cplusplus
}
#endif

#endif
