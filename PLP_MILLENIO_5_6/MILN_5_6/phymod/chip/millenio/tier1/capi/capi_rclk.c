/**
 * @file     capi_rclk.c 
 * @author   FW Team
 * @date     09-26-2018
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   
 *
 * @section
 * 
 */
#include "access.h"
#include "utils/hr_time.h"
#include "millenio2_regs_public.h"
#include "capi_fw_intf.h"
#include "capi_rclk.h"
#include "capi.h"
#include "capi_cmd_intf.h"

extern void plp_millenio_capi_util_get_client_phy_info(capi_phy_info_t* capi_phy_info_ptr,
                                          phy_info_t*      phy_info_ptr,
                                          uint8_t          lane_index);
extern void plp_millenio_capi_util_get_lw_phy_info(capi_phy_info_t* capi_phy_info_ptr,
                               phy_info_t*      phy_info_ptr,
                               uint8_t          lane_index);

/**
 * @brief  uint8_t rclk_get_laneid_from_mask(uint16_t lane_mask)
 * @detail - this routine take the lane mask and return lane number

 * @public  : no
 * @private : yes - intenal used only
 *
 * @param[in] lane: lane mask
 * @return : lane number
 */
uint8_t plp_millenio_get_laneid_from_mask(uint16_t lane_mask) {
    uint8_t lane;

    switch (lane_mask) {
    case 0x1   : { lane = 0;    break; }
    case 0x2   : { lane = 1;    break; }
    case 0x4   : { lane = 2;    break; }
    case 0x8   : { lane = 3;    break; }
    case 0x10  : { lane = 4;    break; }
    case 0x20  : { lane = 5;    break; }
    case 0x40  : { lane = 6;    break; }
    case 0x80  : { lane = 7;    break; }
    case 0x100 : { lane = 8;    break; }
    case 0x200 : { lane = 9;    break; }
    case 0x400 : { lane = 10;   break; }
    case 0x800 : { lane = 11;   break; }
    case 0x1000: { lane = 12;   break; }
    case 0x2000: { lane = 13;   break; }
    case 0x4000: { lane = 14;   break; }
    case 0x8000: { lane = 15;   break; }
    default:
        lane = 0xff;
    }
    return (lane);
}

/**
 * @brief  return_result_t plp_millenio_rclk_p0(capi_rclk_cfg_t* recclk_ptr).
 * @detail - this routine configure/enable/routes RCLK0 out
 *           from various line and client channels, the device has 3 rclk
 *           outputs 0 , 1 and 2 .
 *           0 and 1 are single ended and 2 is differential. This function will
 *           configure the rclk output based on the input data rate clock and
 *           div settings.
 *           The  data rate clock ( selected from any client or line lane) will
 *           be divided and output the the  rclk 0 pinout.
 *           The  line or client lanes ( only one) can be selected as the source
 *           clock for the divider. The clock can be selectively squelched based on
 *           CDR loss of lock or Loss of signal for the channel providing the source
 *           clock to the divider.  the rate of the clock output is
 *           (data rate / ( 64 * div settings).  The div settings are 4 divide by 16,
 *           5 divide by 32, 6 divide by 64 , 7 divide by 128 .
 *
 * @param[in] phy_info:  provide PHY ID info
 * @param[in] recclk_ptr: user input command structure for setting the rclk ---
 *                        the line or client lanes are divided to output the clock
 *                        and the settings of the internal divider.  
 *
 * @return : status code pass or fail
 */
