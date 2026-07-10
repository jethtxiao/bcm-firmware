/**
 *
 * @file    chal_pcs.c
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
#include "common_util.h"
#include "chal_pcs.h"

static uint16_t plp_millenio_pcsrx_lane_map_fmask[2] = {0x001f, 0x1f00};
static uint8_t plp_millenio_pcsrx_lane_map_fshift[2] = {0, 8};

static uint32_t plp_millenio_egr_premux_ber_cnt_lsb_regs [4] = /* 0..15 */
{
    PCS_PREMUX_BNDL0_HI_BER_LSB_CNTR_REGISTER,
    PCS_PREMUX_BNDL1_HI_BER_LSB_CNTR_REGISTER,
    PCS_PREMUX_BNDL2_HI_BER_LSB_CNTR_REGISTER,
    PCS_PREMUX_BNDL3_HI_BER_LSB_CNTR_REGISTER
};
static uint32_t plp_millenio_egr_premux_ber_cnt_msb_regs [4] = /* 0..5 */
{
    PCS_PREMUX_BNDL0_HI_BER_MSB_CNTR_REGISTER,
    PCS_PREMUX_BNDL1_HI_BER_MSB_CNTR_REGISTER,
    PCS_PREMUX_BNDL2_HI_BER_MSB_CNTR_REGISTER,
    PCS_PREMUX_BNDL3_HI_BER_MSB_CNTR_REGISTER
};

static uint32_t plp_millenio_egr_premux_ber_cnt_clr_regs [4] = /* fmask=0x20; fshift=5 */
{
    PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER,
    PCS_PREMUX_BNDL1_DEFT_GEN_CNFG_REGISTER,
    PCS_PREMUX_BNDL2_DEFT_GEN_CNFG_REGISTER,
    PCS_PREMUX_BNDL3_DEFT_GEN_CNFG_REGISTER
};

static uint16_t plp_millenio_egr_pcsrx_hiber_sticky_bitmask [4] = {0x4, 0x20, 0x200, 0x2000};

static uint32_t plp_millenio_igr_dmux_ber_cnt_lsb_regs [4] = /* 0..15 */
{
    QUAD_SLV01_PCSDMUX_BNDL0_HI_BER_LSB_CNTR_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL1_HI_BER_LSB_CNTR_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL2_HI_BER_LSB_CNTR_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL3_HI_BER_LSB_CNTR_REGISTER_PCS_DMUX_ING
};
static uint32_t plp_millenio_igr_dmux_ber_cnt_msb_regs [4] = /* 0..5 */
{
    QUAD_SLV01_PCSDMUX_BNDL0_HI_BER_MSB_CNTR_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL1_HI_BER_MSB_CNTR_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL2_HI_BER_MSB_CNTR_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL3_HI_BER_MSB_CNTR_REGISTER_PCS_DMUX_ING
};

static uint32_t plp_millenio_igr_dmux_ber_cnt_clr_regs [4] = /* fmask=0x20; fshift=5 */
{
    QUAD_SLV01_PCSDMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL1_DEFT_GEN_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL2_DEFT_GEN_CNFG_REGISTER_PCS_DMUX_ING,
    QUAD_SLV01_PCSDMUX_BNDL3_DEFT_GEN_CNFG_REGISTER_PCS_DMUX_ING
};

static uint32_t plp_millenio_egr_pcsrx_lane_irq_micro_regs [4][2] = 
{
    { QUAD_SLV01_CL0_PCSRCV_LANE0_IRQ_STS_REG_IRQ_MICRO , QUAD_SLV01_CL1_PCSRCV_LANE0_IRQ_STS_REG_IRQ_MICRO },
    { QUAD_SLV01_CL0_PCSRCV_LANE1_IRQ_STS_REG_IRQ_MICRO , QUAD_SLV01_CL1_PCSRCV_LANE1_IRQ_STS_REG_IRQ_MICRO },
    { QUAD_SLV01_CL0_PCSRCV_LANE2_IRQ_STS_REG_IRQ_MICRO , QUAD_SLV01_CL1_PCSRCV_LANE2_IRQ_STS_REG_IRQ_MICRO },
    { QUAD_SLV01_CL0_PCSRCV_LANE3_IRQ_STS_REG_IRQ_MICRO , QUAD_SLV01_CL1_PCSRCV_LANE3_IRQ_STS_REG_IRQ_MICRO }
};

static uint32_t plp_millenio_igr_pcsrx_lane_irq_micro_regs [4] = 
{
    QUAD_SLV01_LI_PCSRCV_LANE0_IRQ_STS_REG_IRQ_MICRO,
    QUAD_SLV01_LI_PCSRCV_LANE1_IRQ_STS_REG_IRQ_MICRO,
    QUAD_SLV01_LI_PCSRCV_LANE2_IRQ_STS_REG_IRQ_MICRO,
    QUAD_SLV01_LI_PCSRCV_LANE3_IRQ_STS_REG_IRQ_MICRO
};

static uint32_t plp_millenio_egr_pcsrx_lane_irq_int_regs [4][2] = {  
    { QUAD_SLV01_CL0_PCSRCV_LANE0_IRQ_STS_REG_IRQ_INT , QUAD_SLV01_CL1_PCSRCV_LANE0_IRQ_STS_REG_IRQ_INT },
    { QUAD_SLV01_CL0_PCSRCV_LANE1_IRQ_STS_REG_IRQ_INT , QUAD_SLV01_CL1_PCSRCV_LANE1_IRQ_STS_REG_IRQ_INT },
    { QUAD_SLV01_CL0_PCSRCV_LANE2_IRQ_STS_REG_IRQ_INT , QUAD_SLV01_CL1_PCSRCV_LANE2_IRQ_STS_REG_IRQ_INT },
    { QUAD_SLV01_CL0_PCSRCV_LANE3_IRQ_STS_REG_IRQ_INT , QUAD_SLV01_CL1_PCSRCV_LANE3_IRQ_STS_REG_IRQ_INT }
};

static uint32_t plp_millenio_igr_pcsrx_lane_irq_int_regs [4] = {     
    QUAD_SLV01_LI_PCSRCV_LANE0_IRQ_STS_REG_IRQ_INT,
    QUAD_SLV01_LI_PCSRCV_LANE1_IRQ_STS_REG_IRQ_INT,
    QUAD_SLV01_LI_PCSRCV_LANE2_IRQ_STS_REG_IRQ_INT,
    QUAD_SLV01_LI_PCSRCV_LANE3_IRQ_STS_REG_IRQ_INT
};

static uint32_t plp_millenio_egr_pcsrx_dskwerr_irq_micro_regs [4][2] = 
{
    { QUAD_SLV01_CL0_PCSRCV_DSKW0_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO , QUAD_SLV01_CL1_PCSRCV_DSKW0_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO },
    { QUAD_SLV01_CL0_PCSRCV_DSKW0_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO , QUAD_SLV01_CL1_PCSRCV_DSKW0_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO },
    { QUAD_SLV01_CL0_PCSRCV_DSKW1_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO , QUAD_SLV01_CL1_PCSRCV_DSKW1_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO },
    { QUAD_SLV01_CL0_PCSRCV_DSKW1_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO , QUAD_SLV01_CL1_PCSRCV_DSKW1_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO }
};

