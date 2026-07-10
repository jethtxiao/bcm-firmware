/**
 *
 * @file    chal_wrapper.c
 * @author  Firmware Team
 * @date    2/01/2017
 * @version 0.1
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

/** @file chal_wrapper.c
 *  cAPI implementation
 */

#include "millenio2_pp_regs_public.h"
#include "regs_common.h"
#include "utils/logger.h"
#include "utils/hr_time.h"
#include "capi_common.h"
#include "capi.h"
#include "chal_wrapper.h"
#include "chal_lw_afe.h"
#include "capi_cmd_intf.h"
#include "capi_lw.h"
#include "capi_log.h"
#ifndef GTEST
#ifdef __linux
#include "../millenio_reg_access.h"
#endif
#endif

const ubaddr_t plp_millenio_lw_bbaddr[4] = { TOP_PAM_AMBA_CH0, TOP_PAM_AMBA_CH1, TOP_PAM_AMBA_CH2, TOP_PAM_AMBA_CH3 };
extern uint8_t plp_millenio_gray_2_binary[32];
extern void plp_millenio_capi_util_get_lw_phy_info(capi_phy_info_t* capi_phy_info_ptr,
                               phy_info_t*      phy_info_ptr,
                               uint8_t          lane_index);
extern return_result_t plp_millenio_lw_get_port_entry(capi_phy_info_t *capi_phy_info_ptr, uint8_t lane_mask, capi_port_entry_t* capi_get_port_entry);
/**
 * @brief  plp_millenio_get_bbaddr_top_pam(uint8_t lane_id)
 *
 * Get TOP PAM base address
 * @param[in] lane_id     LW lane ID
 * @return base address
 */
ubaddr_t plp_millenio_get_bbaddr_top_pam(uint8_t lane_id)
{
    ubaddr_t bbaddr = 0x00;
    uint8_t  blk_lane_id = GET_LOCAL_LANE_ID(lane_id);

    switch (blk_lane_id) {
    case 0:
        bbaddr = TOP_PAM_AMBA_CH0;
        break;
    case 1:
        bbaddr = TOP_PAM_AMBA_CH1;
        break;
    case 2:
        bbaddr = TOP_PAM_AMBA_CH2;
        break;
    case 3:
        bbaddr = TOP_PAM_AMBA_CH3;
        break;
    }
    return bbaddr;
}

/**
 * @brief  plp_millenio_get_bbaddr_coretop_wrapper(uint32_t dcw_id)
 *
 * Get CORETOP wrapper base address
 * @param[in] lane_id     DCW lane ID
 * @return base address
 */
ubaddr_t plp_millenio_get_bbaddr_coretop_wrapper(uint32_t dcw_id)
{
    ubaddr_t bbaddr = 0;


    return bbaddr;
}

/**
 * @brief  plp_millenio_capi_lw_get_lane_id( uint32_t bbaddr)
 *
 * Get LW lane ID based on base address
 * @param[in] bbaddr     LW based address
 * @return base address
 */
uint8_t plp_millenio_capi_lw_get_lane_id(uint32_t bbaddr)
{
    uint8_t idx;
    for (idx = 0; idx < 4; idx++)
        if (plp_millenio_lw_bbaddr[idx] == bbaddr)
            return idx;
    return 0;
}

/**
 * @brief   plp_millenio_get_bbaddr_dw_chan(uint8_t lane_id)
 *
 *  Get dual wrapper base address
 * @param[in] lane_id     DW lane ID
 * @return base address
 */
ubaddr_t plp_millenio_get_bbaddr_dw_chan(uint8_t lane_id)
{
    ubaddr_t bbaddr = 0x0;

    return bbaddr;
}

/**
 * @brief  plp_millenio_signext_p(uint16_t val, uint8_t msb, uint8_t lsb)
 *
 * get external signed processing
 * @param[in] val     unsigned value
 * @param[in] msb     msb bit location
 * @param[in] lsb     lsb bit location
 * @return base address
 */
int16_t plp_millenio_signext_p(uint16_t val, uint8_t msb, uint8_t lsb)
{
    if (msb == 15)
        return (((int16_t)(val)) >> (lsb));
    if (msb == 7)
        return (((int8_t)(val)) >> (lsb));
    else
        return ((val - ((val & (1 << msb)) << 1)) >> (lsb));
}

#ifndef FPGA_PLATFORM
int16_t plp_millenio_signext(uint16_t val, uint16_t msb_mask)
{
    return (val - ((val & msb_mask) << 1));
}
#endif
/**
 * @brief  plp_millenio_capi_lw_pgen_conf (phy_info_t* phy_info_ptr, uint8_t pgen_prbs, uint8_t pgen_inv)
 *
 * Enable LW PGEN.
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param[in] pgen_prbs     PGEN PRBS select (PRBS7=0, PRBS9=1, PRBS11=2, PRBS15=3, PRBS23=4, PRBS31=5, PRBS58=6, PRBS49=7) 
 * @param[in] pgen_inv      PGEN PRBS invert (0: no inverted; 1: inverted)
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_pgen_conf(phy_info_t* phy_info_ptr, uint8_t pgen_prbs, uint8_t pgen_inv)
{
    if (pgen_prbs >= CAPI_LW_PRBS_GEN_POLY_COUNT)
        return RR_ERROR;

    /* Init first */
    hsip_wr_reg_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, 0x000A); /* prbs_gen_mode_sel=5=>PRBS31, prbs_gen_en=0=>Disable */

    if (pgen_prbs < CAPI_LW_PRBS_GEN_POLY_13) {
        hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_MODE_SEL_MSB, 0); /* Select PRBS */
        hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_MODE_SEL, pgen_prbs); /* Select PRBS */
    } else if (pgen_prbs == CAPI_LW_PRBS_GEN_POLY_13) {
        hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_MODE_SEL_MSB, 1); /* Select PRBS */
        hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_MODE_SEL, 2); /* Select PRBS */
    }else if (pgen_prbs == CAPI_LW_PRBS_GEN_POLY_10) {
        hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_MODE_SEL_MSB, 1); /* Select PRBS */
        hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_MODE_SEL, 0); /* Select PRBS */
    }else if (pgen_prbs == CAPI_LW_PRBS_GEN_POLY_20) {
        hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_MODE_SEL_MSB, 1); /* Select PRBS */
        hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_MODE_SEL, 1); /* Select PRBS */
    }

    if (pgen_inv == 0)
        hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_INV, 0x0); /* Don't Invert PGEN Output */
    else
        hsip_wr_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_INV, 0x1); /* Invert PGEN Output */

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_capi_lw_pam4_pmon_cfg (phy_info_t* phy_info_ptr, uint8_t polysel, uint8_t pmon_inv)
 * @detail Enable PMON and start checking PRBS.
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param[in] polysel: polymonial set (note that FEC PMONs only support polysel = 0 & 1)
 *              0:  PRBS58   1: PRBS31
 *              2:  PRBS7    3: PRBS9
 *              4:  PRBS10   5: PRBS11
 *              6:  PRBS13   7: PRBS15
 *              8:  PRBS20   9: PRBS23
 *              10: PRBS49   11-15: RSVD
 * @param[in] pmon_inv: pmon data inverted
 * @param[in] is_1g: is 1G mode or not
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_pam4_pmon_cfg(phy_info_t* phy_info_ptr, uint8_t polysel, uint8_t pmon_inv, uint8_t is_1g)
{

    /*  Configure PMON */

    hsip_wr_reg_(phy_info_ptr, PMON_CSR0, 0x0001); /*  enable=0, sw_rstn=0, clk_dis=1 */
    hsip_wr_reg_(phy_info_ptr, PMON_CSR1, 0x0200); /*  enable=0, sw_rstn=0, clk_dis=1 */
    hsip_wr_reg_(phy_info_ptr, PMON_CSR2, 0x1310); /*  enable=0, sw_rstn=0, clk_dis=1 */
    hsip_wr_reg_(phy_info_ptr, PMON_CSR3, 0x0000); /*  enable=0, sw_rstn=0, clk_dis=1 */

    /*chal_pam4_pmon_chk_init(bbaddr, port); */

    hsip_wr_reg_(phy_info_ptr, PMON_CHK_CSR0, 0x0000); /*  enable=0, sw_rstn=0, clk_dis=1 */
    hsip_wr_reg_(phy_info_ptr, PMON_CHK_CSR1, 0x0000); /*  enable=0, sw_rstn=0, clk_dis=1 */
    hsip_wr_reg_(phy_info_ptr, PMON_CHK_CSR2, 0x042c); /*  enable=0, sw_rstn=0, clk_dis=1 */

    /*chal_pam4_pmon_cfg_wr (bbaddr, port);*/ /* update config & status */
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_CFG_WSTB, 0x1);
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_CFG_WSTB, 0x0);
    /*chal_pam4_pmon_stat_updt (bbaddr, port); */ /* update status */
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_STAT_UPDT, 0x1);
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_STAT_UPDT, 0x0);

    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_CLK_DIS, 0x0); /* Turn on Clock */
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_SW_RSTN, 0x1); /* Un-reset */
    hsip_wr_field_(phy_info_ptr, PMON_CSR1, MD_PMON_POLY_SEL, (0xf & polysel)); /* Set poly */
    hsip_wr_field_(phy_info_ptr, PMON_CSR1, MD_PMON_DIN_INV, pmon_inv); /* Un-reset */
    hsip_wr_field_(phy_info_ptr, PMON_CSR1, MD_PMON_OS_MODE, is_1g); /* Un-reset */
    /*chal_pam4_pmon_cfg_wr(bbaddr, port); */ /* write config */
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_CFG_WSTB, 0x1);
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_CFG_WSTB, 0x0);
    /*chal_pam4_pmon_stat_updt (bbaddr, port); */ /* update status */
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_STAT_UPDT, 0x1);
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_STAT_UPDT, 0x0);

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_capi_lw_pam4_pgen_get_cfg (phy_info_t* phy_info_ptr, void *pgen_cfg_ptr)
 * @detail get lw pgen configuration
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param[out] pmon_cfg_ptr: get pgen configuration
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_pam4_pgen_get_cfg(phy_info_t* phy_info_ptr, void* pgen_cfg_ptr)
{
    capi_prbs_cfg_t* pgen_cfg = (capi_prbs_cfg_t*)pgen_cfg_ptr;
    uint16_t reg_gen_mode_msb, reg_gen_mode_sel;

    ERR_HSIP(reg_gen_mode_msb = hsip_rd_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_MODE_SEL_MSB));
    if (reg_gen_mode_msb) /*prbs10, 20, 13 */
    {
        ERR_HSIP(reg_gen_mode_sel = hsip_rd_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_MODE_SEL));
        switch (reg_gen_mode_sel) {
        case 0:
            pgen_cfg->poly.lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_10;
            break;
        case 1:
            pgen_cfg->poly.lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_20;
            break;
        case 2:
        default:
            pgen_cfg->poly.lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_13;
            break;
        }
    } else {
        ERR_HSIP(pgen_cfg->poly.lw_pgen_poly = (capi_lw_prbs_gen_poly_t)hsip_rd_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_MODE_SEL));
    }
    ERR_HSIP(pgen_cfg->tx_invert = hsip_rd_field_(phy_info_ptr, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_INV));

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_capi_lw_pam4_pmon_get_cfg (phy_info_t* phy_info_ptr, void *pmon_cfg_ptr)
 * @detail get lw pmon configuration
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param[out] pmon_cfg_ptr: get pmon configuration
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_pam4_pmon_get_cfg(phy_info_t* phy_info_ptr, void* pmon_cfg_ptr)
{
    capi_prbs_cfg_t* pmon_cfg = (capi_prbs_cfg_t*)pmon_cfg_ptr;

    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_STAT_UPDT, 0x1);
    hsip_wr_field_(phy_info_ptr, PMON_CSR0, MD_PMON_STAT_UPDT, 0x0);

    ERR_HSIP(pmon_cfg->poly.lw_pmon_poly = (capi_lw_prbs_mon_poly_t)hsip_rd_field_(phy_info_ptr, PMON_CSR1, MD_PMON_POLY_SEL)); /* get poly */
    ERR_HSIP(pmon_cfg->rx_invert = hsip_rd_field_(phy_info_ptr, PMON_CSR1, MD_PMON_DIN_INV));

    return RR_SUCCESS;
}

