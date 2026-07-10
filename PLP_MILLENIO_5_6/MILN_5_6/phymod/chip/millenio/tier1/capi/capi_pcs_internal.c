/**
 *
 * @file    capi_pcs_internal.c
 * @author  Firmware Team
 * @date    02/01/2017
 * @version 0.1
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief    brief description of the block source file, sequences/flow/etc.
 *
 * @section  description - for internal use only
 * 
 */

#include "regs_common.h"
#include "capi_log.h"
#include "capi_rst.h"
#include "capi.h"
#include "common_util.h"
#include "capi_pcs_postmux.h"
#include "capi_pcs_dmux_ing.h"
#include "capi_pcs_premux.h"
#include "capi_pcs_fec_misc.h"
#include "capi_pcs_internal.h"
#include "chal_clk_ovrd.h"
#include "chal_kp4_fec.h"

extern return_result_t plp_millenio_ocw_fw_ignore_fault_hndl (capi_phy_info_t* phy_info_ptr, uint8_t lane_mask, capi_direction_t direction, capi_enable_t ignore_fhdlr, boolean is_pgen_fhdlr);

extern return_stat_t plp_millenio_capi_get_port_entry_from_capi(capi_config_info_t* config_info_ptr, capi_port_entry_t* capi_get_port_entry);


