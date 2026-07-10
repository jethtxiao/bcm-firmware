/**
 *
 * @file    capi_pcs_postmux.h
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

#ifndef CAPI_PCS_POSTMUX_H
#define CAPI_PCS_POSTMUX_H

#include "capi_pcs_common.h"

#ifdef __cplusplus
extern "C" {
#endif

    /******************************************************
    ********    Structure and MACRO's
    ******************************************************/

    typedef enum postmux_bndl_e {
        POSTMUX_BNDL_0  =  0,
        POSTMUX_BNDL_1  =  1,
        POSTMUX_BNDL_2  =  2,
        POSTMUX_BNDL_3  =  3
    } postmux_bndl_t;

    typedef struct postmux_block_en_cnfg_s {
        uint8_t    bndl_scrm_en_ovrd_en_cnfg; /*!< Override to enable PCS scrambler functionality */
        uint8_t    bndl_scrm_en_ovrd_val_cnfg; /*!< Override value for scrm_en signal */
        uint8_t    bndl_am_ins_en_ovrd_en_cnfg; /*!< Override to enable AM insert functionality */
        uint8_t    bndl_am_ins_en_ovrd_val_cnfg; /*!< Override value for am_ins_en signal */
        /*uint8_t    bndl_dpath_mode_ovrd_en_cnfg;*/ /*!< Override for data path mode (and bus width) selection */
        /*uint8_t    bndl_dpath_mode_ovrd_val_cnfg;*/ /*!< Override value for mux_select input bus */
    } postmux_block_en_cnfg_t;

    typedef struct postmux_dpath_live_stat_s {
        uint8_t    bndl_pcs_rs_en_live_stat; /*!< Live status for pcs_rs_en signal */
        uint8_t    bndl_scrm_en_live_stat; /*!< Live status for scrm_en signal */
        uint8_t    bndl_am_ins_en_live_stat; /*!< Live status for am_ins_en signal */
        uint8_t    bndl_dpath_mode_live_stat; /*!< Live status for data path mode (and bus width) selection */
        uint8_t    pcs_dout_bus_1_data_mux_sel_live_stat; /*!< Live status for final mux_sel input bus */
        uint8_t    pcs_dout_bus_2_data_mux_sel_live_stat; /*!< Live status for final mux_sel input bus */
        uint8_t    pcs_dout_bus_3_data_mux_sel_live_stat; /*!< Live status for final mux_sel input bus */
        uint8_t    fec_dout_bus_2_3_data_mux_sel_live_stat; /*!< Live status for final mux_sel input bus */
        uint8_t    fec_dout_bus_4_5_data_mux_sel_live_stat; /*!< Live status for final mux_sel input bus */
        uint8_t    fec_dout_bus_6_7_data_mux_sel_live_stat; /*!< Live status for final mux_sel input bus */
    } postmux_dpath_live_stat_t;

    typedef struct postmux_pattgen_cnfg_s {
        uint8_t    patt_gen_en_cnfg; /*!< Pattern  checker enable config for patt_gen */
        uint8_t    patt_gen_ins_err_en_cnfg; /*!< Configuration to invert msb in the generated pattern for patt_gen */
        uint8_t    patt_gen_sh_val_cnfg; /*!< Pattern  generator sync header value config for patt_gen */
        uint64_t   patt_gen_word_cnfg; /*!< Pattern  checker pattern config for patt_gen */
    } postmux_pattgen_cnfg_t;

    typedef struct postmux_pattgen_s {
        postmux_pattgen_cnfg_t postmux_patt_gen_cnfg_bndl0;
        postmux_pattgen_cnfg_t postmux_patt_gen_cnfg_bndl1;
        postmux_pattgen_cnfg_t postmux_patt_gen_cnfg_bndl2;
        postmux_pattgen_cnfg_t postmux_patt_gen_cnfg_bndl3;
    } postmux_pattgen_t;

    /****************************************************************************
    ********    MACRO's Definition for initializing structures defined above
    ****************************************************************************/

#define INIT_POSTMUX_PATT_GEN_CNFG_S \
    (X) do \
    { \
        X.patt_gen_sh_val_cnfg = 0; \
        X.patt_gen_word_cnfg = 0; \
    } \
    while(0)

#define INITPTR_POSTMUX_PATT_GEN_CNFG_S \
    (X) do \
    { \
        X->patt_gen_sh_val_cnfg = 0; \
        X->patt_gen_word_cnfg = 0; \
    } \
    while(0)

#define INIT_POSTMUX_BNDL_BLOCK_EN_CNFG_S(X) \
    do { \
        X.bndl_scrm_en_ovrd_en_cnfg = 0; \
        X.bndl_scrm_en_ovrd_val_cnfg = 0; \
        X.bndl_am_ins_en_ovrd_en_cnfg = 0; \
        X.bndl_am_ins_en_ovrd_val_cnfg = 0; \
    } while(0)

#define INITPTR_POSTMUX_BNDL_BLOCK_EN_CNFG_S(X) \
    do { \
        X->bndl_scrm_en_ovrd_en_cnfg = 0; \
        X->bndl_scrm_en_ovrd_val_cnfg = 0; \
        X->bndl_am_ins_en_ovrd_en_cnfg = 0; \
        X->bndl_am_ins_en_ovrd_val_cnfg = 0; \
    } while(0)

