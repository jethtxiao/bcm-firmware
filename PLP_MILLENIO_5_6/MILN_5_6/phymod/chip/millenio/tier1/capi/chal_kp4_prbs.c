/**
 *
 * @file    chal_kp4_prbs.c
 * @author  Firmware Team
 * @date     02/28/2018
 * @version  1.0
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

#include "regs_common.h"
#include "utils/hr_time.h"
#include "capi_platform_adaptor.h"
#include "capi_common.h"
#include "capi.h"
#include "chal_kp4_prbs.h"
#include "capi_log.h"
#include "common_util.h"

const uint32_t plp_millenio_kp4_tx_prbs_ctrl_reg[4] = {
    FEC_ENC_TOP_KP4_TX_PRBS_CTRL_A_CH0_REG,
    FEC_ENC_TOP_KP4_TX_PRBS_CTRL_A_CH1_REG,
    FEC_ENC_TOP_KP4_TX_PRBS_CTRL_B_CH0_REG,
    FEC_ENC_TOP_KP4_TX_PRBS_CTRL_B_CH1_REG
};

const uint32_t plp_millenio_kp4_tx_prbs_stat_reg[4] = {
    FEC_ENC_TOP_KP4_TX_PRBS_STAT_A_REG,
    FEC_ENC_TOP_KP4_TX_PRBS_STAT_A_REG,
    FEC_ENC_TOP_KP4_TX_PRBS_STAT_B_REG,
    FEC_ENC_TOP_KP4_TX_PRBS_STAT_B_REG
};

const uint32_t plp_millenio_kp4_pmon_csr0_ctrl_reg[4] = {
    FEC_DEC_TOP_PMON_CSR0_A_CH0_REG,
    FEC_DEC_TOP_PMON_CSR0_A_CH1_REG,
    FEC_DEC_TOP_PMON_CSR0_B_CH0_REG,
    FEC_DEC_TOP_PMON_CSR0_B_CH1_REG
};

const uint32_t plp_millenio_kp4_pmon_csr1_ctrl_reg[4] = {
    FEC_DEC_TOP_PMON_CSR1_A_CH0_REG,
    FEC_DEC_TOP_PMON_CSR1_A_CH1_REG,
    FEC_DEC_TOP_PMON_CSR1_B_CH0_REG,
    FEC_DEC_TOP_PMON_CSR1_B_CH1_REG
};

const uint32_t plp_millenio_kp4_pmon_csr2_ctrl_reg[4] = {
    FEC_DEC_TOP_PMON_CSR2_A_CH0_REG,
    FEC_DEC_TOP_PMON_CSR2_A_CH1_REG,
    FEC_DEC_TOP_PMON_CSR2_B_CH0_REG,
    FEC_DEC_TOP_PMON_CSR2_B_CH1_REG
};

const uint32_t plp_millenio_kp4_pmon_csr3_ctrl_reg[4] = {
    FEC_DEC_TOP_PMON_CSR3_A_CH0_REG,
    FEC_DEC_TOP_PMON_CSR3_A_CH1_REG,
    FEC_DEC_TOP_PMON_CSR3_B_CH0_REG,
    FEC_DEC_TOP_PMON_CSR3_B_CH1_REG
};

const uint32_t plp_millenio_kp4_prbs_chk_csr0_ctrl_reg[4] = {
    FEC_DEC_TOP_PMON_CHK_CSR0_A_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR0_A_CH1_REG,
    FEC_DEC_TOP_PMON_CHK_CSR0_B_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR0_B_CH1_REG
};

const uint32_t plp_millenio_kp4_prbs_chk_csr1_ctrl_reg[4] = {
    FEC_DEC_TOP_PMON_CHK_CSR1_A_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR1_A_CH1_REG,
    FEC_DEC_TOP_PMON_CHK_CSR1_B_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR1_B_CH1_REG
};

const uint32_t plp_millenio_kp4_prbs_chk_csr2_ctrl_reg[4] = {
    FEC_DEC_TOP_PMON_CHK_CSR2_A_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR2_A_CH1_REG,
    FEC_DEC_TOP_PMON_CHK_CSR2_B_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR2_B_CH1_REG
};

const uint32_t plp_millenio_kp4_prbs_chk_csr3_ctrl_reg[4] = {
    FEC_DEC_TOP_PMON_CHK_CSR3_A_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR3_A_CH1_REG,
    FEC_DEC_TOP_PMON_CHK_CSR3_B_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR3_B_CH1_REG
};

const uint32_t plp_millenio_kp4_prbs_chk_csr4_ctrl_reg[4] = {
    FEC_DEC_TOP_PMON_CHK_CSR4_A_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR4_A_CH1_REG,
    FEC_DEC_TOP_PMON_CHK_CSR4_B_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR4_B_CH1_REG
};

const uint32_t plp_millenio_kp4_prbs_chk_csr5_ctrl_reg[4] = {
    FEC_DEC_TOP_PMON_CHK_CSR5_A_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR5_A_CH1_REG,
    FEC_DEC_TOP_PMON_CHK_CSR5_B_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR5_B_CH1_REG
};

const uint32_t plp_millenio_kp4_prbs_chk_csr6_ctrl_reg[4] = {
    FEC_DEC_TOP_PMON_CHK_CSR6_A_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR6_A_CH1_REG,
    FEC_DEC_TOP_PMON_CHK_CSR6_B_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR6_B_CH1_REG
};

const uint32_t plp_millenio_kp4_prbs_chk_csr7_ctrl_reg[4] = {
    FEC_DEC_TOP_PMON_CHK_CSR7_A_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR7_A_CH1_REG,
    FEC_DEC_TOP_PMON_CHK_CSR7_B_CH0_REG,
    FEC_DEC_TOP_PMON_CHK_CSR7_B_CH1_REG
};



/*******************************************************************************************
 *
 *
 *                  FEC_PRBS_PGEN
 *
 *
 *****************************************************************************************/

