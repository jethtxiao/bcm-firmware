/**
 *
 * @file    capi_pcs_premux.h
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

#ifndef CAPI_PCS_PREMUX_H
#define CAPI_PCS_PREMUX_H

#include "common_util.h"

#ifdef __cplusplus
extern "C" {
#endif

    /******************************************************
    ********    Structure and MACRO's
    ******************************************************/

    typedef enum premux_bndl_e {
        PREMUX_BNDL0  =  0,
        PREMUX_BNDL1  =  1,
        PREMUX_BNDL2  =  2,
        PREMUX_BNDL3  =  3
    } premux_bndl_t;

    typedef enum rd_ctrl_bndl_e {
        RD_CTRL_BNDL0  =  0,
        RD_CTRL_BNDL1  =  1,
        RD_CTRL_BNDL2  =  2,
        RD_CTRL_BNDL3  =  3
    } rd_ctrl_bndl_t;

    /****************************************************************************
    ********    MACRO's Definition for initializing structures defined above
    ****************************************************************************/

    typedef struct premux_afifo_bndl_cfg_s {
        uint8_t bndl_ctrl_en_ovrd;                  /*!< premux afifo control enable override enable for bundle */
        uint8_t bndl_ctrl_en_oval;                  /*!< premux afifo control enable override value for bundle */
        uint8_t bndl_wdmux_ovrd;                    /*!< premux afifo data-mux select override enable for bundle */
        uint8_t bndl_wdmux_oval;                    /*!< premux afifo data-mux select override value for bundle */
    } premux_afifo_bndl_cfg_t;                      /*!< premux afifo bundle config structure */

    typedef struct premux_bndl_block_en_cnfg_s {
        uint8_t    bndl_en_ovrd_en_cnfg;                /*!< Override enable to bndl processing enable */
        uint8_t    bndl_en_ovrd_val_cnfg;               /*!< Override value to bndl processing enable */
        uint8_t    bndl_am_drop_en_ovrd_en_cnfg; /*!< Override to enable PCS replacement signal (RS) functionality */
        uint8_t    bndl_am_drop_en_ovrd_val_cnfg; /*!< Override value for am_drop_en signal */
        uint8_t    bndl_dscr_en_ovrd_en_cnfg; /*!< Override to enable PCS scrambler functionality */
        uint8_t    bndl_dscr_en_ovrd_val_cnfg; /*!< Override value for dscr_en signal */
        uint8_t    bndl_am_rate_comp_en_ovrd_en_cnfg; /*!< Override to enable AM gapper functionality */
        uint8_t    bndl_am_rate_comp_en_ovrd_val_cnfg; /*!< Override value for pcs_block_mon_en signal */
    } premux_block_en_cnfg_t;


   typedef struct premux_pattchk_cnfg_s {
      uint8_t    patt_chk_sh_mask_cnfg; /*!< Pattern  checker sync header mask config for patt_chk */
      uint8_t    patt_chk_sh_val_cnfg; /*!< Pattern  checker sync header value config for patt_chk */
      uint64_t   patt_chk_word_cnfg; /*!< Pattern  checker pattern config for patt_chk */
      uint8_t    patt_chk_saturation_en_cnfg; /*!< Pattern  checker saturation enable config for patt_chk */
      uint8_t    patt_chk_blk_err_cnt_en_cnfg; /*!< Configuration to enable reporting block error counter instead of bit error in patt_chk */
   } premux_pattchk_cnfg_t;


   typedef struct premux_pattchk_s {
      premux_pattchk_cnfg_t premux_pattchk_cnfg_bndl0;
      premux_pattchk_cnfg_t premux_pattchk_cnfg_bndl1;
      premux_pattchk_cnfg_t premux_pattchk_cnfg_bndl2;
      premux_pattchk_cnfg_t premux_pattchk_cnfg_bndl3;
   } premux_pattchk_t;

   typedef struct {
      uint64_t   patt_chk_err_cnt_stat; /*!< Pattern  checker error counter status for patt_chk */
   } premux_pattchk_err_stat_t;

    typedef struct premux_rd_ctrl_cnfg_s {
        uint8_t    rd_ctrl_bndl_en_ovrd_en_cnfg; /*!< Override for bundle_en in read control logic */
        uint8_t    rd_ctrl_bndl_en_ovrd_val_cnfg; /*!< Override value for bundle_en override enable */
        uint8_t    rd_ctrl_bndl_am_cycle_ovrd_en_cnfg; /*!< Override for number of AM cycles in read control logic */
        uint8_t    rd_ctrl_bndl_am_cycle_ovrd_val_cnfg; /*!< Override value for am_cycle override enable */
        uint8_t    rd_ctrl_bndl_am_interval_ovrd_en_cnfg; /*!< Override for AM interval in read control logic */
        uint32_t   rd_ctrl_bndl_am_interval_ovrd_val_cnfg; /*!< Override value for am_cycle override enable */
    } premux_rd_ctrl_cnfg_t;

    typedef struct premux_rd_ctrl_rd_en_sel_cnfg_s {
        uint8_t    rd_ctrl_ln0_rd_en_sel_ovrd_en_cnfg; /*!< Override for rd_en output selection in read control logic */
        uint8_t    rd_ctrl_ln0_rd_en_sel_ovrd_val_cnfg; /*!< Override value for rd_en output selection */
        uint8_t    rd_ctrl_ln1_rd_en_sel_ovrd_en_cnfg; /*!< Override for rd_en output selection in read control logic */
        uint8_t    rd_ctrl_ln1_rd_en_sel_ovrd_val_cnfg; /*!< Override value for rd_en output selection */
        uint8_t    rd_ctrl_ln2_rd_en_sel_ovrd_en_cnfg; /*!< Override for rd_en output selection in read control logic */
        uint8_t    rd_ctrl_ln2_rd_en_sel_ovrd_val_cnfg; /*!< Override value for rd_en output selection */
        uint8_t    rd_ctrl_ln3_rd_en_sel_ovrd_en_cnfg; /*!< Override for rd_en output selection in read control logic */
        uint8_t    rd_ctrl_ln3_rd_en_sel_ovrd_val_cnfg; /*!< Override value for rd_en output selection */
        uint8_t    rd_ctrl_ln4_rd_en_sel_ovrd_en_cnfg; /*!< Override for rd_en output selection in read control logic */
        uint8_t    rd_ctrl_ln4_rd_en_sel_ovrd_val_cnfg; /*!< Override value for rd_en output selection */
        uint8_t    rd_ctrl_ln5_rd_en_sel_ovrd_en_cnfg; /*!< Override for rd_en output selection in read control logic */
        uint8_t    rd_ctrl_ln5_rd_en_sel_ovrd_val_cnfg; /*!< Override value for rd_en output selection */
        uint8_t    rd_ctrl_ln6_rd_en_sel_ovrd_en_cnfg; /*!< Override for rd_en output selection in read control logic */
        uint8_t    rd_ctrl_ln6_rd_en_sel_ovrd_val_cnfg; /*!< Override value for rd_en output selection */
        uint8_t    rd_ctrl_ln7_rd_en_sel_ovrd_en_cnfg; /*!< Override for rd_en output selection in read control logic */
        uint8_t    rd_ctrl_ln7_rd_en_sel_ovrd_val_cnfg; /*!< Override value for rd_en output selection */
    } premux_rd_ctrl_rd_en_sel_cnfg_t;

    typedef struct premux_rd_ctrl_lanesel_cnfg_s {
        uint8_t    rd_ctrl_rd_en_sel_ovrd_en_cnfg_ln [8]; /*!< Override for rd_en output selection in read control logic */
        uint8_t    rd_ctrl_rd_en_sel_ovrd_val_cnfg_ln [8]; /*!< Override value for rd_en output selection */
    } premux_rd_ctrl_lanesel_cnfg_t;

    typedef struct premux_hi_ber_gen_cnfg_s {
        uint8_t    bndl_hi_ber_en_ovrd_en_cnfg; /*!< Override to configure HI_BER monitoring */
        uint8_t    bndl_hi_ber_en_ovrd_val_cnfg; /*!< Override value to enable HI_BER monitoring */
        uint8_t    bndl_hi_ber_win_sz_ovrd_en_cnfg; /*!< Override to configure window size value for HI_BER defect generation */
        uint32_t   bndl_hi_ber_win_sz_ovrd_val_cnfg; /*!< Override value of window size for HI-BER defect generation */
        uint8_t    bndl_hi_ber_err_thresh_ovrd_en_cnfg; /*!< Override to configure error threshold value for HI_BER defect generation */
        uint16_t   bndl_hi_ber_err_thresh_ovrd_val_cnfg; /*!< Override value of error threshod for HI-BER defect generation */
    } premux_hi_ber_gen_cnfg_t;
        /*uint8_t    bndl_hi_ber_soft_rst_en_cnfg;*/ /*!< Soft reset for HI_BER monitoring */
        /*uint8_t    bndl_hi_ber_err_cntr_clr_cnfg;*/ /*!< Configuration field to latch/clear the HI_BER error counter */
        /*uint32_t   bndl_hi_ber_cnt_val;*/ /*!< Error counter to report the ber_count for bndl */

    typedef struct premux_lf_gen_cnfg_s {
        uint8_t    bndl_lf_en_ovrd_en_cnfg; /*!< Override to configure LF monitoring */
        uint8_t    bndl_lf_en_ovrd_val_cnfg; /*!< Override value to enable LF monitoring */
        uint8_t    bndl_lf_col_cnt_ovrd_en_cnfg; /*!< Override to configure column count value for LF defect generation */
        uint8_t    bndl_lf_col_cnt_ovrd_val_cnfg; /*!< Override value of column count for LF defect generation */
        uint8_t    bndl_lf_seq_cnt_ovrd_en_cnfg; /*!< Override to configure sequence count value for LF defect generation */
        uint8_t    bndl_lf_seq_cnt_ovrd_val_cnfg; /*!< Override value of sequence count for LF defect generation */
        uint8_t    bndl_lf_gen_hi_ber_mask_en_cnfg; /*!< HI_BER mask configuration to mask hi_ber indication for generation of LF defect */
    } premux_lf_gen_cnfg_t;
        /*uint8_t    bndl_lf_soft_rst_en_cnfg;*/ /*!< Soft reset for LF monitoring */


    /****************************************************************************
    ********    MACRO Definition for initializing structures defined above
    ****************************************************************************/

    #define INIT_PREMUX_BLOCK_EN_CNFG_S(X)  \
    do  {   \
        X.bndl_am_drop_en_ovrd_en_cnfg = 0; \
        X.bndl_am_drop_en_ovrd_val_cnfg = 0; \
        X.bndl_dscr_en_ovrd_en_cnfg = 0; \
        X.bndl_dscr_en_ovrd_val_cnfg = 0; \
        X.bndl_am_rate_comp_en_ovrd_en_cnfg = 0; \
        X.bndl_am_rate_comp_en_ovrd_val_cnfg = 0; \
    }   while(0)

    #define INITPTR_PREMUX_BLOCK_EN_CNFG_S(X)  \
    do  {   \
        X->bndl_am_drop_en_ovrd_en_cnfg = 0; \
        X->bndl_am_drop_en_ovrd_val_cnfg = 0; \
        X->bndl_dscr_en_ovrd_en_cnfg = 0; \
        X->bndl_dscr_en_ovrd_val_cnfg = 0; \
        X->bndl_am_rate_comp_en_ovrd_en_cnfg = 0; \
        X->bndl_am_rate_comp_en_ovrd_val_cnfg = 0; \
    }   while(0)