#define INIT_POSTMUX_DPATH_LIVE_STAT_S(X) \
    do { \
        X.bndl_pcs_rs_en_live_stat = 0; \
        X.bndl_scrm_en_live_stat = 0; \
        X.bndl_am_ins_en_live_stat = 0; \
        X.bndl_dpath_mode_live_stat = 0; \
        X.pcs_dout_bus_1_data_mux_sel_live_stat = 0; \
        X.pcs_dout_bus_2_data_mux_sel_live_stat = 0; \
        X.pcs_dout_bus_3_data_mux_sel_live_stat = 0; \
        X.fec_dout_bus_2_3_data_mux_sel_live_stat = 0; \
        X.fec_dout_bus_4_5_data_mux_sel_live_stat = 0; \
        X.fec_dout_bus_6_7_data_mux_sel_live_stat = 0; \
    } while(0)

#define INITPTR_POSTMUX_DPATH_LIVE_STAT_S(X) \
    do { \
        X->bndl_pcs_rs_en_live_stat = 0; \
        X->bndl_scrm_en_live_stat = 0; \
        X->bndl_am_ins_en_live_stat = 0; \
        X->bndl_dpath_mode_live_stat = 0; \
        X->pcs_dout_bus_1_data_mux_sel_live_stat = 0; \
        X->pcs_dout_bus_2_data_mux_sel_live_stat = 0; \
        X->pcs_dout_bus_3_data_mux_sel_live_stat = 0; \
        X->fec_dout_bus_2_3_data_mux_sel_live_stat = 0; \
        X->fec_dout_bus_4_5_data_mux_sel_live_stat = 0; \
        X->fec_dout_bus_6_7_data_mux_sel_live_stat = 0; \
    } while(0)


    /***************************************************************
    *********   CAPI function declaration
    ***************************************************************/

    /**
     * @brief      plp_millenio_chal_postmux_block_en_cnfg_set(const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_block_en_cnfg_t *cfg)
     * @details     
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (postmux_instance number and bundle number). Use ENUM : P0B0....P1B3.
     * @param[in]   cfg: pointer to corresponding structure <postmux_block_en_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
    **/
    return_result_t plp_millenio_chal_postmux_block_en_cnfg_set(const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_block_en_cnfg_t *cfg);

    /**
     * @brief      plp_millenio_postmux_block_en_cnfg_get(const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_block_en_cnfg_t *cfg)
     * @details     
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (postmux_instance number and bundle number). Use ENUM : P0B0....P1B3.
     * @param[in]   cfg: pointer to corresponding structure <postmux_block_en_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_postmux_block_en_cnfg_get(const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_block_en_cnfg_t *cfg_ptr);

    /**
     * @brief       plp_millenio_chal_postmux_pattgen_static_cnfg_set (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_pattgen_cnfg_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : POSTMUX_BNDL_0..3.
     * @param[in]   cfg: pointer to corresponding structure <postmux_pattgen_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_postmux_pattgen_static_cnfg_set (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_pattgen_cnfg_t *cfg);

    /**
     * @brief       plp_millenio_chal_postmux_pattgen_static_cnfg_get (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_pattgen_cnfg_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : POSTMUX_BNDL_0..3.
     * @param[in]   cfg: pointer to corresponding structure <postmux_pattgen_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_postmux_pattgen_static_cnfg_get (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_pattgen_cnfg_t *cfg);

    /**
     * @brief       plp_millenio_chal_postmux_config_pattgen (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, postmux_bndl_t glb_in, postmux_pattgen_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : POSTMUX_BNDL_0..3.
     * @param[in]   cfg: pointer to corresponding structure <postmux_pattgen_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_postmux_config_pattgen (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, postmux_bndl_t glb_in, postmux_pattgen_t *cfg);


    /**
     * @brief       plp_millenio_chal_postmux_pattgen_en_cnfg_set (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, uint16_t set_val)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : POSTMUX_BNDL_0..3.
     * @param[in]   set_val: Value to be configured for patt_gen_en
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_postmux_pattgen_en_cnfg_set (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, uint16_t set_val);


    /**
     * @brief       plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, uint16_t set_val)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : POSTMUX_BNDL_0..3.
     * @param[in]   set_val: Value to be configured for patt_gen_msb_flip_en
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, uint16_t set_val);


    /**
     * @brief       plp_millenio_chal_postmux_patt_gen_top (const phy_info_t* phy_info_ptr, uint8_t port_mode_in, pcs_glb_info_t* glb_info, uint8_t test_num)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   port_mode: mode input : Mode below 100G(PCS_MODE_REST), PCS_MODE_100G, PCS_MODE_200G
     * @param[in]   glb_info: Global info structure <pcs_glb_info_t>
     * @param[in]   test_num : selected function to be performed. List below :
     *                          0   :   "exit",
     *                          1   :   "enable FIX_PATT gen",
     *                          2   :   "disable FIX_PATT gen",
     *                          3   :   "get status",
     *                          4   :   "msb error inj start",
     *                          5   :   "msb error inj stop",
     *                          6   :   "configure FIX_PATT sync header",
     *                          7   :   "configure FIX_PATT word",
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_postmux_patt_gen_top (phy_info_t* phy_info_ptr, uint8_t port_mode, pcs_glb_info_t* glb_info, uint8_t test_num);



#ifdef __cplusplus
}
#endif

#endif