/**
 * @brief       plp_millenio_egr_pcs_pattgen_am_cfg (phy_info_t* phy_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_fec_type_t fec_type, capi_function_mode_t func_mode, capi_enable_t enable)
 * @details     AM gen configurations for PCS pattgen on egress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_egr_pcs_pattgen_am_cfg (phy_info_t* phy_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_fec_type_t fec_type, capi_function_mode_t func_mode, capi_enable_t enable)
{
    premux_block_en_cnfg_t premux_block_cfg;
    premux_rd_ctrl_cnfg_t premux_rd_ctrl_cnfg;
    premux_rd_ctrl_lanesel_cnfg_t premux_rd_ctrl_lanesel_cnfg;
    uint8_t am_cycle_oval_cnfg;
    uint32_t am_gap_oval_cnfg;
    uint8_t premux_rd_ctrl_lanesel_cnfg_mask;
    uint8_t on_off_cnfg = (enable == CAPI_ENABLE) ? 1 : 0;
    uint16_t  wmask, wdata;
    uint8_t bndl, quad;

    INIT_PREMUX_BLOCK_EN_CNFG_S(premux_block_cfg);
    premux_block_cfg.bndl_am_drop_en_ovrd_en_cnfg         =   on_off_cnfg;
    premux_block_cfg.bndl_am_drop_en_ovrd_val_cnfg        =   on_off_cnfg;

    INIT_PREMUX_RD_CTRL_CNFG_S(premux_rd_ctrl_cnfg);
    premux_rd_ctrl_cnfg.rd_ctrl_bndl_en_ovrd_en_cnfg      =   on_off_cnfg;
    premux_rd_ctrl_cnfg.rd_ctrl_bndl_en_ovrd_val_cnfg     =   on_off_cnfg;

    switch(func_mode) {
        case CAPI_MODE_200G:
            am_cycle_oval_cnfg  = AM_CYCLE_200G;
            am_gap_oval_cnfg    = AM_INTERVAL_200G;
            break;
        case CAPI_MODE_100G:
            am_cycle_oval_cnfg  = AM_CYCLE_100G;
            am_gap_oval_cnfg    = AM_INTERVAL_100G;
            break;
        case CAPI_MODE_50G:
            am_cycle_oval_cnfg  = AM_CYCLE_50GE;
            am_gap_oval_cnfg    = (fec_type == CAPI_FEC_TYPE_PCS) ? AM_INTERVAL_50GC : AM_INTERVAL_50GE;
            break;
        case CAPI_MODE_25G:
            am_cycle_oval_cnfg  = AM_CYCLE_25G;
            am_gap_oval_cnfg    = AM_INTERVAL_25G;
            break;
        default:
            return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }

    bndl = (bndl_cfg_ptr->fec_dec_fwd_en || bndl_cfg_ptr->premux_inst) ? bndl_cfg_ptr->premux_rdctrl_bndl : bndl_cfg_ptr->premux_bndl;
    quad = (bndl_cfg_ptr->fec_dec_fwd_en || bndl_cfg_ptr->premux_inst) ? bndl_cfg_ptr->premux_rdctrl_quad : bndl_cfg_ptr->premux_quad;

    premux_rd_ctrl_cnfg.rd_ctrl_bndl_am_cycle_ovrd_en_cnfg      = on_off_cnfg;
    premux_rd_ctrl_cnfg.rd_ctrl_bndl_am_cycle_ovrd_val_cnfg     = (on_off_cnfg) ? am_cycle_oval_cnfg : 0; 
    premux_rd_ctrl_cnfg.rd_ctrl_bndl_am_interval_ovrd_en_cnfg   = (on_off_cnfg && (bndl == 2)) ? 1 : 0;
    premux_rd_ctrl_cnfg.rd_ctrl_bndl_am_interval_ovrd_val_cnfg  = (on_off_cnfg && (bndl == 2)) ? am_gap_oval_cnfg : 0; 

    INIT_RD_CTRL_LANESEL_CNFG_S(premux_rd_ctrl_lanesel_cnfg);
    premux_rd_ctrl_lanesel_cnfg_mask  = (func_mode==CAPI_MODE_200G) ? 0xF : 
        (func_mode==CAPI_MODE_100G) ? (msbmask(bndl) | msbmask(bndl+1)) : msbmask(bndl);

    /* Always use PREMUX_INST_0 */
    premux_rd_ctrl_lanesel_cnfg.rd_ctrl_rd_en_sel_ovrd_en_cnfg_ln[bndl]     =   on_off_cnfg;
    premux_rd_ctrl_lanesel_cnfg.rd_ctrl_rd_en_sel_ovrd_val_cnfg_ln[bndl]    =   bndl;

    /* Premux config for AFIFO rden select */
    phy_info_ptr->base_addr = (quad) ? PCS_PREMUX_QUAD1_0_REGS : PCS_PREMUX_QUAD0_0_REGS;
    ERR_FUNC(plp_millenio_chal_premux_am_drop_en_set(phy_info_ptr, (premux_bndl_t) bndl, &premux_block_cfg));

    /* AM gap/cycle gen config  */
    phy_info_ptr->base_addr = (quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
    ERR_FUNC(plp_millenio_chal_premux_rd_ctrl_cnfg_set(phy_info_ptr, (rd_ctrl_bndl_t) bndl, &premux_rd_ctrl_cnfg));
    ERR_FUNC(plp_millenio_chal_premux_rd_ctrl_lanesel_cnfg_set(phy_info_ptr, premux_rd_ctrl_lanesel_cnfg_mask, &premux_rd_ctrl_lanesel_cnfg));

    /* AM gen clk muxsel ovrd */
    /* ovrd/oval - ln1 @9/8; ln2 @11/10; ln3 @13/12 */
    if (bndl) {
        wmask = (0xC0) << ((bndl) << 1);
        wdata = (0x80) | (((uint16_t)(bndl_cfg_ptr->premux_rdctrl_ckmux))<<6);
        wdata = (enable) ? ((wdata) << ((bndl) << 1)) : 0;
        hsip_wr_fields(phy_info_ptr, QUAD_SLV01_LITMT_CTL0_REGISTER, wmask, wdata);
    }

    /* AM gen clk en ovrd */
    /* ovrd=1/oval=1 */
    /* ovrd @11; oval - ln0 @12; ln1 @13; ln2 @14; ln3 @15 */
    wmask = 0x800 | (msbmask(bndl+12));
    wdata = wmask;
    hsip_wr_fields(phy_info_ptr, QUAD_SLV01_LITMT_CTL1_REGISTER, wmask, wdata);

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_igr_pcs_pattgen_am_cfg (phy_info_t* phy_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_fec_type_t fec_type, capi_function_mode_t func_mode, capi_enable_t enable)
 * @details     AM gen configurations for PCS pattgen on ingress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_igr_pcs_pattgen_am_cfg (phy_info_t* phy_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_fec_type_t fec_type, capi_function_mode_t func_mode, capi_enable_t enable)
{
    pcsdmux_bndl_buswidth_sel_cnfg_t pcsdmux_bndl_buswidth_sel_cnfg_bndl;
    pcsdmux_bndl_dpen_cnfg_t pcsdmux_bndl_cnfg;
    uint8_t am_cycle_oval_cnfg;
    uint32_t am_gap_oval_cnfg;
    uint8_t bndl, bndl_mask;
    uint8_t on_off_cnfg = (enable == CAPI_ENABLE) ? 1 : 0;

    plp_millenio_util_memset ((void*) &pcsdmux_bndl_cnfg, 0, sizeof(pcsdmux_bndl_dpen_cnfg_t));
    plp_millenio_util_memset ((void*) &pcsdmux_bndl_buswidth_sel_cnfg_bndl, 0, sizeof(pcsdmux_bndl_buswidth_sel_cnfg_t));
    pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_ovrd_cnfg = ((func_mode==CAPI_MODE_100G) || (func_mode==CAPI_MODE_50G)) ? on_off_cnfg : 0;

    INIT_PCSDMUX_BNDL_DPEN_CNFG_S(pcsdmux_bndl_cnfg);
    pcsdmux_bndl_cnfg.bndl_am_drop_en_ovrd_cnfg         = on_off_cnfg;
    pcsdmux_bndl_cnfg.bndl_scram_en_ovrd_cnfg           = (func_mode != CAPI_MODE_200G) ? on_off_cnfg : 0;
    pcsdmux_bndl_cnfg.bndl_aminsrt_en_ovrd_cnfg         = (func_mode != CAPI_MODE_200G) ? on_off_cnfg : 0;
    pcsdmux_bndl_cnfg.bndl_rdengen_en_ovrd_cnfg         = on_off_cnfg;
    pcsdmux_bndl_cnfg.bndl_rdengen_rdsel_ovrd_cnfg      = on_off_cnfg;

    pcsdmux_bndl_cnfg.bndl_am_drop_en_oval_cnfg         = on_off_cnfg;
    pcsdmux_bndl_cnfg.bndl_scram_en_oval_cnfg           = (func_mode != CAPI_MODE_200G) ? on_off_cnfg : 0;
    pcsdmux_bndl_cnfg.bndl_aminsrt_en_oval_cnfg         = (func_mode != CAPI_MODE_200G) ? on_off_cnfg : 0;
    pcsdmux_bndl_cnfg.bndl_rdengen_en_oval_cnfg         = on_off_cnfg;
    pcsdmux_bndl_cnfg.bndl_rdengen_rdsel_oval_cnfg      = bndl_cfg_ptr->pcsdmux_bndl;

    switch(func_mode) {
        case CAPI_MODE_200G:
            am_cycle_oval_cnfg  = AM_CYCLE_200G;
            am_gap_oval_cnfg    = AM_INTERVAL_200G; 
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x3;
            break;
        case CAPI_MODE_100G:
            am_cycle_oval_cnfg  = AM_CYCLE_100G;
            am_gap_oval_cnfg    = AM_INTERVAL_100G; 
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x2;
            break;
        case CAPI_MODE_50G:
            am_cycle_oval_cnfg  = AM_CYCLE_50GE;
            am_gap_oval_cnfg    = (fec_type == CAPI_FEC_TYPE_PCS) ? AM_INTERVAL_50GC : AM_INTERVAL_50GE; 
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x1;
            break;
        case CAPI_MODE_25G:
            am_cycle_oval_cnfg  = AM_CYCLE_25G;
            am_gap_oval_cnfg    = AM_INTERVAL_25G;
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x0;
            break;
        default:
            return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }
    pcsdmux_bndl_cnfg.bndl_rdengen_am_cycle_ovrd_cnfg   = on_off_cnfg;
    pcsdmux_bndl_cnfg.bndl_rdengen_am_cycle_oval_cnfg   = (on_off_cnfg) ? am_cycle_oval_cnfg : 0; 
    pcsdmux_bndl_cnfg.bndl_rdengen_am_gap_ovrd_cnfg     = (on_off_cnfg && (bndl_cfg_ptr->pcsdmux_bndl == 2)) ? 1 : 0;
    pcsdmux_bndl_cnfg.bndl_rdengen_am_gap_oval_cnfg     = (on_off_cnfg && (bndl_cfg_ptr->pcsdmux_bndl == 2)) ? am_gap_oval_cnfg : 0; 


    bndl_mask = msbmask(bndl_cfg_ptr->pcsdmux_bndl);
    bndl_mask |= (func_mode == CAPI_MODE_200G) ? 0xF : (func_mode == CAPI_MODE_100G) ? msbmask(bndl_cfg_ptr->pcsdmux_bndl+1) : 0;
    phy_info_ptr->base_addr = bndl_cfg_ptr->pcsdmux_quad ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
    for (bndl=0; bndl<4; bndl++) {
        if (msbmask(bndl) & bndl_mask) {
            ERR_FUNC(plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, (pcsdmux_bndl_t) bndl, &pcsdmux_bndl_buswidth_sel_cnfg_bndl));
        }
    }
    ERR_FUNC(plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_set (phy_info_ptr, (pcsdmux_bndl_t) bndl_cfg_ptr->pcsdmux_bndl, &pcsdmux_bndl_cnfg));

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_egr_pcs_pattchk_cfg (capi_phy_info_t* phy_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_function_mode_t func_mode, uint8_t enable)
 * @details     Clk/Data ovrd configurations for PCS pattchk on egress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_egr_pcs_pattchk_cfg (capi_phy_info_t* phy_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_function_mode_t func_mode, uint8_t enable)
{
    uint8_t bndl, bndl_mask = 0;
    uint16_t wdata, wmask, rdata;
    premux_block_en_cnfg_t  premux_block_en_cnfg;
    postmux_block_en_cnfg_t postmux_block_en_cnfg;
    postmux_pattgen_cnfg_t  postmux_pattgen_cnfg;

    phy_info_t phy_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    bndl_mask = msbmask(bndl_cfg_ptr->premux_bndl);
    bndl_mask |= (func_mode==CAPI_MODE_200G) ? 0xF : ((func_mode==CAPI_MODE_100G) ? msbmask(bndl_cfg_ptr->premux_bndl+1) : 0);

    if (bndl_cfg_ptr->fec_dec_fwd_en) {   /* additional programming for fec_term_regen modes */
        phy_info.base_addr = (bndl_cfg_ptr->premux_quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

        /* Host Clk66 programming  */
        ERR_FUNC(plp_millenio_chal_clkovrd_clrcv_clk66_enable ((&phy_info), bndl_mask, enable));

        /* PREMUX_0 Clk66 programming */
        ERR_FUNC(plp_millenio_chal_clkovrd_premux_clk66_enable ((&phy_info), bndl_cfg_ptr->premux_inst, bndl_mask, enable));

        /* PREMUX bundle proc - bndl_en (only for 200G) */
        if (func_mode == CAPI_MODE_200G) {
            phy_info.base_addr = (bndl_cfg_ptr->premux_quad) ? 
                ( bndl_cfg_ptr->premux_inst ? PCS_PREMUX_QUAD1_1_REGS : PCS_PREMUX_QUAD1_0_REGS ) :
                ( bndl_cfg_ptr->premux_inst ? PCS_PREMUX_QUAD0_1_REGS : PCS_PREMUX_QUAD0_0_REGS ) ;
            plp_millenio_util_memset (&premux_block_en_cnfg, 0, sizeof(premux_block_en_cnfg_t));
            premux_block_en_cnfg.bndl_en_ovrd_en_cnfg     =   enable;
            premux_block_en_cnfg.bndl_en_ovrd_val_cnfg    =   enable;
            for (bndl=0; bndl<4; bndl++) {
                ERR_FUNC(plp_millenio_chal_premux_bndl_en_set((&phy_info), (premux_bndl_t) bndl, &premux_block_en_cnfg));
            }
        }

        /* FEC_DEC dec_fwd disable */
        phy_info.base_addr = (bndl_cfg_ptr->premux_quad) ? FEC_DEC_TOP_QUAD1_HOST_REGS : FEC_DEC_TOP_QUAD0_HOST_REGS;
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_((&phy_info), FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG));
        rdata = (rdata & 0xF000) >> 4;   /* DEC_FWD status 15..12 */
        wmask = 0xF00;  /* OVR_DEC_FEC oval 11..8 */
        wdata = (bndl_mask << 8);
        wdata = (enable) ? (rdata & ~(wdata)) : (rdata | wdata);  /* writing ~enable for bndl */
        hsip_wr_fields((&phy_info), FEC_DEC_TOP_FECDEC_CFG_REG, wmask, wdata);   /* oval */

    } else if (func_mode != CAPI_MODE_200G) {    /* NOT fec_term_regen mode */
        /* POSTMUX bundle proc - scram (when PATTGEN is not enabled; enable/disable postmux scram with PATTCHK) */
        /* In case of fec_term_regen mode; the checker would not be part of the data-path */
        plp_millenio_util_memset ((void*)&postmux_pattgen_cnfg, 0, sizeof(postmux_pattgen_cnfg_t));
        phy_info.base_addr = (bndl_cfg_ptr->postmux_quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
        ERR_FUNC(plp_millenio_chal_postmux_pattgen_static_cnfg_get((&phy_info), (postmux_bndl_t) bndl_cfg_ptr->postmux_bndl, &postmux_pattgen_cnfg));
        if (!postmux_pattgen_cnfg.patt_gen_en_cnfg)  {  /* PATTGEN is not active */
            ERR_FUNC(plp_millenio_postmux_block_en_cnfg_get(&phy_info, (postmux_bndl_t) bndl_cfg_ptr->postmux_bndl, &postmux_block_en_cnfg));
            postmux_block_en_cnfg.bndl_scrm_en_ovrd_en_cnfg     =   enable;
            postmux_block_en_cnfg.bndl_scrm_en_ovrd_val_cnfg    =   enable;
            ERR_FUNC(plp_millenio_chal_postmux_block_en_cnfg_set((&phy_info), (postmux_bndl_t) bndl_cfg_ptr->postmux_bndl, &postmux_block_en_cnfg));
        }
    }

    /* PREMUX bundle proc - descram  */
    phy_info.base_addr = (bndl_cfg_ptr->premux_quad) ? 
        ( bndl_cfg_ptr->premux_inst ? PCS_PREMUX_QUAD1_1_REGS : PCS_PREMUX_QUAD1_0_REGS ) :
        ( bndl_cfg_ptr->premux_inst ? PCS_PREMUX_QUAD0_1_REGS : PCS_PREMUX_QUAD0_0_REGS ) ;
    if (func_mode != CAPI_MODE_200G) {
        plp_millenio_util_memset (&premux_block_en_cnfg, 0, sizeof(premux_block_en_cnfg_t));
        premux_block_en_cnfg.bndl_dscr_en_ovrd_en_cnfg     =   enable;
        premux_block_en_cnfg.bndl_dscr_en_ovrd_val_cnfg    =   enable;
        ERR_FUNC(plp_millenio_chal_premux_dscr_en_set((&phy_info), (premux_bndl_t) bndl_cfg_ptr->premux_bndl, &premux_block_en_cnfg));
    }

    /* PREMUX pattern checker enable */
    for (bndl=0; bndl<4; bndl++) {
        if (bndl_mask & msbmask(bndl)) {
            ERR_FUNC(plp_millenio_chal_premux_pattchk_en_cnfg_set((&phy_info), (premux_bndl_t) bndl, enable));
        }
    }

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_igr_pcs_pattchk_cfg (capi_phy_info_t* phy_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_function_mode_t func_mode, uint8_t enable)
 * @details     Clk/Data ovrd configurations for PCS pattchk on ingress path
 * @property    
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_igr_pcs_pattchk_cfg (capi_phy_info_t* phy_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_function_mode_t func_mode, uint8_t enable)
{
    uint8_t bndl, bndl_mask;
    uint16_t wdata, wmask, rdata;
    uint8_t patt_gen_en_stat = 0;
    pcsdmux_bndl_dpen_cnfg_t pcsdmux_bndl_dpen_cnfg;
    pcsdmux_muxmerge_datasel_ovrd_cfg_t muxmerge_datasel_cfg;
    pcsdmux_bndl_buswidth_sel_cnfg_t pcsdmux_bndl_buswidth_sel_cnfg_bndl;
    phy_info_t phy_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));
    plp_millenio_util_memset(&pcsdmux_bndl_dpen_cnfg, 0, sizeof(pcsdmux_bndl_dpen_cnfg_t));
    plp_millenio_util_memset(&muxmerge_datasel_cfg, 0, sizeof(pcsdmux_muxmerge_datasel_ovrd_cfg_t));
    plp_millenio_util_memset(&pcsdmux_bndl_buswidth_sel_cnfg_bndl, 0, sizeof(pcsdmux_bndl_buswidth_sel_cnfg_t));

    bndl_mask = msbmask(bndl_cfg_ptr->pcsdmux_bndl);
    bndl_mask |= (func_mode==CAPI_MODE_200G) ? 0xF : ((func_mode==CAPI_MODE_100G) ? msbmask(bndl_cfg_ptr->pcsdmux_bndl+1) : 0);
    phy_info.base_addr = (bndl_cfg_ptr->pcsdmux_quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

    if (bndl_cfg_ptr->fec_dec_fwd_en) {   /* additional programming for fec_term_regen modes */
        /* Line Clk66 programming  */
        ERR_FUNC(plp_millenio_chal_clkovrd_lircv_clk66_enable (&phy_info, bndl_mask, enable));

        /* PCSDMUX MuxMerge Data-Mux Select Ovrd */
        plp_millenio_util_memset ((void*)&muxmerge_datasel_cfg, 0, sizeof(pcsdmux_muxmerge_datasel_ovrd_cfg_t));
        ERR_FUNC(plp_millenio_chal_pcsdmux_muxmerge_datasel_ovrd_cfg_get(&phy_info, &muxmerge_datasel_cfg));
        for (bndl=1; bndl<4; bndl++) {
            if (msbmask(bndl) & bndl_mask) {
                switch (bndl) {
                    case 1: /* bus23 */
                        muxmerge_datasel_cfg.bus23_sel_ovrd = 0x1;
                        muxmerge_datasel_cfg.bus23_sel_oval = 0x1;  /* selecting L23 data of same quad */
                        break;
                    case 2: /* bus45 */
                        muxmerge_datasel_cfg.bus45_sel_ovrd = 0x1;
                        muxmerge_datasel_cfg.bus45_sel_oval = 0x1;  /* selecting L45 data of same quad */
                        break;
                    case 3: /* bus67 */
                        muxmerge_datasel_cfg.bus67_sel_ovrd = 0x1;
                        muxmerge_datasel_cfg.bus67_sel_oval = 0x1;  /* selecting L67 data of same quad */
                        break;
                }
            }
        }
        ERR_FUNC(plp_millenio_chal_pcsdmux_muxmerge_datasel_ovrd_cfg_set(&phy_info, &muxmerge_datasel_cfg));

        /* FEC_DEC dec_fwd disable */
        phy_info.base_addr = (bndl_cfg_ptr->pcsdmux_quad) ? FEC_DEC_TOP_QUAD1_LINE_REGS : FEC_DEC_TOP_QUAD0_LINE_REGS;
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_((&phy_info), FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG));
        rdata = (rdata & 0xF000) >> 4;   /* DEC_FWD status 15..12 */
        wmask = 0xF00;  /* OVR_DEC_FEC oval 11..8 */
        wdata = (bndl_mask << 8);
        wdata = (enable) ? (rdata & ~(wdata)) : (rdata | wdata);  /* writing ~enable for bndl */
        hsip_wr_fields((&phy_info), FEC_DEC_TOP_FECDEC_CFG_REG, wmask, wdata);   /* oval */

    } else if (func_mode != CAPI_MODE_200G) {    /* NOT fec_term_regen mode */
        /* PCSDMUX bundle proc - scram (when PATTGEN is not enabled; enable/disable pcsdmux scram with PATTCHK) */
        /* In case of fec_term_regen mode; the checker would not be part of the data-path */
        ERR_FUNC(plp_millenio_chal_pcsdmux_pattgen_en_cnfg_get(&phy_info, (pcsdmux_bndl_t) bndl_cfg_ptr->pcsdmux_bndl, &patt_gen_en_stat));
        if (!patt_gen_en_stat) {    /* PATTGEN is not active */
            ERR_FUNC(plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_get(&phy_info, (pcsdmux_bndl_t) bndl_cfg_ptr->pcsdmux_bndl, &pcsdmux_bndl_dpen_cnfg));
            pcsdmux_bndl_dpen_cnfg.bndl_scram_en_ovrd_cnfg     = enable;
            pcsdmux_bndl_dpen_cnfg.bndl_scram_en_oval_cnfg     = enable;
            ERR_FUNC(plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_set(&phy_info, (pcsdmux_bndl_t) bndl_cfg_ptr->pcsdmux_bndl, &pcsdmux_bndl_dpen_cnfg));
        }
    }

    phy_info.base_addr = (bndl_cfg_ptr->pcsdmux_quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

    /* PCSDMUX bundle bus_width ovrd */
    pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_ovrd_cnfg = enable;
    pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = (!enable) ? 0 : (func_mode == CAPI_MODE_200G) ? 0x3 : (func_mode == CAPI_MODE_100G) ? 0x2 : (func_mode == CAPI_MODE_50G) ? 0x1 : 0;
    for (bndl=0; bndl<4; bndl++) {
        if (msbmask(bndl) & bndl_mask) {
            ERR_FUNC(plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(&phy_info, (pcsdmux_bndl_t) bndl, &pcsdmux_bndl_buswidth_sel_cnfg_bndl));
        }
    }

    /* PCSDMUX bundle proc - descram */
    if (func_mode != CAPI_MODE_200G) {
        ERR_FUNC(plp_millenio_chal_pcsdmux_bndl_descram_en_cnfg_set(&phy_info, (pcsdmux_bndl_t) bndl_cfg_ptr->pcsdmux_bndl, enable));
    }

    /* PCSDMUX pattern checker enable */
    for (bndl=0; bndl<4; bndl++) {
        if (bndl_mask & msbmask(bndl)) {
            ERR_FUNC(plp_millenio_chal_pcsdmux_pattchk_en_cnfg_set(&phy_info, (pcsdmux_bndl_t) bndl, enable));
        }
    }

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_egr_pcs_pattgen_clkdata_cfg (capi_phy_info_t* phy_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_function_mode_t func_mode, uint8_t enable)
 * @details     Clk/Data ovrd configurations for PCS pattgen on egress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_egr_pcs_pattgen_clkdata_cfg (capi_phy_info_t* phy_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_function_mode_t func_mode, uint8_t enable)
{
    uint8_t bndl_num, quad, bndl_mask;
    uint8_t rdctrl_bndl_mask, postmux_bndl_mask, premux_bndl_mask;
    uint16_t wmask, wdata, rdata;
    uint8_t bndl;
    postmux_block_en_cnfg_t postmux_cfg;
    premux_afifo_bndl_cfg_t premux_afifo_cfg;
    phy_info_t phy_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    rdctrl_bndl_mask = msbmask(bndl_cfg_ptr->premux_rdctrl_bndl);
    rdctrl_bndl_mask |= (func_mode==CAPI_MODE_200G) ? 0xF : ((func_mode==CAPI_MODE_100G) ? msbmask(bndl_cfg_ptr->premux_rdctrl_bndl+1) : 0);
    premux_bndl_mask = msbmask(bndl_cfg_ptr->premux_bndl);
    premux_bndl_mask |= (func_mode==CAPI_MODE_200G) ? 0xF : ((func_mode==CAPI_MODE_100G) ? msbmask(bndl_cfg_ptr->premux_bndl+1) : 0);
    postmux_bndl_mask = msbmask(bndl_cfg_ptr->postmux_bndl);
    postmux_bndl_mask |= (func_mode==CAPI_MODE_200G) ? 0xF : ((func_mode==CAPI_MODE_100G) ? msbmask(bndl_cfg_ptr->postmux_bndl+1) : 0);

    bndl_num  = (bndl_cfg_ptr->fec_dec_fwd_en || bndl_cfg_ptr->premux_inst) ? bndl_cfg_ptr->premux_rdctrl_bndl : bndl_cfg_ptr->premux_bndl;
    quad      = (bndl_cfg_ptr->fec_dec_fwd_en || bndl_cfg_ptr->premux_inst) ? bndl_cfg_ptr->premux_rdctrl_quad : bndl_cfg_ptr->premux_quad;
    bndl_mask = (bndl_cfg_ptr->fec_dec_fwd_en || bndl_cfg_ptr->premux_inst) ? rdctrl_bndl_mask : premux_bndl_mask;

    if (bndl_cfg_ptr->fec_dec_fwd_en || bndl_cfg_ptr->premux_inst) {   /* additional programming for fec_term_regen modes or plp_millenio_ports where other_quad rdctrl being used */
        phy_info.base_addr = (quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

        /* Host Clk66 programming  */
        /* For propagating AM_DROP_EN via sync_cell  */
        ERR_FUNC(plp_millenio_chal_clkovrd_clrcv_clk66_enable (&phy_info, bndl_mask, enable));

        /* Line Clk66 programming  */
        ERR_FUNC(plp_millenio_chal_clkovrd_litmt_clk66_enable (&phy_info, postmux_bndl_mask, enable));

        /* Mux Switch Clk66 programming */
        ERR_FUNC(plp_millenio_chal_clkovrd_muxswitch_clk66_muxsel (&phy_info, bndl_mask, func_mode, enable));

        /* PREMUX_0 Clk66 programming */
        ERR_FUNC(plp_millenio_chal_clkovrd_premux_clk66_enable (&phy_info, 0, bndl_mask, enable));

        /* Data-Mux @ MUX-SWITCH for PREMUX_0 to POSTMUX within same QUAD */
        if ((bndl_num == 2) || (func_mode==CAPI_MODE_200G)) {   /* Only for Bundle-2 or 200g */
            wmask = 0x11;   /* ovrd/oval @0/4 */
            wdata = (enable) ? 0x11 : 0;   /* ovrd=oval=enable */
            hsip_wr_fields((&phy_info), QUAD_SLV01_DATA_SEL_CNFG_REGISTER_MUX_SWITCH_EGR_0, wmask, wdata);
        }

        /* Postmux Qsel data-mux selection for Retimer mode */
        /* ovrd/oval - ln0 @0/4; ln1 @1/5; ln2 @2/6; ln3 @3/7 */
        wmask = wdata = 0;
        for (bndl=0; bndl<4; bndl++) {
            if (msbmask(bndl) & bndl_mask) {
                wmask |= (0x11) << (bndl);
                wdata |= (0x1) << (bndl);
            }
        }
        wdata = (enable) ? wdata : 0;
        hsip_wr_fields((&phy_info), QUAD_SLV01_EGR_QMUX_CNFG_REGISTER_PCS_MISC_EGR, wmask, wdata);
    }

    /* PREMUX afifo programming - always use PREMUX_0 instance */
    /* bndl_wr_mux - ovrd/oval @0/2..1 for every 2x66b data-bus */
    /*      ln0 - ovrd=0 */
    /*      ln1 - ovrd=1; oval=3 @ln1; oval=2/0 @ln0 for 100g/200g */
    /*      ln2 - ovrd=1; oval=0 @ln0 for 200g; oval=3 @ln2  */
    /*      ln3 - ovrd=1; oval=3 @ln3; oval=0 @ln0 for 200g; oval=2 @ln2 for 100g */
    /* bndl_ctrl_en - ovrd/oval @ 4/5 only for traffic bundle */
    phy_info.base_addr = (quad) ? PCS_PREMUX_QUAD1_0_REGS : PCS_PREMUX_QUAD0_0_REGS;
    for (bndl=0; bndl<4; bndl++) {
        plp_millenio_util_memset((void*)&premux_afifo_cfg, 0, sizeof(premux_afifo_bndl_cfg_t));
        if (msbmask(bndl) & bndl_mask) {
            if (bndl == bndl_num) {
                premux_afifo_cfg.bndl_ctrl_en_ovrd = enable;
                premux_afifo_cfg.bndl_ctrl_en_oval = enable;
            }
            if (bndl) { /* ln0 - ovrd=0 */
                premux_afifo_cfg.bndl_wdmux_ovrd = enable;
                premux_afifo_cfg.bndl_wdmux_oval = 0;
                if (func_mode != CAPI_MODE_200G)
                    premux_afifo_cfg.bndl_wdmux_oval = ((bndl%2) && (func_mode==CAPI_MODE_100G)) ? 0x2 : 0x3; /* shifted by 1 for bits 2..1 */
            }
            ERR_FUNC(plp_millenio_chal_premux_afifo_block_cnfg_set((&phy_info), (premux_bndl_t) bndl, &premux_afifo_cfg));
        }
    }

    /* POSTMUX bundle proc - scram / am_insrt */
    phy_info.base_addr = (bndl_cfg_ptr->postmux_quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
    if (func_mode != CAPI_MODE_200G) {
        plp_millenio_util_memset((void*)&postmux_cfg, 0, sizeof(postmux_block_en_cnfg_t));
        postmux_cfg.bndl_scrm_en_ovrd_val_cnfg   = enable;
        postmux_cfg.bndl_scrm_en_ovrd_en_cnfg    = enable;
        postmux_cfg.bndl_am_ins_en_ovrd_val_cnfg = enable;
        postmux_cfg.bndl_am_ins_en_ovrd_en_cnfg  = enable;
        ERR_FUNC(plp_millenio_chal_postmux_block_en_cnfg_set((&phy_info), (postmux_bndl_t) bndl_cfg_ptr->postmux_bndl, &postmux_cfg));
    }

    /* POSTMUX pattgen enable */
    for (bndl=0; bndl<4; bndl++) {
        if (postmux_bndl_mask & msbmask(bndl)) {
            ERR_FUNC(plp_millenio_chal_postmux_pattgen_en_cnfg_set(&phy_info, (postmux_bndl_t) bndl, enable));
        }
    }

    /* FEC_ENC dec_fwd */
    if (bndl_cfg_ptr->fec_dec_fwd_en) {
        phy_info.base_addr = (bndl_cfg_ptr->postmux_quad) ? FEC_ENC_TOP_QUAD1_LINE_REGS : FEC_ENC_TOP_QUAD0_LINE_REGS;
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_((&phy_info), FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_STAT));
        rdata = (rdata & 0xF00);   /* DEC_FWD status 11..8 */
        wmask = 0xF00;  /* OVR_DEC_FEC oval 11..8 */
        wdata = (bndl_mask << 8);
        wdata = (enable) ? (rdata & ~(wdata)) : (rdata | wdata);  /* writing ~enable for bndl */
        hsip_wr_fields((&phy_info), FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_MODE, wmask, wdata);   /* oval */
    }

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_igr_pcs_pattgen_clkdata_cfg (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_function_mode_t func_mode, uint8_t enable)
 * @details     Clk/Data ovrd configurations for PCS pattgen on ingress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_igr_pcs_pattgen_clkdata_cfg (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_function_mode_t func_mode, uint8_t enable)
{
    uint8_t bndl, bndl_num, quad, bndl_mask;
    uint16_t wmask, wdata, rdata;
    pcsdmux_afifo_bndl_cfg_t pcsdmux_afifo_cfg;
    phy_info_t phy_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    if (bndl_cfg_ptr->fec_dec_fwd_en) {   /* additional programming for fec_term_regen modes */
        bndl_num = bndl_cfg_ptr->pcsdmux_bndl;
        quad = bndl_cfg_ptr->pcsdmux_quad;
        bndl_mask = msbmask(bndl_num);
        bndl_mask |= (func_mode==CAPI_MODE_200G) ? 0xF : ((func_mode==CAPI_MODE_100G) ? msbmask(bndl_num+1) : 0);
        phy_info.base_addr = (quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

        /* Line Clk66 programming  */
        /* For propagating AM_DROP_EN via sync_cell  */
        ERR_FUNC(plp_millenio_chal_clkovrd_lircv_clk66_enable (&phy_info, bndl_mask, enable));

        /* Host Clk66 programming  */
        ERR_FUNC(plp_millenio_chal_clkovrd_cltmt_clk66_enable (&phy_info, bndl_mask, enable));

        /* PCSDMUX afifo programming */
        /* bndl_ctrl_en - ovrd/oval only for traffic bundle */
        /* ln0 @8/0; ln1 @9/1; ln2 @10/2; ln3 @11/3 */
        /* wdmux_sel - ovrd/oval for ln1/ln3 only in case of 100g/200g traffic bundle */
        /* ln1 @13/5 - 1 for 100g/200g; 0 for 50g */
        /* ln3 @15/7 - 1 for 100g/200g; 0 for 50g */
        plp_millenio_util_memset((void*)&pcsdmux_afifo_cfg, 0, sizeof(pcsdmux_afifo_bndl_cfg_t));
        pcsdmux_afifo_cfg.bndl_ctrl_en_ovrd = enable;
        pcsdmux_afifo_cfg.bndl_ctrl_en_oval = enable;
        ERR_FUNC(plp_millenio_chal_pcsdmux_afifo_bndl_cnfg_set((&phy_info), (pcsdmux_bndl_t) bndl_num, &pcsdmux_afifo_cfg)); 
        for (bndl=1; bndl<4; bndl=bndl+2) {
            plp_millenio_util_memset((void*)&pcsdmux_afifo_cfg, 0, sizeof(pcsdmux_afifo_bndl_cfg_t));
            if (msbmask(bndl) & bndl_mask) {
                pcsdmux_afifo_cfg.bndl_wdmux_ovrd = enable;
                if (bndl==bndl_num) /* only for 50g */
                    pcsdmux_afifo_cfg.bndl_wdmux_ovrd = 0;
                else    /* for 50g/100g/200g */
                    pcsdmux_afifo_cfg.bndl_wdmux_ovrd = ((func_mode==CAPI_MODE_200G) || (func_mode==CAPI_MODE_100G)) ? enable : 0;
                ERR_FUNC(plp_millenio_chal_pcsdmux_afifo_bndl_cnfg_set((&phy_info), (pcsdmux_bndl_t) bndl_num, &pcsdmux_afifo_cfg)); 
            }
        }

        /* Data Mux for IGR_PCSFEC_QMUX */
        /* For fec_quad=1 using H4..H7 lanes */
        /* pcsfec_qmux_sel: ovrd=oval=enable
         * ovrd/oval - ln0 @0/4; ln1 @1/5; ln2 @2/6; ln3 @3/7 */
        if (quad && (config_info_ptr->host_lane.lane_mask & 0xF0)) {
            phy_info.base_addr = OCTAL_TOP_REGS;
            wmask = (config_info_ptr->host_lane.lane_mask & 0xF0);
            wmask |= (wmask >> 4);
            wdata = (enable) ? wmask : 0;
            hsip_wr_fields((&phy_info), MISC_OCTAL_CORE_QSLICE_TOP_MUX_CFG_REG, wmask, wdata);
        }

        /* PCSDMUX pattgen enable */
        phy_info.base_addr = (bndl_cfg_ptr->pcsdmux_quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
        for (bndl=0; bndl<4; bndl++) {
            if (bndl_mask & msbmask(bndl)) {
                ERR_FUNC(plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set(&phy_info, (pcsdmux_bndl_t) bndl, enable));
            }
        }

        /* FEC_ENC dec_fwd */
        phy_info.base_addr = (quad) ? FEC_ENC_TOP_QUAD1_HOST_REGS : FEC_ENC_TOP_QUAD0_HOST_REGS;
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_((&phy_info), FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_STAT));
        rdata = (rdata & 0xF00);   /* DEC_FWD status 11..8 */
        wmask = 0xF00;  /* OVR_DEC_FEC oval 11..8 */
        wdata = (bndl_mask << 8);
        wdata = (enable) ? (rdata & ~(wdata)) : (rdata | wdata);  /* writing ~enable for bndl */
        hsip_wr_fields((&phy_info), FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_MODE, wmask, wdata);   /* oval */
    }

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_egr_pcs_pattgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
 * @details     Reset Sequence for PCS pattgen on egress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_egr_pcs_pattgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
{
    uint16_t wdata, rdata;
    uint8_t reset;
    uint16_t hmask, lmask;
    phy_info_t phy_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    hmask = config_info_ptr->host_lane.lane_mask;
    lmask = config_info_ptr->line_lane.lane_mask;

    reset = (bndl_cfg_ptr->fec_dec_fwd_en || bndl_cfg_ptr->premux_inst) ? 1 : 0; /* additional programming for fec_term_regen modes or plp_millenio_ports where other_quad rdctrl being used */

    phy_info.base_addr = OCTAL_TOP_REGS;

    /* EGR_LITMT_DRSTB_LN */
    ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_CTRL_REGISTER, EGR_LITMT_DRSTB_LN));
    wdata = lmask;
    wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
    hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_CTRL_REGISTER, EGR_LITMT_DRSTB_LN, wdata); 

    /* EGR_FEC_ENC_DRSTB_LN */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
            (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
            (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER, EGR_FEC_ENC_DRSTB_LN));
        wdata = lmask;
        wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER, EGR_FEC_ENC_DRSTB_LN, wdata); 
    }

    /* EGR_PCS_TRMT_DRSTB_LN */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_PCS) || 
            (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_FC_FEC)) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER, EGR_PCS_TRMT_DRSTB_LN));
        wdata = lmask;
        wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER, EGR_PCS_TRMT_DRSTB_LN, wdata); 
    }

    /* EGR_POSTMUX_DRSTB_LN */
    ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_POSTMUX_DRSTB_LN));
    wdata = lmask;
    wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
    hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_POSTMUX_DRSTB_LN, wdata); 

    /* EGR_PRE_MUX_DRSTB_LN */
    if (hmask & 0xFF) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_PRE_MUX_DRSTB_LN));
        wdata = hmask;
        wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_PRE_MUX_DRSTB_LN, wdata); 
    } else {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER, EGR_PRE_MUX_DRSTB_LN815));
        wdata = (hmask >> 8);
        wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER, EGR_PRE_MUX_DRSTB_LN815, wdata); 
    }

    /* EGR_LITMT_DRSTB_LN */
    ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_CTRL_REGISTER, EGR_LITMT_DRSTB_LN));
    wdata = lmask;
    wdata = (rdata | wdata) & 0xFF; /* reset release */
    hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_CTRL_REGISTER, EGR_LITMT_DRSTB_LN, wdata); 

    /* EGR_FEC_ENC_DRSTB_LN */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
            (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
            (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER, EGR_FEC_ENC_DRSTB_LN));
        wdata = lmask;
        wdata = (rdata | wdata) & 0xFF; /* reset release */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER, EGR_FEC_ENC_DRSTB_LN, wdata); 
    }

    /* EGR_PCS_TRMT_DRSTB_LN */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_PCS) || 
            (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_FC_FEC)) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER, EGR_PCS_TRMT_DRSTB_LN));
        wdata = lmask;
        wdata = (rdata | wdata) & 0xFF; /* reset release */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER, EGR_PCS_TRMT_DRSTB_LN, wdata); 
    }

    if (enable || (!reset)) {
        /* EGR_POSTMUX_DRSTB_LN */
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_POSTMUX_DRSTB_LN));
        wdata = lmask;
        wdata = (rdata | wdata) & 0xFF; /* reset release */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_POSTMUX_DRSTB_LN, wdata); 

        /* EGR_PRE_MUX_DRSTB_LN */
        if (hmask & 0xFF) {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_PRE_MUX_DRSTB_LN));
            wdata = hmask;
            wdata = (rdata | wdata) & 0xFF; /* reset relase */
            hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_PRE_MUX_DRSTB_LN, wdata); 
        } else {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER, EGR_PRE_MUX_DRSTB_LN815));
            wdata = (hmask >> 8);
            wdata = (rdata | wdata) & 0xFF; /* reset relase */
            hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER, EGR_PRE_MUX_DRSTB_LN815, wdata); 
        }
    }

    /* FEC_ENC dec_fwd take the ogpox out of reset */
    /*if (bndl_cfg_ptr->fec_dec_fwd_en){ */
      plp_millenio_capi_rst_egr_fec_enc_ogbox_drstb_ln_cfg_set(&phy_info, (uint8_t) config_info_ptr->line_lane.lane_mask, (enable)? RSTB_DEASSERT:RSTB_ASSERT );
    /*} */

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_egr_set_forced_los (capi_phy_info_t* phy_info_ptr, uint16_t lane_mask, capi_enable_t enable)
 * @details     Set function for Forced LOS on egress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   lane_mask: host-side lane mask (physical).
 * @param[in]   enable: enable (1) or disable (0) forced LOS
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_egr_set_forced_los (capi_phy_info_t* phy_info_ptr, uint16_t lane_mask, capi_enable_t enable)
{
    uint16_t wdata, wmask;
    uint32_t reg_addr;
    uint8_t lane=0;

    /*    Correct implementation should be inside of FW where FSM could handle */
    /*    the state transition and restart FEC_PMON if required. */
    /*    TEMP solution is to move FSM state to WAIT_FOR_CDR_LOCK to avoid race */
    /*    condition b/w FW and cAPI to reset FEC_DEC am_lock state machine */
    wmask = wdata = 0;
    for (lane=0; lane<16; lane++) {
        if (msbmask(lane) & lane_mask) {
            if (lane<8) { /* physical lanes 0..7 */
                wmask = msbmask(lane);
                reg_addr = OCTAL_BH_TX_RX_SQUELCH_CTRL_LANE0_7;
            } else {      /* physical lanes 8..15 */
                wmask = (msbmask(lane)>>8);
                reg_addr = OCTAL_BH_TX_RX_SQUELCH_CTRL_LANE8_15;
            }
            break;
        }
    }
    if (wmask) {
        wdata = (enable == CAPI_ENABLE) ? wmask : 0;
        phy_info_ptr->base_addr = OCTAL_TOP_REGS;
        hsip_wr_fields(phy_info_ptr, reg_addr, wmask, wdata);
    }

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_egr_pcs_pattchk_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
 * @details     Reset Sequence for PCS pattchk on egress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_egr_pcs_pattchk_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
{
    uint16_t wdata, rdata;
    uint16_t hmask;

    hmask = config_info_ptr->host_lane.lane_mask;
    phy_info_ptr->base_addr = OCTAL_TOP_REGS;

    if (bndl_cfg_ptr->fec_dec_fwd_en) {
        if (!enable) { /* assert the reset when disabling for dec_fwd_en modes only*/
            /* EGR_PRE_MUX_DRSTB_LN */
            if (hmask & 0xFF) {
                ERR_HSIP(rdata = (uint16_t) hsip_rd_field_(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_PRE_MUX_DRSTB_LN));
                wdata = hmask;
                wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
                hsip_wr_field_(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_PRE_MUX_DRSTB_LN, wdata); 
            } else {
                ERR_HSIP(rdata = (uint16_t) hsip_rd_field_(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER, EGR_PRE_MUX_DRSTB_LN815));
                wdata = (hmask >> 8);
                wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
                hsip_wr_field_(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER, EGR_PRE_MUX_DRSTB_LN815, wdata); 
            }
        } else { /* de-assert the reset when enabling during dec_fwd_en modes */

            /* EGR_PRE_MUX_DRSTB_LN */
            /* if (enable || (!bndl_cfg_ptr->fec_dec_fwd_en)) */

            if (hmask & 0xFF) {
                ERR_HSIP(rdata = (uint16_t) hsip_rd_field_(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_PRE_MUX_DRSTB_LN));
                wdata = hmask;
                wdata = (rdata | wdata) & 0xFF; /* reset relase */
                hsip_wr_field_(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_PRE_MUX_DRSTB_LN, wdata); 
            } else {
                ERR_HSIP(rdata = (uint16_t) hsip_rd_field_(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER, EGR_PRE_MUX_DRSTB_LN815));
                wdata = (hmask >> 8);
                wdata = (rdata | wdata) & 0xFF; /* reset relase */
                hsip_wr_field_(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER, EGR_PRE_MUX_DRSTB_LN815, wdata); 
            }
        }
    }

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_igr_pcs_pattgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
 * @details     Reset Sequence for PCS pattgen on ingress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_igr_pcs_pattgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
{
    uint16_t wdata, rdata, hmask, lmask;
    uint8_t reset;
    phy_info_t phy_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    hmask = config_info_ptr->host_lane.lane_mask;
    lmask = config_info_ptr->line_lane.lane_mask;

    reset = (bndl_cfg_ptr->fec_dec_fwd_en) ? 1 : 0; /* additional programming for fec_term_regen modes */


    /* IGR_CLTMT_DRSTB_LN */
    phy_info.base_addr = OCTAL_TOP_REGS;
    if (hmask & 0xFF) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL_REGISTER, IGR_CLTMT_DRSTB_LN));
        wdata = hmask;
        wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL_REGISTER, IGR_CLTMT_DRSTB_LN, wdata); 
    } else {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER, IGR_CLTMT_DRSTB_LN815));
        wdata = (hmask >> 8);
        wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER, IGR_CLTMT_DRSTB_LN815, wdata); 
    }

    /* IGR_FEC_ENC_DRSTB_LN */
    if (hmask & 0xFF) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER, IGR_FEC_ENC_DRSTB_LN));
        wdata = hmask;
        wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER, IGR_FEC_ENC_DRSTB_LN, wdata); 
    } else {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER, IGR_FEC_ENC_DRSTB_LN815));
        wdata = (hmask >> 8);
        wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER, IGR_FEC_ENC_DRSTB_LN815, wdata); 
    }

    /* IGR_CLPCSDMUX_DRSTB_LN */
    if (hmask & 0xFF) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER, IGR_CLPCSDMUX_DRSTB_LN));
        wdata = hmask;
        wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER, IGR_CLPCSDMUX_DRSTB_LN, wdata); 
    } else {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER, IGR_CLPCSDMUX_DRSTB_LN815));
        wdata = (hmask >> 8);
        wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER, IGR_CLPCSDMUX_DRSTB_LN815, wdata); 
    }

    /* IGR_LIPCSDMUX_DRSTB_LN */
    ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER, IGR_LIPCSDMUX_DRSTB_LN));
    wdata = lmask;
    wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
    hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER, IGR_LIPCSDMUX_DRSTB_LN, wdata); 

    /* IGR_CLTMT_DRSTB_LN */
    phy_info.base_addr = OCTAL_TOP_REGS;
    if (hmask & 0xFF) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL_REGISTER, IGR_CLTMT_DRSTB_LN));
        wdata = hmask;
        wdata = (rdata | wdata) & 0xFF; /* reset release */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL_REGISTER, IGR_CLTMT_DRSTB_LN, wdata); 
    } else {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER, IGR_CLTMT_DRSTB_LN815));
        wdata = hmask >> 8;
        wdata = (rdata | wdata) & 0xFF; /* reset release */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER, IGR_CLTMT_DRSTB_LN815, wdata); 
    }

    /* IGR_FEC_ENC_DRSTB_LN */
    if (hmask & 0xFF) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER, IGR_FEC_ENC_DRSTB_LN));
        wdata = hmask;
        wdata = (rdata | wdata) & 0xFF; /* reset release */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER, IGR_FEC_ENC_DRSTB_LN, wdata); 
    } else {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER, IGR_FEC_ENC_DRSTB_LN815));
        wdata = hmask >> 8;
        wdata = (rdata | wdata) & 0xFF; /* reset release */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER, IGR_FEC_ENC_DRSTB_LN815, wdata); 
    }

    if (enable || (!reset)) {
        /* IGR_CLPCSDMUX_DRSTB_LN */
        if (hmask & 0xFF) {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER, IGR_CLPCSDMUX_DRSTB_LN));
            wdata = hmask;
            wdata = (rdata | wdata) & 0xFF; /* reset release */
            hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER, IGR_CLPCSDMUX_DRSTB_LN, wdata); 
        } else {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER, IGR_CLPCSDMUX_DRSTB_LN815));
            wdata = hmask >> 8;
            wdata = (rdata | wdata) & 0xFF; /* reset release */
            hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER, IGR_CLPCSDMUX_DRSTB_LN815, wdata); 
        }

        /* IGR_LIPCSDMUX_DRSTB_LN */
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER, IGR_LIPCSDMUX_DRSTB_LN));
        wdata = lmask;
        wdata = (rdata | wdata) & 0xFF; /* reset release */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER, IGR_LIPCSDMUX_DRSTB_LN, wdata); 
    }

    /* FEC_ENC dec_fwd take the ogpox out of reset */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) {
       plp_millenio_capi_rst_igr_fec_enc_ogbox_drstb_ln_cfg_set(&phy_info, bndl_cfg_ptr->pcsdmux_quad, config_info_ptr->host_lane.lane_mask, (enable)?RSTB_DEASSERT:RSTB_ASSERT);
    }

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_igr_set_forced_los (capi_phy_info_t* phy_info_ptr, uint16_t lane_mask, capi_enable_t enable)
 * @details     Set function for Forced LOS on ingress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   lane_mask: line-side lane mask (physical).
 * @param[in]   enable: enable (1) or disable (0) forced LOS
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_igr_set_forced_los (capi_phy_info_t* phy_info_ptr, uint16_t lane_mask, capi_enable_t enable)
{
    uint16_t wdata, wmask;
    uint8_t lane;

    /*    Correct implementation should be inside of FW where FSM could handle */
    /*    the state transition and restart FEC_PMON if required. */
    /*    TEMP solution is to move FSM state to WAIT_FOR_CDR_LOCK to avoid race */
    /*    condition b/w FW and cAPI to reset FEC_DEC am_lock state machine */
    wmask = wdata = 0;
    for (lane=0; lane<8; lane++) {
        if (msbmask(lane) & lane_mask) {
            wmask = msbmask(lane);
            break;
        }
    }
    if (wmask) {
        wdata = (enable == CAPI_ENABLE) ? wmask : 0;
        phy_info_ptr->base_addr = OCTAL_TOP_REGS;
        hsip_wr_fields(phy_info_ptr, OCTAL_LW_OPLOS_TX_SQUELCH_CTRL, wmask, wdata);
    }

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_igr_pcs_pattchk_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
 * @details     Reset Sequence for PCS pattchk on ingress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_igr_pcs_pattchk_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
{
    uint16_t wdata, rdata, lmask; /* hmask */
    phy_info_t phy_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    lmask = config_info_ptr->line_lane.lane_mask;
    phy_info.base_addr = OCTAL_TOP_REGS;

    /* PCS_RCV or FEC_DEC reset handled using forced LOS to FW */
    if (bndl_cfg_ptr->fec_dec_fwd_en) {
        if (!enable) { /* assert the reset when disabling patt checker and only in dec_fwd_en modes */
            /* IGR_LIPCSDMUX_DRSTB_LN */
            ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER, IGR_LIPCSDMUX_DRSTB_LN));
            wdata = lmask;
            wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
            hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER, IGR_LIPCSDMUX_DRSTB_LN, wdata); 
        } else { /* de-assert the reset when enabling patt checker and only in dec_fwd_en modes */
            /*  if (enable || (!bndl_cfg_ptr->fec_dec_fwd_en))  */
            /* IGR_LIPCSDMUX_DRSTB_LN */
            ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER, IGR_LIPCSDMUX_DRSTB_LN));
            wdata = lmask;
            wdata = (rdata | wdata) & 0xFF; /* reset release */
            hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER, IGR_LIPCSDMUX_DRSTB_LN, wdata); 
        }
    }
    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_pcs_set_fixpatt_config (capi_phy_info_t* phy_info_ptr, capi_pcs_fixpatt_info_t* fixpatt_info_ptr)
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
return_result_t plp_millenio_pcs_set_fixpatt_config (capi_phy_info_t* phy_info_ptr, capi_pcs_fixpatt_info_t* fixpatt_info_ptr)
{
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    uint8_t pattgen_0_pattchk_1;
    uint8_t bndl, bndl_num, bndl_mask;
    phy_info_t phy_info;
    uint64_t fix_patt_word;
    capi_fix_patt_sh_type_t fix_patt_sh;
    postmux_pattgen_t postmux_pattgen;
    pcs_function_mode_t pcs_mode;
    premux_pattchk_t premux_pattchk;
    pcsdmux_pattgen_t pcsdmux_pattgen;
    pcsdmux_pattchk_t pcsdmux_pattchk;
    pcsdmux_pattchk_shhdr_t pcsdmux_pattchk_shhdr; 

    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    if (phy_info.lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \r\n", phy_info.lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    if ((phy_info_ptr->core_ip != CORE_IP_LW) && (phy_info_ptr->core_ip != CORE_IP_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \r\n", phy_info_ptr->core_ip);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (phy_info_ptr->core_ip == CORE_IP_LW) {
        config_info.line_lane.lane_mask = phy_info.lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
        config_info.host_lane.lane_mask = phy_info.lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(&phy_info, &config_info));

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* Parsing Fixed Pattern Type */
    fix_patt_sh             =   CAPI_SH_CTRL_WORD;
    switch (fixpatt_info_ptr->pattern_type) {
        case CAPI_FIX_PATT_IDLE  :   
            fix_patt_word   =   CAPI_PATT_IDLE;
            break;
        case CAPI_FIX_PATT_LF    :   
            fix_patt_word   =   CAPI_PATT_LF;
            break;
        case CAPI_FIX_PATT_RF    :   
            fix_patt_word   =   CAPI_PATT_RF;
            break;
        case CAPI_FIX_PATT_ERROR :   
            fix_patt_word   =   CAPI_PATT_ERROR;
            break;
        case CAPI_FIX_PATT_ALL0  :   
            fix_patt_sh     =   CAPI_SH_DATA_WORD;
            fix_patt_word   =   CAPI_PATT_ALL0;
            break;
        case CAPI_FIX_PATT_ALL1  :   
            fix_patt_sh     =   CAPI_SH_DATA_WORD;
            fix_patt_word   =   CAPI_PATT_ALL1;
            break;
        default             :   
            CAPI_LOG_ERROR("Incorrect fix_patt_word_type in plp_millenio_pcs_set_fixpatt_config %d.", fixpatt_info_ptr->pattern_type);
            return RR_ERROR_WRONG_INPUT_VALUE;
    }   
    pcs_mode = (config_info.func_mode == CAPI_MODE_200G) ? PCS_MODE_200G : (config_info.func_mode == CAPI_MODE_100G) ? PCS_MODE_100G : PCS_MODE_REST;

    /* PCS Fixed Pattern Gen/Chk Config */
    if (fixpatt_info_ptr->direction == DIR_EGRESS) {   /* Egress, line PATTGEN, client PATTCHK */
        pattgen_0_pattchk_1 = (phy_info_ptr->core_ip == CORE_IP_CLIENT) ? 1 : 0;
        bndl_num = (phy_info_ptr->core_ip == CORE_IP_LW) ? port_entry.egr_pcs_postmux : port_entry.egr_pcs_premux;
        bndl_mask = msbmask(bndl_num);
        bndl_mask |= (config_info.func_mode==CAPI_MODE_200G) ? 0xF : (config_info.func_mode==CAPI_MODE_100G) ? msbmask(bndl_num+1) : 0;
        phy_info.base_addr = (!pattgen_0_pattchk_1) ? 
            ( (port_entry.egr_pcs_postmux_q0q1) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS ) :
            ( (port_entry.egr_pcs_premux_q0q1 ) ? 
              ( (port_entry.egr_pcs_premux_hostline) ? PCS_PREMUX_QUAD1_1_REGS : PCS_PREMUX_QUAD1_0_REGS ) : 
              ( (port_entry.egr_pcs_premux_hostline) ? PCS_PREMUX_QUAD0_1_REGS : PCS_PREMUX_QUAD0_0_REGS ) ) ; 

        if (!pattgen_0_pattchk_1) { /* PATTGEN */
            plp_millenio_util_memset ((void*)&postmux_pattgen, 0, sizeof(postmux_pattgen_t));
            postmux_pattgen.postmux_patt_gen_cnfg_bndl0.patt_gen_sh_val_cnfg = fix_patt_sh;
            postmux_pattgen.postmux_patt_gen_cnfg_bndl1.patt_gen_sh_val_cnfg = fix_patt_sh;
            postmux_pattgen.postmux_patt_gen_cnfg_bndl2.patt_gen_sh_val_cnfg = fix_patt_sh;
            postmux_pattgen.postmux_patt_gen_cnfg_bndl3.patt_gen_sh_val_cnfg = fix_patt_sh;
            postmux_pattgen.postmux_patt_gen_cnfg_bndl0.patt_gen_word_cnfg   = fix_patt_word;
            postmux_pattgen.postmux_patt_gen_cnfg_bndl1.patt_gen_word_cnfg   = fix_patt_word;
            postmux_pattgen.postmux_patt_gen_cnfg_bndl2.patt_gen_word_cnfg   = fix_patt_word;
            postmux_pattgen.postmux_patt_gen_cnfg_bndl3.patt_gen_word_cnfg   = fix_patt_word;

            ERR_FUNC(plp_millenio_chal_postmux_config_pattgen (&phy_info, pcs_mode, (postmux_bndl_t) bndl_num, &postmux_pattgen));
        } else {    /* PATTCHK */
            plp_millenio_util_memset ((void*)&premux_pattchk, 0, sizeof(premux_pattchk_t));
            premux_pattchk.premux_pattchk_cnfg_bndl0.patt_chk_sh_val_cnfg           = fix_patt_sh;
            premux_pattchk.premux_pattchk_cnfg_bndl1.patt_chk_sh_val_cnfg           = fix_patt_sh;
            premux_pattchk.premux_pattchk_cnfg_bndl2.patt_chk_sh_val_cnfg           = fix_patt_sh;
            premux_pattchk.premux_pattchk_cnfg_bndl3.patt_chk_sh_val_cnfg           = fix_patt_sh;
            premux_pattchk.premux_pattchk_cnfg_bndl0.patt_chk_word_cnfg             = fix_patt_word;
            premux_pattchk.premux_pattchk_cnfg_bndl1.patt_chk_word_cnfg             = fix_patt_word;
            premux_pattchk.premux_pattchk_cnfg_bndl2.patt_chk_word_cnfg             = fix_patt_word;
            premux_pattchk.premux_pattchk_cnfg_bndl3.patt_chk_word_cnfg             = fix_patt_word;
            premux_pattchk.premux_pattchk_cnfg_bndl0.patt_chk_saturation_en_cnfg    = 1;
            premux_pattchk.premux_pattchk_cnfg_bndl1.patt_chk_saturation_en_cnfg    = 1;
            premux_pattchk.premux_pattchk_cnfg_bndl2.patt_chk_saturation_en_cnfg    = 1;
            premux_pattchk.premux_pattchk_cnfg_bndl3.patt_chk_saturation_en_cnfg    = 1;

            ERR_FUNC(plp_millenio_chal_premux_config_pattchk(&phy_info, pcs_mode, (premux_bndl_t) bndl_num, &premux_pattchk));
        }
    }

    if (fixpatt_info_ptr->direction == DIR_INGRESS) {   /* Ingress, line PATTCHK, client PATTGEN */
        pattgen_0_pattchk_1 = (phy_info_ptr->core_ip == CORE_IP_LW) ? 1 : 0;
        bndl_num = port_entry.igr_pcs_dmux_ing;
        bndl_mask = msbmask(bndl_num);
        bndl_mask |= (config_info.func_mode==CAPI_MODE_200G) ? 0xF : (config_info.func_mode==CAPI_MODE_100G) ? msbmask(bndl_num+1) : 0;
        phy_info.base_addr = (port_entry.igr_pcs_dmuxing_q0q1) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

        if (!pattgen_0_pattchk_1) { /* PATTGEN */
            plp_millenio_util_memset ((void*)&pcsdmux_pattgen, 0, sizeof(pcsdmux_pattgen_t));
            for (bndl=0; bndl<4; bndl++) {
                pcsdmux_pattgen.pcsdmux_pattgen_cnfg_bndl[bndl].pattgen_shhdr_cnfg = fix_patt_sh;
                pcsdmux_pattgen.pcsdmux_pattgen_cnfg_bndl[bndl].pattgen_word_cnfg  = fix_patt_word;
            }

            ERR_FUNC(plp_millenio_chal_pcsdmux_config_pattgen (&phy_info, pcs_mode, (pcsdmux_bndl_t) bndl_num, &pcsdmux_pattgen));
        } else {    /* PATTCHK */
            plp_millenio_util_memset ((void*)&pcsdmux_pattchk_shhdr, 0, sizeof(pcsdmux_pattchk_shhdr_t));
            for (bndl=0; bndl<4; bndl++) {
                pcsdmux_pattchk_shhdr.pcsdmux_pattchk_shhdr_cnfg_bndl[bndl].pattchk_shhdr_cnfg = fix_patt_sh;
            }
            ERR_FUNC(plp_millenio_chal_pcsdmux_pattchk_shhdr_set(&phy_info, pcs_mode, (pcsdmux_bndl_t) bndl_num, &pcsdmux_pattchk_shhdr)); 

            plp_millenio_util_memset ((void*)&pcsdmux_pattchk, 0, sizeof(pcsdmux_pattchk_t));
            for (bndl=0; bndl<4; bndl++) {
                pcsdmux_pattchk.pcsdmux_pattchk_cnfg_bndl[bndl].pattchk_word_cnfg = fix_patt_word;
            }
            ERR_FUNC(plp_millenio_chal_pcsdmux_config_pattchk(&phy_info, pcs_mode, (pcsdmux_bndl_t) bndl_num, &pcsdmux_pattchk)); 
        }
    }

    return RR_SUCCESS;
}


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
return_result_t plp_millenio_pcs_set_fixpatt_enable (capi_phy_info_t* phy_info_ptr, capi_pcs_fixpatt_info_t* fixpatt_info_ptr)
{
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    uint8_t pattgen_0_pattchk_1;
    capi_enable_t enbl;
    igr_pcs_fec_pgen_bndl_t igr_bndl_cfg;
    egr_pcs_fec_pgen_bndl_t egr_bndl_cfg;
    phy_info_t phy_info;
    capi_chip_info_t chip_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    if (phy_info.lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \r\n", phy_info.lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    if ((phy_info_ptr->core_ip != CORE_IP_LW) && (phy_info_ptr->core_ip != CORE_IP_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \r\n", phy_info_ptr->core_ip);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (phy_info_ptr->core_ip == CORE_IP_LW) {
        config_info.line_lane.lane_mask = phy_info.lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
        config_info.host_lane.lane_mask = phy_info.lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(&phy_info, &config_info));

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* PCS Fixed Pattern Gen/Chk Config */
    enbl = (fixpatt_info_ptr->enable) ? CAPI_ENABLE : CAPI_DISABLE;

    if (enbl)   /* PCS PATTGEN */
        ERR_FUNC(plp_millenio_pcs_set_fixpatt_config (&phy_info, fixpatt_info_ptr));

    if (fixpatt_info_ptr->direction == DIR_EGRESS) {   /* Egress, line PATTGEN, client PATTCHK */
        pattgen_0_pattchk_1 = (phy_info_ptr->core_ip == CORE_IP_CLIENT) ? 1 : 0;

        plp_millenio_util_memset ((void*)&egr_bndl_cfg, 0, sizeof(egr_pcs_fec_pgen_bndl_t));
        egr_bndl_cfg.premux_quad         = port_entry.egr_pcs_premux_q0q1;
        egr_bndl_cfg.premux_inst         = port_entry.egr_pcs_premux_hostline;
        egr_bndl_cfg.premux_bndl         = port_entry.egr_pcs_premux;
        egr_bndl_cfg.premux_rdctrl_bndl  = port_entry.egr_am_gapgen;
        egr_bndl_cfg.premux_rdctrl_quad  = port_entry.egr_am_gapgen_q0q1;
        egr_bndl_cfg.premux_rdctrl_ckmux = port_entry.egr_am_gapgen_clkmux_sel;
        egr_bndl_cfg.postmux_quad        = port_entry.egr_pcs_postmux_q0q1;
        egr_bndl_cfg.postmux_bndl        = port_entry.egr_pcs_postmux;
        egr_bndl_cfg.fec_type            = config_info.line_lane.fec_type;
        egr_bndl_cfg.func_mode           = config_info.func_mode;

        phy_info.base_addr = OCTAL_TOP_REGS;
        phy_info.lane_mask = config_info.line_lane.lane_mask;
        plp_millenio_chiptop_get_fec_dec_fwd_cfg (&phy_info, 0, &(egr_bndl_cfg.fec_dec_fwd_en));
        if (pattgen_0_pattchk_1)
            phy_info.lane_mask = config_info.host_lane.lane_mask;

        if (!pattgen_0_pattchk_1) {  /* PATTGEN */

            /*Find Device revision id:*/
            plp_millenio_capi_get_chip_info(&phy_info, &chip_info);
            if(chip_info.chip_revision != 0xb0)
            {
                /* If Rev Id != B0 and egr_bndl_cfg.fec_dec_fwd_en=1; then set DEC_FWD_DIS when enbl; clear when !enbl */
                if(egr_bndl_cfg.fec_dec_fwd_en)
                {
                    plp_millenio_portcfg_set_fec_dec_fwd_cfg(&phy_info, DIR_EGRESS, (!enbl));
                }

            /* #############################################################################
               If Rev Id == B0 and egr_bndl_cfg.fec_dec_fwd_en=1; then set ovrd XXXX=0 when enbl; clear (ovrd XXXX=1) when !enbl
            */
            }

            ERR_FUNC(plp_millenio_egr_pcs_fec_pgen_am_cfg      (&phy_info, &config_info, &egr_bndl_cfg, enbl));
            ERR_FUNC(plp_millenio_egr_pcs_fec_pgen_clkdata_cfg (&phy_info, &config_info, &egr_bndl_cfg, 1, enbl)); /* PCS PATTGEN */

            if (enbl) {
                /* Octal FW fault handling */
                ERR_FUNC(plp_millenio_ocw_fw_ignore_fault_hndl (&phy_info, (uint8_t) config_info.line_lane.lane_mask, DIR_EGRESS, enbl, true));
                /* Egress path reset sequence */
                ERR_FUNC(plp_millenio_egr_pcs_fec_pgen_reset_seq(&phy_info, &config_info, &egr_bndl_cfg, enbl));
            } else {
                /* Egress path reset sequence */
                ERR_FUNC(plp_millenio_egr_pcs_fec_pgen_reset_seq(&phy_info, &config_info, &egr_bndl_cfg, enbl));
                /* Octal FW fault handling */
                ERR_FUNC(plp_millenio_ocw_fw_ignore_fault_hndl (&phy_info, (uint8_t) config_info.line_lane.lane_mask, DIR_EGRESS, enbl, true));
            }

        } else {    /* PATTCHK */
            /* Egress path set forced LOS */
            ERR_FUNC(plp_millenio_egr_set_forced_los ((&phy_info), config_info.host_lane.lane_mask, CAPI_ENABLE));
            /* Egress path PATTCHK config */
            ERR_FUNC(plp_millenio_egr_pcs_pattchk_cfg (&phy_info, &egr_bndl_cfg, config_info.func_mode, enbl));
            /* Egress path reset sequence */

            ERR_FUNC(plp_millenio_egr_pcs_pattchk_reset_seq(&phy_info, &config_info, &egr_bndl_cfg, enbl));
            /* Egress path release forced LOS */

            ERR_FUNC(plp_millenio_egr_set_forced_los ((&phy_info), config_info.host_lane.lane_mask, CAPI_DISABLE));
        }
    }

    if (fixpatt_info_ptr->direction == DIR_INGRESS) {   /* Ingress, line PATTCHK, client PATTGEN */
        pattgen_0_pattchk_1 = (phy_info_ptr->core_ip == CORE_IP_LW) ? 1 : 0;

        plp_millenio_util_memset ((void*)&igr_bndl_cfg, 0, sizeof(igr_pcs_fec_pgen_bndl_t));
        phy_info.base_addr = OCTAL_TOP_REGS;
        phy_info.lane_mask = config_info.line_lane.lane_mask;
        plp_millenio_chiptop_get_fec_dec_fwd_cfg (&phy_info, 1, &(igr_bndl_cfg.fec_dec_fwd_en));
        if (!pattgen_0_pattchk_1)
            phy_info.lane_mask = config_info.host_lane.lane_mask;

        igr_bndl_cfg.pcsdmux_quad        = port_entry.igr_pcs_dmuxing_q0q1;
        igr_bndl_cfg.pcsdmux_bndl        = port_entry.igr_pcs_dmux_ing;
        igr_bndl_cfg.fec_type            = config_info.host_lane.fec_type;
        igr_bndl_cfg.func_mode           = config_info.func_mode;

        if (!pattgen_0_pattchk_1) {  /* PATTGEN */
            /*Find Device revision id:*/
            plp_millenio_capi_get_chip_info(&phy_info, &chip_info);
            if(chip_info.chip_revision != 0xb0)
            {
                /* If Rev Id != B0 and egr_bndl_cfg.fec_dec_fwd_en=1; then set DEC_FWD_DIS when enbl; clear when !enbl */
                if(igr_bndl_cfg.fec_dec_fwd_en)
                {
                    phy_info.lane_mask = config_info.line_lane.lane_mask;
                    plp_millenio_portcfg_set_fec_dec_fwd_cfg(&phy_info, DIR_INGRESS, !enbl);
                    phy_info.lane_mask = config_info.host_lane.lane_mask;
                }

            /* #############################################################################
               If Rev Id == B0 and egr_bndl_cfg.fec_dec_fwd_en=1; then set ovrd XXXX=0 when enbl; clear (ovrd XXXX=1) when !enbl
            */
            }

            ERR_FUNC(plp_millenio_igr_pcs_fec_pgen_am_cfg      (&phy_info, &config_info, &igr_bndl_cfg, enbl));
            ERR_FUNC(plp_millenio_igr_pcs_fec_pgen_clkdata_cfg (&phy_info, &config_info, &igr_bndl_cfg, 1, enbl)); /* PCS PATTGEN */

            if (enbl) {
                /* Octal FW fault handling */
                ERR_FUNC(plp_millenio_ocw_fw_ignore_fault_hndl (&phy_info, (uint8_t) config_info.line_lane.lane_mask, DIR_INGRESS, enbl, true));
                /* Ingress path reset requence */
                ERR_FUNC(plp_millenio_igr_pcs_fec_pgen_reset_seq(&phy_info, &config_info, &igr_bndl_cfg, enbl));
            } else {
                /* Ingress path reset requence */
                ERR_FUNC(plp_millenio_igr_pcs_fec_pgen_reset_seq(&phy_info, &config_info, &igr_bndl_cfg, enbl));
                /* Octal FW fault handling */
                ERR_FUNC(plp_millenio_ocw_fw_ignore_fault_hndl (&phy_info, (uint8_t) config_info.line_lane.lane_mask, DIR_INGRESS, enbl, true));
            }

        } else {    /* PATTCHK */
            /* Ingress path set forced LOS */
            ERR_FUNC(plp_millenio_igr_set_forced_los ((&phy_info), config_info.line_lane.lane_mask, CAPI_ENABLE));

            /* Configure PATTCHK */
            ERR_FUNC(plp_millenio_igr_pcs_pattchk_cfg (&phy_info, &igr_bndl_cfg, config_info.func_mode, enbl));

            /* Ingress path reset requence */
            ERR_FUNC(plp_millenio_igr_pcs_pattchk_reset_seq(&phy_info, &config_info, &igr_bndl_cfg, enbl));

            /* Ingress path release forced LOS */
            ERR_FUNC(plp_millenio_igr_set_forced_los ((&phy_info), config_info.line_lane.lane_mask, CAPI_DISABLE));
        }
    }

    return RR_SUCCESS;
}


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
return_result_t plp_millenio_pcs_fixpatt_inject_error (capi_phy_info_t* phy_info_ptr, capi_pcs_fixpatt_info_t* fixpatt_info_ptr, capi_enable_t enable)
{
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    uint8_t bndl, bndl_num, bndl_mask;
    phy_info_t phy_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    if (phy_info.lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \r\n", phy_info.lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    if ((phy_info_ptr->core_ip != CORE_IP_LW) && (phy_info_ptr->core_ip != CORE_IP_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \r\n", phy_info_ptr->core_ip);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (phy_info_ptr->core_ip == CORE_IP_LW) {
        config_info.line_lane.lane_mask = phy_info.lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
        config_info.host_lane.lane_mask = phy_info.lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(&phy_info, &config_info));

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* PCS Fixed Pattern Gen Error Injection */
    if (fixpatt_info_ptr->direction == DIR_EGRESS) {   /* Egress, line PATTGEN */
        bndl_num = port_entry.egr_pcs_postmux;
        bndl_mask = msbmask(bndl_num);
        bndl_mask |= (config_info.func_mode == CAPI_MODE_200G) ? 0xF : (config_info.func_mode == CAPI_MODE_100G) ? msbmask(bndl_num+1) : 0;

        phy_info.base_addr = (port_entry.egr_pcs_postmux_q0q1) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
        for (bndl=0; bndl<4; bndl++) {
            if (msbmask(bndl) & bndl_mask) {
                ERR_FUNC(plp_millenio_chal_postmux_pattgen_err_ins_cnfg_set(&phy_info, (postmux_bndl_t) bndl, enable));
            }
        }
    }

    if (fixpatt_info_ptr->direction == DIR_INGRESS) {   /* Ingress, client PATTGEN */
        bndl_num = port_entry.igr_pcs_dmux_ing;
        bndl_mask = msbmask(bndl_num);
        bndl_mask |= (config_info.func_mode == CAPI_MODE_200G) ? 0xF : (config_info.func_mode == CAPI_MODE_100G) ? msbmask(bndl_num+1) : 0;

        phy_info.base_addr = (port_entry.igr_pcs_dmuxing_q0q1) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
        for (bndl=0; bndl<4; bndl++) {
            if (msbmask(bndl) & bndl_mask) {
                ERR_FUNC(plp_millenio_chal_pcsdmux_pattgen_errins_cnfg_set(&phy_info, (pcsdmux_bndl_t) bndl, enable));
            }
        }
    }

    return RR_SUCCESS;
}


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
return_result_t plp_millenio_pcs_get_fixpatt_status (capi_phy_info_t* phy_info_ptr, capi_pcs_fixpatt_status_t* fixpatt_sts_ptr)
{
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    uint8_t bndl, bndl_num, bndl_mask, count = 0;
    premux_pattchk_err_stat_t premux_pattchk_err_stat;
    pcsdmux_pattchk_err_stat_t pcsdmux_pattchk_err_stat;
    uint64_t add_err_cnt, ovfl = 0;
    phy_info_t phy_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    if (phy_info.lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \r\n", phy_info.lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    if ((phy_info_ptr->core_ip != CORE_IP_LW) && (phy_info_ptr->core_ip != CORE_IP_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \r\n", phy_info_ptr->core_ip);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (phy_info_ptr->core_ip == CORE_IP_LW) {
        config_info.line_lane.lane_mask = phy_info.lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
        config_info.host_lane.lane_mask = phy_info.lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(&phy_info, &config_info));

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    if (fixpatt_sts_ptr->direction == DIR_EGRESS) {   /* Egress, client PATTCHK */
        bndl_num = port_entry.egr_pcs_premux;
        bndl_mask = msbmask(bndl_num);
        bndl_mask |= (config_info.func_mode == CAPI_MODE_200G) ? 0xF : (config_info.func_mode == CAPI_MODE_100G) ? msbmask(bndl_num+1) : 0;
        phy_info.base_addr = (port_entry.egr_pcs_premux_q0q1) ?
            ( (port_entry.egr_pcs_premux_hostline) ? PCS_PREMUX_QUAD1_1_REGS : PCS_PREMUX_QUAD1_0_REGS ) :
            ( (port_entry.egr_pcs_premux_hostline) ? PCS_PREMUX_QUAD0_1_REGS : PCS_PREMUX_QUAD0_0_REGS ) ;

        count = 0;
        add_err_cnt = /*ovfl =*/ 0;
        for (bndl=0; bndl<4; bndl++) {
            if (msbmask(bndl) & bndl_mask) {
                ERR_FUNC(plp_millenio_chal_premux_patt_chk_err_cnt_get(&phy_info, (premux_bndl_t) bndl, &premux_pattchk_err_stat));
                ERR_FUNC(plp_millenio_chal_premux_patt_chk_internal_err_cnt_clr(&phy_info, (premux_bndl_t) bndl));
                fixpatt_sts_ptr->err_cnt[count++] = premux_pattchk_err_stat.patt_chk_err_cnt_stat;
            }
        }
    }

    if (fixpatt_sts_ptr->direction == DIR_INGRESS) {  /* Ingress, line PATTCHK */
        bndl_num = port_entry.igr_pcs_dmux_ing;
        bndl_mask = msbmask(bndl_num);
        bndl_mask |= (config_info.func_mode == CAPI_MODE_200G) ? 0xF : (config_info.func_mode == CAPI_MODE_100G) ? msbmask(bndl_num+1) : 0;
        phy_info.base_addr = (port_entry.igr_pcs_dmuxing_q0q1) ?  QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

        count = 0;
        add_err_cnt = /*ovfl =*/ 0;
        for (bndl=0; bndl<4; bndl++) {
            if (msbmask(bndl) & bndl_mask) {
                ERR_FUNC(plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(&phy_info, (pcsdmux_bndl_t) bndl, 1));
                ERR_FUNC(plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(&phy_info, (pcsdmux_bndl_t) bndl, 1));
                ERR_FUNC(plp_millenio_chal_pcsdmux_pattchk_stat_errcnt_latch_cnfg_set(&phy_info, (pcsdmux_bndl_t) bndl, 0));
                ERR_FUNC(plp_millenio_chal_pcsdmux_pattchk_errcnt_clear_cnfg_set(&phy_info, (pcsdmux_bndl_t) bndl, 0));
                ERR_FUNC(plp_millenio_chal_pcsdmux_pattchk_errcnt_stat(&phy_info, (pcsdmux_bndl_t) bndl, &pcsdmux_pattchk_err_stat));
                fixpatt_sts_ptr->err_cnt[count++] = pcsdmux_pattchk_err_stat.pattchk_errcnt_word_stat;
            }
        }
    }

    fixpatt_sts_ptr->tot_err_cnt = 0;
    for (bndl=0; bndl<4; bndl++) {
        if (fixpatt_sts_ptr->err_cnt[bndl]) {
            add_err_cnt = fixpatt_sts_ptr->tot_err_cnt + fixpatt_sts_ptr->err_cnt[bndl];
            if ((add_err_cnt < fixpatt_sts_ptr->tot_err_cnt) || (add_err_cnt < fixpatt_sts_ptr->err_cnt[count]))
                fixpatt_sts_ptr->tot_err_cnt = (uint64_t) (ovfl - 1);   /* saturation for 64-bit count value */
            else
                fixpatt_sts_ptr->tot_err_cnt = add_err_cnt;
        }
    }

    return RR_SUCCESS;
}


