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
 *               Broadcom Inc
 *               1320 Ridder Park Drive
 *               San Jose, California 95131
 *               United States
 * All information contained in this document/file is Broadcom Limit company
 * private proprietary, trade secret, and remains the property of Broadcom
 * Limited. The intellectual and technical concepts contained herein are
 * proprietary to Broadcom and may be covered by U.S. and Foreign Patents,
 * patents in process, and are protected by trade secret or copyright law.
 * Dissemination of this information or reproduction of this material is strictly
 * forbidden unless prior written permission is obtained from Bloadcom Limited.
 *
 * @brief   this file includes CAPI interrupt (chip interrupt to external host) function implementation.
 *
 * @section
 * 
 */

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
return_result_t plp_millenio_capi_com_mgt_level_ovrd_irq_en(phy_info_t* phy_info_ptr, uint8_t gp, uint16_t mask, uint8_t enable);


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
uint16_t plp_millenio_capi_com_mgt_level_ovrd_irq_get_status(phy_info_t* phy_info_ptr, uint8_t gp);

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
 return_result_t plp_millenio_capi_com_mgt_level_ovrd_irq_clr(phy_info_t* phy_info_ptr, uint8_t gp, uint16_t mask);



/**
 * @brief  return_result_t plp_millenio_capi_com_mgt_level_link_irq_get_status(phy_info_t* phy_info_ptr, uint32_t* riseIrq, uint32_t* fallIrq, uint32_t mask))
 * @detail call this routine to get interrupt status.
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @param[in] mask: this is 32 bit mask.  valid range is bit[21:6]
 * @param[out] riseIrq - trigger high interrupt status
 * @param[out] fallIrq - trigger low interrupt status
 * @return : none
*/
return_result_t plp_millenio_capi_com_mgt_level_link_irq_get_status(phy_info_t* phy_info_ptr, uint32_t* irqStat, uint32_t mask);

/**
 * @brief  return_result_t plp_millenio_capi_com_mgt_level_link_irq_clr (phy_info_t* phy_info_ptr)
 * @detail call this routine to clear irq for link up/down
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @param[in] mask: this is 32 bit mask.  valid range is bit[21:6]
 * @return : none
*/
return_result_t plp_millenio_capi_com_mgt_level_link_irq_clr(phy_info_t* phy_info_ptr, uint32_t mask);

/**
 * @brief  return_result_t plp_millenio_capi_com_mgt_level_link_irq_en (phy_info_t* phy_info_ptr, uint8_t enable)
 * @detail call this routine to enable/diable irq for link up/down
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @param[in] mask: this is 32 bit mask.  valid range is bit[21:6]
 * @param[in] enable:  1 = enable   0 = disable
 * @return : none
*/
return_result_t plp_millenio_capi_com_mgt_level_link_irq_en(phy_info_t* phy_info_ptr, uint32_t mask, uint8_t enable);

/**
 * @brief  uint16_t plp_millenio_capi_bhip_level_bh_sram_ecc_irq_get_status(phy_info_t* phy_info_ptr, uint8_t enable)
 * @detail call this routine to get and clear bh M0 ECC status
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @return : interrupt status
*/
uint16_t plp_millenio_capi_bhip_level_bh_sram_ecc_irq_get_status(phy_info_t* phy_info_ptr);

/**
 * @brief  return_result_t plp_millenio_capi_bhip_level_bh_sram_ecc_irq_en(phy_info_t* phy_info_ptr, uint8_t enable)
 * @detail call this routine to enable/diable BHIP M0 ECC leaf level interrupt
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @param[in] enable:  1 = enable   0 = disable
 * @return : none
*/
return_result_t plp_millenio_capi_bhip_level_bh_sram_ecc_irq_en(phy_info_t* phy_info_ptr, uint8_t enable);

/**
 * @brief  return_result_t plp_millenio_capi_bhip_level_bh_sram_ecc_irq_clr (phy_info_t* phy_info_ptr)
 * @detail call this routine to clear irq for BH SRAM ECC IRQ
 * @public
 * @private
 *
 * @param[in] bbaddr device base address
 * @return : none
*/
return_result_t plp_millenio_capi_bhip_level_bh_sram_ecc_irq_clr(phy_info_t* phy_info_ptr);

