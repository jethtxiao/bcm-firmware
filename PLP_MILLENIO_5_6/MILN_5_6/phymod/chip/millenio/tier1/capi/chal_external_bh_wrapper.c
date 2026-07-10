/****************************************************************************
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 ***************************************************************************/

#include "capi_common.h"
#include "common/srds_api_err_code.h"
#include "regs_common.h"
#include "access.h"

#include "blackhawk_millenio_config.h"
#include "blackhawk_millenio_access.h"
#include "blackhawk_millenio_common.h"
#include "blackhawk_millenio_functions.h"
#include "blackhawk_millenio_internal.h"
#include "blackhawk_millenio_internal_error.h"
#include "blackhawk_millenio_select_defns.h"
#include "blackhawk_millenio_enum.h"
#include "blackhawk_millenio_dependencies.h"

#ifdef __linux
#include "../millenio_reg_access.h"
#endif
#include "chal_external_bh_wrapper.h"

const uint32_t plp_millenio_bh_lane_bank_1[4] = { 0x52002284, 0x52002684, 0x5200A684, 0x5200A284 };  /* Rx_state */
const uint32_t plp_millenio_bh_lane_bank_2[4] = { 0x52002288, 0x52002688, 0x5200A688, 0x5200A288 };  /* Tx_state */
const uint32_t plp_millenio_bh_lane_bank_3[4] = { 0x5200228c, 0x5200268c, 0x5200A68c, 0x5200A28c };  /* linktrn_counter */
const uint32_t plp_millenio_bh_lane_bank_4[4] = { 0x52002290, 0x52002690, 0x5200A690, 0x5200A290 };  /* TxFIR program flag */

#define BH_MSIC_CONTROL_SKD_TX_DISABLE 0x500344c4
#define BH_PMDREGS_BHIP_LANE_CONTROL0 0x50034a00
#define BH_TX_PI_CONTROL_0 0x50034280
#define BH_TLB_TX_PRBS_GEN_CONFIG 0x500345c4
#define BH_TLB_RX_PRBS_CHK_CONFIG 0x50034584
#define BH_TLB_RX_PRBS_CHK_LOCK_STATUS 0x500345a4
#define BH_TLB_RX_PRBS_CHK_ERR_MSB 0x500345a8
#define BH_TLB_RX_PRBS_CHK_ERR_LSB 0x500345ac
#define BH_TLB_PMD_RX_LOCK_STATUS 0x500345b0

#define BH_FLAG_PRBS_CNT_READY_FOR_READ (1 << 0)

err_code_t plp_millenio_blackhawk_millenio_wrapper_selfcheck_pll(srds_access_t* sa__, pll_setting_t* real_setting)
{
    uint32_t ams_pll_fracn_div;
    uint32_t ams_pll_fracn_div_17_16;

    ESTM(real_setting->pll_mode = rdc_pll_mode());
    ESTM(real_setting->ams_pll_vco2_15g = rdc_ams_pll_vco2_15g());
    ESTM(real_setting->ams_pll_fracn_sel = rdc_ams_pll_fracn_sel());
    ESTM(real_setting->ams_pll_fracn_bypass = rdc_ams_pll_fracn_bypass());
    ESTM(real_setting->ams_pll_fracn_divrange = rdc_ams_pll_fracn_divrange());
    ESTM(real_setting->ams_pll_ditheren = rdc_ams_pll_ditheren());
    ESTM(real_setting->ams_pll_fp3_rh = rdc_ams_pll_fp3_rh());
    ESTM(real_setting->ams_pll_fp3_ctrl = rdc_ams_pll_fp3_ctrl());
    ESTM(real_setting->ams_pll_fracn_ndiv_int = rdc_ams_pll_fracn_ndiv_int());
    ESTM(ams_pll_fracn_div = rdc_ams_pll_fracn_div());
    ESTM(ams_pll_fracn_div_17_16 = rdc_ams_pll_fracn_div_17_16());
    real_setting->ams_pll_fracn_div = ams_pll_fracn_div | (ams_pll_fracn_div_17_16 << 16);

    return ((ERR_CODE_NONE));
}

