/**
 *
 * @file    capi_rst.c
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
#include "capi_rst.h"

/***************************************************************
**  const definition for register access
***************************************************************/

/***************************************************************
**  CAPI function definition
***************************************************************/

/**
 * @brief       plp_millenio_capi_rst_igr_fec_enc_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t host_mask ,rstb_ctrl_t cfg);
 * @details     set function to assert or deassert the igr_fec_enc_drstb
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param       host_mask: lane mask
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_capi_rst_igr_fec_enc_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t host_mask, rstb_ctrl_t cfg)
{
    int retVal = RR_SUCCESS;
    hsip_wr_fields(phy_info_ptr, CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER,   ((host_mask & 0x00ff)<<8), ((cfg==RSTB_DEASSERT) ?  0xff00 : 0x0000));
    hsip_wr_fields(phy_info_ptr, CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER,  (host_mask & 0xff00), ((cfg==RSTB_DEASSERT) ?  0xff00 : 0x0000));
    return (return_result_t)retVal;
}   /*  plp_millenio_capi_rst_igr_fec_enc_drstb_ln_cfg_set   */


/**
 * @brief       plp_millenio_capi_rst_egr_fec_enc_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t line_mask ,rstb_ctrl_t cfg);
 * @details     set function to assert or deassert the egr_fec_enc_drstb
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param       line_mask: lane mask
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_capi_rst_egr_fec_enc_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t line_mask, rstb_ctrl_t cfg)
{
    int retVal = RR_SUCCESS;
    hsip_wr_fields(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER,  ((line_mask & 0x00ff)<<8), ((cfg==RSTB_DEASSERT) ? 0xff00  : 0x0000 ));
    return (return_result_t)retVal;
}   /*  plp_millenio_capi_rst_egr_fec_enc_drstb_ln_cfg_set   */


/**
 * @brief       plp_millenio_capi_rst_igr_fec_dec_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t line_mask ,rstb_ctrl_t cfg);
 * @details     set function to assert or deassert the igr_fec_dec_drstb
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param       line_mask: lane mask
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_capi_rst_igr_fec_dec_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t line_mask ,rstb_ctrl_t cfg)
{
    hsip_wr_fields(phy_info_ptr, CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL0_REGISTER,   ((line_mask & 0x00ff)<<8), ((cfg==RSTB_DEASSERT) ?  0xff00 : 0x0000));
    return RR_SUCCESS;
}   /*  plp_millenio_capi_rst_igr_fec_dec_drstb_ln_cfg_set   */


/**
 * @brief       plp_millenio_capi_rst_egr_fec_dec_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t host_mask ,rstb_ctrl_t cfg);
 * @details     set function to assert or deassert the egr_fec_dec_drstb
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param       host_mask: lane mask
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_capi_rst_egr_fec_dec_drstb_ln_cfg_set(const phy_info_t* phy_info_ptr, uint16_t host_mask ,rstb_ctrl_t cfg)
{
    if (host_mask & 0xFF) {
        hsip_wr_fields(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL0_REGISTER,   ((host_mask & 0x00ff)<<8), ((cfg==RSTB_DEASSERT) ?  0xff00 : 0x0000));
    }
    if (host_mask & 0xFF00) {
        hsip_wr_fields(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL3_REGISTER,  (host_mask & 0xff00), ((cfg==RSTB_DEASSERT) ?  0xff00 : 0x0000));
    }
    return RR_SUCCESS;
}   /*  plp_millenio_capi_rst_egr_fec_dec_drstb_ln_cfg_set   */


return_result_t plp_millenio_capi_rst_egr_fec_enc_ogbox_drstb_ln_cfg_set(phy_info_t* phy_info_ptr, uint16_t line_mask ,rstb_ctrl_t cfg)
{
    int retVal = RR_SUCCESS;
    uint16_t reg_bit_mask ;

    if (line_mask & 0xF0) { /* quad1 */
        phy_info_ptr->base_addr = FEC_ENC_TOP_QUAD1_LINE_REGS;
        reg_bit_mask = (line_mask << 4) & 0x0F00;  /* shift mask from 7:4 to 11:8 */
    }
    else { /* quad0 */
        phy_info_ptr->base_addr = FEC_ENC_TOP_QUAD0_LINE_REGS;
        reg_bit_mask = (line_mask << 8) & 0x0F00; /* shift mask from 3:0 to 11:8 */
    }

    hsip_wr_fields(phy_info_ptr, FEC_ENC_TOP_KP4_SW_RESET_GBOX_PFIFO , reg_bit_mask,((cfg == RSTB_ASSERT)? 0x0000 : 0x0F00  )); /* only bit_mask fields will be written.. So bit_value for other bits, even though are specified here, will be ignored */
  return (return_result_t)retVal;
}