/**
 * @brief    plp_millenio_chal_kp4_pgen_status_updt (phy_info_t* phy_info_ptr, uint8_t chnl_type)
 * @detail   status update function for pgen
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set first of two consecutive bits for a bundle
 *                             for mode 200 G   -set first of four bits for a bundle
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pgen_status_updt (phy_info_t* phy_info_ptr, uint8_t chnl_type)
{
    kp4_pgen_chnl_cfg_t chnl_cfg;
    uint8_t cnt, found=0;

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt]));
            chnl_cfg.fields.md_pgen_stat_updt = 0;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt], chnl_cfg.words);     
            chnl_cfg.fields.md_pgen_stat_updt = 1;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt], chnl_cfg.words);     /* Status Capture (rise-edge) */
            found=1;
        }
    }

    return (found ? RR_SUCCESS : RR_ERROR_WRONG_INPUT_VALUE);
}


/**
 * @brief    plp_millenio_chal_kp4_pgen_config_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_cfg_t* pvalue_ptr)
 * @detail   block configuration using data structur, enable clock and remove reset
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @param[in] pvalue_ptr: regsiter config data structure; update clock/reset sequencing
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pgen_config_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_cfg_t* pvalue_ptr)
{

    kp4_pgen_chnl_cfg_t chnl_cfg;
    uint8_t cnt;

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt]));
            chnl_cfg.fields.md_pgen_sw_rstn     = pvalue_ptr->md_pgen_enable;
            chnl_cfg.fields.md_pgen_clk_dis     = (pvalue_ptr->md_pgen_enable) ? 0 : 1;
            chnl_cfg.fields.md_pgen_dout_inv    = pvalue_ptr->md_pgen_dout_inv;
            chnl_cfg.fields.md_pgen_enable      = pvalue_ptr->md_pgen_enable;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt], chnl_cfg.words);      
        }
    }

    ERR_FUNC(plp_millenio_chal_kp4_pgen_status_updt(phy_info_ptr, chnl_type));    /* status update */

    return RR_SUCCESS;
}


