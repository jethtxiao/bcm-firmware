/**
 *
 * @file    capi_pcs_dmux_ing.c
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
#include "capi_client.h"
#include "common_util.h"
#include "capi_client_internal.h"
#include "capi_pcs_common.h"
#include "capi_pcs_dmux_ing.h"
#include "utils/hr_time.h"


/***************************************************************
 **  const definition for register access
 ***************************************************************/

const uint32_t plp_millenio_pcsdmux_dpen_ovrd_cnfg_reg[4] = {
    QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL1_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL2_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL3_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING
};

const uint16_t plp_millenio_bndl_rdengen_am_cycle_oval_cnfg_mask[4] = {
    QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_AM_CYCLE_OVAL_CNFG_MASK,
    QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL1_RDENGEN_AM_CYCLE_OVAL_CNFG_MASK,
    QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL2_RDENGEN_AM_CYCLE_OVAL_CNFG_MASK,
    QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL3_RDENGEN_AM_CYCLE_OVAL_CNFG_MASK
};

const uint16_t plp_millenio_bndl_rdengen_rdsel_oval_cnfg_mask[4] = {
    QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_RDSEL_OVAL_CNFG_MASK,
    QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL1_RDENGEN_RDSEL_OVAL_CNFG_MASK,
    QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL2_RDENGEN_RDSEL_OVAL_CNFG_MASK,
    QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL3_RDENGEN_RDSEL_OVAL_CNFG_MASK
};

const uint32_t plp_millenio_pcsdmux_pattgen_word_cnfg_reg[16] = {
    QUAD_SLV01_PCSDMUX_PATTGEN0_WORD0_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN0_WORD1_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN0_WORD2_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN0_WORD3_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN1_WORD0_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN1_WORD1_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN1_WORD2_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN1_WORD3_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN2_WORD0_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN2_WORD1_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN2_WORD2_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN2_WORD3_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN3_WORD0_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN3_WORD1_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN3_WORD2_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTGEN3_WORD3_CNFG_REGISTER_PCS_DMUX_ING
};


const uint32_t plp_millenio_pcsdmux_pattchk_word_cnfg_reg[16] = {
    QUAD_SLV01_PCSDMUX_PATTCHK0_WORD0_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK0_WORD1_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK0_WORD2_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK0_WORD3_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK1_WORD0_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK1_WORD1_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK1_WORD2_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK1_WORD3_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK2_WORD0_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK2_WORD1_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK2_WORD2_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK2_WORD3_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK3_WORD0_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK3_WORD1_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK3_WORD2_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK3_WORD3_CNFG_REGISTER_PCS_DMUX_ING
};

const uint32_t plp_millenio_pcsdmux_pattchk_errcnt_word_stat_addr[12] = {
    QUAD_SLV01_PCSDMUX_PATTCHK0_ERRCNT_WORD0_STAT_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK0_ERRCNT_WORD1_STAT_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK0_ERRCNT_WORD2_STAT_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK1_ERRCNT_WORD0_STAT_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK1_ERRCNT_WORD1_STAT_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK1_ERRCNT_WORD2_STAT_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK2_ERRCNT_WORD0_STAT_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK2_ERRCNT_WORD1_STAT_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK2_ERRCNT_WORD2_STAT_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK3_ERRCNT_WORD0_STAT_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK3_ERRCNT_WORD1_STAT_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_PATTCHK3_ERRCNT_WORD2_STAT_REGISTER_PCS_DMUX_ING
};

const uint32_t plp_millenio_pcsdmux_user_am_ptr_cnfg_reg[2] = {
    QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BANK1_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING
};

const uint32_t plp_millenio_pcsdmux_user_am_wdata_cnfg_reg[2] = {
    QUAD_SLV01_PCSDMUX_BANK0_USER_AM_WDATA_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BANK1_USER_AM_WDATA_CNFG_REGISTER_PCS_DMUX_ING
};

const uint32_t plp_millenio_pcsdmux_user_am_gap_lsb_cnfg_regs[4] = {
    QUAD_SLV01_PCSDMUX_BNDL0_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL1_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL2_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL3_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING,
};

