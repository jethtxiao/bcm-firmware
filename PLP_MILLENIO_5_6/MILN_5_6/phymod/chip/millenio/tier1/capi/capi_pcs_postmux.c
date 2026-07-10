/**
 *
 * @file    capi_pcs_postmux.c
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

#include "regs_common.h"
#include "common_def.h"
#include "capi_cmd_intf.h"
#include "capi_log.h"
#include "capi_rst.h"
#include "common/srds_api_err_code.h"
#include "utils/hr_time.h"
#include "capi_lw.h"
#include "common_util.h"
#include "capi_lw_internal.h"
#include "capi_pcs_common.h"
#include "capi_pcs_postmux.h"
#include "capi_pcs_premux.h"
#include "utils/hr_time.h"

/***************************************************************
**  const definition for register access
***************************************************************/

const uint32_t plp_millenio_postmux_block_en_cnfg_addr[4] = {
     QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR, 
     QUAD_SLV01_POSTMUX_BNDL1_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR, 
     QUAD_SLV01_POSTMUX_BNDL2_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR, 
     QUAD_SLV01_POSTMUX_BNDL3_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR 
};

const uint32_t plp_millenio_postmux_patt_gen_cnfg_addr[4] = {
     QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR, 
     QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR, 
     QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR, 
     QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR 
};

const uint32_t plp_millenio_postmux_patt_gen_word_cnfg[16] = {
     QUAD_SLV01_PATT_GEN0_WORD0_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN0_WORD1_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN0_WORD2_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN0_WORD3_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN1_WORD0_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN1_WORD1_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN1_WORD2_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN1_WORD3_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN2_WORD0_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN2_WORD1_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN2_WORD2_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN2_WORD3_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN3_WORD0_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN3_WORD1_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN3_WORD2_CNFG_REGISTER_PCS_POSTMUX_EGR,
     QUAD_SLV01_PATT_GEN3_WORD3_CNFG_REGISTER_PCS_POSTMUX_EGR
};


