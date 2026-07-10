/**
 *
 * @file    capi_kp4_internal.c
 * @author  Firmware Team
 * @date    02/01/2017
 * @version 0.2
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief    brief description of the block source file, sequences/flow/etc.
 *
 * @section  description
 *
 */

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "type_defns.h"
#include "access.h"
#include "utils/hr_time.h"
#include "capi_common.h"
#include "capi.h"
#include "chal_wrapper.h"
#include "capi_platform_adaptor.h"
#include "capi_cmd_intf.h"

#include "capi_pcs_common.h"
#include "capi_pcs_dmux_ing.h"
#include "capi_pcs_postmux.h"
#include "capi_pcs_premux.h"
#include "capi_pcs_fec_misc.h"

#include "capi_rst.h"
#include "capi_client_internal.h"
#include "capi_lw_internal.h"
#include "chal_kp4_fec.h"
#include "chal_kp4_prbs.h"
#include "chal_kp4_det_errinj.h"
#include "capi_kp4_internal.h"
#include "capi_log.h"
#include "common_util.h"
#include "capi_base_addr.h"
#include "chal_clk_ovrd.h"

extern return_result_t plp_millenio_ocw_fw_ignore_fault_hndl (capi_phy_info_t* phy_info_ptr, uint8_t lane_mask, capi_direction_t direction, capi_enable_t ignore_fhdlr, boolean is_pgen_fhdlr);
extern return_stat_t plp_millenio_capi_get_port_entry_from_capi(capi_config_info_t* config_info_ptr, capi_port_entry_t* capi_get_port_entry);


/**
 * @brief       plp_millenio_egr_kp4_pgen_am_cfg (phy_info_t* phy_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_fec_type_t fec_type, capi_function_mode_t func_mode, capi_enable_t enable)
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
return_result_t plp_millenio_egr_kp4_pgen_am_cfg (phy_info_t* phy_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_function_mode_t func_mode, capi_enable_t enable)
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
            am_gap_oval_cnfg    = AM_INTERVAL_50GE;
            break;
        case CAPI_MODE_25G:
            am_cycle_oval_cnfg  = AM_CYCLE_25G;
            am_gap_oval_cnfg    = AM_INTERVAL_25G;
            break;
        default:
            return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }

    bndl = bndl_cfg_ptr->premux_rdctrl_bndl;
    quad = bndl_cfg_ptr->premux_rdctrl_quad;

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

return_result_t plp_millenio_igr_kp4_pgen_am_cfg (phy_info_t* phy_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_function_mode_t func_mode, capi_enable_t enable)
{
    pcsdmux_bndl_buswidth_sel_cnfg_t pcsdmux_bndl_buswidth_sel_cnfg_bndl;
    pcsdmux_bndl_dpen_cnfg_t pcsdmux_bndl_cnfg;
    uint8_t am_cycle_oval_cnfg;
    uint32_t am_gap_oval_cnfg;
    uint8_t on_off_cnfg = (enable == CAPI_ENABLE) ? 1 : 0;

    plp_millenio_util_memset ((void*) &pcsdmux_bndl_buswidth_sel_cnfg_bndl, 0, sizeof(pcsdmux_bndl_buswidth_sel_cnfg_t));
    plp_millenio_util_memset ((void*) &pcsdmux_bndl_cnfg, 0, sizeof(pcsdmux_bndl_dpen_cnfg_t));
    pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_ovrd_cnfg = ((func_mode==CAPI_MODE_100G) || (func_mode==CAPI_MODE_50G)) ? on_off_cnfg : 0;
    pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = (func_mode==CAPI_MODE_100G) ? 0x2 : 0x1;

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
            break;
        case CAPI_MODE_100G:
            am_cycle_oval_cnfg  = AM_CYCLE_100G;
            am_gap_oval_cnfg    = AM_INTERVAL_100G;
            break;
        case CAPI_MODE_50G:
            am_cycle_oval_cnfg  = AM_CYCLE_50GE;
            am_gap_oval_cnfg    = AM_INTERVAL_50GE;
            break;
        case CAPI_MODE_25G:
            am_cycle_oval_cnfg  = AM_CYCLE_25G;
            am_gap_oval_cnfg    = AM_INTERVAL_25G;
            break;
        default:
            return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }
    pcsdmux_bndl_cnfg.bndl_rdengen_am_cycle_ovrd_cnfg   = on_off_cnfg;
    pcsdmux_bndl_cnfg.bndl_rdengen_am_cycle_oval_cnfg   = (on_off_cnfg) ? am_cycle_oval_cnfg : 0; 
    pcsdmux_bndl_cnfg.bndl_rdengen_am_gap_ovrd_cnfg     = (on_off_cnfg && (bndl_cfg_ptr->pcsdmux_bndl == 2)) ? 1 : 0;
    pcsdmux_bndl_cnfg.bndl_rdengen_am_gap_oval_cnfg     = (on_off_cnfg && (bndl_cfg_ptr->pcsdmux_bndl == 2)) ? am_gap_oval_cnfg : 0; 


    phy_info_ptr->base_addr = bndl_cfg_ptr->pcsdmux_quad ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
    ERR_FUNC(plp_millenio_chal_pcsdmux_bndl_buswidth_cnfg_set(phy_info_ptr, (pcsdmux_bndl_t) bndl_cfg_ptr->pcsdmux_bndl, &pcsdmux_bndl_buswidth_sel_cnfg_bndl));
    ERR_FUNC(plp_millenio_chal_pcsdmux_bndl_dpen_cnfg_set (phy_info_ptr, (pcsdmux_bndl_t) bndl_cfg_ptr->pcsdmux_bndl, &pcsdmux_bndl_cnfg));

    return RR_SUCCESS;
}

return_result_t plp_millenio_egr_kp4_pgen_fectermregen_cfg (capi_phy_info_t* phy_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_function_mode_t func_mode, uint8_t enable)
{
    uint8_t fec_bndl, fec_quad, fec_bndl_mask;
    uint16_t wmask, wdata, rdata;
    uint8_t bndl;
    postmux_block_en_cnfg_t postmux_cfg;
    premux_afifo_bndl_cfg_t premux_afifo_cfg;
    phy_info_t phy_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    /* premux_q0_inst1 premux_bndl0 rdctrl_q1 rdctrl_bndl0 H45_L47 */
    /* premux_q0_inst1 premux_bndl2 rdctrl_q1 rdctrl_bndl0 H4_L45  */
    /* premux_q0_inst1 premux_bndl2 rdctrl_q1 rdctrl_bndl2 H6_L67  */
    if (bndl_cfg_ptr->fec_dec_fwd_en || bndl_cfg_ptr->premux_inst) {   /* additional programming for fec_term_regen modes or plp_millenio_ports where other_quad rdctrl being used */
        fec_bndl = bndl_cfg_ptr->premux_rdctrl_bndl;
        fec_quad = bndl_cfg_ptr->premux_rdctrl_quad;
        fec_bndl_mask = msbmask(fec_bndl);
        fec_bndl_mask |= (func_mode==CAPI_MODE_200G) ? 0xF : ((func_mode==CAPI_MODE_100G) ? msbmask(fec_bndl+1) : 0);
        phy_info.base_addr = (fec_quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

        /* Host Clk66 programming  */
        /* For propagating AM_DROP_EN via sync_cell  */
        ERR_FUNC(plp_millenio_chal_clkovrd_clrcv_clk66_enable (&phy_info, fec_bndl_mask, enable));

        /* Line Clk66 programming  */
        ERR_FUNC(plp_millenio_chal_clkovrd_litmt_clk66_enable (&phy_info, fec_bndl_mask, enable));

        /* Mux Switch Clk66 programming */
        ERR_FUNC(plp_millenio_chal_clkovrd_muxswitch_clk66_muxsel (&phy_info, fec_bndl_mask, func_mode, enable));

        /* PREMUX_0 Clk66 programming */
        ERR_FUNC(plp_millenio_chal_clkovrd_premux_clk66_enable (&phy_info, 0, fec_bndl_mask, enable));

        /* Data-Mux @ MUX-SWITCH for PREMUX_0 to POSTMUX within same QUAD */
        if ((fec_bndl == 2) || (func_mode==CAPI_MODE_200G)) {   /* Only for Bundle-2 or 200g */
            wmask = 0x11;   /* ovrd/oval @0/4 */
            wdata = (enable) ? 0x11 : 0;   /* ovrd=oval=enable */
            hsip_wr_fields((&phy_info), QUAD_SLV01_DATA_SEL_CNFG_REGISTER_MUX_SWITCH_EGR_0, wmask, wdata);
        }

        /* Postmux Qsel data-mux selection for Retimer mode */
        /* ovrd/oval - ln0 @0/4; ln1 @1/5; ln2 @2/6; ln3 @3/7 */
        wmask = wdata = 0;
        for (bndl=0; bndl<4; bndl++) {
            if (msbmask(bndl) & fec_bndl_mask) {
                wmask |= (0x11) << (bndl);
                wdata |= (0x1) << (bndl);
            }
        }
        wdata = (enable) ? wdata : 0;
        hsip_wr_fields((&phy_info), QUAD_SLV01_EGR_QMUX_CNFG_REGISTER_PCS_MISC_EGR, wmask, wdata);

        /* PREMUX afifo programming */
        /* bndl_wr_mux - ovrd/oval @0/2..1 for every 2x66b data-bus */
        /*      ln0 - ovrd=0 */
        /*      ln1 - ovrd=1; oval=3 @ln1; oval=2/0 @ln0 for 100g/200g */
        /*      ln2 - ovrd=1; oval=0 @ln0 for 200g; oval=3 @ln2  */
        /*      ln3 - ovrd=1; oval=3 @ln3; oval=0 @ln0 for 200g; oval=2 @ln2 for 100g */
        phy_info.base_addr = (fec_quad) ? PCS_PREMUX_QUAD1_0_REGS : PCS_PREMUX_QUAD0_0_REGS;
        for (bndl=1; bndl<4; bndl++) {
            plp_millenio_util_memset((void*)&premux_afifo_cfg, 0, sizeof(premux_afifo_bndl_cfg_t));
            if (msbmask(bndl) & fec_bndl_mask) {
                premux_afifo_cfg.bndl_wdmux_ovrd = enable;
                premux_afifo_cfg.bndl_wdmux_oval = 0;
                if (func_mode != CAPI_MODE_200G)
                    premux_afifo_cfg.bndl_wdmux_oval = ((bndl%2) && (func_mode==CAPI_MODE_100G)) ? 0x2 : 0x3; /* shifted by 1 for bits 2..1 */
                ERR_FUNC(plp_millenio_chal_premux_afifo_block_cnfg_set((&phy_info), (premux_bndl_t) bndl, &premux_afifo_cfg));
            }
        }
        /* bndl_ctrl_en - ovrd/oval @ 4/5 only for traffic bundle */
        plp_millenio_util_memset((void*)&premux_afifo_cfg, 0, sizeof(premux_afifo_bndl_cfg_t));
        premux_afifo_cfg.bndl_ctrl_en_ovrd = enable;
        premux_afifo_cfg.bndl_ctrl_en_oval = enable;
        ERR_FUNC(plp_millenio_chal_premux_afifo_block_cnfg_set((&phy_info), (premux_bndl_t) fec_bndl, &premux_afifo_cfg));

        /* POSTMUX bundle proc - scram / am_insrt */
        if (func_mode != CAPI_MODE_200G) {
            plp_millenio_util_memset((void*)&postmux_cfg, 0, sizeof(postmux_block_en_cnfg_t));
            postmux_cfg.bndl_scrm_en_ovrd_val_cnfg   = enable;
            postmux_cfg.bndl_scrm_en_ovrd_en_cnfg    = enable;
            postmux_cfg.bndl_am_ins_en_ovrd_val_cnfg = enable;
            postmux_cfg.bndl_am_ins_en_ovrd_en_cnfg  = enable;
            ERR_FUNC(plp_millenio_chal_postmux_block_en_cnfg_set((&phy_info), (postmux_bndl_t) fec_bndl, &postmux_cfg));
        }

        /* FEC_ENC dec_fwd */
        if (bndl_cfg_ptr->fec_dec_fwd_en) {
            phy_info.base_addr = (fec_quad) ? FEC_ENC_TOP_QUAD1_LINE_REGS : FEC_ENC_TOP_QUAD0_LINE_REGS;
            ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_((&phy_info), FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_STAT));
            rdata = (rdata & 0xF00);   /* DEC_FWD status 11..8 */
            wmask = 0xF00;  /* OVR_DEC_FEC oval 11..8 */
            wdata = (bndl_cfg_ptr->fec_dec_fwd_en) ? (fec_bndl_mask << 8) : 0;
            wdata = (enable) ? (rdata & ~(wdata)) : (rdata | wdata);  /* writing ~enable for bndl */
            hsip_wr_fields((&phy_info), FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_MODE, wmask, wdata);   /* oval */
            hsip_wr_field_((&phy_info), FEC_ENC_TOP_KP4_ENC_OVR_CFG_CTRL, OVR_EN_CFG_DEC_FWD, 1); /* ovrd */
        }
    }

    return RR_SUCCESS;
}