static uint32_t plp_millenio_igr_pcsrx_dskwerr_irq_micro_regs [4] = 
{
    QUAD_SLV01_LI_PCSRCV_DSKW0_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO,
    QUAD_SLV01_LI_PCSRCV_DSKW0_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO,
    QUAD_SLV01_LI_PCSRCV_DSKW1_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO,
    QUAD_SLV01_LI_PCSRCV_DSKW1_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO 
};

static uint32_t plp_millenio_pcsrx_block_lock_stat_regs [4] = 
{
    PCS_RCV_PCS_RCV_BLOCK_LOCK_LIVE_STAT0_REGISTER,
    PCS_RCV_PCS_RCV_BLOCK_LOCK_LIVE_STAT0_REGISTER,
    PCS_RCV_PCS_RCV_BLOCK_LOCK_LIVE_STAT1_REGISTER,
    PCS_RCV_PCS_RCV_BLOCK_LOCK_LIVE_STAT1_REGISTER,
};

static uint32_t plp_millenio_pcsrx_am_lock_stat_regs [4] = 
{
    PCS_RCV_PCS_RCV_AM_LOCK_LIVE_STAT0_REGISTER,
    PCS_RCV_PCS_RCV_AM_LOCK_LIVE_STAT0_REGISTER,
    PCS_RCV_PCS_RCV_AM_LOCK_LIVE_STAT1_REGISTER,
    PCS_RCV_PCS_RCV_AM_LOCK_LIVE_STAT1_REGISTER,
};

static uint32_t plp_millenio_pcsrx_bip8_cnt_regs [20] = 
{
    PCS_RCV_PCS_RCV_PCSL0_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL1_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL2_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL3_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL4_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL5_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL6_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL7_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL8_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL9_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL10_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL11_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL12_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL13_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL14_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL15_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL16_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL17_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL18_AM_BIP_ERR_CNT_STAT_REGISTER,
    PCS_RCV_PCS_RCV_PCSL19_AM_BIP_ERR_CNT_STAT_REGISTER,
};

static uint32_t plp_millenio_pcsrx_skew_stat_regs [20][3] = 
{
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_SKEW0_STAT_MASK ,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_SKEW0_STAT_SHIFT   },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_SKEW1_STAT_MASK ,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_SKEW1_STAT_SHIFT   },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_SKEW2_STAT_MASK ,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_SKEW2_STAT_SHIFT   },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_SKEW3_STAT_MASK ,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_SKEW3_STAT_SHIFT   },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_SKEW4_STAT_MASK ,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_SKEW4_STAT_SHIFT   },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_SKEW5_STAT_MASK ,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_SKEW5_STAT_SHIFT   },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_SKEW6_STAT_MASK ,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_SKEW6_STAT_SHIFT   },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_SKEW7_STAT_MASK ,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_SKEW7_STAT_SHIFT   },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_SKEW8_STAT_MASK ,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_SKEW8_STAT_SHIFT   },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_SKEW9_STAT_MASK ,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_SKEW9_STAT_SHIFT   },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_SKEW10_STAT_MASK,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_SKEW10_STAT_SHIFT  },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_SKEW11_STAT_MASK,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_SKEW11_STAT_SHIFT  },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_SKEW12_STAT_MASK,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_SKEW12_STAT_SHIFT  },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_SKEW13_STAT_MASK,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_SKEW13_STAT_SHIFT  },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_SKEW14_STAT_MASK,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_SKEW14_STAT_SHIFT  },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_SKEW15_STAT_MASK,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_SKEW15_STAT_SHIFT  },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_SKEW16_STAT_MASK,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_SKEW16_STAT_SHIFT  },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_SKEW17_STAT_MASK,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_SKEW17_STAT_SHIFT  },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER_SKEW18_STAT_MASK,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER_SKEW18_STAT_SHIFT  },
    { PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER_SKEW19_STAT_MASK,    PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER_SKEW19_STAT_SHIFT  },
};



