/**
 *
 * @file    capi_pcs_premux.c
 * @author  Firmware Team
 * @date     12/01/2016
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   this file includes cHAL function implementation for PCS DMUX ING Unit logic
 *
 * @section
 * 
 */

#include "string.h"
#include "regs_common.h"
#include "capi_rst.h"
#include "capi_common.h"
#include "common_util.h"
#include "capi_pcs_common.h"
#include "capi_pcs_premux.h"
#include "capi_pcs_postmux.h"

/***************************************************************
**  const definition for register access
***************************************************************/

const uint32_t plp_millenio_premux_bndl_en_cnfg_addr[4] = {
    PCS_PREMUX_PREMUX_BNDL0_EN_CNFG_REGISTER,    
    PCS_PREMUX_PREMUX_BNDL1_EN_CNFG_REGISTER,    
    PCS_PREMUX_PREMUX_BNDL2_EN_CNFG_REGISTER,    
    PCS_PREMUX_PREMUX_BNDL3_EN_CNFG_REGISTER
};

const uint32_t plp_millenio_premux_block_en_cnfg_addr[4] = {
    PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER,    
    PCS_PREMUX_PREMUX_BNDL1_BLOCK_EN_CNFG_REGISTER,    
    PCS_PREMUX_PREMUX_BNDL2_BLOCK_EN_CNFG_REGISTER,    
    PCS_PREMUX_PREMUX_BNDL3_BLOCK_EN_CNFG_REGISTER
};

const uint32_t plp_millenio_premux_deft_gen_cnfg_addr[4] = {
    PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER,    
    PCS_PREMUX_BNDL1_DEFT_GEN_CNFG_REGISTER,    
    PCS_PREMUX_BNDL2_DEFT_GEN_CNFG_REGISTER,    
    PCS_PREMUX_BNDL3_DEFT_GEN_CNFG_REGISTER    
};

const uint32_t plp_millenio_premux_thresh_ovrd_val_cnfg_addr[4] = {
    PCS_PREMUX_BNDL0_HI_BER_ERR_THRESH_OVRD_VAL_CNFG_REGISTER,    
    PCS_PREMUX_BNDL1_HI_BER_ERR_THRESH_OVRD_VAL_CNFG_REGISTER,    
    PCS_PREMUX_BNDL2_HI_BER_ERR_THRESH_OVRD_VAL_CNFG_REGISTER,    
    PCS_PREMUX_BNDL3_HI_BER_ERR_THRESH_OVRD_VAL_CNFG_REGISTER    
};

const uint32_t plp_millenio_premux_hi_ber_winsz_lsb_cnfg_addr[4] = {
    PCS_PREMUX_BNDL0_HI_BER_LSB_CNTR_REGISTER,    
    PCS_PREMUX_BNDL1_HI_BER_LSB_CNTR_REGISTER,    
    PCS_PREMUX_BNDL2_HI_BER_LSB_CNTR_REGISTER,    
    PCS_PREMUX_BNDL3_HI_BER_LSB_CNTR_REGISTER    
};

const uint32_t plp_millenio_premux_hi_ber_winsz_msb_cnfg_addr[4] = {
    PCS_PREMUX_BNDL0_HI_BER_MSB_CNTR_REGISTER,    
    PCS_PREMUX_BNDL1_HI_BER_MSB_CNTR_REGISTER,    
    PCS_PREMUX_BNDL2_HI_BER_MSB_CNTR_REGISTER,    
    PCS_PREMUX_BNDL3_HI_BER_MSB_CNTR_REGISTER    
};

const uint32_t plp_millenio_premux_hi_ber_lsb_cntr_cnfg_addr[4] = {
    PCS_PREMUX_BNDL0_HI_BER_WIN_SZ_OVRD_VAL_LSB_CNFG_REGISTER,    
    PCS_PREMUX_BNDL1_HI_BER_WIN_SZ_OVRD_VAL_LSB_CNFG_REGISTER,    
    PCS_PREMUX_BNDL2_HI_BER_WIN_SZ_OVRD_VAL_LSB_CNFG_REGISTER,    
    PCS_PREMUX_BNDL3_HI_BER_WIN_SZ_OVRD_VAL_LSB_CNFG_REGISTER    
};

const uint32_t plp_millenio_premux_hi_ber_msb_cntr_cnfg_addr[4] = {
    PCS_PREMUX_BNDL0_HI_BER_WIN_SZ_OVRD_VAL_MSB_CNFG_REGISTER,    
    PCS_PREMUX_BNDL1_HI_BER_WIN_SZ_OVRD_VAL_MSB_CNFG_REGISTER,    
    PCS_PREMUX_BNDL2_HI_BER_WIN_SZ_OVRD_VAL_MSB_CNFG_REGISTER,    
    PCS_PREMUX_BNDL3_HI_BER_WIN_SZ_OVRD_VAL_MSB_CNFG_REGISTER    
};

const uint32_t plp_millenio_premux_rd_ctrl_cnfg1_reg_addr[4] = {
    QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR,
    QUAD_SLV01_RD_CTRL_BNDL1_CNFG1_REGISTER_PCS_MISC_EGR,
    QUAD_SLV01_RD_CTRL_BNDL2_CNFG1_REGISTER_PCS_MISC_EGR,
    QUAD_SLV01_RD_CTRL_BNDL3_CNFG1_REGISTER_PCS_MISC_EGR
};

const uint32_t plp_millenio_premux_rd_ctrl_cnfg2_reg_addr[4] = {
    QUAD_SLV01_RD_CTRL_BNDL0_CNFG2_REGISTER_PCS_MISC_EGR,
    QUAD_SLV01_RD_CTRL_BNDL1_CNFG2_REGISTER_PCS_MISC_EGR,
    QUAD_SLV01_RD_CTRL_BNDL2_CNFG2_REGISTER_PCS_MISC_EGR,
    QUAD_SLV01_RD_CTRL_BNDL3_CNFG2_REGISTER_PCS_MISC_EGR
};

const uint32_t plp_millenio_premux_pattchk_reg_addr[4] = {
    PCS_PREMUX_PATT_CHK0_CNFG_REGISTER,    
    PCS_PREMUX_PATT_CHK1_CNFG_REGISTER,    
    PCS_PREMUX_PATT_CHK2_CNFG_REGISTER,    
    PCS_PREMUX_PATT_CHK3_CNFG_REGISTER    
};

const uint32_t plp_millenio_premux_pattchk_word_cfg_addr[16] = {
    PCS_PREMUX_PATT_CHK0_WORD0_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK0_WORD1_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK0_WORD2_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK0_WORD3_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK1_WORD0_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK1_WORD1_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK1_WORD2_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK1_WORD3_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK2_WORD0_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK2_WORD1_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK2_WORD2_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK2_WORD3_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK3_WORD0_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK3_WORD1_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK3_WORD2_CNFG_REGISTER,
    PCS_PREMUX_PATT_CHK3_WORD3_CNFG_REGISTER
};

