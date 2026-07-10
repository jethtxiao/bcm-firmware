/** 
 * @file   chal_spec_gen.c
 * @author FW Team
 * @date   9/14/2018
 * @version 1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief  This file includes Millenio2 Line Side SSPRQ & QPRBS13 Generator IP blocks cHAL function implementation
 *
 */
 
#include "regs_common.h"
#include "type_defns.h"
#include "capi.h"

static uint32_t plp_millenio_ssprq_gen_reg_array[8] = {
    QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_SSPRQ_GEN1_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_SSPRQ_GEN2_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_SSPRQ_GEN3_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_SSPRQ_GEN4_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_SSPRQ_GEN5_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_SSPRQ_GEN6_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_SSPRQ_GEN7_CSR0_REGISTER_CLTX_PATTGEN
};

static uint32_t plp_millenio_los_pgen_reg_array[8] = {
    QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_LOS_PGEN1_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_LOS_PGEN2_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_LOS_PGEN3_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_LOS_PGEN4_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_LOS_PGEN5_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_LOS_PGEN6_CSR0_REGISTER_CLTX_PATTGEN,
    QUAD_SLV01_LOS_PGEN7_CSR0_REGISTER_CLTX_PATTGEN
};

uint32_t plp_millenio_get_ssprq_gen_reg_offset(uint16_t lane_id)
{
    if (lane_id < 8)
        return plp_millenio_ssprq_gen_reg_array[lane_id];

    return 0;
}

return_result_t plp_millenio_get_square_wave_pattern(square_wave_pattern_t patt_mode,
                                        uint32_t* ones_ptr, uint32_t* zeros_ptr)
{
    return_result_t ret_code = RR_SUCCESS;

    switch(patt_mode)
    {
        case ONE_2_CONSECUTIVE:
            *ones_ptr  = 0xCCCC;
            *zeros_ptr = 0xCCCC;
            break;

        case ONE_4_CONSECUTIVE:
            *ones_ptr  = 0xF0F0;
            *zeros_ptr = 0xF0F0;
            break;

        case ONE_8_CONSECUTIVE:
            *ones_ptr  = 0xFF00;
            *zeros_ptr = 0xFF00;
            break;

        case ONE_16_CONSECUTIVE:
            *ones_ptr  = 0xFFFF;
            *zeros_ptr = 0x0000;
            break;

        default:
            *ones_ptr  = 0x0;
            *zeros_ptr = 0x0;
            ret_code = RR_ERROR_WRONG_INPUT_VALUE;
            break;
    }

    return ret_code;
}
 
/**
 * @brief  return_result_t plp_millenio_chal_line_tx_ssprq_gen_enable (phy_info_t* phy_info_ptr, onoff_t onoff, uint8_t nogray, uint8_t noswap)
 *
 * @details  Enable/Disable Line Side TX SSPRQ Pattern Generator Block
 *
 * @param[in]  phy_info_ptr  : phy_info containing port and device base address 
 * @param[in]  onoff         : ON:  SSPRQ Pattern Generator On
 *                           : OFF: SSPRQ Pattern Generator Off
 * @param[in] nogray         : 1 => Do not gray code  SSPRQ generator output, 0 => Do Gray Code
 * @param[in] noswap         : 1 => Do not 2-bit swap SSPRQ generator output, 0 => Do Bit Swap
 *                           :    Set these two to 1 if you are doing swap/gray in the LW TX
 * @return void
 */