/**
 * @brief plp_millenio_chal_lw_rx_pwr_disable_wrapper(phy_info_t* phy_info_ptr,  uint8_t onoff)
 * @details     Reset RX datapath
 * @public
 * @private
 *
 *
 * 
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param[in]  onoff  1 - on, 0 - off 
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */

return_result_t plp_millenio_chal_lw_rx_pwr_disable_wrapper(phy_info_t* phy_info_ptr,  uint8_t onoff)
{

    hsip_wr_field_(phy_info_ptr, ANA_RX_ANA_RX_CTRL_MISC_0, RX_ADCDIV_RSTB, !onoff);

    return RR_SUCCESS;
}

/**
 * @brief return_result_t plp_millenio_chal_lw_tx_pwr_disable_wrapper(phy_info_t* phy_info_ptr, uint8_t onoff)
 *
 * @details  Disable the Line Wrapper TX. with power operation
 * @public   
 * @private
 * 
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param [in] onoff  1 - on,  0 - off
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_chal_lw_tx_pwr_disable_wrapper(phy_info_t* phy_info_ptr, uint8_t onoff)
{

    hsip_wr_field_(phy_info_ptr, TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL, AFE_TX_PWRDN_FRC_VAL, onoff);
    hsip_wr_field_(phy_info_ptr, TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL, AFE_TX_PWRDN_FRC, onoff);

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_capi_lw_ndfe_lms_lut_rd (phy_info_t* phy_info_ptr, uint8_t raddr)
 *
 * Read NDFE LMS LUT 0 Value
 *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  raddr  0 => LMS LUT[0], 1=> LMS LUT[1]
 * @return DFE value
 */
int32_t plp_millenio_capi_lw_ndfe_lms_lut_rd(phy_info_t* phy_info_ptr, uint8_t raddr)
{
    uint16_t reg_rdata_lo, reg_rdata_hi;
    uint32_t reg_rdata;
    int32_t lut_val;

    hsip_wr_field_(phy_info_ptr, EQ_POST_NDFE_LUT_0, NDFE_LUT_WSTB, 0x0); /* Disable Writing (just to be safe) */
    hsip_wr_field_(phy_info_ptr, EQ_POST_NDFE_LUT_0, NDFE_LUT_ADDR, (raddr & 0x7)); /* Read Address 3'b00a = Read LMS LUT [a] */

    ERR_HSIP(reg_rdata_lo = (uint16_t)hsip_rd_reg_(phy_info_ptr, EQ_POST_NDFE_CSR_0));
    hsip_set_field_(phy_info_ptr, EQ_POST_NDFE_CSR_0, NDFE_STAT_UPDT, reg_rdata_lo, 0x1);
    hsip_update_reg_(phy_info_ptr, EQ_POST_NDFE_CSR_0, reg_rdata_lo);
    hsip_set_field_(phy_info_ptr, EQ_POST_NDFE_CSR_0, NDFE_STAT_UPDT, reg_rdata_lo, 0x0);
    hsip_update_reg_(phy_info_ptr, EQ_POST_NDFE_CSR_0, reg_rdata_lo);

    ERR_HSIP(reg_rdata_hi = (uint16_t)hsip_rd_reg_(phy_info_ptr, EQ_POST_NDFE_LUT_2)); /* LUT read data [18:2] */
    ERR_HSIP(reg_rdata_lo = (uint16_t)hsip_rd_field_(phy_info_ptr, EQ_POST_NDFE_LUT_0, NDFE_LUT_RDAT_LO)); /* LUT read data [1:0] */
    reg_rdata = (reg_rdata_hi << 2) | (reg_rdata_lo & 0x0003);
    lut_val = plp_millenio_capi_ml_signext(reg_rdata, msbmask(17));
    return lut_val;
}

/**
 * @brief  plp_millenio_capi_lw_set_rx_polarity(phy_info_t* phy_info_ptr, uint8_t pol_flip)
 *
 * Set LW rx polarity
 *
 * @param[in]  phy_info_ptr  phy info having base_addr & port
 * @param[in]  pol_flip polarity value
 * @return  return_result_t
 */
return_result_t plp_millenio_capi_lw_set_rx_polarity(phy_info_t* phy_info_ptr, uint8_t pol_flip)
{

    hsip_wr_field_(phy_info_ptr, RX_ADC_POSTPROCESS_19, ADCPP_POL_INV, pol_flip);
    hsip_wr_field_(phy_info_ptr, RX_ADC_POSTPROCESS_7, ADCPP_ZEROMID_ADJ, pol_flip);

    return (RR_SUCCESS);
}

/**
 * @brief  plp_millenio_capi_lw_get_rx_polarity (phy_info_t* phy_info_ptr)
 *
 * Get LW rx polarity
 *
 * @param[in]  phy_info_ptr  phy info having base_addr & port
 * @return polarity
 */
uint8_t plp_millenio_capi_lw_get_rx_polarity(phy_info_t* phy_info_ptr)
{
    uint8_t rx_pol;
    ERR_HSIP_NO_CHK(rx_pol = hsip_rd_field_(phy_info_ptr, RX_ADC_POSTPROCESS_19, ADCPP_POL_INV));
    return rx_pol;
}

/**
 * @brief  plp_millenio_capi_lw_rd_integ_ppm(phy_info_t* phy_info_ptr)
 *
 * Get Integ PPM
 *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @return int32 integ PPM value
 */
int32_t plp_millenio_capi_lw_rd_integ_ppm(phy_info_t* phy_info_ptr)
{

    int32_t rd_val; /* For PAM4 optical definitions */

    hsip_wr_field_(phy_info_ptr, CDR_MD_CDR_PMD_CONTROL1_REG, DEBUG_LATCH, 0x1);
    hsip_wr_field_(phy_info_ptr, CDR_MD_CDR_PMD_CONTROL1_REG, DEBUG_LATCH, 0x0);

    ERR_HSIP(rd_val = (int32_t)hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT1_REG, DBG_INTEG_VAL_31_16));
    rd_val = rd_val << 16;
    ERR_HSIP(rd_val |= (hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT2_REG, DBG_INTEG_VAL_15_0) & 0xFFFF));

    return rd_val;
}

/**
 * @brief  plp_millenio_capi_lw_rd_dc_offset (phy_info_t* phy_info_ptr, int8_t *rdptr)
 *
 * Get DC Offset value over channel 0~47
 *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  rdptr:pointer storing 48 channel dc_offset array
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_rd_dc_offset(phy_info_t* phy_info_ptr, int8_t* rdptr)
{
    uint8_t id;

    hsip_wr_field_(phy_info_ptr, RX_ADC_POSTPROCESS_9, DC_UPDATE_TOG, 1);
    hsip_wr_field_(phy_info_ptr, RX_ADC_POSTPROCESS_9, DC_UPDATE_TOG, 0);

    /*RX_ADC_POSTPROCESS_STAT_1 ~ RX_ADC_POSTPROCESS_STAT_16*/
    for (id = 0; id < 16; id++) {
        ERR_HSIP(*rdptr = (int8_t)hsip_rd_field_signed(phy_info_ptr, RX_ADC_POSTPROCESS_STAT_1 + id * 4, 14, 8));
        rdptr++;
        ERR_HSIP(*rdptr = (int8_t)hsip_rd_field_signed(phy_info_ptr, RX_ADC_POSTPROCESS_STAT_1 + id * 4, 6, 0));
        rdptr++;
    }

    /*RX_ADC_POSTPROCESS_STAT_33 ~ RX_ADC_POSTPROCESS_STAT_40*/
    for (id = 0; id < 8; id++) {
        ERR_HSIP(*rdptr = (int8_t)hsip_rd_field_signed(phy_info_ptr, RX_ADC_POSTPROCESS_STAT_33 + id * 4, 14, 8));
        rdptr++;
        ERR_HSIP(*rdptr = (int8_t)hsip_rd_field_signed(phy_info_ptr, RX_ADC_POSTPROCESS_STAT_33 + id * 4, 6, 0));
        rdptr++;
    }
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_capi_lw_get_snr(phy_info_t* phy_info_ptr, uint8_t mode, CAPI_DOUBLE* snr)
 * Calculate SNR value
 * Equation :  SNR = 10 log (signal_value) 10 log (MSE/2^28)
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  snr: store snr value
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_get_snr(phy_info_t* phy_info_ptr, uint8_t mode, CAPI_DOUBLE* snr)
{
    CAPI_DOUBLE mval;
    uint32_t mse_val;
    CAPI_DOUBLE tmp;
    return_result_t reture_slt=RR_SUCCESS;
    uint16_t ffe2_en=0;

    switch (mode) {
    case DMODE_NRZ:
        mval = 9;
        break;
    case DMODE_EPAM2:
        mval = 9;
        break;
    case DMODE_PAM4:
        mval = 5;
        ERR_HSIP(ffe2_en = hsip_rd_field_(phy_info_ptr, COMMON_LW_LANE_CONFIGD_REG, FFE2_CFG_VALID));
        if(ffe2_en)
            mval = 20;
        break;
    case DMODE_EPAM4:
        mval = 5;
        break;
    default:
        mval = 5;
        break;
    }

    hsip_wr_field_(phy_info_ptr, EQ_EQ_MSE_CTRL_0, MSE_STROBE, 0);
    hsip_wr_field_(phy_info_ptr, EQ_EQ_MSE_CTRL_0, MSE_STROBE, 1);
    hsip_wr_field_(phy_info_ptr, EQ_EQ_MSE_CTRL_1, MSE_LV, 0x7);

    ERR_HSIP(mse_val = (uint32_t)hsip_rd_reg_(phy_info_ptr, EQ_SLICE_SLICE_MSE_STAT_1));
    ERR_HSIP(mse_val = ((mse_val << 16) | hsip_rd_reg_(phy_info_ptr, EQ_SLICE_SLICE_MSE_STAT_0)));
    
    /*post processing to calculate SNR */
    tmp = ((CAPI_DOUBLE)mse_val) / (1 << 28);
    if (tmp == 0)
        tmp = 0.0000001;

    *snr = 10 * log10(mval) - 10 * log10(tmp);
    return reture_slt;
}

#ifndef FPGA_PLATFORM
/** Convert the register value to CAPI_FLOAT value
 */
