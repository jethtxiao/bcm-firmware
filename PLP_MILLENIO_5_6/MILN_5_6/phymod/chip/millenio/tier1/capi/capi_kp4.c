/**
 *
 * @file    capi_kp4.c
 * @author  Firmware Team
 * @date    02/01/2017
 * @version 0.2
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

#include "access.h"
#include "millenio2_regs_public.h"
#include "capi.h"
#include "capi_log.h"
#include "capi_platform_adaptor.h"
#include "chal_wrapper.h"
#include "blackhawk_millenio_functions.h"
#include "blackhawk_millenio_internal.h"
#include "chal_kp4_fec.h"
#include "capi_kp4.h"

#define CAPI_KP4_DISPLAY(display, format, ...)  do {\
    if (display) EFUN_PRINTF((format, ##__VA_ARGS__)); \
    else CAPI_LOG_INFO(format, ##__VA_ARGS__); \
} while(0)

#define KP4_PRBS_ERR_ANALYZER_LINEARITY_ADJUST      1.0
/*#define FEC_ERROR_PROJ_VERBOSE */

/** PRBS Error Analyzer Error Count Struct */
typedef struct {
  uint64_t tot_frame_cnt;
  uint64_t tot_frame_uncorr_cnt;
  uint64_t tot_bits_corr_cnt[FEC_TOT_BITS_CORR_NUM];      /*!< [0] for correctable 0's; [1] for correctable 1's */    
  /** prbs_errcnt[i] - Num of FEC frames with >i errors (i = 0 to 15) */ 
  /** prbs_errcnt[7] - Num of un-correctable FEC frames (>7) for KR4 */
  /** prbs_errcnt[15] - Num of un-correctable FEC frames (>15) for KP4 */
  uint64_t prbs_errcnt[KP4_FEC_TOT_FRAMES_ERR_NUM];
  uint16_t fec_frame_size;   /* KP4 is 5440, KR4 is 5280 */
  uint8_t uncorr_bits_per_frame;   /* KP4 is 16, KR4 is 8   */
} kp4_prbs_err_analyzer_errcnt_st;


/** PRBS Error Analyzer Struct used to report Projection data */
typedef struct {
  /** Projected BER values (Equivalent projected post-FEC BER for t=15 (KP4), t=7 (KR4)) */
  CAPI_DOUBLE proj_ber;
  /** Projected BER Invalid (0 -> valid, +1 -> BER greater than; -1 -> BER less than) */ 
  int8_t ber_proj_invalid;
  /** Number of Measured BER points available for extrapolation */
  uint8_t delta_n;
} kp4_prbs_err_analyzer_report_st;

uint32_t plp_millenio_get_bbaddr_irq (uint8_t quad)
{
    uint32_t bbaddr = QUAD_SLV01_TOP_0_REGS;

    if (quad) {
        bbaddr = QUAD_SLV01_TOP_1_REGS;
    }

    return bbaddr;
}

uint32_t plp_millenio_get_bbaddr_kp4enc(uint8_t quad, capi_fec_mode_t fec_mode)
{
    uint32_t bbaddr = FEC_ENC_TOP_QUAD0_HOST_REGS;

    if (fec_mode == CAPI_FEC_LINE) {
        bbaddr = FEC_ENC_TOP_QUAD0_LINE_REGS;
    }
    if (quad) {
        bbaddr = (bbaddr - QUAD_SLV01_TOP_0_REGS) + QUAD_SLV01_TOP_1_REGS;
    }
    return bbaddr;
}

uint32_t plp_millenio_get_bbaddr_kp4dec(uint8_t quad, capi_fec_mode_t fec_mode)
{
    uint32_t bbaddr = FEC_DEC_TOP_QUAD0_HOST_REGS;

    if (fec_mode == CAPI_FEC_LINE) {
        bbaddr = FEC_DEC_TOP_QUAD0_LINE_REGS;
    }
    if (quad) {
        bbaddr = (bbaddr - QUAD_SLV01_TOP_0_REGS) + QUAD_SLV01_TOP_1_REGS;
    }
    return bbaddr;
}

uint32_t plp_millenio_get_bbaddr_kpr4dec(uint8_t quad, uint8_t channel_id, capi_fec_mode_t fec_mode)
{
    uint32_t bbaddr = KP4_KR4_FEC_DEC_QUAD0_HOST_DEC0_REGS;

    switch (channel_id) {
        case 0:
            bbaddr = KP4_KR4_FEC_DEC_QUAD0_HOST_DEC0_REGS;
            break;
        case 1:
            bbaddr = KP4_KR4_FEC_DEC_QUAD0_HOST_DEC1_REGS;
            break;
        case 2:
            bbaddr = KP4_KR4_FEC_DEC_QUAD0_HOST_DEC2_REGS;
            break;
        case 3:
            bbaddr = KP4_KR4_FEC_DEC_QUAD0_HOST_DEC3_REGS;
            break;
    }

    if (fec_mode == CAPI_FEC_LINE) {
        bbaddr = bbaddr - (KP4_KR4_FEC_DEC_QUAD0_HOST_DEC0_REGS - KP4_KR4_FEC_DEC_QUAD0_LINE_DEC0_REGS);
    }
    if (quad) {
        bbaddr = bbaddr + (QUAD_SLV01_TOP_1_REGS - QUAD_SLV01_TOP_0_REGS);
    }

    return bbaddr;
}