/**
 * @brief    plp_millenio_chal_kp4_pgen_config_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_cfg_t* pvalue_ptr)
 * @detail   get function for block configuration using data structure
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set first of two consecutive bits for a bundle
 *                             for mode 200 G   -set first of four bits for a bundle
 *
 * @param[out] pvalue_ptr: regsiter config data structure. 
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pgen_config_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_cfg_t* pvalue_ptr)
{
    kp4_pgen_chnl_cfg_t chnl_cfg;
    uint8_t cnt;

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt]));
            pvalue_ptr->md_pgen_dout_inv            = (uint8_t)chnl_cfg.fields.md_pgen_dout_inv;
            pvalue_ptr->md_pgen_enable              = (uint8_t)chnl_cfg.fields.md_pgen_enable;

            return RR_SUCCESS;  /* Use the first valid chnl */
        }
    }

    return RR_ERROR_WRONG_INPUT_VALUE;
}

/**
 * @brief    plp_millenio_chal_kp4_pgen_status_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_sts_t* pvalue_ptr)
 * @detail   get function for block configuration using data structure
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set first of two consecutive bits for a bundle
 *                             for mode 200 G   -set first of four bits for a bundle
 *
 * @param[out] pvalue_ptr: regsiter config data structure. 
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pgen_status_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_sts_t* pvalue_ptr)
{
    kp4_pgen_chnl_sts_t chnl_sts;
    uint16_t rdata;
    uint8_t cnt;

    ERR_FUNC(plp_millenio_chal_kp4_pgen_status_updt(phy_info_ptr, chnl_type));    /* status update */

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_stat_reg[cnt]));
            chnl_sts.words = (cnt%2==0) ? (rdata & 0xFF) : ((rdata & 0xFF00)>>8);
            pvalue_ptr->pgen_md_dout_inv    = (uint8_t)chnl_sts.fields.pgen_md_dout_inv;
            pvalue_ptr->pgen_md_enable      = (uint8_t)chnl_sts.fields.pgen_md_enable;

            return RR_SUCCESS;  /* Use the first valid chnl */
        }
    }

    return RR_ERROR_WRONG_INPUT_VALUE;
}


/**
 * @brief    plp_millenio_chal_kp4_pgen_errcfg_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_errcfg_t* pvalue_ptr)
 * @detail   set function for error insertion config in FEC prbs gen
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @param[in] pvalue_ptr: regsiter config data structure; 
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pgen_errcfg_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_errcfg_t* pvalue_ptr)
{
    kp4_pgen_chnl_cfg_t chnl_cfg;
    uint8_t cnt;

    if (!(chnl_type & 0xF)) {
        CAPI_LOG_ERROR("KP4 FEC PRBS Gen Error Insertion: Invalid chnl_type = 0x%x. \r\n", chnl_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt]));
            chnl_cfg.fields.md_pgen_err_cont = pvalue_ptr->md_pgen_err_mode;

            if (!pvalue_ptr->md_pgen_err_mode) { /* single error insertion */
                if (pvalue_ptr->md_pgen_lsb_err || pvalue_ptr->md_pgen_msb_err) {
                    chnl_cfg.fields.md_pgen_lsb_err  = 0;
                    chnl_cfg.fields.md_pgen_msb_err  = 0;
                    hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt], chnl_cfg.words);     
                }
            }
            chnl_cfg.fields.md_pgen_lsb_err  = pvalue_ptr->md_pgen_lsb_err;
            chnl_cfg.fields.md_pgen_msb_err  = pvalue_ptr->md_pgen_msb_err;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt], chnl_cfg.words);     
        }
    }

    return RR_SUCCESS;
}