CAPI_FLOAT plp_millenio_format_convert(uint32_t reg_val, uint8_t int_len, uint8_t fract_len)
{
    uint16_t sign;
    uint16_t v1_val, v2_val, int_val, test, frac_val = 0;
    CAPI_FLOAT fc_val;

    v1_val = reg_val & 0xFFFF;
    test = 1 << (int_len + fract_len);
    sign = v1_val & test;
    if (sign) {
        v2_val = (~v1_val) + 1;
        v2_val = v2_val & ((1 << (int_len + fract_len + 1)) - 1);
    } else
        v2_val = v1_val;

    int_val = (v2_val >> fract_len) & ((1 << (int_len + 1)) - 1);
    if (fract_len)
        frac_val = v2_val & ((1 << fract_len) - 1);

    fc_val = int_val + ((CAPI_FLOAT)frac_val) / (1 << fract_len);
    if (sign)
        fc_val = 0 - fc_val;

    return fc_val;
}
#endif
/** 
 * @brief  plp_millenio_capi_lw_read_tap_all(phy_info_t* phy_info_ptr, uint8_t rd_acc, CAPI_FLOAT* ffe_ptr)
 * Return all 24 FFE TAP coefficient value in one read
 * If rd_acc==0:
 *     COEFF to FFE
 *     Co-efficient = LMS_MFFE_RD_DATA_L (16bit) / 2^4;  (Sxx.4)
 * 
 * Else rd_acc==1 , 
 *     COEFF from LMS 
 *     Co-efficient = LMS_MFFE_RD_DATA_L (32bit) / 2^26;   (S5.26)
 * 
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  rd_acc 1: select rd lms coeff accumulator value; 0: rd lms values on ffe
 * @param[out] ffe_ptr:  piointer to 24*CAPI_FLOAT variants array which will be used to store the read-out FFE coefficients
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_read_tap_all(phy_info_t* phy_info_ptr, uint8_t rd_acc, CAPI_FLOAT* ffe_ptr)
{
    uint8_t idx;
    int32_t ffe[24];
    CAPI_FLOAT fmt;
    return_result_t reture_slt=RR_SUCCESS;

    /*handshake */
    hsip_wr_field_(phy_info_ptr, EQ_SLICE_SLICE_LMS_CTRL_0, LMS_RD_SELECT, 1);
    hsip_wr_field_(phy_info_ptr, EQ_SLICE_SLICE_LMS_CTRL_0, LMS_SNAPSHOT_SEL, rd_acc);

    hsip_wr_field_(phy_info_ptr, EQ_LMS_CTRL_2, LMS_STROBE, 0);
    hsip_wr_field_(phy_info_ptr, EQ_LMS_CTRL_2, LMS_STROBE, 1);

    /*continuously read the 24 tap coefficents */
    for (idx = 0; idx < 24; idx++) {
        hsip_wr_field_(phy_info_ptr, EQ_SLICE_SLICE_LMS_CTRL_0, LMS_ADDR, idx);

        ERR_HSIP(ffe[idx] = (int16_t)hsip_rd_field_(phy_info_ptr, EQ_SLICE_SLICE_LMS_STAT_8,
            LMS_MFFE_RD_DATA_H));
        ERR_HSIP(ffe[idx] = (ffe[idx] << 16) | (uint16_t)hsip_rd_field_(phy_info_ptr, EQ_SLICE_SLICE_LMS_STAT_0, LMS_MFFE_RD_DATA_L));
    }
    if (rd_acc == 0)
        fmt = 1 << 4;
    else
        fmt = 1 << 26;
    
    for (idx = 0; idx < 24; idx++)
        *(ffe_ptr + idx) = ffe[idx] / fmt;

    return (reture_slt);
}

/**
 * @brief  plp_millenio_capi_lw_get_tr_skew(phy_info_t* phy_info_ptr, uint8_t* data_ptr)
 * Read TR SKEW value 
  *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  data_ptr: 8 bit TR skew value
 * @return  0: RR_OK; 0xFF:
 */
return_result_t plp_millenio_capi_lw_get_tr_skew(phy_info_t* phy_info_ptr, uint8_t* data_ptr)
{

    return_result_t reture_slt=RR_SUCCESS;
    /*handshake */
    hsip_wr_field_(phy_info_ptr, CDR_MD_CDR_PMD_SKEW_CONTROL14_REG, PH_ADJ_UPDAT_STAT, 1);
    hsip_wr_field_(phy_info_ptr, CDR_MD_CDR_PMD_SKEW_CONTROL14_REG, PH_ADJ_UPDAT_STAT, 0);
    ERR_HSIP(*(data_ptr + 0) = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_SKEW_STAT4_REG, PH_ADJ_CH0_A0));
    ERR_HSIP(*(data_ptr + 1) = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_SKEW_STAT4_REG, PH_ADJ_CH1_A0));
    ERR_HSIP(*(data_ptr + 2) = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_SKEW_STAT3_REG, PH_ADJ_CH0_A1));
    ERR_HSIP(*(data_ptr + 3) = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_SKEW_STAT3_REG, PH_ADJ_CH1_A1));
    ERR_HSIP(*(data_ptr + 4) = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_SKEW_STAT2_REG, PH_ADJ_CH0_A2));
    ERR_HSIP(*(data_ptr + 5) = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_SKEW_STAT2_REG, PH_ADJ_CH1_A2));
    ERR_HSIP(*(data_ptr + 6) = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_SKEW_STAT1_REG, PH_ADJ_CH0_A3));
    ERR_HSIP(*(data_ptr + 7) = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_SKEW_STAT1_REG, PH_ADJ_CH1_A3));

    return (reture_slt);
}

/**
* @brief int plp_millenio_capi_get_ones (unit32t i)
*
* Calculate the number of 1 in an integer number using the SWAR algorithm.
*
* @param  an integer number.
* @return integer value that shows the number of ones
*/
int plp_millenio_capi_get_ones(uint32_t i)
{
    i = i - ((i >> 1) & 0x55555555);
    i = (i & 0x33333333) + ((i >> 2) & 0x33333333);
    return (((i + (i >> 4)) & 0x0F0F0F0F) * 0x01010101) >> 24;
}
/*
 * Get TR phase value
 * @param phy device info 
 * @return int61_t TR phase
 */

int plp_millenio_capi_get_phase(uint8_t quadrant, uint32_t msb, uint32_t lsb)
{

    uint16_t tot_1;

    tot_1 = plp_millenio_capi_get_ones(msb) + plp_millenio_capi_get_ones(lsb);

    if (quadrant == 3) {
        return 64 - tot_1;
    } else if (quadrant == 1) {
        return 64 + tot_1;
    } else if (quadrant == 0) {
        return 192 - tot_1;
    } else {
        return 192 + tot_1;
    }
}

/**
 * @brief  plp_millenio_capi_lw_get_tr_phase(phy_info_t* phy_info_ptr, int16_t* tr_phase)
 * Read TR SKEW value 
  *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  tr_phase: 16 bit TR phase value
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_get_tr_phase(phy_info_t* phy_info_ptr, int16_t* tr_phase)
{
    uint8_t quadrant;
    uint32_t pi_msb, pi_lsb;
    uint16_t rd_val;
    return_result_t reture_slt=RR_SUCCESS;

    /*handshake */
    hsip_wr_field_(phy_info_ptr, CDR_MD_CDR_PMD_PI_CONTROL1_REG, PI_LATCH_STAT, 0x1);
    hsip_wr_field_(phy_info_ptr, CDR_MD_CDR_PMD_PI_CONTROL1_REG, PI_LATCH_STAT, 0x0);

    ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_PI_STAT2_REG, PI_VAL_STAT_63_48));
    ERR_HSIP(pi_msb = (rd_val << 16) | hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_PI_STAT3_REG, PI_VAL_STAT_47_32));

    ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_PI_STAT4_REG, PI_VAL_STAT_31_16));
    ERR_HSIP(pi_lsb = (rd_val << 16) | hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_PI_STAT5_REG, PI_VAL_STAT_15_0));

    ERR_HSIP(quadrant = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_PI_STAT1_REG, PI_VAL_STAT_65_64));

    *tr_phase = plp_millenio_capi_get_phase(quadrant, pi_msb, pi_lsb);
    return (reture_slt);
}

/**
 * @brief  plp_millenio_capi_lw_get_linkup_time(phy_info_t* phy_info_ptr, uint32_t* linktup_time)
 * Read LW linkup time. If still is not in linkup, then linkup_time=0; unit is ms
  *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  linkup_time: 16 bit ms times
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_get_linkup_time(phy_info_t* phy_info_ptr, uint32_t* linktup_time)
{

    ERR_HSIP(*linktup_time = (uint16_t)hsip_rd_reg_(phy_info_ptr, COMMON_LW_LANE_CONFIGB_REG));

    if(*linktup_time)
        *linktup_time &= 0x7FFF;

    return (RR_SUCCESS);
}

/**
 * @brief  plp_millenio_capi_lw_get_slice_historgram(ubaddr_t bbaddr, CAPI_FLOAT *slice_histogram, uint8_t port)
 * Read histogram value: Slice Historgram S3.5
  *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  slice_histogram: CAPI_FLOAT value
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_get_slice_historgram(phy_info_t* phy_info_ptr, CAPI_FLOAT* slice_histogram)
{
    int16_t y_val, reg_eslice, reg_pam4, reg_ext_pam2;

    hsip_wr_field_(phy_info_ptr, EQ_LMS_CTRL_2, LMS_STROBE, 0);
    hsip_wr_field_(phy_info_ptr, EQ_LMS_CTRL_2, LMS_STROBE, 1);

    ERR_HSIP(y_val = ((int16_t)hsip_rd_field_signed(phy_info_ptr, EQ_SLICE_SLICE_LMS_STAT_13, 8, 0)));
    /*diag_info_ptr->slice_historgram = plp_millenio_format_convert(y_val, 3, 5);*/
    *slice_histogram = (CAPI_FLOAT)y_val / 32;

    ERR_HSIP(reg_eslice = hsip_rd_field_(phy_info_ptr, EQ_EQ_CTRL_0, ESLICING_MODE));
    ERR_HSIP(reg_pam4 = hsip_rd_field_(phy_info_ptr, EQ_EQ_CTRL_0, PAM4_MODE));
    ERR_HSIP(reg_ext_pam2 = hsip_rd_field_(phy_info_ptr, EQ_EQ_CTRL_0, EXTENDED_PAM2_MODE));
    if (reg_eslice == 1 && reg_pam4 == 1) {
        if ((*slice_histogram) <= 1)
            (*slice_histogram) += 3;
        else
            (*slice_histogram) -= 5;
    } else if (reg_ext_pam2 == 1 && reg_pam4 == 0) {
        if ((*slice_histogram) <= 3)
            (*slice_histogram) += 3;
        else
            (*slice_histogram) -= 9;
    }
    return (RR_SUCCESS);
}



/**
 * @brief plp_millenio_capi_lw_get_chip_pll_info(phy_info_t* phy_info_ptr, void* pll_cfg_ptr)
 *
 * Get LW PLL config information from the chip
 *
 * @param[in]  phy_info_ptr device info
 * @param[in]  pll_cfg pointer to store the PLL configuration 
 * @return return_result_t
 */

return_result_t plp_millenio_capi_lw_get_chip_pll_info(phy_info_t* phy_info_ptr, void* pll_cfg_ptr)
{
    lw_pll_cfg_s *pll_cfg = (lw_pll_cfg_s *)pll_cfg_ptr;
    ERR_HSIP(pll_cfg->div_int_ratio = hsip_rd_field_(phy_info_ptr, ANA_PLL_ANA_PLL_CTRL_4, SDM_NDIV_INT));
    ERR_HSIP(pll_cfg->div_frac_ratio = (hsip_rd_field_(phy_info_ptr, ANA_PLL_ANA_PLL_CTRL_4, SDM_NDIV_FRAC_17_12 )<< 12) | hsip_rd_field_(phy_info_ptr, ANA_PLL_ANA_PLL_CTRL_3, SDM_NDIV_FRAC_11_0));
    ERR_HSIP(pll_cfg->os_mode = hsip_rd_field_(phy_info_ptr, RX_RX_CONFIG_REGISTER, OSR_MODE));

    return (RR_SUCCESS);
}