/**
* @brief  plp_millenio_chal_egr_pcsrx_igbox_clsn_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl)
* @detail get igbox clsn sticky status for all phy lanes of PCS RCV traffic bundle on egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[in] egr_pcs_rcv_hostline:  pcs_rcv inst for bndl
* @param[out] igbox_clsn_sticky_ptr:  pointer to igbox clsn (one-hot encoded - valid bits 0..3)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_igbox_clsn_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl)
{
    uint32_t reg_addr, rdata;
    uint8_t lane, shift;

    shift = 0;
    for (lane=0; lane<4; lane++) {
        if (msbmask(lane) & lane_bndl) {
            reg_addr = (egr_pcs_rcv_hostline == CW_INST_HOST_0) ? plp_millenio_egr_pcsrx_lane_irq_int_regs[lane][0] : plp_millenio_egr_pcsrx_lane_irq_int_regs[lane][1];
            ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, reg_addr));
            (*igbox_clsn_sticky_ptr) |= (rdata & 0x4000) ? msbmask(shift) : 0;
            shift++;
        }
    }

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_igbox_clsn_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl)
* @detail get igbox clsn sticky status for all phy lanes of PCS RCV traffic bundle on egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[in] egr_pcs_rcv_hostline:  pcs_rcv inst for bndl
* @param[in] igbox_clsn_sticky_ptr:  pointer to igbox clsn (one-hot encoded - valid bits 0..3)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_igbox_clsn_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl)
{
    uint32_t reg_addr, wdata;
    uint8_t lane, shift;

    shift = 0;
    for (lane=0; lane<4; lane++) {
        if (msbmask(lane) & lane_bndl) {
            reg_addr = (egr_pcs_rcv_hostline == CW_INST_HOST_0) ? plp_millenio_egr_pcsrx_lane_irq_int_regs[lane][0] : plp_millenio_egr_pcsrx_lane_irq_int_regs[lane][1];
            wdata = ((*igbox_clsn_sticky_ptr) & msbmask(shift)) ? 0x4000 : 0;
            if (wdata) hsip_wr_reg_(phy_info_ptr, reg_addr, wdata);     /* W1TC - Self clear */
            shift++;
        }
    }

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_igbox_clsn_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, pcs_lane_bndl_t lane_bndl)
* @detail get igbox clsn sticky status for all phy lanes of PCS RCV traffic bundle on ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] igbox_clsn_sticky_ptr:  pointer to igbox clsn (one-hot encoded - valid bits 0..3)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_igbox_clsn_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, pcs_lane_bndl_t lane_bndl)
{
    uint32_t reg_addr, rdata;
    uint8_t lane, shift;

    shift = 0;
    for (lane=0; lane<4; lane++) {
        if (msbmask(lane) & lane_bndl) {
            reg_addr = plp_millenio_igr_pcsrx_lane_irq_int_regs[lane];
            ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, reg_addr));
            (*igbox_clsn_sticky_ptr) |= (rdata & 0x4000) ? msbmask(shift) : 0;
            shift++;
        }
    }

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_igbox_clsn_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, pcs_lane_bndl_t lane_bndl)
* @detail get igbox clsn sticky status for all phy lanes of PCS RCV traffic bundle on ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[in] igbox_clsn_sticky_ptr:  pointer to igbox clsn (one-hot encoded - valid bits 0..3)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_igbox_clsn_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, pcs_lane_bndl_t lane_bndl)
{
    uint32_t reg_addr, wdata;
    uint8_t lane, shift;

    shift = 0;
    for (lane=0; lane<4; lane++) {
        if (msbmask(lane) & lane_bndl) {
            reg_addr = plp_millenio_igr_pcsrx_lane_irq_int_regs[lane];
            wdata = ((*igbox_clsn_sticky_ptr) & msbmask(shift)) ? 0x4000 : 0;
            if (wdata) hsip_wr_reg_(phy_info_ptr, reg_addr, wdata);     /* W1TC - Self clear */
            shift++;
        }
    }

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_pcsrx_phyl_lane_mapping_stat_get (const phy_info_t* phy_info_ptr, uint8_t* pcs_lane_mapping_ptr, pcs_bndl_idx_t lane_idx)
* @detail get lane mapping status for all logical lanes of PCS RCV
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] lane_idx: lane idx for bndl
* @param[in] func_mode:  speed for bndl
* @param[in] pcs_lane_mapping_ptr:  pcs lane mapping status pointer per physical instance of logical lane; valid values from idx=0..<lane_num-1>
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_phyl_lane_mapping_stat_get (const phy_info_t* phy_info_ptr, uint8_t* pcs_lane_mapping_ptr, pcs_bndl_idx_t lane_idx)
{
    uint8_t i, i_div_2, i_mod_2;
    uint16_t rdata = 0;
    uint8_t lane = (uint8_t) (5 * lane_idx);
    uint8_t lane_p5 = lane + 5;

    for (i=lane; i<lane_p5; i++) {
        i_div_2 = i / 2;
        i_mod_2 = i % 2;
        if ((!i_mod_2) || (i==5*lane_idx))
            ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, (PCS_RCV_PCS_RCV_AM_LOCK_LANEID_STAT0_REGISTER + 4*i_div_2)));
        *(pcs_lane_mapping_ptr++)   = (uint8_t) ((rdata & plp_millenio_pcsrx_lane_map_fmask[i_mod_2]) >> plp_millenio_pcsrx_lane_map_fshift[i_mod_2]);
    }

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_pcsrx_phyl_bip_err_count_get (const phy_info_t* phy_info_ptr, uint16_t* bip_err_count_ptr, pcs_bndl_idx_t lane_idx)
* @detail get lane bip error counter for all logical lanes of PCS RCV
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] lane_idx:  lane index; valid values 0..3
* @param[in] func_mode:  speed for bndl
* @param[out] bip_err_count_ptr:  pcs lane bip error counter pointer per physical instance of logical lane; valid values from idx=0..<lane_num-1>
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_phyl_bip_err_count_get (const phy_info_t* phy_info_ptr, uint16_t* bip_err_count_ptr, pcs_bndl_idx_t lane_idx)
{
    uint16_t rdata;
    uint8_t i;
    uint8_t lane = (uint8_t) (5 * lane_idx);
    uint8_t lane_p5 = lane + 5;

    for (i=lane; i<lane_p5; i++) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, plp_millenio_pcsrx_bip8_cnt_regs[i]));
        *(bip_err_count_ptr++) = rdata;
    }

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_pcsrx_bndl_bip_err_count_update (const phy_info_t* phy_info_ptr, pcs_lane_bndl_t lane_bndl)
* @detail clear/latch lane bip error counter for all logical lanes of PCS RCV
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] lane_bndl:  lane mask for bndl
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_bndl_bip_err_count_update (const phy_info_t* phy_info_ptr, pcs_lane_bndl_t lane_bndl)
{
    return_result_t ret_code = RR_SUCCESS;

    switch (lane_bndl) {
    case PCS_2LN_BNDL0:
        hsip_wr_field_(phy_info_ptr, PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER, BIP_CNT_CLEAR, 0x1);  /* Self Clear config */
        break;
    case PCS_2LN_BNDL2:
        hsip_wr_field_(phy_info_ptr, PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER, GRP1_BIP_CNT_CLEAR, 0x1);  /* Self Clear config */
        break;
    case PCS_4LN_BNDL0:
        hsip_wr_field_(phy_info_ptr, PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER, BIP_CNT_CLEAR, 0x1);  /* Self Clear config */
        hsip_wr_field_(phy_info_ptr, PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER, GRP1_BIP_CNT_CLEAR, 0x1);  /* Self Clear config */
        break;
    default:
        ret_code = RR_ERROR_FEATURE_NOT_SUPPORTED;
        break;
    }

    return ret_code;
}

/**
* @brief  plp_millenio_chal_pcsrx_phyl_block_lock_stat_get (const phy_info_t* phy_info_ptr, uint8_t* block_lock_ptr, pcs_bndl_idx_t lane_idx)
* @detail get live status for block lock for all logical lanes for one phy-lane of PCS RCV traffic bundle 
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] block_lock_ptr:  block lock stat pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_phyl_block_lock_stat_get (const phy_info_t* phy_info_ptr, uint8_t* block_lock_ptr, pcs_bndl_idx_t lane_idx)
{
    uint32_t rdata, reg_addr;
    uint8_t lane_idx_mod2 = (lane_idx % 2);

    reg_addr = plp_millenio_pcsrx_block_lock_stat_regs[lane_idx];
    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, reg_addr));
    *block_lock_ptr = (lane_idx_mod2) ? ((rdata & 0x3E0)>>5) : (rdata & 0x1F);    /* fmask = 0x03E0 for block_lock on odd lanes; fmask = 0x001F for block_lock on even lanes */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_block_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail get sticky status for block lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] block_lolock_sticky_ptr:  block lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_phyl_block_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
{
    uint32_t rdata, reg_addr;

    reg_addr = (egr_pcs_rcv_hostline == CW_INST_HOST_0) ? plp_millenio_egr_pcsrx_lane_irq_micro_regs[lane_idx][0] : plp_millenio_egr_pcsrx_lane_irq_micro_regs[lane_idx][1];
    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, reg_addr));
    *block_lolock_sticky_ptr = ((rdata & 0x1F0)>>4);    /* fmask = 0x1f0 for block_lolock */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_block_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail clear sticky status for block lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] block_lolock_sticky_ptr:  block lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_phyl_block_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
{
    uint32_t wdata, reg_addr;

    reg_addr = (egr_pcs_rcv_hostline == CW_INST_HOST_0) ? plp_millenio_egr_pcsrx_lane_irq_micro_regs[lane_idx][0] : plp_millenio_egr_pcsrx_lane_irq_micro_regs[lane_idx][1];
    wdata = (((*block_lolock_sticky_ptr) & 0x1F)<<4);    /* fmask = 0x1f0 for block_lolock */
    if (wdata) hsip_wr_reg_(phy_info_ptr, reg_addr, wdata);

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_block_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, pcs_bndl_idx_t lane_idx)
* @detail get sticky status for block lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] block_lolock_sticky_ptr:  block lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_phyl_block_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, pcs_bndl_idx_t lane_idx)
{
    uint32_t rdata, reg_addr;

    reg_addr = plp_millenio_igr_pcsrx_lane_irq_micro_regs[lane_idx];
    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, reg_addr));
    *block_lolock_sticky_ptr = ((rdata & 0x1F0)>>4);    /* fmask = 0x1f0 for block_lolock */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_phyl_block_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, pcs_bndl_idx_t lane_idx)
