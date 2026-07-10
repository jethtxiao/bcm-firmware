/**
 * @file     capi_irq_internal.c
 * @author   FW Team
 * @date     10-23-2018
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   port map file
 *
 * @section
 * 
 */

#include "capi_irq_internal.h"
#include "millenio2_regs_public.h"
#include "millenio2_fw_regs_public.h"
#include "capi_log.h"
#include "access.h"
#include "common_util.h"
#include "capi_common.h"


static uint32_t plp_millenio_line_pcsrcv_lane_irq_regs [4] = {
    QUAD_SLV01_LI_PCSRCV_LANE0_IRQ_STS_REG_IRQ_INT,
    QUAD_SLV01_LI_PCSRCV_LANE1_IRQ_STS_REG_IRQ_INT,
    QUAD_SLV01_LI_PCSRCV_LANE2_IRQ_STS_REG_IRQ_INT,
    QUAD_SLV01_LI_PCSRCV_LANE3_IRQ_STS_REG_IRQ_INT,
};

static uint32_t plp_millenio_host_pcsrcv_lane_irq_regs [4][2] = {
    { QUAD_SLV01_CL0_PCSRCV_LANE0_IRQ_STS_REG_IRQ_INT, QUAD_SLV01_CL1_PCSRCV_LANE0_IRQ_STS_REG_IRQ_INT },
    { QUAD_SLV01_CL0_PCSRCV_LANE1_IRQ_STS_REG_IRQ_INT, QUAD_SLV01_CL1_PCSRCV_LANE1_IRQ_STS_REG_IRQ_INT },
    { QUAD_SLV01_CL0_PCSRCV_LANE2_IRQ_STS_REG_IRQ_INT, QUAD_SLV01_CL1_PCSRCV_LANE2_IRQ_STS_REG_IRQ_INT },
    { QUAD_SLV01_CL0_PCSRCV_LANE3_IRQ_STS_REG_IRQ_INT, QUAD_SLV01_CL1_PCSRCV_LANE3_IRQ_STS_REG_IRQ_INT },
};

static uint32_t plp_millenio_host_pcsrcv_dskw_align_irq_regs [2] = {
    QUAD_SLV01_CL0_PCSRCV_DSKW0_BUFF_CLSN_IRQ_STS_REG_IRQ_INT,
    QUAD_SLV01_CL1_PCSRCV_DSKW0_BUFF_CLSN_IRQ_STS_REG_IRQ_INT,
};

static uint32_t plp_millenio_host_pcstmt_irq_regs [2] = {
    QUAD_SLV01_CL0_PCSTMT_GBOX_CLSN_IRQ_STS_REG_IRQ_INT,
    QUAD_SLV01_CL1_PCSTMT_GBOX_CLSN_IRQ_STS_REG_IRQ_INT,
};

extern return_stat_t plp_millenio_capi_get_port_entry_from_capi(capi_config_info_t* config_info_ptr, capi_port_entry_t* capi_get_port_entry);
extern const capi_port_irq_entry_t plp_millenio_ports_irq[];

return_stat_t plp_millenio_capi_get_port_irq_entry_from_capi (capi_port_entry_t* port_entry_ptr, capi_port_irq_entry_t* port_irq_entry_ptr)
{
    int port_idx;
    return_stat_t ret_code = PORT_NO_MATCH;

    for (port_idx=0; port_idx < plp_millenio_capi_port_irq_entries; port_idx++)
    {
        if (plp_millenio_ports_irq[port_idx].port_enum == port_entry_ptr->port_type) 
        {
            memcpy(port_irq_entry_ptr, &plp_millenio_ports_irq[port_idx], sizeof(capi_port_irq_entry_t));
            ret_code = PORT_MATCH_FOUND;
        }
    }

    if (ret_code == PORT_NO_MATCH)
        CAPI_LOG_INFO("!!! No match found in port entry search !!!\n");

    return ret_code;
}

uint8_t plp_millenio_get_lowest_idx_from_mask (uint16_t mask)
{
    uint8_t idx = 0;
    for (idx=0; idx<16; idx++) {
        if (msbmask(idx) & mask)    return idx;
    }
    return 0;
}