err_code_t plp_millenio_blackhawk_millenio_wrapper_selfcheck_lane(srds_access_t* sa__, pll_setting_t* real_setting)
{
    ESTM(real_setting->pam_nrzb = rd_rx_pam4_mode());
    ESTM(real_setting->osr_mode = rd_rx_osr_mode());

    return ((ERR_CODE_NONE));
}

err_code_t plp_millenio_blackhawk_millenio_check_pll_lock(srds_access_t* sa__)
{
    uint16_t reg_val = 0;

    ERR_HSIP(reg_val = (uint16_t)hsip_rd_reg_((phy_info_t*)(sa__->cl_ref_ptr), PLL_CAL_COM_MILLENIO_CTL_STATUS_0));
    if (reg_val & (1 << 8))
        return (ERR_CODE_NONE);
    else
        return (ERR_CODE_POLLING_TIMEOUT);
}

void plp_millenio_bh_link_train_disable_tx_ov(srds_access_t *sa__, uint8_t lane_id)
{
    uint32_t val;
    unsigned int err;

#ifdef __linux
    ERR_HSIP_NO_CHK(val = readreg32(BH_PMDREGS_BHIP_LANE_CONTROL0 + lane_id * 0x100000, sa__->cl_ref_ptr));
#else
    ERR_HSIP_NO_CHK(val = readreg32(BH_PMDREGS_BHIP_LANE_CONTROL0 + lane_id * 0x100000, sa__->die_port_id));
#endif
    val &= ~0x300; /* bit8/9, tx_disable_ov_val=0, tx_disable_ov_ctl=0 */
#ifdef __linux
    err = writereg32(BH_PMDREGS_BHIP_LANE_CONTROL0 + lane_id * 0x100000, val, sa__->cl_ref_ptr);
#else
    writereg32(BH_PMDREGS_BHIP_LANE_CONTROL0 + lane_id * 0x100000, val, sa__->die_port_id);
#endif
    (void)err;
}

void plp_millenio_bh_set_txpi(srds_access_t *sa__, uint8_t lane_id, uint8_t val)
{
    unsigned int err;
#ifdef __linux
    err = writereg32(BH_TX_PI_CONTROL_0 + lane_id * 0x100000, val, sa__->cl_ref_ptr);
#else
    writereg32(BH_TX_PI_CONTROL_0 + lane_id * 0x100000, val, sa__->die_port_id);
#endif
    (void)err;
}

void plp_millenio_bh_prbs_gen_enable(srds_access_t *sa__, uint8_t lane_id, uint8_t enable)
{
    uint32_t val;
    unsigned int err;

    if (enable) {
#ifdef __linux
        ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_TX_PRBS_GEN_CONFIG + lane_id * 0x100000, sa__->cl_ref_ptr));
#else
        ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_TX_PRBS_GEN_CONFIG + lane_id * 0x100000, sa__->die_port_id));
#endif
        val |= (1 << 0);
#ifdef __linux
        err = writereg32(BH_TLB_TX_PRBS_GEN_CONFIG + lane_id * 0x100000, val, sa__->cl_ref_ptr);
#else
        writereg32(BH_TLB_TX_PRBS_GEN_CONFIG + lane_id * 0x100000, val, sa__->die_port_id);
#endif
    } else {
#ifdef __linux
        ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_TX_PRBS_GEN_CONFIG + lane_id * 0x100000, sa__->cl_ref_ptr));
#else
        ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_TX_PRBS_GEN_CONFIG + lane_id * 0x100000, sa__->die_port_id));
#endif
        val &= ~(1 << 0);
#ifdef __linux
        err = writereg32(BH_TLB_TX_PRBS_GEN_CONFIG + lane_id * 0x100000, val, sa__->cl_ref_ptr);
#else
        writereg32(BH_TLB_TX_PRBS_GEN_CONFIG + lane_id * 0x100000, val, sa__->die_port_id);
#endif
    }
    (void)err;
}

void plp_millenio_bh_prbs_chk_enable(srds_access_t *sa__, uint8_t lane_id, uint8_t enable)
{
    uint32_t val;
    unsigned int err;

    if (enable) {
#ifdef __linux
        ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_RX_PRBS_CHK_CONFIG + lane_id * 0x100000, sa__->cl_ref_ptr));
#else
        ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_RX_PRBS_CHK_CONFIG + lane_id * 0x100000, sa__->die_port_id));