const uint32_t plp_millenio_premux_patt_chk_err_cnt_stat_addr[12] = {
    PCS_PREMUX_PATT_CHK0_ERR_CNT0_STAT_REGISTER,
    PCS_PREMUX_PATT_CHK0_ERR_CNT1_STAT_REGISTER,
    PCS_PREMUX_PATT_CHK0_ERR_CNT2_STAT_REGISTER,
    PCS_PREMUX_PATT_CHK1_ERR_CNT0_STAT_REGISTER,
    PCS_PREMUX_PATT_CHK1_ERR_CNT1_STAT_REGISTER,
    PCS_PREMUX_PATT_CHK1_ERR_CNT2_STAT_REGISTER,
    PCS_PREMUX_PATT_CHK2_ERR_CNT0_STAT_REGISTER,
    PCS_PREMUX_PATT_CHK2_ERR_CNT1_STAT_REGISTER,
    PCS_PREMUX_PATT_CHK2_ERR_CNT2_STAT_REGISTER,
    PCS_PREMUX_PATT_CHK3_ERR_CNT0_STAT_REGISTER,
    PCS_PREMUX_PATT_CHK3_ERR_CNT1_STAT_REGISTER,
    PCS_PREMUX_PATT_CHK3_ERR_CNT2_STAT_REGISTER
};

static uint32_t plp_millenio_premux_txfifo_en_ovrd_regs[4] = {
    PCS_PREMUX_BNDL0_TX_FIFO_CNFG1_REGISTER,
    PCS_PREMUX_BNDL1_TX_FIFO_CNFG1_REGISTER,
    PCS_PREMUX_BNDL2_TX_FIFO_CNFG1_REGISTER,
    PCS_PREMUX_BNDL3_TX_FIFO_CNFG1_REGISTER,
};

/***************************************************************
**  CAPI function definition
***************************************************************/

/**
 * @brief       plp_millenio_chal_premux_am_drop_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_block_en_cnfg_t *cfg_ptr)
 * @details     Set am drop enable configuration for selected bundle in pcs_premux. 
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
return_result_t plp_millenio_chal_premux_am_drop_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_block_en_cnfg_t *cfg_ptr)
{
   int retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (cfg_ptr == (premux_block_en_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = ( (((uint16_t)cfg_ptr->bndl_am_drop_en_ovrd_en_cnfg & 0x1) << PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_AM_DROP_EN_OVRD_EN_CNFG_SHIFT) |
                  (((uint16_t)cfg_ptr->bndl_am_drop_en_ovrd_val_cnfg & 0x1) << PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_AM_DROP_EN_OVRD_VAL_CNFG_SHIFT) );
        wmask = ( PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_AM_DROP_EN_OVRD_EN_CNFG_MASK |
                  PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_AM_DROP_EN_OVRD_VAL_CNFG_MASK);
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_block_en_cnfg_addr[glb_in], wmask, wdata );
    }   
   return (return_result_t)retVal;
}   /*  plp_millenio_chal_premux_am_drop_en_set */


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
return_result_t plp_millenio_chal_premux_dscr_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_block_en_cnfg_t *cfg_ptr)
{
   int retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (cfg_ptr == (premux_block_en_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = ( (((uint16_t)cfg_ptr->bndl_dscr_en_ovrd_en_cnfg & 0x1) << PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_DSCR_EN_OVRD_EN_CNFG_SHIFT) |
                  (((uint16_t)cfg_ptr->bndl_dscr_en_ovrd_val_cnfg & 0x1) << PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_DSCR_EN_OVRD_VAL_CNFG_SHIFT) );
        wmask = ( PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_DSCR_EN_OVRD_EN_CNFG_MASK |
                  PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_DSCR_EN_OVRD_VAL_CNFG_MASK);
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_block_en_cnfg_addr[glb_in], wmask, wdata );
    }   
   return (return_result_t)retVal;
}   /*  plp_millenio_chal_premux_dscr_en_set */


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
return_result_t plp_millenio_chal_premux_bndl_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_block_en_cnfg_t *cfg_ptr)
{
   int retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (cfg_ptr == (premux_block_en_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = ( (((uint16_t)cfg_ptr->bndl_en_ovrd_en_cnfg & 0x1) << PCS_PREMUX_PREMUX_BNDL0_EN_CNFG_REGISTER_BNDL0_EN_OVRD_EN_CNFG_SHIFT) |
                  (((uint16_t)cfg_ptr->bndl_en_ovrd_val_cnfg & 0x1) << PCS_PREMUX_PREMUX_BNDL0_EN_CNFG_REGISTER_BNDL0_EN_OVRD_VAL_CNFG_SHIFT) );
        wmask = ( PCS_PREMUX_PREMUX_BNDL0_EN_CNFG_REGISTER_BNDL0_EN_OVRD_EN_CNFG_MASK |
                  PCS_PREMUX_PREMUX_BNDL0_EN_CNFG_REGISTER_BNDL0_EN_OVRD_VAL_CNFG_MASK);
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_bndl_en_cnfg_addr[glb_in], wmask, wdata );
    }   
   return (return_result_t)retVal;
}   /*  plp_millenio_chal_premux_bndl_en_set */


/**
 * @brief       plp_millenio_chal_premux_patt_chk_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_pattchk_cnfg_t *cfg_ptr)
 * @details     Set pattern checker configuration for selected bundle in pcs_premux. 
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   glb_in: Global inputs (premux bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
 * @param[in]   cfg_ptr: pointer to corresponding structure <premux_pattchk_cnfg_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_premux_patt_chk_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_pattchk_cnfg_t *cfg_ptr)
{
    int retVal = RR_SUCCESS;
    int i = 0;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (cfg_ptr == (premux_pattchk_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        /*  configure patt_chk_cnfg register    */
        wdata = ((uint16_t)cfg_ptr->patt_chk_sh_mask_cnfg << PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SH_MASK_CNFG_SHIFT) +
                ((uint16_t)cfg_ptr->patt_chk_sh_val_cnfg << PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SH_VAL_CNFG_SHIFT) +
                ((uint16_t)cfg_ptr->patt_chk_saturation_en_cnfg << PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SATURATION_EN_CNFG_SHIFT);
        wmask = PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SH_MASK_CNFG_MASK |
                PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SH_VAL_CNFG_MASK | 
                PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SATURATION_EN_CNFG_MASK;
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_pattchk_reg_addr[glb_in], wmask, wdata );

        /*  configure patt_chk_word */
        for(i=0;i<=3;i++) {
          wdata = (uint16_t) ((cfg_ptr->patt_chk_word_cnfg >> (i*16)) & 0x000000000000ffff);
          hsip_wr_reg_(phy_info_ptr, plp_millenio_premux_pattchk_word_cfg_addr[4*glb_in+i], wdata);
        }

    }   
   return (return_result_t)retVal;
}   /*  plp_millenio_chal_premux_patt_chk_cnfg_set   */