/**
 * @brief      plp_millenio_igr_pmd_irq_get (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
 * @details    This API is used to get the physical lane IRQ status for LW lanes of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return physical lane irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_pmd_irq_get (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
{
    uint16_t rdata;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if (irq_entry_ptr->cdr_unlock_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->cdr_unlock_irq_mask);
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_LI_LOSS_CDR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->cdr_unlock_irq_mask));
        irq_sts_ptr->cdr_unlock_irq = (rdata & 0xFF) >> idx;
    } 

    if (irq_entry_ptr->los_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->los_irq_mask);
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_LI_LOSS_CDR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->los_irq_mask));
        irq_sts_ptr->los_irq = (rdata & 0xFF00) >> idx;
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_pmd_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the physical lane IRQ status for LW lanes of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: a pointer to physical lane irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_pmd_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
{
    uint16_t wdata;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if (irq_entry_ptr->cdr_unlock_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->cdr_unlock_irq_mask);
        wdata = (irq_entry_ptr->cdr_unlock_irq_mask) & (irq_sts_ptr->cdr_unlock_irq << idx);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_LI_LOSS_CDR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->cdr_unlock_irq_mask, wdata);
    } 

    if (irq_entry_ptr->los_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->los_irq_mask);
        wdata = (irq_entry_ptr->los_irq_mask) & (irq_sts_ptr->los_irq << idx);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_LI_LOSS_CDR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->los_irq_mask, wdata);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_rptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
 * @details    This API is used to get the fifo clsn IRQ status for RPTR dpath of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_rptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
{
    uint16_t rdata;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if (irq_entry_ptr->pfifo_clsn_irq_mask[0]) {
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_RPTR_INGRS0_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->pfifo_clsn_irq_mask[0]));
        irq_sts_ptr->rptr_fifogbox_clsn_irq[0] |= (rdata & 0x0007) ? 0x80 : 0;
        irq_sts_ptr->rptr_fifogbox_clsn_irq[0] |= (rdata & 0x0038) ? 0x40 : 0;
        irq_sts_ptr->rptr_fifogbox_clsn_irq[0] |= (rdata & 0x01C0) ? 0x20 : 0;
        irq_sts_ptr->rptr_fifogbox_clsn_irq[0] |= (rdata & 0x0E00) ? 0x10 : 0;
        irq_sts_ptr->rptr_fifogbox_clsn_irq[0] |= (rdata & 0x3000) ? 0x08 : 0;
        irq_sts_ptr->rptr_fifogbox_clsn_irq[0] |= (rdata & 0xC000) ? 0x04 : 0;
    } 

    if (irq_entry_ptr->pfifo_clsn_irq_mask[1]) {
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_RPTR_INGRS1_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->pfifo_clsn_irq_mask[1]));
        irq_sts_ptr->rptr_fifogbox_clsn_irq[0] |= (rdata & 0x3) ? 0x02 : 0;
        irq_sts_ptr->rptr_fifogbox_clsn_irq[0] |= (rdata & 0xC) ? 0x01 : 0;
        irq_sts_ptr->rptr_fifogbox_clsn_irq[1] |= (rdata & 0xFF0) >> 4;
    } 

    if (irq_entry_ptr->pfifo_clsn_irq_mask[2]) {
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_RPTR_INGRS2_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->pfifo_clsn_irq_mask[2]));
        irq_sts_ptr->rptr_fifogbox_clsn_irq[1] |= (rdata & 0xFF);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_rptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the fifo clsn IRQ status for RPTR dpath of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_rptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
{
    uint16_t wdata;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;
    if (irq_entry_ptr->pfifo_clsn_irq_mask[0]) {
        wdata  = (irq_sts_ptr->rptr_fifogbox_clsn_irq[0] & 0x80) ? 0x0007 : 0;
        wdata |= (irq_sts_ptr->rptr_fifogbox_clsn_irq[0] & 0x40) ? 0x0038 : 0;
        wdata |= (irq_sts_ptr->rptr_fifogbox_clsn_irq[0] & 0x20) ? 0x01C0 : 0;
        wdata |= (irq_sts_ptr->rptr_fifogbox_clsn_irq[0] & 0x10) ? 0x0E00 : 0;
        wdata |= (irq_sts_ptr->rptr_fifogbox_clsn_irq[0] & 0x08) ? 0x3000 : 0;
        wdata |= (irq_sts_ptr->rptr_fifogbox_clsn_irq[0] & 0x04) ? 0xC000 : 0;
        if (wdata & irq_entry_ptr->pfifo_clsn_irq_mask[0])
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_RPTR_INGRS0_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->pfifo_clsn_irq_mask[0], wdata);
    } 

    if (irq_entry_ptr->pfifo_clsn_irq_mask[1]) {
        wdata  = (irq_sts_ptr->rptr_fifogbox_clsn_irq[0] & 0x02) ? 0x03 : 0;
        wdata |= (irq_sts_ptr->rptr_fifogbox_clsn_irq[0] & 0x01) ? 0x0C : 0;
        wdata |= (irq_sts_ptr->rptr_fifogbox_clsn_irq[1] & 0xFF) << 4;
        if (wdata & irq_entry_ptr->pfifo_clsn_irq_mask[1])
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_RPTR_INGRS1_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->pfifo_clsn_irq_mask[1], wdata);
    } 

    if (irq_entry_ptr->pfifo_clsn_irq_mask[2]) {
        wdata = (irq_sts_ptr->rptr_fifogbox_clsn_irq[1] & 0xFF);
        if (wdata & irq_entry_ptr->pfifo_clsn_irq_mask[2])
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_RPTR_INGRS2_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->pfifo_clsn_irq_mask[2], wdata);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_nrptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
 * @details    This API is used to get the fifo clsn IRQ status for non-RPTR dpath of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_nrptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
{
    uint16_t rdata;
    uint8_t idx;

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;

    if (irq_entry_ptr->afifo_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->afifo_clsn_irq_mask);
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, GP_IGR_AFIFO_CLSN_IRQ_STAT, irq_entry_ptr->afifo_clsn_irq_mask));
        irq_sts_ptr->nrptr_afifo_clsn_irq = (rdata >> idx);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_nrptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the fifo clsn IRQ status for non-RPTR dpath of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_nrptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
{
    uint16_t wdata;
    uint8_t idx;

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;

    if (irq_entry_ptr->afifo_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->afifo_clsn_irq_mask);
        wdata = (irq_entry_ptr->afifo_clsn_irq_mask) & (irq_sts_ptr->nrptr_afifo_clsn_irq << idx);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, GP_IGR_AFIFO_CLSN_IRQ_CLR_CTRL, irq_entry_ptr->afifo_clsn_irq_mask, wdata);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_fecdec_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr)
 * @details    This API is used to get the FEC decoder IRQ status for ingress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return fec decoder irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_fecdec_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr)
{
    uint16_t rdata;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if ((irq_entry_ptr->igbox_clsn_irq_mask) || (irq_entry_ptr->dgbox_clsn_irq_mask)) {
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_LI_FEC_DEC_GBOX_IRQ_STS_REG_IRQ_INT, (irq_entry_ptr->igbox_clsn_irq_mask | irq_entry_ptr->dgbox_clsn_irq_mask)));
        rdata |= (rdata >> 4);
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->igbox_clsn_irq_mask);
        irq_sts_ptr->igbox_clsn_irq = ((rdata & 0xF) >> idx);
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->dgbox_clsn_irq_mask);
        irq_sts_ptr->dgbox_clsn_irq = ((rdata & 0xF00) >> idx);
    } 

    if (irq_entry_ptr->am_unlock_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->am_unlock_irq_mask);
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_LI_FEC_DEC_AM_LOCK_UNLOCK_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->am_unlock_irq_mask));
        irq_sts_ptr->am_unlock_irq = ((rdata & 0xFF) >> idx);
    } 

    if (irq_entry_ptr->xdec_err_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->xdec_err_irq_mask);
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_LI_XDEC_ERR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->xdec_err_irq_mask));
        irq_sts_ptr->xdec_err_irq = ((rdata & 0xF0) >> idx);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_fecdec_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the FEC decoder IRQ status for ingress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: this pointer return fec decoder irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_fecdec_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr)
{
    uint16_t wdata;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if ((irq_entry_ptr->igbox_clsn_irq_mask) || (irq_entry_ptr->dgbox_clsn_irq_mask)) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->igbox_clsn_irq_mask);
        wdata = (irq_entry_ptr->igbox_clsn_irq_mask) & ((irq_sts_ptr->igbox_clsn_irq)<<idx);
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->dgbox_clsn_irq_mask);
        wdata |= (irq_entry_ptr->dgbox_clsn_irq_mask) & ((irq_sts_ptr->dgbox_clsn_irq)<<idx);
        wdata |= (wdata << 4);
        if (wdata) 
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_LI_FEC_DEC_GBOX_IRQ_STS_REG_IRQ_INT, (irq_entry_ptr->igbox_clsn_irq_mask | irq_entry_ptr->dgbox_clsn_irq_mask), wdata);
    } 

    if (irq_entry_ptr->am_unlock_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->am_unlock_irq_mask);
        wdata = (irq_entry_ptr->am_unlock_irq_mask) & ((irq_sts_ptr->am_unlock_irq)<<idx);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_LI_FEC_DEC_AM_LOCK_UNLOCK_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->am_unlock_irq_mask, wdata);
    } 

    if (irq_entry_ptr->xdec_err_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->xdec_err_irq_mask);
        wdata = (irq_entry_ptr->xdec_err_irq_mask) & ((irq_sts_ptr->xdec_err_irq)<<idx);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_LI_XDEC_ERR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->xdec_err_irq_mask, wdata);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_fecenc_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr)
 * @details    This API is used to get the FEC encoder IRQ status for ingress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return fec encoder irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_fecenc_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr)
{
    uint16_t rdata, rmask;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    rmask = (irq_entry_ptr->xenc_err_irq_mask) | (irq_entry_ptr->ofifo_clsn_irq_mask);
    if (rmask) {
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_CL_FEC_ENC_PFIFO_IRQ_STS_REG_IRQ_INT, rmask));
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->xenc_err_irq_mask);
        irq_sts_ptr->xenc_err_irq = ((rdata & 0xF000) >> idx);
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->ofifo_clsn_irq_mask);
        irq_sts_ptr->dgbox_clsn_irq = ((rdata & 0xFF) >> idx);
    } 

    if (irq_entry_ptr->dgbox_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->dgbox_clsn_irq_mask);
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_CL_FEC_ENC_GBOX_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->dgbox_clsn_irq_mask));
        rdata |= (rdata >> 4);
        irq_sts_ptr->dgbox_clsn_irq = ((rdata & 0xF) >> idx);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_fecenc_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the FEC encoder IRQ status for ingress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: this pointer return fec encoder irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_fecenc_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr)
{
    uint16_t wdata, wmask;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    wmask = (irq_entry_ptr->xenc_err_irq_mask) | (irq_entry_ptr->ofifo_clsn_irq_mask);
    if (wmask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->xenc_err_irq_mask);
        wdata = (irq_entry_ptr->xenc_err_irq_mask) & (irq_sts_ptr->xenc_err_irq << idx);
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->ofifo_clsn_irq_mask);
        wdata |= (irq_entry_ptr->ofifo_clsn_irq_mask) & (irq_sts_ptr->dgbox_clsn_irq << idx);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_CL_FEC_ENC_PFIFO_IRQ_STS_REG_IRQ_INT, wmask, wdata);
    } 

    if (irq_entry_ptr->dgbox_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->dgbox_clsn_irq_mask);
        wdata = (irq_entry_ptr->dgbox_clsn_irq_mask) & (irq_sts_ptr->dgbox_clsn_irq << idx);
        wdata |= (wdata << 4);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_CL_FEC_ENC_GBOX_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->dgbox_clsn_irq_mask, wdata);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_pcsrcv_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr)
 * @details    This API is used to get the PCS receive IRQ status for ingress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return PCS receive irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_pcsrcv_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr)
{
    uint16_t rdata;
    uint8_t idx, phylane, actlane;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    actlane = 0;
    for (phylane=0; phylane<4; phylane++) {
        if (irq_entry_ptr->lane_igbox_clsn_irq_mask[phylane] || irq_entry_ptr->lane_lobl_irq_mask[phylane] || irq_entry_ptr->lane_loaml_irq_mask[phylane]) {
            ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, plp_millenio_line_pcsrcv_lane_irq_regs[phylane], irq_entry_ptr->lane_igbox_clsn_irq_mask[phylane]));
            idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->lane_igbox_clsn_irq_mask[phylane]);
            irq_sts_ptr->lane_igbox_clsn_irq[actlane] = (rdata >> idx);
            idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->lane_lobl_irq_mask[phylane]);
            irq_sts_ptr->lane_lobl_irq[actlane] = (rdata >> idx);
            idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->lane_loaml_irq_mask[phylane]);
            irq_sts_ptr->lane_loaml_irq[actlane++] = (rdata >> idx);
        } 
    }

    if (irq_entry_ptr->dskw_loa_irq_mask) {
        /** Commenting out since Coverity is complaining about id value not used...
         ** idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->dskw_loa_irq_mask); 
         **/
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_LI_PCSRCV_DESK_ALIGN_LOSS_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->dskw_loa_irq_mask));
        irq_sts_ptr->dskw_loa_irq = (rdata) ? 0x1 : 0x0;
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_pcsrcv_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the PCS receive IRQ status for ingress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: a pointer to PCS receive irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_pcsrcv_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr)
{
    uint16_t wdata, wmask;
    uint8_t idx, phylane, actlane;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    actlane = 0;
    for (phylane=0; phylane<4; phylane++) {
        wmask = irq_entry_ptr->lane_igbox_clsn_irq_mask[phylane] | irq_entry_ptr->lane_lobl_irq_mask[phylane] | irq_entry_ptr->lane_loaml_irq_mask[phylane];
        if (wmask) {
            idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->lane_igbox_clsn_irq_mask[phylane]);
            wdata = (irq_entry_ptr->lane_igbox_clsn_irq_mask[phylane]) & ((irq_sts_ptr->lane_igbox_clsn_irq[actlane])<<idx);
            idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->lane_lobl_irq_mask[phylane]);
            wdata |= (irq_entry_ptr->lane_lobl_irq_mask[phylane]) & ((irq_sts_ptr->lane_lobl_irq[actlane])<<idx);
            idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->lane_loaml_irq_mask[phylane]);
            wdata |= (irq_entry_ptr->lane_loaml_irq_mask[phylane]) & ((irq_sts_ptr->lane_loaml_irq[actlane])<<idx);

            if (wdata)
                hsip_wr_fields(phy_info_ptr, plp_millenio_line_pcsrcv_lane_irq_regs[phylane], wmask, wdata);
        } 
    }

    if (irq_entry_ptr->dskw_loa_irq_mask) {
        /** Commenting out since Coverity is complaining about idx value being unused...
         ** idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->dskw_loa_irq_mask);
         **/
        wdata = (irq_entry_ptr->dskw_loa_irq_mask) & ((irq_sts_ptr->dskw_loa_irq) ? 0x3 : 0);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_LI_PCSRCV_DESK_ALIGN_LOSS_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->dskw_loa_irq_mask, wdata);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_pcstmt_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr)
 * @details    This API is used to get the PCS transmit IRQ status for ingress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return PCS transmit irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_pcstmt_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr)
{
    uint16_t rdata;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if (irq_entry_ptr->ogbox_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->ogbox_clsn_irq_mask);
        ERR_HSIP( rdata = hsip_rd_fields(phy_info_ptr, plp_millenio_host_pcstmt_irq_regs[irq_entry_ptr->irq_inst], irq_entry_ptr->ogbox_clsn_irq_mask) );
        irq_sts_ptr->ogbox_clsn_irq = (rdata & 0xF) >> idx;
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_igr_pcstmt_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the PCS transmit IRQ status for ingress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: a pointer to PCS transmit irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_igr_pcstmt_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr)
{
    uint16_t wdata;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if (irq_entry_ptr->ogbox_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->ogbox_clsn_irq_mask);
        wdata = (irq_entry_ptr->ogbox_clsn_irq_mask) & (irq_sts_ptr->ogbox_clsn_irq << idx);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, plp_millenio_host_pcstmt_irq_regs[irq_entry_ptr->irq_inst], irq_entry_ptr->ogbox_clsn_irq_mask, wdata);
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_dbg_igr_port_status_irq_get (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr)
 * @details    This API is used to get the link status IRQ status for ingress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  config_info_ptr: a pointer to config info for selected PORT
 * @param[out] irq_sts_ptr: a pointer to ingress path link down irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_dbg_igr_port_status_irq_get (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr)
{
    capi_port_entry_t port_entry;
    capi_port_irq_entry_t port_irq_entry;

    plp_millenio_util_memset(irq_sts_ptr, 0, sizeof(capi_port_irq_t));

    if(plp_millenio_capi_get_port_entry_from_capi(config_info_ptr, (&port_entry)) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input parameter to get multi port entries.\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    if(plp_millenio_capi_get_port_irq_entry_from_capi((&port_entry), (&port_irq_entry)) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input parameter to get no port entries.\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* PMD IRQ status */
    ERR_FUNC( plp_millenio_igr_pmd_irq_get (phy_info_ptr, &(port_irq_entry.igr_pmd_irq_entry), &(irq_sts_ptr->pmd_irq)) );

    /* FEC DEC IRQ status */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
        (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
        (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) { 
        ERR_FUNC( plp_millenio_igr_fecdec_irq_get (phy_info_ptr, &(port_irq_entry.igr_fecdec_irq_entry), &(irq_sts_ptr->fecdec_irq)) );
    }

    /* PCS RCV IRQ status */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_PCS)) {
        ERR_FUNC( plp_millenio_igr_pcsrcv_irq_get (phy_info_ptr, &(port_irq_entry.igr_pcsrcv_irq_entry), &(irq_sts_ptr->pcsrcv_irq)) );
    }

    if ( (irq_sts_ptr->pmd_irq.cdr_unlock_irq)             ||
         (irq_sts_ptr->pmd_irq.los_irq)                    ||
         (irq_sts_ptr->fecdec_irq.igbox_clsn_irq)          ||
         (irq_sts_ptr->fecdec_irq.am_unlock_irq)           ||
         (irq_sts_ptr->fecdec_irq.dgbox_clsn_irq)          ||
         (irq_sts_ptr->fecdec_irq.xdec_err_irq)            ||
         (irq_sts_ptr->pcsrcv_irq.lane_igbox_clsn_irq[0])  ||
         (irq_sts_ptr->pcsrcv_irq.lane_igbox_clsn_irq[1])  ||
         (irq_sts_ptr->pcsrcv_irq.lane_igbox_clsn_irq[2])  ||
         (irq_sts_ptr->pcsrcv_irq.lane_igbox_clsn_irq[3])  ||
         (irq_sts_ptr->pcsrcv_irq.lane_lobl_irq[0])        ||
         (irq_sts_ptr->pcsrcv_irq.lane_lobl_irq[1])        ||
         (irq_sts_ptr->pcsrcv_irq.lane_lobl_irq[2])        ||
         (irq_sts_ptr->pcsrcv_irq.lane_lobl_irq[3])        ||
         (irq_sts_ptr->pcsrcv_irq.lane_loaml_irq[0])       ||
         (irq_sts_ptr->pcsrcv_irq.lane_loaml_irq[1])       ||
         (irq_sts_ptr->pcsrcv_irq.lane_loaml_irq[2])       ||
         (irq_sts_ptr->pcsrcv_irq.lane_loaml_irq[3])       ||
         (irq_sts_ptr->pcsrcv_irq.dskw_loa_irq) )
    {
        irq_sts_ptr->link_sts_irq = CAPI_LINK_STATUS_DOWN;
    } 
    else
    {
        irq_sts_ptr->link_sts_irq = CAPI_LINK_STATUS_UP;
    }

    /* Central DPath FIFO IRQ status */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_NA) && (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_NA)) {
        ERR_FUNC( plp_millenio_igr_rptr_fifo_irq_get (phy_info_ptr, &(port_irq_entry.igr_fifo_irq_entry), &(irq_sts_ptr->fifo_irq)) );
    } else {
        ERR_FUNC( plp_millenio_igr_nrptr_fifo_irq_get (phy_info_ptr, &(port_irq_entry.igr_fifo_irq_entry), &(irq_sts_ptr->fifo_irq)) );
    }

    /* FEC ENC IRQ status */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
        (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
        (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) { 
        ERR_FUNC( plp_millenio_igr_fecenc_irq_get (phy_info_ptr, &(port_irq_entry.igr_fecenc_irq_entry), &(irq_sts_ptr->fecenc_irq)) );
    }

    /* PCS TMT IRQ status */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_PCS)) {
        ERR_FUNC( plp_millenio_igr_pcstmt_irq_get (phy_info_ptr, &(port_irq_entry.igr_pcstmt_irq_entry), &(irq_sts_ptr->pcstmt_irq)) );
    }

    /* Complete DPath Fault Status IRQ */
    if ( (irq_sts_ptr->link_sts_irq == CAPI_LINK_STATUS_DOWN)   ||
         (irq_sts_ptr->fecenc_irq.dgbox_clsn_irq)               || 
         (irq_sts_ptr->fecenc_irq.xenc_err_irq)                 || 
         (irq_sts_ptr->fecenc_irq.ofifo_clsn_irq)               || 
         (irq_sts_ptr->pcstmt_irq.ogbox_clsn_irq)               || 
         (irq_sts_ptr->fifo_irq.rptr_fifogbox_clsn_irq[0])      || 
         (irq_sts_ptr->fifo_irq.rptr_fifogbox_clsn_irq[1]) )
    {
        irq_sts_ptr->fault_sts_irq = CAPI_FAULT_STATUS_INFAULT;
    }
    else 
    {
        irq_sts_ptr->fault_sts_irq = CAPI_FAULT_STATUS_NOFAULT;
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_dbg_igr_port_status_irq_clear (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the link status IRQ status for ingress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  config_info_ptr: a pointer to config info for selected PORT
 * @param[in]  irq_sts_ptr: a pointer to ingress path link down irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_dbg_igr_port_status_irq_clear (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr)
{
    capi_port_entry_t port_entry;
    capi_port_irq_entry_t port_irq_entry;

    if(plp_millenio_capi_get_port_entry_from_capi(config_info_ptr, (&port_entry)) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input parameter to get multi port entries.\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    if(plp_millenio_capi_get_port_irq_entry_from_capi((&port_entry), (&port_irq_entry)) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input parameter to get multi port entries.\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* PMD IRQ status */
    ERR_FUNC( plp_millenio_igr_pmd_irq_clear (phy_info_ptr, &(port_irq_entry.igr_pmd_irq_entry), &(irq_sts_ptr->pmd_irq)) );

    /* FEC DEC IRQ status */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
        (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
        (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) { 
        ERR_FUNC( plp_millenio_igr_fecdec_irq_clear (phy_info_ptr, &(port_irq_entry.igr_fecdec_irq_entry), &(irq_sts_ptr->fecdec_irq)) );
    }

    /* PCS RCV IRQ status */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_PCS)) {
        ERR_FUNC( plp_millenio_igr_pcsrcv_irq_clear (phy_info_ptr, &(port_irq_entry.igr_pcsrcv_irq_entry), &(irq_sts_ptr->pcsrcv_irq)) );
    }

    /* Central DPath FIFO IRQ status */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_NA) && (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_NA)) {
        ERR_FUNC( plp_millenio_igr_rptr_fifo_irq_clear (phy_info_ptr, &(port_irq_entry.igr_fifo_irq_entry), &(irq_sts_ptr->fifo_irq)) );
    } else {
        ERR_FUNC( plp_millenio_igr_nrptr_fifo_irq_clear (phy_info_ptr, &(port_irq_entry.igr_fifo_irq_entry), &(irq_sts_ptr->fifo_irq)) );
    }

    /* FEC ENC IRQ status */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
        (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
        (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) { 
        ERR_FUNC( plp_millenio_igr_fecenc_irq_clear (phy_info_ptr, &(port_irq_entry.igr_fecenc_irq_entry), &(irq_sts_ptr->fecenc_irq)) );
    }

    /* PCS TMT IRQ status */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_PCS)) {
        ERR_FUNC( plp_millenio_igr_pcstmt_irq_clear (phy_info_ptr, &(port_irq_entry.igr_pcstmt_irq_entry), &(irq_sts_ptr->pcstmt_irq)) );
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_pmd_irq_get (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
 * @details    This API is used to get the physical lane IRQ status for BH lanes of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return physical lane irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_pmd_irq_get (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
{
    uint16_t rdata;
    uint8_t idx, quad, quad_m8;

    for (quad=0; quad<2; quad++) {
        if ((irq_entry_ptr->irq_quad == (capi_q0q1_t) quad) || (irq_entry_ptr->irq_quad == CW_QUAD_Q01)) {
            phy_info_ptr->base_addr = (quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
            quad_m8 = (irq_entry_ptr->irq_quad == CW_QUAD_Q01) ? (quad << 3) : 0;

            if (irq_entry_ptr->cdr_unlock_irq_mask) {
                idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->cdr_unlock_irq_mask);
                ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_CL_LOSS_CDR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->cdr_unlock_irq_mask));
                irq_sts_ptr->cdr_unlock_irq |= (((rdata & 0xFF) >> idx) << quad_m8);
            }

            if (irq_entry_ptr->los_irq_mask) {
                idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->los_irq_mask);
                ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_CL_LOSS_CDR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->los_irq_mask));
                irq_sts_ptr->los_irq |= (((rdata & 0xFF00) >> idx) << quad_m8);
            }
        }
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_pmd_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the physical lane IRQ status for BH lanes of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return physical lane irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_pmd_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
{
    uint16_t wdata;
    uint8_t idx, quad, quad_m8;

    for (quad=0; quad<2; quad++) {
        if ((irq_entry_ptr->irq_quad == (capi_q0q1_t) quad) || (irq_entry_ptr->irq_quad == CW_QUAD_Q01)) {
            phy_info_ptr->base_addr = (quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;
            quad_m8 = (irq_entry_ptr->irq_quad == CW_QUAD_Q01) ? (quad << 3) : 0;

            if (irq_entry_ptr->cdr_unlock_irq_mask) {
                idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->cdr_unlock_irq_mask);
                wdata = (irq_entry_ptr->cdr_unlock_irq_mask) & ((irq_sts_ptr->cdr_unlock_irq << idx) >> quad_m8);
                if (wdata)
                    hsip_wr_fields(phy_info_ptr, QUAD_SLV01_CL_LOSS_CDR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->cdr_unlock_irq_mask, wdata);
            }

            if (irq_entry_ptr->los_irq_mask) {
                idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->los_irq_mask);
                wdata = (irq_entry_ptr->los_irq_mask) & ((irq_sts_ptr->los_irq << idx) >> quad_m8);
                if (wdata)
                    hsip_wr_fields(phy_info_ptr, QUAD_SLV01_CL_LOSS_CDR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->los_irq_mask, wdata);
            }
        }
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_rptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
 * @details    This API is used to get the fifo clsn IRQ status for RPTR dpath of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_rptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
{
    uint16_t rdata;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if (irq_entry_ptr->pfifo_clsn_irq_mask[0]) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->pfifo_clsn_irq_mask[0]);
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_RPTR_EGR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->pfifo_clsn_irq_mask[0]));
        rdata |= (rdata >> 8);
        irq_sts_ptr->rptr_fifogbox_clsn_irq[0] = (rdata & 0xFF) >> idx;
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_rptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the fifo clsn IRQ status for RPTR dpath of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_rptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
{
    uint16_t wdata;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if (irq_entry_ptr->pfifo_clsn_irq_mask[0]) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->pfifo_clsn_irq_mask[0]);
        wdata = (irq_entry_ptr->pfifo_clsn_irq_mask[0]) & (irq_sts_ptr->rptr_fifogbox_clsn_irq[0] << idx);
        wdata |= (wdata << 8);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_RPTR_EGR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->pfifo_clsn_irq_mask[0], wdata);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_nrptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
 * @details    This API is used to get the fifo clsn IRQ status for non-RPTR dpath of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_nrptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
{
    uint16_t rdata;
    uint8_t idx;

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;

    if (irq_entry_ptr->afifo_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->afifo_clsn_irq_mask);
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, GP_EGR_AFIFO_CLSN_IRQ_STAT, irq_entry_ptr->afifo_clsn_irq_mask));
        irq_sts_ptr->nrptr_afifo_clsn_irq = (rdata >> idx);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_nrptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the fifo clsn IRQ status for non-RPTR dpath of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_nrptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
{
    uint16_t wdata;
    uint8_t idx;

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;

    if (irq_entry_ptr->afifo_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->afifo_clsn_irq_mask);
        wdata = (irq_entry_ptr->afifo_clsn_irq_mask) & (irq_sts_ptr->nrptr_afifo_clsn_irq << idx);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, GP_EGR_AFIFO_CLSN_IRQ_CLR_CTRL, irq_entry_ptr->afifo_clsn_irq_mask, wdata);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_fecdec_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr)
 * @details    This API is used to get the FEC decoder IRQ status for egress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return fec decoder irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_fecdec_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr)
{
    uint16_t rdata;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if (irq_entry_ptr->igbox_clsn_irq_mask) {
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_CL_FEC_DEC_IGBOX_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->igbox_clsn_irq_mask));
        rdata |= (rdata >> 8);
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->igbox_clsn_irq_mask);
        irq_sts_ptr->igbox_clsn_irq = ((rdata & 0xFF) >> idx);
    } 

    if (irq_entry_ptr->dgbox_clsn_irq_mask) {
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_CL_FEC_DEC_DGBOX_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->dgbox_clsn_irq_mask));
        rdata |= (rdata >> 4);
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->dgbox_clsn_irq_mask);
        irq_sts_ptr->dgbox_clsn_irq = ((rdata & 0xF) >> idx);
    } 

    if (irq_entry_ptr->am_unlock_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->am_unlock_irq_mask);
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_CL_FEC_DEC_AM_LOCK_UNLOCK_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->am_unlock_irq_mask));
        irq_sts_ptr->am_unlock_irq = ((rdata & 0xFF) >> idx);
    } 

    if (irq_entry_ptr->xdec_err_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->xdec_err_irq_mask);
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_CL_XDEC_ERR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->xdec_err_irq_mask));
        irq_sts_ptr->xdec_err_irq = ((rdata & 0xF0) >> idx);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_fecdec_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the FEC decoder IRQ status for egress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: this pointer return fec decoder irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_fecdec_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr)
{
    uint16_t wdata;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if (irq_entry_ptr->igbox_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->igbox_clsn_irq_mask);
        wdata = (irq_entry_ptr->igbox_clsn_irq_mask) & ((irq_sts_ptr->igbox_clsn_irq)<<idx);
        wdata |= (wdata << 8);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_CL_FEC_DEC_IGBOX_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->igbox_clsn_irq_mask, wdata);
    } 

    if (irq_entry_ptr->dgbox_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->dgbox_clsn_irq_mask);
        wdata = (irq_entry_ptr->dgbox_clsn_irq_mask) & ((irq_sts_ptr->dgbox_clsn_irq)<<idx);
        wdata |= (wdata << 4);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_CL_FEC_DEC_DGBOX_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->dgbox_clsn_irq_mask, wdata);
    } 

    if (irq_entry_ptr->am_unlock_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->am_unlock_irq_mask);
        wdata = (irq_entry_ptr->am_unlock_irq_mask) & ((irq_sts_ptr->am_unlock_irq)<<idx);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_CL_FEC_DEC_AM_LOCK_UNLOCK_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->am_unlock_irq_mask, wdata);
    } 

    if (irq_entry_ptr->xdec_err_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->xdec_err_irq_mask);
        wdata = (irq_entry_ptr->xdec_err_irq_mask) & ((irq_sts_ptr->xdec_err_irq)<<idx);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_CL_XDEC_ERR_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->xdec_err_irq_mask, wdata);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_fecenc_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr)
 * @details    This API is used to get the FEC encoder IRQ status for egress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return fec encoder irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_fecenc_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr)
{
    uint16_t rdata, rmask;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    rmask = (irq_entry_ptr->xenc_err_irq_mask) | (irq_entry_ptr->ofifo_clsn_irq_mask);
    if (rmask) {
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_LI_FEC_ENC_PFIFO_IRQ_STS_REG_IRQ_INT, rmask));
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->xenc_err_irq_mask);
        irq_sts_ptr->xenc_err_irq = ((rdata & 0xF000) >> idx);
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->ofifo_clsn_irq_mask);
        irq_sts_ptr->dgbox_clsn_irq = ((rdata & 0xF) >> idx);
    } 

    if (irq_entry_ptr->dgbox_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->dgbox_clsn_irq_mask);
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_LI_FEC_ENC_GBOX_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->dgbox_clsn_irq_mask));
        rdata |= (rdata >> 4);
        irq_sts_ptr->dgbox_clsn_irq = ((rdata & 0xF) >> idx);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_fecenc_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the FEC encoder IRQ status for egress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: this pointer return fec encoder irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_fecenc_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr)
{
    uint16_t wdata, wmask;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    wmask = (irq_entry_ptr->xenc_err_irq_mask) | (irq_entry_ptr->ofifo_clsn_irq_mask);
    if (wmask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->xenc_err_irq_mask);
        wdata = (irq_entry_ptr->xenc_err_irq_mask) & (irq_sts_ptr->xenc_err_irq << idx);
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->ofifo_clsn_irq_mask);
        wdata |= (irq_entry_ptr->ofifo_clsn_irq_mask) & (irq_sts_ptr->dgbox_clsn_irq << idx);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_LI_FEC_ENC_PFIFO_IRQ_STS_REG_IRQ_INT, wmask, wdata);
    } 

    if (irq_entry_ptr->dgbox_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->dgbox_clsn_irq_mask);
        wdata = (irq_entry_ptr->dgbox_clsn_irq_mask) & (irq_sts_ptr->dgbox_clsn_irq << idx);
        wdata |= (wdata << 4);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_LI_FEC_ENC_GBOX_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->dgbox_clsn_irq_mask, wdata);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_pcsrcv_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr)
 * @details    This API is used to get the PCS receive IRQ status for egress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return PCS receive irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_pcsrcv_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr)
{
    uint16_t rdata;
    uint8_t idx, phylane, actlane;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    actlane = 0;
    for (phylane=0; phylane<4; phylane++) {
        if (irq_entry_ptr->lane_igbox_clsn_irq_mask[phylane] || irq_entry_ptr->lane_lobl_irq_mask[phylane] || irq_entry_ptr->lane_loaml_irq_mask[phylane]) {
            ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, plp_millenio_host_pcsrcv_lane_irq_regs[phylane][irq_entry_ptr->irq_inst], irq_entry_ptr->lane_igbox_clsn_irq_mask[phylane]));
            idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->lane_igbox_clsn_irq_mask[phylane]);
            irq_sts_ptr->lane_igbox_clsn_irq[actlane] = (rdata >> idx);
            idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->lane_lobl_irq_mask[phylane]);
            irq_sts_ptr->lane_lobl_irq[actlane] = (rdata >> idx);
            idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->lane_loaml_irq_mask[phylane]);
            irq_sts_ptr->lane_loaml_irq[actlane++] = (rdata >> idx);
        } 
    }

    if (irq_entry_ptr->dskw_loa_irq_mask) {
        /** Commenting out since Coverity is complaining about idx being unused...
         ** idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->dskw_loa_irq_mask);
         **/
        ERR_HSIP(rdata = hsip_rd_fields(phy_info_ptr, plp_millenio_host_pcsrcv_dskw_align_irq_regs[irq_entry_ptr->irq_inst], irq_entry_ptr->dskw_loa_irq_mask));
        irq_sts_ptr->dskw_loa_irq = (rdata) ? 0x1 : 0x0;
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_pcsrcv_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the PCS receive IRQ status for egress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: a pointer to PCS receive irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_pcsrcv_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr)
{
    uint16_t wdata, wmask;
    uint8_t idx, phylane, actlane;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    actlane = 0;
    for (phylane=0; phylane<4; phylane++) {
        wmask = irq_entry_ptr->lane_igbox_clsn_irq_mask[phylane] | irq_entry_ptr->lane_lobl_irq_mask[phylane] | irq_entry_ptr->lane_loaml_irq_mask[phylane];
        if (wmask) {
            idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->lane_igbox_clsn_irq_mask[phylane]);
            wdata = (irq_entry_ptr->lane_igbox_clsn_irq_mask[phylane]) & ((irq_sts_ptr->lane_igbox_clsn_irq[actlane])<<idx);
            idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->lane_lobl_irq_mask[phylane]);
            wdata |= (irq_entry_ptr->lane_lobl_irq_mask[phylane]) & ((irq_sts_ptr->lane_lobl_irq[actlane])<<idx);
            idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->lane_loaml_irq_mask[phylane]);
            wdata |= (irq_entry_ptr->lane_loaml_irq_mask[phylane]) & ((irq_sts_ptr->lane_loaml_irq[actlane])<<idx);

            if (wdata)
                hsip_wr_fields(phy_info_ptr, plp_millenio_host_pcsrcv_lane_irq_regs[phylane][irq_entry_ptr->irq_inst], wmask, wdata);
        } 
    }

    if (irq_entry_ptr->dskw_loa_irq_mask) {
        /** Commenting out since Coverity is complaining about idx not being used...
         ** idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->dskw_loa_irq_mask);
         **/
        wdata = (irq_entry_ptr->dskw_loa_irq_mask) & ((irq_sts_ptr->dskw_loa_irq) ? 0x3 : 0);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, plp_millenio_host_pcsrcv_dskw_align_irq_regs[irq_entry_ptr->irq_inst], irq_entry_ptr->dskw_loa_irq_mask, wdata);
    } 

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_pcstmt_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr)
 * @details    This API is used to get the PCS transmit IRQ status for egress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[out] irq_sts_ptr: this pointer return PCS transmit irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_pcstmt_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr)
{
    uint16_t rdata;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if (irq_entry_ptr->ogbox_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->ogbox_clsn_irq_mask);
        ERR_HSIP( rdata = hsip_rd_fields(phy_info_ptr, QUAD_SLV01_LI_PCSTMT_GBOX_CLSN_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->ogbox_clsn_irq_mask) );
        irq_sts_ptr->ogbox_clsn_irq = (rdata & 0xF) >> idx;
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_egr_pcstmt_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the PCS transmit IRQ status for egress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
 * @param[in]  irq_sts_ptr: a pointer to PCS transmit irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_egr_pcstmt_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr)
{
    uint16_t wdata;
    uint8_t idx;

    phy_info_ptr->base_addr = (irq_entry_ptr->irq_quad == CW_QUAD_Q0) ? QUAD_SLV01_TOP_0_REGS : QUAD_SLV01_TOP_1_REGS;

    if (irq_entry_ptr->ogbox_clsn_irq_mask) {
        idx = plp_millenio_get_lowest_idx_from_mask (irq_entry_ptr->ogbox_clsn_irq_mask);
        wdata = (irq_entry_ptr->ogbox_clsn_irq_mask) & (irq_sts_ptr->ogbox_clsn_irq << idx);
        if (wdata)
            hsip_wr_fields(phy_info_ptr, QUAD_SLV01_LI_PCSTMT_GBOX_CLSN_IRQ_STS_REG_IRQ_INT, irq_entry_ptr->ogbox_clsn_irq_mask, wdata);
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_dbg_egr_port_status_irq_get (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr)
 * @details    This API is used to get the link status IRQ status for egress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  config_info_ptr: a pointer to config info for selected PORT
 * @param[out] irq_sts_ptr: a pointer to ingress path link down irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_dbg_egr_port_status_irq_get (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr)
{
    capi_port_entry_t port_entry;
    capi_port_irq_entry_t port_irq_entry;

    plp_millenio_util_memset(irq_sts_ptr, 0, sizeof(capi_port_irq_t));

    if(plp_millenio_capi_get_port_entry_from_capi(config_info_ptr, (&port_entry)) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input parameter to get multi port entries.\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    if(plp_millenio_capi_get_port_irq_entry_from_capi((&port_entry), (&port_irq_entry)) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input parameter to get no port entries.\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* PMD IRQ status */
    ERR_FUNC( plp_millenio_egr_pmd_irq_get (phy_info_ptr, &(port_irq_entry.egr_pmd_irq_entry), &(irq_sts_ptr->pmd_irq)) );

    /* FEC DEC IRQ status */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
        (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
        (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) { 
        ERR_FUNC( plp_millenio_egr_fecdec_irq_get (phy_info_ptr, &(port_irq_entry.egr_fecdec_irq_entry), &(irq_sts_ptr->fecdec_irq)) );
    }

    /* PCS RCV IRQ status */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_PCS)) {
        ERR_FUNC( plp_millenio_egr_pcsrcv_irq_get (phy_info_ptr, &(port_irq_entry.egr_pcsrcv_irq_entry), &(irq_sts_ptr->pcsrcv_irq)) );
    }

    /* Receive Link Status IRQ */
    if ( (irq_sts_ptr->pmd_irq.cdr_unlock_irq)              ||
         (irq_sts_ptr->pmd_irq.los_irq)                     ||
         (irq_sts_ptr->fecdec_irq.igbox_clsn_irq)           ||
         (irq_sts_ptr->fecdec_irq.am_unlock_irq)            ||
         (irq_sts_ptr->fecdec_irq.igbox_clsn_irq)           ||
         (irq_sts_ptr->fecdec_irq.dgbox_clsn_irq)           ||
         (irq_sts_ptr->fecdec_irq.xdec_err_irq)             ||
         (irq_sts_ptr->pcsrcv_irq.lane_igbox_clsn_irq[0])   ||
         (irq_sts_ptr->pcsrcv_irq.lane_igbox_clsn_irq[1])   ||
         (irq_sts_ptr->pcsrcv_irq.lane_igbox_clsn_irq[2])   ||
         (irq_sts_ptr->pcsrcv_irq.lane_igbox_clsn_irq[3])   ||
         (irq_sts_ptr->pcsrcv_irq.lane_lobl_irq[0])         ||
         (irq_sts_ptr->pcsrcv_irq.lane_lobl_irq[1])         ||
         (irq_sts_ptr->pcsrcv_irq.lane_lobl_irq[2])         ||
         (irq_sts_ptr->pcsrcv_irq.lane_lobl_irq[3])         ||
         (irq_sts_ptr->pcsrcv_irq.lane_loaml_irq[0])        ||
         (irq_sts_ptr->pcsrcv_irq.lane_loaml_irq[1])        ||
         (irq_sts_ptr->pcsrcv_irq.lane_loaml_irq[2])        ||
         (irq_sts_ptr->pcsrcv_irq.lane_loaml_irq[3])        ||
         (irq_sts_ptr->pcsrcv_irq.dskw_loa_irq) )
    {
        irq_sts_ptr->link_sts_irq = CAPI_LINK_STATUS_DOWN;
    } 
    else
    {
        irq_sts_ptr->link_sts_irq = CAPI_LINK_STATUS_UP;
    }

    /* Central DPath FIFO IRQ status */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_NA) && (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_NA)) {
        ERR_FUNC( plp_millenio_egr_rptr_fifo_irq_get (phy_info_ptr, &(port_irq_entry.egr_fifo_irq_entry), &(irq_sts_ptr->fifo_irq)) );
    } else {
        ERR_FUNC( plp_millenio_egr_nrptr_fifo_irq_get (phy_info_ptr, &(port_irq_entry.egr_fifo_irq_entry), &(irq_sts_ptr->fifo_irq)) );
    }

    /* FEC ENC IRQ status */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
        (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
        (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) { 
        ERR_FUNC( plp_millenio_egr_fecenc_irq_get (phy_info_ptr, &(port_irq_entry.egr_fecenc_irq_entry), &(irq_sts_ptr->fecenc_irq)) );
    }

    /* PCS TMT IRQ status */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_PCS)) {
        ERR_FUNC( plp_millenio_egr_pcstmt_irq_get (phy_info_ptr, &(port_irq_entry.egr_pcstmt_irq_entry), &(irq_sts_ptr->pcstmt_irq)) );
    }

    /* Complete DPath Fault Status IRQ */
    if ( (irq_sts_ptr->link_sts_irq == CAPI_LINK_STATUS_DOWN)   ||
         (irq_sts_ptr->fecenc_irq.dgbox_clsn_irq)               || 
         (irq_sts_ptr->fecenc_irq.xenc_err_irq)                 || 
         (irq_sts_ptr->fecenc_irq.ofifo_clsn_irq)               || 
         (irq_sts_ptr->pcstmt_irq.ogbox_clsn_irq)               || 
         (irq_sts_ptr->fifo_irq.rptr_fifogbox_clsn_irq[0])      || 
         (irq_sts_ptr->fifo_irq.rptr_fifogbox_clsn_irq[1]) )
    {
        irq_sts_ptr->fault_sts_irq = CAPI_FAULT_STATUS_INFAULT;
    }
    else 
    {
        irq_sts_ptr->fault_sts_irq = CAPI_FAULT_STATUS_NOFAULT;
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_dbg_egr_port_status_irq_clear (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr)
 * @details    This API is used to clear the link status IRQ status for egress path of selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  config_info_ptr: a pointer to config info for selected PORT
 * @param[in]  irq_sts_ptr: a pointer to ingress path link down irq status value for PORT
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_dbg_egr_port_status_irq_clear (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr)
{
    capi_port_entry_t port_entry;
    capi_port_irq_entry_t port_irq_entry;

    if(plp_millenio_capi_get_port_entry_from_capi(config_info_ptr, (&port_entry)) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input parameter to get multi port entries.\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    if(plp_millenio_capi_get_port_irq_entry_from_capi((&port_entry), (&port_irq_entry)) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input parameter to get multi port entries.\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /* PMD IRQ status */
    ERR_FUNC( plp_millenio_egr_pmd_irq_clear (phy_info_ptr, &(port_irq_entry.egr_pmd_irq_entry), &(irq_sts_ptr->pmd_irq)) );

    /* FEC DEC IRQ status */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
        (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
        (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) { 
        ERR_FUNC( plp_millenio_egr_fecdec_irq_clear (phy_info_ptr, &(port_irq_entry.egr_fecdec_irq_entry), &(irq_sts_ptr->fecdec_irq)) );
    }

    /* PCS RCV IRQ status */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_PCS)) {
        ERR_FUNC( plp_millenio_egr_pcsrcv_irq_clear (phy_info_ptr, &(port_irq_entry.egr_pcsrcv_irq_entry), &(irq_sts_ptr->pcsrcv_irq)) );
    }

    /* Central DPath FIFO IRQ status */
    if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_NA) && (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_NA)) {
        ERR_FUNC( plp_millenio_egr_rptr_fifo_irq_clear (phy_info_ptr, &(port_irq_entry.egr_fifo_irq_entry), &(irq_sts_ptr->fifo_irq)) );
    } else {
        ERR_FUNC( plp_millenio_egr_nrptr_fifo_irq_clear (phy_info_ptr, &(port_irq_entry.egr_fifo_irq_entry), &(irq_sts_ptr->fifo_irq)) );
    }

    /* FEC ENC IRQ status */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
        (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
        (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) { 
        ERR_FUNC( plp_millenio_egr_fecenc_irq_clear (phy_info_ptr, &(port_irq_entry.egr_fecenc_irq_entry), &(irq_sts_ptr->fecenc_irq)) );
    }

    /* PCS TMT IRQ status */
    if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_PCS)) {
        ERR_FUNC( plp_millenio_egr_pcstmt_irq_clear (phy_info_ptr, &(port_irq_entry.egr_pcstmt_irq_entry), &(irq_sts_ptr->pcstmt_irq)) );
    }

    return RR_SUCCESS;
}



