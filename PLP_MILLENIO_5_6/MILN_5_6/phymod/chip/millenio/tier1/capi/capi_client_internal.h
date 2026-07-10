/**
 *
 * @file    capi_client_internal.h
 * @author  Firmware Team
 * @date    01/18/2017
 * @version 0.2f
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

/** @file capi_phase1.h
 *  cAPI prototype definition
 */

#ifndef CAPI_CLIENT_INTERNAL_H
#define CAPI_CLIENT_INTERNAL_H

#ifdef __cplusplus
extern "C" {
#endif


/**
 * @brief      bh_internal_set_txpi_ppm_overrid(capi_phy_info_t* phy_info_ptr, lane_txpi_override_t txpi_ovrd)
 * @details    This API is used to config to BH PPM offset value to the txPI integ override
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  lane_txpi_override_s: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_bh_internal_set_txpi_ppm_override(capi_phy_info_t* phy_info_ptr, lane_txpi_override_t txpi_ovrd);


/**
 * @brief      plp_millenio_client_internal_set_tx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
 * @details    This API is used to squelch or unsquelch client transmit
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : squelch (1) or unsquelch (0) for client transmit.
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_internal_set_tx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable);


/**
 * @brief      plp_millenio_client_internal_set_rx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
 * @details    This API is used to squelch or unsquelch client receive
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : squelch (1) or unsquelch (0) for client receive.
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_internal_set_rx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable);


#ifdef __cplusplus
}
#endif

#endif /**< CAPI_CLIENT_INTERNAL_H */