return_result_t plp_millenio_kp4_get_fec_info (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr, capi_port_entry_t* port_entry_ptr, uint8_t pwrdn)
{
    uint8_t regcnt, regcnt_mod_2;
    kpr4fec_cnt_s kpr4fec_cntr, kpr4fec_cntr2;
    kpr4fec_ieee_cnt_s kpr4fec_ieee_cntr, kpr4fec_ieee_cntr1, kpr4fec_ieee_cntr2, kpr4fec_ieee_cntr3;
    uint8_t fec_bndl, fec_quad, egr0_igr1, link_stat = 0;
    kpr4fec_modes_sts_s modes_sts;

    capi_fec_rx_err_cnt_t* fec_a_err_cnt      = &(capi_fec_dump_status_ptr->fec_a_err_cnt);
    capi_fec_rx_err_cnt_t* fec_b_err_cnt      = &(capi_fec_dump_status_ptr->fec_b_err_cnt);
    capi_ieee_fec_rx_status_t* ieee_fec_sts   = &(capi_fec_dump_status_ptr->ieee_fec_sts);    
    capi_fec_rx_status_t*       fec_sts       = &(capi_fec_dump_status_ptr->fec_sts);    

    /* Initialize status variables - so that only valid ones would get updated with new values */
    memset((void*)fec_a_err_cnt, 0, sizeof(capi_fec_rx_err_cnt_t));
    memset((void*)fec_b_err_cnt, 0, sizeof(capi_fec_rx_err_cnt_t));
    memset((void*)ieee_fec_sts, 0, sizeof(capi_ieee_fec_rx_status_t));
    memset((void*)fec_sts, 0, sizeof(capi_fec_rx_status_t));
    capi_fec_dump_status_ptr->fec_ber.pre_fec_ber = 1;
    capi_fec_dump_status_ptr->fec_ber.post_fec_ber = 1;
    capi_fec_dump_status_ptr->fec_ber.post_fec_ber_proj = 1;

    if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
        fec_bndl = port_entry_ptr->egr_fec_dec;
        fec_quad = port_entry_ptr->egr_fec_dec_top_q0q1;
        egr0_igr1 = 0;
    } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
        fec_bndl = port_entry_ptr->igr_fec_dec;
        fec_quad = port_entry_ptr->igr_fec_dec_top_q0q1;
        egr0_igr1 = 1;
    } else {
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    if (!pwrdn) {

        /* read KP4 FEC BRCM cnt (latch and read) */
        memset((void*)&kpr4fec_cntr, 0, sizeof(kpr4fec_cntr));
        memset((void*)&kpr4fec_cntr2, 0, sizeof(kpr4fec_cntr2));

        phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(fec_quad, fec_bndl, capi_fec_dump_status_ptr->fec_mode);
        plp_millenio_kpr4fec_dec_stat_md_latch_all(phy_info_ptr);
        plp_millenio_kpr4fec_dec_cnt_get(phy_info_ptr, &kpr4fec_cntr);

        if (port_entry_ptr->capi_func_mode == CAPI_MODE_200G) {
            phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(fec_quad, (fec_bndl+2)%4, capi_fec_dump_status_ptr->fec_mode);
            /*plp_millenio_kpr4fec_dec_stat_md_latch_all(phy_info_ptr);*/
            plp_millenio_kpr4fec_dec_cnt_get(phy_info_ptr, &kpr4fec_cntr2);
            phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(fec_quad, fec_bndl, capi_fec_dump_status_ptr->fec_mode);
        }

        /* Primary FEC Counters */
        fec_a_err_cnt->tot_bits_corr_cnt[0] = kpr4fec_cntr.kpr4fec_tot_bits_corr_cnt[0].err_cnt;
        fec_a_err_cnt->tot_bits_corr_cnt[1] = kpr4fec_cntr.kpr4fec_tot_bits_corr_cnt[1].err_cnt;
        for (regcnt = 0; regcnt < KP4_FEC_TOT_FRAMES_ERR_NUM; regcnt++) {
            fec_a_err_cnt->tot_frames_err_cnt[regcnt] = kpr4fec_cntr.kpr4fec_tot_frames_err_cnt[regcnt].err_cnt;
            fec_a_err_cnt->tot_symbols_corr_cnt += regcnt * fec_a_err_cnt->tot_frames_err_cnt[regcnt];
        }
        fec_a_err_cnt->tot_frame_rev_cnt = kpr4fec_cntr.kpr4fec_tot_frame_cnt.err_cnt;
        fec_a_err_cnt->tot_frame_uncorr_cnt = kpr4fec_cntr.kpr4fec_tot_frame_uncorr_cnt.err_cnt;
        fec_a_err_cnt->tot_frame_corr_cnt = fec_a_err_cnt->tot_frame_rev_cnt - fec_a_err_cnt->tot_frame_uncorr_cnt - fec_a_err_cnt->tot_frames_err_cnt[0];

        /* Secondary FEC Counters for 200G only */
        if (port_entry_ptr->capi_func_mode == CAPI_MODE_200G) {
            fec_b_err_cnt->tot_bits_corr_cnt[0] = kpr4fec_cntr2.kpr4fec_tot_bits_corr_cnt[0].err_cnt;
            fec_b_err_cnt->tot_bits_corr_cnt[1] = kpr4fec_cntr2.kpr4fec_tot_bits_corr_cnt[1].err_cnt;
            for (regcnt = 0; regcnt < KP4_FEC_TOT_FRAMES_ERR_NUM; regcnt++) {
                fec_b_err_cnt->tot_frames_err_cnt[regcnt] = kpr4fec_cntr2.kpr4fec_tot_frames_err_cnt[regcnt].err_cnt;
                fec_b_err_cnt->tot_symbols_corr_cnt += regcnt * fec_b_err_cnt->tot_frames_err_cnt[regcnt];
            }
            fec_b_err_cnt->tot_frame_rev_cnt = kpr4fec_cntr2.kpr4fec_tot_frame_cnt.err_cnt;
            fec_b_err_cnt->tot_frame_uncorr_cnt = kpr4fec_cntr2.kpr4fec_tot_frame_uncorr_cnt.err_cnt;
            fec_b_err_cnt->tot_frame_corr_cnt = fec_b_err_cnt->tot_frame_rev_cnt - fec_b_err_cnt->tot_frame_uncorr_cnt - fec_b_err_cnt->tot_frames_err_cnt[0];
        }

        /* read KP4 FEC IEEE cnt (latch/clear on read) */
        memset((void*)&kpr4fec_ieee_cntr , 0, sizeof(kpr4fec_ieee_cntr));
        memset((void*)&kpr4fec_ieee_cntr1, 0, sizeof(kpr4fec_ieee_cntr1));
        memset((void*)&kpr4fec_ieee_cntr2, 0, sizeof(kpr4fec_ieee_cntr2));
        memset((void*)&kpr4fec_ieee_cntr3, 0, sizeof(kpr4fec_ieee_cntr3));
        plp_millenio_kpr4fec_dec_ieee_cnt_get(phy_info_ptr, &kpr4fec_ieee_cntr);

        if ((port_entry_ptr->capi_func_mode == CAPI_MODE_100G) || (port_entry_ptr->capi_func_mode == CAPI_MODE_200G)) {
            phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(fec_quad, (fec_bndl+1)%4, capi_fec_dump_status_ptr->fec_mode);
            plp_millenio_kpr4fec_dec_ieee_cnt_get(phy_info_ptr, &kpr4fec_ieee_cntr1);
        }
        if (port_entry_ptr->capi_func_mode == CAPI_MODE_200G) {
            phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(fec_quad, (fec_bndl+2)%4, capi_fec_dump_status_ptr->fec_mode);
            plp_millenio_kpr4fec_dec_ieee_cnt_get(phy_info_ptr, &kpr4fec_ieee_cntr2);

            phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(fec_quad, (fec_bndl+3)%4, capi_fec_dump_status_ptr->fec_mode);
            plp_millenio_kpr4fec_dec_ieee_cnt_get(phy_info_ptr, &kpr4fec_ieee_cntr3);
        }

        ieee_fec_sts->ieee_corr_cw_cnt = kpr4fec_ieee_cntr.kpr4fec_ieee_corr_cnt;
        ieee_fec_sts->ieee_uncorr_cw_cnt = kpr4fec_ieee_cntr.kpr4fec_ieee_uncorr_cnt;
        for (regcnt=0; regcnt<FEC_FLN_NUM; regcnt++) {
            regcnt_mod_2 = regcnt % 2;
            if (regcnt<2)
                ieee_fec_sts->ieee_symbols_corr_cnt_fln[regcnt] = kpr4fec_ieee_cntr.kpr4fec_ieee_symbols_corr_cnt[regcnt_mod_2];
            else if ((regcnt<4) && ((port_entry_ptr->capi_func_mode == CAPI_MODE_100G) || (port_entry_ptr->capi_func_mode == CAPI_MODE_200G)))
                ieee_fec_sts->ieee_symbols_corr_cnt_fln[regcnt] = kpr4fec_ieee_cntr1.kpr4fec_ieee_symbols_corr_cnt[regcnt_mod_2];
            else if ((regcnt<6) && (port_entry_ptr->capi_func_mode == CAPI_MODE_200G))
                ieee_fec_sts->ieee_symbols_corr_cnt_fln[regcnt] = kpr4fec_ieee_cntr2.kpr4fec_ieee_symbols_corr_cnt[regcnt_mod_2];
            else if (port_entry_ptr->capi_func_mode == CAPI_MODE_200G) 
                ieee_fec_sts->ieee_symbols_corr_cnt_fln[regcnt] = kpr4fec_ieee_cntr3.kpr4fec_ieee_symbols_corr_cnt[regcnt_mod_2];
        }

        if (port_entry_ptr->capi_func_mode == CAPI_MODE_200G) {
            phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kp4dec(fec_quad, capi_fec_dump_status_ptr->fec_mode);
            plp_millenio_kpr4fec_dec_ieee_kp4_dec_ctrl_200g_get (phy_info_ptr, &(ieee_fec_sts->ieee_rsfec_ctrl));
            plp_millenio_kpr4fec_dec_ieee_kp4_stat_ctrl_200g_get (phy_info_ptr, &(ieee_fec_sts->ieee_rsfec_stat));
            plp_millenio_kpr4fec_dec_ieee_pcs_lane_mapping_200g_get (phy_info_ptr, (ieee_fec_sts->ieee_fecpcs_lane_mapping));
            plp_millenio_kpr4fec_dec_ieee_pcs_align_stat1_200g_get (phy_info_ptr, &(ieee_fec_sts->ieee_fecpcs_alignment_status_1));
            plp_millenio_kpr4fec_dec_ieee_pcs_align_stat3_200g_get (phy_info_ptr, &(ieee_fec_sts->ieee_fecpcs_alignment_status_3));
        } else {
            phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(fec_quad, fec_bndl, capi_fec_dump_status_ptr->fec_mode);
            plp_millenio_kpr4fec_dec_ieee_kp4_dec_ctrl_get(phy_info_ptr, &(ieee_fec_sts->ieee_rsfec_ctrl));
            plp_millenio_kpr4fec_dec_ieee_kp4_stat_ctrl_get(phy_info_ptr, &(ieee_fec_sts->ieee_rsfec_stat));
            plp_millenio_kpr4fec_dec_ieee_fec_lane_mapping_get(phy_info_ptr, &(ieee_fec_sts->ieee_fec_lane_mapping));
        }

        /* FEC Decoder Stats - live and sticky */
        phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kp4dec(fec_quad, capi_fec_dump_status_ptr->fec_mode);
        plp_millenio_kpr4fec_dec_modes_stat_get (phy_info_ptr, &modes_sts);

        plp_millenio_kpr4fec_dec_igbox_stat_sticky_get (phy_info_ptr, &(fec_sts->igbox_clsn_sticky), fec_bndl, port_entry_ptr->capi_func_mode);    /* clear on read */

        plp_millenio_kpr4fec_dec_link_stat_get (phy_info_ptr, fec_bndl, &link_stat);
        (fec_sts->fec_link_stat) = (!link_stat) ? CAPI_LINK_STATUS_DOWN : CAPI_LINK_STATUS_UP;
        phy_info_ptr->base_addr = OCTAL_TOP_REGS;
        plp_millenio_kpr4fec_dec_link_stat_sticky_get (phy_info_ptr, fec_quad, fec_bndl, egr0_igr1, &link_stat);
        (fec_sts->fec_link_stat_sticky) = (!link_stat) ? CAPI_LINK_STATUS_DOWN : CAPI_LINK_STATUS_UP;

        phy_info_ptr->base_addr = plp_millenio_get_bbaddr_irq(fec_quad);
        plp_millenio_kpr4fec_dec_am_lolock_stat_sticky_get (phy_info_ptr, &modes_sts, fec_bndl, egr0_igr1, &(fec_sts->am_lolock_sticky));
        plp_millenio_kpr4fec_dec_dgbox_stat_sticky_get (phy_info_ptr, fec_bndl, egr0_igr1, &(fec_sts->dgbox_clsn_sticky));
        plp_millenio_kpr4fec_dec_hiser_stat_sticky_get (phy_info_ptr, fec_bndl, egr0_igr1, &(fec_sts->hi_ser_sticky));
        plp_millenio_kpr4fec_dec_xdec_err_stat_sticky_get (phy_info_ptr, fec_bndl, egr0_igr1, &(fec_sts->xdec_err_sticky));

        plp_millenio_kp4_prbs_calculate_ber(capi_fec_dump_status_ptr, 0);
    }


    return RR_SUCCESS;
}

