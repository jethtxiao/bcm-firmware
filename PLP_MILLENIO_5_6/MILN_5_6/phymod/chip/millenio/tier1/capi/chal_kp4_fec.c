/**
 *
 * @file    chal_kp4_fec.c
 * @author  Firmware Team
 * @date     12/01/2016
 * @version 1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   this file includes cHAL function implementation.
 *
 * @section
 * 
 */


#include "string.h"
#include "access.h"
#include "type_defns.h"
#include "millenio2_regs_public.h"
#include "millenio2_fw_regs_public.h"
#include "millenio2_pp_regs_public.h"
#include "common_def.h"
#include "common_util.h"
#include "capi.h"
#include "chal_kp4_fec.h"

/**
 * @brief  plp_millenio_kpr4fec_dec_stat_clr_all (const phy_info_t* phy_info_ptr)
 * @detail clears all decoder error cnt to 0 in Decoder clock domain
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_stat_clr_all(const phy_info_t* phy_info_ptr)
{
    hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_CTRL, MD_DEC_CLR_ALL, 0x1);
    hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_CTRL, MD_DEC_CLR_ALL, 0x0);
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_stat_md_latch_all (const phy_info_t* phy_info_ptr)
 * @detail in sync, latch all decoder error cnt to MD for status reading
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_stat_md_latch_all(const phy_info_t* phy_info_ptr)
{
    hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_CTRL, MD_STAT_LATCH_ALL, 0x1);
    hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_CTRL, MD_STAT_LATCH_ALL, 0x0);
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_stat_md_clr_all (const phy_info_t* phy_info_ptr)
 * @detail clr all decoder error cnt in MD clock domain
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_stat_md_clr_all(const phy_info_t* phy_info_ptr)
{
    hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_CTRL, MD_STAT_CLR_ALL, 0x1);
    hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_CTRL, MD_STAT_CLR_ALL, 0x0);
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_stat_enable (const phy_info_t* phy_info_ptr)
 * @detail enable FEC error cnt
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_stat_enable(const phy_info_t* phy_info_ptr)
{
    hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_CTRL, MD_ERR_STAT_EN, 0x1);
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_stat_disable (const phy_info_t* phy_info_ptr)
 * @detail disable FEC error cnt
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_stat_disable(const phy_info_t* phy_info_ptr)
{
    hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_CTRL, MD_ERR_STAT_EN, 0x0);
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_err_inj_en (const phy_info_t* phy_info_ptr, uint8_t err_inj_en)
 * @detail Enable RX side DET error injector (before Decoder)
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] err_inj_en:
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_err_inj_en(const phy_info_t* phy_info_ptr, uint8_t err_inj_en)
{
    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1, MD_ERR_INJ_EN, err_inj_en);
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_err_inj_cnfg (const phy_info_t* phy_info_ptr, kpr4fec_err_inj_cfg_s *cfg)
 * @detail Config RX side DET error injector (before Decoder)
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *cfg:
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_err_inj_cnfg(const phy_info_t* phy_info_ptr, kpr4fec_err_inj_cfg_s* cfg)
{

    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_2, MD_ERR_INJ_MAX_FRAME, cfg->max_frame);

    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1, MD_ERR_INJ_MASK_A_ID, cfg->mask_a_id);
    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1, MD_ERR_INJ_MASK_B_ID, cfg->mask_b_id);

    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_MD_ERR_INJ_MASK_A_0_RT, MD_ERR_INJ_MASK_A_0, cfg->mask_a_0);
    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_MD_ERR_INJ_MASK_A_1_RT, MD_ERR_INJ_MASK_A_1, cfg->mask_a_1);
    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_MD_ERR_INJ_MASK_A_2_RT, MD_ERR_INJ_MASK_A_2, cfg->mask_a_2);
    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_MD_ERR_INJ_MASK_A_3_RT, MD_ERR_INJ_MASK_A_3, cfg->mask_a_3);
    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_MD_ERR_INJ_MASK_A_4_RT, MD_ERR_INJ_MASK_A_4, cfg->mask_a_4);

    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_MD_ERR_INJ_MASK_B_0_RT, MD_ERR_INJ_MASK_B_0, cfg->mask_b_0);
    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_MD_ERR_INJ_MASK_B_1_RT, MD_ERR_INJ_MASK_B_1, cfg->mask_b_1);
    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_MD_ERR_INJ_MASK_B_2_RT, MD_ERR_INJ_MASK_B_2, cfg->mask_b_2);
    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_MD_ERR_INJ_MASK_B_3_RT, MD_ERR_INJ_MASK_B_3, cfg->mask_b_3);
    hsip_wr_field_(phy_info_ptr, KP4_FEC_C_MD_ERR_INJ_MASK_B_4_RT, MD_ERR_INJ_MASK_B_4, cfg->mask_b_4);

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_cnt_get_short (const phy_info_t* phy_info_ptr, kpr4fec_cnt_s *cnt)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *cnt:
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_cnt_get_short(const phy_info_t* phy_info_ptr, kpr4fec_cnt_s* cnt)
{
    uint8_t id;
    uint32_t reglen_id;

    /* DO not have to check 48 bits overflow since kpr4fec_tot_bits_corr_cnt will overflow in 2^48 * 1e4 / (24*60*60*56*1e9) = 580 days assuming it corrects 1e-4 channel */
    /* kpr4fec_tot_frame_cnt will overflow in 2^48 * 5440 / (24*60*60*56*1e9) = 316 days */
    ERR_HSIP(cnt->kpr4fec_tot_frame_cnt.err.err_cntr_lo = (uint16_t)hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_TOT_FRAMES_RCV_LO_RT));
    ERR_HSIP(cnt->kpr4fec_tot_frame_cnt.err.err_cntr_md = (uint16_t)hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_TOT_FRAMES_RCV_MD_RT));
    ERR_HSIP(cnt->kpr4fec_tot_frame_cnt.err.err_cntr_hi = (uint16_t)hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_TOT_FRAMES_RCV_HI_RT));

    ERR_HSIP(cnt->kpr4fec_tot_frame_uncorr_cnt.err.err_cntr_lo = (uint16_t)hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_TOT_FRAMES_UNCORR_LO_RT));
    ERR_HSIP(cnt->kpr4fec_tot_frame_uncorr_cnt.err.err_cntr_md = (uint16_t)hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_TOT_FRAMES_UNCORR_MD_RT));
    ERR_HSIP(cnt->kpr4fec_tot_frame_uncorr_cnt.err.err_cntr_hi = (uint16_t)hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_TOT_FRAMES_UNCORR_HI_RT));

    for (id = 0; id < KP4_FEC_TOT_BITS_CORR_NUM; id++) {
        reglen_id = (REGLEN * 3 * id);
        ERR_HSIP(cnt->kpr4fec_tot_bits_corr_cnt[id].err.err_cntr_lo = (uint16_t)hsip_rd_reg_(phy_info_ptr, (KP4_KR4_FEC_DEC_MD_TOT_BIT0S_CORR_LO_RT - reglen_id)));
        ERR_HSIP(cnt->kpr4fec_tot_bits_corr_cnt[id].err.err_cntr_md = (uint16_t)hsip_rd_reg_(phy_info_ptr, (KP4_KR4_FEC_DEC_MD_TOT_BIT0S_CORR_MD_RT - reglen_id)));
        ERR_HSIP(cnt->kpr4fec_tot_bits_corr_cnt[id].err.err_cntr_hi = (uint16_t)hsip_rd_reg_(phy_info_ptr, (KP4_KR4_FEC_DEC_MD_TOT_BIT0S_CORR_HI_RT - reglen_id)));
    }

    for (id = 0; id < 1; id++) {
        reglen_id = (REGLEN * 3 * id);
        ERR_HSIP(cnt->kpr4fec_tot_frames_err_cnt[id].err.err_cntr_lo = (uint16_t)hsip_rd_reg_(phy_info_ptr, (KP4_KR4_FEC_DEC_MD_TOT_FRAMES_0ERR_LO_RT + reglen_id)));
        ERR_HSIP(cnt->kpr4fec_tot_frames_err_cnt[id].err.err_cntr_md = (uint16_t)hsip_rd_reg_(phy_info_ptr, (KP4_KR4_FEC_DEC_MD_TOT_FRAMES_0ERR_MD_RT + reglen_id)));
        ERR_HSIP(cnt->kpr4fec_tot_frames_err_cnt[id].err.err_cntr_hi = (uint16_t)hsip_rd_reg_(phy_info_ptr, (KP4_KR4_FEC_DEC_MD_TOT_FRAMES_0ERR_HI_RT + reglen_id)));
    }

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_kpr4fec_dec_cnt_get (const phy_info_t* phy_info_ptr, kpr4fec_cnt_s *cnt)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *cnt:
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_cnt_get(const phy_info_t* phy_info_ptr, kpr4fec_cnt_s* cnt)
{
    uint8_t id;
    uint32_t reglen_id;

    /* DO not have to check 48 bits overflow since kpr4fec_tot_bits_corr_cnt will overflow in 2^48 * 1e4 / (24*60*60*56*1e9) = 580 days assuming it corrects 1e-4 channel */
    /* kpr4fec_tot_frame_cnt will overflow in 2^48 * 5440 / (24*60*60*56*1e9) = 316 days */
    ERR_HSIP(cnt->kpr4fec_tot_frame_cnt.err.err_cntr_lo = (uint16_t)hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_TOT_FRAMES_RCV_LO_RT));
    ERR_HSIP(cnt->kpr4fec_tot_frame_cnt.err.err_cntr_md = (uint16_t)hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_TOT_FRAMES_RCV_MD_RT));
    ERR_HSIP(cnt->kpr4fec_tot_frame_cnt.err.err_cntr_hi = (uint16_t)hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_TOT_FRAMES_RCV_HI_RT));

    ERR_HSIP(cnt->kpr4fec_tot_frame_uncorr_cnt.err.err_cntr_lo = (uint16_t)hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_TOT_FRAMES_UNCORR_LO_RT));
    ERR_HSIP(cnt->kpr4fec_tot_frame_uncorr_cnt.err.err_cntr_md = (uint16_t)hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_TOT_FRAMES_UNCORR_MD_RT));
    ERR_HSIP(cnt->kpr4fec_tot_frame_uncorr_cnt.err.err_cntr_hi = (uint16_t)hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_TOT_FRAMES_UNCORR_HI_RT));

    for (id = 0; id < KP4_FEC_TOT_BITS_CORR_NUM; id++) {
        reglen_id = (REGLEN * 3 * id);
        ERR_HSIP(cnt->kpr4fec_tot_bits_corr_cnt[id].err.err_cntr_lo = (uint16_t)hsip_rd_reg_(phy_info_ptr, (KP4_KR4_FEC_DEC_MD_TOT_BIT0S_CORR_LO_RT - reglen_id)));
        ERR_HSIP(cnt->kpr4fec_tot_bits_corr_cnt[id].err.err_cntr_md = (uint16_t)hsip_rd_reg_(phy_info_ptr, (KP4_KR4_FEC_DEC_MD_TOT_BIT0S_CORR_MD_RT - reglen_id)));
        ERR_HSIP(cnt->kpr4fec_tot_bits_corr_cnt[id].err.err_cntr_hi = (uint16_t)hsip_rd_reg_(phy_info_ptr, (KP4_KR4_FEC_DEC_MD_TOT_BIT0S_CORR_HI_RT - reglen_id)));
    }

    for (id = 0; id < KP4_FEC_TOT_FRAMES_ERR_NUM; id++) {
        reglen_id = (REGLEN * 3 * id);
        ERR_HSIP(cnt->kpr4fec_tot_frames_err_cnt[id].err.err_cntr_lo = (uint16_t)hsip_rd_reg_(phy_info_ptr, (KP4_KR4_FEC_DEC_MD_TOT_FRAMES_0ERR_LO_RT + reglen_id)));
        ERR_HSIP(cnt->kpr4fec_tot_frames_err_cnt[id].err.err_cntr_md = (uint16_t)hsip_rd_reg_(phy_info_ptr, (KP4_KR4_FEC_DEC_MD_TOT_FRAMES_0ERR_MD_RT + reglen_id)));
        ERR_HSIP(cnt->kpr4fec_tot_frames_err_cnt[id].err.err_cntr_hi = (uint16_t)hsip_rd_reg_(phy_info_ptr, (KP4_KR4_FEC_DEC_MD_TOT_FRAMES_0ERR_HI_RT + reglen_id)));
    }

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_ieee_cnt_get (const phy_info_t* phy_info_ptr, kpr4fec_ieee_cnt_s *cnt)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *cnt:
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_ieee_cnt_get(const phy_info_t* phy_info_ptr, kpr4fec_ieee_cnt_s* cnt)
{
    uint32_t low, high;

    ERR_HSIP(low  = hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_IEEE_FEC_CORRECTED_CW_COUNTER_LO_SP));
    ERR_HSIP(high = hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_IEEE_FEC_CORRECTED_CW_COUNTER_HI_SP));
    cnt->kpr4fec_ieee_corr_cnt = (high << 16) | low;

    ERR_HSIP(low  = hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_IEEE_FEC_UNCORRECTED_CW_COUNTER_LO_SP));
    ERR_HSIP(high = hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_IEEE_FEC_UNCORRECTED_CW_COUNTER_HI_SP));
    cnt->kpr4fec_ieee_uncorr_cnt = (high << 16) | low;

    ERR_HSIP(low  = hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_IEEE_FEC_SYMBOL_ERROR_COUNTER_LO_FLN0_SP));
    ERR_HSIP(high = hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_IEEE_FEC_SYMBOL_ERROR_COUNTER_HI_FLN0_SP));
    cnt->kpr4fec_ieee_symbols_corr_cnt[0] = (high << 16) | low;

    ERR_HSIP(low  = hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_IEEE_FEC_SYMBOL_ERROR_COUNTER_LO_FLN1_SP));
    ERR_HSIP(high = hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_IEEE_FEC_SYMBOL_ERROR_COUNTER_HI_FLN1_SP));
    cnt->kpr4fec_ieee_symbols_corr_cnt[1] = (high << 16) | low;

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_kpr4fec_dec_ieee_kp4_dec_ctrl_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_dec_ctrl)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *ieee_kp4_dec_ctrl:
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_ieee_kp4_dec_ctrl_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_dec_ctrl)
{
    ERR_HSIP(*ieee_kp4_dec_ctrl = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_IEEE_KP4_DEC_CTRL));
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_ieee_kp4_stat_ctrl_get(const phy_info_t* phy_info_ptr, uint16_t *ieee_kp4_stat_ctrl)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *ieee_kp4_stat_ctrl:
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_ieee_kp4_stat_ctrl_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_stat_ctrl)
{
    ERR_HSIP(*ieee_kp4_stat_ctrl = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_IEEE_KP4_STAT_CTRL));
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_ieee_fec_lane_mapping_get(const phy_info_t* phy_info_ptr, uint16_t *ieee_fec_lane_mapping)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *ieee_fec_lane_mapping:
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_ieee_fec_lane_mapping_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_fec_lane_mapping)
{
    ERR_HSIP(*ieee_fec_lane_mapping = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_IEEE_FEC_LANE_MAPPING)); 

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_kpr4fec_dec_modes_stat_get (const phy_info_t* phy_info_ptr, kpr4fec_modes_sts_s* modes_sts)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[out] *modes_sts: modes config 
 * @param[in] phy_info_ptr:  phy_info pointer; using FEC_DEC_TOP base address
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_modes_stat_get (const phy_info_t* phy_info_ptr, kpr4fec_modes_sts_s* modes_sts)
{
    uint16_t rdata, rdata1;

    memset((void*)modes_sts, 0, sizeof(kpr4fec_modes_sts_s));

    ERR_HSIP(rdata  = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG));
    if (rdata & FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN0_RS544_FEC_EN_MASK)   modes_sts->mode_ln0_rs544_fec_en      = TRUE;
    if (rdata & FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN1_RS544_FEC_EN_MASK)   modes_sts->mode_ln1_rs544_fec_en      = TRUE;
    if (rdata & FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN2_RS544_FEC_EN_MASK)   modes_sts->mode_ln2_rs544_fec_en      = TRUE;
    if (rdata & FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN3_RS544_FEC_EN_MASK)   modes_sts->mode_ln3_rs544_fec_en      = TRUE;

    if (rdata & FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN0_RS528_FEC_EN_MASK)   modes_sts->mode_ln0_rs528_fec_en      = TRUE;
    if (rdata & FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN1_RS528_FEC_EN_MASK)   modes_sts->mode_ln1_rs528_fec_en      = TRUE;
    if (rdata & FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN2_RS528_FEC_EN_MASK)   modes_sts->mode_ln2_rs528_fec_en      = TRUE;
    if (rdata & FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN3_RS528_FEC_EN_MASK)   modes_sts->mode_ln3_rs528_fec_en      = TRUE;

    ERR_HSIP(rdata  = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG));
    ERR_HSIP(rdata1 = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG));
    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_200G_8LN_0_MASK)       modes_sts->mode_200g_8ln_0          =  TRUE;
    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_200G_4LN_0_MASK)          modes_sts->mode_200g_4ln_0          =  TRUE;

    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_100G_4LN_0_MASK)          modes_sts->mode_100g_4ln_0          =  TRUE;
    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_100G_2LN_0_MASK)          modes_sts->mode_100g_2ln_0          =  TRUE;
    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_100G_2LN_2_MASK)          modes_sts->mode_100g_2ln_2          =  TRUE;
    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_100G_4LN_4_M3D_MASK)   modes_sts->mode_100g_4ln_4_m3d      =  TRUE;

    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_2LN_0_MASK)           modes_sts->mode_50g_2ln_0           =  TRUE;
    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_2LN_2_MASK)           modes_sts->mode_50g_2ln_2           =  TRUE;
    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_50G_2LN_2_M4D_MASK)    modes_sts->mode_50g_2ln_2_m4d       =  TRUE;
    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_50G_2LN_4_M4D_MASK)    modes_sts->mode_50g_2ln_4_m4d       =  TRUE;
    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_50G_2LN_6_M4D_MASK)    modes_sts->mode_50g_2ln_6_m4d       =  TRUE;

    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_1LN_0_MASK)           modes_sts->mode_50g_1ln_0           =  TRUE;
    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_1LN_1_MASK)           modes_sts->mode_50g_1ln_1           =  TRUE;
    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_1LN_2_MASK)           modes_sts->mode_50g_1ln_2           =  TRUE;
    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_1LN_3_MASK)           modes_sts->mode_50g_1ln_3           =  TRUE;

    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_25G_1LN_0_MASK)           modes_sts->mode_25g_1ln_0           =  TRUE;
    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_25G_1LN_1_MASK)           modes_sts->mode_25g_1ln_1           =  TRUE;
    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_25G_1LN_2_MASK)           modes_sts->mode_25g_1ln_2           =  TRUE;
    if (rdata & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_25G_1LN_3_MASK)           modes_sts->mode_25g_1ln_3           =  TRUE;

    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_DEC_FWD_0_MASK)         modes_sts->mode_ln0_dec_fwd_en      = TRUE;
    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_DEC_FWD_1_MASK)         modes_sts->mode_ln1_dec_fwd_en      = TRUE;
    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_DEC_FWD_2_MASK)         modes_sts->mode_ln2_dec_fwd_en      = TRUE;
    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_DEC_FWD_3_MASK)         modes_sts->mode_ln3_dec_fwd_en      = TRUE;

    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_BERLINETTA_MODE_0_MASK) modes_sts->mode_ln0_berlinetta_mode = TRUE;
    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_BERLINETTA_MODE_1_MASK) modes_sts->mode_ln1_berlinetta_mode = TRUE;
    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_BERLINETTA_MODE_2_MASK) modes_sts->mode_ln2_berlinetta_mode = TRUE;
    if (rdata1 & FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_BERLINETTA_MODE_3_MASK) modes_sts->mode_ln3_berlinetta_mode = TRUE;

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_igbox_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky, uint8_t fec_bndl, uint8_t func_mode)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] *am_lolock_sticky:
 * @param[in] *am_lock:
 * @param[in] phy_info_ptr:  phy_info pointer; use FEC_DEC_TOP for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_igbox_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky, uint8_t fec_bndl, uint8_t func_mode) 
{
    uint16_t rdata = 0;

    if (fec_bndl>=4) {    /* invalid input */
        *igbox_clsn_sticky = 0xFF;
        return RR_ERROR_WRONG_INPUT_VALUE;
    }
    if ((func_mode != KP4_MODE_200G) && (func_mode != KP4_MODE_100G) && (func_mode != KP4_MODE_50G) && (func_mode != KP4_MODE_25G)) {
        *igbox_clsn_sticky = 0x0;
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }


    switch (func_mode) {
        case KP4_MODE_200G:
            ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IGBOX_8LN_STATUS_REG));
            *igbox_clsn_sticky = 
                ((rdata & 0x3)?0x1:0) | ((rdata & 0xC)?0x2:0) | ((rdata & 0x30)?0x4:0) | ((rdata & 0xC0)?0x8:0) |
                ((rdata & 0x300)?0x10:0) | ((rdata & 0xC00)?0x20:0) | ((rdata & 0x3000)?0x40:0) | ((rdata & 0xC000)?0x80:0);
            break;
        case KP4_MODE_100G:
            switch (fec_bndl) {
                case 0:
                    ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IGBOX_4LN_STATUS_REG));
                    break;
                case 2:
                    ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IGBOX_4LN_1_STATUS_REG));
                    break;
            }
            *igbox_clsn_sticky = ((rdata & 0x3)?0x1:0) | ((rdata & 0xC)?0x2:0) | ((rdata & 0x30)?0x4:0) | ((rdata & 0xC0)?0x8:0);
            break;
        case KP4_MODE_50G:
            switch (fec_bndl) {
                case 0:
                    ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IGBOX_2LN_0_STATUS_REG));
                    break;
                case 1:
                    ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IGBOX_2LN_1_STATUS_REG));
                    break;
                case 2:
                    ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IGBOX_2LN_2_STATUS_REG));
                    break;
                case 3:
                    ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IGBOX_2LN_3_STATUS_REG));
                    break;
            }
            *igbox_clsn_sticky = ((rdata & 0x3)?0x1:0) | ((rdata & 0xC)?0x2:0);
            break;
        default:    /* KP4_MODE_25G */
            switch (fec_bndl) {
                case 0:
                    ERR_HSIP(rdata = ((uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IGBOX_0_STATUS_REG)));
                    break;
                case 1:
                    ERR_HSIP(rdata = ((uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IGBOX_1_STATUS_REG)));
                    break;
                case 2:
                    ERR_HSIP(rdata = ((uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IGBOX_2_STATUS_REG)));
                    break;
                case 3:
                    ERR_HSIP(rdata = ((uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IGBOX_3_STATUS_REG)));
                    break;
            }
            *igbox_clsn_sticky = ((rdata & 0x3)?0x1:0);
            break;
    }
    return RR_SUCCESS;
}