/***************************************************************
 **  CAPI function definition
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
return_result_t plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_bndl_dpen_cnfg_t *cfg) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;
    uint8_t bndl = 0;

    if (cfg == (pcsdmux_bndl_dpen_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = ((uint16_t)cfg->bndl_am_drop_en_oval_cnfg << QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AM_DROP_EN_OVAL_CNFG_SHIFT) +
            ((uint16_t)cfg->bndl_scram_en_oval_cnfg   << QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_SCRAM_EN_OVAL_CNFG_SHIFT) +
            ((uint16_t)cfg->bndl_aminsrt_en_oval_cnfg << QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMINSRT_EN_OVAL_CNFG_SHIFT) +
            ((uint16_t)cfg->bndl_am_drop_en_ovrd_cnfg << QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AM_DROP_EN_OVRD_CNFG_SHIFT) +
            ((uint16_t)cfg->bndl_scram_en_ovrd_cnfg   << QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_SCRAM_EN_OVRD_CNFG_SHIFT) +
            ((uint16_t)cfg->bndl_aminsrt_en_ovrd_cnfg << QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMINSRT_EN_OVRD_CNFG_SHIFT);
        wmask = QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AM_DROP_EN_OVAL_CNFG_MASK |
            QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_SCRAM_EN_OVAL_CNFG_MASK |
            QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMINSRT_EN_OVAL_CNFG_MASK |
            QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AM_DROP_EN_OVRD_CNFG_MASK |
            QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_SCRAM_EN_OVRD_CNFG_MASK |
            QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMINSRT_EN_OVRD_CNFG_MASK;

        hsip_wr_fields(phy_info_ptr,  plp_millenio_pcsdmux_dpen_ovrd_cnfg_reg[glb_in], wmask, wdata );
        if (cfg->bndl_mask == 0xF)  /* special case for 200G bundle */
            hsip_wr_fields(phy_info_ptr,  plp_millenio_pcsdmux_dpen_ovrd_cnfg_reg[glb_in+2], wmask, wdata );

        wdata = ((uint16_t)cfg->bndl_rdengen_en_oval_cnfg << glb_in);
        wmask = (uint16_t) 0x0001 << glb_in;
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG0_REGISTER_PCS_DMUX_ING, wmask, wdata );

        wdata = ((uint16_t)cfg->bndl_rdengen_am_cycle_oval_cnfg << (glb_in<<2));
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING, plp_millenio_bndl_rdengen_am_cycle_oval_cnfg_mask[glb_in], wdata );

        for (bndl=0; bndl<4; bndl++) {
            if (msbmask(bndl) & cfg->bndl_mask) {
                wdata = ((uint16_t)cfg->bndl_rdengen_rdsel_oval_cnfg << (bndl<<1));
                hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING, plp_millenio_bndl_rdengen_rdsel_oval_cnfg_mask[bndl], wdata );

                wdata = ((uint16_t)cfg->bndl_rdengen_rdsel_ovrd_cnfg << (QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_RDSEL_OVRD_CNFG_SHIFT+bndl));
                wmask = (uint16_t) (QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_RDSEL_OVRD_CNFG_MASK << bndl);
                hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING, wmask, wdata );
            }
        }

        wdata = ((uint16_t)cfg->bndl_rdengen_am_cycle_ovrd_cnfg << (QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_AM_CYCLE_OVRD_CNFG_SHIFT+(glb_in<<2)));
        wmask = (uint16_t) (QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_AM_CYCLE_OVRD_CNFG_MASK <<(glb_in<<2));
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING, wmask, wdata );

        wdata  = ((uint16_t)cfg->bndl_rdengen_am_gap_ovrd_cnfg << (QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_USER_AM_INTERVAL_EN_SHIFT+glb_in));
        wdata |= ((cfg->bndl_rdengen_am_gap_oval_cnfg & 0x30000) >> (QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_USER_AM_INTERVAL_MSB_SHIFT-(glb_in<<1)));
        wmask  = (QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_USER_AM_INTERVAL_EN_MASK << glb_in);
        wmask |= (QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_USER_AM_INTERVAL_MSB_MASK << (glb_in<<1));
        hsip_wr_fields(phy_info_ptr, QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata);

        wdata = (cfg->bndl_rdengen_am_gap_oval_cnfg & 0xFFFF);
        hsip_wr_reg_(phy_info_ptr, plp_millenio_pcsdmux_user_am_gap_lsb_cnfg_regs[glb_in], wdata);

        wdata = ((uint16_t)cfg->bndl_rdengen_en_ovrd_cnfg << (4+glb_in));
        wmask = (uint16_t) 0x0010 << glb_in;
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG0_REGISTER_PCS_DMUX_ING, wmask, wdata );

    }
    return retVal; 

}   /*  plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_set     */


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
return_result_t plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_get (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_bndl_dpen_cnfg_t *cfg) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t rdata = 0;

    if (cfg == (pcsdmux_bndl_dpen_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, plp_millenio_pcsdmux_dpen_ovrd_cnfg_reg[glb_in]));
        cfg->bndl_am_drop_en_oval_cnfg  = (uint8_t) ((rdata & QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AM_DROP_EN_OVAL_CNFG_MASK) 
                >> QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AM_DROP_EN_OVAL_CNFG_SHIFT); 
        cfg->bndl_scram_en_oval_cnfg    = (uint8_t) ((rdata & QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_SCRAM_EN_OVAL_CNFG_MASK) 
                >> QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_SCRAM_EN_OVAL_CNFG_SHIFT);
        cfg->bndl_aminsrt_en_oval_cnfg  = (uint8_t) ((rdata & QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMINSRT_EN_OVAL_CNFG_MASK) 
                >> QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMINSRT_EN_OVAL_CNFG_SHIFT);

        cfg->bndl_am_drop_en_ovrd_cnfg  = (uint8_t) ((rdata & QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AM_DROP_EN_OVRD_CNFG_MASK) 
                >> QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AM_DROP_EN_OVRD_CNFG_SHIFT); 
        cfg->bndl_scram_en_ovrd_cnfg    = (uint8_t) ((rdata & QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_SCRAM_EN_OVRD_CNFG_MASK) 
                >> QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_SCRAM_EN_OVRD_CNFG_SHIFT);
        cfg->bndl_aminsrt_en_ovrd_cnfg  = (uint8_t) ((rdata & QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMINSRT_EN_OVRD_CNFG_MASK) 
                >> QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMINSRT_EN_OVRD_CNFG_SHIFT);

        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG0_REGISTER_PCS_DMUX_ING));
        cfg->bndl_rdengen_en_oval_cnfg = (uint8_t) ((rdata & (0x00000001 << glb_in))
                >> glb_in);

        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING));
        cfg->bndl_rdengen_am_cycle_oval_cnfg = (uint8_t) ((rdata & plp_millenio_bndl_rdengen_am_cycle_oval_cnfg_mask[glb_in]) >> (glb_in*4));

        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING));
        cfg->bndl_rdengen_am_cycle_oval_cnfg = (uint8_t) ((rdata & plp_millenio_bndl_rdengen_rdsel_oval_cnfg_mask[glb_in]) >> (glb_in*2));

        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG0_REGISTER_PCS_DMUX_ING));
        cfg->bndl_rdengen_en_ovrd_cnfg = (uint8_t) ((rdata & (QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG0_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_EN_OVRD_CNFG_MASK << glb_in))
                >> (QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG0_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_EN_OVRD_CNFG_SHIFT+glb_in));
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING));
        cfg->bndl_rdengen_am_cycle_ovrd_cnfg = (uint8_t) ((rdata & (QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_AM_CYCLE_OVRD_CNFG_MASK <<(glb_in*4))) >> (3+(glb_in*4)));

        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING));
        cfg->bndl_rdengen_rdsel_ovrd_cnfg = (uint8_t) ((rdata & (QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_RDSEL_OVRD_CNFG_MASK << glb_in)) >> 
                (glb_in+QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_RDSEL_OVRD_CNFG_SHIFT));

    }
    return retVal; 

}   /*  plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_get     */


/*  Pattern generator functions   */
/*  ===========================   */