#define INIT_PREMUX_PATTCHK_CNFG_S(X)  \
   do \
   {  \
      X.patt_chk_sh_mask_cnfg = 0; \
      X.patt_chk_sh_val_cnfg = 0; \
      X.patt_chk_word_cnfg = 0; \
      X.patt_chk_saturation_en_cnfg = 0; \
      X.patt_chk_blk_err_cnt_en_cnfg = 0; \
   }  \
   while(0)

#define INITPTR_PREMUX_PATTCHK_CNFG_S(X)  \
   do \
   {  \
      X->patt_chk_sh_mask_cnfg = 0; \
      X->patt_chk_sh_val_cnfg = 0; \
      X->patt_chk_word_cnfg = 0; \
      X->patt_chk_saturation_en_cnfg = 0; \
      X->patt_chk_blk_err_cnt_en_cnfg = 0; \
   }  \
   while(0)

#define INIT_PREMUX_PATTCHK_S(X) \
   do \
    { \
        INIT_PREMUX_PATTCHK_CNFG_S (X.premux_pattchk_cnfg_bndl0); \
        INIT_PREMUX_PATTCHK_CNFG_S (X.premux_pattchk_cnfg_bndl1); \
        INIT_PREMUX_PATTCHK_CNFG_S (X.premux_pattchk_cnfg_bndl2); \
        INIT_PREMUX_PATTCHK_CNFG_S (X.premux_pattchk_cnfg_bndl3); \
    } \
    while(0)

