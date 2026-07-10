/**
 *
 * @file    capi_rst.h
 * @author  Firmware Team
 * @date
 * @version
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   
 *
 * @section
 * 
 */

#ifndef CAPI_RST_H
#define CAPI_RST_H

#ifdef __cplusplus
extern "C" {
#endif

    /******************************************************
    ********    Structure and MACRO's
    ******************************************************/

    typedef enum {
        RSTB_ASSERT = 0,
        RSTB_DEASSERT = 1
    } rstb_ctrl_t;

    /****************************************************************************
    ********    MACRO's Definition for initializing structures defined above
    ****************************************************************************/


    /****************************************************************************
    ********    MACRO Definition for initializing structures defined above
    ****************************************************************************/


    /***************************************************************
    *********   CAPI function declaration
    ***************************************************************/

    /**
     * @brief       plp_millenio_capi_rst_igr_fec_enc_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t host_mask ,rstb_ctrl_t cfg);
     * @details     set function to assert or deassert the igr_fec_enc_drstb
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param       host_mask: lane mask
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_capi_rst_igr_fec_enc_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t host_mask, rstb_ctrl_t cfg);


    /**
     * @brief       plp_millenio_capi_rst_egr_fec_enc_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t line_mask ,rstb_ctrl_t cfg);
     * @details     set function to assert or deassert the egr_fec_enc_drstb
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param       line_mask: lane mask
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_capi_rst_egr_fec_enc_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t line_mask, rstb_ctrl_t cfg);


    /**
     * @brief       plp_millenio_capi_rst_igr_fec_dec_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t line_mask ,rstb_ctrl_t cfg);
     * @details     set function to assert or deassert the igr_fec_dec_drstb
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param       line_mask: lane mask
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_capi_rst_igr_fec_dec_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t line_mask ,rstb_ctrl_t cfg);


    /**
     * @brief       plp_millenio_capi_rst_egr_fec_dec_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t host_mask ,rstb_ctrl_t cfg);
     * @details     set function to assert or deassert the egr_fec_dec_drstb
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param       host_mask: lane mask
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_capi_rst_egr_fec_dec_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t host_mask ,rstb_ctrl_t cfg);

    return_result_t plp_millenio_capi_rst_egr_fec_enc_ogbox_drstb_ln_cfg_set(phy_info_t* phy_info_ptr, uint16_t line_mask ,rstb_ctrl_t cfg);
    return_result_t plp_millenio_capi_rst_igr_fec_enc_ogbox_drstb_ln_cfg_set(phy_info_t* phy_info_ptr, uint8_t quad, uint16_t host_mask ,rstb_ctrl_t cfg);


    /**
     * @brief       plp_millenio_capi_rst_igr_fec_dec_drstb_ln_cfg_get(const phy_info_t* phy_info_ptr, uint16_t line_mask ,rstb_ctrl_t* cfg);
     * @details     get function to assert or deassert the igr_fec_dec_drstb
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param       line_mask: lane mask
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_capi_rst_igr_fec_dec_drstb_ln_cfg_get(const phy_info_t* phy_info_ptr, uint16_t line_mask, rstb_ctrl_t* cfg);

    /**
     * @brief       plp_millenio_capi_rst_egr_fec_dec_drstb_ln_cfg_get(const phy_info_t* phy_info_ptr, uint16_t host_mask ,rstb_ctrl_t* cfg);
     * @details     get function to assert or deassert the egr_fec_dec_drstb
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param       host_mask: lane mask
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_capi_rst_egr_fec_dec_drstb_ln_cfg_get (const phy_info_t* phy_info_ptr, uint16_t host_mask ,rstb_ctrl_t* cfg);

#ifdef __cplusplus
}
#endif

#endif