return_result_t plp_millenio_igr_kp4_pgen_fectermregen_cfg (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
{
    uint8_t bndl, fec_bndl, fec_quad, fec_bndl_mask;
    uint16_t wmask, wdata, rdata;
    pcsdmux_afifo_bndl_cfg_t pcsdmux_afifo_cfg;
    phy_info_t phy_info;

    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    if (bndl_cfg_ptr->fec_dec_fwd_en) {   /* additional programming for fec_term_regen modes */
        fec_bndl = bndl_cfg_ptr->pcsdmux_bndl;
        fec_quad = bndl_cfg_ptr->pcsdmux_quad;
        fec_bndl_mask = msbmask(fec_bndl);
        fec_bndl_mask |= (config_info_ptr->func_mode==CAPI_MODE_200G) ? 0xF : ((config_info_ptr->func_mode==CAPI_MODE_100G) ? msbmask(fec_bndl+1) : 0);
        phy_info.base_addr = (fec_quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

        /* Line Clk66 programming  */
        /* For propagating AM_DROP_EN via sync_cell  */
        ERR_FUNC(plp_millenio_chal_clkovrd_lircv_clk66_enable (&phy_info, fec_bndl_mask, enable));

        /* Host Clk66 programming  */
        ERR_FUNC(plp_millenio_chal_clkovrd_cltmt_clk66_enable (&phy_info, fec_bndl_mask, enable));

        /* PCSDMUX afifo programming */
        /* bndl_ctrl_en - ovrd/oval only for traffic bundle */
        /* ln0 @8/0; ln1 @9/1; ln2 @10/2; ln3 @11/3 */
        /* wdmux_sel - ovrd/oval for ln1/ln3 only in case of 100g/200g traffic bundle */
        /* ln1 @13/5 - 1 for 100g/200g; 0 for 50g */
        /* ln3 @15/7 - 1 for 100g/200g; 0 for 50g */
        plp_millenio_util_memset((void*)&pcsdmux_afifo_cfg, 0, sizeof(pcsdmux_afifo_bndl_cfg_t));
        pcsdmux_afifo_cfg.bndl_ctrl_en_ovrd = enable;
        pcsdmux_afifo_cfg.bndl_ctrl_en_oval = enable;
        ERR_FUNC(plp_millenio_chal_pcsdmux_afifo_bndl_cnfg_set((&phy_info), (pcsdmux_bndl_t) fec_bndl, &pcsdmux_afifo_cfg)); 
        for (bndl=1; bndl<4; bndl=bndl+2) {
            plp_millenio_util_memset((void*)&pcsdmux_afifo_cfg, 0, sizeof(pcsdmux_afifo_bndl_cfg_t));
            if (msbmask(bndl) & fec_bndl_mask) {
                pcsdmux_afifo_cfg.bndl_wdmux_ovrd = enable;
                if (bndl==fec_bndl) /* only for 50g */
                    pcsdmux_afifo_cfg.bndl_wdmux_ovrd = 0;
                else    /* for 50g/100g/200g */
                    pcsdmux_afifo_cfg.bndl_wdmux_ovrd = ((config_info_ptr->func_mode==CAPI_MODE_200G) || (config_info_ptr->func_mode==CAPI_MODE_100G)) ? enable : 0;
                ERR_FUNC(plp_millenio_chal_pcsdmux_afifo_bndl_cnfg_set((&phy_info), (pcsdmux_bndl_t) fec_bndl, &pcsdmux_afifo_cfg)); 
            }
        }

        /* Data Mux for IGR_PCSFEC_QMUX */
        /* For fec_quad=1 using H4..H7 lanes */
        /* pcsfec_qmux_sel: ovrd=oval=enable
         * ovrd/oval - ln0 @0/4; ln1 @1/5; ln2 @2/6; ln3 @3/7 */
        if (fec_quad && (config_info_ptr->host_lane.lane_mask & 0xF0)) {
            phy_info.base_addr = OCTAL_TOP_REGS;
            wmask = (config_info_ptr->host_lane.lane_mask & 0xF0);
            wmask |= (wmask >> 4);
            wdata = (enable) ? wmask : 0;
            hsip_wr_fields((&phy_info), MISC_OCTAL_CORE_QSLICE_TOP_MUX_CFG_REG, wmask, wdata);
        }

        /* FEC_ENC dec_fwd */
        phy_info.base_addr = (fec_quad) ? FEC_ENC_TOP_QUAD1_HOST_REGS : FEC_ENC_TOP_QUAD0_HOST_REGS;
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_((&phy_info), FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_STAT));
        rdata = (rdata & 0xF00);   /* DEC_FWD status 11..8 */
        wmask = 0xF00;  /* OVR_DEC_FEC oval 11..8 */
        wdata = (bndl_cfg_ptr->fec_dec_fwd_en) ? (fec_bndl_mask << 8) : 0;
        wdata = (enable) ? (rdata & ~(wdata)) : (rdata | wdata);  /* writing ~enable for bndl */
        hsip_wr_fields((&phy_info), FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_MODE, wmask, wdata);   /* oval */
        hsip_wr_field_((&phy_info), FEC_ENC_TOP_KP4_ENC_OVR_CFG_CTRL, OVR_EN_CFG_DEC_FWD, 1); /* ovrd */
    }

    return RR_SUCCESS;
}

return_result_t plp_millenio_egr_kp4_pgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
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
    ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER, EGR_FEC_ENC_DRSTB_LN));
    wdata = lmask;
    wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
    hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER, EGR_FEC_ENC_DRSTB_LN, wdata); 

    /* EGR_POSTMUX_DRSTB_LN */
    if (reset) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_POSTMUX_DRSTB_LN));
        wdata = lmask;
        wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_POSTMUX_DRSTB_LN, wdata); 
    }

    /* EGR_PRE_MUX_DRSTB_LN */
    if (reset) {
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
    }

    /* EGR_LITMT_DRSTB_LN */
    ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_CTRL_REGISTER, EGR_LITMT_DRSTB_LN));
    wdata = lmask;
    wdata = (rdata | wdata) & 0xFF; /* reset release */
    hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_CTRL_REGISTER, EGR_LITMT_DRSTB_LN, wdata); 

    if (reset) {
        /* EGR_POSTMUX_DRSTB_LN */
        ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_POSTMUX_DRSTB_LN));
        wdata = lmask;
        wdata = (rdata | wdata) & 0xFF; /* reset release */
        hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER, EGR_POSTMUX_DRSTB_LN, wdata); 
    }

    /* EGR_FEC_ENC_DRSTB_LN */
    ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER, EGR_FEC_ENC_DRSTB_LN));
    wdata = lmask;
    wdata = (rdata | wdata) & 0xFF; /* reset release */
    hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER, EGR_FEC_ENC_DRSTB_LN, wdata); 

    if (reset) {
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
    /*if (bndl_cfg_ptr->fec_dec_fwd_en){*/
    plp_millenio_capi_rst_egr_fec_enc_ogbox_drstb_ln_cfg_set(&phy_info, (uint8_t) config_info_ptr->line_lane.lane_mask, (enable)? RSTB_DEASSERT:RSTB_ASSERT );
    /*}*/
    return RR_SUCCESS;
}