return_result_t plp_millenio_kp4_fec_stat_init (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode)
{
    uint16_t reg_val;

    if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
        phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->egr_fec_dec_top_q0q1, port_entry_ptr->egr_fec_dec, CAPI_FEC_CLIENT);
    } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
        phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->igr_fec_dec_top_q0q1, port_entry_ptr->igr_fec_dec, CAPI_FEC_LINE);
    } else {
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    ERR_HSIP(reg_val = hsip_rd_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_CTRL, MD_ERR_STAT_EN));
    if (reg_val == 0) {
        plp_millenio_kpr4fec_dec_stat_enable(phy_info_ptr);
        plp_millenio_kpr4fec_dec_stat_clr_all(phy_info_ptr);
        plp_millenio_kpr4fec_dec_stat_md_clr_all(phy_info_ptr);

        if ((func_mode == CAPI_MODE_100G) || (func_mode == CAPI_MODE_200G)) {
            if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->egr_fec_dec_top_q0q1, (port_entry_ptr->egr_fec_dec+1)%4, CAPI_FEC_CLIENT);
            } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->igr_fec_dec_top_q0q1, (port_entry_ptr->igr_fec_dec+1)%4, CAPI_FEC_LINE);
            }
            /*plp_millenio_kpr4fec_dec_stat_enable(phy_info_ptr);*/
            plp_millenio_kpr4fec_dec_stat_clr_all(phy_info_ptr);
            plp_millenio_kpr4fec_dec_stat_md_clr_all(phy_info_ptr);
        }

        if (func_mode == CAPI_MODE_200G) {
            if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->egr_fec_dec_top_q0q1, (port_entry_ptr->egr_fec_dec+2)%4, CAPI_FEC_CLIENT);
            } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->igr_fec_dec_top_q0q1, (port_entry_ptr->igr_fec_dec+2)%4, CAPI_FEC_LINE);
            }

            plp_millenio_kpr4fec_dec_stat_enable(phy_info_ptr);
            plp_millenio_kpr4fec_dec_stat_clr_all(phy_info_ptr);
            plp_millenio_kpr4fec_dec_stat_md_clr_all(phy_info_ptr);

            if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->egr_fec_dec_top_q0q1, (port_entry_ptr->egr_fec_dec+3)%4, CAPI_FEC_CLIENT);
            } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->igr_fec_dec_top_q0q1, (port_entry_ptr->igr_fec_dec+3)%4, CAPI_FEC_LINE);
            }

            /*plp_millenio_kpr4fec_dec_stat_enable(phy_info_ptr);*/
            plp_millenio_kpr4fec_dec_stat_clr_all(phy_info_ptr);
            plp_millenio_kpr4fec_dec_stat_md_clr_all(phy_info_ptr);
        }
    }

    return RR_SUCCESS;
}

