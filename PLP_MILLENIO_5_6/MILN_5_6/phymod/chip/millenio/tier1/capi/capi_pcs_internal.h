/**
 *
 * @file    capi_pcs_internal.h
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
 * @section    description - for internal use only
 * 
 */


#ifndef CAPI_INTERNAL_H
#define CAPI_INTERNAL_H

#include "type_defns.h"
#include "capi.h"

#ifdef __cplusplus
extern "C" {
#endif

    /******************************************************
    ********    Structure and MACRO's
    ******************************************************/

    typedef enum sel_side_e {
        LINE_SIDE   =   0,      /**<  FIX_PATT operation on HOST side */
        HOST_SIDE   =   1,      /**<  FIX_PATT operation on LINE side */
    }   sel_side_t; /**<  FIX_PATT Select Side */

    typedef struct egr_pcs_patt_bndl_s {
        uint8_t premux_quad;        /*!< egress path pcs_premux quad num from port_entry table */
        uint8_t premux_inst;        /*!< egress path pcs_premux instance num from port_entry table */
        uint8_t premux_bndl;        /*!< egress path pcs_premux bundle num from port_entry table */
        uint8_t premux_rdctrl_bndl; /*!< egress path am_gap_gen logic bundle num from port_entry table */
        uint8_t premux_rdctrl_quad; /*!< egress path am_gap_gen logic quad num from port_entry table */
        uint8_t premux_rdctrl_ckmux;/*!< egress path am_gap_gen logic clock mux sel from port_entry table */
        uint8_t postmux_bndl;       /*!< egress path pcs_postmux logic bundle num from port_entry table */
        uint8_t postmux_quad;       /*!< egress path pcs_postmux logic quad num from port_entry table */
        uint8_t fec_dec_fwd_en;     /*!< egress path fec_dec_fwd is enabled from port-config status */
    } egr_pcs_patt_bndl_t;          /*!< egress path pcs pattgen bundle info structure */

    typedef struct igr_pcs_patt_bndl_s {
        uint8_t pcsdmux_quad;       /*!< ingress path pcs_dmux quad num from port_entry table */
        uint8_t pcsdmux_bndl;       /*!< ingress path pcs_dmux bundle num from port_entry table */
        uint8_t fec_dec_fwd_en;     /*!< egress path fec_dec_fwd is enabled from port-config status */
    } igr_pcs_patt_bndl_t;          /*!< ingress path pcs pattgen/pattchk bundle info structure */

    /***************************************************************
     *********   CAPI function declaration
     ***************************************************************/

    /**
     * @brief       plp_millenio_pcs_set_fixpatt_enable (capi_phy_info_t* phy_info_ptr, capi_pcs_fixpatt_info_t* fixpatt_info_ptr)
     * @details     Set function for PCS fixed pattern gen/chk
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: pointer to base address structure.
     * @param[in]   fixpatt_info_ptr: Contains all relevant configurations for pattern gen/chk 
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_pcs_set_fixpatt_enable (capi_phy_info_t* phy_info_ptr, capi_pcs_fixpatt_info_t* fixpatt_info_ptr);

    /**
     * @brief       plp_millenio_pcs_fixpatt_inject_error (capi_phy_info_t* phy_info_ptr, capi_pcs_fixpatt_info_t* fixpatt_info_ptr, capi_enable_t enable)
     * @details     Set function for continuous error injection for PCS pattgen
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: pointer to base address structure.
     * @param[in]   fixpatt_info_ptr: Contains all relevant configurations for pattern gen/chk 
     * @param[in]   enable: whether to enable or disable error injection
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_pcs_fixpatt_inject_error (capi_phy_info_t* phy_info_ptr, capi_pcs_fixpatt_info_t* fixpatt_info_ptr, capi_enable_t enable);


    /**
     * @brief       plp_millenio_pcs_get_fixpatt_status (capi_phy_info_t* phy_info_ptr, capi_pcs_fixpatt_status_t* fixpatt_sts_ptr)
     * @details     Get function for PCS pattchk status
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: pointer to base address structure.
     * @param[in]   fixpatt_sts_ptr: Contains all relevant configurations/status for pcs pattchk
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_pcs_get_fixpatt_status (capi_phy_info_t* phy_info_ptr, capi_pcs_fixpatt_status_t* fixpatt_sts_ptr);



#ifdef __cplusplus
}
#endif

#endif /**< CAPI_INTERNAL_H */

