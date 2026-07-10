/**
 * @file     capi_irq.c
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

#include "capi_irq.h"
#include "millenio2_regs_public.h"
#include "millenio2_fw_regs_public.h"
#include "capi_log.h"
#include "access.h"
#include "common_util.h"
#include "capi_common.h"
#include "capi_cmd_intf.h"

extern uint8_t plp_millenio_get_lowest_idx_from_mask (uint16_t mask);
extern uint32_t plp_millenio_util_get_package_id(capi_phy_info_t* phy_info_ptr);

/**
 * @brief      plp_millenio_capi_port_irq_ena_set (capi_phy_info_t* phy_info_ptr, uint8_t port_mask, uint16_t intr_type, uint16_t enable)
 * @details    This API is used to set mask for the physical lane IRQ status for selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  port_mask: one-hot port mask for selected PORT (masximum 8 plp_millenio_ports active at a time)
 * @param[in]  intr_type: irq type for PORT (based on enum capi_port_intr_type_mask_t)
 * @param[in]  enable: port irq mask config for PORT (based on enum capi_port_intr_type_mask_t)
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_port_irq_ena_set (capi_phy_info_t* phy_info_ptr, uint8_t port_mask, uint16_t intr_type, uint16_t enable)
{
    uint32_t wdata, wmask;
    uint32_t wmask_l, wmask_h;
    capi_phy_info_t capi_phy;
    uint32_t pkg_id;

    plp_millenio_util_memcpy ((void*)(&capi_phy), phy_info_ptr, sizeof(capi_phy_info_t));

    wmask_h = (((uint16_t)port_mask) << 8);
    wmask_l = port_mask;

    /* LOS/CDR_LOL irq */
    capi_phy.base_addr = OCTAL_TOP_REGS;
    wdata  = (enable  & CAPI_PORT_INTR_MASK_TX_LOS_CDR_LOL) ? wmask_l : 0;
    wdata |= (enable  & CAPI_PORT_INTR_MASK_RX_LOS_CDR_LOL) ? wmask_h : 0;
    wmask  = (intr_type & CAPI_PORT_INTR_MASK_TX_LOS_CDR_LOL) ? wmask_l : 0;
    wmask |= (intr_type & CAPI_PORT_INTR_MASK_RX_LOS_CDR_LOL) ? wmask_h : 0;
    if (wmask)
        hsip_wr_fields ((&capi_phy), OCW_LASI_CDR_LOL_MASK_REG, wmask, wdata);

    /* FAULT irq */
    wdata  = (enable  & CAPI_PORT_INTR_MASK_TX_FAULT) ? wmask_l : 0;
    wdata |= (enable  & CAPI_PORT_INTR_MASK_RX_FAULT) ? wmask_h : 0;
    wmask  = (intr_type & CAPI_PORT_INTR_MASK_TX_FAULT) ? wmask_l : 0;
    wmask |= (intr_type & CAPI_PORT_INTR_MASK_RX_FAULT) ? wmask_h : 0;
    if (wmask)
        hsip_wr_fields ((&capi_phy), OCW_LASI_FAULT_MASK_REG, wmask, wdata);

    /* LINK status change irq */
    wdata  = (enable  & CAPI_PORT_INTR_MASK_TX_LINK_UP)   ? (wmask_l << 16) : 0;
    wdata |= (enable  & CAPI_PORT_INTR_MASK_RX_LINK_UP)   ? (wmask_h << 16) : 0;
    wdata |= (enable  & CAPI_PORT_INTR_MASK_TX_LINK_DOWN) ? (wmask_l)       : 0;
    wdata |= (enable  & CAPI_PORT_INTR_MASK_RX_LINK_DOWN) ? (wmask_h)       : 0;
    wmask  = (intr_type & CAPI_PORT_INTR_MASK_TX_LINK_UP)   ? (wmask_l << 16) : 0;
    wmask |= (intr_type & CAPI_PORT_INTR_MASK_RX_LINK_UP)   ? (wmask_h << 16) : 0;
    wmask |= (intr_type & CAPI_PORT_INTR_MASK_TX_LINK_DOWN) ? (wmask_l)       : 0;
    wmask |= (intr_type & CAPI_PORT_INTR_MASK_RX_LINK_DOWN) ? (wmask_h)       : 0;
    if (wmask) {
        pkg_id = plp_millenio_util_get_package_id(&capi_phy);
        capi_phy.base_addr = MGT;
        capi_phy.phy_id = (pkg_id == 0x81724) ? phy_info_ptr->phy_id+2 : phy_info_ptr->phy_id+1;
        hsip_wr_fields ((&capi_phy), GPIO_INT_MASK_L, wmask, wdata);
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_port_irq_ena_get (capi_phy_info_t* phy_info_ptr, uint8_t port_mask, uint16_t* irq_ena_ptr)
 * @details    This API is used to set mask for the port IRQ status for selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  port_mask: one-hot port mask for selected PORT (masximum 8 plp_millenio_ports active at a time)
 * @param[out] irq_ena_ptr: returns pointer to port irq mask config for PORT (based on enum capi_port_intr_type_mask_t)
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_port_irq_ena_get (capi_phy_info_t* phy_info_ptr, uint8_t port_mask, uint16_t* irq_ena_ptr)
{
    uint32_t rdata = 0, rmask = 0;
    uint32_t rmask_l = 0 , rmask_h = 0;
    capi_phy_info_t capi_phy;
    uint32_t pkg_id;

    plp_millenio_util_memcpy ((void*)(&capi_phy), phy_info_ptr, sizeof(capi_phy_info_t));
    plp_millenio_util_memset ((void*)irq_ena_ptr, 0, sizeof(uint16_t));

    rmask_h = (((uint16_t)port_mask) << 8);
    rmask_l = port_mask;
    rmask   = rmask_h | rmask_l;

    /* LOS/CDR_LOL irq */
    capi_phy.base_addr = OCTAL_TOP_REGS;
    ERR_HSIP ( rdata = hsip_rd_fields ((&capi_phy), OCW_LASI_CDR_LOL_MASK_REG, rmask) );
    (*irq_ena_ptr) |= (rdata & rmask_l) ? CAPI_PORT_INTR_MASK_TX_LOS_CDR_LOL : 0;
    (*irq_ena_ptr) |= (rdata & rmask_h) ? CAPI_PORT_INTR_MASK_RX_LOS_CDR_LOL : 0;

    /* FAULT irq */
    ERR_HSIP ( rdata = hsip_rd_fields ((&capi_phy), OCW_LASI_FAULT_MASK_REG, rmask) );
    (*irq_ena_ptr) |= (rdata & rmask_l) ? CAPI_PORT_INTR_MASK_TX_FAULT : 0;
    (*irq_ena_ptr) |= (rdata & rmask_h) ? CAPI_PORT_INTR_MASK_RX_FAULT : 0;

    /* LINK status change irq */
    rmask |= (rmask << 16);
    pkg_id = plp_millenio_util_get_package_id(&capi_phy);
    capi_phy.base_addr = MGT;
    capi_phy.phy_id = (pkg_id == 0x81724) ? phy_info_ptr->phy_id+2 : phy_info_ptr->phy_id+1;
    ERR_HSIP ( rdata = hsip_rd_fields ((&capi_phy), GPIO_INT_MASK_L, rmask) );
    (*irq_ena_ptr) |= (rdata & (rmask_l << 16)) ? CAPI_PORT_INTR_MASK_TX_LINK_UP   : 0;
    (*irq_ena_ptr) |= (rdata & (rmask_h << 16)) ? CAPI_PORT_INTR_MASK_RX_LINK_UP   : 0;
    (*irq_ena_ptr) |= (rdata & (rmask_l))       ? CAPI_PORT_INTR_MASK_TX_LINK_DOWN : 0;
    (*irq_ena_ptr) |= (rdata & (rmask_h))       ? CAPI_PORT_INTR_MASK_RX_LINK_DOWN : 0;

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_port_irq_sts_get (capi_phy_info_t* phy_info_ptr, uint8_t port_mask, uint16_t intr_type, uint16_t* irq_sts_ptr)
 * @details    This API is used to get the port IRQ status for selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  port_mask: one-hot port mask for selected PORT (masximum 8 plp_millenio_ports active at a time)
 * @param[in]  intr_type: irq type for PORT (based on enum capi_port_intr_type_mask_t)
 * @param[out] irq_sts_ptr: returns pointer to port irq status for PORT (based on enum capi_port_intr_type_mask_t)
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_port_irq_sts_get (capi_phy_info_t* phy_info_ptr, uint8_t port_mask, uint16_t intr_type, uint16_t* irq_sts_ptr)
{
    uint32_t rdata = 0, rmask = 0;
    uint32_t rmask_l = 0, rmask_h = 0;
    capi_phy_info_t capi_phy;
    uint32_t pkg_id;

    plp_millenio_util_memcpy ((void*)(&capi_phy), phy_info_ptr, sizeof(capi_phy_info_t));
    plp_millenio_util_memset ((void*)irq_sts_ptr, 0, sizeof(uint16_t));

    rmask_h = (((uint16_t)port_mask) << 8);
    rmask_l = port_mask;

    /* LOS/CDR_LOL irq */
    rmask  = ((intr_type) & CAPI_PORT_INTR_MASK_TX_LOS_CDR_LOL) ? rmask_l : 0;
    rmask |= ((intr_type) & CAPI_PORT_INTR_MASK_RX_LOS_CDR_LOL) ? rmask_h : 0;
    if (rmask) {
        capi_phy.base_addr = OCTAL_TOP_REGS;
        ERR_HSIP ( rdata = hsip_rd_fields ((&capi_phy), OCW_LASI_CDR_LOL_STATUS_REG, rmask) );
        if (rdata) {
            (*irq_sts_ptr) |= (rdata & rmask_l) ? CAPI_PORT_INTR_MASK_TX_LOS_CDR_LOL : 0;
            (*irq_sts_ptr) |= (rdata & rmask_h) ? CAPI_PORT_INTR_MASK_RX_LOS_CDR_LOL : 0;
        }
    }

    /* FAULT irq */
    rmask  = ((intr_type) & CAPI_PORT_INTR_MASK_TX_FAULT) ? rmask_l : 0;
    rmask |= ((intr_type) & CAPI_PORT_INTR_MASK_RX_FAULT) ? rmask_h : 0;
    if (rmask) {
        capi_phy.base_addr = OCTAL_TOP_REGS;
        ERR_HSIP ( rdata = hsip_rd_fields ((&capi_phy), OCW_LASI_FAULT_STATUS_REG, rmask) );
        if (rdata) {
            (*irq_sts_ptr) |= (rdata & rmask_l) ? CAPI_PORT_INTR_MASK_TX_FAULT : 0;
            (*irq_sts_ptr) |= (rdata & rmask_h) ? CAPI_PORT_INTR_MASK_RX_FAULT : 0;
        }
    }

    /* LINK status change irq */
    rmask  = ((intr_type) & CAPI_PORT_INTR_MASK_TX_LINK_UP)   ? (rmask_l << 16) : 0;
    rmask |= ((intr_type) & CAPI_PORT_INTR_MASK_RX_LINK_UP)   ? (rmask_h << 16) : 0;
    rmask |= ((intr_type) & CAPI_PORT_INTR_MASK_TX_LINK_DOWN) ? (rmask_l)       : 0;
    rmask |= ((intr_type) & CAPI_PORT_INTR_MASK_RX_LINK_DOWN) ? (rmask_h)       : 0;

    if (rmask) {
        pkg_id = plp_millenio_util_get_package_id(&capi_phy);
        capi_phy.base_addr = MGT;
        capi_phy.phy_id = (pkg_id == 0x81724) ? phy_info_ptr->phy_id+2 : phy_info_ptr->phy_id+1;
        /* MIS will mask the irq based on the irq enable setting, should use RIS which is raw irq status */
        ERR_HSIP ( rdata = hsip_rd_fields ((&capi_phy), GPIO_INT_RIS_L, rmask) ); /* post irq_mask sticky status */
        (*irq_sts_ptr) |= (rdata & (rmask_l << 16)) ? CAPI_PORT_INTR_MASK_TX_LINK_UP   : 0;
        (*irq_sts_ptr) |= (rdata & (rmask_h << 16)) ? CAPI_PORT_INTR_MASK_RX_LINK_UP   : 0;
        (*irq_sts_ptr) |= (rdata & (rmask_l))       ? CAPI_PORT_INTR_MASK_TX_LINK_DOWN : 0;
        (*irq_sts_ptr) |= (rdata & (rmask_h))       ? CAPI_PORT_INTR_MASK_RX_LINK_DOWN : 0;
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_port_irq_sts_clr (capi_phy_info_t* phy_info_ptr, uint8_t port_mask, uint16_t intr_type)
 * @details    This API is used to clear the port IRQ status for selected PORT
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  port_mask: one-hot port mask for selected PORT (masximum 8 plp_millenio_ports active at a time)
 * @param[in]  intr_type: irq type for PORT (based on enum capi_port_intr_type_mask_t)
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_port_irq_sts_clr (capi_phy_info_t* phy_info_ptr, uint8_t port_mask, uint16_t intr_type)
{
    uint32_t wmask;
    uint32_t wmask_l, wmask_h;
    capi_phy_info_t capi_phy;
    uint32_t pkg_id;

    plp_millenio_util_memcpy ((void*)(&capi_phy), phy_info_ptr, sizeof(capi_phy_info_t));

    wmask_h = (((uint16_t)port_mask) << 8);
    wmask_l = port_mask;

    /* LOS/CDR_LOL irq */
    wmask  = (intr_type & CAPI_PORT_INTR_MASK_TX_LOS_CDR_LOL) ? wmask_l : 0;
    wmask |= (intr_type & CAPI_PORT_INTR_MASK_RX_LOS_CDR_LOL) ? wmask_h : 0;
    if (wmask) {
        capi_phy.base_addr = OCTAL_TOP_REGS;
        hsip_wr_fields ((&capi_phy), OCW_LASI_CDR_LOL_CLEAR_REG, wmask, wmask); /* self-clear control bits */
        capi_phy.base_addr = QUAD_SLV01_TOP_0_REGS;
        hsip_wr_fields ((&capi_phy), QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, 0x4, 0x4); /* write-1-to-clear sticky bits */
    }

    /* FAULT irq */
    wmask  = (intr_type & CAPI_PORT_INTR_MASK_TX_FAULT) ? wmask_l : 0;
    wmask |= (intr_type & CAPI_PORT_INTR_MASK_RX_FAULT) ? wmask_h : 0;
    if (wmask) {
        capi_phy.base_addr = OCTAL_TOP_REGS;
        hsip_wr_fields ((&capi_phy), OCW_LASI_FAULT_CLEAR_REG, wmask, wmask); /* self-clear control bits */
        capi_phy.base_addr = QUAD_SLV01_TOP_0_REGS;
        hsip_wr_fields ((&capi_phy), QUAD_SLV01_BHIP13_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, 0x4, 0x4); /* write-1-to-clear sticky bits */
    }

    /* LINK status change irq */
    wmask  = (intr_type & CAPI_PORT_INTR_MASK_TX_LINK_UP)   ? (wmask_l << 16) : 0;
    wmask |= (intr_type & CAPI_PORT_INTR_MASK_RX_LINK_UP)   ? (wmask_h << 16) : 0;
    wmask |= (intr_type & CAPI_PORT_INTR_MASK_TX_LINK_DOWN) ? (wmask_l)       : 0;
    wmask |= (intr_type & CAPI_PORT_INTR_MASK_RX_LINK_DOWN) ? (wmask_h)       : 0;

    if (wmask) {
        pkg_id = plp_millenio_util_get_package_id(&capi_phy);
        capi_phy.base_addr = MGT;
        capi_phy.phy_id = (pkg_id == 0x81724) ? phy_info_ptr->phy_id+2 : phy_info_ptr->phy_id+1;
        hsip_wr_fields ((&capi_phy), GPIO_INT_IC_L, wmask, wmask); /* pre irq_mask sticky status clear */
        ERR_HSIP(hsip_rd_reg_ ((&capi_phy), GPIO_INT_MIS_L)); /* post irq_mask sticky status clear */

        /* higher layer sticky status clear */
        hsip_wr_fields ((&capi_phy), COM_GPIN_STAT7, 0x800, 0x800); /* write-1-to-clear intr bits */
        capi_phy.base_addr = QUAD_SLV01_TOP_0_REGS;
        hsip_wr_fields ((&capi_phy), QUAD_SLV01_BHIP13_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, 0x1, 0x1); /* write-1-to-clear intr bits */
    }

    return RR_SUCCESS;
}

static uint8_t plp_millenio_get_max_phy_ids(capi_phy_info_t* phy_info_ptr)
{
    return (plp_millenio_util_get_package_id(phy_info_ptr) == 0x81724) ? 4 : 2;
}

/**
 * @brief      plp_millenio_capi_chip_irq_ena_set (capi_phy_info_t* phy_info_ptr, uint16_t intr_type, uint16_t enable)
 * @details    This API is used to set mask config of the IRQ status for CHIP
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  intr_type: irq type for CHIP (based on enum capi_chip_intr_type_mask_t)
 * @param[in]  enable: irq mask config for CHIP (based on enum capi_chip_intr_type_mask_t)
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_chip_irq_ena_set (capi_phy_info_t* phy_info_ptr, uint16_t intr_type, uint16_t enable)
{
    uint32_t wdata, wmask;
    capi_phy_info_t capi_phy;
    uint8_t phy_id_offset;
    uint16_t bhip_ecc_intr_mask;
    uint8_t max_phy_ids;
    
    plp_millenio_util_memcpy ((void*)(&capi_phy), phy_info_ptr, sizeof(capi_phy_info_t));

    if (intr_type & CAPI_CHIP_INTR_MASK_INTR_PIN) {
        wdata = (enable & CAPI_CHIP_INTR_MASK_INTR_PIN) ? 1 : 0;
        capi_phy.base_addr = QUAD_SLV01_TOP_0_REGS;
        hsip_wr_field_(&capi_phy, QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT, L1_BHIP02_LOCAL_MICRO_IRQ_EN, wdata);
        hsip_wr_field_(&capi_phy, QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT, L1_BHIP13_LOCAL_MICRO_IRQ_EN, wdata);
        capi_phy.base_addr = QUAD_SLV01_TOP_1_REGS;
        hsip_wr_field_(&capi_phy, QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT, L1_BHIP02_LOCAL_MICRO_IRQ_EN, wdata);
        hsip_wr_field_(&capi_phy, QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT, L1_BHIP13_LOCAL_MICRO_IRQ_EN, wdata);
    }

    /* MSG Out */
    wdata = (enable   & CAPI_CHIP_INTR_MASK_MSG_OUT) ? CHIP_INTR_MSG_OUT_REG_MASK : 0;
    wmask = (intr_type & CAPI_CHIP_INTR_MASK_MSG_OUT) ? CHIP_INTR_MSG_OUT_REG_MASK : 0;
    if (wmask) {
        capi_phy.base_addr = QUAD_SLV01_TOP_1_REGS;
        hsip_wr_fields((&capi_phy), QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_EN_REG_IRQ_INT, wmask, wdata);
    }

    /* enable/disable interrupt for all MGTs */
    max_phy_ids = plp_millenio_get_max_phy_ids(&capi_phy);
    for (phy_id_offset = 0; phy_id_offset < max_phy_ids; phy_id_offset++) {
        capi_phy.phy_id = phy_info_ptr->phy_id + phy_id_offset;
        
        /* FW SER */
        wdata = (enable   & CAPI_CHIP_INTR_MASK_FW_SER) ? CHIP_INTR_FW_SER_REG_MASK : 0;
        wmask = (intr_type & CAPI_CHIP_INTR_MASK_FW_SER) ? CHIP_INTR_FW_SER_REG_MASK : 0;
        if (wmask) {
            /* FW SRAM SER use GP7 */
            capi_phy.base_addr = MGT;
            hsip_wr_fields((&capi_phy), COM_GPIN_INTEN7, wmask, wdata);
            hsip_wr_fields((&capi_phy), COM_GPIN_OVR_STAT_EN7, wmask, wdata);
        }

        /* AVS Fail */
        wdata = (enable   & CAPI_CHIP_INTR_MASK_AVS_FAIL) ? CHIP_INTR_AVS_FAIL_REG_MASK : 0;
        wmask = (intr_type & CAPI_CHIP_INTR_MASK_AVS_FAIL) ? CHIP_INTR_AVS_FAIL_REG_MASK : 0;

        /* FW DED */
        wdata |= (enable   & CAPI_CHIP_INTR_MASK_FW_DED) ? (CHIP_INTR_FW_DED_REG_MASK | CHIP_INTR_BHFW_DED_REG_MASK) : 0;
        wmask |= (intr_type & CAPI_CHIP_INTR_MASK_FW_DED) ? (CHIP_INTR_FW_DED_REG_MASK | CHIP_INTR_BHFW_DED_REG_MASK) : 0;

        /* FW CRASH */
        wdata |= (enable   & CAPI_CHIP_INTR_MASK_FW_CRASH) ? (CHIP_INTR_FW_P0_CRASH_MASK | CHIP_INTR_FW_P1_CRASH_MASK) : 0;
        wmask |= (intr_type & CAPI_CHIP_INTR_MASK_FW_CRASH) ? (CHIP_INTR_FW_P0_CRASH_MASK | CHIP_INTR_FW_P1_CRASH_MASK) : 0;

        if (wmask) {
            /* AVS and FW DED and FW crash use GP6 */
            capi_phy.base_addr = MGT;
            hsip_wr_fields((&capi_phy), COM_GPIN_INTEN6, wmask, wdata);
            hsip_wr_fields((&capi_phy), COM_GPIN_OVR_STAT_EN6, wmask, wdata);
        }

        /* BHIP FW SER */
        bhip_ecc_intr_mask = MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_CR_ECC_CORR_ERR_INTR_EN_MASK |
            MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_DR_ECC_CORR_ERR_INTR_EN_MASK;            
        wdata = (enable & CAPI_CHIP_INTR_MASK_FW_SER) ? bhip_ecc_intr_mask : 0;
        wmask = (intr_type & CAPI_CHIP_INTR_MASK_FW_SER) ? bhip_ecc_intr_mask : 0;
        if (wmask) {
            capi_phy.base_addr = BLACKHAWK_COM;
            hsip_wr_fields((&capi_phy), MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0, wmask, wdata);
            capi_phy.base_addr = MGT;
            hsip_wr_fields((&capi_phy), COM_GPIN_INTEN6, CHIP_INTR_BHFW_DED_REG_MASK, 1);
        }

        /* BHIP FW DED */
        bhip_ecc_intr_mask = MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_CR_ECC_UNCORR_ERR_INTR_EN_MASK |
            MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_DR_ECC_UNCORR_ERR_INTR_EN_MASK;
        wdata = (enable & CAPI_CHIP_INTR_MASK_FW_DED) ? bhip_ecc_intr_mask : 0;
        wmask = (intr_type & CAPI_CHIP_INTR_MASK_FW_DED) ? bhip_ecc_intr_mask : 0;
        if (wmask) {
            capi_phy.base_addr = BLACKHAWK_COM;
            hsip_wr_fields((&capi_phy), MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0, wmask, wdata);
            capi_phy.base_addr = MGT;
            hsip_wr_fields((&capi_phy), COM_GPIN_INTEN6, CHIP_INTR_BHFW_DED_REG_MASK, 1);
        }
        
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_chip_irq_ena_get (capi_phy_info_t* phy_info_ptr, uint16_t* irq_ena_ptr)
 * @details    This API is used to get mask config of the IRQ status for CHIP
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] irq_ena_ptr: returns pointer to irq mask config for CHIP (based on enum capi_chip_intr_type_mask_t)
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_chip_irq_ena_get (capi_phy_info_t* phy_info_ptr, uint16_t* irq_ena_ptr)
{
    uint32_t rdata = 0;
    capi_phy_info_t capi_phy;

    plp_millenio_util_memcpy ((void*)(&capi_phy), phy_info_ptr, sizeof(capi_phy_info_t));
    *irq_ena_ptr = 0;

    /* Interrupt pin enabled */
    capi_phy.base_addr = QUAD_SLV01_TOP_0_REGS;
    ERR_HSIP ( rdata = hsip_rd_field_((&capi_phy), QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT, L1_BHIP02_LOCAL_MICRO_IRQ_EN) );
    (*irq_ena_ptr) |= rdata ? CAPI_CHIP_INTR_MASK_INTR_PIN : 0;

    /* MSG Out */
    capi_phy.base_addr = QUAD_SLV01_TOP_1_REGS;
    ERR_HSIP ( rdata = hsip_rd_reg_((&capi_phy), QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_EN_REG_IRQ_INT) );
    (*irq_ena_ptr) |= (rdata & CHIP_INTR_MSG_OUT_REG_MASK) ? CAPI_CHIP_INTR_MASK_MSG_OUT : 0;

    /* get interrupt enable status of 1 MGT only since all 4 MGTs are same */
    capi_phy.base_addr = MGT;
    ERR_HSIP ( rdata = hsip_rd_reg_((&capi_phy), COM_GPIN_OVR_STAT_EN6) );
    (*irq_ena_ptr) |= (rdata & CHIP_INTR_AVS_FAIL_REG_MASK) ? CAPI_CHIP_INTR_MASK_AVS_FAIL : 0;
    (*irq_ena_ptr) |= (rdata & CHIP_INTR_FW_DED_REG_MASK  ) ? CAPI_CHIP_INTR_MASK_FW_DED   : 0;
    (*irq_ena_ptr) |= (rdata & (CHIP_INTR_FW_P0_CRASH_MASK | CHIP_INTR_FW_P1_CRASH_MASK)) ? CAPI_CHIP_INTR_MASK_FW_CRASH : 0;

    ERR_HSIP ( rdata = hsip_rd_reg_((&capi_phy), COM_GPIN_OVR_STAT_EN7) );
    (*irq_ena_ptr) |= (rdata & CHIP_INTR_FW_SER_REG_MASK  ) ? CAPI_CHIP_INTR_MASK_FW_SER   : 0;

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_chip_irq_sts_get (capi_phy_info_t* phy_info_ptr, uint16_t intr_type, uint16_t* irq_sts_ptr)
 * @details    This API is used to get for the IRQ status for CHIP
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  intr_type: irq type for CHIP (based on enum capi_chip_intr_type_mask_t)
 * @param[out] irq_sts_ptr: returns pointer to irq status for PORT (based on enum capi_chip_intr_type_mask_t)
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_chip_irq_sts_get (capi_phy_info_t* phy_info_ptr, uint16_t intr_type, uint16_t* irq_sts_ptr)
{
    uint32_t rdata = 0, bhip_rdata = 0;
    capi_phy_info_t capi_phy;
    uint8_t phy_id_offset = 0;
    uint8_t max_phy_ids = 0;

    plp_millenio_util_memcpy ((void*)(&capi_phy), phy_info_ptr, sizeof(capi_phy_info_t));
    *irq_sts_ptr = 0;

    /* Interrupt pin status */
    if (intr_type & CAPI_CHIP_INTR_MASK_INTR_PIN) {
        capi_phy.base_addr = QUAD_SLV01_TOP_0_REGS;
        ERR_HSIP ( rdata = hsip_rd_fields((&capi_phy), QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT, 
            (QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_L1_BHIP02_LOCAL_MICRO_IRQ_STS_MASK |
            QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_L1_BHIP13_LOCAL_MICRO_IRQ_STS_MASK)) );
        capi_phy.base_addr = QUAD_SLV01_TOP_1_REGS;
        ERR_HSIP ( rdata |= hsip_rd_fields((&capi_phy), QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT, 
            (QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_L1_BHIP02_LOCAL_MICRO_IRQ_STS_MASK |
            QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_L1_BHIP13_LOCAL_MICRO_IRQ_STS_MASK)) );
        (*irq_sts_ptr) |= rdata ? CAPI_CHIP_INTR_MASK_INTR_PIN : 0;
    }

    /* MSG Out */
    if (intr_type & CAPI_CHIP_INTR_MASK_MSG_OUT) {
        capi_phy.base_addr = QUAD_SLV01_TOP_1_REGS;
        ERR_HSIP ( rdata = hsip_rd_fields((&capi_phy), QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, CHIP_INTR_MSG_OUT_REG_MASK) );
        (*irq_sts_ptr) |= (rdata) ? CAPI_CHIP_INTR_MASK_MSG_OUT : 0;
    }

    /* get interrupt status for all 4 MGTs */
    max_phy_ids = plp_millenio_get_max_phy_ids(&capi_phy);
    for (phy_id_offset = 0; phy_id_offset < max_phy_ids; phy_id_offset++) {
        capi_phy.phy_id = phy_info_ptr->phy_id + phy_id_offset;

        /* MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0 is read on clear register */
        if (intr_type & (CAPI_CHIP_INTR_MASK_FW_SER | CAPI_CHIP_INTR_MASK_FW_DED)) {
            phy_info_ptr->base_addr = BLACKHAWK_COM;
            ERR_HSIP(bhip_rdata = hsip_rd_reg_((&capi_phy), MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0));
        }

        if (intr_type & CAPI_CHIP_INTR_MASK_FW_SER) {
            capi_phy.base_addr = MGT;
            ERR_HSIP ( rdata = hsip_rd_reg_((&capi_phy), COM_GPIN_OVR_STAT7) );
            (*irq_sts_ptr) |= (rdata & CHIP_INTR_FW_SER_REG_MASK  ) ? CAPI_CHIP_INTR_MASK_FW_SER   : 0;

            (*irq_sts_ptr) |= (bhip_rdata & (MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_DR_ECC_CORR_ERR_STATUS_MASK 
                | MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_CR_ECC_CORR_ERR_STATUS_MASK)) ?
                CAPI_CHIP_INTR_MASK_FW_SER : 0;
        }
        
        capi_phy.base_addr = MGT;
        ERR_HSIP ( rdata = hsip_rd_reg_((&capi_phy), COM_GPIN_OVR_STAT6) );
        if (intr_type & CAPI_CHIP_INTR_MASK_AVS_FAIL) 
            (*irq_sts_ptr) |= (rdata & CHIP_INTR_AVS_FAIL_REG_MASK) ? CAPI_CHIP_INTR_MASK_AVS_FAIL : 0;

        if (intr_type & CAPI_CHIP_INTR_MASK_FW_CRASH) 
            (*irq_sts_ptr) |= (rdata & (CHIP_INTR_FW_P0_CRASH_MASK | CHIP_INTR_FW_P1_CRASH_MASK)) ? CAPI_CHIP_INTR_MASK_FW_CRASH : 0;

        if (intr_type & CAPI_CHIP_INTR_MASK_FW_DED) {
            (*irq_sts_ptr) |= (rdata & CHIP_INTR_FW_DED_REG_MASK) ? CAPI_CHIP_INTR_MASK_FW_DED : 0;
            
            (*irq_sts_ptr) |= (bhip_rdata & (MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_DR_ECC_UNCORR_ERR_STATUS_MASK 
                | MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_CR_ECC_UNCORR_ERR_STATUS_MASK)) ?
                CAPI_CHIP_INTR_MASK_FW_DED : 0;
        }
    }
    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_chip_irq_sts_clr (capi_phy_info_t* phy_info_ptr, uint16_t intr_type)
 * @details    This API is used to clear the IRQ status for CHIP
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  intr_type: irq type for CHIP (based on enum capi_chip_intr_type_mask_t)
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_chip_irq_sts_clr (capi_phy_info_t* phy_info_ptr, uint16_t intr_type)
{
    uint32_t wmask = 0, rdata = 0;
    capi_phy_info_t capi_phy;
    uint8_t phy_id_offset = 0;
    bool clear_chip_irq = false;
    uint8_t max_phy_ids = 0;

    plp_millenio_util_memcpy ((void*)(&capi_phy), phy_info_ptr, sizeof(capi_phy_info_t));

    if (intr_type & CAPI_CHIP_INTR_MASK_INTR_PIN) {
        /* change intr to "ALL" to clear all chip interrupts */
        intr_type |= (CAPI_CHIP_INTR_MASK_MSG_OUT | CAPI_CHIP_INTR_MASK_FW_SER | CAPI_CHIP_INTR_MASK_FW_DED | CAPI_CHIP_INTR_MASK_AVS_FAIL | CAPI_CHIP_INTR_MASK_FW_CRASH);
    }

    /* MSG Out */
    wmask = (intr_type & CAPI_CHIP_INTR_MASK_MSG_OUT) ? CHIP_INTR_MSG_OUT_REG_MASK : 0;
    if (wmask) {
        capi_phy.base_addr = QUAD_SLV01_TOP_1_REGS;
        hsip_wr_fields((&capi_phy), QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, wmask, wmask); /* write-1-to-clear sticky bits */
    }

    /* clear interrupt for all 4 MGTs if the interrupt is triggered */
    max_phy_ids = plp_millenio_get_max_phy_ids(&capi_phy);
    for (phy_id_offset = 0; phy_id_offset < max_phy_ids; phy_id_offset++) {
        capi_phy.phy_id = phy_info_ptr->phy_id + phy_id_offset;
        capi_phy.base_addr = MGT;

        /* FW SER */
        if (intr_type & CAPI_CHIP_INTR_MASK_FW_SER) {
            hsip_wr_fields((&capi_phy), COM_GPIN_OVR_STAT7, CHIP_INTR_FW_SER_REG_MASK, 0); /* write-0-to-clear GPIN_OVR_STAT sticky bits */
            clear_chip_irq = true;;
        }

        /* AVS Fail */
        if (intr_type & CAPI_CHIP_INTR_MASK_AVS_FAIL) {
            hsip_wr_fields((&capi_phy), COM_GPIN_OVR_STAT6, CHIP_INTR_AVS_FAIL_REG_MASK, 0); /* write-0-to-clear GPIN_OVR_STAT sticky bits */
            clear_chip_irq = true;;
        }

        /* FW DED */
        if (intr_type & CAPI_CHIP_INTR_MASK_FW_DED) {
            /* read to clear the MGT SRAM ECC since FW may not be able to 
            read-clear the register and create interrupt at the GP pin if it hangs */ 
            ERR_HSIP(hsip_rd_reg_(&capi_phy, COM_ECC_SRAM_STAT_PRTA));
            ERR_HSIP(hsip_rd_reg_(&capi_phy, COM_ECC_SRAM_STAT_PRTB));
            hsip_wr_fields((&capi_phy), COM_GPIN_OVR_STAT6, CHIP_INTR_FW_DED_REG_MASK, 0); /* write-0-to-clear GPIN_OVR_STAT sticky bits */
            clear_chip_irq = true;;
        }

        /* FW crash */
        if (intr_type & CAPI_CHIP_INTR_MASK_FW_CRASH) {
            hsip_wr_fields((&capi_phy), COM_GPIN_OVR_STAT6, (CHIP_INTR_FW_P0_CRASH_MASK | CHIP_INTR_FW_P1_CRASH_MASK), 0); /* write-0-to-clear GPIN_OVR_STAT sticky bits */
            clear_chip_irq = true;
        }

        /* BHFW SER or DED */
        ERR_HSIP ( rdata = hsip_rd_reg_((&capi_phy), COM_GPIN_STAT6) );
        if ((intr_type & (CAPI_CHIP_INTR_MASK_FW_SER | CAPI_CHIP_INTR_MASK_FW_DED)) &&
            (rdata & CHIP_INTR_BHFW_DED_REG_MASK)) {
            /* read to clear MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0 */
            phy_info_ptr->base_addr = BLACKHAWK_COM;
            ERR_HSIP(hsip_rd_reg_((&capi_phy), MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0));
            capi_phy.base_addr = MGT;
            hsip_wr_fields((&capi_phy), COM_GPIN_STAT6, CHIP_INTR_BHFW_DED_REG_MASK, 1); /* write-1-to-clear GPIN_STAT sticky bits */
            clear_chip_irq = true;
        }
    }

    /*clear interrupt at QUAD level - if the irq is not yet service, interrupt will come back*/
    if (clear_chip_irq) {
        capi_phy.base_addr = QUAD_SLV01_TOP_0_REGS;
        hsip_wr_fields((&capi_phy), QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, 0x3, 0x3); /* write-1-to-clear sticky bits */
        hsip_wr_fields((&capi_phy), QUAD_SLV01_BHIP13_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, 0x3, 0x3); /* write-1-to-clear sticky bits */
    }
    return RR_SUCCESS;
}

static unsigned int plp_millenio_count_set_bits(uint32_t n)
{
    unsigned int count = 0;
    while (n)
    {
        n &= (n-1) ;
        count++;
    }
    return count;
}

/**
 * @brief      plp_millenio_util_get_port_mask(capi_phy_info_t* phy_info_ptr)
 * @details    This API is used to get one-hot port mask for selected PORT to match the input line lane mask
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: phy info with line side lane mask
 * 
 * @return     port_mask: returns one-hot port mask based on CW. Max 8 plp_millenio_ports could be active at a time
 */
uint8_t plp_millenio_util_get_port_mask(capi_phy_info_t* phy_info_ptr)
{
    uint8_t port_idx = 0;
    capi_phy_info_t capi_phy;
    capi_config_info_t capi_cfg;
    uint8_t next_valid_port = 0;
    uint8_t port_mask = 0;
    uint16_t lane_mask = 0;

    plp_millenio_util_memcpy((void *)&capi_phy, (void*)phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.core_ip = CORE_IP_ALL;

    for(port_idx=0; port_idx<MAX_PORT; port_idx++)
    {
        plp_millenio_util_memset((void *)&capi_cfg, 0, sizeof(capi_config_info_t));

        capi_cfg.line_lane.lane_mask = 1<<port_idx;
        if(plp_millenio_capi_get_config(&capi_phy, &capi_cfg)==RR_SUCCESS ) {
            if( capi_cfg.func_mode){
                if(next_valid_port == port_idx){
                    next_valid_port = port_idx + plp_millenio_count_set_bits(capi_cfg.line_lane.lane_mask);

                    /* return port mask corresponding to the lane mask */
                    lane_mask = (phy_info_ptr->core_ip == CORE_IP_CLIENT) ? 
                        capi_cfg.host_lane.lane_mask : capi_cfg.line_lane.lane_mask;
                    if (phy_info_ptr->lane_mask & lane_mask) 
                        port_mask = (port_mask|(1<<port_idx));
                }
            } else {
                next_valid_port++;
            }
        }
    }
    return port_mask;
}