/**
 * @brief       plp_millenio_chal_premux_patt_chk_cnfg_clr(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_pattchk_cnfg_t *cfg_ptr)
 * @details     Read pattern checker configuration for selected bundle in pcs_premux. 
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   glb_in: Global inputs (premux bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
 * @param[in]   cfg_ptr: pointer to corresponding structure <premux_pattchk_cnfg_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_premux_patt_chk_cnfg_clr(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_pattchk_cnfg_t *cfg_ptr)
{
   int retVal = RR_SUCCESS;
    int i = 0;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (cfg_ptr == (premux_pattchk_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = (0 << PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_EN_CNFG_SHIFT) +
                (0 << PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SH_MASK_CNFG_SHIFT) +
                (0 << PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SH_VAL_CNFG_SHIFT) +
                (0 << PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SATURATION_EN_CNFG_SHIFT) +
                (0 << PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_BLK_ERR_CNT_EN_CNFG_SHIFT);
        wmask = PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_EN_CNFG_MASK | PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SH_MASK_CNFG_MASK |
                PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SH_VAL_CNFG_MASK | PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SATURATION_EN_CNFG_MASK |
                PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_BLK_ERR_CNT_EN_CNFG_MASK;
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_pattchk_reg_addr[glb_in], wmask, wdata );
        for(i=0;i<=3;i++) {
          hsip_wr_reg_(phy_info_ptr, plp_millenio_premux_pattchk_word_cfg_addr[glb_in+i], 0x0000);
        }

    }   
   
   return (return_result_t)retVal;
}


/**
 * @brief       plp_millenio_chal_premux_patt_chk_err_cnt_get(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_pattchk_err_stat_t *cfg_ptr)
 * @details     Read pattern checker error counter for selected bundle in pcs_premux. 
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   glb_in: Global inputs (premux bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
 * @param[in]   cfg_ptr: pointer to corresponding structure <premux_pattchk_err_stat_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_premux_patt_chk_err_cnt_get(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_pattchk_err_stat_t *cfg_ptr)
{
   int retVal = RR_SUCCESS;
   int i=0;
   uint16_t wdata, wmask, rdata;
   uint64_t rd_err_cnt = 0;

   if (phy_info_ptr == (phy_info_t*) NULL) {
       retVal = RR_ERROR_NOT_INITIALIZED;
   } else {
        /*  Set the rdb error counter latch bit    */
        wdata = (0x0001 << PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_STAT_LATCH_CNFG_SHIFT);
        wmask = PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_STAT_LATCH_CNFG_MASK;
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_pattchk_reg_addr[glb_in], wmask, wdata );
        
        /*  Read the error counter status register and populate the structure with the value    */
        for(i=0;i<=2;i++) {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, plp_millenio_premux_patt_chk_err_cnt_stat_addr[3*glb_in+i]));
            rd_err_cnt = rd_err_cnt | ( ( (uint64_t)(rdata & 0xFFFF) ) << (i*16) );
        }
        cfg_ptr->patt_chk_err_cnt_stat = rd_err_cnt;

        /*  Clear the rdb error counter latch bit  */
        wdata = (0x0000);
        wmask = PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_STAT_LATCH_CNFG_MASK;
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_pattchk_reg_addr[glb_in], wmask, wdata );

   }   
   return (return_result_t)retVal;
}   /*  plp_millenio_chal_premux_patt_chk_err_cnt_get    */


/**
 * @brief       plp_millenio_chal_premux_patt_chk_err_cnt_clr(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in)
 * @details     Clear pattern checker error counter for selected bundle in pcs_premux. 
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   glb_in: Global inputs (premux bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_premux_patt_chk_err_cnt_clr(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in)
{
   int retVal = RR_SUCCESS;
   uint16_t wdata, wmask;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        /*  Set the rdb error counter clear bit    */
        wdata = (0x0001 << PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_STAT_CLEAR_CNFG_SHIFT);
        wmask = PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_STAT_CLEAR_CNFG_MASK;
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_pattchk_reg_addr[glb_in], wmask, wdata );
        /*  Clear the rdb error counter clear bit  */
        wdata = (0x0000);
        wmask = PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_STAT_CLEAR_CNFG_MASK;
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_pattchk_reg_addr[glb_in], wmask, wdata );
    }   
   return (return_result_t)retVal;
}   /*  plp_millenio_chal_premux_patt_chk_err_cnt_clr    */


/**
 * @brief       plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in)
 * @details     Clear pattern checker internal error counter for selected bundle in pcs_premux. 
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   glb_in: Global inputs (premux bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in)
{
   int retVal = RR_SUCCESS;
   uint16_t wdata, wmask;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        /*  Set the internal error counter clear bit    */
        wdata = (0x0001 << PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_CLEAR_CNFG_SHIFT);
        wmask = PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_CLEAR_CNFG_MASK;
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_pattchk_reg_addr[glb_in], wmask, wdata );
        /*  Clear the internal error counter clear bit  */
        wdata = (0x0000);
        wmask = PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_CLEAR_CNFG_MASK;
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_pattchk_reg_addr[glb_in], wmask, wdata );
    }   
   return (return_result_t)retVal;
}   /*  plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr    */


/**
 * @brief       plp_millenio_chal_premux_config_pattchk(const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, premux_bndl_t glb_in, premux_pattchk_t *cfg_ptr)
 * @details     Set pattern checker configuration for selected bundle in pcs_premux. 
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
 * @param[in]   cfg_ptr: pointer to corresponding structure <premux_pattchk_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_premux_config_pattchk(const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, premux_bndl_t glb_in, premux_pattchk_t *cfg_ptr) {
    int retVal = RR_SUCCESS;

    if (cfg_ptr == (premux_pattchk_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
         if (port_mode_in == PCS_MODE_REST) {
            retVal = plp_millenio_chal_premux_patt_chk_cnfg_set(phy_info_ptr, glb_in, &cfg_ptr->premux_pattchk_cnfg_bndl0);
         }
         else if (port_mode_in == PCS_MODE_100G) {
                 if (glb_in == PREMUX_BNDL0) {
                    retVal  =   plp_millenio_chal_premux_patt_chk_cnfg_set(phy_info_ptr, PREMUX_BNDL0, &cfg_ptr->premux_pattchk_cnfg_bndl0);
                    retVal |=   plp_millenio_chal_premux_patt_chk_cnfg_set(phy_info_ptr, PREMUX_BNDL1, &cfg_ptr->premux_pattchk_cnfg_bndl1);
                 }
                 else if (glb_in == PREMUX_BNDL2) {
                    retVal  =   plp_millenio_chal_premux_patt_chk_cnfg_set(phy_info_ptr, PREMUX_BNDL2, &cfg_ptr->premux_pattchk_cnfg_bndl2);
                    retVal |=   plp_millenio_chal_premux_patt_chk_cnfg_set(phy_info_ptr, PREMUX_BNDL3, &cfg_ptr->premux_pattchk_cnfg_bndl3);
                 }
                 else {
                    retVal  =   RR_ERROR_WRONG_INPUT_VALUE;
                 }
         }
         else if (port_mode_in == PCS_MODE_200G) {
              retVal  = plp_millenio_chal_premux_patt_chk_cnfg_set(phy_info_ptr, PREMUX_BNDL0, &cfg_ptr->premux_pattchk_cnfg_bndl0);
              retVal |= plp_millenio_chal_premux_patt_chk_cnfg_set(phy_info_ptr, PREMUX_BNDL1, &cfg_ptr->premux_pattchk_cnfg_bndl1);
              retVal |= plp_millenio_chal_premux_patt_chk_cnfg_set(phy_info_ptr, PREMUX_BNDL2, &cfg_ptr->premux_pattchk_cnfg_bndl2);
              retVal |= plp_millenio_chal_premux_patt_chk_cnfg_set(phy_info_ptr, PREMUX_BNDL3, &cfg_ptr->premux_pattchk_cnfg_bndl3);
         }
         else {
              retVal  = RR_ERROR_WRONG_INPUT_VALUE;
         }
    }
    return (return_result_t)retVal; 
}   /*  plp_millenio_chal_premux_config_pattchk  */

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
return_result_t plp_millenio_chal_premux_pattchk_en_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint16_t set_val) {
   int retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = (set_val << PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_EN_CNFG_SHIFT);
        wmask = PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_EN_CNFG_MASK;
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_pattchk_reg_addr[glb_in], wmask, wdata );
    }   
   return (return_result_t)retVal;
}   /*  plp_millenio_chal_premux_pattchk_en_cnfg_set */