return_result_t plp_millenio_rclk_p0 (phy_info_t* capi_phy_ptr, capi_rclk_cfg_t* recclk_ptr )
{
    uint16_t rclk_enable;
    uint16_t rclk_div_ratio;
    uint8_t rclk_ln_id;
    uint32_t write_value;
    phy_info_t phy_info;
    capi_rclk_side_t rclk_side;

    memcpy(&phy_info, capi_phy_ptr, sizeof(phy_info_t));
    /* rclk_enable is used to enable the port or tristate the port*/
    rclk_enable      = (uint16_t)recclk_ptr->rclk_enable;
    /* this is the internal divder ratio to divided the line or client recoverd clock */
    rclk_div_ratio  = (uint16_t)recclk_ptr->rclk_div_ratio;
    /* this provides the lane that the clock  will be sourced from  */
    rclk_ln_id   = plp_millenio_get_laneid_from_mask(recclk_ptr->rclk_ln_mask);
    rclk_side = recclk_ptr->rclk_side;
    /* rclk output will be maximum of ~50 Mhz*/
    if(rclk_ln_id == 0xff || rclk_enable > 1 ||  (rclk_div_ratio > 7 || rclk_div_ratio < 4 )) {
        return RR_ERROR_WRONG_INPUT_VALUE;
    }


    phy_info.base_addr = OCTAL_TOP_REGS;

    /*squelch and set clk divider if channel 0 to 3 are selected */
    hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG, 0x0);
    if((rclk_ln_id < 8 && rclk_side == RCLK_CLIENT) || (rclk_ln_id < 4 && rclk_side == RCLK_LINE)) {

        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG, Q0_SQLCH_RECVCLK, rclk_enable);
        if(rclk_enable) {
            hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG, Q0_RECVCLK_DIV, rclk_div_ratio);
        }
    }
    else {
        /*squelch and set clk divider if channels 4 to 7 are selected */
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG, Q1_SQLCH_RECVCLK, rclk_enable);
        if(rclk_enable) {
            hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG, Q1_RECVCLK_DIV, rclk_div_ratio);
        }
    }

    /*reset divider if clock is enabled unreset the divider if not */
    if(rclk_enable) {
        hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_RST0_REG, 0xf);
        write_value = 1 <<  rclk_ln_id;
    }
    else {
        hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_RST0_REG, 0x0);
        write_value = 0;
    }

    /*enable/disable rclk selections for a given channel*/
    hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_LW_RECVCLK_EN0_REG, 0x0);           /*turn off line side*/
    hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_BH_RECVCLK_EN0_REG, 0x0);           /*turn off client side*/
    if(rclk_side == RCLK_CLIENT) {
        hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_BH_RECVCLK_EN0_REG, write_value);   /*enable client side*/
        /* enable the correct lane clock from client*/
        if(rclk_enable) {
            plp_millenio_capi_util_get_client_phy_info(capi_phy_ptr, &phy_info, rclk_ln_id);
            /* enable analog IP clock */
            hsip_wr_field_(&phy_info, AMS_RX_MILLENIO_RX_CONTROL_6, AMS_RX_RXCLK32_EN, 1);
            /*cannot blindly turnoff BH clk32 clock because other plp_millenio_ports may be using it*/
        }
    }

    if(rclk_side == RCLK_LINE) {
        hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_LW_RECVCLK_EN0_REG, write_value);
    }

    /*set output enable to release the output from tristate*/
    phy_info.base_addr = OCTAL_TOP_REGS;
    hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG, RCLK0_OEB, !rclk_enable);

    return RR_SUCCESS;
}

/**
 * @brief  return_result_t plp_millenio_rclk_p1(capi_rclk_cfg_t* recclk_ptr).
 * @detail - this routine configure/enable/routes RCLK0 out
 *           from various line and client channels, the device has 3 rclk
 *           outputs 0 , 1 and 2 .
 *           0 and 1 are single ended and 2 is differential. This function will
 *           configure the rclk output based on the input data rate clock and div
 *           settings.
 *           The  data rate clock ( from any client or line lane) will be divided
 *           and output the the  rclk 1 pinout. The  line or client lanes (only one)
 *           can be selected as the source clock for the divider.
 *           The clock can be selectively squelched based on  CDR loss of lock or
 *           Loss of signal for the channel providing the source clock to the divider.
 *           the rate of the clock output is (  data rate / ( 64 * div settings).
 *           the div settings are : 4 --divide by 16 , 5-- divide by 32, 6-- divide by 64 ,
 *           7-- divide by 128 .
 *
 * @param[in] phy_info:  provide PHY ID info
 * @param[in] recclk_ptr: user input command structure for setting the rclk ---
 *                        selected line or client lanes are divided to output the clock
 *                        and the settings of the internal divider.
 *
 * @return : status code: pass or fail
 */