return_result_t plp_millenio_kp4_fec_stat_deinit (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode)
{
    uint16_t reg_val;

    if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
        phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->egr_fec_dec_top_q0q1, port_entry_ptr->egr_fec_dec, CAPI_FEC_CLIENT);
    } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
        phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->igr_fec_dec_top_q0q1, port_entry_ptr->igr_fec_dec, CAPI_FEC_LINE);
    } else {
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    ERR_HSIP(reg_val = hsip_rd_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_CTRL, MD_ERR_STAT_EN));
    if (reg_val == 1) {
        plp_millenio_kpr4fec_dec_stat_disable(phy_info_ptr);
        plp_millenio_kpr4fec_dec_stat_clr_all(phy_info_ptr);
        plp_millenio_kpr4fec_dec_stat_md_clr_all(phy_info_ptr);

        if ((func_mode == CAPI_MODE_100G) || (func_mode == CAPI_MODE_200G)) {
            if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->egr_fec_dec_top_q0q1, (port_entry_ptr->egr_fec_dec+1)%4, CAPI_FEC_CLIENT);
            } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->igr_fec_dec_top_q0q1, (port_entry_ptr->igr_fec_dec+1)%4, CAPI_FEC_LINE);
            }
            /*plp_millenio_kpr4fec_dec_stat_disable(phy_info_ptr);*/
            plp_millenio_kpr4fec_dec_stat_clr_all(phy_info_ptr);
            plp_millenio_kpr4fec_dec_stat_md_clr_all(phy_info_ptr);
        }

        if (func_mode == CAPI_MODE_200G) {
            if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->egr_fec_dec_top_q0q1, (port_entry_ptr->egr_fec_dec+2)%4, CAPI_FEC_CLIENT);
            } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->igr_fec_dec_top_q0q1, (port_entry_ptr->igr_fec_dec+2)%4, CAPI_FEC_LINE);
            }

            plp_millenio_kpr4fec_dec_stat_disable(phy_info_ptr);
            plp_millenio_kpr4fec_dec_stat_clr_all(phy_info_ptr);
            plp_millenio_kpr4fec_dec_stat_md_clr_all(phy_info_ptr);

            if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->egr_fec_dec_top_q0q1, (port_entry_ptr->egr_fec_dec+3)%4, CAPI_FEC_CLIENT);
            } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->igr_fec_dec_top_q0q1, (port_entry_ptr->igr_fec_dec+3)%4, CAPI_FEC_LINE);
            }

            /*plp_millenio_kpr4fec_dec_stat_disable(phy_info_ptr);*/
            plp_millenio_kpr4fec_dec_stat_clr_all(phy_info_ptr);
            plp_millenio_kpr4fec_dec_stat_md_clr_all(phy_info_ptr);
        }
    }

    return RR_SUCCESS;
}