/**
 * @brief plp_millenio_capi_lw_set_chip_pll_ratio(phy_info_t* phy_info_ptr, uint16_t div_int_ratio, uint32_t div_frac_ratio)
 *
 * Config LW PLL ratio
 *
 * @param[in]  phy_info_ptr device info
 * @param[in]  div_int_ratio PLL ratio integer part 
 * @param[in]  div_frac_ratio PLL ratio fraction part 
 * @return return_result_t
 */

return_result_t plp_millenio_capi_lw_set_chip_pll_ratio(phy_info_t* phy_info_ptr, uint16_t div_int_ratio, uint32_t div_frac_ratio)
{
    hsip_wr_field_(phy_info_ptr, ANA_PLL_ANA_PLL_CTRL_4, SDM_NDIV_INT, div_int_ratio);
    hsip_wr_field_(phy_info_ptr, ANA_PLL_ANA_PLL_CTRL_4, SDM_NDIV_FRAC_17_12, (div_frac_ratio >> 12) & 0x0000003F );
    hsip_wr_field_(phy_info_ptr, ANA_PLL_ANA_PLL_CTRL_3, SDM_NDIV_FRAC_11_0, (div_frac_ratio & 0x00000FFF));

    return (RR_SUCCESS);
}



/**
 * @brief plp_millenio_capi_lw_dump_info ( ubaddr_t bbaddr, capi_cfg_dump_level_t dump_level ) 
 *
 * Dump LW config information from the chip
 *
 * @param[in]  bbaddr device base address
  * @param [in] port  8bit parameter for general purpose
 * @return void
 */