/**
 * @brief       plp_millenio_kpr4fec_dec_am_lolock_stat_sticky_get (const phy_info_t* phy_info_ptr, kpr4fec_modes_sts_s* modes_sts, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t* fec_am_lolock_stat) 
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure; QUAD_SLV01_TOP base address
 * @param[in]   modes_sts: modes config
 * @param[in]   fec_bndl: port entry
 * @param[in]   egr0_igr1: side information
 * @param[out]  fec_am_lolock_stat: collision status indication (valid bits 0..7). 1 : Collision occured 0 : No collision.
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_kpr4fec_dec_am_lolock_stat_sticky_get (const phy_info_t* phy_info_ptr, kpr4fec_modes_sts_s* modes_sts, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t* fec_am_lolock_stat) 
{
    uint8_t fec_am_lolock, bndl_lolock = 0xFF;

    if (!egr0_igr1) {
        ERR_HSIP(fec_am_lolock = (uint8_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_CL_FEC_DEC_AM_LOCK_UNLOCK_IRQ_STS_REG_IRQ_INT));
    } else {
        ERR_HSIP(fec_am_lolock = (uint8_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_LI_FEC_DEC_AM_LOCK_UNLOCK_IRQ_STS_REG_IRQ_INT));
    } 

    /* bundled am_lolock status */
    switch (fec_bndl) {
        case 0: /* BNDL_0 */
            bndl_lolock = 
                (modes_sts->mode_200g_8ln_0 || modes_sts->mode_200g_4ln_0) ? (fec_am_lolock & 0xFF) :
                (modes_sts->mode_100g_4ln_0 || modes_sts->mode_100g_2ln_0) ? (fec_am_lolock & 0xF ) :
                (modes_sts->mode_50g_2ln_0  || modes_sts->mode_50g_1ln_0 ) ? (fec_am_lolock & 0x3 ) :
                (                              modes_sts->mode_25g_1ln_0 ) ? (fec_am_lolock & 0x1 ) : 0x0;
            break;
        case 1: /* BNDL_1 */
            bndl_lolock = 
                (modes_sts->mode_50g_2ln_2_m4d  || modes_sts->mode_50g_1ln_1 ) ? (fec_am_lolock & 0xC ) :
                (                                  modes_sts->mode_25g_1ln_1 ) ? (fec_am_lolock & 0x4 ) : 0x0;
            break;
        case 2: /* BNDL_2 */
            bndl_lolock = 
                (modes_sts->mode_100g_4ln_4_m3d || modes_sts->mode_100g_2ln_2                              ) ? (fec_am_lolock & 0xF0 ) :
                (modes_sts->mode_50g_2ln_4_m4d  || modes_sts->mode_50g_2ln_2  || modes_sts->mode_50g_1ln_2 ) ? (fec_am_lolock & 0x30 ) :
                (                                                                modes_sts->mode_25g_1ln_2 ) ? (fec_am_lolock & 0x10 ) : 0x0;
            break;
        case 3: /* BNDL_3 */
            bndl_lolock = 
                (modes_sts->mode_50g_2ln_6_m4d  || modes_sts->mode_50g_1ln_3 ) ? (fec_am_lolock & 0xC0 ) :
                (                                  modes_sts->mode_25g_1ln_3 ) ? (fec_am_lolock & 0x40 ) : 0x0;
            break;
    }

    *fec_am_lolock_stat = (bndl_lolock)>>(2*fec_bndl);
    plp_millenio_kpr4fec_dec_am_lolock_stat_sticky_clr (phy_info_ptr, egr0_igr1, bndl_lolock);    /* clearing sticky */

    return RR_SUCCESS;
}