/**
 * @brief    plp_millenio_chal_kp4_pgen_errcfg_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_errcfg_t* pvalue_ptr)
 * @detail   get function for error insertion config in FEC prbs gen
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @param[out] pvalue_ptr: regsiter config data structure; 
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pgen_errcfg_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_errcfg_t* pvalue_ptr)
{
    kp4_pgen_chnl_cfg_t chnl_cfg;
    uint8_t cnt;

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt]));
            pvalue_ptr->md_pgen_err_mode    = (uint8_t)chnl_cfg.fields.md_pgen_err_cont;
            pvalue_ptr->md_pgen_lsb_err     = (uint8_t)chnl_cfg.fields.md_pgen_lsb_err;
            pvalue_ptr->md_pgen_msb_err     = (uint8_t)chnl_cfg.fields.md_pgen_msb_err;

            return RR_SUCCESS;
        }
    }

    CAPI_LOG_ERROR("KP4 FEC PRBS Gen Error Insertion: Invalid chnl_type = 0x%x. \r\n", chnl_type);
    return RR_ERROR_WRONG_INPUT_VALUE;
}


/**
 * @brief    plp_millenio_chal_kp4_pgen_errinsrt_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_errtype_t* err_type)
 * @detail   set function for error insertion config in FEC prbs gen
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @param[in] err_type: enum for error insertion type; 
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pgen_errinsrt_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_errtype_t err_type)
{
    kp4_pgen_chnl_cfg_t chnl_cfg;
    uint8_t cnt;

    if (!(chnl_type & 0xF)) {
        CAPI_LOG_ERROR("KP4 FEC PRBS Gen Error Insertion: Invalid chnl_type = 0x%x. \r\n", chnl_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt]));
            chnl_cfg.fields.md_pgen_err_cont = (err_type & 0x4) ? 1 : 0;

            if (!chnl_cfg.fields.md_pgen_err_cont) { /* single error insertion */
                if (err_type & 0x3) {
                    chnl_cfg.fields.md_pgen_lsb_err  = 0;
                    chnl_cfg.fields.md_pgen_msb_err  = 0;
                    hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt], chnl_cfg.words);     
                }
            }
            chnl_cfg.fields.md_pgen_lsb_err  = (err_type & 0x2) ? 1 : 0; 
            chnl_cfg.fields.md_pgen_msb_err  = (err_type & 0x1) ? 1 : 0;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt], chnl_cfg.words);     
        }
    }

    return RR_SUCCESS;
}


/**
 * @brief    plp_millenio_chal_kp4_pgen_enable_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t enable)
 * @detail   set function for enable/disable of kp4 fec prbs gen
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 *
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @param[in] enable: enable(1) or disable(0) control
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pgen_enable_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t enable)
{
    kp4_pgen_chnl_cfg_t chnl_cfg;
    kp4_pgen_cmn_cfg_t cmn_cfg;
    uint8_t cnt;

    if (!(chnl_type & 0xF)) return RR_ERROR_WRONG_INPUT_VALUE;

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(cmn_cfg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_ENC_TOP_KP4_TX_PRBS_MODE_REG));
            ERR_HSIP(chnl_cfg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt]));

            BITS_UPDATE(cmn_cfg.fields.md_en_am_in_prbs, 1, cnt);

            if (enable == CAPI_ENABLE) {
                chnl_cfg.fields.md_pgen_sw_rstn     = 1;
                chnl_cfg.fields.md_pgen_clk_dis     = 0;
                chnl_cfg.fields.md_pgen_enable      = 1;
                hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt], chnl_cfg.words);     

                BITS_UPDATE(cmn_cfg.fields.md_prbs_test_mode, 1, cnt);
                hsip_wr_reg_(phy_info_ptr, FEC_ENC_TOP_KP4_TX_PRBS_MODE_REG, cmn_cfg.words);

            } else {
                BITS_UPDATE(cmn_cfg.fields.md_prbs_test_mode, 0, cnt);
                hsip_wr_reg_(phy_info_ptr, FEC_ENC_TOP_KP4_TX_PRBS_MODE_REG, cmn_cfg.words);

                chnl_cfg.fields.md_pgen_sw_rstn     = 0;
                chnl_cfg.fields.md_pgen_clk_dis     = 1;
                chnl_cfg.fields.md_pgen_enable      = 0;
                hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_ctrl_reg[cnt], chnl_cfg.words);     

            }
        }
    }

    ERR_FUNC(plp_millenio_chal_kp4_pgen_status_updt(phy_info_ptr, chnl_type));    /* status update */

    return RR_SUCCESS;
}