* @detail clear sticky status for block lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] block_lolock_sticky_ptr:  block lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_phyl_block_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, pcs_bndl_idx_t lane_idx)
{
    uint32_t wdata, reg_addr;

    reg_addr = plp_millenio_igr_pcsrx_lane_irq_micro_regs[lane_idx];
    wdata = (((*block_lolock_sticky_ptr) & 0x1F)<<4);    /* fmask = 0x1f0 for block_lolock */
    if (wdata) hsip_wr_reg_(phy_info_ptr, reg_addr, wdata);

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_pcsrx_phyl_am_lock_stat_get (const phy_info_t* phy_info_ptr, uint8_t* am_lock_ptr, pcs_bndl_idx_t lane_idx)
* @detail get live status for am lock for all logical lanes for one phy-lane of PCS RCV traffic bundle 
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] am_lock_ptr:  am lock stat pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_phyl_am_lock_stat_get (const phy_info_t* phy_info_ptr, uint8_t* am_lock_ptr, pcs_bndl_idx_t lane_idx)
{
    uint32_t rdata, reg_addr;
    uint8_t lane_idx_mod2 = (lane_idx % 2);

    reg_addr = plp_millenio_pcsrx_am_lock_stat_regs[lane_idx];
    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, reg_addr));
    *am_lock_ptr = (lane_idx_mod2) ? ((rdata & 0x3E0)>>5) : (rdata & 0x1F);    /* fmask = 0x03E0 for am_lock on odd lanes; fmask = 0x001F for am_lock on even lanes */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_am_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail get sticky status for am lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] am_lolock_ptr:  am lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_phyl_am_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
{
    uint32_t rdata, reg_addr;

    reg_addr = (egr_pcs_rcv_hostline == CW_INST_HOST_0) ? plp_millenio_egr_pcsrx_lane_irq_micro_regs[lane_idx][0] : plp_millenio_egr_pcsrx_lane_irq_micro_regs[lane_idx][1];
    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, reg_addr));
    *am_lolock_ptr = ((rdata & 0x3E00)>>9);    /* fmask = 0x3E00 for am_lolock */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_am_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail clear sticky status for am lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] am_lolock_ptr:  am lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_phyl_am_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
{
    uint32_t wdata, reg_addr;

    reg_addr = (egr_pcs_rcv_hostline == CW_INST_HOST_0) ? plp_millenio_egr_pcsrx_lane_irq_micro_regs[lane_idx][0] : plp_millenio_egr_pcsrx_lane_irq_micro_regs[lane_idx][1];
    wdata = (((*am_lolock_ptr) & 0x1F)<<9);    /* fmask = 0x3E00 for am_lolock */
    if (wdata) hsip_wr_reg_(phy_info_ptr, reg_addr, wdata);

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_phyl_am_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, capi_host_inst_t igr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail get sticky status for am lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] am_lolock_ptr:  am lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_phyl_am_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, pcs_bndl_idx_t lane_idx)
{
    uint32_t rdata, reg_addr;

    reg_addr = plp_millenio_igr_pcsrx_lane_irq_micro_regs[lane_idx];
    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, reg_addr));
    *am_lolock_ptr = ((rdata & 0x3E00)>>9);    /* fmask = 0x3E00 for am_lolock */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_phyl_am_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, capi_host_inst_t igr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail clear sticky status for am lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] am_lolock_ptr:  am lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_phyl_am_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, pcs_bndl_idx_t lane_idx)
{
    uint32_t wdata, reg_addr;

    reg_addr = plp_millenio_igr_pcsrx_lane_irq_micro_regs[lane_idx];
    wdata = (((*am_lolock_ptr) & 0x1F)<<9);    /* fmask = 0x3E00 for am_lolock */
    if (wdata) hsip_wr_reg_(phy_info_ptr, reg_addr, wdata);

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_dskw_err_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail get sticky status for dskw error for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_err_ptr:  dskw error sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_phyl_dskw_err_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
{
    uint32_t rdata, reg_addr;
    uint8_t lane_idx_mod2 = lane_idx % 2;

    reg_addr = (egr_pcs_rcv_hostline == CW_INST_HOST_0) ? plp_millenio_egr_pcsrx_dskwerr_irq_micro_regs[lane_idx][0] : plp_millenio_egr_pcsrx_dskwerr_irq_micro_regs[lane_idx][1];
    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, reg_addr));
    *dskw_err_ptr = (lane_idx_mod2) ? ((rdata & 0x3E0)>>5) : (rdata & 0x1F);    /* fmask = 0x03E0 for dskw_err on odd lanes; fmask = 0x001F for dskw_err on even lanes */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_dskw_err_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail clear sticky status for dskw error for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_err_ptr:  dskw error sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_phyl_dskw_err_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
{
    uint32_t wdata, reg_addr;
    uint8_t lane_idx_mod2 = lane_idx % 2;

    reg_addr = (egr_pcs_rcv_hostline == CW_INST_HOST_0) ? plp_millenio_egr_pcsrx_dskwerr_irq_micro_regs[lane_idx][0] : plp_millenio_egr_pcsrx_dskwerr_irq_micro_regs[lane_idx][1];
    wdata = (lane_idx_mod2) ? (((uint16_t)((*dskw_err_ptr) & 0x1F))<<5) : ((*dskw_err_ptr) & 0x1F);    /* fmask = 0x03E0 for dskw_err on odd lanes; fmask = 0x001F for dskw_err on even lanes */
    if (wdata) hsip_wr_reg_(phy_info_ptr, reg_addr, wdata);

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_phyl_dskw_err_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, pcs_bndl_idx_t lane_idx)
* @detail get sticky status for dskw error for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_err_ptr:  dskw error sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_phyl_dskw_err_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, pcs_bndl_idx_t lane_idx)
{
    uint32_t rdata, reg_addr;
    uint8_t lane_idx_mod2 = lane_idx % 2;

    reg_addr = plp_millenio_igr_pcsrx_dskwerr_irq_micro_regs[lane_idx];
    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, reg_addr));
    *dskw_err_ptr = (lane_idx_mod2) ? ((rdata & 0x3E0)>>5) : (rdata & 0x1F);    /* fmask = 0x03E0 for dskw_err on odd lanes; fmask = 0x001F for dskw_err on even lanes */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_phyl_dskw_err_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, pcs_bndl_idx_t lane_idx)