/**
 * @brief       plp_millenio_chal_pcsdmux_patt_gen_top (const phy_info_t* phy_info_ptr, uint8_t port_mode_in, pcs_glb_info_t* glb_info, uint8_t test_num)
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
return_result_t plp_millenio_chal_pcsdmux_patt_gen_top (phy_info_t* phy_info_ptr, uint8_t port_mode, pcs_glb_info_t* glb_info, uint8_t test_num)
{
    return_result_t ret_val = RR_SUCCESS;
    uint8_t on_off_cnfg;
    uint16_t glb_wdata, glb_wmask;
    uint16_t patt_gen_en_val;
    uint8_t  i;
    uint8_t txpi_en_val;
    lane_txpi_override_t lane_txpi_override;

    pcsdmux_pattgen_t pcsdmux_pattgen_var;

    pcsdmux_bndl_buswidth_sel_cnfg_t pcsdmux_bndl_buswidth_sel_cnfg_bndl;

    pcs_function_mode_t port_mode_in;

    pcsdmux_bndl_dpen_cnfg_t pcsdmux_bndl_dpen_cnfg_var;
    pcsdmux_bndl_t pcsdmux_bndl = (pcsdmux_bndl_t) glb_info->bndl_num;

    plp_millenio_util_memset(&pcsdmux_bndl_dpen_cnfg_var, 0, sizeof(pcsdmux_bndl_dpen_cnfg_t));
    plp_millenio_util_memset(&pcsdmux_pattgen_var, 0, sizeof(pcsdmux_pattgen_t));
    phy_info_ptr->base_addr = glb_info->quad_num ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
    port_mode_in = (pcs_function_mode_t) port_mode;

    if(test_num == 1 || test_num == 2) {
        patt_gen_en_val = (test_num == 1) ? 1 : 0;
        on_off_cnfg     = (test_num == 1) ? 1 : 0;

        pcsdmux_bndl_dpen_cnfg_var.bndl_am_drop_en_ovrd_cnfg   = on_off_cnfg;
        pcsdmux_bndl_dpen_cnfg_var.bndl_scram_en_ovrd_cnfg     = on_off_cnfg;
        pcsdmux_bndl_dpen_cnfg_var.bndl_aminsrt_en_ovrd_cnfg   = on_off_cnfg;
        pcsdmux_bndl_dpen_cnfg_var.bndl_rdengen_am_cycle_ovrd_cnfg   = 0;
        pcsdmux_bndl_dpen_cnfg_var.bndl_rdengen_rdsel_ovrd_cnfg   = on_off_cnfg;
        pcsdmux_bndl_dpen_cnfg_var.bndl_rdengen_en_ovrd_cnfg   = on_off_cnfg;

        pcsdmux_bndl_dpen_cnfg_var.bndl_am_drop_en_oval_cnfg   = on_off_cnfg;
        pcsdmux_bndl_dpen_cnfg_var.bndl_scram_en_oval_cnfg     = on_off_cnfg;
        pcsdmux_bndl_dpen_cnfg_var.bndl_aminsrt_en_oval_cnfg   = on_off_cnfg;
        pcsdmux_bndl_dpen_cnfg_var.bndl_rdengen_en_oval_cnfg   = on_off_cnfg;
        pcsdmux_bndl_dpen_cnfg_var.bndl_rdengen_am_cycle_oval_cnfg   = 0;   /*AM_CYCLE_25G;*/
        pcsdmux_bndl_dpen_cnfg_var.bndl_rdengen_rdsel_oval_cnfg   = glb_info->rd_ctrl_bndl;

        pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_ovrd_cnfg = on_off_cnfg;

        if (port_mode_in == PCS_MODE_REST) {
            ret_val = plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set(phy_info_ptr, pcsdmux_bndl, patt_gen_en_val);
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x0001;
            ret_val |= plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, pcsdmux_bndl, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_set (phy_info_ptr, pcsdmux_bndl, &pcsdmux_bndl_dpen_cnfg_var);
        }
        else if (port_mode_in == PCS_MODE_100G) {
            pcsdmux_bndl_dpen_cnfg_var.bndl_rdengen_am_cycle_oval_cnfg   = 0; /*AM_CYCLE_100G;*/
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x0002;
            if (pcsdmux_bndl == PCSDMUX_BNDL_0) {
                ret_val  = plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);
                ret_val |= plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);

                ret_val |= plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, patt_gen_en_val);
                ret_val |= plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, patt_gen_en_val);
                ret_val |= plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_set (phy_info_ptr, PCSDMUX_BNDL_0, &pcsdmux_bndl_dpen_cnfg_var);
            }
            else if (pcsdmux_bndl == PCSDMUX_BNDL_2) {
                ret_val  = plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);
                ret_val |= plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);

                ret_val |= plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, patt_gen_en_val);
                ret_val |= plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, patt_gen_en_val);
                ret_val |= plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_set (phy_info_ptr, PCSDMUX_BNDL_2, &pcsdmux_bndl_dpen_cnfg_var);
            }
            else {
                return RR_ERROR_WRONG_INPUT_VALUE;
            }
        }
        else if (port_mode_in == PCS_MODE_200G) {
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x0002;
            ret_val  = plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);

            pcsdmux_bndl_dpen_cnfg_var.bndl_rdengen_am_cycle_oval_cnfg   = 0;  /*AM_CYCLE_200G;*/
            ret_val |= plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, patt_gen_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, patt_gen_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, patt_gen_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, patt_gen_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_set (phy_info_ptr, PCSDMUX_BNDL_0, &pcsdmux_bndl_dpen_cnfg_var);
        }
        else {
            return RR_ERROR_WRONG_INPUT_VALUE;
        }

        /*  Configure global registers - BEGIN */

        /*  Suppress data squelch by writing to GP1_REG1    */
        phy_info_ptr->base_addr = OCTAL_TOP_REGS;
        glb_wdata    =   (test_num == 1) ? (glb_info->line_lane_mask) << 8 : 0;
        glb_wmask    =   (glb_info->line_lane_mask) << 8;
        hsip_wr_fields(phy_info_ptr,  GP1_GP_REGS1_1_REG, glb_wmask, glb_wdata );

        plp_millenio_delay_ms(100) ;


        txpi_en_val     =   on_off_cnfg;
        /*plp_millenio_capi_client_txpi_cnfg(phy_info_ptr, txpi_en_val); */
        lane_txpi_override.txpi_override_en = txpi_en_val;
        lane_txpi_override.ppm = 0;
        phy_info_ptr->core_ip = CORE_IP_CLIENT;
        plp_millenio_bh_internal_set_txpi_ppm_override(phy_info_ptr, lane_txpi_override);

        plp_millenio_delay_ms(100) ;



        /*  Give reset pulse to FEC_ENC block */
        phy_info_ptr->base_addr = OCTAL_TOP_REGS;
        plp_millenio_capi_rst_igr_fec_enc_drstb_ln_cfg_set(phy_info_ptr, glb_info->host_lane_mask, RSTB_ASSERT);
        plp_millenio_capi_rst_igr_fec_enc_drstb_ln_cfg_set(phy_info_ptr, glb_info->host_lane_mask, RSTB_DEASSERT);


        /*  Configure global registers - END */

    }   /*  if(test_num == 1 || test_num == 2)  */

    if(test_num == 0) {
    }   /*  if(test_num == 0)  */

    if(test_num == 3 || test_num == 4) {
        patt_gen_en_val = (test_num == 3) ? 1 : 0;
        if (port_mode_in == PCS_MODE_REST) {
            ret_val = plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set(phy_info_ptr, pcsdmux_bndl, patt_gen_en_val);
        }
        else if (port_mode_in == PCS_MODE_100G) {
            if (pcsdmux_bndl == PCSDMUX_BNDL_0) {
                ret_val  = plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, patt_gen_en_val);
                ret_val |= plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, patt_gen_en_val);
            }
            else if (pcsdmux_bndl == PCSDMUX_BNDL_2) {
                ret_val  = plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, patt_gen_en_val);
                ret_val |= plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, patt_gen_en_val);
            }
            else {
                return RR_ERROR_WRONG_INPUT_VALUE;
            }
        }
        else if (port_mode_in == PCS_MODE_200G) {
            ret_val  = plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, patt_gen_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, patt_gen_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, patt_gen_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, patt_gen_en_val);
        }
        else {
            return RR_ERROR_WRONG_INPUT_VALUE;
        }

    }   /*  if(test_num == 3 || test_num == 4)  */

    if(test_num == 5) {

        for(i=0;i<=3;i++) {
            pcsdmux_pattgen_var.pcsdmux_pattgen_cnfg_bndl[i].pattgen_shhdr_cnfg = glb_info->sync_hdr[i];
            pcsdmux_pattgen_var.pcsdmux_pattgen_cnfg_bndl[i].pattgen_word_cnfg =  glb_info->word_cnfg[i];
        }
        ret_val = plp_millenio_chal_pcsdmux_config_pattgen (phy_info_ptr, port_mode_in, pcsdmux_bndl, &pcsdmux_pattgen_var);
    }   /*  if(test_num == 5)  */

    return ret_val;
}   /*  plp_millenio_chal_pcsdmux_patt_gen_top   */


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
return_result_t plp_millenio_chal_pcsdmux_pattgen_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattgen_cnfg_t *cfg) {
    return_result_t retVal = RR_SUCCESS;
    int i = 0;
    uint16_t wdata = 0, wmask = 0;

    if (cfg == (pcsdmux_pattgen_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        for(i=0;i<=3;i++) {
            wdata = (uint16_t) ((cfg->pattgen_word_cnfg >> (i*16)) & 0x000000000000ffff);
            hsip_wr_reg_(phy_info_ptr, plp_millenio_pcsdmux_pattgen_word_cnfg_reg[4*glb_in+i], wdata);
        }
        wdata = ((uint16_t)cfg->pattgen_shhdr_cnfg << (QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_SHHDR_CNFG_SHIFT+(glb_in*4))) + 
            ((uint16_t)cfg->pattgen_errins_cnfg << (QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_ERRINS_CNFG_SHIFT+(glb_in*4)));
        wmask = ((uint16_t) QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_SHHDR_CNFG_MASK  << (glb_in*4)) |
            ((uint16_t) QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_ERRINS_CNFG_MASK << (glb_in*4));
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata );

    }
    return retVal; 

}   /*  plp_millenio_chal_pcsdmux_pattgen_cnfg_set   */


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
return_result_t plp_millenio_chal_pcsdmux_pattgen_cnfg_get (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattgen_cnfg_t *cfg) {
    return_result_t retVal = RR_SUCCESS;
    int i = 0;
    uint16_t rdata = 0;

    if (cfg == (pcsdmux_pattgen_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    }
    else {
        for(i=0;i<=3;i++) {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, plp_millenio_pcsdmux_pattgen_word_cnfg_reg[glb_in+i]));
            cfg->pattgen_word_cnfg = cfg->pattgen_word_cnfg | (((uint64_t)rdata) << (glb_in*16));
        }

        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING));
        cfg->pattgen_shhdr_cnfg = (uint8_t) (rdata & (QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_SHHDR_CNFG_MASK  << (glb_in*4))
                >> (glb_in*4));
        cfg->pattgen_errins_cnfg = (uint8_t) (rdata & (QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_ERRINS_CNFG_MASK  << (glb_in*4))
                >> (glb_in*4));

    }
    return retVal; 
}