return_result_t plp_millenio_rclk_p1 (phy_info_t* capi_phy_ptr, capi_rclk_cfg_t* recclk_ptr )
{
    uint16_t rclk_enable;
    uint16_t rclk_div_ratio;
    uint8_t rclk_ln_id;
    uint32_t write_value;
    phy_info_t phy_info;
    capi_rclk_side_t rclk_side;

    memcpy(&phy_info, capi_phy_ptr, sizeof(phy_info_t));

    /* rclk_enable is used to enable the port or tristate the port*/
    rclk_enable      = (uint16_t)recclk_ptr->rclk_enable;
    /* this is the internal divder ratio to divided the line or client recoverd clock */
    rclk_div_ratio  = (uint16_t)recclk_ptr->rclk_div_ratio;
    /* this provides the lane that the clock  will be sourced from  */
    rclk_ln_id      = plp_millenio_get_laneid_from_mask(recclk_ptr->rclk_ln_mask);
    rclk_side    = recclk_ptr->rclk_side;
    /* rclk output will be maximum of ~50 Mhz*/
    if(rclk_ln_id == 0xff || rclk_enable > 1 || (rclk_div_ratio > 7 || rclk_div_ratio < 4)) {
        return RR_ERROR_WRONG_INPUT_VALUE;
    }


    phy_info.base_addr = OCTAL_TOP_REGS;

    /*squelch and set clk divider if channel 0 to 3 are selected as source clock */
    hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG, 0x0);
    if((rclk_ln_id < 8 && rclk_side == RCLK_CLIENT) || (rclk_ln_id < 4 && rclk_side == RCLK_LINE)) {
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG, Q0_SQLCH_RECVCLK1, rclk_enable);
        if(rclk_enable)
            hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG, Q0_RECVCLK_DIV1, rclk_div_ratio);
    }
    else {
        /*squelch and set clk divider if channel 4 to 7 are selected as source clock */
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG, Q1_SQLCH_RECVCLK1, rclk_enable);
        if(rclk_enable)
            hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG, Q1_RECVCLK_DIV1, rclk_div_ratio);
    }

    /*unreset divider if clock is enabled reset the divider otherwise*/
    if(rclk_enable) {
        hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_RST1_REG, 0xf);
        write_value = 1 <<  rclk_ln_id;
    }
    else {
        hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_RST1_REG, 0x0);
        write_value = 0;
    }

    /* clear selection register*/
    hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_BH_RECVCLK_EN1_REG, 0x0);
    hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_LW_RECVCLK_EN1_REG, 0x0);
    /* enable the correnct lane clock from client*/
    if(rclk_side == RCLK_CLIENT) {
        hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_BH_RECVCLK_EN1_REG, write_value);
        if(rclk_enable) {
            /*enable the analog IP clock for the lane selected */
            plp_millenio_capi_util_get_client_phy_info(capi_phy_ptr, &phy_info, rclk_ln_id);
            hsip_wr_field_(&phy_info, AMS_RX_MILLENIO_RX_CONTROL_6, AMS_RX_RXCLK32_EN, 1);
        }
    }

    if(rclk_side == RCLK_LINE) {
        hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_LW_RECVCLK_EN1_REG, write_value);
    }


    /*set output enable to release the output from tristate*/
    phy_info.base_addr = OCTAL_TOP_REGS;
    hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG, RCLK1_OEB, !rclk_enable);

    return RR_SUCCESS;
}

/**
 * @brief   plp_millenio_rclk_p2(capi_rclk_cfg_t* recclk_ptr);
 * @detail - this routine configure/enable/routes RCLK2 differntial out 
 *           from various channels, the device has 3 rclk channels 0 , 1 and 2.
 *           0 and 1 are single ended and 2 is differential.
 *           the rate of the clock output is ( line data rate / ( 64 * div settings).
 *           The div settings are 0 divide by 1, 1 divide by 2, 2 divide by 4,
 *           3 divide by 8, 4 divide by 16 , 5 divide by 32, 6 divide by 64 ,
 *           7 divide by 128.
 *
 * @param[in] phy_info:  provide PHY ID info
 * @param[in] recclk_ptr: user input command structure for setting the rclk ---
 *                        which line or client lanes are divided to output the clock
 *                        and the settings of the internal divider.
 *
 * @return : status code: pass or fail
 */