* @detail clear sticky status for dskw error for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_err_ptr:  dskw error sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_phyl_dskw_err_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, pcs_bndl_idx_t lane_idx)
{
    uint32_t wdata, reg_addr;
    uint8_t lane_idx_mod2 = lane_idx % 2;

    reg_addr = plp_millenio_igr_pcsrx_dskwerr_irq_micro_regs[lane_idx];
    wdata = (lane_idx_mod2) ? (((uint16_t)((*dskw_err_ptr) & 0x1F))<<5) : ((*dskw_err_ptr) & 0x1F);    /* fmask = 0x03E0 for dskw_err on odd lanes; fmask = 0x001F for dskw_err on even lanes */
    if (wdata) hsip_wr_reg_(phy_info_ptr, reg_addr, wdata);

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_pcsrx_dskw_align_stat_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_align_ptr, pcs_lane_bndl_t lane_bndl)
* @detail get live status for dskw align for PCS RCV traffic bundle 
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_align_ptr:  dskw align stat pointer
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_dskw_align_stat_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_align_ptr, pcs_lane_bndl_t lane_bndl)
{
    if (lane_bndl != PCS_2LN_BNDL2) {
        ERR_HSIP(*dskw_align_ptr = (uint8_t) hsip_rd_field_(phy_info_ptr, PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER, DSKW0_ALIGN_LIVE_STAT));
    } else {    /* (lane_bndl == PCS_2LN_BNDL2 */
        ERR_HSIP(*dskw_align_ptr = (uint8_t) hsip_rd_field_(phy_info_ptr, PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER, DSKW1_ALIGN_LIVE_STAT));
    }

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_dskw_loa_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl)
* @detail get sticky status for deskew loss-of-alignment of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] egr_pcs_rcv_hostline:  egress pcs_rcv instance from port entry
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_loa_ptr:  dskw loa sticky pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_dskw_loa_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl)
{
    uint32_t reg_addr, rdata;

    reg_addr = (egr_pcs_rcv_hostline == CW_INST_HOST_0) ? QUAD_SLV01_CL0_PCSRCV_DESK_ALIGN_LOSS_IRQ_STS_REG_IRQ_MICRO : QUAD_SLV01_CL1_PCSRCV_DESK_ALIGN_LOSS_IRQ_STS_REG_IRQ_MICRO;
    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, reg_addr));
    *dskw_loa_sticky_ptr = ((lane_bndl == PCS_2LN_BNDL2) ? (rdata & 0x2) : (rdata & 0x1)) ? TRUE : FALSE;

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_dskw_loa_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl)
* @detail clear sticky status for deskew loss-of-alignment of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] egr_pcs_rcv_hostline:  egress pcs_rcv instance from port entry
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_loa_ptr:  dskw loa sticky pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_dskw_loa_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl)
{
    uint32_t reg_addr, wdata;

    reg_addr = (egr_pcs_rcv_hostline == CW_INST_HOST_0) ? QUAD_SLV01_CL0_PCSRCV_DESK_ALIGN_LOSS_IRQ_STS_REG_IRQ_MICRO : QUAD_SLV01_CL1_PCSRCV_DESK_ALIGN_LOSS_IRQ_STS_REG_IRQ_MICRO;
    wdata = (*dskw_loa_sticky_ptr) ? 0x1 : 0;
    if (wdata) {
        if (lane_bndl == PCS_2LN_BNDL2) wdata = (wdata<<1);
        hsip_wr_reg_(phy_info_ptr, reg_addr, wdata);
    }

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_dskw_loa_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, pcs_lane_bndl_t lane_bndl)
* @detail get sticky status for deskew loss-of-alignment of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_loa_ptr:  dskw loa sticky pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_dskw_loa_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, pcs_lane_bndl_t lane_bndl)
{
    uint32_t reg_addr, rdata;

    reg_addr = QUAD_SLV01_LI_PCSRCV_DESK_ALIGN_LOSS_IRQ_STS_REG_IRQ_MICRO;
    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, reg_addr));
    *dskw_loa_sticky_ptr = ((lane_bndl == PCS_2LN_BNDL2) ? (rdata & 0x2) : (rdata & 0x1)) ? TRUE : FALSE;

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_dskw_loa_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, pcs_lane_bndl_t lane_bndl)
* @detail clear sticky status for deskew loss-of-alignment of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] igr_pcs_rcv_hostline:  ingress pcs_rcv instance from port entry
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_loa_ptr:  dskw loa sticky pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_dskw_loa_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, pcs_lane_bndl_t lane_bndl)
{
    uint32_t reg_addr, wdata;

    reg_addr = QUAD_SLV01_LI_PCSRCV_DESK_ALIGN_LOSS_IRQ_STS_REG_IRQ_MICRO;
    wdata = (*dskw_loa_sticky_ptr) ? 0x1 : 0;
    if (wdata) {
        if (lane_bndl == PCS_2LN_BNDL2) wdata = (wdata<<1);
        hsip_wr_reg_(phy_info_ptr, reg_addr, wdata);
    }

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_hiber_stat_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_ptr, pcs_bndl_idx_t bndl)
* @detail get high ber sticky status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use PCS_PREMUX_QUAD
* @param[in] bndl:  premux bndl for traffic
* @param[out] high_ber_ptr:  high ber live status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_hiber_stat_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_ptr, pcs_bndl_idx_t bndl)
{
    uint16_t rdata;

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, PCS_PREMUX_FAULT_LIVE_STAT_REGISTER));
    *high_ber_ptr = (msbmask(2+4*bndl) & rdata) ? TRUE : FALSE;  /* bndl0 @2; bndl1 @6; bndl2 @10; bndl3 @14 */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_hiber_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl)
* @detail get high ber sticky status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use PCS_PREMUX_QUAD
* @param[in] bndl:  premux bndl for traffic
* @param[out] high_ber_sticky_ptr:  high ber sticky status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_hiber_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl)
{
    uint16_t rdata;

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, PCS_PREMUX_FAULT_STKY_STAT_REGISTER));
    *high_ber_sticky_ptr = (plp_millenio_egr_pcsrx_hiber_sticky_bitmask[bndl] & rdata) ? TRUE : FALSE;  /* bndl0 @2; bndl1 @6; bndl2 @10; bndl3 @14 */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_hiber_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl)
* @detail clear high ber sticky status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use PCS_PREMUX_QUAD
* @param[in] bndl:  premux bndl for traffic
* @param[in] high_ber_sticky_ptr:  high ber sticky status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_hiber_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl)
{
    uint16_t rdata;

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, PCS_PREMUX_FAULT_STKY_CLEAR_CNFG_REGISTER));
    rdata |= (uint16_t) msbmask(8+bndl);  /* bndl0 @8; bndl1 @9; bndl2 @10; bndl3 @11 */
    hsip_wr_reg_(phy_info_ptr, PCS_PREMUX_FAULT_STKY_CLEAR_CNFG_REGISTER, rdata);   /* Writing 1 to clear control */
    rdata ^= (uint16_t) msbmask(8+bndl);  /* bndl0 @8; bndl1 @9; bndl2 @10; bndl3 @11 */
    hsip_wr_reg_(phy_info_ptr, PCS_PREMUX_FAULT_STKY_CLEAR_CNFG_REGISTER, rdata);   /* Writing 0 to clear control */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_hiber_stat_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_ptr, pcs_bndl_idx_t bndl)
* @detail get high ber sticky status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[out] high_ber_ptr:  high ber live status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_hiber_stat_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_ptr, pcs_bndl_idx_t bndl)
{
    uint16_t rdata;

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_FAULT_LIVE_STAT_REGISTER_PCS_DMUX_ING));
    *high_ber_ptr = (msbmask(1+2*bndl) & rdata) ? TRUE : FALSE;  /* bndl0 @1; bndl1 @3; bndl2 @5; bndl3 @7 */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_hiber_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl)
* @detail get high ber sticky status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[out] high_ber_sticky_ptr:  high ber sticky status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_hiber_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl)
{
    uint16_t rdata;

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_FAULT_STKY_STAT_REGISTER_PCS_DMUX_ING));
    *high_ber_sticky_ptr = (msbmask(2+4*bndl) & rdata) ? TRUE : FALSE;  /* bndl0 @1; bndl1 @3; bndl2 @5; bndl3 @7 */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_hiber_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl)