#define INITPTR_PREMUX_PATTCHK_S(X) \
   do \
    { \
        INITPTR_PREMUX_PATTCHK_CNFG_S (X->premux_pattchk_cnfg_bndl0); \
        INITPTR_PREMUX_PATTCHK_CNFG_S (X->premux_pattchk_cnfg_bndl1); \
        INITPTR_PREMUX_PATTCHK_CNFG_S (X->premux_pattchk_cnfg_bndl2); \
        INITPTR_PREMUX_PATTCHK_CNFG_S (X->premux_pattchk_cnfg_bndl3); \
    } \
    while(0)

   
#define INIT_PREMUX_RD_CTRL_CNFG_S(X)   \
    do  {   \
        X.rd_ctrl_bndl_en_ovrd_en_cnfg = 0; \
        X.rd_ctrl_bndl_en_ovrd_val_cnfg = 0; \
        X.rd_ctrl_bndl_am_cycle_ovrd_en_cnfg = 0; \
        X.rd_ctrl_bndl_am_cycle_ovrd_val_cnfg = 0; \
        X.rd_ctrl_bndl_am_interval_ovrd_en_cnfg = 0; \
        X.rd_ctrl_bndl_am_interval_ovrd_val_cnfg = 0; \
    }   while(0)

#define INITPTR_PREMUX_RD_CTRL_CNFG_S(X)   \
    do  {   \
        X->rd_ctrl_bndl_en_ovrd_en_cnfg = 0; \
        X->rd_ctrl_bndl_en_ovrd_val_cnfg = 0; \
        X->rd_ctrl_bndl_am_cycle_ovrd_en_cnfg = 0; \
        X->rd_ctrl_bndl_am_cycle_ovrd_val_cnfg = 0; \
        X->rd_ctrl_bndl_am_interval_ovrd_en_cnfg = 0; \
        X->rd_ctrl_bndl_am_interval_ovrd_val_cnfg = 0; \
    }   while(0)