/**
 * @brief       plp_millenio_kpr4fec_dec_am_lolock_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t egr0_igr1, uint8_t fec_am_lolock_stat) 
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure; QUAD_SLV01_TOP base address
 * @param[in]   port_entry_ptr: port entry
 * @param[in]   egr0_igr1: side information
 * @param[in]   fec_am_lolock_stat: valid bits 0..7; when set to 1; it would clear the irq; otherwise no processing
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_kpr4fec_dec_am_lolock_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t egr0_igr1, uint8_t fec_am_lolock_stat) 
{
    if (fec_am_lolock_stat) {
        if (!egr0_igr1) {
            hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_CL_FEC_DEC_AM_LOCK_UNLOCK_IRQ_STS_REG_IRQ_INT, fec_am_lolock_stat);
        } else {
            hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_LI_FEC_DEC_AM_LOCK_UNLOCK_IRQ_STS_REG_IRQ_INT, fec_am_lolock_stat);
        } 
    }

    return RR_SUCCESS;
}

/**
 * @brief       plp_millenio_kpr4fec_dec_dgbox_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, boolean* fec_am_lolock_stat) 
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure; QUAD_SLV01_TOP base address
 * @param[in]   fec_bndl: port entry
 * @param[in]   egr0_igr1: side information
 * @param[out]  fec_dgbox_clsn_stat: 1 : Collision occured 0 : No collision.
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_kpr4fec_dec_dgbox_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, boolean* fec_dgbox_clsn_stat)
{
    uint16_t rdata;
    uint8_t bndl_clsn;

    if (!egr0_igr1) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_CL_FEC_DEC_DGBOX_IRQ_STS_REG_IRQ_INT));
        bndl_clsn = (rdata & 0xF) | ((rdata & 0xF0)>>4);
    } else {
        ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_LI_FEC_DEC_GBOX_IRQ_STS_REG_IRQ_INT));
        bndl_clsn = ((rdata & 0xF00)>>8) | ((rdata & 0xF000)>>12);
    } 

    *fec_dgbox_clsn_stat = (bndl_clsn & msbmask(fec_bndl)) ? TRUE : FALSE;
    plp_millenio_kpr4fec_dec_dgbox_stat_sticky_clr (phy_info_ptr, fec_bndl, egr0_igr1, *fec_dgbox_clsn_stat);    /* clearing sticky */

    return RR_SUCCESS;
}