* @detail clear high ber sticky status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[in] high_ber_sticky_ptr:  high ber sticky status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_hiber_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl)
{
    uint16_t rdata;

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_FAULT_STKY_CLEAR_CNFG_REGISTER_PCS_DMUX_ING));
    rdata |= (uint16_t) msbmask(2+4*bndl);  /* bndl0 @1; bndl1 @3; bndl2 @5; bndl3 @7 */
    hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_FAULT_STKY_CLEAR_CNFG_REGISTER_PCS_DMUX_ING, rdata);   /* Writing 1 to clear control */
    rdata ^= (uint16_t) msbmask(2+4*bndl);  /* bndl0 @1; bndl1 @3; bndl2 @5; bndl3 @7 */
    hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_PCSDMUX_FAULT_STKY_CLEAR_CNFG_REGISTER_PCS_DMUX_ING, rdata);   /* Writing 0 to clear control */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_ber_cnt_get (const phy_info_t* phy_info_ptr, uint32_t* ber_cnt_ptr, pcs_bndl_idx_t bndl)
* @detail get ber counter for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use PCS_PREMUX_QUAD
* @param[in] bndl:  premux bndl for traffic
* @param[in] func_mode:  speed for bndl
* @param[out] ber_cnt_ptr:  ber counter pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_ber_cnt_get (const phy_info_t* phy_info_ptr, uint32_t* ber_cnt_ptr, pcs_bndl_idx_t bndl)
{
    uint32_t rdata;

    ERR_HSIP(*ber_cnt_ptr  =  hsip_rd_reg_(phy_info_ptr, plp_millenio_egr_premux_ber_cnt_lsb_regs[bndl]));
    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, plp_millenio_egr_premux_ber_cnt_msb_regs[bndl]));
    (*ber_cnt_ptr) |= rdata << 16;

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_ber_cnt_update (const phy_info_t* phy_info_ptr, pcs_bndl_idx_t bndl)
* @detail latch/clear ber counter for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use PCS_PREMUX_QUAD
* @param[in] bndl:  premux bndl for traffic
* @param[in] func_mode:  speed for bndl
* @param[out] ber_cnt_ptr:  ber counter pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_ber_cnt_update (const phy_info_t* phy_info_ptr, pcs_bndl_idx_t bndl)
{
    hsip_wr_fields(phy_info_ptr, plp_millenio_egr_premux_ber_cnt_clr_regs[bndl], 0x20, 0x20);    /* write 1 */
    hsip_wr_fields(phy_info_ptr, plp_millenio_egr_premux_ber_cnt_clr_regs[bndl], 0x20, 0x00);    /* write 0 */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_ber_cnt_get (const phy_info_t* phy_info_ptr, uint32_t* ber_cnt_ptr, pcs_bndl_idx_t bndl)
* @detail get ber counter for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[in] func_mode:  speed for bndl
* @param[out] ber_cnt_ptr:  ber counter pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_ber_cnt_get (const phy_info_t* phy_info_ptr, uint32_t* ber_cnt_ptr, pcs_bndl_idx_t bndl)
{
    uint32_t rdata;

    ERR_HSIP(*ber_cnt_ptr  =  hsip_rd_reg_(phy_info_ptr, plp_millenio_igr_dmux_ber_cnt_lsb_regs[bndl]));
    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, plp_millenio_igr_dmux_ber_cnt_msb_regs[bndl]));
    (*ber_cnt_ptr) |= rdata << 16;

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_igr_pcsrx_ber_cnt_update (const phy_info_t* phy_info_ptr, pcs_bndl_idx_t bndl)
* @detail latch/clear ber counter for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[in] func_mode:  speed for bndl
* @param[out] ber_cnt_ptr:  ber counter pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_ber_cnt_update (const phy_info_t* phy_info_ptr, pcs_bndl_idx_t bndl)
{
    hsip_wr_fields(phy_info_ptr, plp_millenio_igr_dmux_ber_cnt_clr_regs[bndl], 0x20, 0x20);    /* write 1 */
    hsip_wr_fields(phy_info_ptr, plp_millenio_igr_dmux_ber_cnt_clr_regs[bndl], 0x20, 0x00);    /* write 0 */

    return RR_SUCCESS;
}

