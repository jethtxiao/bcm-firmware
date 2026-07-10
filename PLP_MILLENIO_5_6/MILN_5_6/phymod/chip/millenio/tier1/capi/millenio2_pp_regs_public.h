/**
 *
 * @file     millenio2_pp_regs_public.h
 * @author   FW Team
 * @date     11-19-2018
 * @version  1.0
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

#ifndef MILLENIO2_PP_REGS_PUBLIC_H
#define MILLENIO2_PP_REGS_PUBLIC_H

#define RX_PAM_RX_PMON 0x000012c0
#define PMON_CSR0 0x00000000
#define PMON_CSR1 0x00000004
#define PMON_CSR2 0x00000008
#define PMON_CSR3 0x0000000c
#define PMON_CHK_CSR0 0x00000010
#define PMON_CHK_CSR1 0x00000014
#define PMON_CHK_CSR2 0x00000018
#define PMON_CHK_CSR3 0x0000001c
#define PMON_CHK_CSR4 0x00000020
#define PMON_CHK_CSR5 0x00000024
#define PMON_CHK_CSR6 0x00000028
#define PMON_CHK_CSR7 0x0000002c

#define PGEN_CSR0 0x00000000
#define PGEN_CSR1 0x00000004
#define PGEN_CSR2 0x00000008

/****************************************************************************
* abstract register :: PGEN_CSR0 
***************************************************************************/
#define PGEN_CSR0_PGEN_MD_LOCK_F_MASK 0x00008000 /*!< PGEN_MD_LOCK_F */
#define PGEN_CSR0_PGEN_MD_LOCK_F_SHIFT 15
#define PGEN_CSR0_PGEN_MD_ENABLE_MASK 0x00004000 /*!< PGEN_MD_ENABLE */
#define PGEN_CSR0_PGEN_MD_ENABLE_SHIFT 14
#define PGEN_CSR0_RESERVED0_MASK 0x00003fe0 /*!< RESERVED0 */
#define PGEN_CSR0_RESERVED0_SHIFT 5
#define PGEN_CSR0_MD_PGEN_JFEC_MODE_MASK 0x00003fe0 /*!< MD_PGEN_JFEC_MODE */
#define PGEN_CSR0_MD_PGEN_JFEC_MODE_SHIFT 5
#define PGEN_CSR0_MD_PGEN_STAT_UPDT_MASK 0x00000010 /*!< MD_PGEN_STAT_UPDT */
#define PGEN_CSR0_MD_PGEN_STAT_UPDT_SHIFT 4
#define PGEN_CSR0_MD_PGEN_CFG_WSTB_MASK 0x00000008 /*!< MD_PGEN_CFG_WSTB */
#define PGEN_CSR0_MD_PGEN_CFG_WSTB_SHIFT 3
#define PGEN_CSR0_MD_PGEN_ENABLE_MASK 0x00000004 /*!< MD_PGEN_ENABLE */
#define PGEN_CSR0_MD_PGEN_ENABLE_SHIFT 2
#define PGEN_CSR0_MD_PGEN_SW_RSTN_MASK 0x00000002 /*!< MD_PGEN_SW_RSTN */
#define PGEN_CSR0_MD_PGEN_SW_RSTN_SHIFT 1
#define PGEN_CSR0_MD_PGEN_CLK_DIS_MASK 0x00000001 /*!< MD_PGEN_CLK_DIS */
#define PGEN_CSR0_MD_PGEN_CLK_DIS_SHIFT 0
/****************************************************************************
* abstract register :: PGEN_CSR1 
***************************************************************************/
#define PGEN_CSR1_RESERVED0_MASK 0x0000c000 /*!< RESERVED0 */
#define PGEN_CSR1_RESERVED0_SHIFT 14
#define PGEN_CSR1_MD_PGEN_DOUT_INV_MASK 0x00002000 /*!< MD_PGEN_DOUT_INV */
#define PGEN_CSR1_MD_PGEN_DOUT_INV_SHIFT 13
#define PGEN_CSR1_MD_PGEN_SEED_ID_MASK 0x00001f00 /*!< MD_PGEN_SEED_ID */
#define PGEN_CSR1_MD_PGEN_SEED_ID_SHIFT 8
#define PGEN_CSR1_MD_PGEN_POLY_SEL_MASK 0x000000f0 /*!< MD_PGEN_POLY_SEL */
#define PGEN_CSR1_MD_PGEN_POLY_SEL_SHIFT 4
#define PGEN_CSR1_RESERVED1_MASK 0x0000000f /*!< RESERVED1 */
#define PGEN_CSR1_RESERVED1_SHIFT 0
/****************************************************************************
* abstract register :: PGEN_CSR2 
***************************************************************************/
#define PGEN_CSR2_RESERVED0_MASK 0x0000c000 /*!< RESERVED0 */
#define PGEN_CSR2_RESERVED0_SHIFT 14
#define PGEN_CSR2_PGEN_MD_DOUT_INV_MASK 0x00002000 /*!< PGEN_MD_DOUT_INV */
#define PGEN_CSR2_PGEN_MD_DOUT_INV_SHIFT 13
#define PGEN_CSR2_PGEN_MD_SEED_ID_MASK 0x00001f00 /*!< PGEN_MD_SEED_ID */
#define PGEN_CSR2_PGEN_MD_SEED_ID_SHIFT 8
#define PGEN_CSR2_PGEN_MD_POLY_SELECT_MASK 0x000000f0 /*!< PGEN_MD_POLY_SELECT */
#define PGEN_CSR2_PGEN_MD_POLY_SELECT_SHIFT 4
#define PGEN_CSR2_RESERVED1_MASK 0x00000008 /*!< RESERVED1 */
#define PGEN_CSR2_RESERVED1_SHIFT 3
#define PGEN_CSR2_MD_PGEN_ERR_MODE_MASK 0x00000004 /*!< MD_PGEN_ERR_MODE */
#define PGEN_CSR2_MD_PGEN_ERR_MODE_SHIFT 2
#define PGEN_CSR2_MD_PGEN_MSB_ERR_MASK 0x00000002 /*!< MD_PGEN_MSB_ERR */
#define PGEN_CSR2_MD_PGEN_MSB_ERR_SHIFT 1
#define PGEN_CSR2_MD_PGEN_LSB_ERR_MASK 0x00000001 /*!< MD_PGEN_LSB_ERR */
#define PGEN_CSR2_MD_PGEN_LSB_ERR_SHIFT 0

