

/**
 *
 * @file     capi_chip_intr.h 
 * @author   BRCM HSIP Firmware Team
 * @date     03/01/2019
 * @version 1.0
 *
 * @property    $ Copyright: (c) 2020 Broadcom All Rights Reserved $
 *       No portions of this material may be reproduced in any form without the
 *       written permission of:
 *               Broadcom Limited
 *               1320 Ridder Park Drive
 *               San Jose, California 95131
 *               United States
 * All information contained in this document/file is Broadcom Limit company
 * private proprietary, trade secret, and remains the property of Broadcom
 * Limited. The intellectual and technical concepts contained herein are
 * proprietary to Broadcom Limited and may be covered by U.S. and Foreign Patents,
 * patents in process, and are protected by trade secret or copyright law.
 * Dissemination of this information or reproduction of this material is strictly
 * forbidden unless prior written permission is obtained from Bloadcom Limited.
 *
 * @brief   this file includes CAPI interrupt (chip interrupt to external host) function implementation.
 *
 * @section
 *
 */
#include "type_defns.h"
/* TODO: will include  millenio2_regs_public.h instead */
#include "millenio2_regs_public.h"
#include "common_def.h"
#include "access.h"
#include "capi_chip_intr.h"


/* ovrd error interrupt */

/**
 * @brief  return_result_t plp_millenio_capi_com_mgt_level_ovrd_irq_en(phy_info_t* phy_info_ptr, uint8_t gp, uint16_t mask, uint8_t enable)
 * @detail call this routine to enable/diable com_mgt level GPIN6 ovrd irq 
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @param[i] gp : 0 = used GP6 for override  1 = use GP7 for override
 * @param[in] mask:  
 *                   GP7 - 0x40 - SRAM SEC (1 bit error), 
 *                   GP6 - 0x80 - AVS failure, 
 *                   GP6 - 0x20 - SRAM DED (2 bits error)
 *                   GP6 - 0x10 - BHIP SRAM DED
 *                   GP6 - 0x04 - MSG OUT
 *                   GP6 - 0x02 - M0 P1 FW crash
 *                   GP6 - 0x01 - M0 P0 FW crash
 * @param[in] enable:  1 = enable   0 = disable
 * @return : none
*/
return_result_t plp_millenio_capi_com_mgt_level_ovrd_irq_en(phy_info_t* phy_info_ptr, uint8_t gp, uint16_t mask, uint8_t enable)
{
    uint16_t rd_value1, rd_value2;

    /*enable leaf level interrupt*/
    phy_info_ptr->base_addr = MGT;
    ERR_HSIP(rd_value1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, gp ? COM_GPIN_INTEN7 : COM_GPIN_INTEN6));
    ERR_HSIP(rd_value2 = (uint16_t)hsip_rd_reg_(phy_info_ptr, gp ? COM_GPIN_OVR_STAT_EN7 : COM_GPIN_OVR_STAT_EN6));

    if (enable) {

        phy_info_ptr->base_addr = MGT;

        /*enable interrupt*/
        if ((rd_value1 & mask) != mask) {
            hsip_wr_reg_(phy_info_ptr, gp ? COM_GPIN_INTEN7 : COM_GPIN_INTEN6, rd_value1 | mask);
        }
        if ((rd_value2 & mask) != mask) {
            hsip_wr_reg_(phy_info_ptr, gp ? COM_GPIN_OVR_STAT_EN7 : COM_GPIN_OVR_STAT_EN6, rd_value2 | mask);
        }
    }
    else {
        /*disable interrupt*/
        if ((rd_value1 & mask) == mask) {
            hsip_wr_reg_(phy_info_ptr, gp ? COM_GPIN_INTEN7 : COM_GPIN_INTEN6, rd_value1 & ~mask);
        }
        if ((rd_value2 & mask) == mask) {
            hsip_wr_reg_(phy_info_ptr, gp ? COM_GPIN_OVR_STAT_EN7 : COM_GPIN_OVR_STAT_EN6, rd_value2 & ~mask);
        }
    }

    return RR_SUCCESS;
}



/**
 * @brief  uint16_t plp_millenio_capi_com_mgt_level_ovrd_irq_get_status(phy_info_t* phy_info_ptr, uint8_t gp)
 * @detail call this routine to get ovrd interrupt status
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @param[i] gp : 0 = used GP6 for status 1 = use GP7 for status 
 * @return interrupt status:
 *                   GP7 - 0x40 - SRAM SEC (1 bit error), 
 *                   GP6 - 0x80 - AVS failure, 
 *                   GP6 - 0x20 - SRAM DED (2 bits error)
 *                   GP6 - 0x10 - BHIP SRAM DED
 *                   GP6 - 0x04 - MSG OUT
 *                   GP6 - 0x02 - M0 P1 FW crash
 *                   GP6 - 0x01 - M0 P0 FW crash
*/
/*Alex will write simple code to handle lasi interrupt on host side*/
uint16_t plp_millenio_capi_com_mgt_level_ovrd_irq_get_status(phy_info_t* phy_info_ptr, uint8_t gp)
{
    uint16_t rd_value;

    phy_info_ptr->base_addr = MGT;
    ERR_HSIP(rd_value = (uint16_t)hsip_rd_reg_(phy_info_ptr, gp ? COM_GPIN_OVR_STAT7 : COM_GPIN_OVR_STAT6));
    return(rd_value);
}