return_result_t plp_millenio_egr_kp4_pmon_reset_seq (capi_phy_info_t* phy_info_ptr, uint16_t lane_mask, uint8_t quad, rstb_ctrl_t rstb_cfg)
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
        wdata = (rstb_cfg == RSTB_ASSERT) ? wmask : 0;
        phy_info_ptr->base_addr = OCTAL_TOP_REGS;
        hsip_wr_fields(phy_info_ptr, reg_addr, wmask, wdata);
    }

    return RR_SUCCESS;
}

return_result_t plp_millenio_igr_kp4_pmon_reset_seq (capi_phy_info_t* phy_info_ptr, uint16_t lane_mask, rstb_ctrl_t rstb_cfg)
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
        wdata = (rstb_cfg == RSTB_ASSERT) ? wmask : 0;
        phy_info_ptr->base_addr = OCTAL_TOP_REGS;
        hsip_wr_fields(phy_info_ptr, OCTAL_LW_OPLOS_TX_SQUELCH_CTRL, wmask, wdata);
    }

    return RR_SUCCESS;
}

return_result_t plp_millenio_igr_kp4_pgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_function_mode_t func_mode, uint8_t enable)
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

return_result_t plp_millenio_kp4_set_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    kp4_pgen_cfg_t pgen_cfg;
    kp4_pmon_cfg_t pmon_cfg;
    uint8_t pgen_0_pmon_1 = 0;
    uint8_t chnl_type = 0;

    if (phy_info_ptr->lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \r\n", phy_info_ptr->lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    if ((prbs_info_ptr->ptype != CAPI_PRBS_KP4_LINE) && (prbs_info_ptr->ptype != CAPI_PRBS_KP4_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \r\n", prbs_info_ptr->ptype);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    plp_millenio_util_memset(&pmon_cfg, 0, sizeof(kp4_pmon_cfg_t));
    plp_millenio_util_memset(&pgen_cfg, 0, sizeof(kp4_pgen_cfg_t));

    if (prbs_info_ptr->ptype == CAPI_PRBS_KP4_LINE) {
        config_info.line_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) {
        config_info.host_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(phy_info_ptr, &config_info));

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* FEC PRBS Gen/Chk Config */
    if ((prbs_info_ptr->direction == DIR_EGRESS) || (prbs_info_ptr->direction == DIR_BOTH)) {   /* Egress, line PGEN, client PMON */
        pgen_0_pmon_1 = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 1 : 0;
        phy_info_ptr->base_addr = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? plp_millenio_get_bbaddr_kp4dec(port_entry.egr_fec_dec_top_q0q1, CAPI_FEC_CLIENT) : plp_millenio_get_bbaddr_kp4enc(port_entry.egr_fec_enc_top_q0q1, CAPI_FEC_LINE);
        chnl_type = (config_info.func_mode==CAPI_MODE_200G) ? 0xF : 
            (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 
            (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.egr_fec_dec) | msbmask(port_entry.egr_fec_dec+1)) : msbmask(port_entry.egr_fec_dec)
            :   (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.egr_fec_enc) | msbmask(port_entry.egr_fec_enc+1)) : msbmask(port_entry.egr_fec_enc);
    }
    if ((prbs_info_ptr->direction == DIR_INGRESS) || (prbs_info_ptr->direction == DIR_BOTH)) {  /* Ingress, line PMON, client PGEN */
        pgen_0_pmon_1 = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 0 : 1;
        phy_info_ptr->base_addr = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? plp_millenio_get_bbaddr_kp4enc(port_entry.igr_fec_enc_top_q0q1, CAPI_FEC_CLIENT) : plp_millenio_get_bbaddr_kp4dec(port_entry.igr_fec_dec_top_q0q1, CAPI_FEC_LINE);
        chnl_type = (config_info.func_mode==CAPI_MODE_200G) ? 0xF : 
            (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 
            (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.igr_fec_enc) | msbmask(port_entry.igr_fec_enc+1)) : msbmask(port_entry.igr_fec_enc)
            :   (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.igr_fec_dec) | msbmask(port_entry.igr_fec_dec+1)) : msbmask(port_entry.igr_fec_dec);
    }

    if (pgen_0_pmon_1) {    /* PMON */
        ERR_FUNC(plp_millenio_chal_kp4_pmon_config_get (phy_info_ptr, chnl_type, &pmon_cfg));
        pmon_cfg.md_pmon_din_inv = (prbs_info_ptr->op.pcfg.rx_invert) ? 1 : 0;
        ERR_FUNC(plp_millenio_chal_kp4_pmon_config_set (phy_info_ptr, chnl_type, &pmon_cfg));
        CAPI_LOG_INFO("KP4 PMON Config Completed @ %s side \r\n", (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? "Client" : "Line");
    } else {    /* PGEN */
        ERR_FUNC(plp_millenio_chal_kp4_pgen_config_get (phy_info_ptr, chnl_type, &pgen_cfg));
        pgen_cfg.md_pgen_dout_inv = (prbs_info_ptr->op.pcfg.tx_invert) ? 1 : 0;
        ERR_FUNC(plp_millenio_chal_kp4_pgen_config_set (phy_info_ptr, chnl_type, &pgen_cfg));
        CAPI_LOG_INFO("KP4 PGEN Config Completed @ %s side \r\n", (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? "Client" : "Line");
    }

    return RR_SUCCESS;
}

return_result_t plp_millenio_kp4_get_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    kp4_pgen_sts_t pgen_sts;
    kp4_pmon_sts_t pmon_sts;
    uint8_t pgen_0_pmon_1 = 0;
    uint8_t chnl_type = 0;

    if (phy_info_ptr->lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \r\n", phy_info_ptr->lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    if ((prbs_info_ptr->ptype != CAPI_PRBS_KP4_LINE) && (prbs_info_ptr->ptype != CAPI_PRBS_KP4_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \r\n", prbs_info_ptr->ptype);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (prbs_info_ptr->ptype == CAPI_PRBS_KP4_LINE) {
        config_info.line_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) {
        config_info.host_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(phy_info_ptr, &config_info));

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* FEC PRBS Gen/Chk Config */
    if ((prbs_info_ptr->direction == DIR_EGRESS) || (prbs_info_ptr->direction == DIR_BOTH)) {   /* Egress, line PGEN, client PMON */
        pgen_0_pmon_1 = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 1 : 0;
        phy_info_ptr->base_addr = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? plp_millenio_get_bbaddr_kp4dec(port_entry.egr_fec_dec_top_q0q1, CAPI_FEC_CLIENT) : plp_millenio_get_bbaddr_kp4enc(port_entry.egr_fec_enc_top_q0q1, CAPI_FEC_LINE);
        chnl_type = (config_info.func_mode==CAPI_MODE_200G) ? 0xF : 
            (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 
            (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.egr_fec_dec) | msbmask(port_entry.egr_fec_dec+1)) : msbmask(port_entry.egr_fec_dec)
            :   (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.egr_fec_enc) | msbmask(port_entry.egr_fec_enc+1)) : msbmask(port_entry.egr_fec_enc);
    }
    if ((prbs_info_ptr->direction == DIR_INGRESS) || (prbs_info_ptr->direction == DIR_BOTH)) {  /* Ingress, line PMON, client PGEN */
        pgen_0_pmon_1 = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 0 : 1;
        phy_info_ptr->base_addr = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? plp_millenio_get_bbaddr_kp4enc(port_entry.igr_fec_enc_top_q0q1, CAPI_FEC_CLIENT) : plp_millenio_get_bbaddr_kp4dec(port_entry.igr_fec_dec_top_q0q1, CAPI_FEC_LINE);
        chnl_type = (config_info.func_mode==CAPI_MODE_200G) ? 0xF : 
            (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 
            (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.igr_fec_enc) | msbmask(port_entry.igr_fec_enc+1)) : msbmask(port_entry.igr_fec_enc)
            :   (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.igr_fec_dec) | msbmask(port_entry.igr_fec_dec+1)) : msbmask(port_entry.igr_fec_dec);
    }

    if (pgen_0_pmon_1) {    /* PMON */
        ERR_FUNC(plp_millenio_chal_kp4_pmon_status_get (phy_info_ptr, chnl_type, &pmon_sts));
        prbs_info_ptr->op.pcfg.rx_invert = pmon_sts.pmon_md_din_inv;
        prbs_info_ptr->op.pcfg.poly.fec_pgen_poly = CAPI_FEC_PRBS_GEN_POLY_58;
    } else {    /* PGEN */
        ERR_FUNC(plp_millenio_chal_kp4_pgen_status_get (phy_info_ptr, chnl_type, &pgen_sts));
        prbs_info_ptr->op.pcfg.tx_invert = pgen_sts.pgen_md_dout_inv;
        prbs_info_ptr->op.pcfg.poly.fec_pgen_poly = CAPI_FEC_PRBS_GEN_POLY_58;
    }

    return RR_SUCCESS;
}