typedef struct hybrid_port_s {
    capi_port_name_t parent_port;
    capi_function_mode_t capi_func_mode;
    uint8_t parent_line_lanemask;
    uint16_t parent_client_lanemask;
    capi_port_name_t port;
    uint8_t line_lanemask;
    uint16_t client_lanemask;
    capi_lane_data_rate_t line_datarate;
    capi_lane_data_rate_t client_datarate;
} hybrid_port_t;

hybrid_port_t plp_millenio_hybrid_ports[] = 
{
    /* CAPI_PORT_400G_H03811_L07_8X50G_PAM_TO_8X50G_PAM */
    {CAPI_PORT_400G_H03811_L07_8X50G_PAM_TO_8X50G_PAM,
    CAPI_MODE_200G,
    0xff, 0x0f0f,
    CAPI_PORT_200G_H03_L03_4X50G_PAM_TO_4X50G_PAM,
    0xf, 0xf, CAPI_LANE_DATA_RATE_NONE, CAPI_LANE_DATA_RATE_NONE },
    {CAPI_PORT_400G_H03811_L07_8X50G_PAM_TO_8X50G_PAM,
    CAPI_MODE_200G,
    0xff, 0x0f0f,
    CAPI_PORT_200G_H811_L47_4X50G_PAM_TO_4X50G_PAM,
    0xf0, 0xf00, CAPI_LANE_DATA_RATE_NONE, CAPI_LANE_DATA_RATE_NONE },
    /* CAPI_PORT_200G_H03_L07_4X50G_PAM_TO_8X25G_NRZ_BM_R */
    {CAPI_PORT_200G_H03_L07_4X50G_PAM_TO_8X25G_NRZ_BM_R,
    CAPI_MODE_100G,
    0xff, 0x0f,
    CAPI_PORT_100G_H01_L03_2X50G_PAM_TO_4X25G_NRZ_BM_R,
    0xf, 0x3, CAPI_LANE_DATA_RATE_NONE, CAPI_LANE_DATA_RATE_NONE},
    {CAPI_PORT_200G_H03_L07_4X50G_PAM_TO_8X25G_NRZ_BM_R,
    CAPI_MODE_100G,
    0xff, 0x0f,
    CAPI_PORT_100G_H23_L47_2X50G_PAM_TO_4X25G_NRZ_BM_R,
    0xf0, 0xc, CAPI_LANE_DATA_RATE_NONE, CAPI_LANE_DATA_RATE_NONE},
    /* CAPI_PORT_200G_H03811_L07_8X25G_NRZ_TO_8X25G_NRZ */
    {CAPI_PORT_200G_H03811_L07_8X25G_NRZ_TO_8X25G_NRZ,
    CAPI_MODE_100G,
    0xff, 0x0f0f,
    CAPI_PORT_100G_H03_L03_4X25G_NRZ_TO_4X25G_NRZ,
    0xf, 0xf, CAPI_LANE_DATA_RATE_25P78125, CAPI_LANE_DATA_RATE_25P78125},
    {CAPI_PORT_200G_H03811_L07_8X25G_NRZ_TO_8X25G_NRZ,
    CAPI_MODE_100G,
    0xff, 0x0f0f,
    CAPI_PORT_100G_H811_L47_4X25G_NRZ_TO_4X25G_NRZ,
    0xf0, 0xf00, CAPI_LANE_DATA_RATE_25P78125, CAPI_LANE_DATA_RATE_25P78125}
};