#endif
        val |= (1 << 0);
#ifdef __linux
        err = writereg32(BH_TLB_RX_PRBS_CHK_CONFIG + lane_id * 0x100000, val, sa__->cl_ref_ptr);
#else
        writereg32(BH_TLB_RX_PRBS_CHK_CONFIG + lane_id * 0x100000, val, sa__->die_port_id);
#endif
    } else {
#ifdef __linux
        ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_RX_PRBS_CHK_CONFIG + lane_id * 0x100000, sa__->cl_ref_ptr));
#else
        ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_RX_PRBS_CHK_CONFIG + lane_id * 0x100000, sa__->die_port_id));
#endif
        val &= ~(1 << 0);
#ifdef __linux
        err = writereg32(BH_TLB_RX_PRBS_CHK_CONFIG + lane_id * 0x100000, val, sa__->cl_ref_ptr);
#else
        writereg32(BH_TLB_RX_PRBS_CHK_CONFIG + lane_id * 0x100000, val, sa__->die_port_id);
#endif
    }
    (void)err;
}

void plp_millenio_bh_prbs_gen_config(srds_access_t *sa__, uint8_t lane_id, uint8_t poly)
{
    uint32_t val;
    unsigned int err;

#ifdef __linux
    ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_TX_PRBS_GEN_CONFIG + lane_id * 0x100000, sa__->cl_ref_ptr));
#else
    ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_TX_PRBS_GEN_CONFIG + lane_id * 0x100000, sa__->die_port_id));
#endif
    val &= ~(0x7 << 1);
    val |= (poly << 1);
#ifdef __linux
    err = writereg32(BH_TLB_TX_PRBS_GEN_CONFIG + lane_id * 0x100000, val, sa__->cl_ref_ptr);
#else
    writereg32(BH_TLB_TX_PRBS_GEN_CONFIG + lane_id * 0x100000, val, sa__->die_port_id);
#endif
    (void)err;
}

void plp_millenio_bh_prbs_chk_config(srds_access_t *sa__, uint8_t lane_id, uint8_t poly)
{
    uint32_t val;
    unsigned int err;

    val = 0x8100;
    val |= (poly << 1);
#ifdef __linux
    err = writereg32(BH_TLB_RX_PRBS_CHK_CONFIG + lane_id * 0x100000, val, sa__->cl_ref_ptr);
#else
    writereg32(BH_TLB_RX_PRBS_CHK_CONFIG + lane_id * 0x100000, val, sa__->die_port_id);
#endif
    (void)err;
}

uint8_t plp_millenio_bh_check_prbs_lock(srds_access_t *sa__, uint8_t lane_id)
{
    uint32_t val;
    /* check cdr lock first, if not, then no prbs lock */
#ifdef __linux
    ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_PMD_RX_LOCK_STATUS + lane_id * 0x100000, sa__->cl_ref_ptr));
#else
    ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_PMD_RX_LOCK_STATUS + lane_id * 0x100000, sa__->die_port_id));
#endif
    if ((val & 0x1) == 0)
        return 0;

#ifdef __linux
    ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_RX_PRBS_CHK_LOCK_STATUS + lane_id * 0x100000, sa__->cl_ref_ptr));
#else
    ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_RX_PRBS_CHK_LOCK_STATUS + lane_id * 0x100000, sa__->die_port_id));
#endif
    return (val & 0x1);
}

uint32_t plp_millenio_bh_read_prbs_error_cnt(srds_access_t *sa__, uint8_t lane_id, uint8_t* prbs_lock_loss_lh)
{
    uint32_t val;
#ifdef __linux
    ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_RX_PRBS_CHK_ERR_MSB + lane_id * 0x100000, sa__->cl_ref_ptr));
#else
    ERR_HSIP_NO_CHK(val = readreg32(BH_TLB_RX_PRBS_CHK_ERR_MSB + lane_id * 0x100000, sa__->die_port_id));
#endif
    /* Save the latch lock_loss first, bit15 */
    *prbs_lock_loss_lh = (val >> 15) & 0x1;
    /* Continue load LSB */
    val = (val & 0x7fff) << 16;
#ifdef __linux
    ERR_HSIP_NO_CHK(val += (readreg32(BH_TLB_RX_PRBS_CHK_ERR_LSB + lane_id * 0x100000, sa__->cl_ref_ptr) & 0xffff));