return_result_t plp_millenio_kp4_set_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    uint8_t pgen_0_pmon_1 = 0;
    uint8_t chnl_type = 0;
    capi_enable_t enbl;
    igr_pcs_fec_pgen_bndl_t igr_bndl_cfg;
    egr_pcs_fec_pgen_bndl_t egr_bndl_cfg;
    phy_info_t phy_info;
    capi_chip_info_t chip_info;

    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));
    phy_info.core_ip = CORE_IP_ALL;

    if (phy_info.lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \r\n", phy_info.lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    if ((prbs_info_ptr->ptype != CAPI_PRBS_KP4_LINE) && (prbs_info_ptr->ptype != CAPI_PRBS_KP4_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \r\n", prbs_info_ptr->ptype);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (prbs_info_ptr->ptype == CAPI_PRBS_KP4_LINE) {
        config_info.line_lane.lane_mask = phy_info.lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) {
        config_info.host_lane.lane_mask = phy_info.lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(&phy_info, &config_info));

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* FEC PRBS Gen/Chk Config */
    enbl = (prbs_info_ptr->op.pen.enable) ? CAPI_ENABLE : CAPI_DISABLE;

    if ((prbs_info_ptr->direction == DIR_EGRESS) || (prbs_info_ptr->direction == DIR_BOTH)) {   /* Egress, line PGEN, client PMON */
        pgen_0_pmon_1 = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 1 : 0;
        if (!pgen_0_pmon_1) {   /* PGEN */
            phy_info.base_addr = OCTAL_TOP_REGS;
            plp_millenio_chiptop_get_fec_dec_fwd_cfg (&phy_info, 0, &(egr_bndl_cfg.fec_dec_fwd_en));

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

            /*Find Device revision id:*/
            plp_millenio_capi_get_chip_info(&phy_info, &chip_info);
            if(chip_info.chip_revision != 0xb0)
            {
                /* If Rev Id != B0 and egr_bndl_cfg.fec_dec_fwd_en=1; then set DEC_FWD_DIS when enbl; clear when !enbl */
                if(egr_bndl_cfg.fec_dec_fwd_en)
                {
                    plp_millenio_portcfg_set_fec_dec_fwd_cfg(&phy_info, (uint8_t)DIR_EGRESS, (!enbl));
                }
            }

            ERR_FUNC(plp_millenio_egr_pcs_fec_pgen_am_cfg      (&phy_info, &config_info, &egr_bndl_cfg, enbl));
            ERR_FUNC(plp_millenio_egr_pcs_fec_pgen_clkdata_cfg (&phy_info, &config_info, &egr_bndl_cfg, 0, enbl)); /* KP4 PGEN */
        } else {    /* PMON */
            if (enbl==CAPI_ENABLE) {
                /* Client side FEC Decoder reset */
                /* ERR_FUNC(plp_millenio_capi_rst_egr_fec_dec_drstb_ln_cfg_set(&phy_info, config_info.host_lane.lane_mask, RSTB_ASSERT));    */
                ERR_FUNC(plp_millenio_egr_kp4_pmon_reset_seq (&phy_info, config_info.host_lane.lane_mask, port_entry.egr_fec_dec_top_q0q1, RSTB_ASSERT));
            }
        }

        phy_info.base_addr = (pgen_0_pmon_1) ? plp_millenio_get_bbaddr_kp4dec(port_entry.egr_fec_dec_top_q0q1, CAPI_FEC_CLIENT) : plp_millenio_get_bbaddr_kp4enc(port_entry.egr_fec_enc_top_q0q1, CAPI_FEC_LINE);
        chnl_type = (config_info.func_mode==CAPI_MODE_200G) ? 0xF : 
            (pgen_0_pmon_1) ? 
            (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.egr_fec_dec) | msbmask(port_entry.egr_fec_dec+1)) : msbmask(port_entry.egr_fec_dec)
            :   (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.egr_fec_enc) | msbmask(port_entry.egr_fec_enc+1)) : msbmask(port_entry.egr_fec_enc);
    }

    if ((prbs_info_ptr->direction == DIR_INGRESS) || (prbs_info_ptr->direction == DIR_BOTH)) {  /* Ingress, line PMON, client PGEN */
        pgen_0_pmon_1 = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 0 : 1;
        if (!pgen_0_pmon_1) {   /* PGEN */
            phy_info.base_addr = OCTAL_TOP_REGS;
            phy_info.lane_mask = config_info.line_lane.lane_mask;
            plp_millenio_chiptop_get_fec_dec_fwd_cfg (&phy_info, 1, &(igr_bndl_cfg.fec_dec_fwd_en));
            phy_info.lane_mask = config_info.host_lane.lane_mask;

            igr_bndl_cfg.pcsdmux_quad = port_entry.igr_pcs_dmuxing_q0q1;
            igr_bndl_cfg.pcsdmux_bndl = port_entry.igr_pcs_dmux_ing;
            igr_bndl_cfg.fec_type     = config_info.host_lane.fec_type;
            igr_bndl_cfg.func_mode    = config_info.func_mode;

            /*Find Device revision id:*/
            plp_millenio_capi_get_chip_info(&phy_info, &chip_info);
            if(chip_info.chip_revision != 0xb0)
            {
                /* If Rev Id != B0 and egr_bndl_cfg.fec_dec_fwd_en=1; then set DEC_FWD_DIS when enbl; clear when !enbl */
                if(igr_bndl_cfg.fec_dec_fwd_en)
                {
                    phy_info.lane_mask = config_info.line_lane.lane_mask;
                    plp_millenio_portcfg_set_fec_dec_fwd_cfg(&phy_info, (uint8_t)DIR_INGRESS, !enbl);
                    phy_info.lane_mask = config_info.host_lane.lane_mask;
                }
            }

            ERR_FUNC(plp_millenio_igr_pcs_fec_pgen_am_cfg      (&phy_info, &config_info, &igr_bndl_cfg, enbl));
            ERR_FUNC(plp_millenio_igr_pcs_fec_pgen_clkdata_cfg (&phy_info, &config_info, &igr_bndl_cfg, 0, enbl)); /* KP4 PGEN */
        } else {    /* PMON */
            if (enbl==CAPI_ENABLE) {
                /* Line side FEC Decoder reset */
                /* ERR_FUNC(plp_millenio_capi_rst_igr_fec_dec_drstb_ln_cfg_set(&phy_info, config_info.line_lane.lane_mask, RSTB_ASSERT));    */
                ERR_FUNC(plp_millenio_igr_kp4_pmon_reset_seq (&phy_info, config_info.line_lane.lane_mask, RSTB_ASSERT));
            }
        }

        phy_info.base_addr = (pgen_0_pmon_1) ? plp_millenio_get_bbaddr_kp4dec(port_entry.igr_fec_dec_top_q0q1, CAPI_FEC_LINE) : plp_millenio_get_bbaddr_kp4enc(port_entry.igr_fec_enc_top_q0q1, CAPI_FEC_CLIENT);
        chnl_type = (config_info.func_mode==CAPI_MODE_200G) ? 0xF : 
            (pgen_0_pmon_1) ? 
            (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.igr_fec_dec) | msbmask(port_entry.igr_fec_dec+1)) : msbmask(port_entry.igr_fec_dec)
            :   (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.igr_fec_enc) | msbmask(port_entry.igr_fec_enc+1)) : msbmask(port_entry.igr_fec_enc);
    }

    if (pgen_0_pmon_1) {    /* PMON */
        ERR_FUNC(plp_millenio_chal_kp4_pmon_enable_set (&phy_info, chnl_type, enbl));

        if (enbl==CAPI_ENABLE) {
            if ((prbs_info_ptr->direction == DIR_EGRESS) || (prbs_info_ptr->direction == DIR_BOTH)) {   /* Egress, line PGEN, client PMON */
                /* Client side FEC Decoder reset release */
                /* ERR_FUNC(plp_millenio_capi_rst_egr_fec_dec_drstb_ln_cfg_set(&phy_info, config_info.host_lane.lane_mask, RSTB_DEASSERT));  */
                ERR_FUNC(plp_millenio_egr_kp4_pmon_reset_seq (&phy_info, config_info.host_lane.lane_mask, port_entry.egr_fec_dec_top_q0q1, RSTB_DEASSERT));
            }
            if ((prbs_info_ptr->direction == DIR_INGRESS) || (prbs_info_ptr->direction == DIR_BOTH)) {  /* Ingress, line PMON, client PGEN */
                /* Line side FEC Decoder reset release */
                /* ERR_FUNC(plp_millenio_capi_rst_igr_fec_dec_drstb_ln_cfg_set(&phy_info, config_info.line_lane.lane_mask, RSTB_DEASSERT));  */
                ERR_FUNC(plp_millenio_igr_kp4_pmon_reset_seq (&phy_info, config_info.line_lane.lane_mask, RSTB_DEASSERT));
            }
        }
    } else {    /* PGEN */
        ERR_FUNC(plp_millenio_chal_kp4_pgen_enable_set (&phy_info, chnl_type, enbl));

        /**
          if (enbl==CAPI_ENABLE) {
          srand((unsigned int)time(NULL));
          txpi_ovrd.ppm = rand() % 200 - 100;
          txpi_ovrd.txpi_override_en = 1;
          } else {
          txpi_ovrd.ppm = 0;
          txpi_ovrd.txpi_override_en = 0;
          }
         */

        if ((prbs_info_ptr->direction == DIR_EGRESS) || (prbs_info_ptr->direction == DIR_BOTH)) {   /* Egress, line PGEN, client PMON */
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
        } 

        if ((prbs_info_ptr->direction == DIR_INGRESS) || (prbs_info_ptr->direction == DIR_BOTH)) {  /* Ingress, line PMON, client PGEN */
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
        }
    }

    return RR_SUCCESS;
}