/**
 * @brief      plp_millenio_chal_premux_rd_ctrl_cnfg_set(const phy_info_t* phy_info_ptr, rd_ctrl_bndl_t glb_in, premux_rd_ctrl_cnfg_t *cfg_ptr)
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   glb_in: Bundle number for rd_ctrl logic. Different from premux bundle number
 * @param[in]   cfg_ptr: pointer to corresponding structure <premux_rd_ctrl_cnfg_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
**/
return_result_t plp_millenio_chal_premux_rd_ctrl_cnfg_set(const phy_info_t* phy_info_ptr, rd_ctrl_bndl_t glb_in, premux_rd_ctrl_cnfg_t *cfg_ptr)
{
    int retVal = RR_SUCCESS;
    uint16_t    wdata, wmask;
    uint8_t     am_interval_msb;
    uint16_t    am_interval_lsb;
    if (cfg_ptr == (premux_rd_ctrl_cnfg_t*)NULL) {
        retVal = RR_ERROR_NOT_INITIALIZED;
    } else {
        /*  RD_CTRL_CNFG1 register programming  */
        am_interval_msb =   (cfg_ptr->rd_ctrl_bndl_am_interval_ovrd_val_cnfg >> 16) & 0x00000003;
        am_interval_lsb =   cfg_ptr->rd_ctrl_bndl_am_interval_ovrd_val_cnfg  & 0x0000FFFF;
        wdata = ( (((uint16_t)cfg_ptr->rd_ctrl_bndl_en_ovrd_en_cnfg) << QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_EN_OVRD_EN_CNFG_SHIFT) +
                  (((uint16_t)cfg_ptr->rd_ctrl_bndl_en_ovrd_val_cnfg) << QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_EN_OVRD_VAL_CNFG_SHIFT) +
                  (((uint16_t)cfg_ptr->rd_ctrl_bndl_am_cycle_ovrd_en_cnfg) << QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_CYCLE_OVRD_EN_CNFG_SHIFT) +
                  (((uint16_t)cfg_ptr->rd_ctrl_bndl_am_cycle_ovrd_val_cnfg) << QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_CYCLE_OVRD_VAL_CNFG_SHIFT) +
                  (((uint16_t)cfg_ptr->rd_ctrl_bndl_am_interval_ovrd_en_cnfg) << QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_INTERVAL_OVRD_EN_CNFG_SHIFT) +
                  (((uint16_t)am_interval_msb) << QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_INTERVAL_OVRD_VAL_MSB_CNFG_SHIFT) );
        wmask = ( QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_EN_OVRD_EN_CNFG_MASK |
                  QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_EN_OVRD_VAL_CNFG_MASK |
                  QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_CYCLE_OVRD_EN_CNFG_MASK |
                  QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_CYCLE_OVRD_VAL_CNFG_MASK |
                  QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_INTERVAL_OVRD_EN_CNFG_MASK |
                  QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_INTERVAL_OVRD_VAL_MSB_CNFG_MASK);
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_rd_ctrl_cnfg1_reg_addr[glb_in], wmask, wdata );
        /*  RD_CTRL_CNFG2 register programming  */
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_rd_ctrl_cnfg2_reg_addr[glb_in], 0xFFFF, am_interval_lsb );
    }  /* else : if (cfg_ptr == (premux_rd_ctrl_cnfg_t*)NULL)   */
    return (return_result_t)retVal;
}  /* plp_millenio_chal_premux_rd_ctrl_cnfg_set(const phy_info_t* phy_info_ptr, ... */


/**
 * @brief      plp_millenio_chal_premux_rd_ctrl_cnfg_get(const phy_info_t* phy_info_ptr, rd_ctrl_bndl_t glb_in, premux_rd_ctrl_cnfg_t *cfg_ptr)
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   glb_in: Bundle number for rd_ctrl logic. Different from premux bundle number
 * @param[in]   cfg_ptr: pointer to corresponding structure <premux_rd_ctrl_cnfg_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
**/
return_result_t plp_millenio_chal_premux_rd_ctrl_cnfg_get(const phy_info_t* phy_info_ptr, rd_ctrl_bndl_t glb_in, premux_rd_ctrl_cnfg_t *cfg_ptr)
{
    int retVal = RR_SUCCESS;
    if (cfg_ptr == (premux_rd_ctrl_cnfg_t*)NULL) {
        retVal = RR_ERROR_NOT_INITIALIZED;
    } else {
    } /* else : if ((phy_info_ptr == ...    */
    return (return_result_t)retVal;
}  /* plp_millenio_chal_premux_rd_ctrl_cnfg_get(const phy_info_t* phy_info_ptr, ... */   


