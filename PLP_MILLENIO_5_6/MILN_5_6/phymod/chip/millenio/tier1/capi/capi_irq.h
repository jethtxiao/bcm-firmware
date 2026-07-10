/**
 * @file     capi_irq.h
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

#ifndef CAPI_IRQ_H
#define CAPI_IRQ_H

#include "capi.h"
#include "capi_portmap_irq.h"

#ifdef __cplusplus
extern "C" {
#endif

    /* CHIP Level INTR indication */
    typedef enum capi_chip_intr_type_mask_e {
        CAPI_CHIP_INTR_MASK_AVS_FAIL        = 0x1 << 0,
        CAPI_CHIP_INTR_MASK_FW_CRASH        = 0x1 << 1, 
        CAPI_CHIP_INTR_MASK_MSG_OUT         = 0x1 << 2, 
        CAPI_CHIP_INTR_MASK_FW_SER          = 0x1 << 3, 
        CAPI_CHIP_INTR_MASK_FW_DED          = 0x1 << 4,
        CAPI_CHIP_INTR_MASK_INTR_PIN        = 0x1 << 5,
        CAPI_CHIP_INTR_MASK                 = 0x3F,
    } capi_chip_intr_type_mask_t;

    typedef enum capi_chip_intr_reg_mask_e {
        CHIP_INTR_AVS_FAIL_REG_MASK         = 0x1 << 7,
        CHIP_INTR_FW_SER_REG_MASK           = 0x1 << 6,
        CHIP_INTR_FW_DED_REG_MASK           = 0x1 << 5,
        CHIP_INTR_BHFW_DED_REG_MASK         = 0x1 << 4,
        CHIP_INTR_MSG_OUT_REG_MASK          = 0x1 << 2,
        CHIP_INTR_FW_P1_CRASH_MASK          = 0x1 << 1,
        CHIP_INTR_FW_P0_CRASH_MASK          = 0x1 << 0,
    } capi_chip_intr_reg_mask_y;

    /* PORT level INTR indication */
    typedef enum capi_port_intr_type_mask_e {
        CAPI_PORT_INTR_MASK_RX_LOS_CDR_LOL      = 0x1 << 0, 
        CAPI_PORT_INTR_MASK_RX_FAULT            = 0x1 << 1, 
        CAPI_PORT_INTR_MASK_RX_LINK_UP          = 0x1 << 2, 
        CAPI_PORT_INTR_MASK_RX_LINK_DOWN        = 0x1 << 3, 
        CAPI_PORT_INTR_MASK_TX_LOS_CDR_LOL      = 0x1 << 8, 
        CAPI_PORT_INTR_MASK_TX_FAULT            = 0x1 << 9, 
        CAPI_PORT_INTR_MASK_TX_LINK_UP          = 0x1 <<10, 
        CAPI_PORT_INTR_MASK_TX_LINK_DOWN        = 0x1 <<11, 
        CAPI_PORT_INTR_MASK_LOS_CDR_LOL         = 0x101, 
        CAPI_PORT_INTR_MASK_FAULT               = 0x202, 
        CAPI_PORT_INTR_MASK_LINK                = 0xC0C, 
        CAPI_PORT_INTR_MASK                     = 0xF0F, 
    } capi_port_intr_type_mask_t;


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
return_result_t plp_millenio_capi_port_irq_sts_get (capi_phy_info_t* phy_info_ptr, uint8_t port_mask, uint16_t intr_type, uint16_t* irq_sts_ptr);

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
return_result_t plp_millenio_capi_port_irq_ena_get (capi_phy_info_t* phy_info_ptr, uint8_t port_mask, uint16_t* irq_ena_ptr);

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
return_result_t plp_millenio_capi_chip_irq_sts_get (capi_phy_info_t* phy_info_ptr, uint16_t intr_type, uint16_t* irq_sts_ptr);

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
return_result_t plp_millenio_capi_chip_irq_sts_clr (capi_phy_info_t* phy_info_ptr, uint16_t intr_type);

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
return_result_t plp_millenio_capi_port_irq_sts_clr (capi_phy_info_t* phy_info_ptr, uint8_t port_mask, uint16_t intr_type);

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
return_result_t plp_millenio_capi_chip_irq_ena_set (capi_phy_info_t* phy_info_ptr, uint16_t intr_type, uint16_t enable);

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
uint8_t plp_millenio_util_get_port_mask(capi_phy_info_t* phy_info_ptr);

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
return_result_t plp_millenio_capi_port_irq_ena_set (capi_phy_info_t* phy_info_ptr, uint8_t port_mask, uint16_t intr_type, uint16_t enable);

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
return_result_t plp_millenio_capi_chip_irq_ena_get (capi_phy_info_t* phy_info_ptr, uint16_t* irq_ena_ptr);

#ifdef __cplusplus
}
#endif

#endif