/**
 * @brief    plp_millenio_chal_kp4_pgen_enable_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t* enable_ptr)
 * @detail   get function for enable/disable of kp4 fec prbs gen
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 *
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @param[out] enable_ptr: enable(1) or disable(0) control
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pgen_enable_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t* enable_ptr)
{
    kp4_pgen_chnl_sts_t chnl_sts;
    uint16_t rdata;
    uint8_t cnt;

    ERR_FUNC(plp_millenio_chal_kp4_pgen_status_updt(phy_info_ptr, chnl_type));    /* status update */

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(rdata = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_tx_prbs_stat_reg[cnt]));
            chnl_sts.words = (cnt%2==0) ? (rdata & 0xFF) : ((rdata & 0xFF00)>>8);
            (*enable_ptr)      = (chnl_sts.fields.pgen_md_enable) ? CAPI_ENABLE : CAPI_DISABLE;

            return RR_SUCCESS;
        }
    }

    return RR_ERROR_WRONG_INPUT_VALUE;
}



/***********************************************************************
 *
 *                              KP4_PRBS_MON
 *
 *
 ***********************************************************************/

/**
 * @brief    plp_millenio_chal_kp4_pmon_status_updt (phy_info_t* phy_info_ptr, uint8_t chnl_type)
 * @detail   status update function for pmon
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set first of two consecutive bits for a bundle
 *                             for mode 200 G   -set first of four bits for a bundle
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pmon_status_updt (phy_info_t* phy_info_ptr, uint8_t chnl_type)
{
    kp4_pmon_chnl_cfg0_t chnl_cfg0;
    uint8_t cnt, found=0;

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg0.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr0_ctrl_reg[cnt]));
            chnl_cfg0.fields.md_pmon_stat_updt = 0;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr0_ctrl_reg[cnt], chnl_cfg0.words);     
            chnl_cfg0.fields.md_pmon_stat_updt = 1;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr0_ctrl_reg[cnt], chnl_cfg0.words);     /* Status Capture (rise-edge) */
            found=1;
        }
    }

    return (found ? RR_SUCCESS : RR_ERROR_WRONG_INPUT_VALUE);
}