/**
 * @brief      plp_millenio_chal_premux_rd_ctrl_lanesel_cnfg_set(const phy_info_t* phy_info_ptr, uint8_t ln_wr_mask, premux_rd_ctrl_lanesel_cnfg_t *cfg_ptr)
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   ln_wr_mask: 8 bit lane write mask to indicate which lanes are to be written. Other lanes will not be touched.
 * @param[in]   cfg_ptr: pointer to corresponding structure <premux_rd_ctrl_lanesel_cnfg_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_premux_rd_ctrl_lanesel_cnfg_set(const phy_info_t* phy_info_ptr, uint8_t ln_wr_mask, premux_rd_ctrl_lanesel_cnfg_t *cfg_ptr)
{
    uint16_t lane, xvar=0;
    uint16_t wdata=0, wmask=0;

    if (ln_wr_mask & 0xF) {
        for (lane=0; lane<4; lane++) {
            if (ln_wr_mask & msbmask(lane)) {
                xvar = lane << 2;
                wmask |= (0x7) << xvar;
                wdata |= ((cfg_ptr->rd_ctrl_rd_en_sel_ovrd_en_cnfg_ln[lane]) | ((cfg_ptr->rd_ctrl_rd_en_sel_ovrd_val_cnfg_ln[lane])<<1)) << xvar;
            }
        }
        hsip_wr_fields(phy_info_ptr, QUAD_SLV01_RD_CTRL_RD_EN_SEL_CNFG1_REGISTER_PCS_MISC_EGR, wmask, wdata);
    }

    if (ln_wr_mask & 0xF0) {
        for (lane=4; lane<8; lane++) {
            if (ln_wr_mask & msbmask(lane)) {
                xvar = (lane%4) << 2;
                wmask |= (0x7) << xvar;
                wdata |= ((cfg_ptr->rd_ctrl_rd_en_sel_ovrd_en_cnfg_ln[lane]) | ((cfg_ptr->rd_ctrl_rd_en_sel_ovrd_val_cnfg_ln[lane])<<1)) << xvar;
            }
        }
        hsip_wr_fields(phy_info_ptr, QUAD_SLV01_RD_CTRL_RD_EN_SEL_CNFG2_REGISTER_PCS_MISC_EGR, wmask, wdata);
    }

    return ((ln_wr_mask & 0xFF) ? RR_SUCCESS : RR_ERROR_WRONG_INPUT_VALUE);
}


/**
 * @brief      plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_set(const phy_info_t* phy_info_ptr, uint8_t ln_wr_mask, premux_rd_ctrl_rd_en_sel_cnfg_t *cfg_ptr)
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   ln_wr_mask: 8 bit lane write mask to indicate which lanes are to be written. Other lanes will not be touched.
 * @param[in]   cfg_ptr: pointer to corresponding structure <premux_rd_ctrl_rd_en_sel_cnfg_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
**/
return_result_t plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_set(const phy_info_t* phy_info_ptr, uint8_t ln_wr_mask, premux_rd_ctrl_rd_en_sel_cnfg_t *cfg_ptr) {
    int retVal = RR_SUCCESS;
    uint16_t wr_mask, wr_data;
    if (cfg_ptr == (premux_rd_ctrl_rd_en_sel_cnfg_t*)NULL) {
        retVal = RR_ERROR_NOT_INITIALIZED;
    } else {
        if (ln_wr_mask & 0x0F)  {
            /*  At least one of the lanes are to be configured in CNFG1 register : ln0..ln3 */

            /*  Generate field mask based on input lane write mask. Each lane as 3 bits : 1 for _en and 2 for _val. */
            wr_mask =   ( ( (ln_wr_mask & 0x01) << 0 )  |
                          ( (ln_wr_mask & 0x01) << 1 )  |
                          ( (ln_wr_mask & 0x01) << 2 )  |
                          ( (ln_wr_mask & 0x02) << 3 )  |
                          ( (ln_wr_mask & 0x02) << 4 )  |
                          ( (ln_wr_mask & 0x02) << 5 )  |
                          ( (ln_wr_mask & 0x04) << 6 )  |
                          ( (ln_wr_mask & 0x04) << 7 )  |
                          ( (ln_wr_mask & 0x04) << 8 ) |
                          ( (ln_wr_mask & 0x08) << 9 ) |
                          ( (ln_wr_mask & 0x08) << 10 ) |
                          ( (ln_wr_mask & 0x08) << 11 )
                        );
            wr_data =   ( ( (cfg_ptr->rd_ctrl_ln0_rd_en_sel_ovrd_en_cnfg    &   0x1 )   <<  0   )   |
                          ( (cfg_ptr->rd_ctrl_ln0_rd_en_sel_ovrd_val_cnfg   &   0x3 )   <<  1   )   |
                          ( (cfg_ptr->rd_ctrl_ln1_rd_en_sel_ovrd_en_cnfg    &   0x1 )   <<  4   )   |
                          ( (cfg_ptr->rd_ctrl_ln1_rd_en_sel_ovrd_val_cnfg   &   0x3 )   <<  5   )   |
                          ( (cfg_ptr->rd_ctrl_ln2_rd_en_sel_ovrd_en_cnfg    &   0x1 )   <<  8   )   |
                          ( (cfg_ptr->rd_ctrl_ln2_rd_en_sel_ovrd_val_cnfg   &   0x3 )   <<  9   )   |
                          ( (cfg_ptr->rd_ctrl_ln3_rd_en_sel_ovrd_en_cnfg    &   0x1 )   <<  12  )   |
                          ( (cfg_ptr->rd_ctrl_ln3_rd_en_sel_ovrd_val_cnfg   &   0x3 )   <<  13  )
                        );
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_RD_CTRL_RD_EN_SEL_CNFG1_REGISTER_PCS_MISC_EGR, wr_mask, wr_data);
        }   /*  if (ln_wr_mask & 0x0F)  */

        if (ln_wr_mask & 0xF0)  {
            /*  At least one of the lanes are to be configured in CNFG2 register : ln4..ln7 */

            /*  Generate field mask based on input lane write mask. Each lane as 3 bits : 1 for _en and 2 for _val. */
            wr_mask =   ( ( (ln_wr_mask & 0x10) >> 4 )  |
                          ( (ln_wr_mask & 0x10) >> 3 )  |
                          ( (ln_wr_mask & 0x10) >> 2 )  |
                          ( (ln_wr_mask & 0x20) >> 1 )  |
                          ( (ln_wr_mask & 0x20) >> 0 )  |
                          ( (ln_wr_mask & 0x20) << 1 )  |
                          ( (ln_wr_mask & 0x40) << 2 )  |
                          ( (ln_wr_mask & 0x40) << 3 )  |
                          ( (ln_wr_mask & 0x40) << 4 )  |
                          ( (ln_wr_mask & 0x80) << 5 )  |
                          ( (ln_wr_mask & 0x80) << 6 )  |
                          ( (ln_wr_mask & 0x80) << 7 )
                        );
            wr_data =   ( ( (cfg_ptr->rd_ctrl_ln4_rd_en_sel_ovrd_en_cnfg    &   0x1 )   <<  0   )   |
                          ( (cfg_ptr->rd_ctrl_ln4_rd_en_sel_ovrd_val_cnfg   &   0x3 )   <<  1   )   |
                          ( (cfg_ptr->rd_ctrl_ln5_rd_en_sel_ovrd_en_cnfg    &   0x1 )   <<  4   )   |
                          ( (cfg_ptr->rd_ctrl_ln5_rd_en_sel_ovrd_val_cnfg   &   0x3 )   <<  5   )   |
                          ( (cfg_ptr->rd_ctrl_ln6_rd_en_sel_ovrd_en_cnfg    &   0x1 )   <<  8   )   |
                          ( (cfg_ptr->rd_ctrl_ln6_rd_en_sel_ovrd_val_cnfg   &   0x3 )   <<  9   )   |
                          ( (cfg_ptr->rd_ctrl_ln7_rd_en_sel_ovrd_en_cnfg    &   0x1 )   <<  12  )   |
                          ( (cfg_ptr->rd_ctrl_ln7_rd_en_sel_ovrd_val_cnfg   &   0x3 )   <<  13  )
                        );
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_RD_CTRL_RD_EN_SEL_CNFG2_REGISTER_PCS_MISC_EGR, wr_mask, wr_data);

        }   /*  if (ln_wr_mask & 0xF0)  */
    }  /* else : if (cfg_ptr == (premux_rd_ctrl_rd_en_sel_cnfg_t*)NULL) */
    return (return_result_t)retVal;
}   /*  plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_set  */