return_result_t plp_millenio_chal_line_tx_ssprq_gen_enable (phy_info_t* phy_info_ptr, onoff_t onoff, uint8_t nogray, uint8_t noswap)
{
    if (onoff == ON) {
 
        /* Configure CW TX SSPRQ Gen */
        hsip_wr_reg_(phy_info_ptr, CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER, 0x0); /* Start out by putting this into reset state = all 0s */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER, MD_TX_SSRPQ_GEN_SW_RSTB, 0x1); /* Un-Reset CW TX SSPRQ Gen */
 
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_PGEN_CL94_CSR0,             PGEN_CL94_DATAPATH_SELECT,    0x0); /* Take CP94 PGEN Out Of TX Datapath */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER, TX_SSPRQ_GEN_DATAPATH_SELECT, 0x1); /* Put SSPRQ Gen Into TX Datapath */
 
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER, TX_SSPRQ_GEN_NOGRAY, 0x1 & nogray); /* Enable/Disable Gray Coding Inside SSPRQ Gen */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER, TX_SSPRQ_GEN_NOSWAP, 0x1 & noswap); /* Enable/Disable 2-bit Swap Inside SSPRQ Gen */
 
         /* Enable SSPRQ Generator */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER, TX_SSPRQ_GEN_CLK_ENA, 0x1); /* Enable SSPRQ Generator Clock */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER, TX_SSPRQ_GEN_SW_RSTN, 0x1); /* Un S/W Reset SSPRQ Generator */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER, TX_SSPRQ_GEN_ENABLE,  0x1); /* Enable SSPRQ Generator */
 
        /* Make SSPRQ Gen Scrambler Din (put SSPRQ Gen in TX data path) */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER, MISC_SCRAM_DIN_SEL_OVAL, 0x8); /* 8 => SSPRQ Gen */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER, MISC_SCRAM_DIN_SEL_OVRD, 0x1); /* Override Scrambler Din */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER, MISC_SCRAM_BYPASS,       0x1); /* Put Scrambler Into Bypass Mode */
 
    } else {  /* OFF */
 
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER, MISC_SCRAM_DIN_SEL_OVRD, 0x0); /* Don't Override Scrambler Din */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER, MD_TX_SSRPQ_GEN_SW_RSTB, 0x0); /* Put CW TX SSPRQ Gen in reset */
        hsip_wr_reg_(  phy_info_ptr, CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER, 0x0); /* Put this into reset state = all 0s */
 
    }

    return (RR_SUCCESS);
}
 
/**
 * @brief  return_result_t plp_millenio_chal_line_tx_cl94_pgen_enable (phy_info_t* phy_info_ptr, onoff_t onoff, uint8_t tfrm_disab, uint8_t pinv_disab)
 *
 * @details  Enable/Disable Line Side TX QPRBS13 (CL94) Pattern Generator Block
 *
 * @param[in]  phy_info_ptr  : phy_info containing port and device base address 
 * @param[in]  onoff         : ON:  CL94 QPRBS13 Pattern Generator On
 *                           : OFF: CL94 QPRBS13 Pattern Generator Off
 * @param[in] tfrm_disab     : 0: Generate 31096 bit long training frame, 1=> Don't
 * @param[in] pinv_disab     : 0: Invert PRBS data every 8191 bits, 1=> Don't
 *                           :    Both of these should normally be set to 0
 * @param  port              : 8-bit parameter for general purpose
 * @return void
 */
return_result_t plp_millenio_chal_line_tx_cl94_pgen_enable (phy_info_t* phy_info_ptr, onoff_t onoff, uint8_t tfrm_disab, uint8_t pinv_disab)
{
    if (onoff == ON) {
 
        /* Configure CW TX QPRBS13 Gen */
        hsip_wr_reg_(  phy_info_ptr, CORE_WRAPPER_TX_PGEN_CL94_CSR0, 0x0); /* Start out by putting this into reset state = all 0s */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER, MD_TX_PGEN_CL94_SW_RSTB, 0x1); /* Un-Reset CW TX QPRBS13 Gen */
 
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER, TX_SSPRQ_GEN_DATAPATH_SELECT, 0x0); /* Take SSPRQ PGEN Out Of TX Datapath  */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_PGEN_CL94_CSR0,             PGEN_CL94_DATAPATH_SELECT,    0x1); /* Put CL94 Gen Into TX Datapath */
 
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_PGEN_CL94_CSR0, PGEN_CL94_TFRM_DISAB, 0x1 & tfrm_disab); /* Enable/Disable Training Frame */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_PGEN_CL94_CSR0, PGEN_CL94_PINV_DISAB, 0x1 & pinv_disab); /* Enable/Disable Inversion */
 
         /* Enable CL94 Generator */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_PGEN_CL94_CSR0, PGEN_CL94_CLK_DISAB, 0x0); /* Enable QPRBS13 Generator Clock */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_PGEN_CL94_CSR0, PGEN_CL94_SW_RSTN, 0x1); /* Un S/W Reset QPRBS13 Generator */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_PGEN_CL94_CSR0, PGEN_CL94_ENABLE,  0x1); /* Enable QPRBS13 Generator */
 
        /* Make CL94 Gen Scrambler Din (put QPRBS13 Gen in TX data path) */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER, MISC_SCRAM_DIN_SEL_OVAL, 0x4); /* 4 => CL94 PGEN */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER, MISC_SCRAM_DIN_SEL_OVRD, 0x1); /* Override Scrambler Din */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER, MISC_SCRAM_BYPASS,       0x1); /* Put Scrambler Into Bypass Mode */
 
    } else {  /* OFF */
 
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER, MISC_SCRAM_DIN_SEL_OVRD, 0x0); /* Don't Override Scrambler Din */
        hsip_wr_field_(phy_info_ptr, CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER, MD_TX_PGEN_CL94_SW_RSTB, 0x0); /* Put CW TX QPRBS13 Gen in reset */
        hsip_wr_reg_(  phy_info_ptr, CORE_WRAPPER_TX_PGEN_CL94_CSR0, 0x0); /* Put this into reset state = all 0s */
 
    }

    return (RR_SUCCESS);
}