#else
    ERR_HSIP_NO_CHK(val += (readreg32(BH_TLB_RX_PRBS_CHK_ERR_LSB + lane_id * 0x100000, sa__->die_port_id) & 0xffff));
#endif
    return val;
}

uint16_t plp_millenio_bh_read_bank(srds_access_t *sa__, uint8_t lane_id, uint8_t bank_id)
{
    uint32_t reg_addr, reg_val;
    switch(bank_id) {
        case 1: reg_addr = plp_millenio_bh_lane_bank_1[lane_id & 0x3]; break;
        case 2: reg_addr = plp_millenio_bh_lane_bank_2[lane_id & 0x3]; break;
        case 3: reg_addr = plp_millenio_bh_lane_bank_3[lane_id & 0x3]; break;
        case 4: reg_addr = plp_millenio_bh_lane_bank_4[lane_id & 0x3]; break;
        default: reg_addr = plp_millenio_bh_lane_bank_1[lane_id & 0x3]; break;
    }
#ifdef __linux
    ERR_HSIP_NO_CHK(reg_val = readreg32(reg_addr, sa__->cl_ref_ptr));
#else
    ERR_HSIP_NO_CHK(reg_val = readreg32(reg_addr, sa__->die_port_id));
#endif
    return reg_val;
}

/** 
 * check sys side LOS
 * Per design team, use !sigdetect for LOS, return 1=LOS; 0=Good_sigdet
 */
uint16_t plp_millenio_blackhawk_millenio_warpper_check_sys_los(srds_access_t* sa__)
{
    uint16_t reg_val;
    /* bit_0: fields.bhip_sys_signal_detect */
#ifdef __linux
    ERR_HSIP_NO_CHK(reg_val = (uint16_t)readreg32(sa__->bbaddr + PP_PMD_BHIP_LANE_STATUS_REGS, sa__->cl_ref_ptr));
#else
    ERR_HSIP_NO_CHK(reg_val = (uint16_t)readreg32(sa__->bbaddr + PP_PMD_BHIP_LANE_STATUS_REGS, sa__->die_port_id));
#endif
    if (reg_val & 0x1)
        return 0;
    else
        return 1;
}

/** 
 * check sys side afe_sigdet_pwdn
 * Per design team, use afe_sigdet_pwdn for RX squelch
 */
uint8_t plp_millenio_blackhawk_millenio_warpper_check_afe_sidget_pwdn(srds_access_t* sa__)
{
    uint16_t reg_val;
    /* bit_1: fields.afe_sigdet_pwrdn */
#ifdef __linux
    ERR_HSIP_NO_CHK(reg_val = (uint16_t)readreg32(sa__->bbaddr + PP_BH_LANE_RX_CKRST_RESET_CONTROL_REGS, sa__->cl_ref_ptr));
#else
    ERR_HSIP_NO_CHK(reg_val = (uint16_t)readreg32(sa__->bbaddr + PP_BH_LANE_RX_CKRST_RESET_CONTROL_REGS, sa__->die_port_id));
#endif
    return (uint8_t)((reg_val >> 1) & 0x1);
}

/** 
 * Set sys side afe_sigdet_pwdn
 * Per design team, use afe_sigdet_pwdn for RX squelch, 1=pwr_down, 0=pwr_up
 */
void plp_millenio_blackhawk_millenio_warpper_set_afe_sidget_pwdn(srds_access_t* sa__, uint8_t enable)
{
    uint16_t reg_val;
    unsigned int err;
    /* bit_1: fields.afe_sigdet_pwrdn */
#ifdef __linux
    ERR_HSIP_NO_CHK(reg_val = (uint16_t)readreg32(sa__->bbaddr + PP_BH_LANE_RX_CKRST_RESET_CONTROL_REGS, sa__->cl_ref_ptr));
#else
    ERR_HSIP_NO_CHK(reg_val = (uint16_t)readreg32(sa__->bbaddr + PP_BH_LANE_RX_CKRST_RESET_CONTROL_REGS, sa__->die_port_id));
#endif

    if (enable)
        reg_val |= (1 << 1);
    else
        reg_val &= ~(1 << 1);

#ifdef __linux
    err = writereg32(sa__->bbaddr + PP_BH_LANE_RX_CKRST_RESET_CONTROL_REGS, reg_val, sa__->cl_ref_ptr);
#else
    writereg32(sa__->bbaddr + PP_BH_LANE_RX_CKRST_RESET_CONTROL_REGS, reg_val, sa__->die_port_id);
#endif
    (void)err;
    return;
}