return_result_t plp_millenio_capi_lw_dump_info(void* phy_info, capi_cfg_dump_level_t dump_lvl)
{
    capi_pmd_info_t pmd_info;
    capi_diag_info_t diag_info;
    lw_pll_cfg_s pll_cfg;
    uint8_t lane_index,idxt;
    capi_phy_info_t* phy_info_ptr = (capi_phy_info_t*)phy_info;
    capi_phy_info_t lw_phy, fw_phy, capi_phy; 
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    uint32_t reg_pam4, reg_eslice, reg_ext_pam2;
    capi_polarity_info_t polarity;
    common_lane_status_reg_t lane_status_reg;
    capi_lane_dbg_sticky_status_t  lw_sst;
    uint16_t reg_val = 0, lt_cfg = 0;
    capi_port_entry_t tport;
    uint8_t dmode;
    CAPI_DOUBLE lsnr;
    CAPI_FLOAT rx_ppm_real, tx_ppm_real;
    int32_t integ_val;
    
    memcpy((void *)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                capi_phy.lane_mask = 1<<lane_index;
                if (plp_millenio_lw_get_pmd_info(&capi_phy, &pmd_info) != RR_SUCCESS) {
                    CAPI_LOG_ERROR("\n\n***** Get LW PMD info Failed! *****\r\n");
                    return RR_ERROR; }
                 if( plp_millenio_capi_send_fw_lane_command(phy_info_ptr, lane_index, MODE_CHG_CMD_GET_LW_STICKY_STATUS, &lane_status_reg) != RR_SUCCESS){
                     CAPI_LOG_ERROR("\n\n***** Get LW sticky status info Failed! *****\r\n");
                     return RR_ERROR;}
    
                 lw_sst.bytes = (uint8_t)lane_status_reg.fields.status_return;

                /*CDR CDR_LOL, SNR & CPGA & PEAKING, RX_PPM, TX_PPM*/
                if (dump_lvl==CAPI_DISPLAY_CFG_LEVEL_1){
                    PRINT_ERR_RETURN(("\r\n"));
                    
                    PRINT_ERR_RETURN(("\n\n***** Get LW diagnostics info %d ! *****\r\n", lane_index));
                    
                    PRINT_ERR_RETURN(("LW_diagnostics, LW RX CDR Lock %d cdr_lol %d\r\n", pmd_info.cdr_lock, lw_sst.lw.scdrlol));

                    if(plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SUSPEND_LINE_LANE_INGRESS) != RR_SUCCESS){
                        CAPI_LOG_ERROR("\n\n***** Send LW INGRESS SUSPEND Failed! *****\r\n");
                        return RR_ERROR;}
                                            
    
                    /* snr;                      */
                    /* modulation;              */
                    if(plp_millenio_lw_get_port_entry(phy_info_ptr, (1<<(lane_index)), &tport)!=RR_SUCCESS) {
                        CAPI_LOG_ERROR("LW failed to get valid port mode infor %d\n", lane_index);
                        return RR_ERROR;
                    }
                    if (tport.line_cfg.modulation) {
                        ERR_HSIP(reg_val = hsip_rd_field_(&lw_phy, EQ_EQ_CTRL_0, ESLICING_MODE));
                        if (reg_val)
                            dmode = DMODE_EPAM4;
                        else
                            dmode = DMODE_PAM4;
                    } else {
                        ERR_HSIP(reg_val = hsip_rd_field_(&lw_phy, EQ_EQ_CTRL_0, EXTENDED_PAM2_MODE));
                        if (reg_val)
                            dmode = DMODE_EPAM2;
                        else
                            dmode = DMODE_NRZ;
                    }
                    if ( plp_millenio_capi_lw_get_snr(&lw_phy, dmode, &lsnr) != RR_SUCCESS)
                        return RR_ERROR;
                    PRINT_ERR_RETURN(("LW_diagnostics snr        %f \r\n",(CAPI_FLOAT)lsnr));
                    /*vga*/
                    hsip_wr_field_(&lw_phy, RX_PGAC_CTRL_0, PGAC_STAT_UPDATE_TOG, 1);
                    hsip_wr_field_(&lw_phy, RX_PGAC_CTRL_0, PGAC_STAT_UPDATE_TOG, 0);
                    PRINT_ERR_RETURN(("LW_diagnostics vga          %d\r\n",  hsip_rd_field_(&lw_phy, RX_PGAC_STAT_0, PGAC_GAIN)));
                     
                    /*rx ppm & rx_ppm_real*/    
                    integ_val = plp_millenio_capi_lw_rd_integ_ppm(&lw_phy);
                    rx_ppm_real = (CAPI_FLOAT)((((CAPI_FLOAT)integ_val) / (1 << 29)) * 1000000.0 / 48.0 / 128.0);
                    ERR_HSIP(reg_val = hsip_rd_field_(&lw_phy, CDR_MD_CDR_PMD_CONTROL1_REG, EN_ONLY2STP));
                    if(reg_val)
                        rx_ppm_real *= 2;
                    PRINT_ERR_RETURN(("LW_diagnostics rx_ppm       %d  rx_ppm_real    %f \r\n", (int32_t)rx_ppm_real, rx_ppm_real));
                    if(plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_RESUME_LINE_LANE_INGRESS) != RR_SUCCESS){
                        CAPI_LOG_ERROR("\n\n***** Send LW INGRESS RESUME Failed! *****\r\n");
                        return RR_ERROR;}
                        
                    /*tx ppm & tx_ppm_real*/
                    ERR_HSIP(integ_val = hsip_rd_field_signed(&lw_phy, TX_PI_PAM_TX_PI_STATUS_2, 14, 0));
                    tx_ppm_real = (CAPI_FLOAT)((CAPI_FLOAT)integ_val / 10.485);
                    PRINT_ERR_RETURN(("LW_diagnostics tx_ppm       %d  tx_ppm_real    %f \r\n", (int32_t)tx_ppm_real, tx_ppm_real));
                    /* peaking_filter;          */
                    PRINT_ERR_RETURN(("LW_diagnostics peaking filter        %d \r\n",  plp_millenio_gray_2_binary[hsip_rd_field_(&lw_phy, ANA_RX_ANA_RX_CTRL_MISC_0, RX_PGAC_PEAKNC)]));
                    
                }
                if (dump_lvl==CAPI_DISPLAY_CFG_LEVEL_2 || dump_lvl==CAPI_DISPLAY_CFG_LEVEL_3){
                    /*LW PLL*/
                    plp_millenio_capi_lw_get_chip_pll_info(&lw_phy, &pll_cfg);
                    
                    if (plp_millenio_capi_get_diagnostics(&capi_phy, &diag_info) != RR_SUCCESS){
                        CAPI_LOG_ERROR("\n\n***** Get LW diagnostics info Failed! *****\r\n");
                        return RR_ERROR;}
                    
                    PRINT_ERR_RETURN(("\r\n"));
                    PRINT_ERR_RETURN(("lane %d, LW PLL lock %d \r\n", lane_index, pmd_info.pll_lock));
                    PRINT_ERR_RETURN(("lane %d, LW PLL Div Interge Ratio %d \r\n", lane_index, pll_cfg.div_int_ratio));
                    PRINT_ERR_RETURN(("lane %d, LW PLL Div Fraction Ratio %d \r\n", lane_index, pll_cfg.div_frac_ratio));
                    PRINT_ERR_RETURN(("lane %d, LW ADC Cal Done %d \r\n", lane_index, hsip_rd_field_(&lw_phy, ADC_CAL_ADC_CAL_STAT_REG, ADC_CAL_DONE_STATUS)));
                    PRINT_ERR_RETURN(("lane %d, LW RX los %d los_lol %d\r\n", lane_index, pmd_info.los, lw_sst.lw.selos|lw_sst.lw.soplos|lw_sst.lw.sgplos));
                    PRINT_ERR_RETURN(("lane %d, LW RX CDR Lock %d cdr_lol %d\r\n", lane_index, pmd_info.cdr_lock, lw_sst.lw.scdrlol));
                    
                    /*dump GP config information*/
                    PRINT_ERR_RETURN(("\r\n"));
                    PRINT_ERR_RETURN(("lane %d, LW is in %s mode \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_OPTICAL_MODE)?"copper":"optical"));
                    PRINT_ERR_RETURN(("lane %d, LW global loopback is %s \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_GLOOP)?"enabled":"disabled"));
                    PRINT_ERR_RETURN(("lane %d, LW remote loopback is %s \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_RLOOP)?"enabled":"disabled"));
                    ERR_HSIP(reg_val = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_EXTD_MODE));
                    switch( reg_val){
                        case 0:
                        PRINT_ERR_RETURN(("lane %d, LW slicer use firmware default \r\n", lane_index));
                        break;
                    case 1:
                        PRINT_ERR_RETURN(("lane %d, LW slicer is forced to regular \r\n", lane_index));
                        break;
                    case 2:
                        PRINT_ERR_RETURN(("lane %d, LW slicer is forced to extended \r\n", lane_index));
                        break;
                    }
                    PRINT_ERR_RETURN(("lane %d, LW AutoNeg is  %s \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_AUTO_NEG)?"enabled":"disabled"));
                    ERR_HSIP(lt_cfg = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LINK_TRAINING));
                    switch( lt_cfg){
                    case 0:
                        PRINT_ERR_RETURN(("lane %d, LW LinkTraining is disabled \r\n", lane_index));
                        break;
                    case 1:
                        PRINT_ERR_RETURN(("lane %d, LW LinkTraining is enabled -- CL72 \r\n", lane_index));
                        break;
                    case 2:
                        PRINT_ERR_RETURN(("lane %d, LW LinkTraining is enabled -- CL93 \r\n", lane_index));
                        break;
                    case 3:
                        PRINT_ERR_RETURN(("lane %d, LW LinkTraining is enabled -- 802.3cd \r\n", lane_index));
                        break;
                    }
                    if(lt_cfg){
                         PRINT_ERR_RETURN(("lane %d, LW LinkTraining is %s \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_SYSCDR_FIRST)?"SysCDR First":"LinkTraining First"));
                         PRINT_ERR_RETURN(("lane %d, LW LinkTraining Timer Check is %s \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_DISABLE_TIMER)?"disabled":"enabled"));
                    }
                    
    
                    PRINT_ERR_RETURN(("\r\n"));
                    PRINT_ERR_RETURN(("lane %d, LW RX PAM4 mode %d \r\n", lane_index, hsip_rd_field_(&lw_phy, EQ_EQ_CTRL_0, PAM4_MODE)));
                    memset((void *)&polarity, 0, sizeof(capi_polarity_info_t));
                    polarity.direction = DIR_INGRESS;
                    if(plp_millenio_lw_get_polarity(&capi_phy, &polarity) != RR_SUCCESS) {
                        CAPI_LOG_ERROR("\n\n***** Get LW Polarity Info Failed! *****\r\n");
                        return RR_ERROR; }
                    PRINT_ERR_RETURN(("lane %d, LW RX polarity %d \r\n", lane_index, polarity.polarity));
                    PRINT_ERR_RETURN(("lane %d, LW RX symbol swap %d \r\n", lane_index, hsip_rd_field_(&lw_phy, EQ_POST_EQ_POST_SWAP_CTL_CSR, MD_EQ_POST_SWAP_2BIT_SWAP)));
                    ERR_HSIP(reg_val = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_PEAKING_EN));
                    if(reg_val){
                         PRINT_ERR_RETURN(("lane %d, LW RX Peaking is configed to override to binary  %d \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_PEAKING)));
                    } else if(diag_info.modulation==0){
                         ERR_HSIP(reg_val = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_CHANNEL_ID_AUTOPK));
                         if(reg_val)
                             PRINT_ERR_RETURN(("lane %d, LW RX autopeaking is enabled  \r\n", lane_index));
                         else
                             PRINT_ERR_RETURN(("lane %d, LW RX autopeaking is disabled  \r\n", lane_index));
                    } else if(diag_info.modulation){
                        ERR_HSIP(reg_val = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_COPPER_TRN));
                        if(reg_val)
                            PRINT_ERR_RETURN(("lane %d, LW RX autopeaking is enabled\r\n", lane_index));
                        else
                            PRINT_ERR_RETURN(("lane %d, LW RX autopeaking is disabled\r\n", lane_index));
                    }
                    PRINT_ERR_RETURN(("lane %d, LW RX peaking binary value is %d \r\n", lane_index, plp_millenio_gray_2_binary[hsip_rd_field_(&lw_phy, ANA_RX_ANA_RX_CTRL_MISC_0, RX_PGAC_PEAKNC)]));
                    hsip_wr_field_(&lw_phy, RX_PGAC_CTRL_0, PGAC_STAT_UPDATE_TOG, 1);
                    hsip_wr_field_(&lw_phy, RX_PGAC_CTRL_0, PGAC_STAT_UPDATE_TOG, 0);
                    PRINT_ERR_RETURN(("lane %d, LW RX CPGA %d \r\n", lane_index, hsip_rd_field_(&lw_phy, RX_PGAC_STAT_0, PGAC_GAIN)));
                    PRINT_ERR_RETURN(("lane %d, LW RX dc wander mu %d \r\n", lane_index, hsip_rd_field_(&lw_phy, EQ_EQ_CTRL_0, DC_WANDER_MU)));
                    PRINT_ERR_RETURN(("lane %d, LW RX phase detect mode %d \r\n", lane_index, hsip_rd_field_(&lw_phy, CDR_MD_CDR_PMD_PH_DET_CONTROL2_REG, PH_DET_MODE)));
                    if(dump_lvl==CAPI_DISPLAY_CFG_LEVEL_3){
                        PRINT_ERR_RETURN(("lane %d, LW RX LMS main FFE mu %d \r\n", lane_index, hsip_rd_field_(&lw_phy, EQ_LMS_CTRL_0, LMS_MAIN_FFE_MU)));
                        PRINT_ERR_RETURN(("lane %d, LW RX gain booster %d \r\n", lane_index, plp_millenio_gray_2_binary[hsip_rd_field_(&lw_phy, ANA_RX_ANA_RX_CTRL_MISC_1, RX_PGAC_GBST)]));
                    }
                    ERR_HSIP(reg_pam4 = hsip_rd_field_(&lw_phy, EQ_EQ_CTRL_0, PAM4_MODE));
                    ERR_HSIP(reg_eslice = hsip_rd_field_(&lw_phy, EQ_EQ_CTRL_0, ESLICING_MODE));
                    ERR_HSIP(reg_ext_pam2 = hsip_rd_field_(&lw_phy, EQ_EQ_CTRL_0, EXTENDED_PAM2_MODE));
                    if((reg_pam4 && reg_eslice )||
                         (reg_pam4==0 && reg_ext_pam2 )) {
                         PRINT_ERR_RETURN(("lane %d, LW RX precode 1 \r\n", lane_index));
                    } else {
                         PRINT_ERR_RETURN(("lane %d, LW RX precode 0 \r\n", lane_index));
                    }
                    PRINT_ERR_RETURN(("lane %d, LW RX gray code %d \r\n", lane_index, hsip_rd_field_(&lw_phy, EQ_POST_EQ_POST_SWAP_CTL_CSR, MD_EQ_POST_SWAP_DEGRAY)));
                    PRINT_ERR_RETURN(("lane %d, LW RX integ bandwidth %d \r\n", lane_index, hsip_rd_field_(&lw_phy, CDR_MD_CDR_PMD_INTEG_CONTROL2_REG, BW_INTEG)));
                    PRINT_ERR_RETURN(("lane %d, LW RX prop bandwidth %d \r\n", lane_index, hsip_rd_field_(&lw_phy, CDR_MD_CDR_PMD_INTEG_CONTROL2_REG, BW_PROP)));
                    PRINT_ERR_RETURN(("lane %d, LW RX main tap %d \r\n", lane_index, hsip_rd_field_(&lw_phy, CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG, MAINTAP)));
                    PRINT_ERR_RETURN(("lane %d, LW RX phase bias %d \r\n", lane_index, hsip_rd_field_(&lw_phy, CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG, BIAS_REG)));
                    PRINT_ERR_RETURN(("lane %d, LW RX OS_MODE %d \r\n", lane_index, 1<<(hsip_rd_field_(&lw_phy, RX_RX_CONFIG_REGISTER, OSR_MODE))));
                    
                    PRINT_ERR_RETURN(("\r\n"));
                    memset((void *)&polarity, 0, sizeof(capi_polarity_info_t));
                    polarity.direction = DIR_EGRESS;
                    if(plp_millenio_lw_get_polarity(&capi_phy, &polarity) != RR_SUCCESS) {
                        CAPI_LOG_ERROR("\n\n***** Get LW Polarity Info Failed! *****\r\n");
                        return RR_ERROR; }
                    PRINT_ERR_RETURN(("lane %d, LW TX polarity %d \r\n", lane_index, polarity.polarity));
                    PRINT_ERR_RETURN(("lane %d, LW TX symbol swap %d \r\n", lane_index, hsip_rd_field_(&lw_phy, TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0, PAM4_TX_SYMBOL_BIT_SWAP)));
                    
                    if(dump_lvl==CAPI_DISPLAY_CFG_LEVEL_3){
                        PRINT_ERR_RETURN(("lane %d, LW TX squelch elec idle %d \r\n", lane_index, hsip_rd_field_(&lw_phy, TX_FED_PAM_TXFIR_MISC_STATUS0, TX_ELEC_IDLE_STATUS)));
                        PRINT_ERR_RETURN(("lane %d, LW TX squelch tx disable %d \r\n", lane_index, hsip_rd_field_(&lw_phy, TX_FED_PAM_TXFIR_MISC_STATUS0, TX_DISABLE_STATUS)));
                    }else
                        PRINT_ERR_RETURN(("lane %d, LW TX squelch %d \r\n", lane_index, hsip_rd_field_(&lw_phy, TX_FED_PAM_TXFIR_MISC_STATUS0, TX_ELEC_IDLE_STATUS)|hsip_rd_field_(&lw_phy, TX_FED_PAM_TXFIR_MISC_STATUS0, TX_DISABLE_STATUS)));
                    PRINT_ERR_RETURN(("lane %d, LW TX PI enable %d \r\n", lane_index, hsip_rd_field_(&lw_phy, TX_PI_PAM_TX_PI_CONTROL_0, TX_PI_EN)));
                    PRINT_ERR_RETURN(("lane %d, LW TX PAM4 mode %d \r\n", lane_index, hsip_rd_field_(&lw_phy, TX_TX_CONFIG_CONTROL, TX_PAM4_MODE)));
                    PRINT_ERR_RETURN(("lane %d, LW TX gray code %d \r\n", lane_index, hsip_rd_field_(&lw_phy, TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0, PAM4_GRAY_ENC_EN)));
                    ERR_HSIP(reg_pam4 = hsip_rd_field_(&lw_phy, TX_TX_CONFIG_CONTROL, TX_PAM4_MODE));
                    if(reg_pam4) {
                        PRINT_ERR_RETURN(("lane %d, LW TX precode %d \r\n", lane_index, hsip_rd_field_(&lw_phy, TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0, PAM4_PRECODER_EN)));
                    } else {
                        PRINT_ERR_RETURN(("lane %d, LW TX precode %d \r\n", lane_index, hsip_rd_field_(&lw_phy, TLB_TX_PAM_TLB_TX_MISC_CONFIG, TLB_TX_DIFF_ENC_EN)));
                    }
                    PRINT_ERR_RETURN(("lane %d, LW TX OS_MODE %d \r\n", lane_index, 1<<(hsip_rd_field_(&lw_phy, TX_TX_CONFIG_CONTROL, TX_OSR_MODE))));
    
                    /*Firmware status dump*/
                    PRINT_ERR_RETURN(("\r\n"));
                    PRINT_ERR_RETURN(("lane %d, LW RX FSM state %d   %d  %d  %d  %d \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGE_REG, RX_FSM_STATE),
                        hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGE_REG, RX_FSM_STATE), hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGE_REG, RX_FSM_STATE),
                        hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGE_REG, RX_FSM_STATE), hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGE_REG, RX_FSM_STATE)));
                    PRINT_ERR_RETURN(("lane %d, LW TX FSM state %d  %d  %d  %d  %d \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGE_REG, TX_FSM_STATE),
                        hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGE_REG, TX_FSM_STATE), hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGE_REG, TX_FSM_STATE),
                        hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGE_REG, TX_FSM_STATE), hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGE_REG, TX_FSM_STATE)));
                    if(lt_cfg){
                        PRINT_ERR_RETURN(("lane %d, LW RX Link training FSM state %d   %d   %d  %d  %d \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGF_REG, RX_LNKTRN_FSM_STATE),
                            hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGF_REG, RX_LNKTRN_FSM_STATE), hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGF_REG, RX_LNKTRN_FSM_STATE),
                            hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGF_REG, RX_LNKTRN_FSM_STATE), hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGF_REG, RX_LNKTRN_FSM_STATE)));
                        PRINT_ERR_RETURN(("lane %d, LW TX Link training FSM state %d   %d  %d  %d  %d \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGF_REG, TX_LNKTRN_FSM_STATE),
                            hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGF_REG, TX_LNKTRN_FSM_STATE), hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGF_REG, TX_LNKTRN_FSM_STATE),
                            hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGF_REG, TX_LNKTRN_FSM_STATE), hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGF_REG, TX_LNKTRN_FSM_STATE)));
                    }
                    if(dump_lvl==CAPI_DISPLAY_CFG_LEVEL_3){
                        PRINT_ERR_RETURN(("lane %d, LW RX Suspend state %d \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGD_REG, RX_SUSPEND)));
                        PRINT_ERR_RETURN(("lane %d, LW TX Suspend state %d \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGD_REG, TX_SUSPEND)));
                    }
                    PRINT_ERR_RETURN(("lane %d, LW TX Fault Ignore state %d \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGD_REG, FAULT_IGNORE)));
                    PRINT_ERR_RETURN(("lane %d, LW RX CDR lock counter %d \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGD_REG, CDR_LOCK_COUNTER)));
                    PRINT_ERR_RETURN(("lane %d, LW AN ENABLE bit %d \r\n", lane_index, hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_AUTO_NEG)));
                    /*LW to CW BIT status*/
                    memcpy((void *)&fw_phy, &lw_phy, sizeof(capi_phy_info_t));
                    fw_phy.base_addr = OCTAL_TOP_REGS + 4*lane_index;
                    PRINT_ERR_RETURN(("lane %d, LW to CW: Lane Config Status %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_LWTOCW_COMMANDSTATUS_LANE0, LANE_CFG_STATUS)));
                    PRINT_ERR_RETURN(("lane %d, LW to CW: Global Loopback Enable %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_LWTOCW_COMMANDSTATUS_LANE0, GLOBALLOOPBACKENABLE)));
                    PRINT_ERR_RETURN(("lane %d, LW to CW: AN Good Check or AN Good %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_LWTOCW_COMMANDSTATUS_LANE0, ANGOODCHECKORANGOOD)));
                    PRINT_ERR_RETURN(("lane %d, LW to CW: AN Master %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_LWTOCW_COMMANDSTATUS_LANE0, ANMASTERENABLE)));
                    PRINT_ERR_RETURN(("lane %d, LW to CW: TXPI Converge Fail %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_LWTOCW_COMMANDSTATUS_LANE0, TXPI_CONV_FAILED)));
                    PRINT_ERR_RETURN(("lane %d, LW to CW: CDR PPM %d \r\n", lane_index, (int16_t)hsip_rd_field_signed(&fw_phy, INTF_LWTOCW_COMMANDSTATUS_LANE0, 9, 0)));
    
                    /*CW to LW BIT status*/
                    memcpy((void *)&fw_phy, &lw_phy, sizeof(capi_phy_info_t));
                    fw_phy.base_addr = OCTAL_TOP_REGS + 4*lane_index;
                    PRINT_ERR_RETURN(("lane %d, CW to LW: AN linkup %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_CWTOLW_COMMANDSTATUS_LANE0, ANLINKUP)));
                    PRINT_ERR_RETURN(("lane %d, CW to LW: Egress mission %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_CWTOLW_COMMANDSTATUS_LANE0, EGR_MISSION_STATE)));
                    PRINT_ERR_RETURN(("lane %d, CW to LW: Opposite CDR Lock %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_CWTOLW_COMMANDSTATUS_LANE0, OPPOSITESIDECDRLOCK)));
                    PRINT_ERR_RETURN(("lane %d, CW to LW: TXPI Restart %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_CWTOLW_COMMANDSTATUS_LANE0, TXPI_RESTART)));
                    PRINT_ERR_RETURN(("lane %d, CW to LW: Turn ON Egress Clock %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_CWTOLW_COMMANDSTATUS_LANE0, TURNONEGRCLK)));
                    PRINT_ERR_RETURN(("lane %d, CW to LW: Turn ON Ingress Clock %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_CWTOLW_COMMANDSTATUS_LANE0, TURNONIGRCLK)));
                    PRINT_ERR_RETURN(("lane %d, CW to LW: Squelch TX %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_CWTOLW_COMMANDSTATUS_LANE0, SQUELCHTX)));
                    PRINT_ERR_RETURN(("lane %d, CW to LW: Force CDR Restart %d \r\n", lane_index, hsip_rd_field_(&fw_phy, INTF_CWTOLW_COMMANDSTATUS_LANE0, FORCECDRRESTART)));
    
    
                    PRINT_ERR_RETURN(("\r\n"));
                    
                    PRINT_ERR_RETURN(("\n\n***** Get LW diagnostics info %d ! *****\r\n", lane_index));
    
                    /*osr_mode*/
                    PRINT_ERR_RETURN(("LW_diagnostics osr_mode \t     %d\r\n", diag_info.osr_mode));
    
                    /*vga*/
                    PRINT_ERR_RETURN(("LW_diagnostics vga \t     %d\r\n", diag_info.vga));
    
                    /*rx ppm & rx_ppm_real*/
                    PRINT_ERR_RETURN(("LW_diagnostics rx_ppm       %d  rx_ppm_real    %f \r\n", diag_info.rx_ppm, diag_info.rx_ppm_real));
    
                    /*tx ppm & tx_ppm_real*/
                    PRINT_ERR_RETURN(("LW_diagnostics tx_ppm       %d  tx_ppm_real    %f \r\n", diag_info.tx_ppm, diag_info.tx_ppm_real));
    
                    /*txfir_pre2*/
                    /*txfir_pre*/
                    /*txfir_main*/
                    /*txfir_post1*/
                    /*txfir_post2*/
                    /*txfir_post3*/
                    PRINT_ERR_RETURN(("LW_diagnostics txfir_pre2       %d \r\n", diag_info.txfir_pre2));
                    PRINT_ERR_RETURN(("LW_diagnostics txfir_pre1       %d \r\n", diag_info.txfir_pre));
                    PRINT_ERR_RETURN(("LW_diagnostics txfir_main       %d \r\n", diag_info.txfir_main));
                    PRINT_ERR_RETURN(("LW_diagnostics txfir_post1       %d \r\n", diag_info.txfir_post1));
                    PRINT_ERR_RETURN(("LW_diagnostics txfir_post2       %d \r\n", diag_info.txfir_post2));
                    PRINT_ERR_RETURN(("LW_diagnostics txfir_post3       %d \r\n", diag_info.txfir_post3));
    
                    /*dfe1*/
                    /*dfe2*/
                    if(dump_lvl==CAPI_DISPLAY_CFG_LEVEL_3){
                        PRINT_ERR_RETURN(("LW_diagnostics dfe1       %d %f \r\n", diag_info.dfe1, (CAPI_FLOAT)diag_info.dfe1/1024/64));
                        PRINT_ERR_RETURN(("LW_diagnostics dfe2       %d %f \r\n", diag_info.dfe2, (CAPI_FLOAT)diag_info.dfe2/1024/64));
                    }
                    /* modulation;              */
                    PRINT_ERR_RETURN(("LW_diagnostics modulation        %s \r\n", diag_info.modulation ? "PAM4" : "NRZ"));
                    /* dc_offset_array[48];      */
                    for (idxt = 0; idxt < 6; idxt++) {
                        PRINT_ERR_RETURN(("LW_diagnostics dc_offset %d    %d    %d    %d    %d    %d    %d    %d \r\n",
                            diag_info.dc_offset_array[idxt * 8], diag_info.dc_offset_array[idxt * 8 + 1], diag_info.dc_offset_array[idxt * 8 + 2], diag_info.dc_offset_array[idxt * 8 + 3],
                            diag_info.dc_offset_array[idxt * 8 + 4], diag_info.dc_offset_array[idxt * 8 + 5], diag_info.dc_offset_array[idxt * 8 + 6], diag_info.dc_offset_array[idxt * 8 + 7]));
                    }
                    /* dc_offset_real[48];      */
                    for (idxt = 0; idxt < 6; idxt++) {
                        PRINT_ERR_RETURN(("LW_diagnostics dc_offset_real CAPI_FLOAT %f    %f    %f    %f    %f    %f    %f    %f\r\n",
                            diag_info.dc_offset_real[idxt * 8], diag_info.dc_offset_real[idxt * 8 + 1], diag_info.dc_offset_real[idxt * 8 + 2], diag_info.dc_offset_real[idxt * 8 + 3],
                            diag_info.dc_offset_real[idxt * 8 + 4], diag_info.dc_offset_real[idxt * 8 + 5], diag_info.dc_offset_real[idxt * 8 + 6], diag_info.dc_offset_real[idxt * 8 + 7]));
                    }
    
                    /* snr;                      */
                    PRINT_ERR_RETURN(("LW_diagnostics snr        %f \r\n", diag_info.snr));
                    
                    if(dump_lvl==CAPI_DISPLAY_CFG_LEVEL_3){
                         /* slice_historgram;      */
                        PRINT_ERR_RETURN(("LW_diagnostics slicer historygram        %f \r\n", diag_info.slice_historgram));
                        /* ffe_real[24];          */
                        for (idxt = 0; idxt < 4; idxt++) {
                            PRINT_ERR_RETURN(("LW_diagnostics ffe value %f    %f    %f    %f    %f    %f \r\n",
                                 diag_info.ffe_real[idxt * 6], diag_info.ffe_real[idxt * 6 + 1], diag_info.ffe_real[idxt * 6 + 2],
                                 diag_info.ffe_real[idxt * 6 + 3], diag_info.ffe_real[idxt * 6 + 4], diag_info.ffe_real[idxt * 6 + 5]));
                        }
                    }else{
                        /* ffe_real[-5~5]; need check interface maintap         */
                        uint8_t maintap, tap_sel,tap_ovr;
                        ERR_HSIP(maintap = hsip_rd_field_(&lw_phy, CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG, MAINTAP));
                        ERR_HSIP(tap_sel = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG4_REG, LW_EQ_TAP_SEL));
                        ERR_HSIP(tap_ovr = (uint8_t)hsip_rd_fields((&fw_phy), OTP_OTP_ANA_REGULATOR_1_REG, 0x4));
                        if(tap_ovr==1)
                            tap_sel = 2;  /*TAP_15*/
                        else if(tap_sel==0)
                            tap_sel = 1; /*TAP_24*/
                        if(tap_sel==3) /*TAP_9*/{
                            maintap += 11;
                            PRINT_ERR_RETURN(("LW_diagnostics ffe value %f    %f    %f    %f    maintap %f \r\n",
                                 diag_info.ffe_real[maintap-4], diag_info.ffe_real[maintap-3], diag_info.ffe_real[maintap-2], diag_info.ffe_real[maintap-1], diag_info.ffe_real[maintap]));
                            PRINT_ERR_RETURN(("LW_diagnostics ffe value %f    %f    %f    %f  \r\n",
                                 diag_info.ffe_real[maintap+1], diag_info.ffe_real[maintap+2], diag_info.ffe_real[maintap+3], diag_info.ffe_real[maintap+4]));
                        }else if(tap_sel==2) /*TAP_15*/
                            maintap += 9;
                        if(tap_sel==1 || tap_sel==2){ /*tap 24 and tap 15*/
                            PRINT_ERR_RETURN(("LW_diagnostics ffe value %f  %f   %f    %f    %f    maintap %f \r\n",
                                  diag_info.ffe_real[maintap-5], diag_info.ffe_real[maintap-4], diag_info.ffe_real[maintap-3], diag_info.ffe_real[maintap-2], diag_info.ffe_real[maintap-1], diag_info.ffe_real[maintap]));
                            PRINT_ERR_RETURN(("LW_diagnostics ffe value %f  %f  %f    %f    %f  \r\n",
                                 diag_info.ffe_real[maintap+1], diag_info.ffe_real[maintap+2], diag_info.ffe_real[maintap+3], diag_info.ffe_real[maintap+4],  diag_info.ffe_real[maintap+5]));
                        }
                    }
    
                    /* tr_skew[8];              */
                    PRINT_ERR_RETURN(("LW_diagnostics tr_skew  %d    %d    %d    %d    %d    %d    %d    %d \r\n",
                        diag_info.tr_skew[0], diag_info.tr_skew[1], diag_info.tr_skew[2], diag_info.tr_skew[3],
                        diag_info.tr_skew[4], diag_info.tr_skew[5], diag_info.tr_skew[6], diag_info.tr_skew[7]));
    
                     /* peaking_filter;          */
                    PRINT_ERR_RETURN(("LW_diagnostics peaking filter        %d \r\n", diag_info.peaking_filter));
                    
                    if(dump_lvl==CAPI_DISPLAY_CFG_LEVEL_3){
                        /* capture_mem_adc[576];    read src_sel=0  */
                        for (idxt = 0; idxt < 144; idxt++) {
                            PRINT_ERR_RETURN(("LW_diagnostics capture_mem_adc  %d    %d    %d   %d  \r\n",
                                diag_info.capture_mem_adc[idxt * 4], diag_info.capture_mem_adc[idxt * 4 + 1], diag_info.capture_mem_adc[idxt * 4 + 2], diag_info.capture_mem_adc[idxt * 4 + 3]));
                         }
    
    
                        /* capture_mem_eq[576];    read src_sel=1  */
                        for (idxt = 0; idxt < 144; idxt++) {
                            PRINT_ERR_RETURN(("LW_diagnostics capture_mem_eq  %d    %d    %d   %d  \r\n",
                                diag_info.capture_mem_eq[idxt * 4], diag_info.capture_mem_eq[idxt * 4 + 1], diag_info.capture_mem_eq[idxt * 4 + 2], diag_info.capture_mem_eq[idxt * 4 + 3]));
                         }
    
                    }
                    /* tr_phase;              */
                    PRINT_ERR_RETURN(("LW_diagnostics tr phase     %d \r\n", diag_info.tr_phase));
    
                    /* dpga_array[48];      */
                    for (idxt = 0; idxt < 6; idxt++) {
                        PRINT_ERR_RETURN(("LW_diagnostics DPGA %d    %d    %d    %d    %d    %d    %d    %d \r\n",
                            diag_info.dpga_array[idxt * 8], diag_info.dpga_array[idxt * 8 + 1], diag_info.dpga_array[idxt * 8 + 2], diag_info.dpga_array[idxt * 8 + 3],
                            diag_info.dpga_array[idxt * 8 + 4], diag_info.dpga_array[idxt * 8 + 5], diag_info.dpga_array[idxt * 8 + 6], diag_info.dpga_array[idxt * 8 + 7]));
                    }
                    /* dpga_real[48];      */
                    for (idxt = 0; idxt < 6; idxt++) {
                        PRINT_ERR_RETURN(("LW_diagnostics DPGA_real CAPI_FLOAT %f    %f    %f    %f    %f    %f    %f    %f\r\n",
                            diag_info.dpga_real[idxt * 8], diag_info.dpga_real[idxt * 8 + 1], diag_info.dpga_real[idxt * 8 + 2], diag_info.dpga_real[idxt * 8 + 3],
                            diag_info.dpga_real[idxt * 8 + 4], diag_info.dpga_real[idxt * 8 + 5], diag_info.dpga_real[idxt * 8 + 6], diag_info.dpga_real[idxt * 8 + 7]));
                    }
                    /*channel_id[8]*/
                    PRINT_ERR_RETURN(("LW_diagnostics channel id[0] %d  id[1] %d  id[2] %d  id[3] %d\r\n", diag_info.channel_id[0], diag_info.channel_id[1],
                             diag_info.channel_id[2], diag_info.channel_id[3]));
                    PRINT_ERR_RETURN(("LW_diagnostics channel id[4] %d  id[5] %d  id[6] %d  id[7] %d\r\n", diag_info.channel_id[4], diag_info.channel_id[5],
                             diag_info.channel_id[6], diag_info.channel_id[7]));
                    /* adcclip_cnt            */
                    PRINT_ERR_RETURN(("LW_diagnostics adcclip_cnt      %d \n", diag_info.adcclip_cnt));
                }
            }
        }
    }
    return RR_SUCCESS;
}

/**
 * @brief plp_millenio_capi_lw_tx_fir_coef_rd(phy_info_t* phy_info_ptr, uint8_t tap_sel, int16_t* coef)
 * @details     Read the FIR coefficient from the select tap
 * @public
 * @private
 *
 *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  tap_sel        Select the tap, posibble value is 0 - 11
 * @param[out] coef           the TXFI coefficient value to program to.
 * @return enum return_result_t
 */
return_result_t plp_millenio_capi_lw_tx_fir_coef_rd(phy_info_t* phy_info_ptr, uint8_t tap_sel, int16_t* coef)
{
    /*char coef_reg_name[]; */
    /*char coef_field_name[]; */
    /* */
    /*coef_reg_name = sPRINT_ERR_RETURN(("TX_FED_PAM_TXFIR_TAP_CONTROL%d", tap_sel); */
    /*coef_field_name = sPRINT_ERR_RETURN(("TXFIR_TAP%d_COEFF" tap_sel); */

    uint16_t rd_val;

    switch (tap_sel) {
    case 0:
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, TX_FED_PAM_TXFIR_TAP_CONTROL0, TXFIR_TAP0_COEFF));
        break;
    case 1:
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, TX_FED_PAM_TXFIR_TAP_CONTROL1, TXFIR_TAP1_COEFF));
        break;
    case 2:
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, TX_FED_PAM_TXFIR_TAP_CONTROL2, TXFIR_TAP2_COEFF));
        break;
    case 3:
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, TX_FED_PAM_TXFIR_TAP_CONTROL3, TXFIR_TAP3_COEFF));
        break;
    case 4:
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, TX_FED_PAM_TXFIR_TAP_CONTROL4, TXFIR_TAP4_COEFF));
        break;
    case 5:
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, TX_FED_PAM_TXFIR_TAP_CONTROL5, TXFIR_TAP5_COEFF));
        break;
    case 6:
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, TX_FED_PAM_TXFIR_TAP_CONTROL6, TXFIR_TAP6_COEFF));
        break;
    case 7:
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, TX_FED_PAM_TXFIR_TAP_CONTROL7, TXFIR_TAP7_COEFF));
        break;
    case 8:
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, TX_FED_PAM_TXFIR_TAP_CONTROL8, TXFIR_TAP8_COEFF));
        break;
    case 9:
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, TX_FED_PAM_TXFIR_TAP_CONTROL9, TXFIR_TAP9_COEFF));
        break;
    case 10:
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, TX_FED_PAM_TXFIR_TAP_CONTROL10, TXFIR_TAP10_COEFF));
        break;
    case 11:
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, TX_FED_PAM_TXFIR_TAP_CONTROL11, TXFIR_TAP11_COEFF));
        break;
    default:
        return RR_ERROR;
    }

    if(tap_sel<6)
        *coef = plp_millenio_capi_ml_signext(rd_val, msbmask(8));
    else
        *coef = plp_millenio_capi_ml_signext(rd_val, msbmask(6));
    return RR_SUCCESS;
}

/**
  * @brief        plp_millenio_capi_ml_signext(uint32_t val, uint32_t msb_mask)
  * @details      This function processing signal
  *
  * @ property  None
  * @ public      None
  * @ private    None
  * @ example  None
  *
  * @param[in]  
  * 
  * @return    
  */
int32_t plp_millenio_capi_ml_signext(uint32_t val, uint32_t msb_mask)
{
    return (val - ((val & msb_mask) << 1));
}

/**
 * @brief plp_millenio_capi_lw_config_lnktraining_info (phy_info_t* phy_info_ptr, void* link_trn_info)
 *
 * Config LW link training GP interface
 *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  link_trn_info link training information structure 
 * @return void
 */

return_result_t plp_millenio_capi_lw_config_lnktraining_info(phy_info_t* phy_info_ptr, void* link_trn_info)
{
    capi_lnktrn_info_t* link_trn_info_ptr = (capi_lnktrn_info_t *)link_trn_info;
    uint8_t  cl_init;

    /*check Link training type valid*/
    if (link_trn_info_ptr->lnktrn_en) {
        /*Config Link training interface*/
        hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LINK_TRAINING, (link_trn_info_ptr->lnktrn_type + 1));
        if (link_trn_info_ptr->lnktrn_type == LNKTRN_802_3CD) {
            hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_FRAME_SIZE, link_trn_info_ptr->cfg.pam_802_3.lnktrn_frm_size);
            hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_INIT_COND, link_trn_info_ptr->cfg.pam_802_3.lnktrn_init_cond);
        } else {
            cl_init = ((link_trn_info_ptr->cfg.nrz_cl.lnktrn_cl_preset == LNKTRN_CL_PRESET_EN) ? 1 : 0) << 1 | ((link_trn_info_ptr->cfg.nrz_cl.lnktrn_cl_init == LNKTRN_CL_INIT_EN) ? 1 : 0);
            hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_FRAME_SIZE, 0);
            hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_INIT_COND, cl_init);
        }
        hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_RESTART, link_trn_info_ptr->restart);
    } else {
        hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LINK_TRAINING, 0);
        hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_FRAME_SIZE, 0);
        hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_INIT_COND, 0);
        hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_RESTART, 0);
    }
    hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_DISABLE_TIMER, (link_trn_info_ptr->linktrn_timer.disable_lt_timeout & 0x1));
    hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG12_REG, CFG_LT_TIMER, (link_trn_info_ptr->linktrn_timer.lt_timer_duration & 0xF)); 
    return (RR_SUCCESS);
}





