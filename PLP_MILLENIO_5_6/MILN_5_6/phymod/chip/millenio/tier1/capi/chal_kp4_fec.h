/**
 *
 * @file    chal_kp4_fec.h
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
#ifndef CHAL_KP4_FEC_H
#define CHAL_KP4_FEC_H

#ifdef __cplusplus
extern "C" {
#endif

#define KP4_FEC_TOT_BITS_CORR_NUM 2
#define KP4_FEC_TOT_FRAMES_ERR_NUM 16

typedef enum kp4_function_mode_e {
    KP4_MODE_NONE = 0, /**< No suitable func mode */
    KP4_MODE_400G = 1, /**< 400G mode */
    KP4_MODE_200G = 2, /**< 200G mode */
    KP4_MODE_100G = 3, /**< 100G mode */
    KP4_MODE_50G = 4, /**< 50G mode */
    KP4_MODE_40G = 5, /**< 40G mode */
    KP4_MODE_25G = 6, /**< 25G mode */
    KP4_MODE_10G = 7, /**< 10G mode */
    KP4_MODE_1G = 8, /**< 1G mode */
    KP4_MODE_MAX
} kp4_function_mode_t; /**< Chip function mode type */

    typedef struct {
        uint16_t err_cntr_lo; /* low 16-bit of 48-bit KP4FEC error counter */
        uint16_t err_cntr_md; /* mid 16-bit of 48-bit KP4FEC error counter */
        uint16_t err_cntr_hi; /* hi  16-bit of 48-bit KP4FEC error counter */
    } kpr4fec_err_cntr_s;

    typedef union {
        uint64_t err_cnt;
        kpr4fec_err_cntr_s err;
    } kpr4fec_err_cnt_u;

    typedef struct
    {
        kpr4fec_err_cnt_u kpr4fec_tot_frame_cnt; /**<  KP4FEC total recieved frame counter */
        kpr4fec_err_cnt_u kpr4fec_tot_frame_uncorr_cnt;
        kpr4fec_err_cnt_u kpr4fec_tot_bits_corr_cnt[KP4_FEC_TOT_BITS_CORR_NUM]; /**<  KP4FEC uncorrectable frame count*/
        kpr4fec_err_cnt_u kpr4fec_tot_frames_err_cnt[KP4_FEC_TOT_FRAMES_ERR_NUM]; /**<  KP4FEC corrected frame count*/
    } kpr4fec_cnt_s;

    typedef struct
    {
        uint32_t kpr4fec_ieee_corr_cnt;
        uint32_t kpr4fec_ieee_uncorr_cnt;
        uint32_t kpr4fec_ieee_symbols_corr_cnt[2];
    } kpr4fec_ieee_cnt_s;

    /**
     * The enumeration of AM lock
     */
    typedef enum {
        KP4FEC_AM_UNLOCK,
        KP4FEC_AM_LOCKED,
    } kpr4fec_lock_e;

    typedef struct {
        uint16_t max_frame; /*!< Number of frames used for error injection (0 ~ 2^16-1) */
        uint8_t mask_a_id; /*!< 1st 80-bit column used for error injection (0 ~ 67) */
        uint8_t mask_b_id; /*!< 2nd 80-bit column used for error injection (0 ~ 67), this value should be larger than 'mask_a_id' */
        uint16_t mask_a_0; /*!< [15: 0] 16-bit error mask for 80-bit 'mask_a_id' */
        uint16_t mask_a_1; /*!< [31:16] 16-bit error mask for 80-bit 'mask_a_id' */
        uint16_t mask_a_2; /*!< [47:32] 16-bit error mask for 80-bit 'mask_a_id' */
        uint16_t mask_a_3; /*!< [63:48] 16-bit error mask for 80-bit 'mask_a_id' */
        uint16_t mask_a_4; /*!< [79:64] 16-bit error mask for 80-bit 'mask_a_id' */
        uint16_t mask_b_0; /*!< [15: 0] 16-bit error mask for 80-bit 'mask_b_id' */
        uint16_t mask_b_1; /*!< [31:16] 16-bit error mask for 80-bit 'mask_b_id' */
        uint16_t mask_b_2; /*!< [47:32] 16-bit error mask for 80-bit 'mask_b_id' */
        uint16_t mask_b_3; /*!< [63:48] 16-bit error mask for 80-bit 'mask_b_id' */
        uint16_t mask_b_4; /*!< [79:64] 16-bit error mask for 80-bit 'mask_b_id' */
    } kpr4fec_err_inj_cfg_s;

    typedef struct {
        uint8_t mode_200g_8ln_0;            /*!< 200G mode LN 0~7 */
        uint8_t mode_200g_4ln_0;            /*!< 200G mode LN 0~3 */
        uint8_t mode_100g_4ln_0;            /*!< 100G mode LN 0~3 */
        uint8_t mode_100g_2ln_0;            /*!< 100G mode LN 0~1 */
        uint8_t mode_100g_2ln_2;            /*!< 100G mode LN 2~3 */
        uint8_t mode_100g_4ln_4_m3d;        /*!< 100G mode LN 4~7 */
        uint8_t mode_50g_2ln_0;             /*!< 50G mode LN 0~1 */
        uint8_t mode_50g_2ln_2;             /*!< 50G mode LN 2~3 */
        uint8_t mode_50g_2ln_2_m4d;         /*!< 50G mode LN 2~3 */
        uint8_t mode_50g_2ln_4_m4d;         /*!< 50G mode LN 4~5 */
        uint8_t mode_50g_2ln_6_m4d;         /*!< 50G mode LN 6~7 */
        uint8_t mode_50g_1ln_0;             /*!< 50G mode LN 0 */
        uint8_t mode_50g_1ln_1;             /*!< 50G mode LN 1 */
        uint8_t mode_50g_1ln_2;             /*!< 50G mode LN 2 */
        uint8_t mode_50g_1ln_3;             /*!< 50G mode LN 3 */
        uint8_t mode_25g_1ln_0;             /*!< 25G mode LN 0 */
        uint8_t mode_25g_1ln_1;             /*!< 25G mode LN 1 */
        uint8_t mode_25g_1ln_2;             /*!< 25G mode LN 2 */
        uint8_t mode_25g_1ln_3;             /*!< 25G mode LN 3 */

        uint8_t mode_ln0_rs544_fec_en;      /*!< LN0 using RS544 */
        uint8_t mode_ln1_rs544_fec_en;      /*!< LN1 using RS544 */
        uint8_t mode_ln2_rs544_fec_en;      /*!< LN2 using RS544 */
        uint8_t mode_ln3_rs544_fec_en;      /*!< LN3 using RS544 */
        uint8_t mode_ln0_rs528_fec_en;      /*!< LN0 using RS528 */
        uint8_t mode_ln1_rs528_fec_en;      /*!< LN1 using RS528 */
        uint8_t mode_ln2_rs528_fec_en;      /*!< LN2 using RS528 */
        uint8_t mode_ln3_rs528_fec_en;      /*!< LN3 using RS528 */
        uint8_t mode_ln0_dec_fwd_en;        /*!< LN0 using FEC_DEC_FWD */
        uint8_t mode_ln1_dec_fwd_en;        /*!< LN1 using FEC_DEC_FWD */
        uint8_t mode_ln2_dec_fwd_en;        /*!< LN2 using FEC_DEC_FWD */
        uint8_t mode_ln3_dec_fwd_en;        /*!< LN3 using FEC_DEC_FWD */
        uint8_t mode_ln0_berlinetta_mode;   /*!< LN0 using BERLINETTA mode */
        uint8_t mode_ln1_berlinetta_mode;   /*!< LN1 using BERLINETTA mode */
        uint8_t mode_ln2_berlinetta_mode;   /*!< LN2 using BERLINETTA mode */
        uint8_t mode_ln3_berlinetta_mode;   /*!< LN3 using BERLINETTA mode */
    } kpr4fec_modes_sts_s;

    /**
     * @brief  plp_millenio_kpr4fec_dec_stat_clr_all (const phy_info_t* phy_info_ptr)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_stat_clr_all(const phy_info_t* phy_info_ptr);

    /**
     * @brief  plp_millenio_kpr4fec_dec_stat_md_latch_all (const phy_info_t* phy_info_ptr)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_stat_md_latch_all(const phy_info_t* phy_info_ptr);

    /**
     * @brief  plp_millenio_kpr4fec_dec_stat_md_clr_all (const phy_info_t* phy_info_ptr)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_stat_md_clr_all(const phy_info_t* phy_info_ptr);

    /**
     * @brief  plp_millenio_kpr4fec_dec_stat_enable (const phy_info_t* phy_info_ptr)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_stat_enable(const phy_info_t* phy_info_ptr);

    /**
     * @brief  plp_millenio_kpr4fec_dec_stat_disable (const void* phy_info_ptr)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_stat_disable(const phy_info_t* phy_info_ptr);

    /**
     * @brief  plp_millenio_kpr4fec_dec_err_inj_en (const phy_info_t* phy_info_ptr, uint8_t err_inj_en)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] err_inj_en:
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_err_inj_en(const phy_info_t* phy_info_ptr, uint8_t err_inj_en);

    /**
     * @brief  plp_millenio_kpr4fec_dec_err_inj_cnfg (const phy_info_t* phy_info_ptr, kpr4fec_err_inj_cfg_s *cfg)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] *cfg:
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_err_inj_cnfg(const phy_info_t* phy_info_ptr, kpr4fec_err_inj_cfg_s* cfg);

    /**
     * @brief  plp_millenio_kpr4fec_dec_cnt_get_short(const phy_info_t* phy_info_ptr, kpr4fec_cnt_s *cnt)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] *cnt:
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_cnt_get_short(const phy_info_t* phy_info_ptr, kpr4fec_cnt_s *cnt);

    /**
     * @brief  plp_millenio_kpr4fec_dec_cnt_get(const phy_info_t* phy_info_ptr, kpr4fec_cnt_s *cnt)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] *cnt:
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_cnt_get(const phy_info_t* phy_info_ptr, kpr4fec_cnt_s *cnt);

    /**
     * @brief  plp_millenio_kpr4fec_dec_ieee_cnt_get(const phy_info_t* phy_info_ptr, kpr4fec_ieee_cnt_s *cnt)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] *cnt:
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_ieee_cnt_get(const phy_info_t* phy_info_ptr, kpr4fec_ieee_cnt_s *cnt);


    /**
     * @brief  plp_millenio_kpr4fec_dec_ieee_kp4_dec_ctrl_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_dec_ctrl)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] *ieee_kp4_dec_ctrl:
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_ieee_kp4_dec_ctrl_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_dec_ctrl);

    /**
     * @brief  plp_millenio_kpr4fec_dec_ieee_kp4_stat_ctrl_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_stat_ctrl)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] *ieee_kp4_stat_ctrl:
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_ieee_kp4_stat_ctrl_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_stat_ctrl);

    /**
     * @brief  plp_millenio_kpr4fec_dec_ieee_fec_lane_mapping_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_fec_lane_mapping)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] *ieee_fec_lane_mapping:
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_ieee_fec_lane_mapping_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_fec_lane_mapping);

    /**
     * @brief  kpr4fec_dec_kp4_hiser_thres_get(const phy_info_t* phy_info_ptr, uint32_t* ieee_kp4_hi_ser_th_sp)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address
     * @param[in] *ieee_kp4_hi_ser_th_sp:
     * @param[in] port:  8-bit parameter for general purpose
     * @return return_result_t: returns result code
     */
    return_result_t kpr4fec_dec_kp4_hiser_thres_get(const phy_info_t* phy_info_ptr, uint32_t* ieee_kp4_hi_ser_th_sp);

    /**
     * @brief  plp_millenio_kpr4fec_dec_ieee_pcs_align_stat1_200g_get (const phy_info_t* phy_info_ptr, uint16_t* ieee_pcs_align_stat1)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] bbaddr: device base address use FEC_DEC_TOP base address
     * @param[in] *ieee_pcs_align_stat1: 12->pcs lane align
     * @param[in] phy_info_ptr:  phy_info pointer
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_ieee_pcs_align_stat1_200g_get (const phy_info_t* phy_info_ptr, uint16_t* ieee_pcs_align_stat1);

    /**
     * @brief  plp_millenio_kpr4fec_dec_ieee_pcs_align_stat3_200g_get (const phy_info_t* phy_info_ptr, uint16_t* ieee_pcs_align_stat3)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] bbaddr: device base address use FEC_DEC_TOP base address
     * @param[in] *ieee_fec_lane_mapping: 0..7->lane_aligned
     * @param[in] phy_info_ptr:  phy_info pointer
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_ieee_pcs_align_stat3_200g_get (const phy_info_t* phy_info_ptr, uint16_t* ieee_pcs_align_stat3);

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
    return_result_t plp_millenio_kpr4fec_dec_modes_stat_get (const phy_info_t* phy_info_ptr, kpr4fec_modes_sts_s* modes_sts);

    /**
     * @brief  plp_millenio_kpr4fec_dec_igbox_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky, uint8_t fec_bndl, uint8_t func_mode)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] *am_lolock_sticky:
     * @param[in] *am_lock:
     * @param[in] phy_info_ptr:  phy_info pointer
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_igbox_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky, uint8_t fec_bndl, uint8_t func_mode);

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
    return_result_t plp_millenio_kpr4fec_dec_am_lolock_stat_sticky_get (const phy_info_t* phy_info_ptr, kpr4fec_modes_sts_s* modes_sts, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t* fec_am_lolock_stat);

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
    return_result_t plp_millenio_kpr4fec_dec_am_lolock_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t egr0_igr1, uint8_t fec_am_lolock_stat);

    /**
     * @brief       plp_millenio_kpr4fec_dec_dgbox_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t* fec_am_lolock_stat) 
     * @details     
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure; QUAD_SLV01_TOP base address
     * @param[in]   fec_bndl: port entry
     * @param[in]   egr0_igr1: side information
     * @param[out]  fec_dgbox_clsn_stat: collision status indication (valid bits 0..3). 1 : Collision occured 0 : No collision.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_kpr4fec_dec_dgbox_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t* fec_dgbox_clsn_stat);

    /**
     * @brief       plp_millenio_kpr4fec_dec_dgbox_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t fec_am_lolock_stat) 
     * @details     
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure; QUAD_SLV01_TOP base address
     * @param[in]   fec_bndl: port entry
     * @param[in]   egr0_igr1: side information
     * @param[out]  fec_dgbox_clsn_stat: collision status indication (valid bits 0..3). 1 : Collision occured 0 : No collision.
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_kpr4fec_dec_dgbox_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t fec_dgbox_clsn_stat);

    /**
     * @brief       plp_millenio_kpr4fec_dec_hiser_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t* fec_hiser_stat) 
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
    return_result_t plp_millenio_kpr4fec_dec_hiser_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t* fec_hiser_stat);

    /**
     * @brief       plp_millenio_kpr4fec_dec_hiser_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t fec_hiser_stat) 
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
    return_result_t plp_millenio_kpr4fec_dec_hiser_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t fec_hiser_stat);

    /**
     * @brief       plp_millenio_kpr4fec_dec_xdec_err_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t* fec_xdec_err_stat) 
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
    return_result_t plp_millenio_kpr4fec_dec_xdec_err_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t* fec_xdec_err_stat);

    /**
     * @brief       plp_millenio_kpr4fec_dec_xdec_err_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t fec_xdec_err_stat) 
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
    return_result_t plp_millenio_kpr4fec_dec_xdec_err_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t fec_xdec_err_stat);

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
    return_result_t plp_millenio_kpr4fec_dec_link_stat_sticky_get (const phy_info_t* phy_info_ptr, uint8_t fec_quad, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t* link_sticky_ptr);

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
    return_result_t plp_millenio_kpr4fec_dec_link_stat_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t fec_quad, uint8_t fec_bndl, uint8_t egr0_igr1, uint8_t link_sticky);

    /**
     * @brief       plp_millenio_kpr4fec_dec_link_stat_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t* link_stat_ptr) 
     * @details     
     * @property    
     * @public  
     * @private 
     * @example 
     *
     * @param[in]   phy_info_ptr: Pointer to base address structure; OCTAL_TOP base address
     * @param[in]   fec_bndl: fec bundle
     * @param[out]  link_stat_ptr: pointer to link-up live status (0: link down; 1: link up)
     * @return      return_result_t: ENUM return status code as success/warning/error 
     **/
    return_result_t plp_millenio_kpr4fec_dec_link_stat_get (const phy_info_t* phy_info_ptr, uint8_t fec_bndl, uint8_t* link_stat_ptr);

    /**
     * @brief  plp_millenio_kpr4fec_dec_ieee_kp4_dec_ctrl_200g_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_dec_ctrl)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] bbaddr: device base address use FEC_DEC_TOP base address
     * @param[in] *ieee_kp4_dec_ctrl:
     * @param[in] phy_info_ptr:  phy_info pointer
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_ieee_kp4_dec_ctrl_200g_get (const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_dec_ctrl);

    /**
     * @brief  plp_millenio_kpr4fec_dec_ieee_kp4_stat_ctrl_200g_get(const phy_info_t* phy_info_ptr, uint16_t *ieee_kp4_stat_ctrl)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] bbaddr: device base address use FEC_DEC_TOP base address
     * @param[in] *ieee_kp4_stat_ctrl:
     * @param[in] phy_info_ptr:  phy_info pointer
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_ieee_kp4_stat_ctrl_200g_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_kp4_stat_ctrl);

    /**
     * @brief  plp_millenio_kpr4fec_dec_ieee_pcs_lane_mapping_200g_get(const phy_info_t* phy_info_ptr, uint16_t *ieee_pcs_lane_mapping)
     * @detail 
     * @public 
     * @private 
     * 
     * @param[in] bbaddr: device base address use FEC_DEC_TOP base address
     * @param[in] *ieee_fec_lane_mapping: <0..7>.[2:0]->lane_mapping
     * @param[in] phy_info_ptr:  phy_info pointer
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_dec_ieee_pcs_lane_mapping_200g_get(const phy_info_t* phy_info_ptr, uint16_t* ieee_pcs_lane_mapping);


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
     * @param[in] phy_info_ptr:  phy_info pointer
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_kpr4fec_enc_ovrd_dec_fwd_set (const phy_info_t* phy_info_ptr, uint8_t chnl_type, uint8_t ovrd_en, uint8_t ovrd_val);

    /**
     * @brief  plp_millenio_kpr4fec_enc_ovrd_dec_fwd_set (const phy_info_t* phy_info_ptr, uint8_t chnl_type, uint8_t ovrd_en, uint8_t ovrd_val)
     * @detail get config function for fec_dec_fwd on egress/ingress path
     * @public 
     * @private 
     * 
     * @param[in] phy_info_ptr: device base address use PENCFG_REGS base address; MUST use only line-side lane_mask
     * @param[in] egr0_igr1: to identify dec_fwd status for egress (0) or ingress (1) path
     * @param[out] dec_fwd_en_ptr: output status for fec_dec_fwd for given lane_mask
     * @return return_result_t: returns result code
     */
    return_result_t plp_millenio_portcfg_get_fec_dec_fwd_cfg (const phy_info_t* phy_info_ptr, uint8_t egr0_igr1, uint8_t* dec_fwd_en_ptr);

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
return_result_t  plp_millenio_portcfg_set_fec_dec_fwd_cfg(const phy_info_t* phy_info_ptr, capi_direction_t direction, uint8_t enable);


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
    return_result_t plp_millenio_chiptop_get_fec_dec_fwd_cfg (const phy_info_t* phy_info_ptr, uint8_t egr0_igr1, uint8_t* dec_fwd_en_ptr);


#ifdef __cplusplus
}
#endif

#endif