/**
 * @brief      plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_get(const phy_info_t* phy_info_ptr, uint8_t ln_wr_mask, premux_rd_ctrl_rd_en_sel_cnfg_t *cfg_ptr)
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   ln_wr_mask: 8 bit lane write mask to indicate which lanes are to be written. Other lanes will not be touched.
 * @param[in]   cfg_ptr: pointer to corresponding structure <premux_rd_ctrl_rd_en_sel_cnfg_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
**/
return_result_t plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_get(const phy_info_t* phy_info_ptr, uint8_t ln_wr_mask, premux_rd_ctrl_rd_en_sel_cnfg_t *cfg_ptr) {
    int retVal = RR_SUCCESS;
    return (return_result_t)retVal;
}   /*  plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_get  */


/**
 * @brief       plp_millenio_chal_premux_patt_chk_top (const phy_info_t* phy_info_ptr, uint8_t port_mode_in, pcs_glb_info_t* glb_info, uint8_t test_num)
 * @details     This function calls lower level chal function for patt_gen 
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   port_mode_in: mode input : Mode below 100G(PCS_MODE_REST), PCS_MODE_100G, PCS_MODE_200G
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
return_result_t plp_millenio_chal_premux_patt_chk_top (phy_info_t* phy_info_ptr, uint8_t port_mode, pcs_glb_info_t* glb_info, uint8_t test_num)
{
    return_result_t ret_val = RR_SUCCESS;
    uint8_t on_off_cnfg;
    uint16_t patt_chk_en_val;
    uint8_t  premux_inst_num    = (uint8_t) glb_info->premux_inst;
    premux_bndl_t premux_bndl   = (premux_bndl_t) glb_info->bndl_num;
    postmux_bndl_t postmux_bndl = (postmux_bndl_t) glb_info->postmux_bndl;
    pcs_function_mode_t port_mode_in;
    premux_block_en_cnfg_t  premux_block_en_cnfg;
    postmux_block_en_cnfg_t postmux_block_en_cnfg;
    postmux_pattgen_cnfg_t  postmux_pattgen_cnfg;
    premux_pattchk_err_stat_t premux_pattchk_err_stat;
    premux_pattchk_t premux_pattchk;

    phy_info_ptr->base_addr = glb_info->quad_num ? (premux_inst_num ? PCS_PREMUX_QUAD1_1_REGS : PCS_PREMUX_QUAD1_0_REGS) : (premux_inst_num ? PCS_PREMUX_QUAD0_1_REGS : PCS_PREMUX_QUAD0_0_REGS);
    port_mode_in = (pcs_function_mode_t) port_mode;

    /*  Start with clean structures */
    plp_millenio_util_memset ((void*)&premux_block_en_cnfg, 0, sizeof(premux_block_en_cnfg_t));
    plp_millenio_util_memset ((void*)&postmux_block_en_cnfg, 0, sizeof(postmux_block_en_cnfg_t));
    plp_millenio_util_memset ((void*)&postmux_pattgen_cnfg, 0, sizeof(postmux_pattgen_cnfg_t));
    plp_millenio_util_memset ((void*)&premux_pattchk_err_stat, 0, sizeof(premux_pattchk_err_stat_t));
    plp_millenio_util_memset ((void*)&premux_pattchk, 0, sizeof(premux_pattchk_t));

    if(test_num == 1 || test_num == 2) {
        /*  Configure premux registers - BEGIN */
        patt_chk_en_val = (test_num == 1) ? 1 : 0;
        on_off_cnfg     = (test_num == 1) ? 1 : 0;
        premux_block_en_cnfg.bndl_dscr_en_ovrd_en_cnfg     =   on_off_cnfg;
        premux_block_en_cnfg.bndl_dscr_en_ovrd_val_cnfg    =   on_off_cnfg;
        if (port_mode_in == PCS_MODE_REST) {
            ret_val  = plp_millenio_chal_premux_pattchk_en_cnfg_set(phy_info_ptr, premux_bndl, patt_chk_en_val);
            ret_val |= plp_millenio_chal_premux_dscr_en_set(phy_info_ptr, premux_bndl, &premux_block_en_cnfg);
        }
        else if (port_mode_in == PCS_MODE_100G) {
            ret_val  = plp_millenio_chal_premux_pattchk_en_cnfg_set(phy_info_ptr, (premux_bndl_t)premux_bndl, patt_chk_en_val);
            ret_val |= plp_millenio_chal_premux_pattchk_en_cnfg_set(phy_info_ptr, (premux_bndl_t)(premux_bndl+1), patt_chk_en_val);

            ret_val |= plp_millenio_chal_premux_dscr_en_set(phy_info_ptr, (premux_bndl_t)premux_bndl, &premux_block_en_cnfg);
        }
        else if (port_mode_in == PCS_MODE_200G) {
            ret_val  = plp_millenio_chal_premux_pattchk_en_cnfg_set(phy_info_ptr, PREMUX_BNDL0, patt_chk_en_val);
            ret_val |= plp_millenio_chal_premux_pattchk_en_cnfg_set(phy_info_ptr, PREMUX_BNDL1, patt_chk_en_val);
            ret_val |= plp_millenio_chal_premux_pattchk_en_cnfg_set(phy_info_ptr, PREMUX_BNDL2, patt_chk_en_val);
            ret_val |= plp_millenio_chal_premux_pattchk_en_cnfg_set(phy_info_ptr, PREMUX_BNDL3, patt_chk_en_val);

            ret_val |= plp_millenio_chal_premux_dscr_en_set(phy_info_ptr, PREMUX_BNDL0, &premux_block_en_cnfg);
        }
        else {
            return RR_ERROR_WRONG_INPUT_VALUE;
        }   /*  if (port_mode_in == PCS_MODE_REST)  */

        /*  Configure premux registers - END */


        /*  Configure Scrambler - BEGIN */
        phy_info_ptr->base_addr = glb_info->postmux_quad ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

        /*  When checker is configured, descrambler gets enabled. If the pattern is to be also carried
         *   forward, then scrambler needs to be enabled. Hence on enabling checker, descrambler is
         *   turned on.
         */
        ret_val |= plp_millenio_chal_postmux_pattgen_static_cnfg_get(phy_info_ptr, postmux_bndl, &postmux_pattgen_cnfg);
        if (postmux_pattgen_cnfg.patt_gen_en_cnfg)  {
            /*  patt_gen is enabled in egress side so don't configure scrambler,
             *   since it would already be configured in desired state. */
            /*  CAPI_DEBUG_PRINTF ("\n\nEgress side pattern_gen is on, so skipping scrambler configuration to %d\n", on_off_cnfg);  */
        }   else    {
            /*  CAPI_DEBUG_PRINTF ("\n\nEgress side pattern_gen is off, so configuring scrambler_enable to %d\n", on_off_cnfg); */
            ret_val |= plp_millenio_postmux_block_en_cnfg_get (phy_info_ptr, postmux_bndl, &postmux_block_en_cnfg);
            postmux_block_en_cnfg.bndl_scrm_en_ovrd_en_cnfg     =   on_off_cnfg;
            postmux_block_en_cnfg.bndl_scrm_en_ovrd_val_cnfg    =   on_off_cnfg;
            ret_val |= plp_millenio_chal_postmux_block_en_cnfg_set(phy_info_ptr, postmux_bndl, &postmux_block_en_cnfg);

            /*  Give reset pulse to FEC_ENC block */
            phy_info_ptr->base_addr = OCTAL_TOP_REGS;
            ret_val |= plp_millenio_capi_rst_egr_fec_enc_drstb_ln_cfg_set(phy_info_ptr, glb_info->line_lane_mask, RSTB_ASSERT);
            ret_val |= plp_millenio_capi_rst_egr_fec_enc_drstb_ln_cfg_set(phy_info_ptr, glb_info->line_lane_mask, RSTB_DEASSERT);

        }   /*  else : if (postmux_pattgen_cnfg.patt_gen_en_cnfg)   */

        /*  Configure Scrambler - END */

    }   /*  if(test_num == 1 || test_num==2)  */


    if(test_num == 5) {
        premux_pattchk.premux_pattchk_cnfg_bndl0.patt_chk_sh_val_cnfg           = glb_info->sync_hdr[0];
        premux_pattchk.premux_pattchk_cnfg_bndl1.patt_chk_sh_val_cnfg           = glb_info->sync_hdr[1];
        premux_pattchk.premux_pattchk_cnfg_bndl2.patt_chk_sh_val_cnfg           = glb_info->sync_hdr[2];
        premux_pattchk.premux_pattchk_cnfg_bndl3.patt_chk_sh_val_cnfg           = glb_info->sync_hdr[3];
        premux_pattchk.premux_pattchk_cnfg_bndl0.patt_chk_sh_mask_cnfg          = glb_info->chk_mask_sh_err[0];
        premux_pattchk.premux_pattchk_cnfg_bndl1.patt_chk_sh_mask_cnfg          = glb_info->chk_mask_sh_err[1];
        premux_pattchk.premux_pattchk_cnfg_bndl2.patt_chk_sh_mask_cnfg          = glb_info->chk_mask_sh_err[2];
        premux_pattchk.premux_pattchk_cnfg_bndl3.patt_chk_sh_mask_cnfg          = glb_info->chk_mask_sh_err[3];
        premux_pattchk.premux_pattchk_cnfg_bndl0.patt_chk_word_cnfg             = glb_info->word_cnfg[0];
        premux_pattchk.premux_pattchk_cnfg_bndl1.patt_chk_word_cnfg             = glb_info->word_cnfg[1];
        premux_pattchk.premux_pattchk_cnfg_bndl2.patt_chk_word_cnfg             = glb_info->word_cnfg[2];
        premux_pattchk.premux_pattchk_cnfg_bndl3.patt_chk_word_cnfg             = glb_info->word_cnfg[3];
        premux_pattchk.premux_pattchk_cnfg_bndl0.patt_chk_saturation_en_cnfg    = 1;
        premux_pattchk.premux_pattchk_cnfg_bndl1.patt_chk_saturation_en_cnfg    = 1;
        premux_pattchk.premux_pattchk_cnfg_bndl2.patt_chk_saturation_en_cnfg    = 1;
        premux_pattchk.premux_pattchk_cnfg_bndl3.patt_chk_saturation_en_cnfg    = 1;

        ret_val |= plp_millenio_chal_premux_config_pattchk(phy_info_ptr, port_mode_in, premux_bndl, &premux_pattchk);
    }   /*  if(test_num == 5)  */


    if(test_num == 6) {
        if (port_mode_in == PCS_MODE_REST) {
            /*  Clear rdb counter value */
            ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_clr(phy_info_ptr, premux_bndl);
            /*  Latch the latest internal counter value to rdb and read rdb */
            ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_get(phy_info_ptr, premux_bndl, &premux_pattchk_err_stat);
            glb_info->chk_err_cnt[glb_info->bndl_num] =   premux_pattchk_err_stat.patt_chk_err_cnt_stat;
            /*  Clear the internal counter  */
            ret_val |= plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(phy_info_ptr, premux_bndl);
        }
        else if (port_mode_in == PCS_MODE_100G) {
            if (premux_bndl == PREMUX_BNDL0) {
                /*  Clear rdb counter value */
                ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_clr(phy_info_ptr, PREMUX_BNDL0);
                ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_clr(phy_info_ptr, PREMUX_BNDL1);
                /*  Latch the latest internal counter value to rdb and read rdb */
                ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_get(phy_info_ptr, PREMUX_BNDL0, &premux_pattchk_err_stat);
                glb_info->chk_err_cnt[0] =   premux_pattchk_err_stat.patt_chk_err_cnt_stat;
                ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_get(phy_info_ptr, PREMUX_BNDL1, &premux_pattchk_err_stat);
                glb_info->chk_err_cnt[1] =   premux_pattchk_err_stat.patt_chk_err_cnt_stat;
                /*  Clear the internal counter  */
                ret_val |= plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(phy_info_ptr, PREMUX_BNDL0);
                ret_val |= plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(phy_info_ptr, PREMUX_BNDL1);
            }
            else if (premux_bndl == PREMUX_BNDL2) {
                /*  Clear rdb counter value */
                ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_clr(phy_info_ptr, PREMUX_BNDL2);
                ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_clr(phy_info_ptr, PREMUX_BNDL3);
                /*  Latch the latest internal counter value to rdb and read rdb */
                ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_get(phy_info_ptr, PREMUX_BNDL2, &premux_pattchk_err_stat);
                glb_info->chk_err_cnt[2] =   premux_pattchk_err_stat.patt_chk_err_cnt_stat;
                ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_get(phy_info_ptr, PREMUX_BNDL3, &premux_pattchk_err_stat);
                glb_info->chk_err_cnt[3] =   premux_pattchk_err_stat.patt_chk_err_cnt_stat;
                /*  Clear the internal counter  */
                ret_val |= plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(phy_info_ptr, PREMUX_BNDL2);
                ret_val |= plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(phy_info_ptr, PREMUX_BNDL3);
            }
            else {
                return RR_ERROR_WRONG_INPUT_VALUE;
            }
        }
        else if (port_mode_in == PCS_MODE_200G) {
            /*  Clear rdb counter value */
            ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_clr(phy_info_ptr, PREMUX_BNDL0);
            ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_clr(phy_info_ptr, PREMUX_BNDL1);
            ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_clr(phy_info_ptr, PREMUX_BNDL2);
            ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_clr(phy_info_ptr, PREMUX_BNDL3);
            /*  Latch the latest internal counter value to rdb and read rdb */
            ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_get(phy_info_ptr, PREMUX_BNDL0, &premux_pattchk_err_stat);
            glb_info->chk_err_cnt[0] =   premux_pattchk_err_stat.patt_chk_err_cnt_stat;
            ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_get(phy_info_ptr, PREMUX_BNDL1, &premux_pattchk_err_stat);
            glb_info->chk_err_cnt[1] =   premux_pattchk_err_stat.patt_chk_err_cnt_stat;
            ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_get(phy_info_ptr, PREMUX_BNDL2, &premux_pattchk_err_stat);
            glb_info->chk_err_cnt[2] =   premux_pattchk_err_stat.patt_chk_err_cnt_stat;
            ret_val |= plp_millenio_chal_premux_patt_chk_err_cnt_get(phy_info_ptr, PREMUX_BNDL3, &premux_pattchk_err_stat);
            glb_info->chk_err_cnt[3] =   premux_pattchk_err_stat.patt_chk_err_cnt_stat;
            /*  Clear the internal counter  */
            ret_val |= plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(phy_info_ptr, PREMUX_BNDL0);
            ret_val |= plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(phy_info_ptr, PREMUX_BNDL1);
            ret_val |= plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(phy_info_ptr, PREMUX_BNDL2);
            ret_val |= plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(phy_info_ptr, PREMUX_BNDL3);
        }
        else {
            return RR_ERROR_WRONG_INPUT_VALUE;
        }   /*  if (port_mode_in == PCS_MODE_REST)  */

    }   /*  if(test_num == 6)   */


    return ret_val;
}   /*  return_result_t plp_millenio_chal_premux_patt_chk_top   */