return_result_t plp_millenio_kp4_get_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    uint8_t pgen_0_pmon_1 = 0;
    uint8_t chnl_type = 0;
    capi_enable_t enbl;

    if (phy_info_ptr->lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \r\n", phy_info_ptr->lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    if ((prbs_info_ptr->ptype != CAPI_PRBS_KP4_LINE) && (prbs_info_ptr->ptype != CAPI_PRBS_KP4_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \r\n", prbs_info_ptr->ptype);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (prbs_info_ptr->ptype == CAPI_PRBS_KP4_LINE) {
        config_info.line_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) {
        config_info.host_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(phy_info_ptr, &config_info));

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* FEC PRBS Gen/Chk Config */
    if ((prbs_info_ptr->direction == DIR_EGRESS)) {   /* Egress, line PGEN, client PMON */
        pgen_0_pmon_1 = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 1 : 0;
        phy_info_ptr->base_addr = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? plp_millenio_get_bbaddr_kp4dec(port_entry.egr_fec_dec_top_q0q1, CAPI_FEC_CLIENT) : plp_millenio_get_bbaddr_kp4enc(port_entry.egr_fec_enc_top_q0q1, CAPI_FEC_LINE);
        chnl_type = (config_info.func_mode==CAPI_MODE_200G) ? 0xF : 
            (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 
            (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.egr_fec_dec) | msbmask(port_entry.egr_fec_dec+1)) : msbmask(port_entry.egr_fec_dec)
            :   (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.egr_fec_enc) | msbmask(port_entry.egr_fec_enc+1)) : msbmask(port_entry.egr_fec_enc);
    }
    else if ((prbs_info_ptr->direction == DIR_INGRESS)) {  /* Ingress, line PMON, client PGEN */
        pgen_0_pmon_1 = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 0 : 1;
        phy_info_ptr->base_addr = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? plp_millenio_get_bbaddr_kp4enc(port_entry.igr_fec_enc_top_q0q1, CAPI_FEC_CLIENT) : plp_millenio_get_bbaddr_kp4dec(port_entry.igr_fec_dec_top_q0q1, CAPI_FEC_LINE);
        chnl_type = (config_info.func_mode==CAPI_MODE_200G) ? 0xF : 
            (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 
            (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.igr_fec_enc) | msbmask(port_entry.igr_fec_enc+1)) : msbmask(port_entry.igr_fec_enc)
            :   (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.igr_fec_dec) | msbmask(port_entry.igr_fec_dec+1)) : msbmask(port_entry.igr_fec_dec);
    }

    if (pgen_0_pmon_1) {    /* PMON */
        ERR_FUNC(plp_millenio_chal_kp4_pmon_enable_get (phy_info_ptr, chnl_type, &enbl));
    } else {    /* PGEN */
        ERR_FUNC(plp_millenio_chal_kp4_pgen_enable_get (phy_info_ptr, chnl_type, &enbl));
    }
    prbs_info_ptr->op.pen.enable = enbl;

    return RR_SUCCESS;
}