/**
 * @brief       plp_millenio_kpr4fec_dec_dgbox_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, boolean fec_am_lolock_stat) 
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure; QUAD_SLV01_TOP base address
 * @param[in]   fec_bndl: port entry
 * @param[in]   egr0_igr1: side information
 * @param[out]  fec_dgbox_clsn_stat: 1 : Collision occured 0 : No collision.
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_kpr4fec_dec_dgbox_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, boolean fec_dgbox_clsn_stat)
{
    uint16_t rdata;
    uint8_t bndl_clsn = (fec_dgbox_clsn_stat) ? msbmask(fec_bndl) : 0;

    if (!egr0_igr1) {
        rdata = ((uint16_t)bndl_clsn) | ((uint16_t)bndl_clsn)<<4;
        hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_CL_FEC_DEC_DGBOX_IRQ_STS_REG_IRQ_INT, rdata);
    } else {
        rdata = ((uint16_t)bndl_clsn)<<8 | ((uint16_t)bndl_clsn)<<12;
        hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_LI_FEC_DEC_GBOX_IRQ_STS_REG_IRQ_INT, rdata);
    } 

    return RR_SUCCESS;
}

/**
 * @brief       plp_millenio_kpr4fec_dec_hiser_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, boolean* fec_hiser_stat) 
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure; QUAD_SLV01_TOP base address
 * @param[in]   fec_bndl: port entry
 * @param[in]   egr0_igr1: side information
 * @param[out]  fec_hiser_stat: 
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_kpr4fec_dec_hiser_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, boolean* fec_hiser_stat)
{
    uint16_t rdata;

    if (!egr0_igr1) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_CL_XDEC_ERR_IRQ_STS_REG_IRQ_INT));
    } else {
        ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_LI_XDEC_ERR_IRQ_STS_REG_IRQ_INT));
    } 

    *fec_hiser_stat = (rdata & 0xF00 & msbmask(fec_bndl+8)) ? TRUE : FALSE;
    plp_millenio_kpr4fec_dec_hiser_stat_sticky_clr (phy_info_ptr, fec_bndl, egr0_igr1, *fec_hiser_stat);    /* clearing sticky */

    return RR_SUCCESS;
}

