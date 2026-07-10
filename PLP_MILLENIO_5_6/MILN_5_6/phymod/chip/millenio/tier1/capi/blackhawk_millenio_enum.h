/***********************************************************************************
 *                                                                                 *
 * Copyright: (c) 2020 Broadcom.                                                   *
 * Broadcom Proprietary and Confidential. All rights reserved.                     *
 *                                                                                 *
 ***********************************************************************************/

/******************************************************************************
 ******************************************************************************
 *  Revision      :   *
 *                                                                            *
 *  Description   :  Enum types used by Serdes API functions                  *
 *                                                                            *
 ******************************************************************************
 ******************************************************************************/

/** @file blackhawk_millenio_enum.h
 * Enum types used by Serdes API functions
 */

#ifndef BLACKHAWK_MILLENIO_API_ENUM_H
#define BLACKHAWK_MILLENIO_API_ENUM_H

#include "blackhawk_millenio_ipconfig.h"
#ifndef EXCLUDE_STD_HEADERS
#include <stdint.h>
#endif


enum blackhawk_millenio_pll_refclk_enum {
    BLACKHAWK_MILLENIO_PLL_REFCLK_UNKNOWN = 0, /* Refclk value to be determined by API.  */
    BLACKHAWK_MILLENIO_PLL_REFCLK_100MHZ          = (int)0x00100064, /* 100 MHz          */
    BLACKHAWK_MILLENIO_PLL_REFCLK_106P25MHZ       = (int)0x004001A9, /* 106.25 MHz       */
    BLACKHAWK_MILLENIO_PLL_REFCLK_122P88MHZ       = (int)0x01900C00, /* 122.88 MHz       */
    BLACKHAWK_MILLENIO_PLL_REFCLK_125MHZ          = (int)0x0010007D, /* 125 MHz          */
    BLACKHAWK_MILLENIO_PLL_REFCLK_145P947802MHZ   = (int)0x16C0CF85, /* 145.947802 MHz   */
    BLACKHAWK_MILLENIO_PLL_REFCLK_155P52MHZ       = (int)0x01900F30, /* 155.52 MHz       */
    BLACKHAWK_MILLENIO_PLL_REFCLK_156P25MHZ       = (int)0x00400271, /* 156.25 MHz       */
    BLACKHAWK_MILLENIO_PLL_REFCLK_159P375MHZ      = (int)0x008004FB, /* 159.375 MHz      */
    BLACKHAWK_MILLENIO_PLL_REFCLK_161P1328125MHZ  = (int)0x08005091, /* 161.1328125 MHz  */
    BLACKHAWK_MILLENIO_PLL_REFCLK_166P67MHZ       = (int)0x0640411B, /* 166.67 MHz       */
    BLACKHAWK_MILLENIO_PLL_REFCLK_166P7974882MHZ  = (int)0x27D19F0A, /* 166.7974882 MHz  */
    BLACKHAWK_MILLENIO_PLL_REFCLK_167P38MHZ       = (int)0x06404162, /* 167.38 MHz       */
    BLACKHAWK_MILLENIO_PLL_REFCLK_167P4107143MHZ  = (int)0x0380249F, /* 167.4107143 MHz  */
    BLACKHAWK_MILLENIO_PLL_REFCLK_174P703125MHZ   = (int)0x04002BAD, /* 174.703125 MHz   */
    BLACKHAWK_MILLENIO_PLL_REFCLK_212P5MHZ        = (int)0x002001A9, /* 212.5 MHz        */
    BLACKHAWK_MILLENIO_PLL_REFCLK_311p04          = (int)0x01901E60, /* 311.04 MHz       */
    BLACKHAWK_MILLENIO_PLL_REFCLK_312P5MHZ        = (int)0x00200271, /* 312.5 MHz        */
    BLACKHAWK_MILLENIO_PLL_REFCLK_425MHZ          = (int)0x001001A9, /* 425 MHz          */
    BLACKHAWK_MILLENIO_PLL_REFCLK_534MHZ          = (int)0x00100216, /* 534 MHz          */
    BLACKHAWK_MILLENIO_PLL_REFCLK_705MHZ          = (int)0x001002C1, /* 705 MHz          */
    BLACKHAWK_MILLENIO_PLL_REFCLK_175MHZ          = (int)0x001000AF, /* 175 MHz          */
    BLACKHAWK_MILLENIO_PLL_REFCLK_400MHZ          = (int)0x00100190, /* 400 MHz          */
    BLACKHAWK_MILLENIO_PLL_REFCLK_266P67MHZ       = (int)0x0640682B, /* 266.67 MHz       */
    BLACKHAWK_MILLENIO_PLL_REFCLK_156P637MHZ      = (int)0x3E8263DD, /* 156.637 MHz      */
    BLACKHAWK_MILLENIO_PLL_REFCLK_157P844MHZ      = (int)0x0FA09A25, /* 157.844 MHz      */
    BLACKHAWK_MILLENIO_PLL_REFCLK_158P51MHZ       = (int)0x06403DEB, /* 158.51 MHz       */
    BLACKHAWK_MILLENIO_PLL_REFCLK_162P9485MHZ     = (int)0x7D04F909, /* 162.9485 MHz     */
    BLACKHAWK_MILLENIO_PLL_REFCLK_167P331MHZ      = (int)0x3E828DA3, /* 167.331 MHz      */
    BLACKHAWK_MILLENIO_PLL_REFCLK_168P04MHZ       = (int)0x01901069, /* 168.04 MHz       */
    BLACKHAWK_MILLENIO_PLL_REFCLK_169P40905086MHZ = (int)0xD4B8CBF3, /* 169.40905086 MHz */
    BLACKHAWK_MILLENIO_PLL_REFCLK_173P37MHZ       = (int)0x064043B9  /* 173.37 MHz       */
    };


