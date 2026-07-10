/**
 * @file    chal_clk_ovrd.c
 * @author  Firmware Team
 * @date    08/13/2018
 * @version 0.1
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief    clock override chal functions
 *
 * @section  chal-capi
 * 
 */

#include "regs_common.h"
#include "utils/logger.h"
#include "utils/hr_time.h"
#include "capi.h"
#include "chal_kp4_fec.h"
#include "common_util.h"

static uint16_t plp_millenio_muxswitch_clksel_oval[4][3] = {
    /* 200g, 100g, 50g */
    {0x0,   0x0,    0x0},
    {0x2,   0x2,    0x1},
    {0x2,   0x1,    0x1},
    {0x4,   0x3,    0x2},
};

static uint32_t plp_millenio_litmt_clken_ovrd_regs[4] = {
    QUAD_SLV01_LITMT_CTL1_REGISTER,
    QUAD_SLV01_LITMT_CTL2_REGISTER,
    QUAD_SLV01_LITMT_CTL3_REGISTER,
    QUAD_SLV01_LITMT_CTL4_REGISTER,
};

static uint32_t plp_millenio_clrcv_clken_ovrd_regs[4] = {
    QUAD_SLV01_CLRCV_CTL1_REGISTER,
    QUAD_SLV01_CLRCV_CTL2_REGISTER,
    QUAD_SLV01_CLRCV_CTL3_REGISTER,
    QUAD_SLV01_CLRCV_CTL4_REGISTER,
};

static uint32_t plp_millenio_cltmt_clken_ovrd_regs[4] = {
    QUAD_SLV01_CLTMT_CTL1_REGISTER,
    QUAD_SLV01_CLTMT_CTL2_REGISTER,
    QUAD_SLV01_CLTMT_CTL3_REGISTER,
    QUAD_SLV01_CLTMT_CTL4_REGISTER,
};

static uint32_t plp_millenio_lircv_clken_ovrd_regs[4] = {
    QUAD_SLV01_LIRCV_CTL1_REGISTER,
    QUAD_SLV01_LIRCV_CTL2_REGISTER,
    QUAD_SLV01_LIRCV_CTL3_REGISTER,
    QUAD_SLV01_LIRCV_CTL4_REGISTER,
};


/**
* Use QUAD_SLV01_TOP_1_REGS / QUAD_SLV01_TOP_0_REGS for base_addr
*/
return_result_t plp_millenio_chal_clkovrd_clrcv_clk66_enable (const phy_info_t* phy_info_ptr, uint8_t bndl_mask, uint8_t enable)
{
    uint16_t wmask, wdata;
    uint8_t bndl;

    wmask = 0x198; /* oval/ovrd @3/4 for clk66_muxed_clken ; oval/ovrd @7/8 for clk66_muxed_fec_clken */
    wdata = (enable) ? wmask : 0; /* ovrd=oval=enable */
    for (bndl=0; bndl<4; bndl++) {
        if (msbmask(bndl) & bndl_mask) {
            if (bndl==3) {
                wmask = 0x330; /* oval/ovrd @4/5 for clk66_muxed_clken ; oval/ovrd @8/9 for clk66_muxed_fec_clken  */
                wdata = (enable) ? wmask : 0; /* ovrd=oval=enable */
            }
            hsip_wr_fields(phy_info_ptr, plp_millenio_clrcv_clken_ovrd_regs[bndl], wmask, wdata);
        }
    }

    return RR_SUCCESS;
}


/**
* Use QUAD_SLV01_TOP_1_REGS / QUAD_SLV01_TOP_0_REGS for base_addr
*/
return_result_t plp_millenio_chal_clkovrd_cltmt_clk66_enable (const phy_info_t* phy_info_ptr, uint8_t bndl_mask, uint8_t enable)
{
    uint16_t wmask, wdata;
    uint8_t bndl;

    wmask = 0x18; /* oval/ovrd @3/4 for clk66_muxed_clken  */
    wdata = (enable) ? wmask : 0; /* ovrd=oval=enable */
    for (bndl=0; bndl<4; bndl++) {
        if (msbmask(bndl) & bndl_mask) {
            hsip_wr_fields(phy_info_ptr, plp_millenio_cltmt_clken_ovrd_regs[bndl], wmask, wdata);
        }
    }

    /* oval/ovrd - ln0 @8..9; ln1 @10..11; ln2 @12..13; ln3 @14..15 for for clk66_muxed_fec_clken */
    wmask = wdata = 0;
    for (bndl=0; bndl<4; bndl++) {
        if (msbmask(bndl) & bndl_mask) {
            wmask |= (0x300) << (bndl*2);
        }
    }
    wdata = (enable) ? wmask : 0; /* ovrd=oval=enable */
    hsip_wr_fields(phy_info_ptr, QUAD_SLV01_CLTMT_CTL_16_REGISTER, wmask, wdata);

    return RR_SUCCESS;
}


/**
 * Use QUAD_SLV01_TOP_1_REGS / QUAD_SLV01_TOP_0_REGS for base_addr
 */