/**
 * @brief  plp_millenio_capi_lw_rd_dpga(phy_info_t* phy_info_ptr, int8_t* rdptr)
 *
 * Get DPGA value over channel 0~47
 *
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[in]  rdptr:pointer storing 48 channel dpga array
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_capi_lw_rd_dpga(phy_info_t* phy_info_ptr, int8_t* rdptr)
{
    uint8_t id;

    hsip_wr_field_(phy_info_ptr, RX_ADC_POSTPROCESS_10, ADCPP_DPGAF_UPDATE_TOG, 1);
    hsip_wr_field_(phy_info_ptr, RX_ADC_POSTPROCESS_10, ADCPP_DPGAF_UPDATE_TOG, 0);

    /* RX_ADC_POSTPROCESS_STAT_17 ~ RX_ADC_POSTPROCESS_STAT_32 */
    for (id = 0; id < 16; id++) {
        ERR_HSIP(*rdptr = (int8_t)hsip_rd_field_signed(phy_info_ptr, RX_ADC_POSTPROCESS_STAT_17 + id * 4, 12, 8));
        rdptr++;
        ERR_HSIP(*rdptr = (int8_t)hsip_rd_field_signed(phy_info_ptr, RX_ADC_POSTPROCESS_STAT_17 + id * 4, 4, 0));
        rdptr++;
    }
    /*RX_ADC_POSTPROCESS_STAT_41 ~ RX_ADC_POSTPROCESS_STAT_48 */
    for (id = 0; id < 8; id++) {
        ERR_HSIP(*rdptr = (int8_t)hsip_rd_field_signed(phy_info_ptr, RX_ADC_POSTPROCESS_STAT_41 + id * 4, 12, 8));
        rdptr++;
        ERR_HSIP(*rdptr = (int8_t)hsip_rd_field_signed(phy_info_ptr, RX_ADC_POSTPROCESS_STAT_41 + id * 4, 4, 0));
        rdptr++;
    }
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_capi_lw_get_channel_id(phy_info_t* phy_info_ptr, int32_t* channel_id)
 * Read channel ID 
  *
 * @param[in]  bbaddr: device base address
 * @param[in]  channel_id: 32 bit channel ID value
 * @param[in]  phy_info_ptr: capi_phy_info_t pointer
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
return_result_t plp_millenio_lw_get_channel_id(phy_info_t* phy_info_ptr, uint16_t chn_sel, uint16_t cap_len, int32_t* channel_id)
{
    int32_t channel_val;
    uint16_t timer_cnt = 0x50;
    uint16_t rd_val = 0; 
    uint32_t rd_val_msb = 0, rd_val_lsb = 0; 

    hsip_wr_field_(phy_info_ptr, CDR_MD_CDR_PMD_CONTROL1_REG, PD_DEBUG, 0);
    hsip_wr_field_(phy_info_ptr, CDR_MD_CDR_PMD_PH_DET_DBG1_REG, CHN_SEL, chn_sel);
    hsip_wr_field_(phy_info_ptr, CDR_MD_CDR_PMD_PH_DET_DBG1_REG, CAP_A2D_LEN, cap_len);
    hsip_wr_field_(phy_info_ptr, CDR_MD_CDR_PMD_PH_DET_DBG1_REG, CAP_A2D_START, 0x1);
 
    /* PLANNED: Add a delay instead of a blocking statement*/
    /* According to design team, channel ID computation time is ~15us ~= 1024 x 14ns*/
    while(rd_val == 0 && timer_cnt--) {
        ERR_HSIP(rd_val = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT11_REG, CAP_A2D_DONE));
         plp_millenio_delay_ms(1);
    }
 
    /*chan_id_n is 22 bits of 8 data.*/
    ERR_HSIP(rd_val_msb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT13_REG, CAP_A2D_ACC0_MSB));
    ERR_HSIP(rd_val_lsb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT14_REG, CAP_A2D_ACC0_LSB));
    channel_val = plp_millenio_capi_ml_signext((rd_val_msb << 16) + rd_val_lsb, 1 << 21);
    *channel_id = (channel_val);
    channel_id++;
    ERR_HSIP(rd_val_msb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT15_REG, CAP_A2D_ACC1_MSB));
    ERR_HSIP(rd_val_lsb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT16_REG, CAP_A2D_ACC1_LSB));
    channel_val = plp_millenio_capi_ml_signext((rd_val_msb << 16) + rd_val_lsb, 1 << 21);
    *channel_id = (channel_val);
    channel_id++;
    ERR_HSIP(rd_val_msb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT17_REG, CAP_A2D_ACC2_MSB));
    ERR_HSIP(rd_val_lsb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT18_REG, CAP_A2D_ACC2_LSB));
    channel_val = plp_millenio_capi_ml_signext((rd_val_msb << 16) + rd_val_lsb, 1 << 21);
    *channel_id = (channel_val);
    channel_id++;
    ERR_HSIP(rd_val_msb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT19_REG, CAP_A2D_ACC3_MSB));
    ERR_HSIP(rd_val_lsb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT20_REG, CAP_A2D_ACC3_LSB));
    channel_val = plp_millenio_capi_ml_signext((rd_val_msb << 16) + rd_val_lsb, 1 << 21);
    *channel_id = (channel_val);
    channel_id++;
    ERR_HSIP(rd_val_msb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT21_REG, CAP_A2D_ACC4_MSB));
    ERR_HSIP(rd_val_lsb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT22_REG, CAP_A2D_ACC4_LSB));
    channel_val = plp_millenio_capi_ml_signext((rd_val_msb << 16) + rd_val_lsb, 1 << 21);
    *channel_id = (channel_val);
    channel_id++;
    ERR_HSIP(rd_val_msb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT23_REG, CAP_A2D_ACC5_MSB));
    ERR_HSIP(rd_val_lsb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT24_REG, CAP_A2D_ACC5_LSB));
    channel_val = plp_millenio_capi_ml_signext((rd_val_msb << 16) + rd_val_lsb, 1 << 21);
    *channel_id = (channel_val);
    channel_id++;
    ERR_HSIP(rd_val_msb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT25_REG, CAP_A2D_ACC6_MSB));
    ERR_HSIP(rd_val_lsb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT26_REG, CAP_A2D_ACC6_LSB));
    channel_val = plp_millenio_capi_ml_signext((rd_val_msb << 16) + rd_val_lsb, 1 << 21);
    *channel_id = (channel_val);
    channel_id++;
    ERR_HSIP(rd_val_msb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT27_REG, CAP_A2D_ACC7_MSB));
    ERR_HSIP(rd_val_lsb = hsip_rd_field_(phy_info_ptr, CDR_MD_CDR_PMD_STAT28_REG, CAP_A2D_ACC7_LSB));
    channel_val = plp_millenio_capi_ml_signext((rd_val_msb << 16) + rd_val_lsb, 1 << 21);
    *channel_id = (channel_val);
 

    return (RR_SUCCESS);

}

