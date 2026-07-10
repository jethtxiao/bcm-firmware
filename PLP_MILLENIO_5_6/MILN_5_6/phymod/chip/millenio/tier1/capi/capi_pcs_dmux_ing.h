/**
 *
 * @file    capi_pcs_dmux_ing.h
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

#ifndef CAPI_PCS_DMUX_ING_H
#define CAPI_PCS_DMUX_ING_H

#ifdef __cplusplus
extern "C" {
#endif

    /******************************************************
     ********    Structure and MACRO's
     ******************************************************/

    typedef enum pcsdmux_bndl_e {
        PCSDMUX_BNDL_0  =  0,
        PCSDMUX_BNDL_1  =  1,
        PCSDMUX_BNDL_2  =  2,
        PCSDMUX_BNDL_3  =  3,
        PCSDMUX_BNDL_MAX
    } pcsdmux_bndl_t;


    typedef struct pcsdmux_afifo_bndl_cfg_s {
        uint8_t bndl_ctrl_en_ovrd;                  /*!< pcsdmux afifo control enable override enable for bundle */
        uint8_t bndl_ctrl_en_oval;                  /*!< pcsdmux afifo control enable override value for bundle */
        uint8_t bndl_wdmux_ovrd;                    /*!< pcsdmux afifo data-mux select override enable for bundle */
        uint8_t bndl_wdmux_oval;                    /*!< pcsdmux afifo data-mux select override value for bundle */
    } pcsdmux_afifo_bndl_cfg_t;                     /*!< pcsdmux afifo bundle config structure */


    typedef struct pcsdmux_bndl_dpen_cnfg_s {
        uint8_t    bndl_am_drop_en_ovrd_cnfg; /*!< override enable for AM Drop function enable for bndl */
        uint8_t    bndl_scram_en_ovrd_cnfg; /*!< override enable for scrambler function enable for bndl */
        uint8_t    bndl_aminsrt_en_ovrd_cnfg; /*!< override enable for AM/BIP Insertion function enable for bndl */
        uint8_t    bndl_rdengen_am_cycle_ovrd_cnfg; /*!< override enable for AM valid cycle for bndl */
        uint8_t    bndl_rdengen_am_gap_ovrd_cnfg; /*!< override enable for AM valid interval for bndl */
        uint8_t    bndl_rdengen_rdsel_ovrd_cnfg; /*!< override enable for read-enable generator output-select for afifo */
        uint8_t    bndl_rdengen_en_ovrd_cnfg; /*!< override enable for read-enable generator enable for bndl */

        uint8_t    bndl_am_drop_en_oval_cnfg; /*!< override value for AM Drop function enable for bndl */
        uint8_t    bndl_scram_en_oval_cnfg; /*!< override value for scrambler function enable for bndl */
        uint8_t    bndl_aminsrt_en_oval_cnfg; /*!< override value for AM/BIP Insertion function enable for bndl */
        uint8_t    bndl_rdengen_am_cycle_oval_cnfg; /*!< override value for AM valid cycle for bndl */
        uint32_t   bndl_rdengen_am_gap_oval_cnfg; /*!< override value for AM valid interval for bndl */
        uint8_t    bndl_rdengen_rdsel_oval_cnfg; /*!< override value for read-enable generator output-select for afifo */
        uint8_t    bndl_rdengen_en_oval_cnfg; /*!< override value for read-enable generator enable for bndl */

        uint8_t    bndl_mask;  /*!< bndl-mask (in terms of 50g granularity) for PORT */
    } pcsdmux_bndl_dpen_cnfg_t;


    typedef struct pcsdmux_pattgen_cnfg_s {
        uint8_t    pattgen_errins_cnfg; /*!< active high enable for single-bit error insertion (msb per 66b bus) for pattern generator-0 */
        uint8_t    pattgen_shhdr_cnfg; /*!< sync-header value for pattern generator-0 */
        uint64_t   pattgen_word_cnfg; /*!< word0 (bits 15 */
    } pcsdmux_pattgen_cnfg_t;


    typedef struct pcsdmux_pattgen_s {
        pcsdmux_pattgen_cnfg_t pcsdmux_pattgen_cnfg_bndl[4];
    } pcsdmux_pattgen_t;


    typedef struct pcsdmux_pattchk_shhdr_cnfg_s {
        uint8_t    pattchk_mask_shdr_err_cnfg; /*!< active high mask enable for excluding sync-header errors to error-counters for pattern checker-0 */
        uint8_t    pattchk_shhdr_cnfg; /*!< sync-header value for pattern checker-0 */
    } pcsdmux_pattchk_shhdr_cnfg_t;

    typedef struct pcsdmux_pattchk_shhdr_s {
        pcsdmux_pattchk_shhdr_cnfg_t pcsdmux_pattchk_shhdr_cnfg_bndl[4];
    } pcsdmux_pattchk_shhdr_t;

    typedef struct pcsdmux_pattchk_cnfg_s {
        uint64_t   pattchk_word_cnfg; /*!< word0 (bits 15 */    
    } pcsdmux_pattchk_cnfg_t;

    typedef struct pcsdmux_pattchk_s {
        pcsdmux_pattchk_cnfg_t pcsdmux_pattchk_cnfg_bndl[4];
    } pcsdmux_pattchk_t;

    typedef struct pcsdmux_pattchk_err_stat_s {
        uint64_t   pattchk_errcnt_word_stat; /*!< word0 (bits 15 */    
    } pcsdmux_pattchk_err_stat_t;

    typedef struct pcsdmux_pattchk_errcnt_s {
        pcsdmux_pattchk_err_stat_t pcsdmux_pattchk_err_stat_bndl[4];
    } pcsdmux_pattchk_errcnt_t;

    typedef struct pcsdmux_bank_user_am_wdata_cnfg_s {
        uint32_t    bank_user_am_wdata_cnfg[20]; /*!< write-data for bndl user am config bank/ram */
    } pcsdmux_bank_user_am_wdata_cnfg_t;

    typedef struct pcsdmux_user_am_wdata_cnfg_s {
        pcsdmux_bank_user_am_wdata_cnfg_t pcsdmux_bank_user_am_wdata_cnfg_bank[2]; /*!< write-data for bndl user am config bank/ram */
    } pcsdmux_user_am_wdata_cnfg_t;

    typedef struct pcsdmux_bndl_buswidth_sel_cnfg_s {
        uint8_t pcsdmux_bndl_buswidth_sel_oval_cnfg;
        uint8_t pcsdmux_bndl_buswidth_sel_ovrd_cnfg;
    } pcsdmux_bndl_buswidth_sel_cnfg_t;

    typedef struct pcsdmux_muxmerge_datasel_ovrd_cfg_s {
        uint8_t bus23_sel_ovrd;         /*!< Ovrd enable for data-bus 2+3 source selection */
        uint8_t bus45_sel_ovrd;         /*!< Ovrd enable for data-bus 4+5 source selection */
        uint8_t bus67_sel_ovrd;         /*!< Ovrd enable for data-bus 6+7 source selection */
        uint8_t bus23_sel_oval;         /*!< Ovrd value for data-bus 2+3 source selection (lsb 2-bits valid) */
        uint8_t bus45_sel_oval;         /*!< Ovrd value for data-bus 4+5 source selection (lsb 2-bits valid) */
        uint8_t bus67_sel_oval;         /*!< Ovrd value for data-bus 6+7 source selection (lsb 2-bits valid) */
    } pcsdmux_muxmerge_datasel_ovrd_cfg_t;


    /****************************************************************************
     ********    MACRO's Definition for initializing structures defined above
     ****************************************************************************/