/**
* @brief  plp_millenio_chal_egr_pcsrx_link_stat_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_ptr, quad_modes_stat_t* quad_modes_stat_ptr, pcs_inst_idx_t inst, pcs_bndl_idx_t bndl)
* @detail get live link status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] inst:  premux instance for traffic
* @param[in] bndl:  premux bndl for traffic
* @param[in] quad_modes_stat_ptr:  functional modes status pointer
* @param[out] link_stat_ptr:  link status live status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_link_stat_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_ptr, quad_modes_stat_t* quad_modes_stat_ptr, pcs_inst_idx_t inst, pcs_bndl_idx_t bndl)
{
    pcs_muxswitch_bndl_fault_t bndl_fault;
    uint16_t fault = 0;

    ERR_HSIP(bndl_fault.words = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_BNDL_FAULT_LIVE_STAT_REGISTER_MUX_SWITCH_EGR_0));

    switch (inst) {
        case PCS_INST0:
            switch (bndl) {
                case PCS_BNDL0:
                    fault = bndl_fault.fields.bndl_h0_fault | 
                            bndl_fault.fields.bndl_h01_fault | 
                            bndl_fault.fields.bndl_h03_fault;
                    break;
                case PCS_BNDL1:
                    fault = bndl_fault.fields.bndl_h1_fault | 
                            (bndl_fault.fields.bndl_h23_fault & quad_modes_stat_ptr->hbundle_2ln_2_m4d);
                    break;
                case PCS_BNDL2:
                    fault = bndl_fault.fields.bndl_h2_fault | 
                            (bndl_fault.fields.bndl_h23_fault & ~quad_modes_stat_ptr->hbundle_2ln_2_m4d) | 
                            (bndl_fault.fields.bndl_h47_fault &  quad_modes_stat_ptr->hbundle_4ln_4_m3d) | 
                            (bndl_fault.fields.bndl_h45_fault &  quad_modes_stat_ptr->hbundle_2ln_4_m4d);
                    break;
                case PCS_BNDL3:
                    fault = bndl_fault.fields.bndl_h3_fault |
                            (bndl_fault.fields.bndl_h67_fault & quad_modes_stat_ptr->hbundle_2ln_6_m4d);
                    break;
            }
            break;
        case PCS_INST1:
            switch (bndl) {
                case PCS_BNDL0:
                    fault = bndl_fault.fields.bndl_h4_fault | 
                            bndl_fault.fields.bndl_h45_fault | 
                            bndl_fault.fields.bndl_h47_fault;
                    break;
                case PCS_BNDL1:
                    fault = bndl_fault.fields.bndl_h5_fault;
                    break;
                case PCS_BNDL2:
                    fault = bndl_fault.fields.bndl_h6_fault | 
                            bndl_fault.fields.bndl_h67_fault;
                    break;
                case PCS_BNDL3:
                    fault = bndl_fault.fields.bndl_h7_fault;
                    break;
            }
            break;
    }

    *link_stat_ptr = (fault) ? CAPI_LINK_STATUS_DOWN : CAPI_LINK_STATUS_UP;

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_chal_egr_pcsrx_link_sticky_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, quad_modes_stat_t* quad_modes_stat_ptr, pcs_inst_idx_t inst, pcs_bndl_idx_t bndl)
 * @detail get sticky link status for PCS traffic bundle
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] inst:  premux instance for traffic
 * @param[in] bndl:  premux bndl for traffic
* @param[in] quad_modes_stat_ptr:  functional modes status pointer
 * @param[out] link_stat_sticky_ptr:  sticky link status pointer 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_egr_pcsrx_link_sticky_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, quad_modes_stat_t* quad_modes_stat_ptr, pcs_inst_idx_t inst, pcs_bndl_idx_t bndl)
{
    pcs_muxswitch_bndl_fault_t bndl_fault;
    uint16_t fault = 0;

    ERR_HSIP(bndl_fault.words = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_BNDL_FAULT1_LH_STAT_REGISTER_MUX_SWITCH_EGR_0));

    switch (inst) {
        case PCS_INST0:
            switch (bndl) {
                case PCS_BNDL0:
                    fault = bndl_fault.fields.bndl_h0_fault | 
                            bndl_fault.fields.bndl_h01_fault | 
                            bndl_fault.fields.bndl_h03_fault;
                    break;
                case PCS_BNDL1:
                    fault = bndl_fault.fields.bndl_h1_fault | 
                            (bndl_fault.fields.bndl_h23_fault & quad_modes_stat_ptr->hbundle_2ln_2_m4d);
                    break;
                case PCS_BNDL2:
                    fault = bndl_fault.fields.bndl_h2_fault | 
                            (bndl_fault.fields.bndl_h23_fault & ~quad_modes_stat_ptr->hbundle_2ln_2_m4d) | 
                            (bndl_fault.fields.bndl_h47_fault &  quad_modes_stat_ptr->hbundle_4ln_4_m3d) | 
                            (bndl_fault.fields.bndl_h45_fault &  quad_modes_stat_ptr->hbundle_2ln_4_m4d);
                    break;
                case PCS_BNDL3:
                    fault = bndl_fault.fields.bndl_h3_fault |
                            (bndl_fault.fields.bndl_h67_fault & quad_modes_stat_ptr->hbundle_2ln_6_m4d);
                    break;
            }
            break;
        case PCS_INST1:
            switch (bndl) {
                case PCS_BNDL0:
                    fault = bndl_fault.fields.bndl_h4_fault | 
                            bndl_fault.fields.bndl_h45_fault | 
                            bndl_fault.fields.bndl_h47_fault;
                    break;
                case PCS_BNDL1:
                    fault = bndl_fault.fields.bndl_h5_fault;
                    break;
                case PCS_BNDL2:
                    fault = bndl_fault.fields.bndl_h6_fault | 
                            bndl_fault.fields.bndl_h67_fault;
                    break;
                case PCS_BNDL3:
                    fault = bndl_fault.fields.bndl_h7_fault;
                    break;
            }
            break;
    }

    *link_stat_sticky_ptr = (fault) ? CAPI_LINK_STATUS_DOWN : CAPI_LINK_STATUS_UP;

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_chal_egr_pcsrx_link_sticky_clr (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, quad_modes_stat_t* quad_modes_stat_ptr, pcs_inst_idx_t inst, pcs_bndl_idx_t bndl)
 * @detail clear sticky link status for PCS traffic bundle
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] inst:  premux instance for traffic
 * @param[in] bndl:  premux bndl for traffic
* @param[in] quad_modes_stat_ptr:  functional modes status pointer
 * @param[in] link_stat_sticky_ptr:  sticky link status pointer 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_egr_pcsrx_link_sticky_clr (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, quad_modes_stat_t* quad_modes_stat_ptr, pcs_inst_idx_t inst, pcs_bndl_idx_t bndl)
{
    uint16_t rdata;
    pcs_muxswitch_bndl_fault_t bndl_fault;

    plp_millenio_util_memset ((void*)&bndl_fault.words, 0, sizeof(uint16_t));

    if (*link_stat_sticky_ptr == CAPI_LINK_STATUS_DOWN) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_BNDL_FAULT1_CLEAR_CNFG_REGISTER_MUX_SWITCH_EGR_0));

        switch (inst) {
            case PCS_INST0:
                switch (bndl) {
                    case PCS_BNDL0:
                        bndl_fault.fields.bndl_h0_fault = bndl_fault.fields.bndl_h01_fault = bndl_fault.fields.bndl_h03_fault = 0x1;
                        break;
                    case PCS_BNDL1:
                        bndl_fault.fields.bndl_h1_fault = 0x1; 
                        bndl_fault.fields.bndl_h23_fault = (quad_modes_stat_ptr->hbundle_2ln_2_m4d);
                        break;
                    case PCS_BNDL2:
                        bndl_fault.fields.bndl_h2_fault = 0x1; 
                        bndl_fault.fields.bndl_h23_fault = (quad_modes_stat_ptr->hbundle_2ln_2_m4d) ? 0x0 : 0x1;
                        bndl_fault.fields.bndl_h47_fault = (quad_modes_stat_ptr->hbundle_4ln_4_m3d); 
                        bndl_fault.fields.bndl_h45_fault = (quad_modes_stat_ptr->hbundle_2ln_4_m4d);
                        break;
                    case PCS_BNDL3:
                        bndl_fault.fields.bndl_h3_fault = 0x1;
                        bndl_fault.fields.bndl_h67_fault = (quad_modes_stat_ptr->hbundle_2ln_6_m4d);
                        break;
                }
                break;
            case PCS_INST1:
                switch (bndl) {
                    case PCS_BNDL0:
                        bndl_fault.fields.bndl_h4_fault = bndl_fault.fields.bndl_h45_fault = bndl_fault.fields.bndl_h47_fault = 0x1;
                        break;
                    case PCS_BNDL1: 
                        bndl_fault.fields.bndl_h5_fault = 0x1;
                        break;
                    case PCS_BNDL2:
                        bndl_fault.fields.bndl_h6_fault = bndl_fault.fields.bndl_h67_fault = 0x1;
                        break;
                    case PCS_BNDL3: 
                        bndl_fault.fields.bndl_h7_fault = 0x1;
                        break;
                }
                break;
        }

        rdata |= bndl_fault.words;
        hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_BNDL_FAULT1_CLEAR_CNFG_REGISTER_MUX_SWITCH_EGR_0, rdata);   /* Writing 1 to clear control */
        rdata ^= bndl_fault.words;
        hsip_wr_reg_(phy_info_ptr, QUAD_SLV01_BNDL_FAULT1_CLEAR_CNFG_REGISTER_MUX_SWITCH_EGR_0, rdata);   /* Writing 0 to clear control */
    }

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_chal_igr_pcsrx_link_stat_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_ptr, pcs_bndl_idx_t bndl)
 * @detail get live link status for PCS traffic bundle
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] bndl:  premux bndl for traffic
 * @param[out] link_stat_ptr:  link status live status pointer 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_igr_pcsrx_link_stat_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_ptr, pcs_bndl_idx_t bndl)
{
    uint16_t rdata;

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_FAULT_LIVE_STAT_REGISTER_PCS_DMUX_ING));
    *link_stat_ptr = (msbmask(8+bndl) & rdata) ? CAPI_LINK_STATUS_DOWN : CAPI_LINK_STATUS_UP;  /* bndl0 @8; bndl1 @9; bndl2 @10; bndl3 @11 */

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_chal_igr_pcsrx_link_sticky_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, pcs_bndl_idx_t bndl)
 * @detail get sticky link status for PCS traffic bundle
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] bndl:  premux bndl for traffic
 * @param[out] link_stat_sticky_ptr:  sticky link status pointer 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_igr_pcsrx_link_sticky_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, pcs_bndl_idx_t bndl)
{
    uint16_t rdata;

    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, QUAD_SLV01_FAULT_STKY_STAT_REGISTER_PCS_DMUX_ING));
    *link_stat_sticky_ptr = (msbmask(8+bndl) & rdata) ? CAPI_LINK_STATUS_DOWN : CAPI_LINK_STATUS_UP;  /* bndl0 @8; bndl1 @9; bndl2 @10; bndl3 @11 */

    return RR_SUCCESS;
}

