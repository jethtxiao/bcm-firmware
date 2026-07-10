/**
 *
 * @file    chal_kp4_det_errinj.c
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
#include "capi_platform_adaptor.h"
#include "capi_common.h"
#include "chal_kp4_det_errinj.h"
#include "capi_log.h"


/**
 * @brief  plp_millenio_kpr4fec_dec_deterr_inj_start (const phy_info_t* phy_info_ptr)
 * @detail starts FEC deterministic error injection before decoder
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_deterr_inj_start (const phy_info_t* phy_info_ptr)
{
    uint8_t err_inj_en; 

    ERR_HSIP(err_inj_en = (uint8_t) hsip_rd_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1, MD_ERR_INJ_EN));
    if (err_inj_en)
        hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1, MD_ERR_INJ_EN, 0x0);   /* To use rising edge */

    hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1, MD_ERR_INJ_EN, 0x1);
    hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1, MD_ERR_INJ_EN, 0x0);
    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_kpr4fec_dec_deterr_inj_1stcol_config_set (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg, capi_function_mode_t func_mode, capi_fec_type_t fec_type)
 * @detail set config for 1st column of FEC deterministic error injection before decoder
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @param[in] func_mode:     functional mode - 200g/100g/50g; 
 * @param[in] fec_type:      FEC type as RS528 or RS544; 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_deterr_inj_1stcol_config_set (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg, capi_function_mode_t func_mode, capi_fec_type_t fec_type)
{
    if (fec_type == CAPI_FEC_TYPE_RS528) {
        if (cfg->mask_col_idx > ((func_mode==CAPI_MODE_50G)?MAX_COL_IDX_50G_RS528:MAX_COL_IDX_100G_RS528)) {
            CAPI_LOG_ERROR("Invalid column idex %d for error injection for fec_type=%d \n", cfg->mask_col_idx, fec_type);
            return RR_ERROR_WRONG_INPUT_VALUE;
        }
    } else {    /* if (fec_type == CAPI_FEC_TYPE_RS544*) */
        if (cfg->mask_col_idx > ((func_mode==CAPI_MODE_50G)?MAX_COL_IDX_50G_RS544:MAX_COL_IDX_100G_RS544)) {
            CAPI_LOG_ERROR("Invalid column idex %d for error injection for fec_type=%d \n", cfg->mask_col_idx, fec_type);
            return RR_ERROR_WRONG_INPUT_VALUE;
        }
    }
    hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1, MD_ERR_INJ_MASK_A_ID, cfg->mask_col_idx);

    hsip_wr_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_0_RT, cfg->mask_0);
    hsip_wr_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_1_RT, cfg->mask_1);
    hsip_wr_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_2_RT, cfg->mask_2);
    hsip_wr_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_3_RT, cfg->mask_3);
    hsip_wr_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_4_RT, cfg->mask_4);

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_kpr4fec_dec_deterr_inj_1stcol_config_get (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg)
 * @detail get config for 1st column of FEC deterministic error injection before decoder
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @param[out]cfg:           mask config pointer; 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_deterr_inj_1stcol_config_get (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg)
{
    ERR_HSIP(cfg->mask_0 = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_0_RT));
    ERR_HSIP(cfg->mask_1 = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_1_RT));
    ERR_HSIP(cfg->mask_2 = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_2_RT));
    ERR_HSIP(cfg->mask_3 = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_3_RT));
    ERR_HSIP(cfg->mask_4 = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_4_RT));

    ERR_HSIP(cfg->mask_col_idx = (uint8_t) hsip_rd_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1, MD_ERR_INJ_MASK_A_ID));
    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_kpr4fec_dec_deterr_inj_2ndcol_config_set (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg, capi_function_mode_t func_mode, capi_fec_type_t fec_type)
 * @detail set config for 2nd column of FEC deterministic error injection before decoder
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @param[in] func_mode:     functional mode - 200g/100g/50g; 
 * @param[in] fec_type:      FEC type as RS528 or RS544; 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_deterr_inj_2ndcol_config_set (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg, capi_function_mode_t func_mode, capi_fec_type_t fec_type)
{
    if (fec_type == CAPI_FEC_TYPE_RS528) {
        if (cfg->mask_col_idx > ((func_mode==CAPI_MODE_50G)?MAX_COL_IDX_50G_RS528:MAX_COL_IDX_100G_RS528)) {
            CAPI_LOG_ERROR("Invalid column idex %d for error injection for fec_type=%d \n", cfg->mask_col_idx, fec_type);
            return RR_ERROR_WRONG_INPUT_VALUE;
        }
    } else {    /* if (fec_type == CAPI_FEC_TYPE_RS544*) */
        if (cfg->mask_col_idx > ((func_mode==CAPI_MODE_50G)?MAX_COL_IDX_50G_RS544:MAX_COL_IDX_100G_RS544)) {
            CAPI_LOG_ERROR("Invalid column idex %d for error injection for fec_type=%d \n", cfg->mask_col_idx, fec_type);
            return RR_ERROR_WRONG_INPUT_VALUE;
        }
    }
    hsip_wr_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1, MD_ERR_INJ_MASK_B_ID, cfg->mask_col_idx);

    hsip_wr_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_0_RT, cfg->mask_0);
    hsip_wr_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_1_RT, cfg->mask_1);
    hsip_wr_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_2_RT, cfg->mask_2);
    hsip_wr_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_3_RT, cfg->mask_3);
    hsip_wr_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_4_RT, cfg->mask_4);

    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_kpr4fec_dec_deterr_inj_2ndcol_config_get (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg)
 * @detail get config for 2nd column of FEC deterministic error injection before decoder
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @param[out]cfg:           mask config pointer; 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_deterr_inj_2ndcol_config_get (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg)
{
    ERR_HSIP(cfg->mask_0 = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_0_RT));
    ERR_HSIP(cfg->mask_1 = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_1_RT));
    ERR_HSIP(cfg->mask_2 = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_2_RT));
    ERR_HSIP(cfg->mask_3 = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_3_RT));
    ERR_HSIP(cfg->mask_4 = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_4_RT));

    ERR_HSIP(cfg->mask_col_idx = (uint8_t) hsip_rd_field_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1, MD_ERR_INJ_MASK_B_ID));
    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_kpr4fec_dec_deterr_max_frame_config_set (const phy_info_t* phy_info_ptr, uint16_t* val_ptr)
 * @detail set config for max frame count of FEC deterministic error injection before decoder
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @param[in] val_ptr:       max frame count pointer; 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_deterr_max_frame_config_set (const phy_info_t* phy_info_ptr, uint16_t* val_ptr)
{
    hsip_wr_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_2, *val_ptr);
    return RR_SUCCESS;
}


/**
 * @brief  plp_millenio_kpr4fec_dec_deterr_max_frame_config_get (const phy_info_t* phy_info_ptr, uint16_t* val_ptr)
 * @detail set config for max frame count of FEC deterministic error injection before decoder
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
 * @param[out]val_ptr:       max frame count pointer; 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_kpr4fec_dec_deterr_max_frame_config_get (const phy_info_t* phy_info_ptr, uint16_t* val_ptr)
{
    ERR_HSIP(*val_ptr = (uint16_t) hsip_rd_reg_(phy_info_ptr, KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_2));
    return RR_SUCCESS;
}