return_result_t plp_millenio_capi_lw_get_channel_id(phy_info_t* phy_info_ptr, int32_t* channel_id)
{
    uint8_t i,j;
    int32_t ch_id[8];
    
    for (j=0; j<8; j++) {
        channel_id[j] = 0;
    }
    /* Read channel ID
     chan_id_n is 22 bits of 8 data. Hence accumulating 64x should not cause overflows. */
    for (i=0; i<64; i++) {
        plp_millenio_lw_get_channel_id(phy_info_ptr, i&7, 1023, ch_id);
        for (j=0; j<8; j++) {
            channel_id[j] += ch_id[j];
        }
    }
    return (RR_SUCCESS);

}



/**
 * @brief      plp_millenio_capi_lw_cfg_adc_clip_start(capi_phy_info_t* phy_info_ptr)
 * @details    This API is used to start to do adc_clip, need wait for at least 20ms, then start to read the adc_clip counter
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_lw_cfg_adc_clip_start(capi_phy_info_t* phy_info_ptr)
{
    int8_t neg_thr = -60; /* test with small values*/
    int8_t pos_thr = 60;
    uint8_t sample_sel = 0;
    uint8_t exp_timer = 12;
    boolean round_robin = FALSE;
    boolean neg_clip_en = TRUE;
    boolean pos_clip_en = TRUE;
    uint16_t reg_val;

    hsip_wr_field_(phy_info_ptr, RX_RX_CLOCK_CONTROL_2, RXG_CLIPDET_CLK_EN, 1);
    hsip_wr_field_(phy_info_ptr, RX_RX_RESET_CONTROL_2, RXG_CLIPDET_RST, 0);

    /*config RX_CLIP_DET_CTRL_1*/
    ERR_HSIP(reg_val = (uint16_t)hsip_rd_reg_(phy_info_ptr, RX_CLIP_DET_CTRL_1));
    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_1, ADC_CLP_NEG_THR, reg_val, neg_thr);
    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_1, ADC_CLP_POS_THR, reg_val, pos_thr);
    hsip_update_reg_(phy_info_ptr, RX_CLIP_DET_CTRL_1, reg_val);

    /*config RX_CLIP_DET_CTRL_0*/
    ERR_HSIP(reg_val = (uint16_t)hsip_rd_reg_(phy_info_ptr, RX_CLIP_DET_CTRL_0));
    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, ADC_CLP_EXP_TIMER, reg_val, exp_timer);
    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, ADC_CLP_SAMPLE_RRBIN, reg_val, round_robin);
    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, ADC_CLP_SAMPLE_SEL, reg_val, sample_sel);
    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, ADC_CLP_NEG_EN, reg_val, neg_clip_en);
    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, ADC_CLP_POS_EN, reg_val, pos_clip_en);
    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, ADC_CLP_CNT_CLR, reg_val, 0x1); /* clear clr*/
    hsip_update_reg_(phy_info_ptr, RX_CLIP_DET_CTRL_0, reg_val);

    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, UP_CLP_CTRL_WR_TOG, reg_val, 0x1);
    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, ADC_CLP_CNT_EN, reg_val, 0x0); /* clear en*/
    hsip_update_reg_(phy_info_ptr, RX_CLIP_DET_CTRL_0, reg_val);
    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, UP_CLP_CTRL_WR_TOG, reg_val, 0x0);
    hsip_update_reg_(phy_info_ptr, RX_CLIP_DET_CTRL_0, reg_val);

    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, ADC_CLP_CNT_CLR, reg_val, 0x0); /* clear clr*/
    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, ADC_CLP_CNT_EN, reg_val, 0x1); /* set en*/
    hsip_update_reg_(phy_info_ptr, RX_CLIP_DET_CTRL_0, reg_val);

    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, UP_CLP_CTRL_WR_TOG, reg_val, 0x1);
    hsip_update_reg_(phy_info_ptr, RX_CLIP_DET_CTRL_0, reg_val);
    hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, UP_CLP_CTRL_WR_TOG, reg_val, 0x0);
    hsip_update_reg_(phy_info_ptr, RX_CLIP_DET_CTRL_0, reg_val);
    return (RR_SUCCESS);
}