#define INIT_RD_CTRL_RD_EN_SEL_CNFG_S(X)    \
    do  {   \
        X.rd_ctrl_ln0_rd_en_sel_ovrd_en_cnfg = 0; \
        X.rd_ctrl_ln0_rd_en_sel_ovrd_val_cnfg = 0; \
        X.rd_ctrl_ln1_rd_en_sel_ovrd_en_cnfg = 0; \
        X.rd_ctrl_ln1_rd_en_sel_ovrd_val_cnfg = 0; \
        X.rd_ctrl_ln2_rd_en_sel_ovrd_en_cnfg = 0; \
        X.rd_ctrl_ln2_rd_en_sel_ovrd_val_cnfg = 0; \
        X.rd_ctrl_ln3_rd_en_sel_ovrd_en_cnfg = 0; \
        X.rd_ctrl_ln3_rd_en_sel_ovrd_val_cnfg = 0; \
        X.rd_ctrl_ln4_rd_en_sel_ovrd_en_cnfg = 0; \
        X.rd_ctrl_ln4_rd_en_sel_ovrd_val_cnfg = 0; \
        X.rd_ctrl_ln5_rd_en_sel_ovrd_en_cnfg = 0; \
        X.rd_ctrl_ln5_rd_en_sel_ovrd_val_cnfg = 0; \
        X.rd_ctrl_ln6_rd_en_sel_ovrd_en_cnfg = 0; \
        X.rd_ctrl_ln6_rd_en_sel_ovrd_val_cnfg = 0; \
        X.rd_ctrl_ln7_rd_en_sel_ovrd_en_cnfg = 0; \
        X.rd_ctrl_ln7_rd_en_sel_ovrd_val_cnfg = 0; \
    }   while(0)