/**
 * @brief    plp_millenio_chal_kp4_pmon_berr_status_updt (phy_info_t* phy_info_ptr, uint8_t chnl_type)
 * @detail   status update function for pmon berr
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set first of two consecutive bits for a bundle
 *                             for mode 200 G   -set first of four bits for a bundle
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pmon_berr_status_updt (phy_info_t* phy_info_ptr, uint8_t chnl_type)
{
    kp4_pmon_chk_chnl_cfg0_t chnl_cfg;
    uint8_t cnt, found=0;

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_prbs_chk_csr0_ctrl_reg[cnt]));
            chnl_cfg.fields.md_pmon_berr_clr = 1;
            chnl_cfg.fields.md_pmon_berr_oflow_clr = 1;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_prbs_chk_csr0_ctrl_reg[cnt], chnl_cfg.words);     
            chnl_cfg.fields.md_pmon_berr_clr = 0;
            chnl_cfg.fields.md_pmon_berr_oflow_clr = 0;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_prbs_chk_csr0_ctrl_reg[cnt], chnl_cfg.words);     
            found=1;
        }
    }

    return (found ? RR_SUCCESS : RR_ERROR_WRONG_INPUT_VALUE);
}

/**
 * @brief    plp_millenio_chal_kp4_pmon_config_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_cfg_t* pvalue_ptr)
 * @detail   block configuration using data structur, enable clock and remove reset
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @param[in] pvalue_ptr: regsiter config data structure; update clock/reset sequencing
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pmon_config_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_cfg_t* pvalue_ptr)
{

    kp4_pmon_chnl_cfg0_t chnl_cfg0;
    kp4_pmon_chnl_cfg1_t chnl_cfg1;
    uint8_t cnt;

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg1.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr1_ctrl_reg[cnt]));
            pvalue_ptr->md_pmon_din_inv = chnl_cfg1.fields.md_pmon_din_inv;

            ERR_HSIP(chnl_cfg0.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr0_ctrl_reg[cnt]));
            pvalue_ptr->md_pmon_enable = chnl_cfg0.fields.md_pmon_enable;

            return RR_SUCCESS;
        }
    }

    return RR_ERROR_WRONG_INPUT_VALUE;
}


/**
 * @brief    plp_millenio_chal_kp4_pmon_config_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_cfg_t* pvalue_ptr)
 * @detail   block configuration using data structur, enable clock and remove reset
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @param[in] pvalue_ptr: regsiter config data structure; update clock/reset sequencing
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pmon_config_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_cfg_t* pvalue_ptr)
{

    kp4_pmon_chnl_cfg0_t chnl_cfg0;
    kp4_pmon_chnl_cfg1_t chnl_cfg1;
    kp4_pmon_chnl_cfg2_t chnl_cfg2;
    uint8_t cnt;

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg2.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr2_ctrl_reg[cnt]));
            chnl_cfg2.fields.md_pmon_unlock_thr  = KP4_PMON_UNLOCK_THR;
            chnl_cfg2.fields.md_pmon_unlock_tol  = KP4_PMON_UNLOCK_TOL;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr2_ctrl_reg[cnt], chnl_cfg2.words);      

            ERR_HSIP(chnl_cfg1.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr1_ctrl_reg[cnt]));
            chnl_cfg1.fields.md_pmon_din_inv     = pvalue_ptr->md_pmon_din_inv;
            chnl_cfg1.fields.md_pmon_lock_thr    = KP4_PMON_LOCK_THR;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr1_ctrl_reg[cnt], chnl_cfg1.words);      

            ERR_HSIP(chnl_cfg0.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr0_ctrl_reg[cnt]));
            chnl_cfg0.fields.md_pmon_sw_rstn     = pvalue_ptr->md_pmon_enable;
            chnl_cfg0.fields.md_pmon_clk_dis     = (pvalue_ptr->md_pmon_enable) ? 0 : 1;
            chnl_cfg0.fields.md_pmon_enable      = pvalue_ptr->md_pmon_enable;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr0_ctrl_reg[cnt], chnl_cfg0.words);      
        }
    }

    ERR_FUNC(plp_millenio_chal_kp4_pmon_status_updt(phy_info_ptr, chnl_type));    /* status update */

    return RR_SUCCESS;
}


/**
 * @brief    plp_millenio_chal_kp4_pmon_status_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_sts_t* pvalue_ptr)
 * @detail   block status using data structure 
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @param[in] pvalue_ptr: regsiter status data structure; 
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pmon_status_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_sts_t* pvalue_ptr)
{
    kp4_pmon_chnl_cfg0_t chnl_cfg0;
    kp4_pmon_chnl_cfg2_t chnl_cfg2;
    kp4_pmon_chnl_cfg3_t chnl_cfg3;
    uint8_t cnt;

    ERR_FUNC(plp_millenio_chal_kp4_pmon_status_updt(phy_info_ptr, chnl_type));    /* status update */

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg3.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr3_ctrl_reg[cnt]));
            pvalue_ptr->pmon_md_din_inv     = (uint8_t) chnl_cfg3.fields.pmon_md_din_inv;
            pvalue_ptr->pmon_md_fsm_state   = (uint8_t) chnl_cfg3.fields.pmon_md_fsm_state;

            ERR_HSIP(chnl_cfg2.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr2_ctrl_reg[cnt]));
            pvalue_ptr->pmon_lol_irq    = (uint8_t) chnl_cfg2.fields.pmon_lol_irq;    /* IRQ read */

            ERR_HSIP(chnl_cfg0.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr0_ctrl_reg[cnt]));
            pvalue_ptr->pmon_md_enable      = (uint8_t) chnl_cfg0.fields.pmon_md_enable;
            pvalue_ptr->pmon_md_lock_f      = (uint8_t) chnl_cfg0.fields.pmon_md_lock_f;

            return RR_SUCCESS;
        }
    }

    return RR_ERROR_WRONG_INPUT_VALUE;
}