return_result_t plp_millenio_kp4_prbs_inject_error(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr, capi_prbs_err_inject_t* prbs_err_inj_ptr)
{
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    uint8_t pgen_0_pmon_1 = 0;
    uint8_t chnl_type = 0;
    capi_enable_t enbl;
    uint32_t i = 0;

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (prbs_info_ptr->ptype == CAPI_PRBS_KP4_LINE) {
        config_info.line_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) {
        config_info.host_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(phy_info_ptr, &config_info));

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* FEC PRBS Gen/Chk Config */
    if ((prbs_info_ptr->direction == DIR_EGRESS) || (prbs_info_ptr->direction == DIR_BOTH)) {   /* Egress, line PGEN, client PMON */
        pgen_0_pmon_1 = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 1 : 0;
        phy_info_ptr->base_addr = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? plp_millenio_get_bbaddr_kp4dec(port_entry.egr_fec_dec_top_q0q1, CAPI_FEC_CLIENT) : plp_millenio_get_bbaddr_kp4enc(port_entry.egr_fec_enc_top_q0q1, CAPI_FEC_LINE);
        chnl_type = (config_info.func_mode==CAPI_MODE_200G) ? 0xF : 
            (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 
            (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.egr_fec_dec) | msbmask(port_entry.egr_fec_dec+1)) : msbmask(port_entry.egr_fec_dec)
            :   (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.egr_fec_enc) | msbmask(port_entry.egr_fec_enc+1)) : msbmask(port_entry.egr_fec_enc);
    }

    if ((prbs_info_ptr->direction == DIR_INGRESS) || (prbs_info_ptr->direction == DIR_BOTH)) {  /* Ingress, line PMON, client PGEN */
        pgen_0_pmon_1 = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 0 : 1;
        phy_info_ptr->base_addr = (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? plp_millenio_get_bbaddr_kp4enc(port_entry.igr_fec_enc_top_q0q1, CAPI_FEC_CLIENT) : plp_millenio_get_bbaddr_kp4dec(port_entry.igr_fec_dec_top_q0q1, CAPI_FEC_LINE);
        chnl_type = (config_info.func_mode==CAPI_MODE_200G) ? 0xF : 
            (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ? 
            (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.igr_fec_enc) | msbmask(port_entry.igr_fec_enc+1)) : msbmask(port_entry.igr_fec_enc)
            :   (config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.igr_fec_dec) | msbmask(port_entry.igr_fec_dec+1)) : msbmask(port_entry.igr_fec_dec);
    }

    if (!pgen_0_pmon_1) {   /* PGEN */
        ERR_FUNC(plp_millenio_chal_kp4_pgen_enable_get (phy_info_ptr, chnl_type, &enbl));
        if (enbl == CAPI_DISABLE) {
            CAPI_LOG_ERROR("PGEN not enabled; can't use error injection. \r\n");
            return RR_ERROR_FEATURE_NOT_SUPPORTED;
        }

        if (prbs_err_inj_ptr->enable == CAPI_ENABLE) {
            for (i=0; i< prbs_err_inj_ptr->inject_err_num; i++) {
                ERR_FUNC(plp_millenio_chal_kp4_pgen_errinsrt_set (phy_info_ptr, chnl_type, KP4_FEC_PGEN_SINGERR_LSB_ONLY));
            }
        } else {
            ERR_FUNC(plp_millenio_chal_kp4_pgen_errinsrt_set (phy_info_ptr, chnl_type, KP4_FEC_PGEN_NO_ERRINSRT));
        }
    } else {    /* PMON */
        CAPI_LOG_ERROR("PMON selected; can't use error injection. \r\n");
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }

    return RR_SUCCESS;
}

return_result_t plp_millenio_kp4_get_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_status_t* prbs_st_ptr)
{
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    uint8_t chnl_type = 0;
    kp4_pmon_sts_t pmon_sts;
    kp4_pmon_berr_sts_t pmon_berr_sts;

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (prbs_st_ptr->prbs_type == CAPI_PRBS_KP4_LINE) {
        config_info.line_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (prbs_st_ptr->prbs_type == CAPI_PRBS_KP4_CLIENT) {
        config_info.host_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(phy_info_ptr, &config_info));

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* FEC PRBS Chk Status */
    phy_info_ptr->base_addr = (prbs_st_ptr->prbs_type == CAPI_PRBS_KP4_CLIENT) ? plp_millenio_get_bbaddr_kp4dec(port_entry.egr_fec_dec_top_q0q1, CAPI_FEC_CLIENT) : plp_millenio_get_bbaddr_kp4dec(port_entry.igr_fec_dec_top_q0q1, CAPI_FEC_LINE);
    chnl_type = (config_info.func_mode==CAPI_MODE_200G) ? 0xF : 
        (prbs_st_ptr->prbs_type == CAPI_PRBS_KP4_CLIENT) ? 
        ((config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.egr_fec_dec) | msbmask(port_entry.egr_fec_dec+1)) : msbmask(port_entry.egr_fec_dec)) :
        ((config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.igr_fec_dec) | msbmask(port_entry.igr_fec_dec+1)) : msbmask(port_entry.igr_fec_dec));

    plp_millenio_util_memset((void*)&pmon_sts, 0, sizeof(kp4_pmon_sts_t));
    ERR_FUNC(plp_millenio_chal_kp4_pmon_status_get (phy_info_ptr, chnl_type, &pmon_sts));
    ERR_FUNC(plp_millenio_chal_kp4_pmon_berr_status_get (phy_info_ptr, chnl_type, &pmon_berr_sts));

    prbs_st_ptr->lock = pmon_sts.pmon_md_lock_f;
    prbs_st_ptr->lock_loss = pmon_sts.pmon_lol_irq;
    prbs_st_ptr->err.ml_err.lsb_err = (pmon_berr_sts.pmon_md_berr_oflow_odd)  ? 0xFFFFFFFF : ((uint32_t) pmon_berr_sts.pmon_md_berr_even);
    prbs_st_ptr->err.ml_err.msb_err = (pmon_berr_sts.pmon_md_berr_oflow_even) ? 0xFFFFFFFF : ((uint32_t) pmon_berr_sts.pmon_md_berr_odd);

    return RR_SUCCESS;
}

return_result_t plp_millenio_kp4_clear_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_type_t ptype)
{
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    uint8_t chnl_type = 0;

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (ptype == CAPI_PRBS_KP4_LINE) {
        config_info.line_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (ptype == CAPI_PRBS_KP4_CLIENT) {
        config_info.host_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(phy_info_ptr, &config_info));

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* FEC PRBS Chk Status */
    phy_info_ptr->base_addr = (ptype == CAPI_PRBS_KP4_CLIENT) ? plp_millenio_get_bbaddr_kp4dec(port_entry.egr_fec_dec_top_q0q1, CAPI_FEC_CLIENT) : plp_millenio_get_bbaddr_kp4dec(port_entry.igr_fec_dec_top_q0q1, CAPI_FEC_LINE);
    chnl_type = (config_info.func_mode==CAPI_MODE_200G) ? 0xF : 
        (ptype == CAPI_PRBS_KP4_CLIENT) ? 
        ((config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.egr_fec_dec) | msbmask(port_entry.egr_fec_dec+1)) : msbmask(port_entry.egr_fec_dec)) :
        ((config_info.func_mode==CAPI_MODE_100G) ? (msbmask(port_entry.igr_fec_dec) | msbmask(port_entry.igr_fec_dec+1)) : msbmask(port_entry.igr_fec_dec));

    ERR_FUNC(plp_millenio_chal_kp4_pmon_status_clr (phy_info_ptr, chnl_type));
    ERR_FUNC(plp_millenio_chal_kp4_pmon_berr_status_clr (phy_info_ptr, chnl_type));

    return (RR_SUCCESS);
}