/**
 * @brief       plp_millenio_chal_pcsdmux_config_pattgen (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, pcsdmux_pattgen_cnfg_t *cfg)
 * @details      
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   port_mode_in: mode input : Mode below 100G(PCS_MODE_REST), PCS_MODE_100G, PCS_MODE_200G
 * @param[in]   glb_in: bundle number input : PCSDMUX_BNDL_0...PCSDMUX_BNDL_3.
 * @param[in]   cfg: pointer to corresponding structure <pcsdmux_pattgen_cnfg_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_pcsdmux_config_pattgen (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, pcsdmux_bndl_t glb_in, pcsdmux_pattgen_t *cfg) {
    return_result_t retVal = RR_SUCCESS;

    if (cfg == (pcsdmux_pattgen_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        if (port_mode_in == PCS_MODE_REST) {
            plp_millenio_chal_pcsdmux_pattgen_cnfg_set(phy_info_ptr, glb_in, &cfg->pcsdmux_pattgen_cnfg_bndl[0]);
        }
        else if (port_mode_in == PCS_MODE_100G) {
            if (glb_in == PCSDMUX_BNDL_0) {
                plp_millenio_chal_pcsdmux_pattgen_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, &cfg->pcsdmux_pattgen_cnfg_bndl[0]);
                plp_millenio_chal_pcsdmux_pattgen_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, &cfg->pcsdmux_pattgen_cnfg_bndl[1]);
            }
            else if (glb_in == PCSDMUX_BNDL_2) {
                plp_millenio_chal_pcsdmux_pattgen_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, &cfg->pcsdmux_pattgen_cnfg_bndl[2]);
                plp_millenio_chal_pcsdmux_pattgen_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, &cfg->pcsdmux_pattgen_cnfg_bndl[3]);
            }
            else {
                retVal = RR_ERROR_WRONG_INPUT_VALUE;
            }
        }
        else if (port_mode_in == PCS_MODE_200G) {
            plp_millenio_chal_pcsdmux_pattgen_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, &cfg->pcsdmux_pattgen_cnfg_bndl[0]);
            plp_millenio_chal_pcsdmux_pattgen_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, &cfg->pcsdmux_pattgen_cnfg_bndl[1]);
            plp_millenio_chal_pcsdmux_pattgen_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, &cfg->pcsdmux_pattgen_cnfg_bndl[2]);
            plp_millenio_chal_pcsdmux_pattgen_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, &cfg->pcsdmux_pattgen_cnfg_bndl[3]);
        }
        else {
            retVal = RR_ERROR_WRONG_INPUT_VALUE;
        }
    }
    return retVal; 
}   /*  plp_millenio_chal_pcsdmux_config_pattgen     */



/**
 * @brief       plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in)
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
return_result_t plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_rst_bit) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = set_rst_bit         << (QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_EN_CNFG_SHIFT        + (glb_in*4));
        wmask = (QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_EN_CNFG_MASK        << (glb_in*4));
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata );
    }
    return retVal; 

}   /*  plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set    */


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
return_result_t plp_millenio_chal_pcsdmux_pattgen_en_cnfg_get (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint8_t* en_val_ptr) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t rdata = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING));
        *en_val_ptr  =  (uint8_t) ((rdata & (QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_EN_CNFG_MASK << glb_in*4)) 
                        >> (QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_EN_CNFG_SHIFT + (glb_in*4)) );
    }
    return retVal; 

}   /*  plp_millenio_chal_pcsdmux_pattgen_en_cnfg_get    */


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
return_result_t plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_rst_data) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = set_rst_data         << (QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_ERRINS_CNFG_SHIFT        + (glb_in*4));
        wmask = (QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_ERRINS_CNFG_MASK        << (glb_in*4));
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata );
    } 
    return retVal; 

}   /*  plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set    */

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
return_result_t plp_millenio_chal_pcsdmux_bndl_descram_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_rst_data) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = (set_rst_data << QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_DESCRAM_EN_OVAL_CNFG_SHIFT) | 
            (0x0001 << QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_DESCRAM_EN_OVRD_CNFG_SHIFT);
        wmask = QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_DESCRAM_EN_OVAL_CNFG_MASK |
            QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_DESCRAM_EN_OVRD_CNFG_MASK;

        hsip_wr_fields(phy_info_ptr,  plp_millenio_pcsdmux_dpen_ovrd_cnfg_reg[glb_in], wmask, wdata );
    }
    return retVal; 

}   /*  plp_millenio_chal_pcsdmux_bndl_descram_en_cnfg_set   */


/*  Pattern Checker functions   */
/*  =========================   */