/**
 * @brief    plp_millenio_chal_kp4_pmon_status_clr (phy_info_t* phy_info_ptr, uint8_t chnl_type)
 * @detail   clear block status using data structure 
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pmon_status_clr (phy_info_t* phy_info_ptr, uint8_t chnl_type)
{
    kp4_pmon_chnl_cfg2_t chnl_cfg2;
    uint8_t cnt;
    return_result_t retVal = RR_ERROR_WRONG_INPUT_VALUE;

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg2.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr2_ctrl_reg[cnt]));
            if (chnl_cfg2.fields.pmon_lol_irq) {
                chnl_cfg2.fields.md_pmon_lol_irq_clr    = 1;
                hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr2_ctrl_reg[cnt], chnl_cfg2.words);   /* IRQ clear */
                chnl_cfg2.fields.md_pmon_lol_irq_clr    = 0;
                hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr2_ctrl_reg[cnt], chnl_cfg2.words);
            }
            retVal = RR_SUCCESS;
        }
    }

    /* ERR_FUNC(plp_millenio_chal_kp4_pmon_status_updt(phy_info_ptr, chnl_type));*/    /* status update */

    return (retVal);
}


/**
 * @brief    plp_millenio_chal_kp4_pmon_berr_status_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_berr_sts_t* pvalue_ptr)
 * @detail   BER counter status using data structure (latch-and-clear before read count)
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @param[in] pvalue_ptr: regsiter status data structure; 
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pmon_berr_status_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_berr_sts_t* pvalue_ptr)
{
    kp4_pmon_chk_chnl_cfg0_t chnl_cfg0;
    uint8_t cnt, found=0;
    uint32_t count, odd_count, even_count;

    plp_millenio_util_memset((void*) pvalue_ptr, 0, sizeof(kp4_pmon_berr_sts_t));   /* initialize counts */
    ERR_FUNC(plp_millenio_chal_kp4_pmon_berr_status_updt(phy_info_ptr, chnl_type));    /* status update */

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg0.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_prbs_chk_csr0_ctrl_reg[cnt]));
            pvalue_ptr->pmon_md_berr_oflow_even |= (uint8_t) chnl_cfg0.fields.pmon_md_berr_oflow_even;
            pvalue_ptr->pmon_md_berr_oflow_odd  |= (uint8_t) chnl_cfg0.fields.pmon_md_berr_oflow_odd;

            even_count = odd_count = 0;
            ERR_HSIP(count = hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_prbs_chk_csr4_ctrl_reg[cnt]));
            odd_count   |= (count << 16);   /* msb */
            ERR_HSIP(count = hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_prbs_chk_csr3_ctrl_reg[cnt]));
            odd_count   |= (count);   /* lsb */
            ERR_HSIP(count = hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_prbs_chk_csr6_ctrl_reg[cnt]));
            even_count  |= (count << 16);   /* msb */
            ERR_HSIP(count = hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_prbs_chk_csr5_ctrl_reg[cnt]));
            even_count  |= (count);   /* lsb */

            pvalue_ptr->pmon_md_berr_odd    += odd_count;
            pvalue_ptr->pmon_md_berr_even   += even_count;

            found=1;
        }
    }

    return (found ? RR_SUCCESS : RR_ERROR_WRONG_INPUT_VALUE);
}