return_result_t plp_millenio_chal_clkovrd_litmt_clk66_enable (const phy_info_t* phy_info_ptr, uint8_t bndl_mask, uint8_t enable)
{
    uint16_t wmask, wdata;
    uint8_t bndl;

    wmask = 0x198; /* oval/ovrd @3/4 for clk66_muxed_clken ; oval/ovrd @7/8 for clk66_muxed_fec_clken */
    wdata = (enable) ? wmask : 0; /* ovrd=oval=enable */
    for (bndl=0; bndl<4; bndl++) {
        if (msbmask(bndl) & bndl_mask) {
            hsip_wr_fields(phy_info_ptr, plp_millenio_litmt_clken_ovrd_regs[bndl], wmask, wdata);
        }
    }

    return RR_SUCCESS;
}


/**
 * Use QUAD_SLV01_TOP_1_REGS / QUAD_SLV01_TOP_0_REGS for base_addr
 */
return_result_t plp_millenio_chal_clkovrd_lircv_clk66_enable (const phy_info_t* phy_info_ptr, uint8_t bndl_mask, uint8_t enable)
{
    uint16_t wmask, wdata;
    uint8_t bndl;

    wmask = 0x198; /* oval/ovrd @3/4 for clk66_muxed_clken ; oval/ovrd @7/8 for clk66_muxed_fec_clken */
    wdata = (enable) ? wmask : 0; /* ovrd=oval=enable */
    for (bndl=0; bndl<4; bndl++) {
        if (msbmask(bndl) & bndl_mask) {
            hsip_wr_fields(phy_info_ptr, plp_millenio_lircv_clken_ovrd_regs[bndl], wmask, wdata);
        }
    }

    return RR_SUCCESS;
}


/**
 * Use QUAD_SLV01_TOP_1_REGS / QUAD_SLV01_TOP_0_REGS for base_addr
 */
return_result_t plp_millenio_chal_clkovrd_muxswitch_clk66_muxsel (const phy_info_t* phy_info_ptr, uint8_t bndl_mask, capi_function_mode_t func_mode, uint8_t enable)
{
    uint16_t wmask, wdata;
    uint8_t bndl, bndl_m4;

    /* ovrd/oval - ln0 @3/2..0; ln1 @7/6..4; ln2 @11/10..8; ln3 @15/14..12
       ln0 ovrd = 0
       ln1 ovrd = 1; oval=1 @ln1_clk; oval=2 @ln0_clk
       ln2 ovrd = 1; oval=1 @ln2_clk; oval=2 @ln0_clk
       ln3 ovrd = 1; oval=2 @ln3_clk; oval=3 @ln2_clk; oval=4 @ln0_clk */
    wmask = wdata = 0;
    for (bndl=1; (bndl<4); bndl++) {  
        bndl_m4 = (bndl << 2);
        if (msbmask(bndl) & bndl_mask) {
            wmask |= (0xF) << (bndl_m4);
            if (func_mode==CAPI_MODE_200G) {
                wdata |= (0x8 | plp_millenio_muxswitch_clksel_oval[bndl][0]) << (bndl_m4);
            } else if (func_mode==CAPI_MODE_100G) {
                wdata |= (0x8 | plp_millenio_muxswitch_clksel_oval[bndl][1]) << (bndl_m4);
            } else {    /* 50G */
                wdata |= (0x8 | plp_millenio_muxswitch_clksel_oval[bndl][2]) << (bndl_m4);
            }
        }
    }
    if (wmask) {
        wdata = (enable) ? wdata : 0;
        hsip_wr_fields(phy_info_ptr, QUAD_SLV01_LITMT_CTL6_REGISTER, wmask, wdata);
    }

    return RR_SUCCESS;
}


/**
 * Use QUAD_SLV01_TOP_1_REGS / QUAD_SLV01_TOP_0_REGS for base_addr
 */
return_result_t plp_millenio_chal_clkovrd_premux_clk66_enable (const phy_info_t* phy_info_ptr, uint8_t inst, uint8_t bndl_mask, uint8_t enable)
{
    uint16_t wmask, wdata;
    uint8_t bndl;
    uint32_t regaddr;

    /* premuxQ_clken ovrd/oval - bndl0 @8/12; bndl1 @9/13; bndl2 @10/14; bndl3 @11/15 */
    wmask = wdata = 0;
    for (bndl=0; bndl<4; bndl++) {
        if (msbmask(bndl) & bndl_mask) {
            wmask |= (0x1100) << (bndl);
        }
    }
    if (wmask) {
        wdata = (enable) ? wmask : 0;   /* ovrd/oval=1 */
        regaddr = (inst) ? QUAD_SLV01_PCS_FEC_CLKRST_CLRCV_CTL11_REGISTER : QUAD_SLV01_PCS_FEC_CLKRST_CLRCV_CTL12_REGISTER;
        hsip_wr_fields(phy_info_ptr, regaddr, wmask, wdata);
    }

    return RR_SUCCESS;
}