/**
 * @brief      plp_millenio_capi_get_port_irq_dump_info (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_direction_t direction, bool flip)
 * @details    This API is used to dump the port IRQ status for ingress+egress path of selected PORT
 *             Using line-side lane_mask for identifying PORT 
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  config_info_ptr: a pointer to config info for selected PORT
 * @param[in]  flip: indication to flip EGR and IGR path
 * 
 * @return     returns the performance result of the called methode/function
 */

return_result_t plp_millenio_capi_get_port_irq_dump_info_internal (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_direction_t direction, bool flip, int hybrid_idx)
{
    return_result_t ret_val;
    capi_port_irq_t port_irq_sts;
    uint8_t lane;
    char str[10];
    uint16_t lmask, hmask;
    /* bool is_hybrid = (hybrid_idx == -1)?false:true; */

    PRINT_ERR_RETURN(("\r\n\n"));
    lmask = (flip) ? config_info_ptr->host_lane.lane_mask : config_info_ptr->line_lane.lane_mask;
    hmask = (flip) ? config_info_ptr->line_lane.lane_mask : config_info_ptr->host_lane.lane_mask;
    PRINT_ERR_RETURN(("***** PORT Status for system lane_mask = 0x%04X, line lane_mask = 0x%04X ***** \r\n", hmask, lmask));
    PRINT_ERR_RETURN(("\tFunctional Mode = %u \r\n", config_info_ptr->func_mode)); 
    sprintf(str, "%s", (flip ? "Line" : "System"));
    PRINT_ERR_RETURN(("\t%s lanes: modulation = %u, data_rate = %u, fec_type = %u \r\n", str, config_info_ptr->host_lane.modulation, config_info_ptr->host_lane.data_rate, config_info_ptr->host_lane.fec_type));
    sprintf(str, "%s", (flip ? "System" : "Line"));
    PRINT_ERR_RETURN(("\t%s lanes: modulation = %u, data_rate = %u, fec_type = %u \r\n", str, config_info_ptr->line_lane.modulation, config_info_ptr->line_lane.data_rate, config_info_ptr->line_lane.fec_type));
    PRINT_ERR_RETURN(("\r\n\n"));

    if ((direction == DIR_EGRESS) || (direction == DIR_BOTH)) {
        sprintf(str, "%s", (flip ? "Rx" : "Tx"));
        PRINT_ERR_RETURN(("====== %s Path IRQ Status ====== \r\n\n", str));

        if ((ret_val = plp_millenio_capi_dbg_egr_port_status_irq_get (phy_info_ptr, config_info_ptr, (&port_irq_sts))) != RR_SUCCESS) {
            sprintf(str, "%s", (flip ? "Line" : "System"));
            CAPI_LOG_ERROR("\n\n***** plp_millenio_capi_dbg_egr_port_status_irq_get returns with ERROR for port %s lane_mask=0x%02X. Error Code %d ***** \r\n\n", str, phy_info_ptr->lane_mask, ret_val);
            return ret_val;
        }

        sprintf(str, "%s", (flip ? "Line" : "System"));
        PRINT_ERR_RETURN(("%s PMD IRQ Status: cdr_unlock_irq = 0x%04X, los_irq = 0x%04X \r\n", str, port_irq_sts.pmd_irq.cdr_unlock_irq, port_irq_sts.pmd_irq.los_irq));

        sprintf(str, "%s", (flip ? "Line" : "System"));
        if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) { 
            PRINT_ERR_RETURN(("%s FEC_DEC IRQ Status: igbox_clsn_irq = 0x%04X, am_unlock_irq = 0x%04X, dgbox_clsn_irq = %u, xdec_err_irq = %u \r\n", str, port_irq_sts.fecdec_irq.igbox_clsn_irq, port_irq_sts.fecdec_irq.am_unlock_irq, port_irq_sts.fecdec_irq.dgbox_clsn_irq, port_irq_sts.fecdec_irq.xdec_err_irq));
        }

        if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_PCS)) {
            PRINT_ERR_RETURN(("%s PCS_RCV IRQ Status: dskw_loa_irq = %u \r\n", str, port_irq_sts.pcsrcv_irq.dskw_loa_irq));
            for (lane=0; lane<4; lane++) {
                if (((config_info_ptr->func_mode == CAPI_MODE_25G) || (config_info_ptr->func_mode == CAPI_MODE_10G)) && (lane>0)) break;
                if ((config_info_ptr->func_mode == CAPI_MODE_50G) && (lane>1)) break;
                PRINT_ERR_RETURN(("\tphylane=%d: lane_igbox_clsn_irq = %u, lane_lobl_irq = 0x%02X, lane_loaml_irq = 0x%02X \r\n", lane, port_irq_sts.pcsrcv_irq.lane_igbox_clsn_irq[lane], port_irq_sts.pcsrcv_irq.lane_lobl_irq[lane], port_irq_sts.pcsrcv_irq.lane_loaml_irq[lane]));
            }
        }

        sprintf(str, "%s", (flip ? "Rx" : "Tx"));
        PRINT_ERR_RETURN(("%sPath Receive Link Status = LINK %s \r\n", str, ((port_irq_sts.link_sts_irq == CAPI_LINK_STATUS_DOWN) ? "DOWN" : "UP")));

        PRINT_ERR_RETURN(("\r\n"));
        if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_NA) && (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_NA)) {
            PRINT_ERR_RETURN(("%sPath Phase Fifo IRQ Status: pfifo_clsn_irq = 0x%02X, 0x%02X \r\n", str, port_irq_sts.fifo_irq.rptr_fifogbox_clsn_irq[0], port_irq_sts.fifo_irq.rptr_fifogbox_clsn_irq[1]));
        } else {
            PRINT_ERR_RETURN(("%sPath Async Fifo IRQ Status: afifo_clsn_irq = 0x%X \r\n", str, port_irq_sts.fifo_irq.nrptr_afifo_clsn_irq));
        }
        PRINT_ERR_RETURN(("\r\n"));

        sprintf(str, "%s", (flip ? "System" : "Line"));
        if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
            (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
            (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) { 
            PRINT_ERR_RETURN(("%s FEC_ENC IRQ Status: dgbox_clsn_irq = %u, xenc_err_irq = %u, ofifo_clsn_irq = 0x%02X \r\n", str, port_irq_sts.fecenc_irq.dgbox_clsn_irq,  port_irq_sts.fecenc_irq.xenc_err_irq,  port_irq_sts.fecenc_irq.ofifo_clsn_irq));
        }

        if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_PCS)) {
            PRINT_ERR_RETURN(("%s PCS_TMT IRQ Status: ogbox_clsn_irq = 0x%X \r\n", str, port_irq_sts.pcstmt_irq.ogbox_clsn_irq));
        }

        sprintf(str, "%s", (flip ? "Rx" : "Tx"));
        PRINT_ERR_RETURN(("\r\n"));
        PRINT_ERR_RETURN(("%s Fault Status = %s \r\n", str, ((port_irq_sts.fault_sts_irq == CAPI_FAULT_STATUS_NOFAULT) ? "NO_FAULT" : "IN_FAULT")));
        PRINT_ERR_RETURN(("\r\n"));

        if ((ret_val = plp_millenio_capi_dbg_egr_port_status_irq_clear (phy_info_ptr, config_info_ptr, (&port_irq_sts))) != RR_SUCCESS) {
            CAPI_LOG_ERROR("\n\n***** plp_millenio_capi_dbg_egr_port_status_irq_clear returns with ERROR for port lw_lane_mask=0x%02X. Error Code %d ***** \r\n\n", phy_info_ptr->lane_mask, ret_val);
            return ret_val;
        }
    } 
    
    if ((direction == DIR_INGRESS) || (direction == DIR_BOTH)) {

        sprintf(str, "%s", (flip ? "Tx" : "Rx"));
        PRINT_ERR_RETURN((" ===== %s Path IRQ Status ===== \r\n\n", str));

        if ((ret_val = plp_millenio_capi_dbg_igr_port_status_irq_get (phy_info_ptr, config_info_ptr, (&port_irq_sts))) != RR_SUCCESS) {
            sprintf(str, "%s", (flip ? "System" : "Line"));
            CAPI_LOG_ERROR("\n\n***** plp_millenio_capi_dbg_igr_port_status_irq_get returns with ERROR for port lw_lane_mask=0x%02X. Error Code %d ***** \r\n\n", str, phy_info_ptr->lane_mask, ret_val);
            return ret_val;
        }

        sprintf(str, "%s" , (flip ? "System" : "Line"));
        PRINT_ERR_RETURN(("%s PMD IRQ Status: cdr_unlock_irq = 0x%04X, los_irq = 0x%04X \r\n", str, port_irq_sts.pmd_irq.cdr_unlock_irq, port_irq_sts.pmd_irq.los_irq));

        sprintf(str, "%s", (flip ? "System" : "Line"));
        if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
            (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
            (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) { 
            PRINT_ERR_RETURN(("%s FEC_DEC IRQ Status: igbox_clsn_irq = 0x%04X, am_unlock_irq = 0x%04X, dgbox_clsn_irq = %u, xdec_err_irq = %u \r\n", str, port_irq_sts.fecdec_irq.igbox_clsn_irq, port_irq_sts.fecdec_irq.am_unlock_irq, port_irq_sts.fecdec_irq.dgbox_clsn_irq, port_irq_sts.fecdec_irq.xdec_err_irq));
        }

        if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_PCS)) {
            PRINT_ERR_RETURN(("%s PCS_RCV IRQ Status: dskw_loa_irq = %u \r\n", str, port_irq_sts.pcsrcv_irq.dskw_loa_irq));
            for (lane=0; lane<4; lane++) {
                if (((config_info_ptr->func_mode == CAPI_MODE_25G) || (config_info_ptr->func_mode == CAPI_MODE_10G)) && (lane>0)) break;
                if ((config_info_ptr->func_mode == CAPI_MODE_50G) && (lane>1)) break;
                PRINT_ERR_RETURN(("\tphylane=%d: lane_igbox_clsn_irq = %u, lane_lobl_irq = 0x%02X, lane_loaml_irq = 0x%02X \r\n", lane, port_irq_sts.pcsrcv_irq.lane_igbox_clsn_irq[lane], port_irq_sts.pcsrcv_irq.lane_lobl_irq[lane], port_irq_sts.pcsrcv_irq.lane_loaml_irq[lane]));
            }
        }

        sprintf(str, "%s", (flip ? "Tx" : "Rx"));
        PRINT_ERR_RETURN(("%sPath Receive Link Status = LINK %s \r\n", str, ((port_irq_sts.link_sts_irq == CAPI_LINK_STATUS_DOWN) ? "DOWN" : "UP")));

        PRINT_ERR_RETURN(("\r\n"));
        if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_NA) && (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_NA)) {
            PRINT_ERR_RETURN(("%sPath Gbox IRQ Status: pfifo_clsn_irq = 0x%02X, 0x%02X \r\n", str, port_irq_sts.fifo_irq.rptr_fifogbox_clsn_irq[0], port_irq_sts.fifo_irq.rptr_fifogbox_clsn_irq[1]));
        } else {
            PRINT_ERR_RETURN(("%sPath Async Fifo IRQ Status: afifo_clsn_irq = 0x%X \r\n", str, port_irq_sts.fifo_irq.nrptr_afifo_clsn_irq));
        }
        PRINT_ERR_RETURN(("\r\n"));

        sprintf(str, "%s", (flip ? "Line" : "System"));
        if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS528) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544) || 
            (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) { 
            PRINT_ERR_RETURN(("%s FEC_ENC IRQ Status: dgbox_clsn_irq = %u, xenc_err_irq = %u, ofifo_clsn_irq = 0x%02X \r\n", str, port_irq_sts.fecenc_irq.dgbox_clsn_irq,  port_irq_sts.fecenc_irq.xenc_err_irq,  port_irq_sts.fecenc_irq.ofifo_clsn_irq));
        }

        if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_PCS)) {
            PRINT_ERR_RETURN(("%s PCS_TMT IRQ Status: ogbox_clsn_irq = 0x%X \r\n", str, port_irq_sts.pcstmt_irq.ogbox_clsn_irq));
        }

        sprintf(str, "%s", (flip ? "Tx" : "Rx"));
        PRINT_ERR_RETURN(("\r\n"));
        PRINT_ERR_RETURN(("%s Fault Status = %s \r\n", str, ((port_irq_sts.fault_sts_irq == CAPI_FAULT_STATUS_NOFAULT) ? "NO_FAULT" : "IN_FAULT")));
        PRINT_ERR_RETURN(("\r\n"));

        if ((ret_val = plp_millenio_capi_dbg_igr_port_status_irq_clear (phy_info_ptr, config_info_ptr, (&port_irq_sts))) != RR_SUCCESS) {
            CAPI_LOG_ERROR("\n\n***** capi_igr_port_status_irq_clear returns with ERROR for port lw_lane_mask=0x%02X. Error Code %d ***** \r\n\n", phy_info_ptr->lane_mask, ret_val);
            return ret_val;
        }
    }

    return RR_SUCCESS;
}