#define INITPTR_RD_CTRL_RD_EN_SEL_CNFG_S(X)    \
    do  {   \
        X->rd_ctrl_ln0_rd_en_sel_ovrd_en_cnfg = 0; \
        X->rd_ctrl_ln0_rd_en_sel_ovrd_val_cnfg = 0; \
        X->rd_ctrl_ln1_rd_en_sel_ovrd_en_cnfg = 0; \
        X->rd_ctrl_ln1_rd_en_sel_ovrd_val_cnfg = 0; \
        X->rd_ctrl_ln2_rd_en_sel_ovrd_en_cnfg = 0; \
        X->rd_ctrl_ln2_rd_en_sel_ovrd_val_cnfg = 0; \
        X->rd_ctrl_ln3_rd_en_sel_ovrd_en_cnfg = 0; \
        X->rd_ctrl_ln3_rd_en_sel_ovrd_val_cnfg = 0; \
        X->rd_ctrl_ln4_rd_en_sel_ovrd_en_cnfg = 0; \
        X->rd_ctrl_ln4_rd_en_sel_ovrd_val_cnfg = 0; \
        X->rd_ctrl_ln5_rd_en_sel_ovrd_en_cnfg = 0; \
        X->rd_ctrl_ln5_rd_en_sel_ovrd_val_cnfg = 0; \
        X->rd_ctrl_ln6_rd_en_sel_ovrd_en_cnfg = 0; \
        X->rd_ctrl_ln6_rd_en_sel_ovrd_val_cnfg = 0; \
        X->rd_ctrl_ln7_rd_en_sel_ovrd_en_cnfg = 0; \
        X->rd_ctrl_ln7_rd_en_sel_ovrd_val_cnfg = 0; \
    }   while(0)

#define INIT_RD_CTRL_LANESEL_CNFG_S(X)  \
    do {    \
        plp_millenio_util_memset ((void*)&X, 0, sizeof(premux_rd_ctrl_lanesel_cnfg_t));    \
    } while(0)

#define INITPTR_RD_CTRL_LANESEL_CNFG_S(X)  \
    do {    \
        plp_millenio_util_memset ((void*)X, 0, sizeof(premux_rd_ctrl_lanesel_cnfg_t));    \
    } while(0)