/**
 * @brief void plp_millenio_blackhawk_millenio_warpper_tx_pwrdn (srds_access_t *sa__, uint8_t enable)
 * Power down blackhawk tx lane
 *
 * @param bbaddr - device base address, add this base to access different lane
 * @param enable 
 *       0 - disable pwrdn, turn on 
 *       1 - enable pwrdn, turn off 
 */
err_code_t plp_millenio_blackhawk_millenio_warpper_tx_pwrdn(srds_access_t* sa__, uint8_t enable)
{
    if (enable) { /* Turn off */
        /* Step 1: TX data path reset */
        hsip_wr_field_((phy_info_t*)(sa__->cl_ref_ptr), PP_PMD_BHIP_LANE_CONTROL0_REGS, BHIP_LN_TX_DP_H_RSTB_OV_VAL, 0);
        /* Step 2: Pwrdn_ov = 1 */
        hsip_wr_field_((phy_info_t*)(sa__->cl_ref_ptr), PP_PMD_BHIP_LANE_CONTROL0_REGS, BHIP_LN_TX_H_PWRDN_OV_VAL, 1);
    } else { /* Turn back on, reverse the order */
        /* Step 2: Pwrdn_ov = 0 */
        hsip_wr_field_((phy_info_t*)(sa__->cl_ref_ptr), PP_PMD_BHIP_LANE_CONTROL0_REGS, BHIP_LN_TX_H_PWRDN_OV_VAL, 0);
        /* Step 1: TX data path reset */
        hsip_wr_field_((phy_info_t*)(sa__->cl_ref_ptr), PP_PMD_BHIP_LANE_CONTROL0_REGS, BHIP_LN_TX_DP_H_RSTB_OV_VAL, 1);
    }
    return (ERR_CODE_NONE);
}

/**
 * @brief void plp_millenio_blackhawk_millenio_warpper_rx_pwrdn (srds_access_t *sa__, uint8_t enable)
 * Power down blackhawk Rx lane
 *
 * @param bbaddr - device base address, add this base to access different lane
 * @param enable 
 *       0 - disable pwrdn, turn on 
 *       1 - enable pwrdn, turn off 
 */
err_code_t plp_millenio_blackhawk_millenio_warpper_rx_pwrdn(srds_access_t* sa__, uint8_t enable)
{
    if (enable) { /* Turn off */
        /* Step 1: RX data path reset */
        hsip_wr_field_((phy_info_t*)(sa__->cl_ref_ptr), PP_PMD_BHIP_LANE_CONTROL0_REGS, BHIP_LN_RX_DP_H_RSTB_OV_VAL, 0);
        /* Step 2: Pwrdn_ov = 1 */
        hsip_wr_field_((phy_info_t*)(sa__->cl_ref_ptr), PP_PMD_BHIP_LANE_CONTROL0_REGS, BHIP_LN_RX_H_PWRDN_OV_VAL, 1);
    } else { /* Turn back on, reverse the order */
        /* Step 2: Pwrdn_ov = 0 */
        hsip_wr_field_((phy_info_t*)(sa__->cl_ref_ptr), PP_PMD_BHIP_LANE_CONTROL0_REGS, BHIP_LN_RX_H_PWRDN_OV_VAL, 0);
        /* Step 1: RX data path reset */
        hsip_wr_field_((phy_info_t*)(sa__->cl_ref_ptr), PP_PMD_BHIP_LANE_CONTROL0_REGS, BHIP_LN_RX_DP_H_RSTB_OV_VAL, 1);
    }
    return (ERR_CODE_NONE);
}

err_code_t plp_millenio_blackhawk_millenio_rx_restart_oneshot(srds_access_t *sa__, uint8_t enable)
{ 
   EFUN(wr_rx_restart_pmd(enable));
   return(ERR_CODE_NONE);
}

