/**
 *
 * @file    chal_kp4_det_errinj.h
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

#ifndef CHAL_KP4_DET_ERRINJ_H
#define CHAL_KP4_DET_ERRINJ_H

#include "capi.h"

#ifdef __cplusplus
extern "C" {
#endif

    typedef struct fecdec_deterr_mask_cfg_s {
        uint16_t mask_0;            /*!< lsb 15..0 bit-error mask for fec cw 80b column */
        uint16_t mask_1;            /*!< bits 31..16 bit-error mask for fec cw 80b column */
        uint16_t mask_2;            /*!< bits 47..32 bit-error mask for fec cw 80b column */
        uint16_t mask_3;            /*!< bits 63..48 bit-error mask for fec cw 80b column */
        uint16_t mask_4;            /*!< bits 79..64 bit-error mask for fec cw 80b column */
        uint8_t  mask_col_idx;      /*!< column index from fec cw using 80b columns */
    } fecdec_deterr_mask_cfg_t;     /*!< fec cw one column (8-symbols) bit error injection config */

    typedef enum {
        MAX_COL_IDX_50G_RS544   = 67,   /*!< 50g fec cw number of 80b columns for rs544 */
        MAX_COL_IDX_50G_RS528   = 65,   /*!< 50g fec cw number of 80b columns for rs528 */
        MAX_COL_IDX_100G_RS544  = 33,   /*!< 100g fec cw number of 80b columns for rs544 for one half */
        MAX_COL_IDX_100G_RS528  = 32,   /*!< 100g fec cw number of 80b columns for rs528 for one half */
    } fecdec_deterr_col_e;              /*!< fec cw columns num enum */


    /**
     * @brief  plp_millenio_kpr4fec_dec_deterr_inj_start (const phy_info_t* phy_info_ptr)
     * @detail starts FEC deterministic error injection before decoder
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_deterr_inj_start (const phy_info_t* phy_info_ptr);


    /**
     * @brief  plp_millenio_kpr4fec_dec_deterr_inj_1stcol_config_set (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg_ptr, capi_function_mode_t func_mode, capi_fec_type_t fec_type)
     * @detail set config for 1st column of FEC deterministic error injection before decoder
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
     * @param[in] cfg_ptr:       mask config pointer; 
     * @param[in] func_mode:     functional mode - 200g/100g/50g; 
     * @param[in] fec_type:      FEC type as RS528 or RS544; 
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_deterr_inj_1stcol_config_set (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg_ptr, capi_function_mode_t func_mode, capi_fec_type_t fec_type);


    /**
     * @brief  plp_millenio_kpr4fec_dec_deterr_inj_1stcol_config_get (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg_ptr)
     * @detail get config for 1st column of FEC deterministic error injection before decoder
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
     * @param[out]cfg_ptr:       mask config pointer; 
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_deterr_inj_1stcol_config_get (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg_ptr);


    /**
     * @brief  plp_millenio_kpr4fec_dec_deterr_inj_2ndcol_config_set (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg_ptr, capi_function_mode_t func_mode, capi_fec_type_t fec_type)
     * @detail set config for 2nd column of FEC deterministic error injection before decoder
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
     * @param[in] cfg_ptr:       mask config pointer; 
     * @param[in] func_mode:     functional mode - 200g/100g/50g; 
     * @param[in] fec_type:      FEC type as RS528 or RS544; 
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_deterr_inj_2ndcol_config_set (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg_ptr, capi_function_mode_t func_mode, capi_fec_type_t fec_type);


    /**
     * @brief  plp_millenio_kpr4fec_dec_deterr_inj_2ndcol_config_get (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg_ptr)
     * @detail get config for 2nd column of FEC deterministic error injection before decoder
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr:  phy_info pointer; use KP4_KR4_FEC_DEC for base_addr
     * @param[out]cfg_ptr:       mask config pointer; 
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_deterr_inj_2ndcol_config_get (const phy_info_t* phy_info_ptr, fecdec_deterr_mask_cfg_t* cfg_ptr);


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
    return_result_t plp_millenio_kpr4fec_dec_deterr_max_frame_config_set (const phy_info_t* phy_info_ptr, uint16_t* val_ptr);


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
    return_result_t plp_millenio_kpr4fec_dec_deterr_max_frame_config_get (const phy_info_t* phy_info_ptr, uint16_t* val_ptr);


#ifdef __cplusplus
}
#endif

#endif