/**
 * @brief       plp_millenio_chal_pcsdmux_patt_chk_top (phy_info_t* phy_info_ptr, uint8_t port_mode, pcs_glb_info_t* glb_info, uint8_t test_num)
 * @details     This function calls lower level chal function for patt_chk 
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   quad_num: Quad number for patt_chk. options : 0, 1.
 * @param[in]   port_mode_in: mode input : Mode bellow 100G(PCS_MODE_REST), PCS_MODE_100G, PCS_MODE_200G
 * @param[in]   test_num : selected function to be performed. List below :
 *                          0   :   "Get PATT_CHK configuration",
 *                          1   :   "enable FIX_PATT chk",
 *                          2   :   "disable FIX_PATT chk",
 *                          3   :   "Enable block error count mode (Disable bit error mode)",
 *                          4   :   "Enable bit error count mode (Disable block error mode)",
 *                          5   :   "configure FIX_PATT sync header value, mask and word"
 *                          6   :   "configure FIX_PATT word",
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_pcsdmux_patt_chk_top (phy_info_t* phy_info_ptr, uint8_t port_mode, pcs_glb_info_t* glb_info, uint8_t test_num) {
    return_result_t ret_val = RR_SUCCESS;
    int i = 0;
    uint8_t patt_chk_en_val;
    uint8_t patt_gen_en_stat = 0;
    pcs_function_mode_t port_mode_in;
    pcsdmux_bndl_t  bndl_p0, bndl_p1, bndl_p2, bndl_p3; /*  Creating typecasted bndl values */
    pcsdmux_bndl_buswidth_sel_cnfg_t pcsdmux_bndl_buswidth_sel_cnfg_bndl;
    pcsdmux_bndl_t  pcsdmux_bndl = (pcsdmux_bndl_t) glb_info->bndl_num;

    pcsdmux_bndl_dpen_cnfg_t pcsdmux_bndl_dpen_cnfg_var;
    pcsdmux_pattchk_t pcsdmux_pattchk_var;
    pcsdmux_pattchk_shhdr_t pcsdmux_pattchk_shhdr_cnfg_var; 
    pcsdmux_pattchk_errcnt_t pcsdmux_pattchk_err_stat_var;

    plp_millenio_util_memset(&pcsdmux_bndl_dpen_cnfg_var, 0, sizeof(pcsdmux_bndl_dpen_cnfg_t));
    phy_info_ptr->base_addr = glb_info->quad_num ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
    port_mode_in = (pcs_function_mode_t) port_mode;

    bndl_p0     =   (pcsdmux_bndl_t) ((glb_info->bndl_num) + 0);
    bndl_p1     =   (pcsdmux_bndl_t) ((glb_info->bndl_num) + 1);
    bndl_p2     =   (pcsdmux_bndl_t) ((glb_info->bndl_num) + 2);
    bndl_p3     =   (pcsdmux_bndl_t) ((glb_info->bndl_num) + 3);

    if(test_num == 1 || test_num == 2) {
        patt_chk_en_val = (test_num == 1) ? 1 : 0;
        pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_ovrd_cnfg = patt_chk_en_val;
        if (port_mode_in == PCS_MODE_REST) {
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x0001;
            ret_val  = plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, pcsdmux_bndl, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);

            ret_val |= plp_millenio_chal_pcsdmux_bndl_descram_en_cnfg_set(phy_info_ptr, bndl_p0, patt_chk_en_val);

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_en_cnfg_set(phy_info_ptr, bndl_p0, patt_chk_en_val);
        }
        else if (port_mode_in == PCS_MODE_100G) {
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x0002;
            ret_val  = plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, bndl_p0, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, bndl_p1, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);

            ret_val |= plp_millenio_chal_pcsdmux_bndl_descram_en_cnfg_set(phy_info_ptr, bndl_p0, patt_chk_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_descram_en_cnfg_set(phy_info_ptr, bndl_p1, patt_chk_en_val);

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_en_cnfg_set(phy_info_ptr, bndl_p0, patt_chk_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_en_cnfg_set(phy_info_ptr, bndl_p1, patt_chk_en_val);
        }
        else if (port_mode_in == PCS_MODE_200G) {
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x0002;
            ret_val  = plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, bndl_p0, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, bndl_p1, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, bndl_p2, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, bndl_p3, &pcsdmux_bndl_buswidth_sel_cnfg_bndl);

            ret_val |= plp_millenio_chal_pcsdmux_bndl_descram_en_cnfg_set(phy_info_ptr, bndl_p0, patt_chk_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_descram_en_cnfg_set(phy_info_ptr, bndl_p1, patt_chk_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_descram_en_cnfg_set(phy_info_ptr, bndl_p2, patt_chk_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_bndl_descram_en_cnfg_set(phy_info_ptr, bndl_p3, patt_chk_en_val);

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_en_cnfg_set(phy_info_ptr, bndl_p0, patt_chk_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_en_cnfg_set(phy_info_ptr, bndl_p1, patt_chk_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_en_cnfg_set(phy_info_ptr, bndl_p2, patt_chk_en_val);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_en_cnfg_set(phy_info_ptr, bndl_p3, patt_chk_en_val);
        } else {
            return RR_ERROR_WRONG_INPUT_VALUE;
        }


        /*  Configure Scrambler - BEGIN */
        /*  When checker is configured, descrambler gets enabled. If the pattern is to be also carried
         *   forward, then scrambler needs to be enabled. Hence on enabling checker, descrambler is
         *   turned on.
         */
        ERR_FUNC(plp_millenio_chal_pcsdmux_pattgen_en_cnfg_get(phy_info_ptr, pcsdmux_bndl, &patt_gen_en_stat));
        if (patt_gen_en_stat)   {
            /*  patt_gen is enabled in ingress side so don't configure scrambler,
             *   since it would already be configured in desired state. */
            /*  CAPI_DEBUG_PRINTF ("\n\nIngress side pattern_gen is on, so skipping scrambler configuration to %d\n", patt_chk_en_val); */
        }   else    {
            /*  CAPI_DEBUG_PRINTF ("\n\nIngress side pattern_gen is off, so configuring scrambler_enable to %d\n", patt_chk_en_val);    */
            ret_val |= plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_get (phy_info_ptr, pcsdmux_bndl, &pcsdmux_bndl_dpen_cnfg_var);
            pcsdmux_bndl_dpen_cnfg_var.bndl_scram_en_ovrd_cnfg     = patt_chk_en_val;
            pcsdmux_bndl_dpen_cnfg_var.bndl_scram_en_oval_cnfg     = patt_chk_en_val;
            ret_val |= plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_set (phy_info_ptr, pcsdmux_bndl, &pcsdmux_bndl_dpen_cnfg_var);

            /*  Give reset pulse to FEC_ENC block */
            phy_info_ptr->base_addr = OCTAL_TOP_REGS;
            plp_millenio_capi_rst_igr_fec_enc_drstb_ln_cfg_set(phy_info_ptr, glb_info->host_lane_mask, RSTB_ASSERT);
            plp_millenio_capi_rst_igr_fec_enc_drstb_ln_cfg_set(phy_info_ptr, glb_info->host_lane_mask, RSTB_DEASSERT);

        }   /*  else : if (patt_gen_en_stat)    */

        /*  Configure Scrambler - END */

    }   /*  if(test_num == 1 || test_num==2)  */

    if(test_num == 3) {
        if (port_mode_in == PCS_MODE_REST) {
            ret_val  = plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p0, 0x0001);
        }
        else if (port_mode_in == PCS_MODE_100G) {
            ret_val  = plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p0, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p1, 0x0001);
        }
        else if (port_mode_in == PCS_MODE_200G) {
            ret_val  = plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p0, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p1, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p2, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p3, 0x0001);
        }
        else {
            return RR_ERROR_WRONG_INPUT_VALUE;
        }
    }   /*  if(test_num == 3)  */

    if(test_num == 4) {
        if (port_mode_in == PCS_MODE_REST) {
            ret_val  = plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p0, 0x0000);
        }
        else if (port_mode_in == PCS_MODE_100G) {
            ret_val  = plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p0, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p1, 0x0000);
        }
        else if (port_mode_in == PCS_MODE_200G) {
            ret_val  = plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p0, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p1, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p2, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set(phy_info_ptr, bndl_p3, 0x0000);
        }
        else {
            return RR_ERROR_WRONG_INPUT_VALUE;
        }

    }   /*  if(test_num == 4)  */

    if(test_num == 5) {
        if (port_mode_in == PCS_MODE_REST) {
            ret_val  = plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_satur_cnfg_set(phy_info_ptr, bndl_p0, 0x0001);
        }
        else if (port_mode_in == PCS_MODE_100G) {
            ret_val  = plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_satur_cnfg_set(phy_info_ptr, bndl_p0, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_satur_cnfg_set(phy_info_ptr, bndl_p1, 0x0001);
        }
        else if (port_mode_in == PCS_MODE_200G) {
            ret_val  = plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_satur_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_satur_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_satur_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_satur_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, 0x0001);
        }
        else {
            return RR_ERROR_WRONG_INPUT_VALUE;
        }

        for(i=0;i<=3;i++) {
            pcsdmux_pattchk_shhdr_cnfg_var.pcsdmux_pattchk_shhdr_cnfg_bndl[i].pattchk_shhdr_cnfg = glb_info->sync_hdr[i];
            pcsdmux_pattchk_shhdr_cnfg_var.pcsdmux_pattchk_shhdr_cnfg_bndl[i].pattchk_mask_shdr_err_cnfg = glb_info->chk_mask_sh_err[i];
        }
        ret_val |= plp_millenio_chal_pcsdmux_pattchk_shhdr_set(phy_info_ptr,port_mode_in,(pcsdmux_bndl_t) glb_info->bndl_num,&pcsdmux_pattchk_shhdr_cnfg_var); 

        for(i=0;i<=3;i++) {
            pcsdmux_pattchk_var.pcsdmux_pattchk_cnfg_bndl[i].pattchk_word_cnfg = glb_info->word_cnfg[i];
        }
        ret_val |= plp_millenio_chal_pcsdmux_config_pattchk(phy_info_ptr,port_mode_in,(pcsdmux_bndl_t) glb_info->bndl_num,&pcsdmux_pattchk_var); 
    }   /*  if(test_num == 5)  */

    if(test_num == 6) {

        if (port_mode_in == PCS_MODE_REST) {
            /* Clear the external error counter */
            ret_val  = plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, bndl_p0, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, bndl_p0, 0x0000);

            /* Enable latching the internal error counter */
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, bndl_p0, 0x0001);

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_stat (phy_info_ptr, bndl_p0, &pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p0]);
            glb_info->chk_err_cnt[(uint8_t)bndl_p0] = pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p0].pattchk_errcnt_word_stat;

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, bndl_p0, 0x0000);

            /* Clear the internal error counter */
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, bndl_p0, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, bndl_p0, 0x0000);
        } else if (port_mode_in == PCS_MODE_100G) {
            /* Clear the external error counter */
            ret_val  = plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, bndl_p0, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, bndl_p1, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, bndl_p0, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, bndl_p1, 0x0000);

            /* Enable latching the internal error counter */
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, bndl_p0, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, bndl_p1, 0x0001);

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_stat (phy_info_ptr, bndl_p0, &pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p0]);
            glb_info->chk_err_cnt[(uint8_t)bndl_p0] = pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p0].pattchk_errcnt_word_stat;
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_stat (phy_info_ptr, bndl_p1, &pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p1]);
            glb_info->chk_err_cnt[(uint8_t)bndl_p1] = pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p1].pattchk_errcnt_word_stat;

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, bndl_p0, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, bndl_p1, 0x0000);

            /* Clear the internal error counter */
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, bndl_p0, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, bndl_p1, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, bndl_p0, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, bndl_p1, 0x0000);

        } else if (port_mode_in == PCS_MODE_200G) {
            ret_val  = plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, 0x0001);

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, 0x0000);

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, 0x0001);

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_stat (phy_info_ptr, PCSDMUX_BNDL_0, &pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p0]);
            glb_info->chk_err_cnt[0] = pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p0].pattchk_errcnt_word_stat;
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_stat (phy_info_ptr, PCSDMUX_BNDL_1, &pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p1]);
            glb_info->chk_err_cnt[1] = pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p1].pattchk_errcnt_word_stat;
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_stat (phy_info_ptr, PCSDMUX_BNDL_2, &pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p2]);
            glb_info->chk_err_cnt[2] = pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p2].pattchk_errcnt_word_stat;
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_stat (phy_info_ptr, PCSDMUX_BNDL_3, &pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p3]);
            glb_info->chk_err_cnt[3] = pcsdmux_pattchk_err_stat_var.pcsdmux_pattchk_err_stat_bndl[(uint8_t)bndl_p3].pattchk_errcnt_word_stat;

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, 0x0000);

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, 0x0001);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, 0x0001);

            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, 0x0000);
            ret_val |= plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, 0x0000);

        }
        else {
            ret_val = RR_ERROR_WRONG_INPUT_VALUE;
        }

    }   /*  if(test_num == 6)  */

    return ret_val;
}   /*  plp_millenio_chal_pcsdmux_patt_chk_top   */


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
return_result_t plp_millenio_chal_pcsdmux_pattchk_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_cnfg_t *cfg) {
    return_result_t retVal = RR_SUCCESS;
    int i = 0;
    uint16_t wdata = 0;

    if (cfg == (pcsdmux_pattchk_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        for(i=0;i<=3;i++) {
            wdata = (uint16_t) ((cfg->pattchk_word_cnfg >> (i*16)) & 0x000000000000ffff);
            hsip_wr_reg_(phy_info_ptr, plp_millenio_pcsdmux_pattchk_word_cnfg_reg[glb_in*4+i], wdata);
        }
    } 
    return retVal; 
}   /*  plp_millenio_chal_pcsdmux_pattchk_cnfg_set   */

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
return_result_t plp_millenio_chal_pcsdmux_pattchk_cnfg_get (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_cnfg_t *cfg) {
    return_result_t retVal = RR_SUCCESS;
    int i = 0;
    uint16_t rdata = 0;

    if (cfg == (pcsdmux_pattchk_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        /* ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING));
           cfg->pattchk_mask_shdr_err_cnfg     = (uint8_t) ((rdata & (QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_MASK_SHDR_ERR_CNFG_MASK     << glb_in))
           >> (QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_MASK_SHDR_ERR_CNFG_SHIFT       + glb_in));    

           ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING));
           cfg->pattchk_blk_err_cnt_en_cnfg = (uint8_t) ((rdata & (QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_PATTCHK0_BLK_ERR_CNT_EN_CNFG_MASK << glb_in)) 
           >> (QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_PATTCHK0_BLK_ERR_CNT_EN_CNFG_SHIFT     + glb_in));
         */
        for(i=0;i<=3;i++) {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, plp_millenio_pcsdmux_pattchk_word_cnfg_reg[glb_in*4+i]));
            cfg->pattchk_word_cnfg = cfg->pattchk_word_cnfg | (((uint64_t)rdata) << (glb_in*16));
        }

        /* ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING));
           cfg->pattchk_shhdr_cnfg        = (uint8_t) ((rdata & (QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_SHHDR_CNFG_MASK           << (glb_in*4))) 
           >> (QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_SHHDR_CNFG_SHIFT             + (glb_in*4))); */
    }
    return retVal;
}   /*  plp_millenio_chal_pcsdmux_pattchk_cnfg_get   */