return_result_t plp_millenio_capi_get_port_irq_dump_info (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_direction_t direction, bool flip)
{
    capi_config_info_t config_info;
    capi_port_entry_t port;
    int i;
    bool hybrid_port = false;
    bool first_time=false;
    return_result_t ret_rst = RR_SUCCESS;
    int noof_hybrid_port_entries = (sizeof(plp_millenio_hybrid_ports))/(sizeof(hybrid_port_t));
    capi_phy_info_t phy_info;
    /* check if its a hybrid port */
    if(plp_millenio_capi_get_port_entry_from_capi(config_info_ptr, &port) != PORT_MATCH_FOUND){
        return RR_ERROR_WRONG_INPUT_VALUE;
    } else {
        for(i =0; i < noof_hybrid_port_entries; i++){
            if(port.port_type == plp_millenio_hybrid_ports[i].parent_port){
                if(!first_time){
                    char str[10];
                    uint16_t lmask, hmask;

                    PRINT_ERR_RETURN(("\r\n\n"));
                    lmask = (flip) ? config_info_ptr->host_lane.lane_mask : config_info_ptr->line_lane.lane_mask;
                    hmask = (flip) ? config_info_ptr->line_lane.lane_mask : config_info_ptr->host_lane.lane_mask;
                    PRINT_ERR_RETURN(("***** PORT Status for system lane_mask = 0x%04X, line lane_mask = 0x%04X ***** \r\n", hmask, lmask));
                    PRINT_ERR_RETURN(("\tFunctional Mode = %u \r\n", config_info_ptr->func_mode)); 
                    sprintf(str, "%s", (flip ? "Line" : "System"));
                    PRINT_ERR_RETURN(("\t%s lanes: modulation = %u, data_rate = %u, fec_type = %u \r\n", str, config_info_ptr->host_lane.modulation, config_info_ptr->host_lane.data_rate, config_info_ptr->host_lane.fec_type));
                    sprintf(str, "%s", (flip ? "System" : "Line"));
                    PRINT_ERR_RETURN(("\t%s lanes: modulation = %u, data_rate = %u, fec_type = %u \r\n", str, config_info_ptr->line_lane.modulation, config_info_ptr->line_lane.data_rate, config_info_ptr->line_lane.fec_type));
                    PRINT_ERR_RETURN(("\r\n\n"));
                    first_time = true;
                }
                memcpy(&config_info, config_info_ptr, sizeof(capi_config_info_t));
                memcpy(&phy_info, phy_info_ptr, sizeof(capi_phy_info_t));
                config_info.func_mode = plp_millenio_hybrid_ports[i].capi_func_mode;
                config_info.host_lane.lane_mask = plp_millenio_hybrid_ports[i].client_lanemask;
                config_info.line_lane.lane_mask = plp_millenio_hybrid_ports[i].line_lanemask;
                if(plp_millenio_hybrid_ports[i].client_datarate != CAPI_LANE_DATA_RATE_NONE){
                    config_info.host_lane.data_rate = plp_millenio_hybrid_ports[i].client_datarate;
                }
                if(plp_millenio_hybrid_ports[i].line_datarate != CAPI_LANE_DATA_RATE_NONE){
                    config_info.line_lane.data_rate = plp_millenio_hybrid_ports[i].line_datarate;
                }
                ret_rst = plp_millenio_capi_get_port_irq_dump_info_internal (&phy_info, &config_info, direction, flip, i);
                hybrid_port = true;
            }
        }
        if(!hybrid_port){
            ret_rst = plp_millenio_capi_get_port_irq_dump_info_internal (phy_info_ptr, config_info_ptr, direction, flip, -1);
        }
    }
    return ret_rst;
}

