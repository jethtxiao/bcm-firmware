/**
 *
 * @file    capi_pcs_fec_misc.h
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
#ifndef CAPI_PCS_FEC_MISC_H
#define CAPI_PCS_FEC_MISC_H

#ifdef __cplusplus
extern "C" {
#endif


    typedef struct egr_pcs_fec_pgen_bndl_s {
        uint8_t premux_quad;            /*!< pcs_premux quad num from port_entry table */
        uint8_t premux_bndl;            /*!< pcs_premux bundle num from port_entry table */
        uint8_t premux_inst;            /*!< pcs_premux instance num from port_entry table */
        uint8_t premux_rdctrl_bndl;     /*!< am_gap_gen logic bundle num from port_entry table */
        uint8_t premux_rdctrl_quad;     /*!< am_gap_gen logic quad num from port_entry table */
        uint8_t premux_rdctrl_ckmux;    /*!< am_gap_gen logic clock mux sel from port_entry table */
        uint8_t postmux_quad;           /*!< pcs_postmux quad num from port_entry table */
        uint8_t postmux_bndl;           /*!< pcs_postmux bundle num from port_entry table */
        uint8_t fec_dec_fwd_en;         /*!< egress fec_dec_fwd is enabled from port-config status */
        capi_fec_type_t fec_type;       /*!< fec_type on line-side from port-config status */
        capi_function_mode_t func_mode; /*!< functional mode from port-config status */
    } egr_pcs_fec_pgen_bndl_t;          /*!< egress path pcs bundle info structure */

    typedef struct igr_pcs_fec_pgen_bndl_s {
        uint8_t pcsdmux_quad;           /*!< pcs_dmux quad num from port_entry table */
        uint8_t pcsdmux_bndl;           /*!< pcs_dmux bundle num from port_entry table */
        uint8_t fec_dec_fwd_en;         /*!< ingress fec_dec_fwd is enabled from port-config status */
        capi_fec_type_t fec_type;       /*!< fec_type on client-side from port-config status */
        capi_function_mode_t func_mode; /*!< functional mode from port-config status */
    } igr_pcs_fec_pgen_bndl_t;          /*!< ingress path pcs bundle info structure */



    /**
     * @brief       plp_millenio_egr_pcs_fec_pgen_am_cfg (phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_kp4_pgen_bndl_t* bndl_cfg_ptr, capi_enable_t enable)
     * @details     AM gen configurations for PCS pattgen / KP4 pgen on egress path
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: pointer to base address structure.
     * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
     * @param[in]   enable: 0 for disable; otherwise enable
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_egr_pcs_fec_pgen_am_cfg (phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_enable_t enable);


    /**
     * @brief       plp_millenio_igr_pcs_fec_pgen_am_cfg (phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_enable_t enable)
     * @details     AM gen configurations for PCS pattgen / KP4 pgen on ingress path
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: pointer to base address structure.
     * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
     * @param[in]   enable: 0 for disable; otherwise enable
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_igr_pcs_fec_pgen_am_cfg (phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_enable_t enable);


    /**
     * @brief       plp_millenio_egr_pcs_fec_pgen_clkdata_cfg (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t pcs_patt_mode, uint8_t enable)
     * @details     Clk/Data ovrd configurations for PCS pattgen / KP4 pgen on egress path
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: pointer to base address structure.
     * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
     * @param[in]   pcs_patt_mode: 0 for kp4 pgen; otherwise pcs pattgen
     * @param[in]   enable: 0 for disable; otherwise enable
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_egr_pcs_fec_pgen_clkdata_cfg (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t pcs_patt_mode, uint8_t enable);


    /**
     * @brief       plp_millenio_igr_pcs_fec_pgen_clkdata_cfg (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t pcs_patt_mode, uint8_t enable)
     * @details     Clk/Data ovrd configurations for PCS pattgen / KP4 pgen on ingress path
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: pointer to base address structure.
     * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_igr_pcs_fec_pgen_clkdata_cfg (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t pcs_patt_mode, uint8_t enable);


    /**
     * @brief       plp_millenio_egr_pcs_fec_pgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
     * @details     Reset Sequence for PCS pattgen / KP4 pgen on egress path
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: pointer to base address structure.
     * @param[in]   config_info_ptr: Contains all relevant configurations for traffic bundle
     * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_egr_pcs_fec_pgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable);


    /**
     * @brief       plp_millenio_igr_pcs_fec_pgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
     * @details     Reset Sequence for PCS pattgen / KP4 pgen on ingress path
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: pointer to base address structure.
     * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_igr_pcs_fec_pgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable);

#ifdef __cplusplus
}
#endif

#endif