return_result_t plp_millenio_rclk_p2 (phy_info_t* capi_phy_ptr, capi_rclk_cfg_t* recclk_ptr )
{
    uint16_t rclk_enable;
    uint16_t rclk_div_ratio;
    uint8_t rclk_ln_id;
    uint32_t write_value, pkg_id;
    phy_info_t phy_info;
    capi_rclk_side_t rclk_side;

    rclk_enable      = (uint16_t)recclk_ptr->rclk_enable;
    rclk_div_ratio  = (uint16_t)recclk_ptr->rclk_div_ratio;
    rclk_ln_id   = plp_millenio_get_laneid_from_mask(recclk_ptr->rclk_ln_mask);
    rclk_side = recclk_ptr->rclk_side;
    if(rclk_ln_id == 0xff || rclk_enable > 1 ||  rclk_div_ratio > 7) {
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /*set output enable*/
    memcpy(&phy_info, capi_phy_ptr, sizeof(phy_info_t));
    phy_info.base_addr = OCTAL_TOP_REGS;

    /*squelch and set clk divider if channel 0 to 3 are selected */
    hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG, 0x0);
    if((rclk_ln_id < 8 && rclk_side == RCLK_CLIENT) || (rclk_ln_id < 4 && rclk_side == RCLK_LINE)) {
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG, Q0_SQLCH_RECVCLK2, rclk_enable);
        if(rclk_enable)
            hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG, Q0_RECVCLK_DIV2, rclk_div_ratio);
    }
    else {
        /*squelch and set clk divider if channel 4 to 7 are selected */
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG, Q1_SQLCH_RECVCLK2, rclk_enable);

        if(rclk_enable)
            hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG, Q1_RECVCLK_DIV2, rclk_div_ratio);
    }

    /*unreset clock divider if enabled */
    if(rclk_enable) {
        hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_RST2_REG, 0xf);
        write_value = 1 <<  rclk_ln_id;
    }
    else {
        hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_RST2_REG, 0x0);
        write_value = 0;
    }

    /*enable/disable rclk for client side*/
    hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_BH_RECVCLK_EN2_REG, 0x0);
    hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_LW_RECVCLK_EN2_REG, 0x0);
    if(rclk_side == RCLK_CLIENT) {
        hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_BH_RECVCLK_EN2_REG, write_value);
        if(rclk_enable) {
            plp_millenio_capi_util_get_client_phy_info(capi_phy_ptr, &phy_info, rclk_ln_id);
            hsip_wr_field_(&phy_info, AMS_RX_MILLENIO_RX_CONTROL_6, AMS_RX_RXCLK32_EN, 1);
        }
    }
    /*enable/disable rclk for client side*/
    if(rclk_side == RCLK_LINE) {
        hsip_wr_reg_(&phy_info, MISC_OCTAL_CORE_LW_RECVCLK_EN2_REG, write_value);
    }
    /* enable analog registers for the port  this will output on the differnetial port */
    /*PLL are on different channel depend on package ide*/
    
    pkg_id = plp_millenio_util_get_package_id(capi_phy_ptr);
    if (pkg_id == 0x81724) {
        plp_millenio_capi_util_get_lw_phy_info(capi_phy_ptr, &phy_info, 7);
    }
    else {
        plp_millenio_capi_util_get_lw_phy_info(capi_phy_ptr, &phy_info, 0);
    }
    hsip_wr_field_(&phy_info, ANA_PLL_ANA_PLL_CTRL_9, TEST_SEL, rclk_enable);
    hsip_wr_reg_(&phy_info, ANA_PLL_ANA_PLL_CTRL_18, rclk_enable << 6);
    return RR_SUCCESS;

}

