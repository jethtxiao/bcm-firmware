/**
 *
 * @file    capi_kp4.h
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
#ifndef CAPI_KP4_H
#define CAPI_KP4_H

#ifdef __cplusplus
extern "C" {
#endif

return_result_t plp_millenio_kp4_get_fec_info(capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr, capi_port_entry_t* port_entry_ptr, uint8_t pwrdn);

return_result_t plp_millenio_kp4_fec_stat_init (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode);

return_result_t plp_millenio_kp4_fec_stat_deinit (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode);

return_result_t plp_millenio_kp4_fec_stat_clear (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode);

void plp_millenio_kp4_prbs_calculate_ber(capi_fec_dump_status_t *fec_dump_status, uint8_t display_error_proj);

#ifdef __cplusplus
}
#endif

#endif