/**
 * @brief       plp_millenio_chal_premux_hi_ber_gen_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_hi_ber_gen_cnfg_t *cfg_ptr)
 * @details     Hi-Ber gen config enable for selected bundle in pcs_premux. 
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
 * @param[in]   cfg_ptr: pointer to corresponding structure <premux_hi_ber_gen_cnfg_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_premux_hi_ber_gen_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_hi_ber_gen_cnfg_t *cfg_ptr) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (cfg_ptr == (premux_hi_ber_gen_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = ( (((uint16_t)cfg_ptr->bndl_hi_ber_en_ovrd_en_cnfg) << PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_EN_OVRD_EN_CNFG_SHIFT) +
                (((uint16_t)cfg_ptr->bndl_hi_ber_en_ovrd_val_cnfg) << PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_EN_OVRD_VAL_CNFG_SHIFT) );
        wmask = ( PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_EN_OVRD_EN_CNFG_MASK |
                PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_EN_OVRD_VAL_CNFG_MASK);
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_deft_gen_cnfg_addr[glb_in], wmask, wdata );
    }   
    return retVal;
}

/**
 * @brief       plp_millenio_chal_premux_hi_ber_winsz_thresh_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_hi_ber_gen_cnfg_t *cfg_ptr)
 * @details     Hi-Ber gen config enable for selected bundle in pcs_premux. 
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
 * @param[in]   cfg_ptr: pointer to corresponding structure <premux_hi_ber_gen_cnfg_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_premux_hi_ber_winsz_thresh_cnfg_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_hi_ber_gen_cnfg_t *cfg_ptr) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (cfg_ptr == (premux_hi_ber_gen_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        hsip_wr_reg_(phy_info_ptr, plp_millenio_premux_thresh_ovrd_val_cnfg_addr[glb_in], cfg_ptr->bndl_hi_ber_err_thresh_ovrd_val_cnfg);

        wdata = (uint16_t) (cfg_ptr->bndl_hi_ber_win_sz_ovrd_val_cnfg & 0x0000ffff);
        hsip_wr_reg_(phy_info_ptr, plp_millenio_premux_hi_ber_winsz_lsb_cnfg_addr[glb_in], wdata);

        wdata = (uint16_t) ((cfg_ptr->bndl_hi_ber_win_sz_ovrd_val_cnfg & 0xffff0000) >> 16);
        hsip_wr_reg_(phy_info_ptr, plp_millenio_premux_hi_ber_winsz_msb_cnfg_addr[glb_in], wdata);

        wdata = ( (((uint16_t)cfg_ptr->bndl_hi_ber_win_sz_ovrd_en_cnfg) << PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_WIN_SZ_OVRD_EN_CNFG_SHIFT) +
                (((uint16_t)cfg_ptr->bndl_hi_ber_err_thresh_ovrd_en_cnfg) << PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_ERR_THRESH_OVRD_EN_CNFG_SHIFT) );
        wmask = ( PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_WIN_SZ_OVRD_EN_CNFG_MASK |
                PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_ERR_THRESH_OVRD_EN_CNFG_MASK);
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_deft_gen_cnfg_addr[glb_in], wmask, wdata );
    }   
    return retVal;
}

/**
 * @brief       plp_millenio_chal_premux_hi_ber_soft_rst_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint16_t set_rst_val)
 * @details     Hi-Ber soft reset enable for selected bundle in pcs_premux. 
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   glb_in: Global inputs (premux_instance number and bundle number). Use ENUM : PREMUX_BNDL0....PREMUX_BNDL3.
 * @param[in]   set_rst_val: 
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_premux_hi_ber_soft_rst_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint16_t set_rst_val) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = set_rst_val << PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_SOFT_RST_EN_CNFG_SHIFT;
        wmask = PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_SOFT_RST_EN_CNFG_MASK;
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_deft_gen_cnfg_addr[glb_in], wmask, wdata );
    }   
    return retVal;
}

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
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_premux_hi_ber_cntr_clr_en_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint16_t set_rst_val) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = set_rst_val << PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_ERR_CNTR_CLR_CNFG_SHIFT;
        wmask = PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_ERR_CNTR_CLR_CNFG_MASK;
        hsip_wr_fields(phy_info_ptr,  plp_millenio_premux_deft_gen_cnfg_addr[glb_in], wmask, wdata );
    }   
    return retVal;
}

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
return_result_t plp_millenio_chal_premux_hi_ber_cntr_val_set(const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, uint32_t hi_ber_cntr_val) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {

        wdata = (uint16_t) (hi_ber_cntr_val & 0x0000ffff);
        hsip_wr_reg_(phy_info_ptr, plp_millenio_premux_hi_ber_lsb_cntr_cnfg_addr[glb_in], wdata);

        wdata = (uint16_t) ((hi_ber_cntr_val & 0xffff0000) >> 16);
        hsip_wr_reg_(phy_info_ptr, plp_millenio_premux_hi_ber_msb_cntr_cnfg_addr[glb_in], wdata);

    }   
    return retVal;
}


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
return_result_t plp_millenio_chal_premux_afifo_block_cnfg_set (const phy_info_t* phy_info_ptr, premux_bndl_t glb_in, premux_afifo_bndl_cfg_t* cfg)
{
    uint8_t bndl;
    uint16_t wmask, wdata;

    for (bndl=0; bndl<4; bndl++) {
        if (bndl == glb_in) {
            /* bndl_wr_mux - ovrd/oval @0/2..1 for every 2x66b data-bus */
            /* bndl_ctrl_en - ovrd/oval @ 4/5 only for traffic bundle */
            wmask = 0x7 | 0x30;
            wdata = cfg->bndl_wdmux_ovrd | (cfg->bndl_wdmux_oval << 1);
            wdata |= (cfg->bndl_ctrl_en_ovrd << 4) | (cfg->bndl_ctrl_en_oval << 5);
            hsip_wr_fields(phy_info_ptr, plp_millenio_premux_txfifo_en_ovrd_regs[bndl], wmask, wdata);
        }
    }

    return RR_SUCCESS;
}