#define INIT_PREMUX_HI_BER_GEN_CNFG_S(X)   \
    do  {   \
        X.bndl_hi_ber_en_ovrd_en_cnfg = 0; \
        X.bndl_hi_ber_en_ovrd_val_cnfg = 0; \
        X.bndl_hi_ber_win_sz_ovrd_en_cnfg = 0; \
        X.bndl_hi_ber_err_thresh_ovrd_en_cnfg = 0; \
    }   while(0)

    #define INITPTR_PREMUX_HI_BER_GEN_CNFG_S(X)   \
    do  {   \
        X->bndl_hi_ber_en_ovrd_en_cnfg = 0; \
        X->bndl_hi_ber_en_ovrd_val_cnfg = 0; \
        X->bndl_hi_ber_win_sz_ovrd_en_cnfg = 0; \
        X->bndl_hi_ber_err_thresh_ovrd_en_cnfg = 0; \
    }   while(0)

    #define INIT_PREMUX_LF_GEN_CNFG_S(X)   \
    do  {   \
        X.bndl_lf_en_ovrd_en_cnfg = 0; \
        X.bndl_lf_en_ovrd_val_cnfg = 0; \
        X.bndl_lf_col_cnt_ovrd_en_cnfg = 0; \
        X.bndl_lf_seq_cnt_ovrd_en_cnfg = 0; \
        X.bndl_lf_gen_hi_ber_mask_en_cnfg = 0; \
    }   while(0)

    #define INITPTR_PREMUX_LF_GEN_CNFG_S(X)   \
    do  {   \
        X->bndl_lf_en_ovrd_en_cnfg = 0; \
        X->bndl_lf_en_ovrd_val_cnfg = 0; \
        X->bndl_lf_col_cnt_ovrd_en_cnfg = 0; \
        X->bndl_lf_seq_cnt_ovrd_en_cnfg = 0; \
        X->bndl_lf_gen_hi_ber_mask_en_cnfg = 0; \
    }   while(0)


    /***************************************************************
    *********   CAPI function declaration
    ***************************************************************/

    /**
     * @brief       plp_millenio_chal_premux_am_drop_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_block_en_cnfg_t *cfg)
     * @details     Set pattern checker configuration for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @param[in]   cfg: pointer to corresponding structure <premux_block_en_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_am_drop_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_block_en_cnfg_t *cfg);


    /**
     * @brief      plp_millenio_chal_premux_rd_ctrl_cnfg_set(const phy_info_t* phy_info_ptr, rd_ctrl_bndl_t glb_in, premux_rd_ctrl_cnfg_t *cfg)
     * @details     
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Bundle number for rd_ctrl logic. Different from premux bundle number
     * @param[in]   cfg: pointer to corresponding structure <premux_rd_ctrl_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
    **/
    return_result_t plp_millenio_chal_premux_rd_ctrl_cnfg_set(const phy_info_t* phy_info_ptr, rd_ctrl_bndl_t glb_in, premux_rd_ctrl_cnfg_t *cfg);


    /**
     * @brief      plp_millenio_chal_premux_rd_ctrl_cnfg_get(const phy_info_t* phy_info_ptr, rd_ctrl_bndl_t glb_in, premux_rd_ctrl_cnfg_t *cfg)
     * @details     
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Bundle number for rd_ctrl logic. Different from premux bundle number
     * @param[in]   cfg: pointer to corresponding structure <premux_rd_ctrl_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
    **/
    return_result_t plp_millenio_chal_premux_rd_ctrl_cnfg_get(const phy_info_t* phy_info_ptr, rd_ctrl_bndl_t glb_in, premux_rd_ctrl_cnfg_t *cfg);

    /**
     * @brief      plp_millenio_chal_premux_rd_ctrl_lanesel_cnfg_set(const phy_info_t* phy_info_ptr, uint8_t ln_wr_mask, premux_rd_ctrl_lanesel_cnfg_t *cfg)
     * @details     
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   ln_wr_mask: 8 bit lane write mask to indicate which lanes are to be written. Other lanes will not be touched.
     * @param[in]   cfg: pointer to corresponding structure <premux_rd_ctrl_lanesel_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_rd_ctrl_lanesel_cnfg_set(const phy_info_t* phy_info_ptr, uint8_t ln_wr_mask, premux_rd_ctrl_lanesel_cnfg_t *cfg);


    /**
     * @brief      plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_set(const phy_info_t* phy_info_ptr, uint8_t ln_wr_mask, premux_rd_ctrl_rd_en_sel_cnfg_t *cfg)
     * @details     
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   ln_wr_mask: 8 bit lane write mask to indicate which lanes are to be written. Other lanes will not be touched.
     * @param[in]   cfg: pointer to corresponding structure <premux_rd_ctrl_rd_en_sel_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
    **/
    return_result_t plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_set(const phy_info_t* phy_info_ptr, uint8_t ln_wr_mask, premux_rd_ctrl_rd_en_sel_cnfg_t *cfg);


    /**
     * @brief      plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_get(const phy_info_t* phy_info_ptr, uint8_t ln_wr_mask, premux_rd_ctrl_rd_en_sel_cnfg_t *cfg)
     * @details     
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   ln_wr_mask: 8 bit lane write mask to indicate which lanes are to be written. Other lanes will not be touched.
     * @param[in]   cfg: pointer to corresponding structure <premux_rd_ctrl_rd_en_sel_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
    **/
    return_result_t plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_get(const phy_info_t* phy_info_ptr, uint8_t ln_wr_mask, premux_rd_ctrl_rd_en_sel_cnfg_t *cfg);


    /**
    * @brief       plp_millenio_chal_premux_pattchk_en_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint16_t set_val)
    * @details     Set pattern checker configuration for selected bundle in pcs_premux. 
    * @property    
    * @public  
    * @private 
    * @example 
    *
    * @param[in]   phy_info_ptr: Pointer to base address structure
    * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
    * @param[in]   set_val: Value to be configured for patt_chk_en
    * @return      return_result_t: ENUM return status code as success/warning/error 
    **/
   return_result_t plp_millenio_chal_premux_pattchk_en_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint16_t set_val);


   /**
     * @brief       plp_millenio_chal_premux_patt_chk_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_pattchk_cnfg_t *cfg)
     * @details     Set pattern checker configuration for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @param[in]   cfg: pointer to corresponding structure <premux_pattchk_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_patt_chk_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_pattchk_cnfg_t *cfg);


    /**
     * @brief       plp_millenio_chal_premux_patt_chk_cnfg_clr(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_pattchk_cnfg_t *cfg)
     * @details     Read pattern checker configuration for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @param[in]   cfg: pointer to corresponding structure <premux_pattchk_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_patt_chk_cnfg_clr(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_pattchk_cnfg_t *cfg);

   /**
    * @brief       plp_millenio_chal_premux_config_pattchk(const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, premux_bndl_t glb_in, premux_pattchk_t *cfg)
    * @details     Set pattern checker configuration for selected bundle in pcs_premux. 
    * @property    
    * @public  
    * @private 
    * @example 
    *
    * @param[in]   phy_info_ptr: Pointer to base address structure
    * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
    * @param[in]   cfg: pointer to corresponding structure <premux_pattchk_t>
    * @return      return_result_t: ENUM return status code as success/warning/error 
    **/
   return_result_t plp_millenio_chal_premux_config_pattchk(const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, premux_bndl_t glb_in, premux_pattchk_t *cfg);

    /**
     * @brief       plp_millenio_chal_premux_patt_chk_err_cnt_get(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_pattchk_err_stat_t *cfg)
     * @details     Read pattern checker error counter for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @param[in]   cfg: pointer to corresponding structure <premux_pattchk_err_stat_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_patt_chk_err_cnt_get(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_pattchk_err_stat_t *cfg);


    /**
     * @brief       plp_millenio_chal_premux_patt_chk_err_cnt_clr(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in)
     * @details     Clear pattern checker error counter for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_patt_chk_err_cnt_clr(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in);


    /**
     * @brief       plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in)
     * @details     Clear pattern checker internal error counter for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in);


    /**
     * @brief       plp_millenio_chal_premux_patt_chk_top (const phy_info_t* phy_info_ptr, uint8_t port_mode_in, pcs_glb_info_t* glb_info, uint8_t test_num)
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
     *                          1   :   "enable FIX_PATT chk",
     *                          2   :   "disable FIX_PATT chk",
     *                          3   :   "get error count status",
     *                          4   :   "Enable block error count mode (Disable bit error mode)",
     *                          5   :   "Enable bit error count mode (Disable block error mode)",
     *                          6   :   "configure FIX_PATT static config (SH, Word, SH check mask)",
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_patt_chk_top (phy_info_t* phy_info_ptr, uint8_t port_mode, pcs_glb_info_t* glb_info, uint8_t test_num);

    /**
     * @brief       plp_millenio_chal_premux_hi_ber_gen_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_hi_ber_gen_cnfg_t *cfg)
     * @details     Hi-Ber gen config enable for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @param[in]   cfg: pointer to corresponding structure <premux_hi_ber_gen_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_hi_ber_gen_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_hi_ber_gen_cnfg_t *cfg);

    /**
     * @brief       plp_millenio_chal_premux_hi_ber_winsz_thresh_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_hi_ber_gen_cnfg_t *cfg)
     * @details     Hi-Ber gen config enable for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @param[in]   cfg: pointer to corresponding structure <premux_hi_ber_gen_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_hi_ber_winsz_thresh_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_hi_ber_gen_cnfg_t *cfg);

    /**
     * @brief       plp_millenio_chal_premux_hi_ber_soft_rst_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint16_t set_rst_val)
     * @details     Hi-Ber gen config enable for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @param[in]   cfg: pointer to corresponding structure <premux_hi_ber_gen_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_hi_ber_soft_rst_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint16_t set_rst_val);

    /**
     * @brief       plp_millenio_chal_premux_hi_ber_cntr_clr_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint16_t set_rst_val)
     * @details     Hi-Ber gen config enable for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @param[in]   set_rst_val: uint16_t 
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_hi_ber_cntr_clr_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint16_t set_rst_val);

    /**
     * @brief       plp_millenio_chal_premux_hi_ber_cntr_val_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint32_t hi_ber_cntr_val)
     * @details     Hi-Ber gen config enable for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @param[in]   hi_ber_cntr_val: uint32_t 
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_hi_ber_cntr_val_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint32_t hi_ber_cntr_val);
    

    /**
     * @brief       plp_millenio_chal_premux_afifo_block_cnfg_set (const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_afifo_bndl_cfg_t* cfg)
     * @details     Afifo control/dmux programming for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @param[in]   cfg: structure pointer for afifo bundle config 
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_afifo_block_cnfg_set (const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_afifo_bndl_cfg_t* cfg);

    /**
    * @brief       plp_millenio_chal_premux_dscr_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_block_en_cnfg_t *cfg_ptr)
    * @details     Set descrambler enable configuration for selected bundle in pcs_premux. 
    * @property    
    * @public  
    * @private 
    * @example 
    *
    * @param[in]   phy_info_ptr: Pointer to base address structure
    * @param[in]   glb_in: Global inputs (premux bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
    * @param[in]   cfg_ptr: pointer to corresponding structure <premux_block_en_cnfg_t>
    * @return      return_result_t: ENUM return status code as success/warning/error 
    **/
    return_result_t plp_millenio_chal_premux_dscr_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_block_en_cnfg_t *cfg_ptr);
    

    /**
     * @brief       plp_millenio_chal_premux_bndl_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_block_en_cnfg_t *cfg_ptr)
     * @details     Set descrambler enable configuration for selected bundle in pcs_premux. 
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure
     * @param[in]   glb_in: Global inputs (premux bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
     * @param[in]   cfg_ptr: pointer to corresponding structure <premux_block_en_cnfg_t>
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_chal_premux_bndl_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_block_en_cnfg_t *cfg_ptr);


#ifdef __cplusplus
}
#endif

#endif