return_result_t plp_millenio_kp4_fec_stat_clear (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr, capi_port_entry_t* port_entry_ptr, capi_function_mode_t func_mode)
{
    uint16_t reg_val;

    if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
        phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->egr_fec_dec_top_q0q1, port_entry_ptr->egr_fec_dec, CAPI_FEC_CLIENT);
    } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
        phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->igr_fec_dec_top_q0q1, port_entry_ptr->igr_fec_dec, CAPI_FEC_LINE);
    } else {
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    ERR_HSIP(reg_val = hsip_rd_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_CTRL, MD_ERR_STAT_EN));
    if (reg_val == 1) {
        plp_millenio_kpr4fec_dec_stat_clr_all(phy_info_ptr);
        plp_millenio_kpr4fec_dec_stat_md_clr_all(phy_info_ptr);

        if ((func_mode == CAPI_MODE_100G) || (func_mode == CAPI_MODE_200G)) {
            if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->egr_fec_dec_top_q0q1, (port_entry_ptr->egr_fec_dec+1)%4, CAPI_FEC_CLIENT);
            } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->igr_fec_dec_top_q0q1, (port_entry_ptr->igr_fec_dec+1)%4, CAPI_FEC_LINE);
            }
            plp_millenio_kpr4fec_dec_stat_clr_all(phy_info_ptr);
            plp_millenio_kpr4fec_dec_stat_md_clr_all(phy_info_ptr);
        }

        if (func_mode == CAPI_MODE_200G) {
            if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->egr_fec_dec_top_q0q1, (port_entry_ptr->egr_fec_dec+2)%4, CAPI_FEC_CLIENT);
            } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->igr_fec_dec_top_q0q1, (port_entry_ptr->igr_fec_dec+2)%4, CAPI_FEC_LINE);
            }
            plp_millenio_kpr4fec_dec_stat_clr_all(phy_info_ptr);
            plp_millenio_kpr4fec_dec_stat_md_clr_all(phy_info_ptr);

            if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->egr_fec_dec_top_q0q1, (port_entry_ptr->egr_fec_dec+3)%4, CAPI_FEC_CLIENT);
            } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_kpr4dec(port_entry_ptr->igr_fec_dec_top_q0q1, (port_entry_ptr->igr_fec_dec+3)%4, CAPI_FEC_LINE);
            }
            plp_millenio_kpr4fec_dec_stat_clr_all(phy_info_ptr);
            plp_millenio_kpr4fec_dec_stat_md_clr_all(phy_info_ptr);
        }
    }

    return RR_SUCCESS;
}