#define INIT_PCSDMUX_BNDL_DPEN_CNFG_S(X) \
    do \
    { \
        X.bndl_am_drop_en_ovrd_cnfg = 0; \
        X.bndl_scram_en_ovrd_cnfg = 0; \
        X.bndl_aminsrt_en_ovrd_cnfg = 0; \
        X.bndl_rdengen_am_cycle_ovrd_cnfg = 0; \
        X.bndl_rdengen_rdsel_ovrd_cnfg = 0; \
        X.bndl_rdengen_en_ovrd_cnfg = 0; \
        X.bndl_am_drop_en_oval_cnfg = 0; \
        X.bndl_scram_en_oval_cnfg = 0; \
        X.bndl_aminsrt_en_oval_cnfg = 0; \
        X.bndl_rdengen_en_oval_cnfg = 0; \
        X.bndl_rdengen_am_cycle_oval_cnfg = 0; \
        X.bndl_rdengen_rdsel_oval_cnfg = 0; \
    } \
    while(0)

#define INITPTR_PCSDMUX_BNDL_DPEN_CNFG_S(X) \
    do \
    { \
        X->bndl_am_drop_en_ovrd_cnfg = 0; \
        X->bndl_scram_en_ovrd_cnfg = 0; \
        X->bndl_aminsrt_en_ovrd_cnfg = 0; \
        X->bndl_rdengen_am_cycle_ovrd_cnfg = 0; \
        X->bndl_rdengen_rdsel_ovrd_cnfg = 0; \
        X->bndl_rdengen_en_ovrd_cnfg = 0; \
        X->bndl_am_drop_en_oval_cnfg = 0; \
        X->bndl_scram_en_oval_cnfg = 0; \
        X->bndl_aminsrt_en_oval_cnfg = 0; \
        X->bndl_rdengen_en_oval_cnfg = 0; \
        X->bndl_rdengen_am_cycle_oval_cnfg = 0; \
        X->bndl_rdengen_rdsel_oval_cnfg = 0; \
    } \
    while(0)