/**
 * @brief     plp_millenio_capi_rst_igr_fec_enc_ogbox_drstb_ln_cfg_set(phy_info_t* phy_info_ptr, uint8_t quad, uint16_t host_mask ,rstb_ctrl_t cfg);
 * @details   set function to assert or deassert the igr_fec_dec_drstb
 * @property
 * @public
 * @private
 * @example
 *
 * @param     phy_info_ptr: phy info pointer
 * @param     host_mask: lane mask
 * @param     cfg:RSTB_ASSERT to assert the reset; RSTB_DEASSERT to deassert the reset
 
 *
 * @return    return_result_t
 */
return_result_t plp_millenio_capi_rst_igr_fec_enc_ogbox_drstb_ln_cfg_set(phy_info_t* phy_info_ptr, uint8_t quad, uint16_t host_mask ,rstb_ctrl_t cfg)
{
    int retVal = RR_SUCCESS;
    uint16_t reg_bit_mask ;

    if (quad && (host_mask & 0xFF00)) { /* quad1 */
        reg_bit_mask = (host_mask >> 8) & 0x00FF;
    }
    else if (quad && (host_mask & 0xF0)) { /* quad1 for 81358 */
        reg_bit_mask = (host_mask >> 4) & 0x000F;
    }
    else { /* quad0 */
        reg_bit_mask = host_mask & 0x00FF;
    }
    phy_info_ptr->base_addr = (quad) ? QUAD_SLV01_TOP_1_REGS : QUAD_SLV01_TOP_0_REGS;

    hsip_wr_fields(phy_info_ptr, QUAD_SLV01_CLTMT_CTL_12_REGISTER , reg_bit_mask,((cfg == RSTB_ASSERT)? 0x00FF : 0x0000  )); /* only bit_mask fields will be written.. So bit_value for other bits, even though are specified here, will be ignored */
  return (return_result_t)retVal;
}


/**
 * @brief       plp_millenio_capi_rst_igr_fec_dec_drstb_ln_cfg_get(const phy_info_t* phy_info_ptr, uint16_t line_mask ,rstb_ctrl_t* cfg);
 * @details     get function to assert or deassert the igr_fec_dec_drstb
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param       line_mask: lane mask
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_capi_rst_igr_fec_dec_drstb_ln_cfg_get(const phy_info_t* phy_info_ptr, uint16_t line_mask, rstb_ctrl_t* cfg)
{
    uint16_t rdata = 0;

    ERR_HSIP ( rdata = hsip_rd_fields(phy_info_ptr, CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL0_REGISTER, ((line_mask & 0xff)<<8)) );
    *cfg = (!rdata) ? RSTB_ASSERT : RSTB_DEASSERT;
    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_capi_rst_egr_fec_dec_drstb_ln_cfg_get(const phy_info_t* phy_info_ptr, uint16_t host_mask ,rstb_ctrl_t* cfg);
 * @details     get function to assert or deassert the egr_fec_dec_drstb
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure
 * @param       host_mask: lane mask
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_capi_rst_egr_fec_dec_drstb_ln_cfg_get (const phy_info_t* phy_info_ptr, uint16_t host_mask ,rstb_ctrl_t* cfg)
{
    uint16_t rdata = 0;

    if (host_mask & 0xFF) {
        ERR_HSIP ( rdata = hsip_rd_fields(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL0_REGISTER, ((host_mask & 0x00ff)<<8)) );
    } else if (host_mask & 0xFF00) {
        ERR_HSIP( rdata = hsip_rd_fields(phy_info_ptr, CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL3_REGISTER, (host_mask & 0xff00)) );
    }
    *cfg = (!rdata) ? RSTB_ASSERT : RSTB_DEASSERT;
    return RR_SUCCESS;
}   