return_result_t plp_millenio_kp4_set_deterrinj_config (capi_phy_info_t* phy_info_ptr, kp4_fec_deterr_cfg_t* kp4_fec_deterr_cfg_ptr)
{
    return_result_t ret_val = RR_SUCCESS;
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    uint8_t fec_bndl, fec_quad;
    capi_fec_type_t fec_type;
    uint8_t count, count_bndl;
    capi_phy_info_t capi_phy;

    if (phy_info_ptr->lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \r\n", phy_info_ptr->lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    if ((kp4_fec_deterr_cfg_ptr->fec_mode != CAPI_FEC_LINE) && (kp4_fec_deterr_cfg_ptr->fec_mode != CAPI_FEC_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \r\n", kp4_fec_deterr_cfg_ptr->fec_mode);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memcpy((void*)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.core_ip = CORE_IP_ALL;

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (kp4_fec_deterr_cfg_ptr->fec_mode == CAPI_FEC_LINE) {
        config_info.line_lane.lane_mask = capi_phy.lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else {    /* if (kp4_fec_deterr_cfg_ptr->fec_mode == CAPI_FEC_CLIENT)  */
        config_info.host_lane.lane_mask = capi_phy.lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(&capi_phy, &config_info));

    if (kp4_fec_deterr_cfg_ptr->fec_mode == CAPI_FEC_LINE) {
        fec_type  = config_info.line_lane.fec_type;
    } else {    /* if (kp4_fec_deterr_cfg_ptr->fec_mode == CAPI_FEC_CLIENT)  */
        fec_type  = config_info.host_lane.fec_type;
    }
    if ((fec_type != CAPI_FEC_TYPE_RS528) && (fec_type != CAPI_FEC_TYPE_RS544) && (fec_type != CAPI_FEC_TYPE_RS544_BRLNT)) {
        CAPI_LOG_ERROR("Feature Not Supported since no FEC protocol. FEC Type = %d \n", fec_type);
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }

    if ((config_info.func_mode != CAPI_MODE_200G) && (config_info.func_mode != CAPI_MODE_100G) && (config_info.func_mode != CAPI_MODE_50G)) {
        CAPI_LOG_ERROR("Feature Not Supported for functional mode = %d \n", config_info.func_mode);
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    if (kp4_fec_deterr_cfg_ptr->fec_mode == CAPI_FEC_LINE) {
        fec_bndl = port_entry.igr_fec_dec;
        fec_quad = port_entry.igr_fec_dec_top_q0q1;
    } else {    /* if (kp4_fec_deterr_cfg_ptr->fec_mode == CAPI_FEC_CLIENT) */
        fec_bndl = port_entry.egr_fec_dec;
        fec_quad = port_entry.egr_fec_dec_top_q0q1;
    }

    /* Col Idx and Bit Mask Config for 2 columns of 80-bits each - 8 symbols each */
    for (count=0; count<4; count++) {
        if ((config_info.func_mode == CAPI_MODE_50G) && (count>0)) continue;    /* @50G:  To use only 50g bndl 0; rest 1..3 disregarded */
        if ((config_info.func_mode == CAPI_MODE_100G) && (count>1)) continue;   /* @100G: To use only 50g bndl 0..1; rest 2..3 disregarded */
        /* @200G: To use all 50g bndl 0..3 */

        count_bndl = fec_bndl + count;
        if (kp4_fec_deterr_cfg_ptr->first_col_cfg[count].mask_col_idx >= kp4_fec_deterr_cfg_ptr->second_col_cfg[count].mask_col_idx) {
            CAPI_LOG_ERROR("Bndl %d -- Column mask index for first col %d should be less than that for second col %d. \n", count_bndl, kp4_fec_deterr_cfg_ptr->first_col_cfg[count].mask_col_idx, kp4_fec_deterr_cfg_ptr->second_col_cfg[count].mask_col_idx);
            return RR_ERROR_WRONG_INPUT_VALUE;
        }

        /* Max Frame config */
        capi_phy.base_addr = plp_millenio_get_bbaddr_kpr4dec(fec_quad, count_bndl, kp4_fec_deterr_cfg_ptr->fec_mode);
        ERR_FUNC(plp_millenio_kpr4fec_dec_deterr_max_frame_config_set (&capi_phy, &(kp4_fec_deterr_cfg_ptr->max_frame)));

        /* First Column BitMask config */
        if ((ret_val = plp_millenio_kpr4fec_dec_deterr_inj_1stcol_config_set (&capi_phy, (fecdec_deterr_mask_cfg_t*) &(kp4_fec_deterr_cfg_ptr->first_col_cfg[count]), config_info.func_mode, fec_type)) != RR_SUCCESS) {
            CAPI_LOG_ERROR("plp_millenio_kpr4fec_dec_deterr_inj_1stcol_config_set call failed for bndl=%d on side=%d \n", count_bndl, kp4_fec_deterr_cfg_ptr->fec_mode);
            return ret_val;
        }

        /* Second Column BitMask config */
        if ((ret_val = plp_millenio_kpr4fec_dec_deterr_inj_2ndcol_config_set (&capi_phy, (fecdec_deterr_mask_cfg_t*) &(kp4_fec_deterr_cfg_ptr->second_col_cfg[count]), config_info.func_mode, fec_type)) != RR_SUCCESS) {
            CAPI_LOG_ERROR("plp_millenio_kpr4fec_dec_deterr_inj_2ndcol_config_set call failed for bndl=%d on side=%d \n", count_bndl, kp4_fec_deterr_cfg_ptr->fec_mode);
            return ret_val;
        }
    }

    return ret_val;
}

return_result_t plp_millenio_kp4_get_deterrinj_start (capi_phy_info_t* phy_info_ptr, capi_fec_mode_t* fec_mode_ptr)
{
    capi_config_info_t config_info;
    capi_port_entry_t port_entry;
    uint8_t fec_bndl, fec_quad;
    capi_fec_type_t fec_type;
    capi_phy_info_t capi_phy;

    if (phy_info_ptr->lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \r\n", phy_info_ptr->lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    plp_millenio_util_memcpy((void*)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.core_ip = CORE_IP_ALL;

    if ((*fec_mode_ptr != CAPI_FEC_LINE) && (*fec_mode_ptr != CAPI_FEC_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \r\n", *fec_mode_ptr);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (*fec_mode_ptr == CAPI_FEC_LINE) {
        config_info.line_lane.lane_mask = capi_phy.lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else {    /* if (kp4_fec_deterr_cfg_ptr->fec_mode == CAPI_FEC_CLIENT)  */
        config_info.host_lane.lane_mask = capi_phy.lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(&capi_phy, &config_info));

    if (*fec_mode_ptr == CAPI_FEC_LINE) {
        fec_type  = config_info.line_lane.fec_type;
    } else {    /* if (kp4_fec_deterr_cfg_ptr->fec_mode == CAPI_FEC_CLIENT)  */
        fec_type  = config_info.host_lane.fec_type;
    }
    if ((fec_type != CAPI_FEC_TYPE_RS528) && (fec_type != CAPI_FEC_TYPE_RS544) && (fec_type != CAPI_FEC_TYPE_RS544_BRLNT)) {
        CAPI_LOG_ERROR("Feature Not Supported since no FEC protocol. FEC Type = %d \n", fec_type);
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }

    if ((config_info.func_mode != CAPI_MODE_200G) && (config_info.func_mode != CAPI_MODE_100G) && (config_info.func_mode != CAPI_MODE_50G)) {
        CAPI_LOG_ERROR("Feature Not Supported for functional mode = %d \n", config_info.func_mode);
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }

    plp_millenio_util_memset(&port_entry, 0, sizeof(capi_port_entry_t));
    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port_entry) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input paramter to get multi port entries. %d \r\n", port_entry.port_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    if (*fec_mode_ptr == CAPI_FEC_LINE) {
        fec_bndl = port_entry.igr_fec_dec;
        fec_quad = port_entry.igr_fec_dec_top_q0q1;
    } else {    /* if (kp4_fec_deterr_cfg_ptr->fec_mode == CAPI_FEC_CLIENT) */
        fec_bndl = port_entry.egr_fec_dec;
        fec_quad = port_entry.egr_fec_dec_top_q0q1;
    }

    /* kick start error inject based on configuration previously done */
    capi_phy.base_addr = plp_millenio_get_bbaddr_kpr4dec(fec_quad, fec_bndl, *fec_mode_ptr);
    ERR_FUNC(plp_millenio_kpr4fec_dec_deterr_inj_start (&capi_phy));

    return RR_SUCCESS;
}


void plp_millenio_fec_deterr_update_biterr_mask (kp4_fec_deterr_mask_cfg_t* cfg_ptr, uint8_t symbl_idx, uint16_t* biterr_mask_ptr)
{
    switch (symbl_idx) {
        case 0:     /* 0..9 */
            cfg_ptr->mask_0     |= (*biterr_mask_ptr & 0x3FF);       /* 10-bits to 0..9 location */
            break;
        case 1:     /* 10..19 */
            cfg_ptr->mask_0     |= (*biterr_mask_ptr & 0x3F)<<10;    /* lsb 6-bits to 10..15 location */
            cfg_ptr->mask_1     |= (*biterr_mask_ptr & 0x3C0)>>6;    /* msb 4-bits to 0..3 location */
            break;
        case 2:     /* 20..29 */
            cfg_ptr->mask_1     |= (*biterr_mask_ptr & 0x3FF)<<4;    /* 10-bits to 4..13 location */
            break;
        case 3:     /* 30..39 */
            cfg_ptr->mask_1     |= (*biterr_mask_ptr & 0x3)<<14;     /* lsb 2-bits to 14..15 location */
            cfg_ptr->mask_2     |= (*biterr_mask_ptr & 0x3FC)>>2;    /* msb 8-bits to 0..7 location */
            break;
        case 4:     /* 40..49 */
            cfg_ptr->mask_2     |= (*biterr_mask_ptr & 0xFF)<<8;     /* lsb 8-bits to 8..15 location */
            cfg_ptr->mask_3     |= (*biterr_mask_ptr & 0x300)>>8;    /* msb 2-bits to 0..1 location */
            break;
        case 5:     /* 50..59 */
            cfg_ptr->mask_3     |= (*biterr_mask_ptr & 0x3FF)<<2;    /* 10-bits to 2..11 location */
            break;
        case 6:     /* 60..69 */
            cfg_ptr->mask_3     |= (*biterr_mask_ptr & 0xF)<<12;     /* lsb 4-bits to 12..15 location */
            cfg_ptr->mask_4     |= (*biterr_mask_ptr & 0x3F0)>>4;    /* msb 6-bits to 0..5 location */
            break;
        default:    /* 70..79 */
            cfg_ptr->mask_4     |= (*biterr_mask_ptr & 0x3FF)<<6;   /* 10-bits to 6..15 location */
    }
}


return_result_t plp_millenio_kp4_config_deterr_inject (capi_phy_info_t* phy_info_ptr, kp4_fec_deterr_config_t* fec_deterr_config_ptr)
{
    capi_config_info_t config_info;
    capi_fec_type_t fec_type;
    capi_phy_info_t capi_phy;
    kp4_fec_deterr_cfg_t deterr_cfg;
    uint16_t symbl_err_per_cw;               
    uint16_t biterr_mask_per_symbl;         
    uint8_t idx_lo, idx_hi, symbl_err_mask;
    uint8_t count, symbl, symbl_mask, bndl, col;
    uint16_t symbl_err_cnt[4][2], symbl_err;

    if (phy_info_ptr->lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \r\n", phy_info_ptr->lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    plp_millenio_util_memcpy((void*)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.core_ip = CORE_IP_ALL;

    if ((fec_deterr_config_ptr->fec_mode != CAPI_FEC_LINE) && (fec_deterr_config_ptr->fec_mode != CAPI_FEC_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \r\n", fec_deterr_config_ptr->fec_mode);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (fec_deterr_config_ptr->fec_mode == CAPI_FEC_LINE) {
        config_info.line_lane.lane_mask = capi_phy.lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else {    /* if (fec_deterr_config_ptr->fec_mode == CAPI_FEC_CLIENT)  */
        config_info.host_lane.lane_mask = capi_phy.lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }
    ERR_FUNC(plp_millenio_capi_get_config(&capi_phy, &config_info));

    if (fec_deterr_config_ptr->fec_mode == CAPI_FEC_LINE) {
        fec_type  = config_info.line_lane.fec_type;
    } else {    /* if (fec_deterr_config_ptr->fec_mode == CAPI_FEC_CLIENT)  */
        fec_type  = config_info.host_lane.fec_type;
    }
    if ((fec_type != CAPI_FEC_TYPE_RS528) && (fec_type != CAPI_FEC_TYPE_RS544) && (fec_type != CAPI_FEC_TYPE_RS544_BRLNT)) {
        CAPI_LOG_ERROR("Feature Not Supported since no FEC protocol. FEC Type = %d \n", fec_type);
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }


    /* symbol error per CW */
    srand((unsigned int)time(0));
    if (fec_type == CAPI_FEC_TYPE_RS528) {  
        if (fec_deterr_config_ptr->err_type == CAPI_FEC_DETERR_TYPE_UNCORR) {
            /* coverity[dont_call] */
            symbl_err_per_cw = (uint16_t)(rand() % 9) + 8;    /* 8..16 randomly selected */
        } else {    /* if (fec_deterr_config_ptr->err_type == CAPI_FEC_DETERR_TYPE_CORR) */
            symbl_err_per_cw = (fec_deterr_config_ptr->symbl_err_per_cw > 7) ? 7 : fec_deterr_config_ptr->symbl_err_per_cw;   /* saturating to 7 for correctable error */
            if (fec_deterr_config_ptr->symbl_err_mode == CAPI_FEC_DETERR_SYMBLERR_MODE_DYNAMIC) {
                /* coverity[dont_call] */
                symbl_err_per_cw = (uint16_t)(rand() % 7) + 1;  /* 1..7 randomply selected */
            }
        }
    } else {    /* if (fec_type == CAPI_FEC_TYPE_RS544*) */
        if (fec_deterr_config_ptr->err_type == CAPI_FEC_DETERR_TYPE_UNCORR) {
            symbl_err_per_cw = 16;    /* max=16 */
        } else {    /* if (fec_deterr_config_ptr->err_type == CAPI_FEC_DETERR_TYPE_CORR) */
            symbl_err_per_cw = (fec_deterr_config_ptr->symbl_err_per_cw > 15) ? 15 : fec_deterr_config_ptr->symbl_err_per_cw;   /* saturating to 15 for correctable error */
            if (fec_deterr_config_ptr->symbl_err_mode == CAPI_FEC_DETERR_SYMBLERR_MODE_DYNAMIC) {
                /* coverity[dont_call] */
                symbl_err_per_cw = (uint16_t)(rand() % 15) + 1;  /* 1..15 randomply selected */
            }
        }
    }
    fec_deterr_config_ptr->symbl_err_per_cw = symbl_err_per_cw;

    symbl_err_mask = 0x0;
    symbl_err = symbl_err_per_cw;
    for (bndl=0; bndl<4; bndl++) {
        symbl_err_mask |= msbmask(bndl);
        for (col=0; col<2; col++) {
            symbl_err_cnt[bndl][col] = 0;
            if (!symbl_err) continue;
            if (fec_deterr_config_ptr->bndl_sel & ~symbl_err_mask) {  
                srand((unsigned int)time(0));
                /* coverity[dont_call] */
                symbl_err_cnt[bndl][col] = (uint16_t) (rand() % ((symbl_err>>1)+1));
                symbl_err -= symbl_err_cnt[bndl][col];
            } else {
                symbl_err_cnt[bndl][col] = symbl_err;
                symbl_err = 0;
            }
        }
    }

    /* Bit Error Mask per Symbol */
    srand((unsigned int)time(0));
    if (fec_deterr_config_ptr->bit_mask_mode == CAPI_FEC_DETERR_BITMASK_MODE_DYNAMIC) {
        /* coverity[dont_call] */
        biterr_mask_per_symbl = (uint16_t)(rand() % 1023) + 1; /* 0x1..0x3FF randomly selected */
    } else {    /* if (fec_deterr_config_ptr->bit_mask_mode == CAPI_FEC_DETERR_BITMASK_MODE_STATIC) */
        biterr_mask_per_symbl = (fec_deterr_config_ptr->biterr_mask_per_symbl > 0x3FF) ? 0x3FF : fec_deterr_config_ptr->biterr_mask_per_symbl;  /* saturating at 0x3FF */
    }
    fec_deterr_config_ptr->biterr_mask_per_symbl = biterr_mask_per_symbl;

    /* Populating the error injection config structure */
    plp_millenio_util_memset((void*)&deterr_cfg, 0, sizeof(kp4_fec_deterr_cfg_t));
    deterr_cfg.fec_mode = fec_deterr_config_ptr->fec_mode;
    deterr_cfg.max_frame = fec_deterr_config_ptr->cw_err_count;

    /* Selecting column index for error injection */
    srand((unsigned int)time(0));
    if (fec_type == CAPI_FEC_TYPE_RS528) {  
        /* coverity[dont_call] */
        idx_lo = (config_info.func_mode == CAPI_MODE_50G) ? (rand() % MAX_COL_IDX_50G_RS528) : (rand() % MAX_COL_IDX_100G_RS528);
        srand((unsigned int)time(0));
        /* coverity[dont_call] */
        idx_hi = (config_info.func_mode == CAPI_MODE_50G) ? (rand() % (MAX_COL_IDX_50G_RS528-idx_lo)) + 1 : (rand() % (MAX_COL_IDX_100G_RS528 - idx_lo)) + 1;
    } else {    /* if (fec_type == CAPI_FEC_TYPE_RS544*) */
        /* coverity[dont_call] */
        idx_lo = (config_info.func_mode == CAPI_MODE_50G) ? (rand() % MAX_COL_IDX_50G_RS544) : (rand() % MAX_COL_IDX_100G_RS544);
        srand((unsigned int)time(0));
        /* coverity[dont_call] */
        idx_hi = (config_info.func_mode == CAPI_MODE_50G) ? (rand() % (MAX_COL_IDX_50G_RS544-idx_lo)) + 1 : (rand() % (MAX_COL_IDX_100G_RS544 - idx_lo)) + 1;
    }
    idx_hi += idx_lo;

    for (bndl=0; bndl<4; bndl++) {
        if ((config_info.func_mode == CAPI_MODE_50G) && (bndl>0))   continue;
        if ((config_info.func_mode == CAPI_MODE_100G) && (bndl>1))   continue;

        deterr_cfg.first_col_cfg[bndl].mask_col_idx = idx_lo;
        deterr_cfg.second_col_cfg[bndl].mask_col_idx = idx_hi;

        if (fec_deterr_config_ptr->bndl_sel & msbmask(bndl)) {  
            for (col=0; col<2; col++) {
                count=0;
                symbl_mask=0;
                while ((count<8) && (count<symbl_err_cnt[bndl][col])) {    
                    do {
                        srand((unsigned int)time(0));
                        /* coverity[dont_call] */
                        symbl = (rand() % 8);
                    } while (symbl_mask & msbmask(symbl));
                    symbl_mask |= msbmask(symbl);
                    if (!col)
                        plp_millenio_fec_deterr_update_biterr_mask (&(deterr_cfg.first_col_cfg[bndl]), symbl, &biterr_mask_per_symbl);
                    else
                        plp_millenio_fec_deterr_update_biterr_mask (&(deterr_cfg.second_col_cfg[bndl]), symbl, &biterr_mask_per_symbl);
                    count++;
                } 
            }
        }
    }

    /* FEC Decoder Deterministic Error Injection Config */
    ERR_FUNC(plp_millenio_kp4_set_deterrinj_config (&capi_phy, &deterr_cfg));

    /* Deterministic Error Injection Start */
    ERR_FUNC(plp_millenio_kp4_get_deterrinj_start (&capi_phy, &(fec_deterr_config_ptr->fec_mode)));

    return RR_SUCCESS;
}