/**
 * Accumulate KP4 FEC ERROR counter for error projection
 * @param phy device info
 * @param capi_fec_dump_status [in] fec error count structure
 * @param err_analyzer [out] fec error count structure for error projection
 * @return error value;
 */
static void _plp_millenio_kp4_prbs_error_analyzer_accumulate_err_count(
    capi_fec_dump_status_t *capi_fec_dump_status,
    kp4_prbs_err_analyzer_errcnt_st *err_analyzer,
    uint8_t display_error_proj)
{
    int i;
    
    if (capi_fec_dump_status->fec_type == CAPI_FEC_TYPE_RS528) { /* KR4 */
            err_analyzer->fec_frame_size = 5280; /* KP4 is 5440, KR4 is 5280 */
            err_analyzer->uncorr_bits_per_frame = 8;  /* KP4 is 16, KR4 is 8   */
    }
    else {  /* KP4 */
        err_analyzer->fec_frame_size = 5440;
        err_analyzer->uncorr_bits_per_frame = 16;
    }

    /* total frames */
    err_analyzer->tot_frame_cnt = capi_fec_dump_status->fec_a_err_cnt.tot_frame_rev_cnt + capi_fec_dump_status->fec_b_err_cnt.tot_frame_rev_cnt;

    /* correctable bit counts  */
    for (i = 0; i < FEC_TOT_BITS_CORR_NUM; i++) {
        err_analyzer->tot_bits_corr_cnt[i] = capi_fec_dump_status->fec_a_err_cnt.tot_bits_corr_cnt[i] + capi_fec_dump_status->fec_b_err_cnt.tot_bits_corr_cnt[i];
    }
    
    /* uncorrectable frames */
    err_analyzer->tot_frame_uncorr_cnt = capi_fec_dump_status->fec_a_err_cnt.tot_frame_uncorr_cnt + capi_fec_dump_status->fec_b_err_cnt.tot_frame_uncorr_cnt;
    /* last one is uncorrectable frames */
    err_analyzer->prbs_errcnt[err_analyzer->uncorr_bits_per_frame - 1] = err_analyzer->tot_frame_uncorr_cnt;
    /* correctable frames: number of cw with correstable symbol error = i + 1 */
    for (i = 0; i < err_analyzer->uncorr_bits_per_frame - 1; i++) {
        err_analyzer->prbs_errcnt[i] = capi_fec_dump_status->fec_a_err_cnt.tot_frames_err_cnt[i + 1]
            + capi_fec_dump_status->fec_b_err_cnt.tot_frames_err_cnt[i + 1];
    }

#ifdef FEC_ERROR_PROJ_VERBOSE
    for (i=0; i<err_analyzer->uncorr_bits_per_frame; i++) {
        if (i < (err_analyzer->uncorr_bits_per_frame-1)) {
            CAPI_LOG_INFO("\t FEC frames with   %2d Errors = %lu\n", i+1, (long unsigned int)err_analyzer->prbs_errcnt[i]);
        }
        else {
            CAPI_LOG_INFO("\t FEC frames with > %2d Errors = %lu\n", (err_analyzer->uncorr_bits_per_frame-1), (long unsigned int)err_analyzer->prbs_errcnt[i]);
        }
    }
#endif

    /* Calculating cumulative error count for respective values of "t" */
    for (i = (err_analyzer->uncorr_bits_per_frame - 2); i >= 0; i--) {
        /* simulate BH error projection behavior to saturate cumulative error count to 2^32-1 */
        if (err_analyzer->prbs_errcnt[i+1] >= 0xFFFFFFFF) {
            err_analyzer->prbs_errcnt[i] = 0xFFFFFFFF;
        }
        else {
            /* Check for saturation while accumulating from histogram bins */
            err_analyzer->prbs_errcnt[i] += err_analyzer->prbs_errcnt[i+1];
            if (err_analyzer->prbs_errcnt[i] >= 0xFFFFFFFF) {
              err_analyzer->prbs_errcnt[i] = 0xFFFFFFFF;
            }
        }
    }

    /* Display PRBS Error Analyzer Err_Counts */
    CAPI_KP4_DISPLAY(display_error_proj, "%s", "\n -------------------------------------------------------------\n");
    CAPI_KP4_DISPLAY(display_error_proj, "%s", "  FEC Error Analyzer Error_Counts:\n");
    CAPI_KP4_DISPLAY(display_error_proj, "%s", " -------------------------------------------------------------\n");
    for (i=0; i<err_analyzer->uncorr_bits_per_frame; i++) {
        if (err_analyzer->prbs_errcnt[i] == 0xFFFFFFFF)
            CAPI_KP4_DISPLAY(display_error_proj, "    FEC Frames with > %2d Errors =        MAX \n", i);
        else
            CAPI_KP4_DISPLAY(display_error_proj, "    FEC Frames with > %2d Errors = %lu \n", i, (long unsigned int)err_analyzer->prbs_errcnt[i]);
    }
    CAPI_LOG_INFO("    FEC uncorrectable frames = %lu \n", (long unsigned int) err_analyzer->tot_frame_uncorr_cnt);
    CAPI_LOG_INFO("    FEC total frames %lu \n", (long unsigned int)err_analyzer->tot_frame_cnt);
    CAPI_LOG_INFO(" -------------------------------------------------------------\n");    
}