/**
 * @brief       plp_millenio_chal_pcsdmux_config_pattchk (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, pcsdmux_pattchk_cnfg_t *cfg)
 * @details      
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param[in]   port_mode_in: mode input : Mode bellow 100G(PCS_MODE_REST), PCS_MODE_100G, PCS_MODE_200G
 * @param[in]   glb_in: bundle number input : PCSDMUX_BNDL_0...PCSDMUX_BNDL_3.
 * @param[in]   cfg: pointer to corresponding structure <pcsdmux_pattchk_cnfg_t>
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_chal_pcsdmux_config_pattchk (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_t *cfg) {
    return_result_t retVal = RR_SUCCESS;

    if (cfg == (pcsdmux_pattchk_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        if (port_mode_in == PCS_MODE_REST) {
            plp_millenio_chal_pcsdmux_pattchk_cnfg_set(phy_info_ptr, glb_in, &cfg->pcsdmux_pattchk_cnfg_bndl[glb_in]);
        }
        else if (port_mode_in == PCS_MODE_100G) {
            if (glb_in == PCSDMUX_BNDL_0) {
                plp_millenio_chal_pcsdmux_pattchk_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, &cfg->pcsdmux_pattchk_cnfg_bndl[0]);
                plp_millenio_chal_pcsdmux_pattchk_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, &cfg->pcsdmux_pattchk_cnfg_bndl[1]);
            }
            else if (glb_in == PCSDMUX_BNDL_2) {
                plp_millenio_chal_pcsdmux_pattchk_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, &cfg->pcsdmux_pattchk_cnfg_bndl[2]);
                plp_millenio_chal_pcsdmux_pattchk_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, &cfg->pcsdmux_pattchk_cnfg_bndl[3]);
            }
            else {
                retVal = RR_ERROR_WRONG_INPUT_VALUE;
            }
        }
        else if (port_mode_in == PCS_MODE_200G) {
            plp_millenio_chal_pcsdmux_pattchk_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, &cfg->pcsdmux_pattchk_cnfg_bndl[0]);
            plp_millenio_chal_pcsdmux_pattchk_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, &cfg->pcsdmux_pattchk_cnfg_bndl[1]);
            plp_millenio_chal_pcsdmux_pattchk_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, &cfg->pcsdmux_pattchk_cnfg_bndl[2]);
            plp_millenio_chal_pcsdmux_pattchk_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, &cfg->pcsdmux_pattchk_cnfg_bndl[3]);
        }
        else {
            retVal = RR_ERROR_WRONG_INPUT_VALUE;
        }
    }
    return retVal; 
}   /*  plp_millenio_chal_pcsdmux_config_pattchk     */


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
return_result_t plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_shhdr_cnfg_t *cfg) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (cfg == (pcsdmux_pattchk_shhdr_cnfg_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = ((uint16_t)cfg->pattchk_mask_shdr_err_cnfg     << (QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_MASK_SHDR_ERR_CNFG_SHIFT     + glb_in));
        wmask = (uint16_t) (QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_MASK_SHDR_ERR_CNFG_MASK     << glb_in);
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata );


        wdata = ((uint16_t) cfg->pattchk_shhdr_cnfg         << (QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_SHHDR_CNFG_SHIFT        + (glb_in*4)));
        wmask = (QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_SHHDR_CNFG_MASK        << (glb_in*4));
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata );


    }
    return retVal;
}   /*  plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set     */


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
return_result_t plp_millenio_chal_pcsdmux_pattchk_shhdr_set (const phy_info_t* phy_info_ptr, pcs_function_mode_t port_mode_in, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_shhdr_t *cfg) {
    return_result_t retVal = RR_SUCCESS;

    if (cfg == (pcsdmux_pattchk_shhdr_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        if (port_mode_in == PCS_MODE_REST) {
            plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set(phy_info_ptr, glb_in, &cfg->pcsdmux_pattchk_shhdr_cnfg_bndl[glb_in]);
        }
        else if (port_mode_in == PCS_MODE_100G) {
            if (glb_in == PCSDMUX_BNDL_0) {
                plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, &cfg->pcsdmux_pattchk_shhdr_cnfg_bndl[0]);
                plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, &cfg->pcsdmux_pattchk_shhdr_cnfg_bndl[1]);
            }
            else if (glb_in == PCSDMUX_BNDL_2) {
                plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, &cfg->pcsdmux_pattchk_shhdr_cnfg_bndl[2]);
                plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, &cfg->pcsdmux_pattchk_shhdr_cnfg_bndl[3]);
            }
            else {
                retVal = RR_ERROR_WRONG_INPUT_VALUE;
            }
        }
        else if (port_mode_in == PCS_MODE_200G) {
            plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_0, &cfg->pcsdmux_pattchk_shhdr_cnfg_bndl[0]);
            plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_1, &cfg->pcsdmux_pattchk_shhdr_cnfg_bndl[1]);
            plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_2, &cfg->pcsdmux_pattchk_shhdr_cnfg_bndl[2]);
            plp_millenio_chal_pcsdmux_pattchk_shhdr_cnfg_set(phy_info_ptr, PCSDMUX_BNDL_3, &cfg->pcsdmux_pattchk_shhdr_cnfg_bndl[3]);
        }
        else {
            retVal = RR_ERROR_WRONG_INPUT_VALUE;
        }
    }
    return retVal; 

}   /*  plp_millenio_chal_pcsdmux_pattchk_shhdr_set  */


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
return_result_t plp_millenio_chal_pcsdmux_pattchk_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = set_clr_data         << (QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_EN_CNFG_SHIFT        + (glb_in*4));
        wmask = (QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_EN_CNFG_MASK        << (glb_in*4));
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata );
    } 
    return retVal; 
}   /*  plp_millenio_chal_pcsdmux_pattchk_en_cnfg_set    */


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
return_result_t plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = set_clr_data << (QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_PATTCHK0_BLK_ERR_CNT_EN_CNFG_SHIFT + glb_in);
        wmask = (QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_PATTCHK0_BLK_ERR_CNT_EN_CNFG_MASK << glb_in);
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING, wmask, wdata );

    } 
    return retVal; 
}   /*  plp_millenio_chal_pcsdmux_pattchk_blk_err_cnt_en_cnfg_set    */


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
return_result_t plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = set_clr_data << (QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_ERRCNT_CLEAR_CNFG_SHIFT + (4*glb_in));
        wmask = (QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_ERRCNT_CLEAR_CNFG_MASK << (4*glb_in));
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata );

    } 
    return retVal; 
}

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
return_result_t plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_clear_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = set_clr_data << (QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_STAT_ERRCNT_CLEAR_CNFG_SHIFT + glb_in);
        wmask = (QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_STAT_ERRCNT_CLEAR_CNFG_MASK << glb_in);
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata );

    } 
    return retVal; 
}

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
return_result_t plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_satur_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = set_clr_data << (QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_STAT_ERRCNT_SATUR_CNFG_SHIFT + glb_in);
        wmask = (QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_STAT_ERRCNT_SATUR_CNFG_MASK << glb_in);
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata );

    } 
    return retVal; 
}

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
return_result_t plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = set_clr_data << (QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_STAT_ERRCNT_LATCH_CNFG_SHIFT + glb_in);
        wmask = (QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_STAT_ERRCNT_LATCH_CNFG_MASK << glb_in);
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata );

    } 
    return retVal; 
}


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
return_result_t plp_millenio_chal_pcsdmux_pattchk_errcnt_stat (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_pattchk_err_stat_t *cfg) {
    return_result_t retVal = RR_SUCCESS;
    int i = 0;
    uint16_t rdata;
    uint64_t rd_err_cnt = 0;

    if (cfg == (pcsdmux_pattchk_err_stat_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        /*  Read the error counter status register and populate the structure with the value    */
        for(i=0;i<3;i++) {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, plp_millenio_pcsdmux_pattchk_errcnt_word_stat_addr[3*glb_in+i]));
            rd_err_cnt = rd_err_cnt | ( ( (uint64_t)(rdata & 0xFFFF) ) << (i*16) );
        }
        cfg->pattchk_errcnt_word_stat = rd_err_cnt;
    }
    return retVal; 
}   /*  plp_millenio_chal_pcsdmux_pattchk_errcnt_stat    */