/**
 * @brief  return_result_t plp_millenio_capi_com_mgt_level_ovrd_irq_clr(phy_info_t* phy_info_ptr, uint8_t gp, uint16_t mask)
 * @detail call this routine to clear  ovrd interrupt
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @param[i] gp : 0 = used GP6 for override  1 = use GP7 for override
 * @param[in] mask: 
 *                   GP7 - 0x40 - SRAM SEC (1 bit error), 
 *                   GP6 - 0x80 - AVS failure, 
 *                   GP6 - 0x20 - SRAM DED (2 bits error)
 *                   GP6 - 0x10 - BHIP SRAM DED
 *                   GP6 - 0x04 - MSG OUT
 *                   GP6 - 0x02 - M0 P1 FW crash
 *                   GP6 - 0x01 - M0 P0 FW crash
 * @return : none
*/
return_result_t plp_millenio_capi_com_mgt_level_ovrd_irq_clr(phy_info_t* phy_info_ptr, uint8_t gp, uint16_t mask)
{
    uint16_t rd_value1;

    phy_info_ptr->base_addr = MGT;
    ERR_HSIP(rd_value1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, gp ? COM_GPIN_OVR_STAT7 : COM_GPIN_OVR_STAT6));
    /*clear interrupt at MGT level*/
    if ((rd_value1 & mask) == mask) {
        hsip_wr_reg_(phy_info_ptr, gp ? COM_GPIN_OVR_STAT7 : COM_GPIN_OVR_STAT6, rd_value1 & ~mask);
    }
    
    /*clear interrupt at QUAD level*/
    phy_info_ptr->base_addr = QUAD_SLV01_REGS;
    ERR_HSIP(rd_value1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT));
    hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, rd_value1);
    ERR_HSIP(rd_value1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_BHIP13_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT));
    hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_BHIP13_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, rd_value1);

    return RR_SUCCESS;
}


/* link up / down interrupt */
/**
 * @brief  return_result_t plp_millenio_capi_com_mgt_level_link_irq_get_status(phy_info_t* phy_info_ptr, uint32_t* riseIrq, uint32_t* fallIrq, uint32_t mask))
 * @detail call this routine to get interrupt status.
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @param[out] irqStat - trigger high interrupt status
 * @param[in] mask: this is 32 bit mask.  valid range is bit[31:0]
 * @return : none
*/
return_result_t plp_millenio_capi_com_mgt_level_link_irq_get_status(phy_info_t* phy_info_ptr, uint32_t* irqStat, uint32_t mask)
{
    return_result_t retval = RR_SUCCESS;
    /*read all pending interrupt*/
    ERR_HSIP(*irqStat = hsip_rd_reg_(phy_info_ptr, GPIO_INT_MIS_L));

    return retval;
}


/**
 * @brief  return_result_t plp_millenio_capi_com_mgt_level_link_irq_clr (phy_info_t* phy_info_ptr)
 * @detail call this routine to clear irq for link up/down
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @param[in] mask: this is 32 bit mask.  valid range is bit[31:0]
 * @return : none
*/
return_result_t plp_millenio_capi_com_mgt_level_link_irq_clr(phy_info_t* phy_info_ptr, uint32_t mask)
{
    uint32_t rd_value1;

    /*clear GPIO leaf level interrupt*/
    phy_info_ptr->base_addr = MGT;

    /*read all pending interrupt*/
    ERR_HSIP(rd_value1 = hsip_rd_reg_(phy_info_ptr, GPIO_INT_MIS_L));

    /*clear all pending interrupt*/
    hsip_wr_reg_(phy_info_ptr, GPIO_INT_IC_L, rd_value1 & mask);

    /*clear COM MGT level interrupt*/
    ERR_HSIP(rd_value1 = hsip_rd_reg_(phy_info_ptr, COM_GPIN_STAT7));
    /* bit 11 of GPIN_7 is link up/down IRQ */
    hsip_wr_reg_(phy_info_ptr, COM_GPIN_STAT7, rd_value1 & 0x800);

    /*clear interrupt at QUAD level - if the irq is not yet service, interrupt will come  back*/
    phy_info_ptr->base_addr = QUAD_SLV01_REGS;
    ERR_HSIP(rd_value1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT));
    hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, rd_value1);
    ERR_HSIP(rd_value1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_BHIP13_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT));
    hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_BHIP13_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, rd_value1);

    return RR_SUCCESS;
}