/**
 * @brief       plp_millenio_kpr4fec_dec_hiser_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, boolean fec_hiser_stat) 
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure; QUAD_SLV01_TOP base address
 * @param[in]   fec_bndl: port entry
 * @param[in]   egr0_igr1: side information
 * @param[out]  fec_hiser_stat: 
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_kpr4fec_dec_hiser_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, boolean fec_hiser_stat)
{
    uint16_t rdata = (fec_hiser_stat) ? msbmask(fec_bndl+8) : 0;

    if (!egr0_igr1) {
        hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_CL_XDEC_ERR_IRQ_STS_REG_IRQ_INT, rdata);
    } else {
        hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_LI_XDEC_ERR_IRQ_STS_REG_IRQ_INT, rdata);
    } 

    return RR_SUCCESS;
}

/**
 * @brief       plp_millenio_kpr4fec_dec_xdec_err_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, boolean* fec_xdec_err_stat) 
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure; QUAD_SLV01_TOP base address
 * @param[in]   fec_bndl: port entry
 * @param[in]   egr0_igr1: side information
 * @param[out]  fec_xdec_err_stat: 
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_kpr4fec_dec_xdec_err_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, boolean* fec_xdec_err_stat)
{
    uint16_t rdata;

    if (!egr0_igr1) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_CL_XDEC_ERR_IRQ_STS_REG_IRQ_INT));
    } else {
        ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_LI_XDEC_ERR_IRQ_STS_REG_IRQ_INT));
    } 

    *fec_xdec_err_stat = (rdata & 0xF0 & msbmask(fec_bndl+4)) ? TRUE : FALSE;
    plp_millenio_kpr4fec_dec_xdec_err_stat_sticky_clr (phy_info_ptr, fec_bndl, egr0_igr1, *fec_xdec_err_stat);    /* clearing sticky */

    return RR_SUCCESS;
}