#define INIT_PCSDMUX_PATTCHK_SHHDR_CNFG_S(X) \
    do \
    { \
        X.pattchk_mask_shdr_err_cnfg = 0; \
        X.pattchk_shhdr_cnfg = 0; \
    } \
    while(0)

#define INITPTR_PCSDMUX_PATTCHK_SHHDR_CNFG_S(X) \
    do \
    { \
        X->pattchk_mask_shdr_err_cnfg = 0; \
        X->pattchk_shhdr_cnfg = 0; \
    } \
    while(0)



#define INIT_PCSDMUX_PATTCHK_CNFG_S(X) \
    do \
    { \
        X.pattchk_word_cnfg = 0; \
    } \
    while(0)

#define INITPTR_PCSDMUX_PATTCHK_CNFG_S(X) \
    do \
    { \
        X->pattchk_word_cnfg = 0; \
    } \
    while(0)

#define INIT_PCSDMUX_PATTCHK_S(X) \
    do \
    { \
        INIT_PCSDMUX_PATTCHK_CNFG_S (X.pcsdmux_pattchk_cnfg_bndl0); \
        INIT_PCSDMUX_PATTCHK_CNFG_S (X.pcsdmux_pattchk_cnfg_bndl1); \
        INIT_PCSDMUX_PATTCHK_CNFG_S (X.pcsdmux_pattchk_cnfg_bndl2); \
        INIT_PCSDMUX_PATTCHK_CNFG_S (X.pcsdmux_pattchk_cnfg_bndl3); \
    } \
    while(0)

#define INITPTR_PCSDMUX_PATTCHK_S(X) \
    do \
    { \
        INITPTR_PCSDMUX_PATTCHK_CNFG_S (X->pcsdmux_pattchk_cnfg_bndl0); \
        INITPTR_PCSDMUX_PATTCHK_CNFG_S (X->pcsdmux_pattchk_cnfg_bndl1); \
        INITPTR_PCSDMUX_PATTCHK_CNFG_S (X->pcsdmux_pattchk_cnfg_bndl2); \
        INITPTR_PCSDMUX_PATTCHK_CNFG_S (X->pcsdmux_pattchk_cnfg_bndl3); \
    } \
    while(0)


#define INIT_PCSDMUX_PATTGEN_CNFG_S(X) \
    do \
    { \
        X.pattgen_errins_cnfg = 0; \
        X.pattgen_shhdr_cnfg = 0; \
        X.pattgen_word_cnfg = 0; \
    } \
    while(0)