/**
 * @brief  return_result_t plp_millenio_capi_com_mgt_level_link_irq_en (phy_info_t* phy_info_ptr, uint8_t enable)
 * @detail call this routine to enable/diable irq for link up/down
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @param[in] mask: this is 32 bit mask.  valid range is bit[31:0]
 * @param[in] enable:  1 = enable   0 = disable
 * @return : none
*/
return_result_t plp_millenio_capi_com_mgt_level_link_irq_en(phy_info_t* phy_info_ptr, uint32_t mask, uint8_t enable)
{
    uint16_t rd_value1, mask_local;
    uint32_t dir_l, rise_edge_l, mask_l, rd_value2;

    /*clear all pending interrupt of link up/down type*/
    /*plp_millenio_capi_com_mgt_level_link_irq_clr(phy_info_ptr, mask); */

    /*plp_millenio_capi_com_mgt_level_link_irq_clr(phy_info_ptr, mask);  */
    ERR_HSIP(rd_value2 = hsip_rd_reg_(phy_info_ptr, GPIO_INT_RIS_L));

    /*clear all pending interrupt*/
    hsip_wr_reg_(phy_info_ptr, GPIO_INT_IC_L, (rd_value2)& mask);

    /*clear COM MGT level interrupt*/
    ERR_HSIP(rd_value1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, COM_GPIN_STAT7));
    /* bit 11 of GPIN_7 is link up/down IRQ */
    hsip_wr_reg_(phy_info_ptr, COM_GPIN_STAT7, rd_value1 & 0x800);

    /*clear interrupt at QUAD level - if the irq is not yet service, interrupt will come  back*/
    phy_info_ptr->base_addr = QUAD_SLV01_REGS;
    ERR_HSIP(rd_value1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT));
    hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, rd_value1);
    ERR_HSIP(rd_value1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_BHIP13_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT));
    hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_BHIP13_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, rd_value1);

    /*enable leaf level interrupt*/
    phy_info_ptr->base_addr = MGT;
    /* bit 11 of GPIN_7 is link up/down IRQ */
    mask_local = 0x800;
    ERR_HSIP(rd_value1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, COM_GPIN_INTEN7));
    ERR_HSIP(dir_l = hsip_rd_reg_(phy_info_ptr, GPIO_DIR_L));
    ERR_HSIP(rise_edge_l = hsip_rd_reg_(phy_info_ptr, GPIO_INT_EVT_L));
    ERR_HSIP(mask_l = hsip_rd_reg_(phy_info_ptr, GPIO_INT_MASK_L));
    if (enable) {

        phy_info_ptr->base_addr = MGT;

        /*enable gp7 bit 11 interrupt*/
        if ((rd_value1 & mask_local) != mask_local) {
            hsip_wr_reg_(phy_info_ptr, COM_GPIN_INTEN7, rd_value1 | mask_local);
        }

        if ((dir_l & mask) != mask) {
            hsip_wr_reg_(phy_info_ptr, GPIO_DIR_L, dir_l | mask);
        }

        if ((rise_edge_l & mask) != mask) {
            hsip_wr_reg_(phy_info_ptr, GPIO_INT_EVT_L, rise_edge_l | mask);
        }

        if ((mask_l & mask) != mask) {
            hsip_wr_reg_(phy_info_ptr, GPIO_INT_MASK_L, mask_l | mask);
        }
    }
    else {
        /*disable gp7 bit 11 interrupt*/
        if ((rd_value1 & mask_local) == mask_local) {
            hsip_wr_reg_(phy_info_ptr, COM_GPIN_INTEN7, rd_value1 & ~mask_local);
        }

        if ((dir_l & mask) == mask) {
            hsip_wr_reg_(phy_info_ptr, GPIO_DIR_L, dir_l & ~mask);
        }

        if ((rise_edge_l & mask) == mask) {
            hsip_wr_reg_(phy_info_ptr, GPIO_INT_EVT_L, rise_edge_l & ~mask);
        }

        if ((mask_l & mask) == mask) {
            hsip_wr_reg_(phy_info_ptr, GPIO_INT_MASK_L, mask_l & ~mask);
        }
    }

    return RR_SUCCESS;
}