/**
 * @brief    plp_millenio_chal_kp4_pmon_berr_status_clr (phy_info_t* phy_info_ptr, uint8_t chnl_type)
 * @detail   clear BER counter status using data structure (latch-and-clear before read count)
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pmon_berr_status_clr (phy_info_t* phy_info_ptr, uint8_t chnl_type)
{
    ERR_FUNC(plp_millenio_chal_kp4_pmon_berr_status_updt(phy_info_ptr, chnl_type));    /* status update */

    return RR_SUCCESS;
}


/**
 * @brief    plp_millenio_chal_kp4_pmon_enable_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t enable)
 * @detail   set function for enable/disable of kp4 fec prbs mon
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 *
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @param[in] enable: enable(1) or disable(0) control
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pmon_enable_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t enable)
{
    kp4_pmon_chnl_cfg0_t chnl_cfg0;
    kp4_pmon_cmn_cfg_t cmn_cfg;
    uint8_t cnt;

    if (!(chnl_type & 0xF)) return RR_ERROR_WRONG_INPUT_VALUE;

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(cmn_cfg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, FEC_DEC_TOP_KP4_RX_PRBS_MODE_REG));
            BITS_UPDATE(cmn_cfg.fields.md_dec_prbs_test_mode, ((enable==CAPI_ENABLE)?1:0), cnt);
            BITS_UPDATE(cmn_cfg.fields.md_mask_fec_parity_err, 1, cnt);
            BITS_UPDATE(cmn_cfg.fields.md_mask_fec_am_err, 1, cnt);
            hsip_wr_reg_(phy_info_ptr, FEC_DEC_TOP_KP4_RX_PRBS_MODE_REG, cmn_cfg.words);

            ERR_HSIP(chnl_cfg0.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr0_ctrl_reg[cnt]));
            chnl_cfg0.fields.md_pmon_sw_rstn     = (enable == CAPI_ENABLE) ? 1 : 0;
            chnl_cfg0.fields.md_pmon_clk_dis     = (enable == CAPI_ENABLE) ? 0 : 1;
            chnl_cfg0.fields.md_pmon_enable      = (enable == CAPI_ENABLE) ? 1 : 0;
            hsip_wr_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr0_ctrl_reg[cnt], chnl_cfg0.words);     
        }
    }

    ERR_FUNC(plp_millenio_chal_kp4_pmon_status_updt(phy_info_ptr, chnl_type));    /* status update */

    return RR_SUCCESS;
}


/**
 * @brief    plp_millenio_chal_kp4_pmon_enable_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t* enable_ptr)
 * @detail   get function for enable/disable of kp4 fec prbs mon
 * @public
 * @private
 *
 * @param[in] phy_info_ptr:  device base address
 *
 * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
 *                             for mode 25/50 G -set one bit for a bundle
 *                             for mode 100 G   -set two consecutive bits for a bundle
 *                             for mode 200 G   -set four bits for a bundle
 *
 * @param[out] enable_ptr: enable(1) or disable(0) control
 *
 * @return     return_result_t: ENUM return status code as success/warning/error 
 */
return_result_t plp_millenio_chal_kp4_pmon_enable_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t* enable_ptr)
{
    kp4_pmon_chnl_cfg0_t chnl_cfg0;
    uint8_t cnt;

    ERR_FUNC(plp_millenio_chal_kp4_pmon_status_updt(phy_info_ptr, chnl_type));    /* status update */

    for (cnt=0; cnt<4; cnt++) {
        if (chnl_type & msbmask(cnt)) {
            ERR_HSIP(chnl_cfg0.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, plp_millenio_kp4_pmon_csr0_ctrl_reg[cnt]));
            (*enable_ptr)   = (chnl_cfg0.fields.pmon_md_enable) ? CAPI_ENABLE : CAPI_DISABLE;

            return RR_SUCCESS;
        }
    }

    return RR_ERROR_WRONG_INPUT_VALUE;
}


