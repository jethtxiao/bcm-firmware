/**
 *
 * @file    capi_pcs.c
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
#include "access.h"
#include "millenio2_regs_public.h"
#include "capi.h"
#include "common_util.h"
#include "chal_pcs.h"
#include "capi_pcs.h"
#include "capi_log.h"


static uint8_t plp_millenio_pcsrx_lanes_inuse_100g[20] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
static uint8_t plp_millenio_pcsrx_lanes_inuse_40g_4ln[4] = {0, 5, 10, 15};
static uint8_t plp_millenio_pcsrx_lanes_inuse_50g40g_2ln[2][4] = {{0, 1, 5, 6}, {10, 11, 15,16}};
static uint8_t plp_millenio_pcsrx_lanes_inuse_25g10g_1ln[4] = {0, 5, 10, 15};

static uint32_t plp_millenio_get_bbaddr_irq (uint8_t quad)
{
    uint32_t bbaddr = QUAD_SLV01_TOP_0_REGS;

    if (quad) {
        bbaddr = QUAD_SLV01_TOP_1_REGS;
    }

    return bbaddr;
}

static uint32_t plp_millenio_get_bbaddr_egr_pcsmuxswitch (uint8_t quad)
{
    uint32_t bbaddr = QUAD_SLV01_TOP_0_REGS;

    if (quad) {
        bbaddr = QUAD_SLV01_TOP_1_REGS;
    }

    return bbaddr;
}


static uint32_t plp_millenio_get_bbaddr_igr_pcsdmux (uint8_t quad)
{
    uint32_t bbaddr = QUAD_SLV01_TOP_0_REGS;

    if (quad) {
        bbaddr = QUAD_SLV01_TOP_1_REGS;
    }

    return bbaddr;
}


static uint32_t plp_millenio_get_bbaddr_egr_pcsrx (uint8_t quad, uint8_t inst)
{
    uint32_t bbaddr;

    if (inst == CW_INST_HOST_0) {
        bbaddr = PCS_RCV_QUAD0_HOST_0_REGS;
    } else {
        bbaddr = PCS_RCV_QUAD0_HOST_1_REGS;
    }

    if (quad) {
        bbaddr = bbaddr + QUAD_SLV01_TOP_1_REGS - QUAD_SLV01_TOP_0_REGS;
    }
    return bbaddr;
}


static uint32_t plp_millenio_get_bbaddr_igr_pcsrx (uint8_t quad)
{
    uint32_t bbaddr = PCS_RCV_QUAD0_LINE_REGS;

    if (quad) {
        bbaddr = bbaddr + QUAD_SLV01_TOP_1_REGS - QUAD_SLV01_TOP_0_REGS;
    }
    return bbaddr;
}


static uint32_t plp_millenio_get_bbaddr_egr_pcspremux (uint8_t quad,uint8_t inst)
{
    uint32_t bbaddr;

    if (inst == CW_INST_HOST_0) {
        bbaddr = PCS_PREMUX_QUAD0_0_REGS;
    } else {
        bbaddr = PCS_PREMUX_QUAD0_1_REGS;
    }

    if (quad) {
        bbaddr = bbaddr + QUAD_SLV01_TOP_1_REGS - QUAD_SLV01_TOP_0_REGS;
    }
    return bbaddr;
}


uint32_t plp_millenio_get_bbaddr_pcstx(uint8_t quad, capi_pcs_mode_t pcs_mode, capi_host_inst_t inst)
{
    uint32_t bbaddr;

    if (pcs_mode == CAPI_PCS_CLIENT) {
        if (inst == CW_INST_HOST_0) {
            bbaddr = PCS_TRMT_QUAD0_HOST_0_REGS;
        } else {
            bbaddr = PCS_TRMT_QUAD0_HOST_1_REGS;
        }
    } else {    /* CAPI_PCS_LINE */
        bbaddr = PCS_TRMT_QUAD0_LINE_REGS;
    }

    if (quad) {
        bbaddr = bbaddr + QUAD_SLV01_TOP_1_REGS - QUAD_SLV01_TOP_0_REGS;
    }
    return bbaddr;
}


void plp_millenio_pcs_get_bndl_info (uint16_t lane_mask, uint8_t* pcs_bndl, uint8_t* pcs_bndl_idx) 
{
    *pcs_bndl = (lane_mask & 0xF) | ((lane_mask & 0xF0)>>4) | ((lane_mask & 0xF00)>>8) | ((lane_mask & 0xF000)>>12);
    if      ((*pcs_bndl) & 0x1)   (*pcs_bndl_idx) = 0;
    else if ((*pcs_bndl) & 0x2)   (*pcs_bndl_idx) = 1;
    else if ((*pcs_bndl) & 0x4)   (*pcs_bndl_idx) = 2;
    else if ((*pcs_bndl) & 0x8)   (*pcs_bndl_idx) = 3;

    return;
}