/**
 * @brief      plp_millenio_capi_lw_cfg_adc_clip_read(capi_phy_info_t* phy_info_ptr, uint32_t *adc_clip_cnt)
 * @details    This API is used to read the adc_clip counter
 *             Note: This function include the suspend and resume; Don't apply the suspend & resume sequence external;
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_lw_cfg_adc_clip_read(capi_phy_info_t* phy_info_ptr, uint32_t *adc_clip_cnt)
{
    uint16_t reg_val, reg_val1;
    
    *adc_clip_cnt = 0;
                
    ERR_HSIP(reg_val = hsip_rd_field_(phy_info_ptr, RX_CLIP_DET_STAT_2, ADC_CLP_TIMER_MAXED));
    if (reg_val) {
        /* clip timer expired*/
        ERR_HSIP(reg_val = (uint16_t)hsip_rd_reg_(phy_info_ptr, RX_CLIP_DET_CTRL_0));
        hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, UP_CLP_STAT_RD_TOG, reg_val, 0x1);
        hsip_update_reg_(phy_info_ptr, RX_CLIP_DET_CTRL_0, reg_val);
        hsip_set_field_(phy_info_ptr, RX_CLIP_DET_CTRL_0, UP_CLP_STAT_RD_TOG, reg_val, 0x0);
        hsip_update_reg_(phy_info_ptr, RX_CLIP_DET_CTRL_0, reg_val);
        
        ERR_HSIP(reg_val = (uint16_t)hsip_rd_reg_(phy_info_ptr, RX_CLIP_DET_STAT_0));
        ERR_HSIP(reg_val1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, RX_CLIP_DET_STAT_1));
        *adc_clip_cnt = reg_val + (reg_val1<<16);
        return RR_SUCCESS;
    } else
        return RR_ERROR;
}