/***************************************************************
**  CAPI function definition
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
return_result_t plp_millenio_chal_postmux_block_en_cnfg_set(const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_block_en_cnfg_t *cfg)
{
    int retVal = RR_SUCCESS;
    uint16_t wdata, wmask;

    if (cfg == (postmux_block_en_cnfg_t*)NULL) {
        retVal = RR_ERROR_NOT_INITIALIZED;
    } else {
        wdata = (   ( ((uint16_t) cfg->bndl_scrm_en_ovrd_en_cnfg) & 0x1 ) << QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_SCRM_EN_OVRD_EN_CNFG_SHIFT |
                    ( ((uint16_t) cfg->bndl_scrm_en_ovrd_val_cnfg) & 0x1 ) << QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_SCRM_EN_OVRD_VAL_CNFG_SHIFT |
                    ( ((uint16_t) cfg->bndl_am_ins_en_ovrd_en_cnfg) & 0x1 ) << QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_AM_INS_EN_OVRD_EN_CNFG_SHIFT |
                    ( ((uint16_t) cfg->bndl_am_ins_en_ovrd_val_cnfg) & 0x1 ) << QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_AM_INS_EN_OVRD_VAL_CNFG_SHIFT
                );
        wmask = (   (uint16_t) QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_SCRM_EN_OVRD_EN_CNFG_MASK |
                    (uint16_t) QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_SCRM_EN_OVRD_VAL_CNFG_MASK |
                    (uint16_t) QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_AM_INS_EN_OVRD_EN_CNFG_MASK |
                    (uint16_t) QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_AM_INS_EN_OVRD_VAL_CNFG_MASK 
                );
        hsip_wr_fields(phy_info_ptr,  plp_millenio_postmux_block_en_cnfg_addr[(uint8_t)glb_in], wmask, wdata );
    }  /* else : if (cfg == (postmux_block_en_cnfg_t*)NULL) */
    return (return_result_t)retVal;
}  /* plp_millenio_chal_postmux_block_en_cnfg_set(const phy_info_t* phy_info_ptr, ... */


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
return_result_t plp_millenio_postmux_block_en_cnfg_get(const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_block_en_cnfg_t *cfg_ptr)
{
    return_result_t retVal = RR_SUCCESS;
    uint16_t    rdata = 0;
    if ( (phy_info_ptr == (phy_info_t*)NULL) || (cfg_ptr == (postmux_block_en_cnfg_t*)NULL) ) {
        retVal = RR_ERROR_NOT_INITIALIZED;
    } else {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, plp_millenio_postmux_block_en_cnfg_addr[(uint8_t)glb_in]));
        cfg_ptr->bndl_scrm_en_ovrd_en_cnfg      = (uint8_t) (rdata & QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_SCRM_EN_OVRD_EN_CNFG_MASK) >> QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_SCRM_EN_OVRD_EN_CNFG_SHIFT ;
        cfg_ptr->bndl_scrm_en_ovrd_val_cnfg     = (uint8_t) (rdata & QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_SCRM_EN_OVRD_VAL_CNFG_MASK) >> QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_SCRM_EN_OVRD_VAL_CNFG_SHIFT ;
        cfg_ptr->bndl_am_ins_en_ovrd_en_cnfg    = (uint8_t) (rdata & QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_AM_INS_EN_OVRD_EN_CNFG_MASK) >> QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_AM_INS_EN_OVRD_EN_CNFG_SHIFT ;
        cfg_ptr->bndl_am_ins_en_ovrd_val_cnfg   = (uint8_t) (rdata & QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_AM_INS_EN_OVRD_VAL_CNFG_MASK) >> QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_AM_INS_EN_OVRD_VAL_CNFG_SHIFT ;
    } /* else : if ((phy_info_ptr == ...  */
    return retVal;
}  /* plp_millenio_postmux_block_en_cnfg_get(const phy_info_t* phy_info_ptr, ... */      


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
return_result_t plp_millenio_chal_postmux_pattgen_static_cnfg_set (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_pattgen_cnfg_t *cfg) {
    int retVal = RR_SUCCESS;
    int i = 0;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (cfg == (postmux_pattgen_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
       wdata = ( ((uint16_t) cfg->patt_gen_sh_val_cnfg) & 0x3 ) << QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_SH_VAL_CNFG_SHIFT;
       wmask = (uint16_t) (QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_SH_VAL_CNFG_MASK);
       hsip_wr_fields(phy_info_ptr,  plp_millenio_postmux_patt_gen_cnfg_addr[(uint8_t)glb_in], wmask, wdata );

       for(i=0;i<=3;i++) {
         wdata = (uint16_t) ((cfg->patt_gen_word_cnfg >> ( i*16 ) ) & 0x000000000000ffff);
         hsip_wr_reg_(phy_info_ptr, plp_millenio_postmux_patt_gen_word_cnfg[ (((uint8_t)glb_in)*4) +i], wdata);
       }
    } 
    return (return_result_t)retVal; 
}   /*  plp_millenio_chal_postmux_pattgen_static_cnfg_set   */


/**
 * @brief       plp_millenio_chal_postmux_pattgen_static_cnfg_get (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_pattgen_cnfg_t *cfg_ptr)
 * @details      
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   glb_in: bundle number input : POSTMUX_BNDL_0..3.
 * @param[in]   cfg_ptr: pointer to corresponding structure <postmux_pattgen_cnfg_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_postmux_pattgen_static_cnfg_get (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, postmux_pattgen_cnfg_t *cfg_ptr) {
    int retVal = RR_SUCCESS;
    int i = 0;
    uint16_t rdata = 0;

    if (cfg_ptr == (postmux_pattgen_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, plp_millenio_postmux_patt_gen_cnfg_addr[glb_in]));
        cfg_ptr->patt_gen_en_cnfg           =   (uint8_t) ((rdata & (QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_EN_CNFG_MASK))
                                                        >> (QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_EN_CNFG_SHIFT));    
        cfg_ptr->patt_gen_ins_err_en_cnfg   =   (uint8_t) ((rdata & (QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_MSB_FLIP_EN_CNFG_MASK))
                                                        >> (QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_MSB_FLIP_EN_CNFG_SHIFT));    
        cfg_ptr->patt_gen_sh_val_cnfg       =   (uint8_t) ((rdata & (QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_SH_VAL_CNFG_MASK))
                                                        >> (QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_SH_VAL_CNFG_SHIFT));    

        for(i=0;i<=3;i++) {
         ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, plp_millenio_postmux_patt_gen_word_cnfg[((uint8_t)glb_in)*4+i]));
         cfg_ptr->patt_gen_word_cnfg = cfg_ptr->patt_gen_word_cnfg | (((uint64_t)rdata) << (glb_in*16));
       }
    }
    return (return_result_t)retVal;
}   /*  plp_millenio_chal_postmux_pattgen_static_cnfg_get   */

/**
 * @brief       plp_millenio_chal_postmux_config_pattgen (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, postmux_bndl_t glb_in, postmux_pattgen_cnfg_t *cfg)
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
return_result_t plp_millenio_chal_postmux_config_pattgen (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, postmux_bndl_t glb_in, postmux_pattgen_t *cfg) {
    int retVal = RR_SUCCESS;

    if (cfg == (postmux_pattgen_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
         if (port_mode_in == PCS_MODE_REST) {
            retVal = plp_millenio_chal_postmux_pattgen_static_cnfg_set(phy_info_ptr, glb_in, &cfg->postmux_patt_gen_cnfg_bndl0);
         }
         else if (port_mode_in == PCS_MODE_100G) {
                 if (glb_in == POSTMUX_BNDL_0) {
                    retVal  =   plp_millenio_chal_postmux_pattgen_static_cnfg_set(phy_info_ptr, POSTMUX_BNDL_0, &cfg->postmux_patt_gen_cnfg_bndl0);
                    retVal |=   plp_millenio_chal_postmux_pattgen_static_cnfg_set(phy_info_ptr, POSTMUX_BNDL_1, &cfg->postmux_patt_gen_cnfg_bndl1);
                 }
                 else if (glb_in == POSTMUX_BNDL_2) {
                    retVal  =   plp_millenio_chal_postmux_pattgen_static_cnfg_set(phy_info_ptr, POSTMUX_BNDL_2, &cfg->postmux_patt_gen_cnfg_bndl2);
                    retVal |=   plp_millenio_chal_postmux_pattgen_static_cnfg_set(phy_info_ptr, POSTMUX_BNDL_3, &cfg->postmux_patt_gen_cnfg_bndl3);
                 }
                 else {
                    retVal  =   RR_ERROR_WRONG_INPUT_VALUE;
                 }
         }
         else if (port_mode_in == PCS_MODE_200G) {
              retVal  = plp_millenio_chal_postmux_pattgen_static_cnfg_set(phy_info_ptr, POSTMUX_BNDL_0, &cfg->postmux_patt_gen_cnfg_bndl0);
              retVal |= plp_millenio_chal_postmux_pattgen_static_cnfg_set(phy_info_ptr, POSTMUX_BNDL_1, &cfg->postmux_patt_gen_cnfg_bndl1);
              retVal |= plp_millenio_chal_postmux_pattgen_static_cnfg_set(phy_info_ptr, POSTMUX_BNDL_2, &cfg->postmux_patt_gen_cnfg_bndl2);
              retVal |= plp_millenio_chal_postmux_pattgen_static_cnfg_set(phy_info_ptr, POSTMUX_BNDL_3, &cfg->postmux_patt_gen_cnfg_bndl3);
         }
         else {
              retVal  = RR_ERROR_WRONG_INPUT_VALUE;
         }
    }
    return (return_result_t)retVal; 
}   /*  plp_millenio_chal_postmux_config_pattgen */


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
return_result_t plp_millenio_chal_postmux_pattgen_en_cnfg_set (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, uint16_t set_val) {
    int retVal = RR_SUCCESS;
    uint16_t    wdata, wmask;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR_NOT_INITIALIZED;
    } 
    else {
        switch (glb_in)  {
            case POSTMUX_BNDL_0 :   wdata = set_val << QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_EN_CNFG_SHIFT;
                                    wmask = QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_MSB_FLIP_EN_CNFG_MASK | QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_EN_CNFG_MASK;
                                    hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR , wmask, wdata );
                                    break;
            case POSTMUX_BNDL_1 :   wdata = set_val << QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN1_EN_CNFG_SHIFT;
                                    wmask = QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN1_MSB_FLIP_EN_CNFG_MASK | QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN1_EN_CNFG_MASK;
                                    hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR , wmask, wdata );
                                    break;
            case POSTMUX_BNDL_2 :   wdata = set_val << QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN2_EN_CNFG_SHIFT;
                                    wmask = QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN2_MSB_FLIP_EN_CNFG_MASK | QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN2_EN_CNFG_MASK;
                                    hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR , wmask, wdata );
                                    break;
            case POSTMUX_BNDL_3 :   wdata = set_val << QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN3_EN_CNFG_SHIFT;
                                    wmask = QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN3_MSB_FLIP_EN_CNFG_MASK | QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN3_EN_CNFG_MASK;
                                    hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR , wmask, wdata );
                                    break;
            default             :  retVal = RR_ERROR_WRONG_INPUT_VALUE;
        }    /*  end : switch (glb_in)  */
    }
    return (return_result_t)retVal; 
}   /*  plp_millenio_chal_postmux_pattgen_en_cnfg_set */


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
return_result_t plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set (const phy_info_t* phy_info_ptr, postmux_bndl_t glb_in, uint16_t set_val) {
    int retVal = RR_SUCCESS;
    uint16_t    wdata, wmask;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR_NOT_INITIALIZED;
    } 
    else {
        switch (glb_in)  {
            case POSTMUX_BNDL_0 :   wdata = set_val << QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_MSB_FLIP_EN_CNFG_SHIFT;
                                    wmask = QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_MSB_FLIP_EN_CNFG_MASK;
                                    hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR , wmask, wdata );
                                    break;
            case POSTMUX_BNDL_1 :   wdata = set_val << QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN1_MSB_FLIP_EN_CNFG_SHIFT;
                                    wmask = QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN1_MSB_FLIP_EN_CNFG_MASK;
                                    hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR , wmask, wdata );
                                    break;
            case POSTMUX_BNDL_2 :   wdata = set_val << QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN2_MSB_FLIP_EN_CNFG_SHIFT;
                                    wmask = QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN2_MSB_FLIP_EN_CNFG_MASK;
                                    hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR , wmask, wdata );
                                    break;
            case POSTMUX_BNDL_3 :   wdata = set_val << QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN3_MSB_FLIP_EN_CNFG_SHIFT;
                                    wmask = QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN3_MSB_FLIP_EN_CNFG_MASK;
                                    hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR , wmask, wdata );
                                    break;
            default             :  retVal = RR_ERROR_WRONG_INPUT_VALUE;
        }    /*  end : switch (glb_in)  */
    }
    return (return_result_t)retVal; 
}   /*  plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set */