/**
 * @brief  plp_millenio_chal_egr_pcsrx_phyl_stat_get (const phy_info_t* phy_info_ptr, capi_pcs_rx_status_phylane_t* pcsrx_stat_phyl_ptr, capi_port_entry_t* port_entry_ptr, pcs_bndl_idx_t lane_idx)
 * @detail get sticky status for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] port_entry_ptr:  port entry pointer
 * @param[in] lane_idx:  phy lane index for bndl
 * @param[out] pcsrx_stat_phyl_ptr:  pcsrx status pointer for one phy-lane 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_egr_pcsrx_phyl_stat_get (capi_phy_info_t* phy_info_ptr, capi_pcs_rx_status_phylane_t* pcsrx_stat_phyl_ptr, capi_port_entry_t* port_entry_ptr, pcs_bndl_idx_t lane_idx)
{
    uint8_t  pcs_quad, pcs_inst;

    /* Port Entry Info */
    pcs_quad   = port_entry_ptr->egr_pcs_rcv_q0q1;
    pcs_inst   = port_entry_ptr->egr_pcs_rcv_hostline;

    /* select pcs_rcv instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_egr_pcsrx (pcs_quad, pcs_inst);

    /* block lock live status for logical lanes */
    ERR_FUNC(plp_millenio_chal_pcsrx_phyl_block_lock_stat_get (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_block_lock_stat), lane_idx));

    /* am lock live status for logical lanes */
    ERR_FUNC(plp_millenio_chal_pcsrx_phyl_am_lock_stat_get (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_am_lock_stat), lane_idx));

    /* logical lane mapping */
    ERR_FUNC(plp_millenio_chal_pcsrx_phyl_lane_mapping_stat_get (phy_info_ptr, (pcsrx_stat_phyl_ptr->pcs_lane_mapping), lane_idx));

    /* bip error counters (expecting counter latch and clear outside) */
    ERR_HSIP(plp_millenio_chal_pcsrx_phyl_bip_err_count_get (phy_info_ptr, (pcsrx_stat_phyl_ptr->pcs_bip_err_cnt), lane_idx));

    /* skew status */
    ERR_HSIP(plp_millenio_chal_pcsrx_phyl_skew_stat_get (phy_info_ptr, (pcsrx_stat_phyl_ptr->pcs_skew_stat), lane_idx));


    /* select irq instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_irq (pcs_quad);

    /* block lolock sticky status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_phyl_block_lolock_sticky_get (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_block_lolock_sticky), (capi_host_inst_t) pcs_inst, lane_idx));
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_phyl_block_lolock_sticky_clr (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_block_lolock_sticky), (capi_host_inst_t) pcs_inst, lane_idx));

    /* am lolock sticky status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_phyl_am_lolock_sticky_get (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_am_lolock_sticky), (capi_host_inst_t) pcs_inst, lane_idx));
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_phyl_am_lolock_sticky_clr (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_am_lolock_sticky), (capi_host_inst_t) pcs_inst, lane_idx));

    /* dskw error sticky status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_phyl_dskw_err_sticky_get (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_dskw_error_sticky), (capi_host_inst_t) pcs_inst, lane_idx));
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_phyl_dskw_err_sticky_clr (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_dskw_error_sticky), (capi_host_inst_t) pcs_inst, lane_idx));

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_chal_egr_pcsrx_phyl_stat_all_get (const phy_info_t* phy_info_ptr, capi_pcs_rx_status_phylane_t* pcsrx_stat_phyl_ptr, capi_port_entry_t* port_entry_ptr, pcs_lane_bndl_t lane_bndl)
 * @detail get sticky status for all logical lanes for all phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] port_entry_ptr:  port entry pointer
 * @param[in] lane_bndl:  phy lane mask for bndl
 * @param[out] pcsrx_stat_phyl_ptr:  pcsrx status pointer for all phy-lane 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_egr_pcsrx_phyl_stat_all_get (capi_phy_info_t* phy_info_ptr, capi_pcs_rx_status_phylane_t* pcsrx_stat_phyl_ptr, capi_port_entry_t* port_entry_ptr, pcs_lane_bndl_t lane_bndl)
{
    uint8_t  lane, shift;
    uint8_t  pcs_quad, pcs_inst;

    /* Port Entry Info */
    pcs_quad   = port_entry_ptr->egr_pcs_rcv_q0q1;
    pcs_inst   = port_entry_ptr->egr_pcs_rcv_hostline;

    /* select pcs_rcv instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_egr_pcsrx (pcs_quad, pcs_inst);

    ERR_HSIP(plp_millenio_chal_pcsrx_bndl_bip_err_count_update (phy_info_ptr, lane_bndl));   /* latch BIP Error Counters for traffic bundle */

    shift = 0;
    for (lane=0; lane<4; lane++) 
    {
        if (msbmask(lane) & lane_bndl)
        {
            ERR_FUNC(plp_millenio_chal_egr_pcsrx_phyl_stat_get (phy_info_ptr, (pcsrx_stat_phyl_ptr+lane), port_entry_ptr, (pcs_bndl_idx_t) lane));
            shift++;
        }
    }

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_chal_pcsrx_skew_stat_pcsl_get (const phy_info_t* phy_info_ptr, uint8_t* pcs_lane_skew_stat_ptr, const capi_pcs_rx_status_t* pcsrx_stat_ptr, pcs_lane_bndl_t lane_bndl, capi_function_mode_t func_mode)
 * @detail get lane skew status for all logical lanes of PCS RCV
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer
 * @param[in] lane_bndl:  lane mask for bndl
 * @param[in] func_mode:  speed for bndl
 * @param[out] pcs_lane_skew_stat_ptr:  pcs lane skew status pointer per physical instance of logical lane; valid values from idx=0..<lane_num-1>
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_pcsrx_skew_stat_pcsl_get (const phy_info_t* phy_info_ptr, uint8_t* pcs_lane_skew_stat_ptr, capi_pcs_rx_status_t* pcsrx_stat_ptr, pcs_lane_bndl_t lane_bndl, capi_function_mode_t func_mode)
{
    uint8_t phyl, pcsl_per_phyl, pcsl, lane_num, lane_cnt=0;
    uint8_t* lanes_inuse;
    uint8_t  lane_skew_stat [20];

    if ((func_mode != CAPI_MODE_100G) && (func_mode != CAPI_MODE_50G) && (func_mode != CAPI_MODE_40G))
    {
        CAPI_LOG_ERROR("skew status applicable for 40G/50G/100G only. Input func_mode=%d",func_mode);
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }

    lane_num = (func_mode == CAPI_MODE_100G) ? 20 : 4;

    switch (lane_bndl) {
        case PCS_2LN_BNDL0:
            lanes_inuse = (plp_millenio_pcsrx_lanes_inuse_50g40g_2ln[0]);
            break;
        case PCS_2LN_BNDL2:
            lanes_inuse = (plp_millenio_pcsrx_lanes_inuse_50g40g_2ln[1]);
            break;
        case PCS_4LN_BNDL0:
            if (func_mode == CAPI_MODE_100G)
                lanes_inuse = (plp_millenio_pcsrx_lanes_inuse_100g);
            else 
                lanes_inuse = (plp_millenio_pcsrx_lanes_inuse_40g_4ln);
            break;
        default:
            CAPI_LOG_ERROR("Invalid lane_bndl=%d used for skew status get",lane_bndl);
            return RR_ERROR_WRONG_INPUT_VALUE;
            break;
    }

    for (phyl=0; phyl<4; phyl++) {
        for (pcsl_per_phyl=0; pcsl_per_phyl<5; pcsl_per_phyl++) {
            pcsl = 5*phyl + pcsl_per_phyl;
            lane_skew_stat[pcsl] = pcsrx_stat_ptr->pcs_status_phylane[phyl].pcs_skew_stat[pcsl_per_phyl];
        }
    }

    lane_cnt = 0;
    for (pcsl=0; pcsl<20; pcsl++) {
        if (pcsl != *(lanes_inuse+lane_cnt)) continue;
        *(pcs_lane_skew_stat_ptr++)   = lane_skew_stat[pcsl];
        lane_cnt++;
        if (lane_cnt==lane_num) break;
    }

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_chal_egr_pcsrx_stat_all_get (const phy_info_t* phy_info_ptr, capi_pcs_rx_status_phylane_t* pcsrx_stat_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode)
 * @detail get pcs rx status for traffic bundle in egress path
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] port_entry_ptr:  port entry pointer
 * @param[in] lane_bndl:  phy lane mask for bndl
 * @param[in] func_mode:  speed for bndl
 * @param[out] pcsrx_stat_ptr:  pcsrx status pointer for one phy-lane 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_egr_pcsrx_stat_all_get (capi_phy_info_t* phy_info_ptr, capi_pcs_rx_status_t* pcsrx_stat_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode)
{
    uint8_t  pcs_quad, pcs_inst;
    uint8_t  pcs_bndl, pcs_bndl_idx, premux_quad, premux_inst, premux_bndl_idx;
    uint16_t lane_mask;
    quad_modes_stat_t quad_modes_stat;

    /* Port Entry Info */
    lane_mask  = port_entry_ptr->host_cfg.lane_mask;
    pcs_quad   = port_entry_ptr->egr_pcs_rcv_q0q1;
    pcs_inst   = port_entry_ptr->egr_pcs_rcv_hostline;
    plp_millenio_pcs_get_bndl_info (lane_mask, &pcs_bndl, &pcs_bndl_idx);

    premux_quad = port_entry_ptr->egr_pcs_premux_q0q1;
    premux_inst = port_entry_ptr->egr_pcs_premux_hostline;
    premux_bndl_idx = port_entry_ptr->egr_pcs_premux;


    /* All PHY lane based status */
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_phyl_stat_all_get (phy_info_ptr, (pcsrx_stat_ptr->pcs_status_phylane), port_entry_ptr, (pcs_lane_bndl_t) pcs_bndl));

    /* select irq instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_irq (pcs_quad);

    /* IGBOX clsn sticky status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_igbox_clsn_sticky_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_igbox_clsn_sticky), (capi_host_inst_t) pcs_inst, (pcs_lane_bndl_t) pcs_bndl));
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_igbox_clsn_sticky_clr (phy_info_ptr, &(pcsrx_stat_ptr->pcs_igbox_clsn_sticky), (capi_host_inst_t) pcs_inst, (pcs_lane_bndl_t) pcs_bndl));

    /* deskew loss of alignment sticky status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_dskw_loa_sticky_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_dskw_align_loss_sticky), (capi_host_inst_t) pcs_inst, (pcs_lane_bndl_t) pcs_bndl));
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_dskw_loa_sticky_clr (phy_info_ptr, &(pcsrx_stat_ptr->pcs_dskw_align_loss_sticky), (capi_host_inst_t) pcs_inst, (pcs_lane_bndl_t) pcs_bndl));

    /* select pcs_rcv instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_egr_pcsrx (pcs_quad, pcs_inst);

    /* deskew alignment live status */
    ERR_FUNC(plp_millenio_chal_pcsrx_dskw_align_stat_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_dskw_align_stat), (pcs_lane_bndl_t) pcs_bndl));

    /* select pcs_premux instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_egr_pcspremux (premux_quad, premux_inst);

    /* high_ber live status */
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_hiber_stat_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_hiber_stat), (pcs_bndl_idx_t) premux_bndl_idx));

    /* high_ber sticky status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_hiber_sticky_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_hiber_sticky), (pcs_bndl_idx_t) premux_bndl_idx));
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_hiber_sticky_clr (phy_info_ptr, &(pcsrx_stat_ptr->pcs_hiber_sticky), (pcs_bndl_idx_t) premux_bndl_idx));

    /* BER counter latch and clear */
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_ber_cnt_update (phy_info_ptr, (pcs_bndl_idx_t) premux_bndl_idx));

    /* BER counter */
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_ber_cnt_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_ber_cnt), (pcs_bndl_idx_t) premux_bndl_idx));

    /* select octal_top instance */
    phy_info_ptr->base_addr = OCTAL_TOP_REGS;

    /* Get Functional modes for corresponding quad */
    ERR_FUNC(plp_millenio_chal_quad_modes_get(phy_info_ptr, &quad_modes_stat, premux_quad));

    /* select mux-switch instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_egr_pcsmuxswitch (premux_quad);

    /* live link status */
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_link_stat_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_link_stat), &(quad_modes_stat), (pcs_inst_idx_t) premux_inst, (pcs_bndl_idx_t) premux_bndl_idx));

    /* sticky link status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_link_sticky_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_link_stat_sticky), &(quad_modes_stat), (pcs_inst_idx_t) premux_inst, (pcs_bndl_idx_t) premux_bndl_idx));
    ERR_FUNC(plp_millenio_chal_egr_pcsrx_link_sticky_clr (phy_info_ptr, &(pcsrx_stat_ptr->pcs_link_stat_sticky), &(quad_modes_stat), (pcs_inst_idx_t) premux_inst, (pcs_bndl_idx_t) premux_bndl_idx));

    /* pcs_skew_stat_pcsln */
    if ((func_mode == CAPI_MODE_40G) || (func_mode == CAPI_MODE_50G) || (func_mode == CAPI_MODE_100G)) {   /* For MULTILANE BASER */
        ERR_FUNC(plp_millenio_chal_pcsrx_skew_stat_pcsl_get (phy_info_ptr, (pcsrx_stat_ptr->pcs_skew_stat_pcsln), pcsrx_stat_ptr, (pcs_lane_bndl_t) pcs_bndl, func_mode));
    }

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_chal_igr_pcsrx_phyl_stat_get (const phy_info_t* phy_info_ptr, capi_pcs_rx_status_phylane_t* pcsrx_stat_phyl_ptr, capi_port_entry_t* port_entry_ptr, pcs_bndl_idx_t lane_idx)
 * @detail get sticky status for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] port_entry_ptr:  port entry pointer
 * @param[in] lane_idx:  phy lane index for bndl
 * @param[out] pcsrx_stat_phyl_ptr:  pcsrx status pointer for one phy-lane 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_igr_pcsrx_phyl_stat_get (capi_phy_info_t* phy_info_ptr, capi_pcs_rx_status_phylane_t* pcsrx_stat_phyl_ptr, capi_port_entry_t* port_entry_ptr, pcs_bndl_idx_t lane_idx)
{
    uint8_t  pcs_quad;

    /* Port Entry Info */
    pcs_quad   = port_entry_ptr->igr_pcs_rcv_q0q1;

    /* select pcs_rcv instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_igr_pcsrx (pcs_quad);

    /* block lock live status for logical lanes */
    ERR_FUNC(plp_millenio_chal_pcsrx_phyl_block_lock_stat_get (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_block_lock_stat), lane_idx));

    /* am lock live status for logical lanes */
    ERR_FUNC(plp_millenio_chal_pcsrx_phyl_am_lock_stat_get (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_am_lock_stat), lane_idx));

    /* logical lane mapping */
    ERR_FUNC(plp_millenio_chal_pcsrx_phyl_lane_mapping_stat_get (phy_info_ptr, (pcsrx_stat_phyl_ptr->pcs_lane_mapping), lane_idx));

    /* bip error counters (expecting counter latch and clear outside) */
    ERR_HSIP(plp_millenio_chal_pcsrx_phyl_bip_err_count_get (phy_info_ptr, (pcsrx_stat_phyl_ptr->pcs_bip_err_cnt), lane_idx));

    /* skew status */
    ERR_HSIP(plp_millenio_chal_pcsrx_phyl_skew_stat_get (phy_info_ptr, (pcsrx_stat_phyl_ptr->pcs_skew_stat), lane_idx));


    /* select irq instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_irq (pcs_quad);

    /* block lolock sticky status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_phyl_block_lolock_sticky_get (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_block_lolock_sticky), lane_idx));
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_phyl_block_lolock_sticky_clr (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_block_lolock_sticky), lane_idx));

    /* am lolock sticky status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_phyl_am_lolock_sticky_get (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_am_lolock_sticky), lane_idx));
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_phyl_am_lolock_sticky_clr (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_am_lolock_sticky), lane_idx));

    /* dskw error sticky status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_phyl_dskw_err_sticky_get (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_dskw_error_sticky), lane_idx));
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_phyl_dskw_err_sticky_clr (phy_info_ptr, &(pcsrx_stat_phyl_ptr->pcs_dskw_error_sticky), lane_idx));

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_chal_igr_pcsrx_phyl_stat_all_get (const phy_info_t* phy_info_ptr, capi_pcs_rx_status_phylane_t* pcsrx_stat_phyl_ptr, capi_port_entry_t* port_entry_ptr, pcs_lane_bndl_t lane_bndl)
 * @detail get sticky status for all logical lanes for all phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] port_entry_ptr:  port entry pointer
 * @param[in] lane_bndl:  phy lane mask for bndl
 * @param[out] pcsrx_stat_phyl_ptr:  pcsrx status pointer for all phy-lane 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_igr_pcsrx_phyl_stat_all_get (capi_phy_info_t* phy_info_ptr, capi_pcs_rx_status_phylane_t* pcsrx_stat_phyl_ptr, capi_port_entry_t* port_entry_ptr, pcs_lane_bndl_t lane_bndl)
{
    uint8_t  lane, shift;
    uint8_t  pcs_quad;

    /* Port Entry Info */
    pcs_quad   = port_entry_ptr->igr_pcs_rcv_q0q1;

    /* select pcs_rcv instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_igr_pcsrx (pcs_quad);

    ERR_HSIP(plp_millenio_chal_pcsrx_bndl_bip_err_count_update (phy_info_ptr, lane_bndl));   /* latch BIP Error Counters for traffic bundle */

    shift = 0;
    for (lane=0; lane<4; lane++) 
    {
        if (msbmask(lane) & lane_bndl)
        {
            ERR_FUNC(plp_millenio_chal_igr_pcsrx_phyl_stat_get (phy_info_ptr, (pcsrx_stat_phyl_ptr+lane), port_entry_ptr, (pcs_bndl_idx_t) lane));
            shift++;
        }
    }

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_chal_igr_pcsrx_stat_all_get (const phy_info_t* phy_info_ptr, capi_pcs_rx_status_phylane_t* pcsrx_stat_ptr, capi_port_entry_t* port_entry_ptr)
 * @detail get pcs rx status for traffic bundle in ingress path
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] port_entry_ptr:  port entry pointer
 * @param[in] lane_bndl:  phy lane mask for bndl
 * @param[out] pcsrx_stat_ptr:  pcsrx status pointer for one phy-lane 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_igr_pcsrx_stat_all_get (capi_phy_info_t* phy_info_ptr, capi_pcs_rx_status_t* pcsrx_stat_ptr, capi_port_entry_t* port_entry_ptr)
{
    uint8_t  pcs_quad;
    uint8_t  pcs_bndl, pcs_bndl_idx, dmux_quad, dmux_bndl_idx;
    uint16_t lane_mask;

    /* Port Entry Info */
    lane_mask  = port_entry_ptr->line_cfg.lane_mask;
    pcs_quad   = port_entry_ptr->igr_pcs_rcv_q0q1;
    plp_millenio_pcs_get_bndl_info (lane_mask, &pcs_bndl, &pcs_bndl_idx);

    dmux_quad = port_entry_ptr->igr_pcs_dmuxing_q0q1;
    dmux_bndl_idx = port_entry_ptr->igr_pcs_dmux_ing;


    /* All PHY lane based status */
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_phyl_stat_all_get (phy_info_ptr, (pcsrx_stat_ptr->pcs_status_phylane), port_entry_ptr, (pcs_lane_bndl_t) pcs_bndl));

    /* select irq instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_irq (pcs_quad);

    /* IGBOX clsn sticky status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_igbox_clsn_sticky_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_igbox_clsn_sticky), (pcs_lane_bndl_t) pcs_bndl));
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_igbox_clsn_sticky_clr (phy_info_ptr, &(pcsrx_stat_ptr->pcs_igbox_clsn_sticky), (pcs_lane_bndl_t) pcs_bndl));

    /* deskew loss of alignment sticky status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_dskw_loa_sticky_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_dskw_align_loss_sticky), (pcs_lane_bndl_t) pcs_bndl));
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_dskw_loa_sticky_clr (phy_info_ptr, &(pcsrx_stat_ptr->pcs_dskw_align_loss_sticky), (pcs_lane_bndl_t) pcs_bndl));

    /* select pcs_rcv instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_igr_pcsrx (pcs_quad);

    /* deskew alignment live status */
    ERR_FUNC(plp_millenio_chal_pcsrx_dskw_align_stat_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_dskw_align_stat), (pcs_lane_bndl_t) pcs_bndl));

    /* select pcs_premux instance */
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_igr_pcsdmux (dmux_quad);

    /* high_ber live status */
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_hiber_stat_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_hiber_stat), (pcs_bndl_idx_t) dmux_bndl_idx));

    /* high_ber sticky status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_hiber_sticky_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_hiber_sticky), (pcs_bndl_idx_t) dmux_bndl_idx));
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_hiber_sticky_clr (phy_info_ptr, &(pcsrx_stat_ptr->pcs_hiber_sticky), (pcs_bndl_idx_t) dmux_bndl_idx));

    /* BER counter latch and clear */
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_ber_cnt_update (phy_info_ptr, (pcs_bndl_idx_t) dmux_bndl_idx));

    /* BER counter */
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_ber_cnt_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_ber_cnt), (pcs_bndl_idx_t) dmux_bndl_idx));

    /* live link status */
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_link_stat_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_link_stat), (pcs_bndl_idx_t) dmux_bndl_idx));

    /* sticky link status - read followed by clear */
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_link_sticky_get (phy_info_ptr, &(pcsrx_stat_ptr->pcs_link_stat_sticky), (pcs_bndl_idx_t) dmux_bndl_idx));
    ERR_FUNC(plp_millenio_chal_igr_pcsrx_link_sticky_clr (phy_info_ptr, &(pcsrx_stat_ptr->pcs_link_stat_sticky), (pcs_bndl_idx_t) dmux_bndl_idx));

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_chal_pcsrx_ieee_lane_mapping_stat_get (const phy_info_t* phy_info_ptr, uint16_t* pcs_lane_mapping_ptr, const capi_pcs_rx_status_t* pcsrx_stat_ptr, pcs_lane_bndl_t lane_bndl, capi_function_mode_t func_mode)
 * @detail get lane mapping status for all logical lanes of PCS RCV
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer
 * @param[in] lane_bndl:  lane mask for bndl
 * @param[in] func_mode:  speed for bndl
 * @param[in] pcs_lane_mapping_ptr:  pcs lane mapping status pointer per physical instance of logical lane; valid values from idx=0..<lane_num-1>
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_pcsrx_ieee_lane_mapping_stat_get (const phy_info_t* phy_info_ptr, uint16_t* pcs_lane_mapping_ptr, const capi_pcs_rx_status_t* pcsrx_stat_ptr, pcs_lane_bndl_t lane_bndl, capi_function_mode_t func_mode)
{
    uint8_t phyl, pcsl_per_phyl, pcsl, lane_num, lane_cnt=0;
    uint8_t* lanes_inuse;
    uint8_t  lane_mapping_pcsl [20];

    if ((func_mode != CAPI_MODE_100G) && (func_mode != CAPI_MODE_50G) && (func_mode != CAPI_MODE_40G))
        return RR_ERROR_FEATURE_NOT_SUPPORTED;

    lane_num = (func_mode == CAPI_MODE_100G) ? 20 : 4;

    switch (lane_bndl) {
        case PCS_2LN_BNDL0:
            lanes_inuse = (plp_millenio_pcsrx_lanes_inuse_50g40g_2ln[0]);
            break;
        case PCS_2LN_BNDL2:
            lanes_inuse = (plp_millenio_pcsrx_lanes_inuse_50g40g_2ln[1]);
            break;
        case PCS_4LN_BNDL0:
            if (func_mode == CAPI_MODE_100G)
                lanes_inuse = (plp_millenio_pcsrx_lanes_inuse_100g);
            else 
                lanes_inuse = (plp_millenio_pcsrx_lanes_inuse_40g_4ln);
            break;
        default:
            return RR_ERROR_WRONG_INPUT_VALUE;
    }

    for (phyl=0; phyl<4; phyl++) {
        for (pcsl_per_phyl=0; pcsl_per_phyl<5; pcsl_per_phyl++) {
            pcsl = 5*phyl + pcsl_per_phyl;
            lane_mapping_pcsl[pcsl] = pcsrx_stat_ptr->pcs_status_phylane[phyl].pcs_lane_mapping[pcsl_per_phyl];
        }
    }

    lane_cnt = 0;
    for (pcsl=0; pcsl<20; pcsl++) {
        if (pcsl != *(lanes_inuse+lane_cnt)) continue;
        *(pcs_lane_mapping_ptr++)   = (uint16_t) lane_mapping_pcsl[pcsl];
        lane_cnt++;
        if (lane_cnt==lane_num) break;
    }

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_chal_pcsrx_ieee_bip_err_count_get (const phy_info_t* phy_info_ptr, uint16_t* pcs_lane_bip_err_count_ptr, const capi_pcs_rx_status_t* pcsrx_stat_ptr, pcs_lane_bndl_t lane_bndl, capi_function_mode_t func_mode)
 * @detail get lane bip error counter for all logical lanes of PCS RCV
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer
 * @param[in] lane_bndl:  lane mask for bndl
 * @param[in] func_mode:  speed for bndl
 * @param[out] pcs_lane_bip_err_count_ptr:  pcs lane bip error counter pointer per physical instance of logical lane; valid values from idx=0..<lane_num-1>
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_pcsrx_ieee_bip_err_count_get (const phy_info_t* phy_info_ptr, uint16_t* pcs_lane_bip_err_count_ptr, const capi_pcs_rx_status_t* pcsrx_stat_ptr, pcs_lane_bndl_t lane_bndl, capi_function_mode_t func_mode)
{
    uint8_t phyl, pcsl_per_phyl, pcsl, lane_num, lane_cnt=0;
    uint8_t* lanes_inuse;
    uint16_t  lane_bip_err_count [20];

    if ((func_mode != CAPI_MODE_100G) && (func_mode != CAPI_MODE_50G) && (func_mode != CAPI_MODE_40G))
        return RR_ERROR_FEATURE_NOT_SUPPORTED;

    lane_num = (func_mode == CAPI_MODE_100G) ? 20 : 4;

    switch (lane_bndl) {
        case PCS_2LN_BNDL0:
            lanes_inuse = (plp_millenio_pcsrx_lanes_inuse_50g40g_2ln[0]);
            break;
        case PCS_2LN_BNDL2:
            lanes_inuse = (plp_millenio_pcsrx_lanes_inuse_50g40g_2ln[1]);
            break;
        case PCS_4LN_BNDL0:
            if (func_mode == CAPI_MODE_100G)
                lanes_inuse = (plp_millenio_pcsrx_lanes_inuse_100g);
            else 
                lanes_inuse = (plp_millenio_pcsrx_lanes_inuse_40g_4ln);
            break;
        default:
            return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* BIP Error Count */
    for (phyl=0; phyl<4; phyl++) {
        for (pcsl_per_phyl=0; pcsl_per_phyl<5; pcsl_per_phyl++) {
            pcsl = 5*phyl + pcsl_per_phyl;
            lane_bip_err_count[pcsl] = pcsrx_stat_ptr->pcs_status_phylane[phyl].pcs_bip_err_cnt[pcsl_per_phyl];
        }
    }

    lane_cnt = 0;
    for (pcsl=0; pcsl<20; pcsl++) {
        if (pcsl != *(lanes_inuse+lane_cnt)) continue;
        *(pcs_lane_bip_err_count_ptr++)   = (uint16_t) lane_bip_err_count[pcsl];
        lane_cnt++;
        if (lane_cnt==lane_num) break;
    }

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_chal_egr_pcsrx_ieee_stat_all_get (capi_phy_info_t* phy_info_ptr, const capi_pcs_rx_status_t* pcsrx_stat_ptr, capi_ieee_pcs_rx_status_t* ieee_pcsrx_stat_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode)
 * @detail get ieee pcs rx status for traffic bundle in egress path
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] port_entry_ptr:  port entry pointer
 * @param[in] func_mode:  traffic bundle mode
 * @param[in] pcsrx_stat_ptr:  pcsrx status pointer for one phy-lane 
 * @param[out] ieee_pcsrx_stat_ptr:  ieee pcsrx status pointer for one phy-lane 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_egr_pcsrx_ieee_stat_all_get (capi_phy_info_t* phy_info_ptr, const capi_pcs_rx_status_t* pcsrx_stat_ptr, capi_ieee_pcs_rx_status_t* ieee_pcsrx_stat_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode)
{
    uint8_t  lane_id;
    uint8_t  pcs_bndl, pcs_bndl_idx;
    uint16_t lane_mask;
    uint32_t block_lock_pcsl, am_lock_pcsl, block_lock_pcsl_raw, am_lock_pcsl_raw, pcsl_mask, block_lolock_pcsl_lh_raw;
    uint8_t  block_lock, dskw_align, dskw_align_loss_lh, block_lock_ll;

    /* Port Entry Info */
    lane_mask  = port_entry_ptr->host_cfg.lane_mask;
    plp_millenio_pcs_get_bndl_info (lane_mask, &pcs_bndl, &pcs_bndl_idx);


    /* Block lock status for all logical lanes */
    block_lock_pcsl_raw = 0;
    for (lane_id=0; lane_id<4; lane_id++) {
        block_lock_pcsl_raw |= (((uint32_t)(pcsrx_stat_ptr->pcs_status_phylane[lane_id].pcs_block_lock_stat)) << (5*lane_id));
    }

    block_lolock_pcsl_lh_raw = 0;
    for (lane_id=0; lane_id<4; lane_id++) {
        block_lolock_pcsl_lh_raw |= (((uint32_t)(pcsrx_stat_ptr->pcs_status_phylane[lane_id].pcs_block_lolock_sticky)) << (5*lane_id));
    }

    /* AM lock status for all logical lanes */
    am_lock_pcsl_raw = 0;
    for (lane_id=0; lane_id<4; lane_id++) {
        am_lock_pcsl_raw |= (((uint32_t)(pcsrx_stat_ptr->pcs_status_phylane[lane_id].pcs_am_lock_stat)) << (5*lane_id));
    }

    /* Alignment Status */
    dskw_align = FALSE;
    dskw_align_loss_lh = FALSE;
    if ((func_mode == CAPI_MODE_40G) || (func_mode == CAPI_MODE_50G) || (func_mode == CAPI_MODE_100G)) {   /* For MULTILANE BASER */
        dskw_align = pcsrx_stat_ptr->pcs_dskw_align_stat;
        dskw_align_loss_lh = pcsrx_stat_ptr->pcs_dskw_align_loss_sticky;
    }

    /* Block Lock @ 10G/25G or Align Lock @ 40G/50G/100G */
    block_lock    = FALSE;
    block_lock_ll = TRUE;
    if ((func_mode == CAPI_MODE_10G) || (func_mode == CAPI_MODE_25G)) {   /* For SINGLELANE BASER */
        for (lane_id=0; lane_id<4; lane_id++) {
            if (msbmask(lane_id) & pcs_bndl) {
                pcsl_mask  =  msbmask(plp_millenio_pcsrx_lanes_inuse_25g10g_1ln[lane_id]) & block_lock_pcsl_raw;
                block_lock = (pcsl_mask) ? TRUE : FALSE;
                pcsl_mask  =  msbmask(plp_millenio_pcsrx_lanes_inuse_25g10g_1ln[lane_id]) & block_lolock_pcsl_lh_raw;
                block_lock_ll = (pcsl_mask) ? FALSE : TRUE;
            }
        }
    } else {    /* 40G/50G/100G */
        block_lock = dskw_align;    /* For MULTILANE BASER */
        block_lock_ll = (dskw_align_loss_lh) ? FALSE : TRUE;
    }


    /* MULTILANE BASER Statistics */
    if ((func_mode == CAPI_MODE_100G) || (func_mode == CAPI_MODE_50G) || (func_mode == CAPI_MODE_40G)) {
        /* ieee_pcs_lane_mapping */
        ERR_FUNC(plp_millenio_chal_pcsrx_ieee_lane_mapping_stat_get (phy_info_ptr, (ieee_pcsrx_stat_ptr->ieee_pcs_lane_mapping), pcsrx_stat_ptr, (pcs_lane_bndl_t) pcs_bndl, func_mode));

        /* ieee_bip_err_count_pcsln */
        ERR_FUNC(plp_millenio_chal_pcsrx_ieee_bip_err_count_get (phy_info_ptr, (ieee_pcsrx_stat_ptr->ieee_bip_err_count_pcsln), pcsrx_stat_ptr, (pcs_lane_bndl_t) pcs_bndl, func_mode));

        /* ieee_pcs_alignment_status_1 | ieee_pcs_alignment_status_2 */
        block_lock_pcsl = block_lock_pcsl_raw;
        (ieee_pcsrx_stat_ptr->ieee_pcs_alignment_status_1)  = (uint16_t) (block_lock_pcsl & 0xFF);   /* only ln 0..7 valid */

        if (func_mode == CAPI_MODE_100G)
            (ieee_pcsrx_stat_ptr->ieee_pcs_alignment_status_1) |= dskw_align ? msbmask(12) : 0; /* aggregated lane_align_status @12 */

        if (func_mode == CAPI_MODE_100G)
            (ieee_pcsrx_stat_ptr->ieee_pcs_alignment_status_2) = (uint16_t) ((block_lock_pcsl>>8) & 0xFFF); /* only ln 8..19 valid */

        /* ieee_pcs_alignment_status_3 | ieee_pcs_alignment_status_4 */
        am_lock_pcsl = am_lock_pcsl_raw;
        (ieee_pcsrx_stat_ptr->ieee_pcs_alignment_status_3) = (uint16_t) (am_lock_pcsl & 0xFF); /* only ln 0..7 valid */

        if (func_mode == CAPI_MODE_100G)
            (ieee_pcsrx_stat_ptr->ieee_pcs_alignment_status_4) = (uint16_t) ((am_lock_pcsl>>8) & 0xFFF); /* only ln 8..19 valid */

    }

    /* Other BASER Stats */

    /* ieee_baser_pcs_status_1 */
    ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_1 |= (block_lock) ? msbmask(0) : 0; /* block_lock @0 */
    ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_1 |= (pcsrx_stat_ptr->pcs_hiber_stat) ? msbmask(1) : 0; /* high_ber @1 */
    ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_1 |= (pcsrx_stat_ptr->pcs_link_stat) ? msbmask(12) : 0; /* receive_link_status @12 */

    /* ieee_baser_pcs_status_2 */
    ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_2 |= ((uint16_t) (pcsrx_stat_ptr->pcs_ber_cnt & 0x3F)) << 8;    /* ber_cnt_low[5:0] @8..13 */
    ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_2 |= (pcsrx_stat_ptr->pcs_hiber_sticky) ? msbmask(14) : 0;   /* latched_high_ber @14 */
    ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_2  = (ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_2 & ~msbmask(15)) | ((block_lock_ll) ? msbmask(15) : 0);  /* latched block_lock @15 */

    /* ieee_ber_high_order_counter */
    ieee_pcsrx_stat_ptr->ieee_ber_high_order_counter = (uint16_t) (pcsrx_stat_ptr->pcs_ber_cnt>>6);    /* ber_cnt_high[21:6] @0..15 */

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_chal_igr_pcsrx_ieee_stat_all_get (capi_phy_info_t* phy_info_ptr, const capi_pcs_rx_status_t* pcsrx_stat_ptr, capi_ieee_pcs_rx_status_t* ieee_pcsrx_stat_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode)
 * @detail get ieee pcs rx status for traffic bundle in ingress path
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] port_entry_ptr:  port entry pointer
 * @param[in] func_mode:  traffic bundle mode
 * @param[in] pcsrx_stat_ptr:  pcsrx status pointer for one phy-lane 
 * @param[out] ieee_pcsrx_stat_ptr:  ieee pcsrx status pointer for one phy-lane 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_igr_pcsrx_ieee_stat_all_get (capi_phy_info_t* phy_info_ptr, const capi_pcs_rx_status_t* pcsrx_stat_ptr, capi_ieee_pcs_rx_status_t* ieee_pcsrx_stat_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode)
{
    uint8_t  lane_id;
    uint8_t  pcs_bndl, pcs_bndl_idx;
    uint16_t lane_mask;
    uint32_t block_lock_pcsl, am_lock_pcsl, block_lock_pcsl_raw, am_lock_pcsl_raw, pcsl_mask, block_lolock_pcsl_lh_raw;
    uint8_t  block_lock, dskw_align, dskw_align_loss_lh, block_lock_ll;

    /* Port Entry Info */
    lane_mask  = port_entry_ptr->line_cfg.lane_mask;
    plp_millenio_pcs_get_bndl_info (lane_mask, &pcs_bndl, &pcs_bndl_idx);


    /* Block lock status for all logical lanes */
    block_lock_pcsl_raw = 0;
    for (lane_id=0; lane_id<4; lane_id++) {
        block_lock_pcsl_raw |= (((uint32_t)(pcsrx_stat_ptr->pcs_status_phylane[lane_id].pcs_block_lock_stat)) << (5*lane_id));
    }

    block_lolock_pcsl_lh_raw = 0;
    for (lane_id=0; lane_id<4; lane_id++) {
        block_lolock_pcsl_lh_raw |= (((uint32_t)(pcsrx_stat_ptr->pcs_status_phylane[lane_id].pcs_block_lolock_sticky)) << (5*lane_id));
    }

    /* AM lock status for all logical lanes */
    am_lock_pcsl_raw = 0;
    for (lane_id=0; lane_id<4; lane_id++) {
        am_lock_pcsl_raw |= (((uint32_t)(pcsrx_stat_ptr->pcs_status_phylane[lane_id].pcs_am_lock_stat)) << (5*lane_id));
    }

    /* Alignment Status */
    dskw_align = FALSE;
    dskw_align_loss_lh = FALSE;
    if ((func_mode == CAPI_MODE_40G) || (func_mode == CAPI_MODE_50G) || (func_mode == CAPI_MODE_100G)) {   /* For MULTILANE BASER */
        dskw_align = pcsrx_stat_ptr->pcs_dskw_align_stat;
        dskw_align_loss_lh = pcsrx_stat_ptr->pcs_dskw_align_loss_sticky;
    }

    /* Block Lock @ 10G/25G or Align Lock @ 40G/50G/100G */
    block_lock    = FALSE;
    block_lock_ll = TRUE;
    if ((func_mode == CAPI_MODE_10G) || (func_mode == CAPI_MODE_25G)) {   /* For SINGLELANE BASER */
        for (lane_id=0; lane_id<4; lane_id++) {
            if (msbmask(lane_id) & pcs_bndl) {
                pcsl_mask =  msbmask(plp_millenio_pcsrx_lanes_inuse_25g10g_1ln[lane_id]) & block_lock_pcsl_raw;
                block_lock = (pcsl_mask) ? TRUE : FALSE;
                pcsl_mask  =  msbmask(plp_millenio_pcsrx_lanes_inuse_25g10g_1ln[lane_id]) & block_lolock_pcsl_lh_raw;
                block_lock_ll = (pcsl_mask) ? FALSE : TRUE;
            }
        }
    } else {    /* 40G/50G/100G */
        block_lock = dskw_align;    /* For MULTILANE BASER */
        block_lock_ll = (dskw_align_loss_lh) ? FALSE : TRUE;
    }


    /* MULTILANE BASER Statistics */
    if ((func_mode == CAPI_MODE_100G) || (func_mode == CAPI_MODE_50G) || (func_mode == CAPI_MODE_40G)) {
        /* ieee_pcs_lane_mapping */
        ERR_FUNC(plp_millenio_chal_pcsrx_ieee_lane_mapping_stat_get (phy_info_ptr, (ieee_pcsrx_stat_ptr->ieee_pcs_lane_mapping), pcsrx_stat_ptr, (pcs_lane_bndl_t) pcs_bndl, func_mode));

        /* ieee_bip_err_count_pcsln */
        ERR_FUNC(plp_millenio_chal_pcsrx_ieee_bip_err_count_get (phy_info_ptr, (ieee_pcsrx_stat_ptr->ieee_bip_err_count_pcsln), pcsrx_stat_ptr, (pcs_lane_bndl_t) pcs_bndl, func_mode));

        /* ieee_pcs_alignment_status_1 | ieee_pcs_alignment_status_2 */
        block_lock_pcsl = block_lock_pcsl_raw;
        (ieee_pcsrx_stat_ptr->ieee_pcs_alignment_status_1)  = (uint16_t) (block_lock_pcsl & 0xFF);   /* only ln 0..7 valid */

        if (func_mode == CAPI_MODE_100G)
            (ieee_pcsrx_stat_ptr->ieee_pcs_alignment_status_1) |= dskw_align ? msbmask(12) : 0; /* aggregated lane_align_status @12 */

        if (func_mode == CAPI_MODE_100G)
            (ieee_pcsrx_stat_ptr->ieee_pcs_alignment_status_2) = (uint16_t) ((block_lock_pcsl>>8) & 0xFFF); /* only ln 8..19 valid */

        /* ieee_pcs_alignment_status_3 | ieee_pcs_alignment_status_4 */
        am_lock_pcsl = am_lock_pcsl_raw;
        (ieee_pcsrx_stat_ptr->ieee_pcs_alignment_status_3) = (uint16_t) (am_lock_pcsl & 0xFF); /* only ln 0..7 valid */

        if (func_mode == CAPI_MODE_100G)
            (ieee_pcsrx_stat_ptr->ieee_pcs_alignment_status_4) = (uint16_t) ((am_lock_pcsl>>8) & 0xFFF); /* only ln 8..19 valid */

    }

    /* Other BASER Stats */

    /* ieee_baser_pcs_status_1 */
    ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_1 |= (block_lock) ? msbmask(0) : 0; /* block_lock @0 */
    ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_1 |= (pcsrx_stat_ptr->pcs_hiber_stat) ? msbmask(1) : 0; /* high_ber @1 */
    ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_1 |= (pcsrx_stat_ptr->pcs_link_stat) ? msbmask(12) : 0; /* receive_link_status @12 */

    /* ieee_baser_pcs_status_2 */
    ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_2 |= ((uint16_t) (pcsrx_stat_ptr->pcs_ber_cnt & 0x3F)) << 8;    /* ber_cnt_low[5:0] @8..13 */
    ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_2 |= (pcsrx_stat_ptr->pcs_hiber_sticky) ? msbmask(14) : 0;   /* latched_high_ber @14 */
    ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_2  = (ieee_pcsrx_stat_ptr->ieee_baser_pcs_status_2 & ~msbmask(15)) | ((block_lock_ll) ? msbmask(15) : 0);  /* latched block_lock @15 */

    /* ieee_ber_high_order_counter */
    ieee_pcsrx_stat_ptr->ieee_ber_high_order_counter = (uint16_t) (pcsrx_stat_ptr->pcs_ber_cnt>>6);    /* ber_cnt_high[21:6] @0..15 */

    return RR_SUCCESS;
}

return_result_t plp_millenio_pcs_get_pcsrx_info (capi_phy_info_t* phy_info_ptr, capi_pcs_dump_status_t* capi_pcs_dump_status_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode)
{
    capi_ieee_pcs_rx_status_t* ieee_pcsrx_sts_ptr = &(capi_pcs_dump_status_ptr->ieee_pcs_sts);  
    capi_pcs_rx_status_t*      pcsrx_sts_ptr        = &(capi_pcs_dump_status_ptr->pcs_sts); 

    plp_millenio_util_memset ((void*) pcsrx_sts_ptr, 0, sizeof(capi_pcs_rx_status_t));
    plp_millenio_util_memset ((void*) ieee_pcsrx_sts_ptr, 0, sizeof(capi_ieee_pcs_rx_status_t));

    if (capi_pcs_dump_status_ptr->pcs_mode == CAPI_PCS_CLIENT) {
        ERR_FUNC(plp_millenio_chal_egr_pcsrx_stat_all_get (phy_info_ptr, pcsrx_sts_ptr, port_entry_ptr, func_mode));
        ERR_FUNC(plp_millenio_chal_egr_pcsrx_ieee_stat_all_get (phy_info_ptr, pcsrx_sts_ptr, ieee_pcsrx_sts_ptr, port_entry_ptr, func_mode));
    } else if (capi_pcs_dump_status_ptr->pcs_mode == CAPI_PCS_LINE) {
        ERR_FUNC(plp_millenio_chal_igr_pcsrx_stat_all_get (phy_info_ptr, pcsrx_sts_ptr, port_entry_ptr));
        ERR_FUNC(plp_millenio_chal_igr_pcsrx_ieee_stat_all_get (phy_info_ptr, pcsrx_sts_ptr, ieee_pcsrx_sts_ptr, port_entry_ptr, func_mode));
    } else {
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    return RR_SUCCESS;
}