/**
 * @brief      plp_millenio_chal_line_square_wave_gen_enable (phy_info_t* phy_info_ptr, onoff_t onoff, square_wave_pattern_t patt_mode)
 * @details    Generates square wave for the given pattern on line side
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr[in]  : phy info containing base_addr and phy_id
 * @param      onoff[in]         : enable/disable
 * @param      patt_mode[in]     : square wave pattern mode
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_chal_line_square_wave_gen_enable (phy_info_t*           phy_info_ptr,
                                                  onoff_t               onoff,
                                                  square_wave_pattern_t patt_mode)
{
    uint32_t        ones, zeros;
    return_result_t ret_code = RR_SUCCESS;

    if (onoff == ON) {
        /* get ones and zeros bit configuration for given pattern mode */
        ret_code = plp_millenio_get_square_wave_pattern(patt_mode, &ones, &zeros);

        if (ret_code == RR_SUCCESS)
        {
            /* 1. Turn off Tx grey coder */
            hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0, PAM4_GRAY_ENC_EN, 0x0);
            hsip_wr_field_(phy_info_ptr, TX_TX_CLOCK_CONTROL, TXG_PM_CLK_EN, 0x1);
            hsip_wr_field_(phy_info_ptr, TX_TX_RESET_CONTROL, TXG_PI_GLPBK_RST, 0x0);

            /* 2. Program the pattern generation sequence */
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_8,  ones);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_9,  zeros);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_10, ones);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_11, zeros);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_12, ones);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_13, zeros);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_14, ones);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_15, zeros);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_16, ones);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_17, zeros);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_18, ones);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_19, zeros);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_20, ones);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_21, zeros);
            hsip_wr_reg_(phy_info_ptr, TX_BH_CTRL_22, ones);

            /* 3. Enable pattern gen */
            hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PATT_GEN_CONFIG, PATT_GEN_START_POS, 0x7);
            hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PATT_GEN_CONFIG, PATT_GEN_EN, 0x1);
        }
    }
    else {
        /* disable pattern gen */
        hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PATT_GEN_CONFIG, PATT_GEN_EN, 0x0);
    }

    return (ret_code);
}

/* ======================================================================= *
 * ======================================================================= *
 *                            CLIENT SIDE                                  *
 * ======================================================================= *
 * ======================================================================= */

/**
 * @brief  void plp_millenio_chal_client_tx_ssprq_gen_enable (ubaddr_t bbaddr, unit8_t chsel, onoff_t onoff,
 *                          unit8_t halfspeed, uint8_t nogray, uint8_t noswap, uint8_t port)
 *
 * @details  Enable/Disable Client Side TX SSPRQ Pattern Generator Block
 *
 * @param[in]  bbaddr        : device base address
 * @param[in]  chsel         : channel select (0-7)
 * @param[in]  onoff         : ON:  SSPRQ Pattern Generator On
 *                           : OFF: SSPRQ Pattern Generator Off
 * @param[in] halfspeed      : 0=> Normal/Full Speed (PAM4) Mode, 1=> Half-Speed (NRZ) Mode, 
 * @param[in] nogray         : 1 => Do not gray code  SSPRQ generator output, 0 => Do Gray Code
 * @param[in] noswap         : 1 => Do not 2-bit swap SSPRQ generator output, 0 => Do Bit Swap
 *                           :    Set these two to 1 if you are doing swap/gray in the LW TX
 * @param  port              : 8-bit parameter for general purpose
 * @return void
 */