/**
 * @brief       plp_millenio_chal_postmux_patt_gen_top (const phy_info_t* phy_info_ptr, uint8_t port_mode_in, pcs_glb_info_t* glb_info, uint8_t test_num)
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
 *                          0   :   "Get PATT_GEN configuration",
 *                          1   :   "enable FIX_PATT gen",
 *                          2   :   "disable FIX_PATT gen",
 *                          3   :   "msb error inj start",
 *                          4   :   "msb error inj stop",
 *                          5   :   "configure FIX_PATT sync header and word",
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_postmux_patt_gen_top (phy_info_t* phy_info_ptr, uint8_t port_mode, pcs_glb_info_t* glb_info, uint8_t test_num)
{
    return_result_t ret_val = RR_SUCCESS;
    uint8_t on_off_cnfg;
    uint16_t glb_wdata, glb_wmask;
    uint16_t patt_gen_en_val, err_ins_val;
    uint8_t  premux_rd_ctrl_rd_en_cnfg_mask;
    uint8_t clk_mux_oval, txpi_en_val;
    lane_txpi_override_t lane_txpi_override;
    postmux_bndl_t postmux_bndl = (postmux_bndl_t) glb_info->bndl_num;
    pcs_function_mode_t port_mode_in;
    postmux_pattgen_t postmux_pattgen;

    uint8_t  premux_inst_num        = (uint8_t) glb_info->premux_inst;
    premux_bndl_t  premux_bndl_num  = (premux_bndl_t)  glb_info->premux_bndl;
    rd_ctrl_bndl_t rd_ctrl_bndl_num = (rd_ctrl_bndl_t) glb_info->rd_ctrl_bndl;
    premux_block_en_cnfg_t premux_block_en_cnfg;
    premux_rd_ctrl_cnfg_t premux_rd_ctrl_cnfg;
    premux_rd_ctrl_rd_en_sel_cnfg_t premux_rd_ctrl_rd_en_sel_cnfg;
    postmux_block_en_cnfg_t postmux_block_en_cnfg;

    phy_info_ptr->base_addr = glb_info->quad_num ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
    port_mode_in = (pcs_function_mode_t) port_mode;

    if(test_num == 0)   {
    }   /*  if(test_num == 0)  */


    if(test_num == 1 || test_num == 2) {
        /*  Configure postmux registers - BEGIN */
        patt_gen_en_val = (test_num == 1) ? 1 : 0;
        on_off_cnfg = (test_num == 1) ? 1 : 0;
        postmux_block_en_cnfg.bndl_scrm_en_ovrd_en_cnfg     =   on_off_cnfg;
        postmux_block_en_cnfg.bndl_scrm_en_ovrd_val_cnfg    =   on_off_cnfg;
        postmux_block_en_cnfg.bndl_am_ins_en_ovrd_en_cnfg   =   on_off_cnfg;
        postmux_block_en_cnfg.bndl_am_ins_en_ovrd_val_cnfg  =   on_off_cnfg;
        if (port_mode_in == PCS_MODE_REST) {
            ret_val  = plp_millenio_chal_postmux_pattgen_en_cnfg_set(phy_info_ptr, postmux_bndl, patt_gen_en_val);
            ret_val |= plp_millenio_chal_postmux_block_en_cnfg_set(phy_info_ptr, postmux_bndl, &postmux_block_en_cnfg);
        }
        else if (port_mode_in == PCS_MODE_100G) {
                if (postmux_bndl == POSTMUX_BNDL_0) {
                    ret_val  = plp_millenio_chal_postmux_pattgen_en_cnfg_set(phy_info_ptr, POSTMUX_BNDL_0, patt_gen_en_val);
                    ret_val |= plp_millenio_chal_postmux_pattgen_en_cnfg_set(phy_info_ptr, POSTMUX_BNDL_1, patt_gen_en_val);

                    ret_val |= plp_millenio_chal_postmux_block_en_cnfg_set(phy_info_ptr, POSTMUX_BNDL_0, &postmux_block_en_cnfg);
                }
                else if (postmux_bndl == POSTMUX_BNDL_2) {
                    ret_val  = plp_millenio_chal_postmux_pattgen_en_cnfg_set(phy_info_ptr, POSTMUX_BNDL_2, patt_gen_en_val);
                    ret_val |= plp_millenio_chal_postmux_pattgen_en_cnfg_set(phy_info_ptr, POSTMUX_BNDL_3, patt_gen_en_val);

                    ret_val |= plp_millenio_chal_postmux_block_en_cnfg_set(phy_info_ptr, POSTMUX_BNDL_2, &postmux_block_en_cnfg);
                }
                else {
                   return RR_ERROR_WRONG_INPUT_VALUE;
                }
        }
        else if (port_mode_in == PCS_MODE_200G) {
            ret_val  = plp_millenio_chal_postmux_pattgen_en_cnfg_set(phy_info_ptr, POSTMUX_BNDL_0, patt_gen_en_val);
            ret_val |= plp_millenio_chal_postmux_pattgen_en_cnfg_set(phy_info_ptr, POSTMUX_BNDL_1, patt_gen_en_val);
            ret_val |= plp_millenio_chal_postmux_pattgen_en_cnfg_set(phy_info_ptr, POSTMUX_BNDL_2, patt_gen_en_val);
            ret_val |= plp_millenio_chal_postmux_pattgen_en_cnfg_set(phy_info_ptr, POSTMUX_BNDL_3, patt_gen_en_val);

            ret_val |= plp_millenio_chal_postmux_block_en_cnfg_set(phy_info_ptr, POSTMUX_BNDL_0, &postmux_block_en_cnfg);
        }
        else {
             return RR_ERROR_WRONG_INPUT_VALUE;
        }   /*  if (port_mode_in == PCS_MODE_REST)  */

        /*  Configure postmux registers - END */


        /*  Configure premux registers - BEGIN */
        phy_info_ptr->base_addr = glb_info->premux_quad ? (premux_inst_num ? PCS_PREMUX_QUAD1_1_REGS : PCS_PREMUX_QUAD1_0_REGS) : (premux_inst_num ? PCS_PREMUX_QUAD0_1_REGS : PCS_PREMUX_QUAD0_0_REGS);
        
        premux_block_en_cnfg.bndl_am_drop_en_ovrd_en_cnfg         =   on_off_cnfg;
        premux_block_en_cnfg.bndl_am_drop_en_ovrd_val_cnfg        =   on_off_cnfg;

        premux_rd_ctrl_cnfg.rd_ctrl_bndl_en_ovrd_en_cnfg            =   on_off_cnfg;
        premux_rd_ctrl_cnfg.rd_ctrl_bndl_en_ovrd_val_cnfg           =   on_off_cnfg;
        premux_rd_ctrl_cnfg.rd_ctrl_bndl_am_cycle_ovrd_en_cnfg      =   0;
        premux_rd_ctrl_cnfg.rd_ctrl_bndl_am_interval_ovrd_en_cnfg   =   0;

        plp_millenio_util_memset (&premux_rd_ctrl_rd_en_sel_cnfg, 0, sizeof(premux_rd_ctrl_rd_en_sel_cnfg_t));
        if (port_mode_in == PCS_MODE_REST) {
            ret_val |= plp_millenio_chal_premux_am_drop_en_set(phy_info_ptr, premux_bndl_num, &premux_block_en_cnfg);

            /*  Configure rd_ctrl (pcs_misc_egr) registers */
            /*  The base addr has been changed to pcs_misc_egr now, don't perform operations    */
            /*  on pcs_premux registers after this line without changing it back.   */
            phy_info_ptr->base_addr = glb_info->premux_quad ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
        
            premux_rd_ctrl_cnfg.rd_ctrl_bndl_am_cycle_ovrd_val_cnfg     =   0;
            premux_rd_ctrl_cnfg.rd_ctrl_bndl_am_interval_ovrd_val_cnfg  =   0;
            ret_val |= plp_millenio_chal_premux_rd_ctrl_cnfg_set(phy_info_ptr, rd_ctrl_bndl_num, &premux_rd_ctrl_cnfg);

            if (!premux_inst_num)    {
                premux_rd_ctrl_rd_en_cnfg_mask  =   0x0001 << (uint8_t) rd_ctrl_bndl_num;
                switch ((uint8_t) rd_ctrl_bndl_num)   {
                    case 0  :
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln0_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln0_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                    break;
                    case 1  :
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln1_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln1_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                    break;
                    case 2  :
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln2_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln2_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                    break;
                    case 3  :
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln3_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln3_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                    break;
                    default :
                    ret_val = RR_ERROR_WRONG_INPUT_VALUE;
                }   /*  switch ((uint8_t) rd_ctrl_bndl_num)   */
            }   else    {
                premux_rd_ctrl_rd_en_cnfg_mask  =   0x0010 << (uint8_t) rd_ctrl_bndl_num;
                switch ((uint8_t) rd_ctrl_bndl_num)   {
                    case 0  :
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln4_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln4_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                    break;
                    case 1  :
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln5_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln5_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                    break;
                    case 2  :
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln6_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln6_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                    break;
                    case 3  :
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln7_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                    premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln7_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                    break;
                    default :
                    ret_val = RR_ERROR_WRONG_INPUT_VALUE;
                }   /*  switch ((uint8_t) rd_ctrl_bndl_num)   */
            }   /*  else : if (!premux_inst_num)    {   */

            ret_val |= plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_set(phy_info_ptr, premux_rd_ctrl_rd_en_cnfg_mask, &premux_rd_ctrl_rd_en_sel_cnfg);
        }
        else if (port_mode_in == PCS_MODE_100G) {
                premux_rd_ctrl_cnfg.rd_ctrl_bndl_am_cycle_ovrd_val_cnfg     =   0;
                premux_rd_ctrl_cnfg.rd_ctrl_bndl_am_interval_ovrd_val_cnfg  =   0;

                if (premux_bndl_num == PREMUX_BNDL0) {
                    ret_val |= plp_millenio_chal_premux_am_drop_en_set(phy_info_ptr, PREMUX_BNDL0, &premux_block_en_cnfg);

                    /*  Configure rd_ctrl (pcs_misc_egr) registers */
                    /*  The base addr has been changed to pcs_misc_egr now, don't perform operations
                        on pcs_premux registers after this line without changing it back.   */
                    phy_info_ptr->base_addr = glb_info->premux_quad ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
        
                    ret_val |= plp_millenio_chal_premux_rd_ctrl_cnfg_set(phy_info_ptr, RD_CTRL_BNDL0, &premux_rd_ctrl_cnfg);

                    if (!premux_inst_num)    {
                        premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln0_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                        premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln0_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                        premux_rd_ctrl_rd_en_cnfg_mask  =   0x0001;
                    }   else    {
                        premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln4_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                        premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln4_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                        premux_rd_ctrl_rd_en_cnfg_mask  =   0x0010;
                    }

                    ret_val |= plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_set(phy_info_ptr, premux_rd_ctrl_rd_en_cnfg_mask, &premux_rd_ctrl_rd_en_sel_cnfg);
                }
                else if (premux_bndl_num == PREMUX_BNDL2) {
                    ret_val |= plp_millenio_chal_premux_am_drop_en_set(phy_info_ptr, PREMUX_BNDL2, &premux_block_en_cnfg);

                    /*  Configure rd_ctrl (pcs_misc_egr) registers */
                    /*  The base addr has been changed to pcs_misc_egr now, don't perform operations    */
                    /*  on pcs_premux registers after this line without changing it back.   */
                    phy_info_ptr->base_addr = glb_info->premux_quad ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
        
                    ret_val |= plp_millenio_chal_premux_rd_ctrl_cnfg_set(phy_info_ptr, RD_CTRL_BNDL2, &premux_rd_ctrl_cnfg);

                    if (!premux_inst_num)    {
                        premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln2_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                        premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln2_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                        premux_rd_ctrl_rd_en_cnfg_mask  =   0x0004;
                    }   else    {
                        premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln6_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                        premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln6_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                        premux_rd_ctrl_rd_en_cnfg_mask  =   0x0040;
                    }

                    ret_val |= plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_set(phy_info_ptr, premux_rd_ctrl_rd_en_cnfg_mask, &premux_rd_ctrl_rd_en_sel_cnfg);
                }
                else {
                   return RR_ERROR_WRONG_INPUT_VALUE;
                }
        }
        else if (port_mode_in == PCS_MODE_200G) {
            premux_rd_ctrl_cnfg.rd_ctrl_bndl_am_cycle_ovrd_val_cnfg     =   0;
            premux_rd_ctrl_cnfg.rd_ctrl_bndl_am_interval_ovrd_val_cnfg  =   0;

            ret_val |= plp_millenio_chal_premux_am_drop_en_set(phy_info_ptr, PREMUX_BNDL0, &premux_block_en_cnfg);

            /*  Configure rd_ctrl (pcs_misc_egr) registers */
            /*  The base addr has been changed to pcs_misc_egr now, don't perform operations    */
            /*  on pcs_premux registers after this line without changing it back.   */
            phy_info_ptr->base_addr = glb_info->premux_quad ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
        
            ret_val |= plp_millenio_chal_premux_rd_ctrl_cnfg_set(phy_info_ptr, RD_CTRL_BNDL0, &premux_rd_ctrl_cnfg);

            if (!premux_inst_num)    {
                premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln0_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln0_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                premux_rd_ctrl_rd_en_cnfg_mask  =   0x0001;
            }   else    {
                premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln4_rd_en_sel_ovrd_en_cnfg    =   on_off_cnfg;
                premux_rd_ctrl_rd_en_sel_cnfg.rd_ctrl_ln4_rd_en_sel_ovrd_val_cnfg   =   rd_ctrl_bndl_num;
                premux_rd_ctrl_rd_en_cnfg_mask  =   0x0010;
            }

            ret_val |= plp_millenio_chal_premux_rd_ctrl_rd_en_sel_cnfg_set(phy_info_ptr, premux_rd_ctrl_rd_en_cnfg_mask, &premux_rd_ctrl_rd_en_sel_cnfg);
        }
    
        /*  Configure premux registers - END */
    
    
        /*  Configure global registers - BEGIN */
    
        /*  Configure clk_mux in pcs_fec_ck_blk_litmt   */
        /*  The configuration is needed only when bundle1/2/3 is to be configured   */
        if (glb_info->rd_ctrl_bndl) {
            phy_info_ptr->base_addr = (glb_info->rd_ctrl_quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
            /*  Generate wdata and wmask for ovrd field. First 1+ is because ovrd is located at bit positions 9,11,13 for bndl 1,2,3 respectively.   */
            glb_wdata   =   on_off_cnfg << (1+8+((glb_info->rd_ctrl_bndl)-1)*2);
            glb_wmask   =   1 << (1+8+((glb_info->rd_ctrl_bndl)-1)*2);
            /*  Now generate wdata and wmask for oval field. oval is located at bit positions 8,10,12 for bndl 1,2,3 respectively.  */
            clk_mux_oval=   (!glb_info->rd_ctrl_quad && (glb_info->line_lane_mask & 0xF0));
            glb_wdata   =   glb_wdata | (clk_mux_oval << (8+((glb_info->rd_ctrl_bndl)-1)*2));
            glb_wmask   =   glb_wmask | (1 << (8+((glb_info->rd_ctrl_bndl)-1)*2));
            hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_LITMT_CTL0_REGISTER, glb_wmask, glb_wdata );
        }


        /*  Suppress data squelch by writing to GP1_REG1    */
        phy_info_ptr->base_addr = OCTAL_TOP_REGS;
        glb_wdata    =   (test_num == 1) ? (uint16_t) glb_info->line_lane_mask : 0;
        glb_wmask    =   (uint16_t) glb_info->line_lane_mask;
        hsip_wr_fields(phy_info_ptr,  GP1_GP_REGS1_1_REG, glb_wmask, glb_wdata );

        plp_millenio_delay_ms(100);
        

        txpi_en_val     =   on_off_cnfg;
        /* capi_line_txpi_cnfg(phy_info_ptr, txpi_en_val); */
        lane_txpi_override.txpi_override_en = txpi_en_val;
        lane_txpi_override.ppm = 0;
        phy_info_ptr->core_ip = CORE_IP_LW;
        plp_millenio_lw_internal_set_txpi_ppm_override(phy_info_ptr, lane_txpi_override);

        plp_millenio_delay_ms(100);


        /*  Give reset pulse to FEC_ENC block */
        phy_info_ptr->base_addr = OCTAL_TOP_REGS;
        ret_val |= plp_millenio_capi_rst_egr_fec_enc_drstb_ln_cfg_set(phy_info_ptr, glb_info->line_lane_mask, RSTB_ASSERT);
        ret_val |= plp_millenio_capi_rst_egr_fec_enc_drstb_ln_cfg_set(phy_info_ptr, glb_info->line_lane_mask, RSTB_DEASSERT);


        /*  Configure global registers - END */

    }   /*  if(test_num == 1 || test_num==2)  */


    if(test_num == 3 || test_num == 4) {
    phy_info_ptr->base_addr = glb_info->quad_num ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
        err_ins_val = (test_num == 3) ? 1 : 0;
        if (port_mode_in == PCS_MODE_REST) {
           ret_val  = plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set(phy_info_ptr, postmux_bndl, err_ins_val);
        }
        else if (port_mode_in == PCS_MODE_100G) {
                if (postmux_bndl == POSTMUX_BNDL_0) {
                   ret_val  = plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set(phy_info_ptr, POSTMUX_BNDL_0, err_ins_val);
                   ret_val |= plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set(phy_info_ptr, POSTMUX_BNDL_1, err_ins_val);
                }
                else if (postmux_bndl == POSTMUX_BNDL_2) {
                   ret_val  = plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set(phy_info_ptr, POSTMUX_BNDL_2, err_ins_val);
                   ret_val |= plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set(phy_info_ptr, POSTMUX_BNDL_3, err_ins_val);
                }
                else {
                   return RR_ERROR_WRONG_INPUT_VALUE;
                }
        }
        else if (port_mode_in == PCS_MODE_200G) {
             ret_val  = plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set(phy_info_ptr, POSTMUX_BNDL_0, err_ins_val);
             ret_val |= plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set(phy_info_ptr, POSTMUX_BNDL_1, err_ins_val);
             ret_val |= plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set(phy_info_ptr, POSTMUX_BNDL_2, err_ins_val);
             ret_val |= plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set(phy_info_ptr, POSTMUX_BNDL_3, err_ins_val);
        }
        else {
             return RR_ERROR_WRONG_INPUT_VALUE;
        }
    }   /*  if(test_num == 3 || test_num==4)  */


    if(test_num == 5) {
        postmux_pattgen.postmux_patt_gen_cnfg_bndl0.patt_gen_sh_val_cnfg = glb_info->sync_hdr[0];
        postmux_pattgen.postmux_patt_gen_cnfg_bndl1.patt_gen_sh_val_cnfg = glb_info->sync_hdr[1];
        postmux_pattgen.postmux_patt_gen_cnfg_bndl2.patt_gen_sh_val_cnfg = glb_info->sync_hdr[2];
        postmux_pattgen.postmux_patt_gen_cnfg_bndl3.patt_gen_sh_val_cnfg = glb_info->sync_hdr[3];
        postmux_pattgen.postmux_patt_gen_cnfg_bndl0.patt_gen_word_cnfg   = glb_info->word_cnfg[0];
        postmux_pattgen.postmux_patt_gen_cnfg_bndl1.patt_gen_word_cnfg   = glb_info->word_cnfg[1];
        postmux_pattgen.postmux_patt_gen_cnfg_bndl2.patt_gen_word_cnfg   = glb_info->word_cnfg[2];
        postmux_pattgen.postmux_patt_gen_cnfg_bndl3.patt_gen_word_cnfg   = glb_info->word_cnfg[3];
        
        ret_val = plp_millenio_chal_postmux_config_pattgen(phy_info_ptr, port_mode_in, postmux_bndl, &postmux_pattgen);
    }   /*  if(test_num == 5)  */

    return ret_val;
}   /*  return_result_t plp_millenio_chal_postmux_patt_gen_top   */