enum blackhawk_millenio_pll_div_enum {
    BLACKHAWK_MILLENIO_PLL_DIV_UNKNOWN = 0, /* Divide value to be determined by API. */
    BLACKHAWK_MILLENIO_PLL_DIV_66         = (int)0x00000042, /* Divide by 66         */
    BLACKHAWK_MILLENIO_PLL_DIV_67         = (int)0x00000043, /* Divide by 67         */
    BLACKHAWK_MILLENIO_PLL_DIV_70         = (int)0x00000046, /* Divide by 70         */
    BLACKHAWK_MILLENIO_PLL_DIV_72         = (int)0x00000048, /* Divide by 72         */
    BLACKHAWK_MILLENIO_PLL_DIV_76         = (int)0x0000004C, /* Divide by 76         */
    BLACKHAWK_MILLENIO_PLL_DIV_73P6       = (int)0x99998049, /* Divide by 73.6       */
    BLACKHAWK_MILLENIO_PLL_DIV_79P2       = (int)0x3333004F, /* Divide by 79.2       */
    BLACKHAWK_MILLENIO_PLL_DIV_80         = (int)0x00000050, /* Divide by 80         */
    BLACKHAWK_MILLENIO_PLL_DIV_82P5       = (int)0x80000052, /* Divide by 82.5       */
    BLACKHAWK_MILLENIO_PLL_DIV_84         = (int)0x00000054, /* Divide by 84         */
    BLACKHAWK_MILLENIO_PLL_DIV_85         = (int)0x00000055, /* Divide by 85         */
    BLACKHAWK_MILLENIO_PLL_DIV_87P5       = (int)0x80000057, /* Divide by 87.5       */
    BLACKHAWK_MILLENIO_PLL_DIV_89P6       = (int)0x99998059, /* Divide by 89.6       */
    BLACKHAWK_MILLENIO_PLL_DIV_90         = (int)0x0000005A, /* Divide by 90         */
    BLACKHAWK_MILLENIO_PLL_DIV_96         = (int)0x00000060, /* Divide by 96         */
    BLACKHAWK_MILLENIO_PLL_DIV_100        = (int)0x00000064, /* Divide by 100        */
    BLACKHAWK_MILLENIO_PLL_DIV_120        = (int)0x00000078, /* Divide by 120        */
    BLACKHAWK_MILLENIO_PLL_DIV_127P401984 = (int)0x66E8807F, /* Divide by 127.401984 */
    BLACKHAWK_MILLENIO_PLL_DIV_128        = (int)0x00000080, /* Divide by 128        */
    BLACKHAWK_MILLENIO_PLL_DIV_132        = (int)0x00000084, /* Divide by 132        */
    BLACKHAWK_MILLENIO_PLL_DIV_134        = (int)0x00000086, /* Divide by 134        */
    BLACKHAWK_MILLENIO_PLL_DIV_140        = (int)0x0000008C, /* Divide by 140        */
    BLACKHAWK_MILLENIO_PLL_DIV_144        = (int)0x00000090, /* Divide by 144        */
    BLACKHAWK_MILLENIO_PLL_DIV_147P2      = (int)0x33330093, /* Divide by 147.2      */
    BLACKHAWK_MILLENIO_PLL_DIV_148        = (int)0x00000094, /* Divide by 148        */
    BLACKHAWK_MILLENIO_PLL_DIV_152        = (int)0x00000098, /* Divide by 152        */
    BLACKHAWK_MILLENIO_PLL_DIV_158P4      = (int)0x6666809E, /* Divide by 158.4      */
    BLACKHAWK_MILLENIO_PLL_DIV_160        = (int)0x000000A0, /* Divide by 160        */
    BLACKHAWK_MILLENIO_PLL_DIV_165        = (int)0x000000A5, /* Divide by 165        */
    BLACKHAWK_MILLENIO_PLL_DIV_168        = (int)0x000000A8, /* Divide by 168        */
    BLACKHAWK_MILLENIO_PLL_DIV_170        = (int)0x000000AA, /* Divide by 170        */
    BLACKHAWK_MILLENIO_PLL_DIV_175        = (int)0x000000AF, /* Divide by 175        */
    BLACKHAWK_MILLENIO_PLL_DIV_178P895958 = (int)0xE55D80B2, /* Divide by 178.895958 */
    BLACKHAWK_MILLENIO_PLL_DIV_180        = (int)0x000000B4, /* Divide by 180        */
    BLACKHAWK_MILLENIO_PLL_DIV_184        = (int)0x000000B8, /* Divide by 184        */
    BLACKHAWK_MILLENIO_PLL_DIV_192        = (int)0x000000C0, /* Divide by 192        */
    BLACKHAWK_MILLENIO_PLL_DIV_198        = (int)0x000000C6, /* Divide by 198        */
    BLACKHAWK_MILLENIO_PLL_DIV_200        = (int)0x000000C8, /* Divide by 200        */
    BLACKHAWK_MILLENIO_PLL_DIV_224        = (int)0x000000E0, /* Divide by 224        */
    BLACKHAWK_MILLENIO_PLL_DIV_240        = (int)0x000000F0, /* Divide by 240        */
    BLACKHAWK_MILLENIO_PLL_DIV_264        = (int)0x00000108, /* Divide by 264        */
    BLACKHAWK_MILLENIO_PLL_DIV_280        = (int)0x00000118, /* Divide by 280        */
    BLACKHAWK_MILLENIO_PLL_DIV_330        = (int)0x0000014A, /* Divide by 330        */
    BLACKHAWK_MILLENIO_PLL_DIV_350        = (int)0x0000015E  /* Divide by 350        */
,    BLACKHAWK_MILLENIO_PLL_DIV_108         = (int)0x0000006C  /* Divide by 108         */
,    BLACKHAWK_MILLENIO_PLL_DIV_110         = (int)0x0000006E  /* Divide by 110         */
,    BLACKHAWK_MILLENIO_PLL_DIV_114         = (int)0x00000072  /* Divide by 114         */
,    BLACKHAWK_MILLENIO_PLL_DIV_115         = (int)0x00000073  /* Divide by 115         */
,    BLACKHAWK_MILLENIO_PLL_DIV_116         = (int)0x00000074  /* Divide by 116         */
,    BLACKHAWK_MILLENIO_PLL_DIV_118         = (int)0x00000076  /* Divide by 118         */
,    BLACKHAWK_MILLENIO_PLL_DIV_122         = (int)0x0000007A  /* Divide by 122         */
,    BLACKHAWK_MILLENIO_PLL_DIV_124         = (int)0x0000007C  /* Divide by 124         */
,    BLACKHAWK_MILLENIO_PLL_DIV_125         = (int)0x0000007D  /* Divide by 125         */
,    BLACKHAWK_MILLENIO_PLL_DIV_126         = (int)0x0000007E  /* Divide by 126         */
,    BLACKHAWK_MILLENIO_PLL_DIV_130         = (int)0x00000082  /* Divide by 130         */
,    BLACKHAWK_MILLENIO_PLL_DIV_135         = (int)0x00000087  /* Divide by 135         */
,    BLACKHAWK_MILLENIO_PLL_DIV_136         = (int)0x00000088  /* Divide by 136         */
,    BLACKHAWK_MILLENIO_PLL_DIV_138         = (int)0x0000008A  /* Divide by 138         */
,    BLACKHAWK_MILLENIO_PLL_DIV_142         = (int)0x0000008E  /* Divide by 142         */
,    BLACKHAWK_MILLENIO_PLL_DIV_145         = (int)0x00000091  /* Divide by 145         */
,    BLACKHAWK_MILLENIO_PLL_DIV_146         = (int)0x00000092  /* Divide by 146         */
,    BLACKHAWK_MILLENIO_PLL_DIV_150         = (int)0x00000096  /* Divide by 150         */
,    BLACKHAWK_MILLENIO_PLL_DIV_154         = (int)0x0000009A  /* Divide by 154         */
,    BLACKHAWK_MILLENIO_PLL_DIV_155         = (int)0x0000009B  /* Divide by 155         */
,    BLACKHAWK_MILLENIO_PLL_DIV_156         = (int)0x0000009C  /* Divide by 156         */
,    BLACKHAWK_MILLENIO_PLL_DIV_156P566176  = (int)0x90F1009C  /* Divide by 156.566176  */
,    BLACKHAWK_MILLENIO_PLL_DIV_158         = (int)0x0000009E  /* Divide by 158         */
,    BLACKHAWK_MILLENIO_PLL_DIV_159P25      = (int)0x4000009F  /* Divide by 159.25      */
,    BLACKHAWK_MILLENIO_PLL_DIV_162         = (int)0x000000A2  /* Divide by 162         */
,    BLACKHAWK_MILLENIO_PLL_DIV_164         = (int)0x000000A4  /* Divide by 164         */
,    BLACKHAWK_MILLENIO_PLL_DIV_166         = (int)0x000000A6  /* Divide by 166         */
,    BLACKHAWK_MILLENIO_PLL_DIV_167         = (int)0x000000A7  /* Divide by 167         */
,    BLACKHAWK_MILLENIO_PLL_DIV_172         = (int)0x000000AC  /* Divide by 172         */
,    BLACKHAWK_MILLENIO_PLL_DIV_174         = (int)0x000000AE  /* Divide by 174         */
,    BLACKHAWK_MILLENIO_PLL_DIV_176         = (int)0x000000B0  /* Divide by 176         */
,    BLACKHAWK_MILLENIO_PLL_DIV_178         = (int)0x000000B2  /* Divide by 178         */
,    BLACKHAWK_MILLENIO_PLL_DIV_182         = (int)0x000000B6  /* Divide by 182         */
,    BLACKHAWK_MILLENIO_PLL_DIV_176P1381476 = (int)0x235D80B0  /* Divide by 176.1381476 */
,    BLACKHAWK_MILLENIO_PLL_DIV_178P896     = (int)0xE56040B2  /* Divide by 178.896     */
,    BLACKHAWK_MILLENIO_PLL_DIV_181P4756672 = (int)0x79C580B5  /* Divide by 181.4756672 */
,    BLACKHAWK_MILLENIO_PLL_DIV_172P8021978 = (int)0xCD5D00AC  /* Divide by 172.8021978 */
,    BLACKHAWK_MILLENIO_PLL_DIV_154P566176  = (int)0x90F1009A  /* Divide by 154.566176  */
};