/**
 * @brief       plp_millenio_kpr4fec_dec_xdec_err_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, boolean fec_xdec_err_stat) 
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure; QUAD_SLV01_TOP base address
 * @param[in]   fec_bndl: port entry
 * @param[in]   egr0_igr1: side information
 * @param[out]  fec_xdec_err_stat: 
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_kpr4fec_dec_xdec_err_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, boolean fec_xdec_err_stat)
{
    uint16_t rdata = (fec_xdec_err_stat) ? msbmask(fec_bndl+4) : 0;

    if (!egr0_igr1) {
        hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_CL_XDEC_ERR_IRQ_STS_REG_IRQ_INT, rdata);
    } else {
        hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_LI_XDEC_ERR_IRQ_STS_REG_IRQ_INT, rdata);
    } 

    return RR_SUCCESS;
}

/**
 * @brief       plp_millenio_kpr4fec_dec_link_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_quad, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t* link_sticky_ptr) 
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure; OCTAL_TOP base address
 * @param[in]   fec_quad: quad index for selected PORT for FEC_DEC instance
 * @param[in]   fec_bndl: bndl index for selected PORT within FEC_DEC block
 * @param[in]   egr0_igr1: side information
 * @param[out]  link_sticky_ptr: pointer to link-up sticky status (0: link down; 1: link up)
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_kpr4fec_dec_link_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_quad, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t* link_sticky_ptr)
{
    uint16_t rdata;
    uint32_t reg_addr;

    if (!egr0_igr1) {
        reg_addr = GP_EGR_FECDEC_LOLOCK_IRQ_STAT;
    } else {
        reg_addr = GP_IGR_FECDEC_LOLOCK_IRQ_STAT;
    } 
    ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, reg_addr));

    rdata = (fec_quad) ? (rdata & 0xF00 & msbmask(fec_bndl+8)) : (rdata & 0xF & msbmask(fec_bndl));
    *link_sticky_ptr = (rdata) ? 0 : 1;
    plp_millenio_kpr4fec_dec_link_stat_sticky_clr (phy_info_ptr, fec_quad, fec_bndl, egr0_igr1, *link_sticky_ptr);    /* clearing sticky */

    return RR_SUCCESS;
}

/**
 * @brief       plp_millenio_kpr4fec_dec_link_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_quad, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t link_sticky) 
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure; OCTAL_TOP base address
 * @param[in]   fec_quad: quad index for selected PORT for FEC_DEC instance
 * @param[in]   fec_bndl: bndl index for selected PORT within FEC_DEC block
 * @param[in]   egr0_igr1: side information
 * @param[in]   link_sticky: link-up sticky status (0: link down; 1: link up)
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_kpr4fec_dec_link_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_quad, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t link_sticky)
{
    uint16_t wdata;
    uint32_t reg_addr;

    if (!link_sticky) {
        wdata = (fec_quad) ? msbmask(fec_bndl+8) : msbmask(fec_bndl);
        if (!egr0_igr1) {
            reg_addr = GP_EGR_FECDEC_LOLOCK_IRQ_CLR_CTRL;
        } else { 
            reg_addr = GP_IGR_FECDEC_LOLOCK_IRQ_CLR_CTRL;
        } 
        hsip_wr_reg_(phy_info_ptr, reg_addr, wdata);
    }

    return RR_SUCCESS;

}

/**
 * @brief       plp_millenio_kpr4fec_dec_link_stat_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t* link_stat) 
 * @details     
 * @property    
 * @public  
 * @private 
 * @example 
 *
 * @param[in]   phy_info_ptr: Pointer to base address structure; OCTAL_TOP base address
 * @param[in]   fec_bndl: fec bundle
 * @param[out]  link_sticky: 
 * @return      return_result_t: ENUM return status code as success/warning/error 
 **/