/*sram error interrupt*/
/**
 * @brief  uint16_t plp_millenio_capi_bhip_level_bh_sram_ecc_irq_get_status(phy_info_t* phy_info_ptr, uint8_t enable)
 * @detail call this routine to get and clear bh M0 ECC status, 
 *         we don't need clear function since it is read to clear.
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @return : interrupt status: 
                0x1 - BH Micro rmi cr ecc corr err intr en
                0x2 - BH Micro rmi cr ecc uncorr err intr en
                0x4 - BH Micro rmi cr ecc multirow err intr en
                0x10 - BH Micro rmi dr ecc corr err intr en
                0x20 - BH Micro rmi dr ecc uncorr err intr en
                0x40 - BH Micro rmi dr ecc multirow err intr en
*/
uint16_t plp_millenio_capi_bhip_level_bh_sram_ecc_irq_get_status(phy_info_t* phy_info_ptr)
{
    uint16_t rd_value;

    phy_info_ptr->base_addr = BLACKHAWK_COM;
    ERR_HSIP(rd_value = (uint16_t)hsip_rd_reg_(phy_info_ptr, MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0));
    return(rd_value);

}


/**
 * @brief  return_result_t plp_millenio_capi_com_mgt_level_bhip_sram_ecc_irq_en(phy_info_t* phy_info_ptr, uint8_t enable)
 * @detail call this routine to enable/diable com_mgt level GPIN6 irq
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @param[in] enable:  1 = enable   0 = disable
 * @return : none
*/
return_result_t plp_millenio_capi_com_mgt_level_bhip_sram_ecc_irq_en(phy_info_t* phy_info_ptr, uint8_t enable)
{
    uint16_t rd_value, mask;

    phy_info_ptr->base_addr = MGT;
    ERR_HSIP(rd_value = (uint16_t)hsip_rd_reg_(phy_info_ptr, COM_GPIN_INTEN6));
    /* bit 4 is BHIP SRAM ECC IRQ MUX in GPIN_6 */
    mask = 0x10;
    if (enable) {
        if ((rd_value & mask) != mask) {
            hsip_wr_reg_(phy_info_ptr, COM_GPIN_INTEN6, rd_value | mask);
        }
    }
    else {
        if ((rd_value & mask) == mask) {
            hsip_wr_reg_(phy_info_ptr, COM_GPIN_INTEN6, rd_value & ~mask);
        }
    }

    return RR_SUCCESS;
}


/**
 * @brief  return_result_t plp_millenio_capi_bhip_level_bh_sram_ecc_irq_en(phy_info_t* phy_info_ptr, uint8_t enable)
 * @detail call this routine to enable/diable BHIP M0 ECC leaf level interrupt
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @param[in] enable:  1 = enable IRQ   0 = disable IRQ
 * @return : none
*/
return_result_t plp_millenio_capi_bhip_level_bh_sram_ecc_irq_en(phy_info_t* phy_info_ptr, uint8_t enable)
{
    uint16_t rd_value, mask;

    /* enable BHIP SRAM SEC and DED and multi-row error interrupt */
    mask = 0x77;
    if (enable) {
        
        plp_millenio_capi_com_mgt_level_bhip_sram_ecc_irq_en(phy_info_ptr, 1);

        phy_info_ptr->base_addr = BLACKHAWK_COM;
        ERR_HSIP(rd_value = (uint16_t)hsip_rd_reg_(phy_info_ptr, MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0));
        if ((rd_value & mask) != mask) {
            hsip_wr_reg_(phy_info_ptr, MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0, rd_value | mask);
        }
    }
    else {
        phy_info_ptr->base_addr = BLACKHAWK_COM;
        ERR_HSIP(rd_value = (uint16_t)hsip_rd_reg_(phy_info_ptr, MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0));
        if ((rd_value & mask) == mask) {
            hsip_wr_reg_(phy_info_ptr, MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0, rd_value & ~mask);
        }
    }

    return RR_SUCCESS;
}

/**
 * @brief  return_result_t plp_millenio_capi_bhip_level_bh_sram_ecc_irq_clr (phy_info_t* phy_info_ptr)
 * @detail call this routine to clear irq for BH SRAM ECC IRQ
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @return : none
*/
return_result_t plp_millenio_capi_bhip_level_bh_sram_ecc_irq_clr(phy_info_t* phy_info_ptr)
{
    uint32_t rd_value1;

    /*clear GPIO leaf level interrupt*/
    phy_info_ptr->base_addr = MGT;

    /*clear COM MGT level interrupt*/
    ERR_HSIP(rd_value1 = hsip_rd_reg_(phy_info_ptr, COM_GPIN_STAT6));
    /* bit 4 is BHIP SRAM ECC IRQ MUX in GPIN_6 */
    hsip_wr_reg_(phy_info_ptr, COM_GPIN_STAT6, rd_value1 & 0x10);

    /*clear interrupt at QUAD level - if the irq is not yet service, interrupt will come  back*/
    phy_info_ptr->base_addr = QUAD_SLV01_REGS;
    ERR_HSIP(rd_value1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT));
    hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, rd_value1);
    ERR_HSIP(rd_value1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_BHIP13_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT));
    hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_BHIP13_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT, rd_value1);

    return RR_SUCCESS;
}