#define INITPTR_PCSDMUX_PATTGEN_CNFG_S(X) \
    do \
    { \
        X->pattgen_errins_cnfg = 0; \
        X->pattgen_shhdr_cnfg = 0; \
        X->pattgen_word_cnfg = 0; \
    } \
    while(0)

#define INIT_PCSDMUX_PATTGEN_S(X) \
    do \
    { \
        INIT_PCSDMUX_PATTGEN_CNFG_S (X.pcsdmux_pattgen_cnfg_bndl0); \
        INIT_PCSDMUX_PATTGEN_CNFG_S (X.pcsdmux_pattgen_cnfg_bndl1); \
        INIT_PCSDMUX_PATTGEN_CNFG_S (X.pcsdmux_pattgen_cnfg_bndl2); \
        INIT_PCSDMUX_PATTGEN_CNFG_S (X.pcsdmux_pattgen_cnfg_bndl3); \
    } \
    while(0)

#define INITPTR_PCSDMUX_PATTGEN_S(X) \
    do \
    { \
        INITPTR_PCSDMUX_PATTGEN_CNFG_S (X->pcsdmux_pattgen_cnfg_bndl0); \
        INITPTR_PCSDMUX_PATTGEN_CNFG_S (X->pcsdmux_pattgen_cnfg_bndl1); \
        INITPTR_PCSDMUX_PATTGEN_CNFG_S (X->pcsdmux_pattgen_cnfg_bndl2); \
        INITPTR_PCSDMUX_PATTGEN_CNFG_S (X->pcsdmux_pattgen_cnfg_bndl3); \
    } \
    while(0)

    /***************************************************************
     *********   CAPI function declaration
     ***************************************************************/

    /**
     * @brief       plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_bndl_dpen_cnfg_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   cfg: pointer to corresponding structure <pcsdmux_bndl_dpen_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_bndl_dpen_cnfg_t *cfg);


    /**
     * @brief       plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_get (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_bndl_dpen_cnfg_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   cfg: pointer to corresponding structure <pcsdmux_bndl_dpen_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_get (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_bndl_dpen_cnfg_t *cfg);


    /**
     * @brief       plp_millenio_chal_pcsdmux_bndl_descram_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_rst_data)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUX_BNDL_0...PCSDMUX_BNDL_3.
     * @param[in]   set_rst_data: set/reset data 
     * @return      return_result_t: ENUM return status code as success/warning/error pcsdmux_pattchk_cnfg_bndl0
     **/
    return_result_t plp_millenio_chal_pcsdmux_bndl_descram_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_rst_data);


    /*  Pattern generator functions   */
    /*  ===========================   */

    /**
     * @brief       plp_millenio_chal_pcsdmux_patt_gen_top (const phy_info_t* phy_info_ptr, uint8_t port_mode_in, pcs_glb_info_t* glb_info, uint8_t test_num)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   port_mode: mode input : Mode bellow 100G(PCS_MODE_REST), PCS_MODE_100G, PCS_MODE_200G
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
    return_result_t plp_millenio_chal_pcsdmux_patt_gen_top (phy_info_t* phy_info_ptr, uint8_t port_mode, pcs_glb_info_t* glb_info, uint8_t test_num);


    /**
     * @brief       plp_millenio_chal_pcsdmux_pattgen_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattgen_cnfg_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @param[in]   cfg: pointer to corresponding structure <pcsdmux_pattgen_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattgen_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattgen_cnfg_t *cfg);


    /**
     * @brief       plp_millenio_chal_pcsdmux_pattgen_cnfg_get (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattgen_cnfg_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @param[in]   cfg: pointer to corresponding structure <pcsdmux_pattgen_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattgen_cnfg_get (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattgen_cnfg_t *cfg);


    /**
     * @brief       plp_millenio_chal_pcsdmux_config_pattgen (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, pcsdmux_bndl_t glb_in, pcsdmux_pattgen_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   port_mode_in: mode input : Mode bellow 100G(PCS_MODE_REST), PCS_MODE_100G, PCS_MODE_200G
     * @param[in]   glb_in: bundle number input : PCSDMUX_BNDL_0...PCSDMUX_BNDL_3.
     * @param[in]   cfg: pointer to corresponding structure <pcsdmux_pattgen_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_config_pattgen (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, pcsdmux_bndl_t glb_in, pcsdmux_pattgen_t *cfg);


    /**
     * @brief       plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_rst_bit)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_rst_bit);


    /**
     * @brief       plp_millenio_chal_pcsdmux_pattgen_en_cnfg_get (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint8_t* en_val_ptr)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattgen_en_cnfg_get (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint8_t* en_val_ptr);


    /**
     * @brief       plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_rst_data)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUX_BNDL_0...PCSDMUX_BNDL_3.
     * @param[in]   set_rst_data: set/reset data 
     * @return      return_result_t: ENUM return status code as success/warning/error pcsdmux_pattchk_cnfg_bndl0
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_rst_data);


    /*  Pattern Checker functions   */
    /*  =========================   */

    /**
     * @brief       plp_millenio_chal_pcsdmux_patt_chk_top (phy_info_t* phy_info_ptr, uint8_t port_mode, pcs_glb_info_t* glb_info, uint8_t test_num)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   port_mode_in: mode input : Mode bellow 100G(PCS_MODE_REST), PCS_MODE_100G, PCS_MODE_200G
     * @param[in]   glb_in: bundle number input : PCSDMUX_BNDL_0...PCSDMUX_BNDL_3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_patt_chk_top (phy_info_t* phy_info_ptr, uint8_t port_mode, pcs_glb_info_t* glb_info, uint8_t test_num);


    /**
     * @brief       plp_millenio_chal_pcsdmux_pattchk_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_cnfg_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @param[in]   cfg: pointer to corresponding structure <pcsdmux_pattchk_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattchk_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_cnfg_t *cfg);


    /**
     * @brief       plp_millenio_chal_pcsdmux_pattchk_cnfg_get (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_cnfg_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @param[in]   cfg: pointer to corresponding structure <pcsdmux_pattchk_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattchk_cnfg_get (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_cnfg_t *cfg);


    /**
     * @brief       plp_millenio_chal_pcsdmux_config_pattchk (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   port_mode_in: mode input : Mode bellow 100G(PCSDMUX_MODE_REST), PCSDMUX_MODE_100G, PCSDMUX_MODE_200G
     * @param[in]   glb_in: bundle number input : PCSDMUX_BNDL_0...PCSDMUX_BNDL_3.
     * @param[in]   cfg: pointer to corresponding structure <pcsdmux_pattchk_t>
     * @return      return_result_t: ENUM return status code as success/warning/error pcsdmux_pattchk_cnfg_bndl0
     **/
    return_result_t plp_millenio_chal_pcsdmux_config_pattchk (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_t *cfg);


    /**
     * @brief       plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_shhdr_cnfg_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @param[in]   cfg: pointer to corresponding structure <pcsdmux_pattchk_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_shhdr_cnfg_t *cfg);

    /**
     * @brief       plp_millenio_chal_pcsdmux_pattchk_shhdr_set (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_shhdr_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @param[in]   cfg: pointer to corresponding structure <pcsdmux_pattchk_shhdr_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattchk_shhdr_set (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_shhdr_t *cfg);


    /**
     * @brief       plp_millenio_chal_pcsdmux_pattchk_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattchk_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data);


    /**
     * @brief       plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data);


    /**
     * @brief       plp_millenio_chal_pcsdmux_pattchk_errcnt_stat (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_err_stat_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUX_BNDL_0...PCSDMUX_BNDL_3.
     * @param[in]   cfg: pointer to corresponding structure <pcsdmux_pattchk_err_stat_t>
     * @return      return_result_t: ENUM return status code as success/warning/error pcsdmux_pattchk_cnfg_bndl0
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattchk_errcnt_stat (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_err_stat_t *cfg);

    /**
     * @brief       plp_millenio_chal_pcsdmux_user_am_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_user_am_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data);


    /**
     * @brief       plp_millenio_chal_pcsdmux_user_am_wptr_cnfg_set (const phy_info_t* phy_info_ptr, uint8_t bank_num, uint16_t am_wptr_val)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_user_am_wptr_cnfg_set (const phy_info_t* phy_info_ptr, uint8_t bank_num, uint16_t am_wptr_val);

    /**
     * @brief       plp_millenio_chal_pcsdmux_user_am_rptr_cnfg_set (const phy_info_t* phy_info_ptr, uint8_t bank_num, uint16_t am_rptr_val)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_user_am_rptr_cnfg_set (const phy_info_t* phy_info_ptr, uint8_t bank_num, uint16_t am_rptr_val);

    /**
     * @brief       plp_millenio_chal_pcsdmux_user_am_wptr_clear (const phy_info_t* phy_info_ptr, uint8_t bank_num)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_user_am_wptr_clear (const phy_info_t* phy_info_ptr, uint8_t bank_num);

    /**
     * @brief       plp_millenio_chal_pcsdmux_user_am_rptr_clear (const phy_info_t* phy_info_ptr, uint8_t bank_num)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_user_am_rptr_clear (const phy_info_t* phy_info_ptr, uint8_t bank_num);

    /**
     * @brief       plp_millenio_chal_pcsdmux_user_am_wdata_cnfg_set (const phy_info_t* phy_info_ptr, uint8_t bank_num, pcsdmux_user_am_wdata_cnfg_t* cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_user_am_wdata_cnfg_set (const phy_info_t* phy_info_ptr, uint8_t bank_num, pcsdmux_user_am_wdata_cnfg_t* cfg);

    /**
     * @brief       plp_millenio_chal_pcsdmux_configure_user_am_banks (phy_info_t* phy_info_ptr, pcs_glb_info_t* glb_info)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_configure_user_am_banks (phy_info_t* phy_info_ptr, pcs_glb_info_t* glb_info);

    /**
     * @brief       plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data);

    /**
     * @brief       plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data);

    /**
     * @brief       plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_satur_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_satur_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data);

    /**
     * @brief       plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle number input : PCSDMUXING_BNDL_0..3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data);

    /**
     * @brief       plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_bndl_buswidth_sel_cnfg_t *pcsdmux_bndl_buswidth_sel_cnfg_bndl)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   set_clr_data:uint16_t 
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_bndl_buswidth_sel_cnfg_t *pcsdmux_bndl_buswidth_sel_cnfg_bndl);

    /**
     * @brief       plp_millenio_chal_pcsdmux_afifo_bndl_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_afifo_bndl_cfg_t *cfg)
     * @details      
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: bundle index
     * @param[in]   cfg: pointer to structure for config 
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_afifo_bndl_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_afifo_bndl_cfg_t *cfg);


    /**
     * @brief       plp_millenio_chal_pcsdmux_muxmerge_datasel_ovrd_cfg_set (const phy_info_t* phy_info_ptr, pcsdmux_muxmerge_datasel_ovrd_cfg_t* cfg)
     * @details     Set function for data-mux selection override config for MuxMerge functionality of PCSDMUX
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   cfg: pointer to structure for config 
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_muxmerge_datasel_ovrd_cfg_set (const phy_info_t* phy_info_ptr, pcsdmux_muxmerge_datasel_ovrd_cfg_t* cfg);


    /**
     * @brief       plp_millenio_chal_pcsdmux_muxmerge_datasel_ovrd_cfg_get (const phy_info_t* phy_info_ptr, pcsdmux_muxmerge_datasel_ovrd_cfg_t* cfg)
     * @details     Get function for data-mux selection override config for MuxMerge functionality of PCSDMUX
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[out]  cfg: pointer to structure for config 
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_pcsdmux_muxmerge_datasel_ovrd_cfg_get (const phy_info_t* phy_info_ptr, pcsdmux_muxmerge_datasel_ovrd_cfg_t* cfg);


#ifdef __cplusplus
}
#endif

#endif