/**
 * @brief  plp_millenio_rclk_p0_squelch (phy_info_t* capi_phy_ptr, capi_squelch_rclk_cfg_t* recclk_ptr ).
 * @detail - call this routine to squelch/unsquelch rclk pin 0. The  operation will be that
 *           the clock is enabled and this function can be called to squelch the output.
 *
 * @param[in] phy_info:  provide PHY ID info
 * @param[in] recclk_ptr: user input command structure
                            1=squelch    0=unsquelch
 * @return : None
 */
return_result_t plp_millenio_rclk_p0_squelch (phy_info_t* capi_phy_ptr, capi_squelch_rclk_cfg_t* recclk_ptr )
{
    phy_info_t phy_info;

    memcpy(&phy_info, capi_phy_ptr, sizeof(phy_info_t));

    /*squelch*/
    phy_info.base_addr = OCTAL_TOP_REGS;
    if(recclk_ptr->rclk_squelch == ENUM_SQUELCH) {
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG, Q0_SQLCH_RECVCLK, 0x0);
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG, Q1_SQLCH_RECVCLK, 0x0);
    }
    /*unsquelch*/
    else {
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG, Q0_SQLCH_RECVCLK, 0x1);
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG, Q1_SQLCH_RECVCLK, 0x1);
    }

    return (RR_SUCCESS);
}

/**
 * @brief  plp_millenio_rclk_p1_squelch(phy_info_t* capi_phy_ptr, capi_squelch_rclk_cfg_t* recclk_ptr).
 * @detail - call this routine to squelch / unsquelch rclk output pin 1.
 *           The  operation will be that the clock is enabled and this function can be
 *           called to squelch the output.
 *
 * @param[in] phy_info:  provide PHY ID info
 * @param[in] recclk_ptr: user input command structure
 *                                  1 = squelch    0 = unsquelch
 * @return : None
 */
return_result_t plp_millenio_rclk_p1_squelch (phy_info_t* capi_phy_ptr, capi_squelch_rclk_cfg_t* recclk_ptr )
{
    phy_info_t phy_info;

    memcpy(&phy_info, capi_phy_ptr, sizeof(phy_info_t));

    /*squelch*/
    phy_info.base_addr = OCTAL_TOP_REGS;
    if(recclk_ptr->rclk_squelch == ENUM_SQUELCH) {
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG, Q0_SQLCH_RECVCLK1, 0x0);
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG, Q1_SQLCH_RECVCLK1, 0x0);
    }

    /*unsquelch*/
    else {
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG, Q0_SQLCH_RECVCLK1, 0x1);
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG, Q1_SQLCH_RECVCLK1, 0x1);
    }

    return (RR_SUCCESS);
}

/**
 * @brief  plp_millenio_rclk_p2_squelch(phy_info_t* capi_phy_ptr, capi_squelch_rclk_cfg_t* recclk_ptr)
 * @detail - call this routine to squelch / unsquelch rclk output pin  2
 
 * @public  : no
 * @private : yes - intenal used only
 *
 * @param[in] phy_info:  provide PHY ID info
 * @param[in] recclk_ptr: user input command structure
 *                      1 = squelch    0 = unsquelch
 * @return : None
 */
return_result_t plp_millenio_rclk_p2_squelch (phy_info_t* capi_phy_ptr, capi_squelch_rclk_cfg_t* recclk_ptr )
{
    phy_info_t phy_info;

    memcpy(&phy_info, capi_phy_ptr, sizeof(phy_info_t));

    /*squelch*/
    phy_info.base_addr = OCTAL_TOP_REGS;
    if(recclk_ptr->rclk_squelch == ENUM_SQUELCH) {
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG, Q0_SQLCH_RECVCLK2, 0x0);
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG, Q1_SQLCH_RECVCLK2, 0x0);
    }
    /*unsquelch */
    else {
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG, Q0_SQLCH_RECVCLK2, 0x1);
        hsip_wr_field_(&phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG, Q1_SQLCH_RECVCLK2, 0x1);
    }

    return (RR_SUCCESS);
}