/** TX AFE Settings Enum */
enum blackhawk_millenio_tx_afe_settings_enum {
    TX_AFE_TAP0,
    TX_AFE_TAP1,
    TX_AFE_TAP2,
    TX_AFE_TAP3,
    TX_AFE_TAP4,
    TX_AFE_TAP5,
    TX_AFE_TAP6,
    TX_AFE_TAP7,
    TX_AFE_TAP8,
    TX_AFE_TAP9,
    TX_AFE_TAP10,
    TX_AFE_TAP11
};

/** TXFIR Tap Enable Enum */
enum blackhawk_millenio_txfir_tap_enable_enum {
    NRZ_LP_3TAP  = 0,
    NRZ_6TAP     = 1,
    PAM4_LP_3TAP = 2,
    PAM4_6TAP    = 3
};

#define BLACKHAWK_MILLENIO_PLL_OPTION_REFCLK_MASK 0xF

/** PLL Configuration Options Enum */
enum blackhawk_millenio_pll_option_enum {
    BLACKHAWK_MILLENIO_PLL_OPTION_NONE              =  0,
    BLACKHAWK_MILLENIO_PLL_OPTION_REFCLK_DOUBLER_EN =  1,
    BLACKHAWK_MILLENIO_PLL_OPTION_REFCLK_DIV2_EN    =  2,
    BLACKHAWK_MILLENIO_PLL_OPTION_REFCLK_DIV4_EN    =  3,
    BLACKHAWK_MILLENIO_PLL_OPTION_DISABLE_VERIFY    = 16
};

#endif