/**
 * @brief       plp_millenio_chal_pcsdmux_user_am_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t am_wptr_val)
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
return_result_t plp_millenio_chal_pcsdmux_user_am_en_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, uint16_t set_clr_data) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = set_clr_data << (QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_USER_AM_EN_CNFG_SHIFT + glb_in);
        wmask = (QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_USER_AM_EN_CNFG_MASK << glb_in);
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata );

    } 
    return retVal; 
}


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
return_result_t plp_millenio_chal_pcsdmux_user_am_wptr_cnfg_set (const phy_info_t* phy_info_ptr, uint8_t bank_num, uint16_t am_wptr_val) {
    return_result_t retVal = RR_SUCCESS;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        hsip_wr_fields(phy_info_ptr,  plp_millenio_pcsdmux_user_am_ptr_cnfg_reg[bank_num], QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING_BANK0_USER_AM_WPTR_START_MASK, am_wptr_val );
    }
    return retVal; 
}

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
return_result_t plp_millenio_chal_pcsdmux_user_am_rptr_cnfg_set (const phy_info_t* phy_info_ptr, uint8_t bank_num, uint16_t am_rptr_val) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = am_rptr_val << QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING_BANK0_USER_AM_RPTR_START_SHIFT;
        hsip_wr_fields(phy_info_ptr,  plp_millenio_pcsdmux_user_am_ptr_cnfg_reg[bank_num], QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING_BANK0_USER_AM_RPTR_START_MASK, wdata );
    }
    return retVal; 
}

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
return_result_t plp_millenio_chal_pcsdmux_user_am_wptr_clear (const phy_info_t* phy_info_ptr, uint8_t bank_num) {
    return_result_t retVal = RR_SUCCESS;
    uint32_t rdata;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING)); 
        if (bank_num == 0) {
            hsip_set_field_(phy_info_ptr, QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING, BANK0_USER_AM_WPTR_CLEAR, rdata, 0x1);
        } else {
            hsip_set_field_(phy_info_ptr, QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING, BANK1_USER_AM_WPTR_CLEAR, rdata, 0x1);
        }
        hsip_update_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING, rdata);
    }
    return retVal; 
}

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
return_result_t plp_millenio_chal_pcsdmux_user_am_rptr_clear (const phy_info_t* phy_info_ptr, uint8_t bank_num) {
    return_result_t retVal = RR_SUCCESS;
    uint32_t rdata;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING));
        if (bank_num == 0) {
            hsip_set_field_(phy_info_ptr, QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING, BANK0_USER_AM_RPTR_CLEAR, rdata, 0x1);
        } else {
            hsip_set_field_(phy_info_ptr, QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING, BANK1_USER_AM_RPTR_CLEAR, rdata, 0x1);
        }
        hsip_update_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING, rdata);
    }
    return retVal; 
}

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
return_result_t plp_millenio_chal_pcsdmux_user_am_wdata_cnfg_set (const phy_info_t* phy_info_ptr, uint8_t bank_num, pcsdmux_user_am_wdata_cnfg_t* cfg) {
    return_result_t retVal = RR_SUCCESS;
    uint32_t wdata;
    uint8_t i;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        for(i=0;i<20;i++) {
            wdata = (0x0000ffff &  cfg->pcsdmux_bank_user_am_wdata_cnfg_bank[bank_num].bank_user_am_wdata_cnfg[i] );
            hsip_wr_reg_(phy_info_ptr, plp_millenio_pcsdmux_user_am_wdata_cnfg_reg[bank_num], wdata);
            wdata = (0xffff0000 &  cfg->pcsdmux_bank_user_am_wdata_cnfg_bank[bank_num].bank_user_am_wdata_cnfg[i] ) >> 16;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_pcsdmux_user_am_wdata_cnfg_reg[bank_num], wdata);
        }
    }
    return retVal; 

}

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
return_result_t plp_millenio_chal_pcsdmux_configure_user_am_banks (phy_info_t* phy_info_ptr, pcs_glb_info_t* glb_info) {
    return_result_t retVal = RR_SUCCESS;

    uint8_t  i;

    pcsdmux_user_am_wdata_cnfg_t pcsdmux_user_am_wdata_cnfg_bank;
    plp_millenio_util_memset(&pcsdmux_user_am_wdata_cnfg_bank, 0x0, sizeof(pcsdmux_user_am_wdata_cnfg_t));
    /*pcsdmux_bndl_t pcsdmux_bndl = (pcsdmux_bndl_t) glb_info->bndl_num;*/

    phy_info_ptr->base_addr = glb_info->quad_num ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

    for (i=0;i<2;i++) {
        plp_millenio_chal_pcsdmux_user_am_en_cnfg_set(phy_info_ptr,(pcsdmux_bndl_t) (i*2),0);
        plp_millenio_chal_pcsdmux_user_am_en_cnfg_set(phy_info_ptr,(pcsdmux_bndl_t) ((i*2)+1),0);
        plp_millenio_chal_pcsdmux_user_am_wdata_cnfg_set(phy_info_ptr, i, &pcsdmux_user_am_wdata_cnfg_bank);
    }
    return retVal;
}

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
return_result_t plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_bndl_buswidth_sel_cnfg_t *pcsdmux_bndl_buswidth_sel_cnfg_bndl) {
    return_result_t retVal = RR_SUCCESS;
    uint16_t wdata = 0;
    uint16_t wmask = 0;

    if (phy_info_ptr == (phy_info_t*)NULL) {
        retVal = RR_ERROR;
    } 
    else {
        wdata = (((uint16_t)pcsdmux_bndl_buswidth_sel_cnfg_bndl->pcsdmux_bndl_buswidth_sel_oval_cnfg) << (QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_BUSWIDTH_SEL_OVAL_CNFG_SHIFT + (glb_in*2))) |
            (((uint16_t)pcsdmux_bndl_buswidth_sel_cnfg_bndl->pcsdmux_bndl_buswidth_sel_ovrd_cnfg) << (QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_BUSWIDTH_SEL_OVRD_CNFG_SHIFT + glb_in));
        wmask = (QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_BUSWIDTH_SEL_OVAL_CNFG_MASK << (glb_in*2)) |
            (QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_BUSWIDTH_SEL_OVRD_CNFG_MASK << (glb_in));
        hsip_wr_fields(phy_info_ptr,  QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata );

    } 
    return retVal; 
}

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
return_result_t plp_millenio_chal_pcsdmux_afifo_bndl_cnfg_set (const phy_info_t* phy_info_ptr, pcsdmux_bndl_t glb_in, pcsdmux_afifo_bndl_cfg_t *cfg) 
{
    uint8_t bndl;
    uint16_t wmask, wdata;

    wmask = wdata = 0;
    for (bndl=0; bndl<4; bndl++) {
        if (bndl == glb_in) {
            /* bndl_ctrl_en - ovrd/oval only for traffic bundle */
            /* ln0 @8/0; ln1 @9/1; ln2 @10/2; ln3 @11/3 */
            wmask = (0x101) << bndl;
            wdata = ((((uint16_t)cfg->bndl_ctrl_en_ovrd) << 8) | (cfg->bndl_ctrl_en_oval)) << bndl; 
            /* wdmux_sel - ovrd/oval for ln1/ln3 only in case of 100g/200g traffic bundle */
            /* ln1 @13/5  */
            /* ln3 @15/7  */
            if (bndl%2) {
                wmask |= (0x1010) << bndl;
                wdata |= ((((uint16_t)cfg->bndl_wdmux_ovrd) << 12) | (((uint16_t)cfg->bndl_wdmux_oval) << 4)) << bndl;
            }
        }
    }
    hsip_wr_fields(phy_info_ptr, QUAD_SLV01_PCSDMUX_AFIFO_CTRL_OVRD_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata);

    return RR_SUCCESS;
}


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
return_result_t plp_millenio_chal_pcsdmux_muxmerge_datasel_ovrd_cfg_set (const phy_info_t* phy_info_ptr, pcsdmux_muxmerge_datasel_ovrd_cfg_t* cfg)
{
    uint16_t wdata, wmask;

    wmask = 0xBBB;
    wdata = 0;

    wdata |= (uint16_t)((cfg->bus23_sel_ovrd) ? (0x8 | (cfg->bus23_sel_oval & 0x3)) : 0);
    wdata |= (uint16_t)((cfg->bus45_sel_ovrd) ? (0x8 | (cfg->bus45_sel_oval & 0x3)) : 0) << 4;
    wdata |= (uint16_t)((cfg->bus67_sel_ovrd) ? (0x8 | (cfg->bus67_sel_oval & 0x3)) : 0) << 8;

    hsip_wr_fields(phy_info_ptr, QUAD_SLV01_PCSDMUX_MUXMERGE_CNFG_REGISTER_PCS_DMUX_ING, wmask, wdata);

    return RR_SUCCESS;
}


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
return_result_t plp_millenio_chal_pcsdmux_muxmerge_datasel_ovrd_cfg_get (const phy_info_t* phy_info_ptr, pcsdmux_muxmerge_datasel_ovrd_cfg_t* cfg)
{
    uint16_t rdata;

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_MUXMERGE_CNFG_REGISTER_PCS_DMUX_ING));

     cfg->bus23_sel_ovrd = (rdata & (0x8 << 0)) ? 0x1 : 0; 
     cfg->bus45_sel_ovrd = (rdata & (0x8 << 4)) ? 0x1 : 0;
     cfg->bus67_sel_ovrd = (rdata & (0x8 << 8)) ? 0x1 : 0;
     cfg->bus23_sel_oval = (uint8_t) ( (rdata & (0x3 << 0)) >> 0 ); 
     cfg->bus45_sel_oval = (uint8_t) ( (rdata & (0x3 << 4)) >> 4 );
     cfg->bus67_sel_oval = (uint8_t) ( (rdata & (0x3 << 8)) >> 8 );

     return RR_SUCCESS;
     }


