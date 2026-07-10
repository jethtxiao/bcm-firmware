/****************************************************************************
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
****************************************************************************/

/**
 *       Millenio chip common header file
 *
 * @file chip_common.h
 * @author $Id$
 * @date 12-8-2016
 * @brief This file includes millenio chip level common header
 */

#ifndef CHIP_COMMON_H
#define CHIP_COMMON_H

#ifdef __cplusplus
extern "C" {
#endif
typedef enum chip_mode_e {
    MODE1_J_NRZ_NRZ = 1, /*!<MODE 1 NRZ */
    MODE2_J_PAM_W_FEC = 2, /*!< MODE2 PAM w/FEC */
    MODE3_J_PAM_NO_FEC_E2E = 3, /*!< MODE3 PAM without FEC end-to-end */
    MODE4_4X25G_NRZ_TO_4x25G_NRZ = 4, /*!< 4x25G NRZ -> 4x25G NRZ */
    MODE5_4x25G_NRZ_TO_4x25G_PAM = 5, /*!<4x25G NRZ -> 4x25G PAM */
    MODE7_2x25G_NRZ_TO_1x50G_PAM = 7, /*!<2x25G NRZ -> 1x50G PAM (Repeater, KR4) */
    MODE8_1X50G_PAM_TO_1x50G_PAM = 8, /*!<1X50G PAM -> 1x50G PAM (Repeater, KR4) */
    MODE9_1x53G_PAM_TO_1X53G_PAM = 9, /*!<1x53G PAM -> 1X53G PAM (Repeater, KP4 end-to-end) */
    MODE10_2x25G_NRZ_TO_1x53G_PAM = 10, /*!<2x25G NRZ -> 1x53G PAM  2x25G NRZ */
    MODE12_1x53G_PAM_TO_1x53G_PAM = 12, /*!<1x53G PAM -> 1x53G PAM  1X53G PAM */
    MODE13_1x50G_PAM_TO_1x50G_PAM = 13, /*!<1x50G PAM -> 1x50G PAM (Blackhawk Loopback, KR4 FEC) */
    MODE14_1x53G_PAM_TO_1x53G_PAM = 14, /*!< 1x53G PAM -> 1x53G PAM (Blackhawk Loopback, KP4 FEC)  */
    MODE15_4x25G_NRZ_TO_2x50G_PAM = 15, /*!<4x25G NRZ -> 2x50G PAM (Repeater, KR4 end-to-end) */
    MODE16_4x25G_NRZ_TO_2X53G_PAM = 16, /*!<4x25G NRZ -> 2X53G PAM  4x25G NRZ */
    MODE18_8x25G_NRZ_TO_4x50G_PAM = 18, /*!<8x25G NRZ -> 4x50G PAM (Repeater, KR4 end-to-end)*/
    MODE19_4x50G_PAM_TO_4x50G_PAM = 19, /*!< 4x50G PAM -> 4x50G PAM (Repeater, KR4 end-to-end)*/
    MODE20_4x53G_PAM_TO_4x53G_PAM = 20, /*!< 4x53G PAM -> 4x53G PAM (Repeater, 2 100G KP4 FEC)*/
    MODE21_8x25G_NRZ_TO_4x53G_PAM = 21, /*!< 8x25G NRZ -> 4x53G PAM (2x100G PCS -> 2 KP4 FEC)*/
    MODE22_4x53G_PAM_TO_4x53G_PAM = 22, /*!<4x53G PAM -> 4x53G PAM (2 100G KP4 FEC) 4x53G PAM*/
    MODE24_16x265G_NRZ_TO_8x53G_PAM = 24, /*!<16x26.5G NRZ -> 8x53G PAM (Repeater, 400G FEC)*/
    MODE25_8x53G_PAM_TO_8x53G_PAM = 25, /*!<8x53G PAM -> 8x53G PAM (Repeater, 400G FEC) 8x53G PAM*/
    MODE26_2x25G_NRZ_TO_1x50G_PAM = 26, /*!<  2x25G NRZ -> 1x50G PAM (Blackhawk Loopback, KR4 FEC)*/
    MODE27_2x25G_NRZ_TO_1x53G_PAM = 27, /*!<2x25G NRZ -> 1x53G PAM (Blackhawk Loopback, KP4 FEC)*/
    MODE28_1x53G_PAM_TO_1x53G_PAM = 28, /*!<1x53G PAM -> 1x53G PAM (Blackhawk Loopback, KP4 FEC)*/
    MODE29_2x53G_PAM_TO_2x53G_PAM = 29, /*!< 2x53G PAM -> 2x53G PAM 2x53G PAM*/
    MODE30_2x50G_PAM_TO_2x50G_PAM = 30, /*!< 2x50G PAM -> 2x50G PAM (Repeater, KR4 end-to-end)*/
    MODE31_2x53G_PAM_TO_2x53G_PAM = 31, /*!< 2x53G PAM -> 2x53G PAM (Repeater, KP4 end-to-end)*/
    MODE32_1x25G_28G_NRZ_TO_1x_25G_28 = 32, /*!<1x{25G, 28G} NRZ -> 1x{25G, 28} NRZ (Blackhawk Loopback Repeater)*/
    MODE33_4x25G_NRZ_TO_2x54G_PAM = 33, /*!< 4x25G NRZ -> 2x54G PAM (SFEC, KR or no FEC)*/
    MODE35_2x50G_PAM_TO_2x54G_PAM = 35, /*!< 2x50G PAM -> 2x54G PAM (SFEC, KR4) 2x50G PAM*/
    MODE36_4x265NRZ_TO_2x53G_PAM = 36, /*!<4x26.5NRZ -> 2x53G PAM (Repeater, KP4 end-to-end)*/
    MODE37_2x53G_PAM_TO_2x54G_PAM = 37, /*!< 2x53G PAM -> 2x54G PAM (SFEC)*/
    MODE38_2x53G_PAM_TO_2x57G_PAM = 38, /*!< 2x53G PAM -> 2x57G PAM (SFEC)*/
    MODE39_8x25G_NRZ_TO_4x54G_PAM = 39, /*!<  8x25G NRZ -> 4x54G PAM (SFEC, KR or no FEC)*/
    MODE40_4x50G_PAM_TO_4x54G_PAM = 40, /*!<  4x50G PAM -> 4x54G PAM (SFEC, KR4)*/
    MODE41_4x53G_PAM_TO_4x54G_PAM = 41, /*!< (SFEC) 4x53G PAM   2x100G KP4SFEC*/
    MODE42_4x53G_PAM_TO_4x57G_PAM = 42, /*!<4x53G PAM -> 4x57G PAM (SFEC)*/
    MODE43_16x25G_NRZ_TO_8x54G_PAM = 43, /*!<16x25G NRZ -> 8x54G PAM (SFEC, KR or no FEC) */
    MODE44_8x53G_PAM_TO_8x57G_PAM = 44, /*!<8x53G PAM -> 8x57G PAM (SFEC)*/
    MODE45_1x50G_PAM_TO_2x25G_NRZ = 45, /*!<1x50G PAM --> 2x25G NRZ (KR4)   */
    MODE46_1x20G_NRZ_TO_2x10G_NRZ = 46, /*!<1x20G NRZ --> 2x10G NRZ */
    MODE_MAX,
} chip_mode_t;

typedef enum ref_clk_freq_e {

    CHIP_REF_CLK_156_35M = 0, /*!<0 – 156.25Mhz (Ethernet)       */
    CHIP_REF_CLK_312_5M = 1, /*!<1 – 312.5Mhz (Ethernet)        */
    CHIP_REF_CLK_155_52M = 2, /*!<2 – 155.52Mhz (WAN)            */
    CHIP_REF_CLK_311_04M = 3, /*!<3 – 311.04Mhz (WAN)            */
    CHIP_REF_CLK_106_25M = 4, /*!<4 – 106.25Mhz (Fiber Channel)  */
    CHIP_REF_CLK_212_5M = 5, /*!<5 – 212.5Mhz (Fiber Channel)   */
    CHIP_REF_CLK_425M = 6, /*!<6 – 425Mhz (Fiber Channel)     */
    CHIP_REF_CLK_RESERVED = 7, /*!<7 – Reserved for Future Use    */
    CHIP_REF_CLK_167_38M = 8, /*!<8 – 167.38Mhz (OTU4.4)         */
    CHIP_REF_CLK_167_4107143M = 9, /*!<    CHIP_REF_CLK_167_41M = 8,  167.41Mhz (OTU4.4)         */
    CHIP_REF_CLK_166_7974882M = 10, /*!<(103.125 * (680/637) * (1000/165)) for SFEC only         */
    CHIP_REF_CLK_145_9478M = 11, /*!<(106.25 * (518/544) * (680/637) * (1000/185)) for SFEC only        */
    CHIP_REF_CLK_MAX,
} ref_clk_freq_t;

typedef enum lw_lane_id_e {

    CHIP_LW_LANE_0 = 0,
    CHIP_LW_LANE_1 = 1,
    CHIP_LW_LANE_2 = 2,
    CHIP_LW_LANE_3 = 3,
    CHIP_LW_LANE_MAX,
} lw_lane_id_t;

#ifdef __cplusplus
}
#endif
#endif /*CHIP_COMMON_H*/