/*----------------------------------------------------------------------------------------------------------------*/
/* Following calculations are used for projecting the Bit Error Rate (BER) from the PRBS Error Analyzer result    */
/*  - bit_err_rate    BER  = (num_frame_errors * frame_overlap_ratio) / (total frames * num_bits_per_frame)         */
/*                            where, frame_overlap_ratio = 1 / frame_overlap_factor                               */
/*                                                                                                                */
/* Following guidelines are used while computing projected values -                                               */
/*   i) Only "frame_errors" that are > 10 are considered as valid data points for projection */
/*  ii) Need atleast 2 valid data points to generated projected data                                              */
/*----------------------------------------------------------------------------------------------------------------*/
static void _plp_millenio_kp4_prbs_error_analyzer_compute_proj(kp4_prbs_err_analyzer_errcnt_st *err_analyzer,
    capi_fec_ber_t *fec_ber, uint8_t display_error_proj)
{
    kp4_prbs_err_analyzer_report_st err_analyzer_rep = {0};
    kp4_prbs_err_analyzer_report_st *err_analyzer_report = &err_analyzer_rep;
    uint8_t    delta_n = 0;
    int8_t     i;
    uint8_t    start_idx, stop_idx;
    CAPI_DOUBLE meas_fec_ber[KP4_FEC_TOT_FRAMES_ERR_NUM + 1];
    CAPI_DOUBLE proj_ber[16];
    CAPI_DOUBLE x, y;
    CAPI_DOUBLE Exy = 0.0;
    CAPI_DOUBLE Eyy = 0.0;
    CAPI_DOUBLE Exx = 0.0;
    CAPI_DOUBLE Ey  = 0.0;
    CAPI_DOUBLE Ex  = 0.0;
    CAPI_DOUBLE alpha = 0.0;
    CAPI_DOUBLE beta = 0.0;
    uint8_t t = err_analyzer->uncorr_bits_per_frame - 1;
    
    /* Loop to calculate the measured BER based on above mentioned calculations */

    for(i = 0; i < err_analyzer->uncorr_bits_per_frame; i++) {
        meas_fec_ber[i] = (CAPI_DOUBLE)err_analyzer->prbs_errcnt[i] / err_analyzer->tot_frame_cnt / err_analyzer->fec_frame_size;
#ifdef FEC_ERROR_PROJ_VERBOSE
        CAPI_LOG_INFO("\t Measured Equivalent BER at 't=%2d' is %0.3e \n", i, meas_fec_ber[i]);
#endif
    }

    /* Calculating number of MEASURED points available for extrapolation */
    /* start_idx - first non-max FEC frame error value; stop_idx - index where FEC frame errors < 10 errors */
    start_idx = 0;
    stop_idx  = 0;
    if (err_analyzer->prbs_errcnt[err_analyzer->uncorr_bits_per_frame-1] != 0xFFFFFFFF) {
        stop_idx  = err_analyzer->uncorr_bits_per_frame-1;
    }
    for (i = err_analyzer->uncorr_bits_per_frame; i > 0; i--) {
        if (err_analyzer->prbs_errcnt[i - 1] != 0xFFFFFFFF) {
            start_idx = (uint8_t)(i - 1);
        }
        if (err_analyzer->prbs_errcnt[i - 1] < 10) {
            stop_idx = i - 1;
        }
    }
    delta_n = stop_idx - start_idx;                                                  /* Number of MEASURED points available for extrapolation */

    /* Compute covariance and mean for extrapolation */
    if (delta_n >= 2) {                                                              /* There are at least 2 points to trace a line for extrapolation */
        for(i=start_idx; i < stop_idx; i++) {
            x    = (CAPI_DOUBLE) (i);
            y    = pow((-log10(meas_fec_ber[i])),KP4_PRBS_ERR_ANALYZER_LINEARITY_ADJUST);
            Exy += ((x * y)/(CAPI_DOUBLE)delta_n);
            Eyy += ((y * y)/(CAPI_DOUBLE)delta_n);
            Exx += ((x * x)/(CAPI_DOUBLE)delta_n);
            Ey  += ((  y  )/(CAPI_DOUBLE)delta_n);
            Ex  += ((  x  )/(CAPI_DOUBLE)delta_n);
        }
        
        /* Compute fit slope and offset: ber = alpha*frame_err_thresh + beta */
        if(Exx)
            alpha = (Exy - Ey*Ex) / (Exx - Ex*Ex);
        beta  = Ey - Ex*alpha;
    }

#ifdef FEC_ERROR_PROJ_VERBOSE
    CAPI_LOG_INFO("\n\t << Computing linear fit from Measured Equivalent BER points >>\n");
    CAPI_LOG_INFO("\t Number of measured points used for extrapolation = %d, start=%d, stop=%d\n",delta_n,start_idx,stop_idx);
    CAPI_LOG_INFO("\t Exy=%lf, Eyy=%lf, Exx=%lf, Ey=%lf, Ex=%lf\n",Exy,Eyy,Exx,Ey,Ex);    
    CAPI_LOG_INFO("\t alpha=%lf, beta=%lf\n",alpha,beta);    
    CAPI_LOG_INFO("\n\t=====> DEBUG INFO (end)\n\n");
#endif

    /* Calulate Projected BER => Equivalent projected post-FEC BER for t=15 for KP4, t=7 for KR4 */
    /* un-correctable FEC frames (>7) for KR4, un-correctable FEC frames (>15) for KP4 */
    if (delta_n >= 2) {
        proj_ber[t] = ((alpha * t) + beta);
        proj_ber[t] = pow(proj_ber[t],1.0/KP4_PRBS_ERR_ANALYZER_LINEARITY_ADJUST);
        proj_ber[t] = pow(10,-proj_ber[t]);
    }
    else {
        proj_ber[t] = 0.0;
    }

    /* Populate output structure */ 
    err_analyzer_report->proj_ber  = proj_ber[t];
    err_analyzer_report->ber_proj_invalid  = 0;       /* To be populated: 0 -> valid, +1 -> BER greater than; -1 -> BER less than */
    err_analyzer_report->delta_n   = delta_n;

    /* Displaying Projected BER => Equivalent projected post-FEC BER for t=15 for KP4, t=7 for KR4 */
    if (err_analyzer_report->delta_n >= 2) {
        CAPI_KP4_DISPLAY(display_error_proj, "\n  FEC Error Analyzer Projected BER (Equivalent projected post-FEC BER) = %0.3e\n\n", err_analyzer_report->proj_ber);
    }
    else {
        CAPI_KP4_DISPLAY(display_error_proj, "%s", "\n << WARNING: Not enough valid measured points available for BER Projection! >>\n\n");
    }

    fec_ber->post_fec_ber = ((CAPI_FLOAT)err_analyzer->tot_frame_uncorr_cnt * err_analyzer->uncorr_bits_per_frame) /
        err_analyzer->tot_frame_cnt / err_analyzer->fec_frame_size;
    fec_ber->pre_fec_ber = fec_ber->post_fec_ber + ((CAPI_FLOAT)err_analyzer->tot_bits_corr_cnt[0] + err_analyzer->tot_bits_corr_cnt[1]) /
        err_analyzer->tot_frame_cnt / err_analyzer->fec_frame_size;   /* counter overflow? */
    fec_ber->post_fec_ber_proj = (CAPI_FLOAT)err_analyzer_report->proj_ber;

    CAPI_LOG_INFO("\n pre-fec BER = %0.3e, post-fec BER = %0.3e, projected post-fec BER = %0.3e\n\n", fec_ber->pre_fec_ber,
        fec_ber->post_fec_ber, fec_ber->post_fec_ber_proj);
}

/* Calculate FEC BER and project post-fec BER */
void plp_millenio_kp4_prbs_calculate_ber(capi_fec_dump_status_t *fec_dump_status, uint8_t display_error_proj) 
{
    kp4_prbs_err_analyzer_errcnt_st err_analyzer = {0};
    capi_fec_ber_t *fec_ber = &fec_dump_status->fec_ber;

    /* copy FEC error struct to FEC error analyzer struct */
    _plp_millenio_kp4_prbs_error_analyzer_accumulate_err_count(fec_dump_status, &err_analyzer, display_error_proj);

    /* If FEC unlock or total frame is 0, force pre&post FEC BER to 1 */
    if (fec_dump_status->fec_sts.fec_link_stat == CAPI_LINK_STATUS_DOWN || err_analyzer.tot_frame_cnt == 0) {
        fec_ber->pre_fec_ber = 1;
        fec_ber->post_fec_ber = 1;
        fec_ber->post_fec_ber_proj = 1;
    }
    else {    
        /* Compute and display PRBS Error Analyzer Projection */
        _plp_millenio_kp4_prbs_error_analyzer_compute_proj(&err_analyzer, fec_ber, display_error_proj);
    }
}