return_result_t plp_millenio_kpr4fec_dec_link_stat_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t* link_stat)
{
    uint16_t rdata;
    ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_FHDLR_STATUS_3_REG));
    *link_stat = (rdata & 0xF & msbmask(fec_bndl)) ? 0 : 1;

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_ieee_kp4_dec_ctrl_200g_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_dec_ctrl)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address use FEC_DEC_TOP base address
 * @param[in] *ieee_kp4_dec_ctrl:
 * @param[in] phy_info_ptr:  phy_info pointer; use FEC_DEC_TOP for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_ieee_kp4_dec_ctrl_200g_get (const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_dec_ctrl)
{
    ERR_HSIP(*ieee_kp4_dec_ctrl = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IEEE_200G_PCS_FEC_CONTROL_REG));
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_ieee_kp4_stat_ctrl_200g_get(const phy_info_t* phy_info_ptr, uint16_t *ieee_kp4_stat_ctrl)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address use FEC_DEC_TOP base address
 * @param[in] *ieee_kp4_stat_ctrl:
 * @param[in] phy_info_ptr:  phy_info pointer; use FEC_DEC_TOP for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_ieee_kp4_stat_ctrl_200g_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_stat_ctrl)
{
    ERR_HSIP(*ieee_kp4_stat_ctrl = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IEEE_200G_PCS_FEC_STATUS_REG));
    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_ieee_pcs_lane_mapping_200g_get(const phy_info_t* phy_info_ptr, uint16_t *ieee_pcs_lane_mapping)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address use FEC_DEC_TOP base address
 * @param[in] *ieee_fec_lane_mapping: <n>.[2:0]->lane_mapping
 * @param[in] phy_info_ptr:  phy_info pointer; use FEC_DEC_TOP for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_ieee_pcs_lane_mapping_200g_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_pcs_lane_mapping)
{
    ERR_HSIP(*(ieee_pcs_lane_mapping+0) = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IEEE_200G_PCS_LANE_0_MAPPING_REG));
    ERR_HSIP(*(ieee_pcs_lane_mapping+1) = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IEEE_200G_PCS_LANE_1_MAPPING_REG));
    ERR_HSIP(*(ieee_pcs_lane_mapping+2) = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IEEE_200G_PCS_LANE_2_MAPPING_REG));
    ERR_HSIP(*(ieee_pcs_lane_mapping+3) = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IEEE_200G_PCS_LANE_3_MAPPING_REG));
    ERR_HSIP(*(ieee_pcs_lane_mapping+4) = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IEEE_200G_PCS_LANE_4_MAPPING_REG));
    ERR_HSIP(*(ieee_pcs_lane_mapping+5) = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IEEE_200G_PCS_LANE_5_MAPPING_REG));
    ERR_HSIP(*(ieee_pcs_lane_mapping+6) = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IEEE_200G_PCS_LANE_6_MAPPING_REG));
    ERR_HSIP(*(ieee_pcs_lane_mapping+7) = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IEEE_200G_PCS_LANE_7_MAPPING_REG));

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_ieee_pcs_align_stat1_200g_get (const phy_info_t* phy_info_ptr, uint16_t* ieee_pcs_align_stat1)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address use FEC_DEC_TOP base address
 * @param[in] *ieee_pcs_align_stat1: 12->pcs lane align
 * @param[in] phy_info_ptr:  phy_info pointer; use FEC_DEC_TOP for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_ieee_pcs_align_stat1_200g_get (const phy_info_t* phy_info_ptr, uint16_t* ieee_pcs_align_stat1)
{
    ERR_HSIP(*ieee_pcs_align_stat1 = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IEEE_200G_PCS_ALIGNMENT_STATUS_1_REG));

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_kpr4fec_dec_ieee_pcs_align_stat3_200g_get (const phy_info_t* phy_info_ptr, uint16_t* ieee_pcs_align_stat3)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address use FEC_DEC_TOP base address
 * @param[in] *ieee_fec_lane_mapping: 0..7->lane_aligned
 * @param[in] phy_info_ptr:  phy_info pointer; use FEC_DEC_TOP for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_ieee_pcs_align_stat3_200g_get (const phy_info_t* phy_info_ptr, uint16_t* ieee_pcs_align_stat3)
{
    ERR_HSIP(*ieee_pcs_align_stat3 = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_IEEE_200G_PCS_ALIGNMENT_STATUS_3_REG));

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_kpr4fec_dec_ovrd_dec_fwd_set (const phy_info_t* phy_info_ptr, uint8_t chnl_type, uint8_t ovrd_en, uint8_t ovrd_val)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address use FEC_DEC_TOP base address
 * @param[in] chnl_type: fec bndl mask (bits 0..3) for dec_fwd config 
 * @param[in] ovrd_en: enable(1) or disable(0) for override enable for dec_fwd config 
 * @param[in] ovrd_val: value 0 or 1 as override for dec_fwd config 
 * @param[in] phy_info_ptr:  phy_info pointer; use FEC_DEC_TOP for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_ovrd_dec_fwd_set (const phy_info_t* phy_info_ptr, uint8_t chnl_type, uint8_t ovrd_en, uint8_t ovrd_val)
{
    uint16_t wmask, wdata, rdata;

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG));
    rdata = (rdata & 0xF000)>>4;   /* DEC_FWD status 15..12 */
    wmask = 0xF00;  /* OVR_DEC_FEC oval 11..8 */
    wdata = (((uint16_t)chnl_type) << 8);
    wdata = (!ovrd_val) ? (rdata & ~(wdata)) : (rdata | wdata);  /* writing ~enable for bndl */
    wdata = (ovrd_en) ? wdata: 0;
    hsip_wr_fields(phy_info_ptr, FEC_DEC_TOP_FECDEC_CFG_REG, wmask, wdata);
    hsip_wr_field_(phy_info_ptr, FEC_DEC_TOP_CFG_OVR_ENABLE_REG, OVR_EN_CFG_DEC_FWD, (ovrd_en)?1:0);

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_kpr4fec_enc_ovrd_dec_fwd_set (const phy_info_t* phy_info_ptr, uint8_t chnl_type, uint8_t ovrd_en, uint8_t ovrd_val)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address use FEC_ENC_TOP base address
 * @param[in] chnl_type: fec bndl mask (bits 0..3) for dec_fwd config 
 * @param[in] ovrd_en: enable(1) or disable(0) for override enable for dec_fwd config 
 * @param[in] ovrd_val: value 0 or 1 as override for dec_fwd config 
 * @param[in] phy_info_ptr:  phy_info pointer; use FEC_ENC_TOP for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_enc_ovrd_dec_fwd_set (const phy_info_t* phy_info_ptr, uint8_t chnl_type, uint8_t ovrd_en, uint8_t ovrd_val)
{
    uint16_t wmask, wdata, rdata;

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_STAT));
    rdata = (rdata & 0xF00);   /* DEC_FWD status 11..8 */
    wmask = 0xF00;  /* OVR_DEC_FEC oval 11..8 */
    wdata = (((uint16_t)chnl_type) << 8);
    wdata = (!ovrd_val) ? (rdata & ~(wdata)) : (rdata | wdata);  /* writing ~enable for bndl */
    wdata = (ovrd_en) ? wdata : 0;
    hsip_wr_fields(phy_info_ptr, FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_MODE, wmask, wdata);
    hsip_wr_field_(phy_info_ptr, FEC_ENC_TOP_KP4_ENC_OVR_CFG_CTRL, OVR_EN_CFG_DEC_FWD, (ovrd_en)?1:0);

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_portcfg_get_fec_dec_fwd_cfg (const phy_info_t* phy_info_ptr, uint8_t chnl_type, uint8_t ovrd_en, uint8_t ovrd_val)
 * @detail get config function for fec_dec_fwd on egress/ingress path
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: device base address use PENCFG_REGS base address; MUST use only line-side lane_mask
 * @param[in] egr0_igr1: to identify dec_fwd status for egress (0) or ingress (1) path
 * @param[out] dec_fwd_en_ptr: output status for fec_dec_fwd for given lane_mask
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_portcfg_get_fec_dec_fwd_cfg (const phy_info_t* phy_info_ptr, uint8_t egr0_igr1, uint8_t* dec_fwd_en_ptr)
{
    uint16_t rdata;
    uint16_t lane_mask = phy_info_ptr->lane_mask;   /* should be line-side lane_mask */

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, PENCFG_PORT_FEC_PATH_CNFG_REGISTER));

    if (egr0_igr1) {    /* ingress */
        *dec_fwd_en_ptr = (uint8_t) ((rdata >> 8) & lane_mask);
    } else {    /* egress */
        *dec_fwd_en_ptr = (uint8_t) ((rdata & 0xFF) & lane_mask);
    }

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_portcfg_set_fec_dec_fwd_cfg (const phy_info_t* phy_info_ptr, capi_direction_t direction, uint8_t enable )
 * @detail get config function for fec_dec_fwd on egress/ingress path
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: phy_info_t pointer
 * @param[in] direction: to identify direction (Egress/Ingress/Both)
 * @param[out] enable:  1 = Enable; 0 = Disable
 * @return return_result_t: returns result code
 */