/**
 * @brief  plp_millenio_chal_igr_pcsrx_link_sticky_clr (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, pcs_bndl_idx_t bndl)
 * @detail clear sticky link status for PCS traffic bundle
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] bndl:  premux bndl for traffic
 * @param[in] link_stat_sticky_ptr:  sticky link status pointer 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_igr_pcsrx_link_sticky_clr (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, pcs_bndl_idx_t bndl)
{
    uint16_t wmask;

    if (*link_stat_sticky_ptr == CAPI_LINK_STATUS_DOWN) {
        wmask = msbmask(12+bndl);
        hsip_wr_fields(phy_info_ptr, QUAD_SLV01_PCSDMUX_FAULT_STKY_CLEAR_CNFG_REGISTER_PCS_DMUX_ING, wmask, wmask); /* Writing 1 to clear control */
        /* coverity[bit_and_with_zero] */
        hsip_wr_fields(phy_info_ptr, QUAD_SLV01_PCSDMUX_FAULT_STKY_CLEAR_CNFG_REGISTER_PCS_DMUX_ING, wmask, 0);     /* Writing 0 to clear control */
    }

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_chal_quad_modes_get (const phy_info_t* phy_info_ptr, quad_modes_stat_t* quad_modes_stat_ptr, uint8_t quad)
 * @detail get function for functions modes status for one quad
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use OCTAL_TOP_REGS
 * @param[in] quad:  logical quad number
 * @param[in] quad_modes_stat_ptr:  functional modes status pointer 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_quad_modes_get (const phy_info_t* phy_info_ptr, quad_modes_stat_t* quad_modes_stat_ptr, uint8_t quad) 
{
    return_result_t retVal = RR_SUCCESS;
    uint16_t rdata;
    bool hbundle_4ln_0_m3d_internal; 
    bool hbundle_4ln_4_m3d_internal; 
    bool hbundle_4ln_8_m3d_internal; 
    bool hbundle_4ln_12_m3d_internal; 
    bool hbundle_2ln_0_m4d_internal; 
    bool hbundle_2ln_2_m4d_internal; 
    bool hbundle_2ln_4_m4d_internal; 
    bool hbundle_2ln_6_m4d_internal; 
    bool hbundle_2ln_8_m4d_internal; 
    bool hbundle_2ln_10_m4d_internal; 
    bool hbundle_2ln_12_m4d_internal; 
    bool hbundle_2ln_14_m4d_internal; 


    ERR_HSIP(rdata = (uint16_t) hsip_rd_reg_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER));

    hbundle_4ln_0_m3d_internal  = (uint8_t) hsip_get_field_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER, HBUNDLE_4LN_0_M3DR_LIVE_STAT, rdata); 
    hbundle_4ln_4_m3d_internal  = (uint8_t) hsip_get_field_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER, HBUNDLE_4LN_4_M3DR_LIVE_STAT, rdata); 
    hbundle_4ln_8_m3d_internal  = (uint8_t) hsip_get_field_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER, HBUNDLE_4LN_8_M3DR_LIVE_STAT, rdata); 
    hbundle_4ln_12_m3d_internal = (uint8_t) hsip_get_field_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER, HBUNDLE_4LN_12_M3DR_LIVE_STAT, rdata);
    hbundle_2ln_0_m4d_internal  = (uint8_t) hsip_get_field_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER, HBUNDLE_2LN_0_M4DR_LIVE_STAT, rdata); 
    hbundle_2ln_2_m4d_internal  = (uint8_t) hsip_get_field_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER, HBUNDLE_2LN_2_M4DR_LIVE_STAT, rdata); 
    hbundle_2ln_4_m4d_internal  = (uint8_t) hsip_get_field_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER, HBUNDLE_2LN_4_M4DR_LIVE_STAT, rdata); 
    hbundle_2ln_6_m4d_internal  = (uint8_t) hsip_get_field_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER, HBUNDLE_2LN_6_M4DR_LIVE_STAT, rdata); 
    hbundle_2ln_8_m4d_internal  = (uint8_t) hsip_get_field_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER, HBUNDLE_2LN_8_M4DR_LIVE_STAT, rdata); 
    hbundle_2ln_10_m4d_internal = (uint8_t) hsip_get_field_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER, HBUNDLE_2LN_10_M4DR_LIVE_STAT, rdata);
    hbundle_2ln_12_m4d_internal = (uint8_t) hsip_get_field_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER, HBUNDLE_2LN_12_M4DR_LIVE_STAT, rdata);
    hbundle_2ln_14_m4d_internal = (uint8_t) hsip_get_field_(phy_info_ptr, MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER, HBUNDLE_2LN_14_M4DR_LIVE_STAT, rdata);


    quad_modes_stat_ptr->hbundle_4ln_0_m3d = (quad) ? hbundle_4ln_8_m3d_internal  : hbundle_4ln_0_m3d_internal; 
    quad_modes_stat_ptr->hbundle_4ln_4_m3d = (quad) ? hbundle_4ln_12_m3d_internal : hbundle_4ln_4_m3d_internal; 
    quad_modes_stat_ptr->hbundle_2ln_0_m4d = (quad) ? hbundle_2ln_8_m4d_internal  : hbundle_2ln_0_m4d_internal; 
    quad_modes_stat_ptr->hbundle_2ln_2_m4d = (quad) ? hbundle_2ln_10_m4d_internal : hbundle_2ln_2_m4d_internal; 
    quad_modes_stat_ptr->hbundle_2ln_4_m4d = (quad) ? hbundle_2ln_12_m4d_internal : hbundle_2ln_4_m4d_internal; 
    quad_modes_stat_ptr->hbundle_2ln_6_m4d = (quad) ? hbundle_2ln_14_m4d_internal : hbundle_2ln_6_m4d_internal; 

    return retVal;
}

/**
* @brief  plp_millenio_chal_pcsrx_phyl_skew_stat_get (const phy_info_t* phy_info_ptr, uint8_t* skew_stat_ptr, pcs_bndl_idx_t lane_idx)
* @detail get lane skew status for all logical lanes of PCS RCV
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] lane_idx:  lane index; valid values 0..3 
* @param[out] skew_stat_ptr:  pcs lane skew status pointer per physical instance of logical lane; valid values from idx=0..<lane_num-1>
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_phyl_skew_stat_get (const phy_info_t* phy_info_ptr, uint8_t* skew_stat_ptr, pcs_bndl_idx_t lane_idx)
{
    uint16_t rdata;
    uint8_t i;
    uint8_t lane = (uint8_t) (5 * lane_idx);
    uint8_t lane_p5 = lane + 5;

    for (i=lane; i<lane_p5; i++) {
        ERR_HSIP(rdata = (uint16_t) hsip_rd_fields(phy_info_ptr, plp_millenio_pcsrx_skew_stat_regs[i][0], plp_millenio_pcsrx_skew_stat_regs[i][1]));
        *(skew_stat_ptr++) = (rdata >> plp_millenio_pcsrx_skew_stat_regs[i][2]) & 0x1F;
    }

    return RR_SUCCESS;
}