return_result_t plp_millenio_chal_client_tx_ssprq_gen_enable (phy_info_t* phy_info_ptr, uint8_t lane_id,
                          onoff_t onoff, uint8_t halfspeed, uint8_t nogray, uint8_t noswap)
{
    uint16_t wr_mask = 0;
    uint16_t wr_data = 0;

    /* Note: Mask and shift values are same for all lane registers
     *       So, using lane-0 register definitions.
     */
    if (onoff == ON) {
        /* Configure CL TX Pattern Generator (SSPRQ Gen Wrapper) */
        wr_mask = QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_HSPEED_MASK |
                  QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_MODE_MASK   |
                  QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_DPSEL_MASK;

        /* set half-speed, mode, dpsel values */
        wr_data  = (0x1 & halfspeed) << QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_HSPEED_SHIFT;
        wr_data |= 0x1 << QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_MODE_SHIFT;
        wr_data |= 0x1 << QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_DPSEL_SHIFT;
        hsip_wr_fields(phy_info_ptr, plp_millenio_los_pgen_reg_array[lane_id], wr_mask, wr_data);

        /* Configure CL TX SSPRQ Generator */
        /* Start out by putting SSPRQ generator into reset state = all 0s */
        hsip_wr_reg_(phy_info_ptr, plp_millenio_ssprq_gen_reg_array[lane_id], 0x0);
        /* Set no-gray, no-swap values */
        wr_mask = QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_NOGRAY_MASK |
                  QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_NOSWAP_MASK;
        wr_data  = (0x1 & nogray) << QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_NOGRAY_SHIFT;
        wr_data |= (0x1 & noswap) << QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_NOSWAP_SHIFT;
        hsip_wr_fields(phy_info_ptr, plp_millenio_ssprq_gen_reg_array[lane_id], wr_mask, wr_data);

        /* Enable SSPRQ Generator */
        wr_mask  = QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_CLK_ENA_MASK |
                   QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_SW_RSTN_MASK |
                   QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_ENABLE_MASK;
        wr_data  = 0x1 << QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_CLK_ENA_SHIFT;
        wr_data |= 0x1 << QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_SW_RSTN_SHIFT;
        wr_data |= 0x1 << QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_ENABLE_SHIFT;
        hsip_wr_fields(phy_info_ptr, plp_millenio_ssprq_gen_reg_array[lane_id], wr_mask, wr_data);
    }
    else {
        wr_mask = QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_DPSEL_MASK;
        /* coverity[bit_and_with_zero] */
        hsip_wr_fields(phy_info_ptr, plp_millenio_los_pgen_reg_array[lane_id], wr_mask, 0); /* 0=> Take CL TX Patt Gen Out Of Datapath */
        hsip_wr_reg_(phy_info_ptr, plp_millenio_ssprq_gen_reg_array[lane_id], 0x0);  /* Put SSPRQ generator into reset state = all 0s */
    }

    return (RR_SUCCESS);
}

/**
 * @brief      plp_millenio_chal_client_square_wave_gen_enable (phy_info_t* phy_info_ptr, onoff_t onoff, square_wave_pattern_t patt_mode)
 * @details    Generates square wave pattern for given mode on line side
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr[in]  : phy info containing base_addr and phy_id
 * @param      onoff[in]         : enable/disable
 * @param      patt_mode[in]     : square wave pattern mode
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_chal_client_square_wave_gen_enable (phy_info_t*           phy_info_ptr,
                                                    onoff_t               onoff,
                                                    square_wave_pattern_t patt_mode)
{
    uint32_t        ones, zeros;
    return_result_t ret_code = RR_SUCCESS;

    if (onoff == ON) {
        /* get ones and zeros bit configuration for given pattern mode */
        ret_code = plp_millenio_get_square_wave_pattern(patt_mode, &ones, &zeros);

        if (ret_code == RR_SUCCESS)
        {
            /* 1. Turn off Tx grey coder */
            hsip_wr_field_(phy_info_ptr, TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0, PAM4_GRAY_ENC_EN, 0x0);

            /* 2. Program the pattern generation sequence */
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_0,  ones);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_1,  zeros);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_2,  ones);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_3,  zeros);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_4,  ones);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_5,  zeros);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_6,  ones);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_7,  zeros);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_8,  ones);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_9,  zeros);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_10, ones);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_11, zeros);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_12, ones);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_13, zeros);
            hsip_wr_reg_(phy_info_ptr, PATT_GEN_COM_PATT_GEN_SEQ_14, ones);

            /* 3. Enable pattern gen */
            hsip_wr_field_(phy_info_ptr, TLB_TX_MILLENIO_PATT_GEN_CONFIG, PATT_GEN_START_POS, 0x7);
            hsip_wr_field_(phy_info_ptr, TLB_TX_MILLENIO_PATT_GEN_CONFIG, PATT_GEN_EN, 0x1);
        }
    }
    else {
        /* disable pattern gen */
        hsip_wr_field_(phy_info_ptr, TLB_TX_MILLENIO_PATT_GEN_CONFIG, PATT_GEN_EN, 0x0);
    }

    return (ret_code);
}