return_result_t  plp_millenio_portcfg_set_fec_dec_fwd_cfg(const phy_info_t* phy_info_ptr, capi_direction_t direction, uint8_t enable)
{
    capi_phy_info_t   capi_phy;
    return_result_t   ret_code = RR_SUCCESS;
    uint16_t          mask = 0;
    uint16_t          rdata = 0;

    plp_millenio_util_memcpy((void*)&capi_phy, (void*)phy_info_ptr, sizeof(phy_info_t));
    capi_phy.base_addr = PENCFG_REGS;

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(&capi_phy, PENCFG_PORT_FEC_PATH_CNFG_REGISTER));
    switch (direction) {
        case DIR_EGRESS: /* EGR */
            PRINT_DIAG_OUT(("DIR_EGRESS: "));
            mask = (capi_phy.lane_mask);   /* LSB 8-bits */
            break;
        case DIR_INGRESS: /* IGR */
            PRINT_DIAG_OUT(("DIR_INGRESS: "));
            mask = (capi_phy.lane_mask << 8);    /* MSB 8-bits */
            break;
        case DIR_BOTH:
            return RR_ERROR_WRONG_INPUT_VALUE;

    }

    if (enable) {
        PRINT_DIAG_OUT(("Decode forward Enable\n"));
        rdata |= mask; 
    } else {    /* disable */
        PRINT_DIAG_OUT(("Decode forward Disable\n"));
        rdata &= ~mask;
    }

    hsip_wr_reg_(&capi_phy, PENCFG_PORT_FEC_PATH_CNFG_REGISTER, rdata);
    hsip_wr_field_(&capi_phy, PENCFG_PORT_EN_CNFG0_REGISTER, PORT_CONFIG_UPDATE_P, 0x1); /* Self clear config bit */

    return ret_code; 
}

/**
 * @brief  plp_millenio_chiptop_get_fec_dec_fwd_cfg (const phy_info_t* phy_info_ptr, uint8_t chnl_type, uint8_t ovrd_en, uint8_t ovrd_val)
 * @detail get config function for shadow fec_dec_fwd on egress/ingress path
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr: device base address use PENCFG_REGS base address; MUST use only line-side lane_mask
 * @param[in] egr0_igr1: to identify dec_fwd status for egress (0) or ingress (1) path
 * @param[out] dec_fwd_en_ptr: output status for fec_dec_fwd for given lane_mask
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chiptop_get_fec_dec_fwd_cfg (const phy_info_t* phy_info_ptr, uint8_t egr0_igr1, uint8_t* dec_fwd_en_ptr)
{
    port_fec_path_cnfg_t fec_path_cnfg;
    uint16_t lane_mask = phy_info_ptr->lane_mask;   /* should be line-side lane_mask */

    ERR_HSIP(fec_path_cnfg.words = (uint16_t) hsip_rd_reg_(phy_info_ptr, CHIP_TOP_PORT_FEC_PATH_CNFG_REG));

    *dec_fwd_en_ptr = (!egr0_igr1) ? fec_path_cnfg.fields.egr_rsfec_dec_fwd_en : fec_path_cnfg.fields.igr_rsfec_dec_fwd_en;
    *dec_fwd_en_ptr &= lane_mask;

    return RR_SUCCESS;
}