/****************************************************************************
* abstract register :: PMON_CSR0 
***************************************************************************/
#define PMON_CSR0_PMON_MD_LOCK_F_MASK 0x00008000 /*!< PMON_MD_LOCK_F */
#define PMON_CSR0_PMON_MD_LOCK_F_SHIFT 15
#define PMON_CSR0_PMON_MD_ENABLE_MASK 0x00004000 /*!< PMON_MD_ENABLE */
#define PMON_CSR0_PMON_MD_ENABLE_SHIFT 14
#define PMON_CSR0_RESERVED0_MASK 0x00003fe0 /*!< RESERVED0 */
#define PMON_CSR0_RESERVED0_SHIFT 5
#define PMON_CSR0_MD_PMON_JFEC_MODE_MASK 0x00003fe0 /*!< MD_PMON_JFEC_MODE */
#define PMON_CSR0_MD_PMON_JFEC_MODE_SHIFT 5
#define PMON_CSR0_MD_PMON_STAT_UPDT_MASK 0x00000010 /*!< MD_PMON_STAT_UPDT */
#define PMON_CSR0_MD_PMON_STAT_UPDT_SHIFT 4
#define PMON_CSR0_MD_PMON_CFG_WSTB_MASK 0x00000008 /*!< MD_PMON_CFG_WSTB */
#define PMON_CSR0_MD_PMON_CFG_WSTB_SHIFT 3
#define PMON_CSR0_MD_PMON_ENABLE_MASK 0x00000004 /*!< MD_PMON_ENABLE */
#define PMON_CSR0_MD_PMON_ENABLE_SHIFT 2
#define PMON_CSR0_MD_PMON_SW_RSTN_MASK 0x00000002 /*!< MD_PMON_SW_RSTN */
#define PMON_CSR0_MD_PMON_SW_RSTN_SHIFT 1
#define PMON_CSR0_MD_PMON_CLK_DIS_MASK 0x00000001 /*!< MD_PMON_CLK_DIS */
#define PMON_CSR0_MD_PMON_CLK_DIS_SHIFT 0
/****************************************************************************
* abstract register :: PMON_CSR1 
***************************************************************************/
#define PMON_CSR1_MD_PMON_OS_MODE_MASK 0x00008000 /*!< MD_PMON_OS_MODE */
#define PMON_CSR1_MD_PMON_OS_MODE_SHIFT 15
#define PMON_CSR1_MD_PMON_EVEN_ODDN_MASK 0x00004000 /*!< MD_PMON_EVEN_ODDN */
#define PMON_CSR1_MD_PMON_EVEN_ODDN_SHIFT 14
#define PMON_CSR1_MD_PMON_DIN_INV_MASK 0x00002000 /*!< MD_PMON_DIN_INV */
#define PMON_CSR1_MD_PMON_DIN_INV_SHIFT 13
#define PMON_CSR1_RESERVED0_MASK 0x00001000 /*!< RESERVED0 */
#define PMON_CSR1_RESERVED0_SHIFT 12
#define PMON_CSR1_MD_PMON_LOCK_THR_MASK 0x00000f00 /*!< MD_PMON_LOCK_THR */
#define PMON_CSR1_MD_PMON_LOCK_THR_SHIFT 8
#define PMON_CSR1_MD_PMON_POLY_SEL_MASK 0x000000f0 /*!< MD_PMON_POLY_SEL */
#define PMON_CSR1_MD_PMON_POLY_SEL_SHIFT 4
#define PMON_CSR1_RESERVED1_MASK 0x0000000f /*!< RESERVED1 */
#define PMON_CSR1_RESERVED1_SHIFT 0
/****************************************************************************
* abstract register :: PMON_CSR2 
***************************************************************************/
#define PMON_CSR2_PMON_LOL_IRQ_MASK 0x00008000 /*!< PMON_LOL_IRQ */
#define PMON_CSR2_PMON_LOL_IRQ_SHIFT 15
#define PMON_CSR2_MD_PMON_LOL_IRQ_CLR_MASK 0x00004000 /*!< MD_PMON_LOL_IRQ_CLR */
#define PMON_CSR2_MD_PMON_LOL_IRQ_CLR_SHIFT 14
#define PMON_CSR2_RESERVED0_MASK 0x00002000 /*!< RESERVED0 */
#define PMON_CSR2_RESERVED0_SHIFT 13
#define PMON_CSR2_MD_PMON_RELOCK_ENA_MASK 0x00001000 /*!< MD_PMON_RELOCK_ENA */
#define PMON_CSR2_MD_PMON_RELOCK_ENA_SHIFT 12
#define PMON_CSR2_MD_PMON_UNLOCK_THR_MASK 0x00000f00 /*!< MD_PMON_UNLOCK_THR */
#define PMON_CSR2_MD_PMON_UNLOCK_THR_SHIFT 8
#define PMON_CSR2_RESERVED1_MASK 0x00000080 /*!< RESERVED1 */
#define PMON_CSR2_RESERVED1_SHIFT 7
#define PMON_CSR2_MD_PMON_UNLOCK_TOL_MASK 0x0000007f /*!< MD_PMON_UNLOCK_TOL */
#define PMON_CSR2_MD_PMON_UNLOCK_TOL_SHIFT 0
/****************************************************************************
* abstract register :: PMON_CHK_CSR0 
***************************************************************************/
#define PMON_CHK_CSR0_PMON_TIMER_IRQ_MASK 0x00008000 /*!< PMON_TIMER_IRQ */
#define PMON_CHK_CSR0_PMON_TIMER_IRQ_SHIFT 15
#define PMON_CHK_CSR0_PMON_MD_TIMER_DONE_MASK 0x00004000 /*!< PMON_MD_TIMER_DONE */
#define PMON_CHK_CSR0_PMON_MD_TIMER_DONE_SHIFT 14
#define PMON_CHK_CSR0_PMON_MD_TIMER_RUN_MASK 0x00002000 /*!< PMON_MD_TIMER_RUN */
#define PMON_CHK_CSR0_PMON_MD_TIMER_RUN_SHIFT 13
#define PMON_CHK_CSR0_PMON_MD_BERR_OFLOW_ODD_MASK 0x00001000 /*!< PMON_MD_BERR_OFLOW_ODD */
#define PMON_CHK_CSR0_PMON_MD_BERR_OFLOW_ODD_SHIFT 12
#define PMON_CHK_CSR0_PMON_MD_BERR_OFLOW_EVEN_MASK 0x00000800 /*!< PMON_MD_BERR_OFLOW_EVEN */
#define PMON_CHK_CSR0_PMON_MD_BERR_OFLOW_EVEN_SHIFT 11
#define PMON_CHK_CSR0_RESERVED0_MASK 0x00000600 /*!< RESERVED0 */
#define PMON_CHK_CSR0_RESERVED0_SHIFT 9
#define PMON_CHK_CSR0_MD_PMON_TIMER_IRQ_CLR_MASK 0x00000100 /*!< MD_PMON_TIMER_IRQ_CLR */
#define PMON_CHK_CSR0_MD_PMON_TIMER_IRQ_CLR_SHIFT 8
#define PMON_CHK_CSR0_MD_PMON_BERR_OFLOW_CLR_MASK 0x00000080 /*!< MD_PMON_BERR_OFLOW_CLR */
#define PMON_CHK_CSR0_MD_PMON_BERR_OFLOW_CLR_SHIFT 7
#define PMON_CHK_CSR0_MD_PMON_BERR_CLR_MASK 0x00000040 /*!< MD_PMON_BERR_CLR */
#define PMON_CHK_CSR0_MD_PMON_BERR_CLR_SHIFT 6
#define PMON_CHK_CSR0_RESERVED1_MASK 0x00000030 /*!< RESERVED1 */
#define PMON_CHK_CSR0_RESERVED1_SHIFT 4
#define PMON_CHK_CSR0_MD_PMON_TIMER_RESTART_MASK 0x00000008 /*!< MD_PMON_TIMER_RESTART */
#define PMON_CHK_CSR0_MD_PMON_TIMER_RESTART_SHIFT 3
#define PMON_CHK_CSR0_MD_PMON_TIMER_ENA_MASK 0x00000004 /*!< MD_PMON_TIMER_ENA */
#define PMON_CHK_CSR0_MD_PMON_TIMER_ENA_SHIFT 2
#define PMON_CHK_CSR0_MD_PMON_CHK_SW_ENA_MASK 0x00000002 /*!< MD_PMON_CHK_SW_ENA */
#define PMON_CHK_CSR0_MD_PMON_CHK_SW_ENA_SHIFT 1
#define PMON_CHK_CSR0_MD_PMON_CHK_SW_SEL_MASK 0x00000001 /*!< MD_PMON_CHK_SW_SEL */
#define PMON_CHK_CSR0_MD_PMON_CHK_SW_SEL_SHIFT 0
/****************************************************************************
* abstract register :: PMON_CHK_CSR3 
***************************************************************************/
#define PMON_CHK_CSR3_PMON_MD_BERR_VALUE_ODD_LO_MASK 0x0000ffff /*!< PMON_MD_BERR_VALUE_ODD_LO */
#define PMON_CHK_CSR3_PMON_MD_BERR_VALUE_ODD_LO_SHIFT 0
/****************************************************************************
* abstract register :: PMON_CHK_CSR4 
***************************************************************************/
#define PMON_CHK_CSR4_PMON_MD_BERR_VALUE_ODD_HI_MASK 0x0000ffff /*!< PMON_MD_BERR_VALUE_ODD_HI */
#define PMON_CHK_CSR4_PMON_MD_BERR_VALUE_ODD_HI_SHIFT 0
/****************************************************************************
* abstract register :: PMON_CHK_CSR5 
***************************************************************************/
#define PMON_CHK_CSR5_PMON_MD_BERR_VALUE_EVEN_LO_MASK 0x0000ffff /*!< PMON_MD_BERR_VALUE_EVEN_LO */
#define PMON_CHK_CSR5_PMON_MD_BERR_VALUE_EVEN_LO_SHIFT 0
/****************************************************************************
* abstract register :: PMON_CHK_CSR6 
***************************************************************************/
#define PMON_CHK_CSR6_PMON_MD_BERR_VALUE_EVEN_HI_MASK 0x0000ffff /*!< PMON_MD_BERR_VALUE_EVEN_HI */
#define PMON_CHK_CSR6_PMON_MD_BERR_VALUE_EVEN_HI_SHIFT 0
#define KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1 0x00000140
#define KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_2 0x00000144
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_0_RT 0x00000148
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_1_RT 0x0000014c
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_2_RT 0x00000150
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_3_RT 0x00000154
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_4_RT 0x00000158
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_0_RT 0x0000015c
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_1_RT 0x00000160
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_2_RT 0x00000164
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_3_RT 0x00000168
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_4_RT 0x0000016c
/****************************************************************************
* dual_core_wrapper_chan_amba :: KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1 
***************************************************************************/
#define KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_MASK_A_ID_MASK 0x0000fe00 /*!< MD_ERR_INJ_MASK_A_ID */
#define KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_MASK_A_ID_SHIFT 9
#define KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_MASK_B_ID_MASK 0x000001fc /*!< MD_ERR_INJ_MASK_B_ID */
#define KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_MASK_B_ID_SHIFT 2
#define KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_ZERO_DATA_MASK 0x00000002 /*!< MD_ERR_INJ_ZERO_DATA */
#define KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_ZERO_DATA_SHIFT 1
#define KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_EN_MASK 0x00000001 /*!< MD_ERR_INJ_EN */
#define KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_EN_SHIFT 0
/****************************************************************************
* dual_core_wrapper_chan_amba :: KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_2 
***************************************************************************/
#define KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_2_MD_ERR_INJ_MAX_FRAME_MASK 0x0000ffff /*!< MD_ERR_INJ_MAX_FRAME */
#define KP4_FEC_C_KP4_DEC_ERR_INJ_CTRL_2_MD_ERR_INJ_MAX_FRAME_SHIFT 0
/****************************************************************************
* dual_core_wrapper_chan_amba :: KP4_FEC_C_MD_ERR_INJ_MASK_A_0_RT 
***************************************************************************/
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_0_RT_MD_ERR_INJ_MASK_A_0_MASK 0x0000ffff /*!< MD_ERR_INJ_MASK_A_0 */
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_0_RT_MD_ERR_INJ_MASK_A_0_SHIFT 0
/****************************************************************************
* dual_core_wrapper_chan_amba :: KP4_FEC_C_MD_ERR_INJ_MASK_A_1_RT 
***************************************************************************/
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_1_RT_MD_ERR_INJ_MASK_A_1_MASK 0x0000ffff /*!< MD_ERR_INJ_MASK_A_1 */
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_1_RT_MD_ERR_INJ_MASK_A_1_SHIFT 0
/****************************************************************************
* dual_core_wrapper_chan_amba :: KP4_FEC_C_MD_ERR_INJ_MASK_A_2_RT 
***************************************************************************/
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_2_RT_MD_ERR_INJ_MASK_A_2_MASK 0x0000ffff /*!< MD_ERR_INJ_MASK_A_2 */
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_2_RT_MD_ERR_INJ_MASK_A_2_SHIFT 0
/****************************************************************************
* dual_core_wrapper_chan_amba :: KP4_FEC_C_MD_ERR_INJ_MASK_A_3_RT 
***************************************************************************/
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_3_RT_MD_ERR_INJ_MASK_A_3_MASK 0x0000ffff /*!< MD_ERR_INJ_MASK_A_3 */
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_3_RT_MD_ERR_INJ_MASK_A_3_SHIFT 0
/****************************************************************************
* dual_core_wrapper_chan_amba :: KP4_FEC_C_MD_ERR_INJ_MASK_A_4_RT 
***************************************************************************/
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_4_RT_MD_ERR_INJ_MASK_A_4_MASK 0x0000ffff /*!< MD_ERR_INJ_MASK_A_4 */
#define KP4_FEC_C_MD_ERR_INJ_MASK_A_4_RT_MD_ERR_INJ_MASK_A_4_SHIFT 0
/****************************************************************************
* dual_core_wrapper_chan_amba :: KP4_FEC_C_MD_ERR_INJ_MASK_B_0_RT 
***************************************************************************/
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_0_RT_MD_ERR_INJ_MASK_B_0_MASK 0x0000ffff /*!< MD_ERR_INJ_MASK_B_0 */
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_0_RT_MD_ERR_INJ_MASK_B_0_SHIFT 0
/****************************************************************************
* dual_core_wrapper_chan_amba :: KP4_FEC_C_MD_ERR_INJ_MASK_B_1_RT 
***************************************************************************/
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_1_RT_MD_ERR_INJ_MASK_B_1_MASK 0x0000ffff /*!< MD_ERR_INJ_MASK_B_1 */
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_1_RT_MD_ERR_INJ_MASK_B_1_SHIFT 0
/****************************************************************************
* dual_core_wrapper_chan_amba :: KP4_FEC_C_MD_ERR_INJ_MASK_B_2_RT 
***************************************************************************/
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_2_RT_MD_ERR_INJ_MASK_B_2_MASK 0x0000ffff /*!< MD_ERR_INJ_MASK_B_2 */
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_2_RT_MD_ERR_INJ_MASK_B_2_SHIFT 0
/****************************************************************************
* dual_core_wrapper_chan_amba :: KP4_FEC_C_MD_ERR_INJ_MASK_B_3_RT 
***************************************************************************/
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_3_RT_MD_ERR_INJ_MASK_B_3_MASK 0x0000ffff /*!< MD_ERR_INJ_MASK_B_3 */
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_3_RT_MD_ERR_INJ_MASK_B_3_SHIFT 0
/****************************************************************************
* dual_core_wrapper_chan_amba :: KP4_FEC_C_MD_ERR_INJ_MASK_B_4_RT 
***************************************************************************/
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_4_RT_MD_ERR_INJ_MASK_B_4_MASK 0x0000ffff /*!< MD_ERR_INJ_MASK_B_4 */
#define KP4_FEC_C_MD_ERR_INJ_MASK_B_4_RT_MD_ERR_INJ_MASK_B_4_SHIFT 0
/****************************************************************************
* blackhawk_pp_register, used for external chal
***************************************************************************/
#define PP_BH_LANE_RX_CKRST_RESET_CONTROL_REGS 0x00034684
/****************************************************************************
* pmd_bhip_wrapper_amba 
***************************************************************************/
#define PP_PMD_BHIP_LANE_CONTROL0_REGS 0x00034a00
#define PP_PMD_BHIP_LANE_CONTROL2_REGS 0x00034a08
#define PP_PMD_BHIP_LANE_CONTROL3_REGS 0x00034a0c
#define PP_PMD_BHIP_LANE_CONTROL4_REGS 0x00034a2c
#define PP_PMD_BHIP_LANE_INTR_POLARITY_REGS 0x00034a1c
#define PP_PMD_BHIP_LANE_STATUS_REGS 0x00034a10
/****************************************************************************
* pmd_bhip_wrapper_amba :: PP_PMD_BHIP_LANE_CONTROL0_REGS 
***************************************************************************/
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_RESERVED0_MASK        0x00008000   /*!< RESERVED0 */ 
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_RESERVED0_SHIFT       15  
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_CL_AN_DATA_SEL_MASK    0x00004000   /*!< CL_AN_DATA_SEL */ 
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_CL_AN_DATA_SEL_SHIFT   14  
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_CL_AN_CORE_RSTB_MASK   0x00002000   /*!< CL_AN_CORE_RSTB */ 
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_CL_AN_CORE_RSTB_SHIFT  13  
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_CL_AN_DP_RSTB_MASK  0x00001000   /*!< CL_AN_DP_RSTB */ 
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_CL_AN_DP_RSTB_SHIFT 12  
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_EXT_LOS_OV_VAL_MASK 0x00000800 /*!< BHIP_EXT_LOS_OV_VAL */
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_EXT_LOS_OV_VAL_SHIFT 11
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_EXT_LOS_OV_CTL_MASK 0x00000400 /*!< BHIP_EXT_LOS_OV_CTL */
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_EXT_LOS_OV_CTL_SHIFT 10
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_TX_DISABLE_OV_VAL_MASK 0x00000200 /*!< BHIP_TX_DISABLE_OV_VAL */
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_TX_DISABLE_OV_VAL_SHIFT 9
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_TX_DISABLE_OV_CTL_MASK 0x00000100 /*!< BHIP_TX_DISABLE_OV_CTL */
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_TX_DISABLE_OV_CTL_SHIFT 8
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_CORE_PLL1_DP_H_RSTB_OV_VAL_MASK 0x00000080 /*!< BHIP_CORE_PLL1_DP_H_RSTB_OV_VAL */
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_CORE_PLL1_DP_H_RSTB_OV_VAL_SHIFT 7
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_CORE_PLL0_DP_H_RSTB_OV_VAL_MASK 0x00000040 /*!< BHIP_CORE_PLL0_DP_H_RSTB_OV_VAL */
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_CORE_PLL0_DP_H_RSTB_OV_VAL_SHIFT 6
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_LN_RX_H_PWRDN_OV_VAL_MASK 0x00000020 /*!< BHIP_LN_RX_H_PWRDN_OV_VAL */
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_LN_RX_H_PWRDN_OV_VAL_SHIFT 5
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_LN_TX_H_PWRDN_OV_VAL_MASK 0x00000010 /*!< BHIP_LN_TX_H_PWRDN_OV_VAL */
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_LN_TX_H_PWRDN_OV_VAL_SHIFT 4
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_LN_TX_DP_H_RSTB_OV_VAL_MASK 0x00000008 /*!< BHIP_LN_TX_DP_H_RSTB_OV_VAL */
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_LN_TX_DP_H_RSTB_OV_VAL_SHIFT 3
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_LN_RX_DP_H_RSTB_OV_VAL_MASK 0x00000004 /*!< BHIP_LN_RX_DP_H_RSTB_OV_VAL */
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_LN_RX_DP_H_RSTB_OV_VAL_SHIFT 2
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_LN_TX_H_RSTB_OV_VAL_MASK 0x00000002 /*!< BHIP_LN_TX_H_RSTB_OV_VAL */
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_LN_TX_H_RSTB_OV_VAL_SHIFT 1
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_LN_RX_H_RSTB_OV_VAL_MASK 0x00000001 /*!< BHIP_LN_RX_H_RSTB_OV_VAL */
#define PP_PMD_BHIP_LANE_CONTROL0_REGS_BHIP_LN_RX_H_RSTB_OV_VAL_SHIFT 0

#endif /* MILLENIO2_PP_REGS_PUBLIC_H */
