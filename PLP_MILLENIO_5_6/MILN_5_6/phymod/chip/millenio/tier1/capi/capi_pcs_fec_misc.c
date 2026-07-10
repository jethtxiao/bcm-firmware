/**
 *
 * @file    capi_pcs_fec_misc.c
 * @author  Firmware Team
 * @date    02/01/2017
 * @version 1.0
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

#include "regs_common.h"
#include "capi_cmd_intf.h"
#include "capi_log.h"
#include "capi_rst.h"
#include "common/srds_api_err_code.h"
#include "capi.h"
#include "common_util.h"
#include "capi_lw.h"
#include "capi_pcs_common.h"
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
 * @brief       plp_millenio_egr_pcs_fec_pgen_am_cfg (phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_kp4_pgen_bndl_t* bndl_cfg_ptr, capi_enable_t enable)
 * @details     AM gen configurations for PCS pattgen / KP4 pgen on egress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   config_info_ptr: Contains all relevant configurations for traffic bundle
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @param[in]   enable: 0 for disable; otherwise enable
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_egr_pcs_fec_pgen_am_cfg (phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_enable_t enable)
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

    switch(config_info_ptr->func_mode) {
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
            am_gap_oval_cnfg    = (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_PCS) ? AM_INTERVAL_50GC : AM_INTERVAL_50GE;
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
    premux_rd_ctrl_lanesel_cnfg_mask  = (config_info_ptr->func_mode==CAPI_MODE_200G) ? 0xF : 
        (config_info_ptr->func_mode==CAPI_MODE_100G) ? (msbmask(bndl) | msbmask(bndl+1)) : msbmask(bndl);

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
 * @brief       plp_millenio_igr_pcs_fec_pgen_am_cfg (phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_enable_t enable)
 * @details     AM gen configurations for PCS pattgen / KP4 pgen on ingress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   config_info_ptr: Contains all relevant configurations for traffic bundle
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @param[in]   enable: 0 for disable; otherwise enable
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_igr_pcs_fec_pgen_am_cfg (phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, capi_enable_t enable)
{
    pcsdmux_bndl_buswidth_sel_cnfg_t pcsdmux_bndl_buswidth_sel_cnfg_bndl;
    pcsdmux_bndl_dpen_cnfg_t pcsdmux_bndl_cnfg;
    uint8_t am_cycle_oval_cnfg;
    uint32_t am_gap_oval_cnfg;
    uint8_t bndl, bndl_mask;
    uint8_t on_off_cnfg = (enable == CAPI_ENABLE) ? 1 : 0;

    plp_millenio_util_memset ((void*) &pcsdmux_bndl_buswidth_sel_cnfg_bndl, 0, sizeof(pcsdmux_bndl_buswidth_sel_cnfg_t));
    pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_ovrd_cnfg = on_off_cnfg;

    plp_millenio_util_memset ((void*) &pcsdmux_bndl_cnfg, 0, sizeof(pcsdmux_bndl_dpen_cnfg_t));
    pcsdmux_bndl_cnfg.bndl_am_drop_en_ovrd_cnfg         = on_off_cnfg;
    pcsdmux_bndl_cnfg.bndl_scram_en_ovrd_cnfg           = (config_info_ptr->func_mode != CAPI_MODE_200G) ? on_off_cnfg : 0;
    pcsdmux_bndl_cnfg.bndl_aminsrt_en_ovrd_cnfg         = (config_info_ptr->func_mode != CAPI_MODE_200G) ? on_off_cnfg : 0;
    pcsdmux_bndl_cnfg.bndl_rdengen_en_ovrd_cnfg         = on_off_cnfg;
    pcsdmux_bndl_cnfg.bndl_rdengen_rdsel_ovrd_cnfg      = on_off_cnfg;

    pcsdmux_bndl_cnfg.bndl_am_drop_en_oval_cnfg         = on_off_cnfg;
    pcsdmux_bndl_cnfg.bndl_scram_en_oval_cnfg           = (config_info_ptr->func_mode != CAPI_MODE_200G) ? on_off_cnfg : 0;
    pcsdmux_bndl_cnfg.bndl_aminsrt_en_oval_cnfg         = (config_info_ptr->func_mode != CAPI_MODE_200G) ? on_off_cnfg : 0;
    pcsdmux_bndl_cnfg.bndl_rdengen_en_oval_cnfg         = on_off_cnfg;
    pcsdmux_bndl_cnfg.bndl_rdengen_rdsel_oval_cnfg      = bndl_cfg_ptr->pcsdmux_bndl;

    switch(config_info_ptr->func_mode) {
        case CAPI_MODE_200G:
            am_cycle_oval_cnfg  = AM_CYCLE_200G;
            am_gap_oval_cnfg    = AM_INTERVAL_200G;
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x2;  /* Use 2xbndl of 100G */
            break;
        case CAPI_MODE_100G:
            am_cycle_oval_cnfg  = AM_CYCLE_100G;
            am_gap_oval_cnfg    = AM_INTERVAL_100G;
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x2;
            break;
        case CAPI_MODE_50G:
            am_cycle_oval_cnfg  = AM_CYCLE_50GE;
            am_gap_oval_cnfg    = (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_PCS) ? AM_INTERVAL_50GC : AM_INTERVAL_50GE; 
            pcsdmux_bndl_buswidth_sel_cnfg_bndl.pcsdmux_bndl_buswidth_sel_oval_cnfg = 0x1;
            break;
        default:
            return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }
    pcsdmux_bndl_cnfg.bndl_rdengen_am_cycle_ovrd_cnfg   = on_off_cnfg;
    pcsdmux_bndl_cnfg.bndl_rdengen_am_cycle_oval_cnfg   = (on_off_cnfg) ? am_cycle_oval_cnfg : 0; 
    pcsdmux_bndl_cnfg.bndl_rdengen_am_gap_ovrd_cnfg     = (on_off_cnfg && (bndl_cfg_ptr->pcsdmux_bndl == 2)) ? 1 : 0;
    pcsdmux_bndl_cnfg.bndl_rdengen_am_gap_oval_cnfg     = (on_off_cnfg && (bndl_cfg_ptr->pcsdmux_bndl == 2)) ? am_gap_oval_cnfg : 0; 

    bndl_mask = msbmask(bndl_cfg_ptr->pcsdmux_bndl);
    bndl_mask |= (config_info_ptr->func_mode == CAPI_MODE_200G) ? 0xF : (config_info_ptr->func_mode == CAPI_MODE_100G) ? msbmask(bndl_cfg_ptr->pcsdmux_bndl+1) : 0;
    pcsdmux_bndl_cnfg.bndl_mask = bndl_mask;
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
 * @brief       plp_millenio_egr_pcs_fec_pgen_clkdata_cfg (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t pcs_patt_mode, uint8_t enable)
 * @details     Clk/Data ovrd configurations for PCS pattgen / KP4 pgen on egress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   config_info_ptr: Contains all relevant configurations for traffic bundle
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @param[in]   pcs_patt_mode: 0 for kp4 pgen; otherwise pcs pattgen
 * @param[in]   enable: 0 for disable; otherwise enable
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_egr_pcs_fec_pgen_clkdata_cfg (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t pcs_patt_mode, uint8_t enable)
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
    rdctrl_bndl_mask |= (config_info_ptr->func_mode==CAPI_MODE_200G) ? 0xF : ((config_info_ptr->func_mode==CAPI_MODE_100G) ? msbmask(bndl_cfg_ptr->premux_rdctrl_bndl+1) : 0);
    premux_bndl_mask = msbmask(bndl_cfg_ptr->premux_bndl);
    premux_bndl_mask |= (config_info_ptr->func_mode==CAPI_MODE_200G) ? 0xF : ((config_info_ptr->func_mode==CAPI_MODE_100G) ? msbmask(bndl_cfg_ptr->premux_bndl+1) : 0);
    postmux_bndl_mask = msbmask(bndl_cfg_ptr->postmux_bndl);
    postmux_bndl_mask |= (config_info_ptr->func_mode==CAPI_MODE_200G) ? 0xF : ((config_info_ptr->func_mode==CAPI_MODE_100G) ? msbmask(bndl_cfg_ptr->postmux_bndl+1) : 0);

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
        ERR_FUNC(plp_millenio_chal_clkovrd_muxswitch_clk66_muxsel (&phy_info, bndl_mask, config_info_ptr->func_mode, enable));

        /* PREMUX_0 Clk66 programming */
        ERR_FUNC(plp_millenio_chal_clkovrd_premux_clk66_enable (&phy_info, 0, bndl_mask, enable));

        /* Data-Mux @ MUX-SWITCH for PREMUX_0 to POSTMUX within same QUAD */
        if ((bndl_num == 2) || (config_info_ptr->func_mode==CAPI_MODE_200G)) {   /* Only for Bundle-2 or 200g */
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
                if (config_info_ptr->func_mode != CAPI_MODE_200G)
                    premux_afifo_cfg.bndl_wdmux_oval = ((bndl%2) && (config_info_ptr->func_mode==CAPI_MODE_100G)) ? 0x2 : 0x3; /* shifted by 1 for bits 2..1 */
            }
            ERR_FUNC(plp_millenio_chal_premux_afifo_block_cnfg_set((&phy_info), (premux_bndl_t) bndl, &premux_afifo_cfg));
        }
    }

    /* POSTMUX bundle proc - scram / am_insrt */
    phy_info.base_addr = (bndl_cfg_ptr->postmux_quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
    if (config_info_ptr->func_mode != CAPI_MODE_200G) {
        plp_millenio_util_memset((void*)&postmux_cfg, 0, sizeof(postmux_block_en_cnfg_t));
        postmux_cfg.bndl_scrm_en_ovrd_val_cnfg   = enable;
        postmux_cfg.bndl_scrm_en_ovrd_en_cnfg    = enable;
        postmux_cfg.bndl_am_ins_en_ovrd_val_cnfg = enable;
        postmux_cfg.bndl_am_ins_en_ovrd_en_cnfg  = enable;
        ERR_FUNC(plp_millenio_chal_postmux_block_en_cnfg_set((&phy_info), (postmux_bndl_t) bndl_cfg_ptr->postmux_bndl, &postmux_cfg));
    }

    /* POSTMUX pattgen enable */
    if (pcs_patt_mode) {
        for (bndl=0; bndl<4; bndl++) {
            if (postmux_bndl_mask & msbmask(bndl)) {
                ERR_FUNC(plp_millenio_chal_postmux_pattgen_en_cnfg_set(&phy_info, (postmux_bndl_t) bndl, enable));
            }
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
        hsip_wr_field_((&phy_info), FEC_ENC_TOP_KP4_ENC_OVR_CFG_CTRL, OVR_EN_CFG_DEC_FWD, 1); /* ovrd */
    }

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_igr_pcs_fec_pgen_clkdata_cfg (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t pcs_patt_mode, uint8_t enable)
 * @details     Clk/Data ovrd configurations for PCS pattgen / KP4 pgen on ingress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   config_info_ptr: Contains all relevant configurations for traffic bundle
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @param[in]   pcs_patt_mode: 0 for kp4 pgen; otherwise pcs pattgen
 * @param[in]   enable: 0 for disable; otherwise enable
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_igr_pcs_fec_pgen_clkdata_cfg (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t pcs_patt_mode, uint8_t enable)
{
    uint8_t bndl, bndl_num, quad, bndl_mask;
    uint16_t wmask, wdata, rdata;
    pcsdmux_afifo_bndl_cfg_t pcsdmux_afifo_cfg;
    phy_info_t phy_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    bndl_num = bndl_cfg_ptr->pcsdmux_bndl;
    quad = bndl_cfg_ptr->pcsdmux_quad;
    bndl_mask = msbmask(bndl_num);
    bndl_mask |= (config_info_ptr->func_mode==CAPI_MODE_200G) ? 0xF : ((config_info_ptr->func_mode==CAPI_MODE_100G) ? msbmask(bndl_num+1) : 0);

    if (bndl_cfg_ptr->fec_dec_fwd_en) {   /* additional programming for fec_term_regen modes */
        phy_info.base_addr = (quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

        /* Line Clk66 programming  */
        /* For propagating AM_DROP_EN via sync_cell  */
        ERR_FUNC(plp_millenio_chal_clkovrd_lircv_clk66_enable (&phy_info, bndl_mask, enable));

        /* Host Clk66 programming  */
        ERR_FUNC(plp_millenio_chal_clkovrd_cltmt_clk66_enable (&phy_info, bndl_mask, enable));

        /* FEC_ENC dec_fwd */
        phy_info.base_addr = (quad) ? FEC_ENC_TOP_QUAD1_HOST_REGS : FEC_ENC_TOP_QUAD0_HOST_REGS;
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_((&phy_info), FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_STAT));
        rdata = (rdata & 0xF00);   /* DEC_FWD status 11..8 */
        wmask = 0xF00;  /* OVR_DEC_FEC oval 11..8 */
        wdata = (bndl_mask << 8);
        wdata = (enable) ? (rdata & ~(wdata)) : (rdata | wdata);  /* writing ~enable for bndl */
        hsip_wr_fields((&phy_info), FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_MODE, wmask, wdata);   /* oval */
        hsip_wr_field_((&phy_info), FEC_ENC_TOP_KP4_ENC_OVR_CFG_CTRL, OVR_EN_CFG_DEC_FWD, 1); /* ovrd */
    }

    /* PCSDMUX afifo programming */
    /* bndl_ctrl_en - ovrd/oval only for traffic bundle */
    /* ln0 @8/0; ln1 @9/1; ln2 @10/2; ln3 @11/3 */
    /* wdmux_sel - ovrd/oval for ln1/ln3 only in case of 100g/200g traffic bundle */
    /* ln1 @13/5 - 1 for 100g/200g; 0 for 50g */
    /* ln3 @15/7 - 1 for 100g/200g; 0 for 50g */
    for (bndl=0; bndl<4; bndl++) {
        plp_millenio_util_memset((void*)&pcsdmux_afifo_cfg, 0, sizeof(pcsdmux_afifo_bndl_cfg_t));
        if (msbmask(bndl) & bndl_mask) {
            if ((bndl == bndl_num) || ((bndl%2 == 0) && (config_info_ptr->func_mode == CAPI_MODE_200G))) {
                pcsdmux_afifo_cfg.bndl_ctrl_en_ovrd = enable;
                pcsdmux_afifo_cfg.bndl_ctrl_en_oval = enable;
            }
            if (bndl % 2) {     /* only for ln1 and ln3 */
                pcsdmux_afifo_cfg.bndl_wdmux_ovrd = enable;
                pcsdmux_afifo_cfg.bndl_wdmux_oval = (config_info_ptr->func_mode == CAPI_MODE_50G) ? 0 : enable;
            }
            ERR_FUNC(plp_millenio_chal_pcsdmux_afifo_bndl_cnfg_set((&phy_info), (pcsdmux_bndl_t) bndl, &pcsdmux_afifo_cfg)); 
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
    if (pcs_patt_mode) {
        phy_info.base_addr = (bndl_cfg_ptr->pcsdmux_quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
        for (bndl=0; bndl<4; bndl++) {
            if (bndl_mask & msbmask(bndl)) {
                ERR_FUNC(plp_millenio_chal_pcsdmux_pattgen_en_cnfg_set(&phy_info, (pcsdmux_bndl_t) bndl, enable));
            }
        }
    }

    return RR_SUCCESS;
}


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
 * @param[in]   enable: 0 for disable; otherwise enable
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_egr_pcs_fec_pgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, egr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
{
    uint16_t wdata, rdata;
    uint16_t hmask, lmask;
    phy_info_t phy_info;

    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    hmask = config_info_ptr->host_lane.lane_mask;
    lmask = config_info_ptr->line_lane.lane_mask;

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

    /* FEC_ENC take the ogpox out of reset when pgen enabled; otherwise keep under reset*/
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
            (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
            (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) {
        plp_millenio_capi_rst_egr_fec_enc_ogbox_drstb_ln_cfg_set(&phy_info, (uint8_t) config_info_ptr->line_lane.lane_mask, (enable)? RSTB_DEASSERT:RSTB_ASSERT );
    }

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_igr_pcs_fec_pgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
 * @details     Reset Sequence for PCS pattgen / KP4 pgen on ingress path
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: pointer to base address structure.
 * @param[in]   config_info_ptr: Contains all relevant configurations for traffic bundle
 * @param[in]   bndl_cfg_ptr: Contains all relevant configurations for operation of traffic bundle
 * @param[in]   enable: 0 for disable; otherwise enable
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_igr_pcs_fec_pgen_reset_seq (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, igr_pcs_fec_pgen_bndl_t* bndl_cfg_ptr, uint8_t enable)
{
    uint16_t wdata, rdata, hmask, lmask;
    phy_info_t phy_info;
    plp_millenio_util_memcpy((void*)&phy_info, phy_info_ptr, sizeof(phy_info_t));

    hmask = config_info_ptr->host_lane.lane_mask;
    lmask = config_info_ptr->line_lane.lane_mask;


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
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) {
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
    }

    /* IGR_PCS_TRMT_DRSTB_LN */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_PCS) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_FC_FEC)) {
        if (hmask & 0xFF) {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER, IGR_PCS_TRMT_DRSTB_LN));
            wdata = hmask;
            wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
            hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER, IGR_PCS_TRMT_DRSTB_LN, wdata); 
        } else {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER, IGR_PCS_TRMT_DRSTB_LN815));
            wdata = (hmask >> 8);
            wdata = (rdata & ~wdata) & 0xFF; /* reset assert */
            hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER, IGR_PCS_TRMT_DRSTB_LN815, wdata); 
        }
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
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) {
        if (hmask & 0xFF) {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER, IGR_FEC_ENC_DRSTB_LN));
            wdata = hmask;
            wdata = (rdata | wdata) & 0xFF; /* reset release */
            hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER, IGR_FEC_ENC_DRSTB_LN, wdata); 
        } else {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER, IGR_FEC_ENC_DRSTB_LN815));
            wdata = (hmask >> 8);
            wdata = (rdata | wdata) & 0xFF; /* reset release */
            hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER, IGR_FEC_ENC_DRSTB_LN815, wdata); 
        }
    }

    /* IGR_PCS_TRMT_DRSTB_LN */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_PCS) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_FC_FEC)) {
        if (hmask & 0xFF) {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER, IGR_PCS_TRMT_DRSTB_LN));
            wdata = hmask;
            wdata = (rdata | wdata) & 0xFF; /* reset release */
            hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER, IGR_PCS_TRMT_DRSTB_LN, wdata); 
        } else {
            ERR_HSIP(rdata = (uint16_t) hsip_rd_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER, IGR_PCS_TRMT_DRSTB_LN815));
            wdata = (hmask >> 8);
            wdata = (rdata | wdata) & 0xFF; /* reset release */
            hsip_wr_field_((&phy_info), CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER, IGR_PCS_TRMT_DRSTB_LN815, wdata); 
        }
    }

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

    /* FEC_ENC dec_fwd take the ogpox out of reset */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) {
       plp_millenio_capi_rst_igr_fec_enc_ogbox_drstb_ln_cfg_set(&phy_info, bndl_cfg_ptr->pcsdmux_quad, config_info_ptr->host_lane.lane_mask, (enable)?RSTB_DEASSERT:RSTB_ASSERT);
    }

    return RR_SUCCESS;
}

