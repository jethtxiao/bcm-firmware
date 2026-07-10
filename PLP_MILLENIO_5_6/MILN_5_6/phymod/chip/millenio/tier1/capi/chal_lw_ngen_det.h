/**
 *
 * @file chal_lw_ngen_det.h 
 * @author  
 * @date     12/01/2016
 * @version 1.0
 *
 * @property	$ Copyright: (c) 2020 Broadcom All Rights Reserved $
 *       No portions of this material may be reproduced in any form without the
 *       written permission of: 
 *               Broadcom
 *               1320 Ridder Park Drive
 *               San Jose, California 95131
 *               United States
 * All information contained in this document/file is Broadcom Limit company
 * private proprietary, trade secret, and remains the property of Broadcom
 * Limited. The intellectual and technical concepts contained herein are
 * proprietary to Broadcom and may be covered by U.S. and Foreign Patents,
 * patents in process, and are protected by trade secret or copyright law.
 * Dissemination of this information or reproduction of this material is strictly
 * forbidden unless prior written permission is obtained from Bloadcom Limited.
 *
 * @brief   this file includes cHAL function implementation.
 *
 * @section
 * 
 */
#ifndef CHAL_LW_NGEN_DET_H
#define CHAL_LW_NGEN_DET_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    RAND_NOISE,
    DET_NOISE,
} ngen_err_type;

typedef enum {
    NGEN_NO_ERROR = 0,
    MSB_ONLY = 1,
    LSB_ONLY = 2,
    LSB_MSB_BOTH = 3,
} ngen_lsb_msb;

typedef struct {
    uint8_t bypass_ngen; /* bypass NGEN */
    ngen_lsb_msb lsb_msb_mode; /* set up LSB/MSB NGEN */
    ngen_err_type err_type; /* error type */
} ngen_mode_cfg_s;

typedef struct {
    uint16_t max_frame_lo; /* low-16b of 48-bit max_frame */
    uint16_t max_frame_md; /* mid-16b of 48-bit max_frame */
    uint16_t max_frame_hi; /* hi-16b of  48-bit max_frame */
    uint16_t frame_len; /* 16b frame length */
} ngen_framing_cfg_s;

typedef struct {
    uint8_t mask_a_id; /*!< 1st 40-bit column used for error injection */
    uint8_t mask_b_id; /*!< 2nd 40-bit column used for error injection, this value should be larger than 'mask_a_id' */
    uint16_t mask_a_0; /*!< [ 9: 0] 10-bit error mask for 40-bit 'mask_a_id' */
    uint16_t mask_a_1; /*!< [19:10] 10-bit error mask for 40-bit 'mask_a_id' */
    uint16_t mask_a_2; /*!< [29:20] 10-bit error mask for 40-bit 'mask_a_id' */
    uint16_t mask_a_3; /*!< [39:30] 10-bit error mask for 40-bit 'mask_a_id' */
    uint16_t mask_b_0; /*!< [ 9: 0] 10-bit error mask for 40-bit 'mask_b_id' */
    uint16_t mask_b_1; /*!< [19:10] 10-bit error mask for 40-bit 'mask_b_id' */
    uint16_t mask_b_2; /*!< [29:20] 10-bit error mask for 40-bit 'mask_b_id' */
    uint16_t mask_b_3; /*!< [39:30] 10-bit error mask for 40-bit 'mask_b_id' */
} ngen_det_cfg_s;

typedef struct {
    uint16_t tot_frames_inj_lo; /* low-16b of 48-bit tot_frames_inj */
    uint16_t tot_frames_inj_md; /* mid-16b of 48-bit tot_frames_inj */
    uint16_t tot_frames_inj_hi; /* hi-16b of  48-bit tot_frames_inj */
    uint16_t tot_bit0s_inj_lo; /* low-16b of 48-bit tot_bit0s_inj */
    uint16_t tot_bit0s_inj_md; /* mid-16b of 48-bit tot_bit0s_inj */
    uint16_t tot_bit0s_inj_hi; /* hi-16b of  48-bit tot_bit0s_inj */
    uint16_t tot_bit1s_inj_lo; /* low-16b of 48-bit tot_bit1s_inj */
    uint16_t tot_bit1s_inj_md; /* mid-16b of 48-bit tot_bit1s_inj */
    uint16_t tot_bit1s_inj_hi; /* hi-16b of  48-bit tot_bit1s_inj */
} ngen_inj_ber_cfg_s;

/**
 * @brief  chal_lw_ngen_block_en(ubaddr_t bbaddr, uint8_t port)
 * @detail enable clock and reset 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_ngen_block_en(ubaddr_t bbaddr, uint8_t port);

/**
 * @brief  chal_lw_ngen_err_inj_en (ubaddr_t bbaddr, uint8_t err_inj_en, uint8_t port)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] err_inj_en:
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_ngen_err_inj_en(ubaddr_t bbaddr, uint8_t err_inj_en, uint8_t port);

/**
 * @brief  chal_lw_ngen_err_inj_mode (ubaddr_t bbaddr, ngen_mode_cfg_s *cfg, uint8_t port)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *cfg:
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_ngen_err_inj_mode(ubaddr_t bbaddr, ngen_mode_cfg_s* cfg, uint8_t port);

/**
 * @brief  chal_lw_ngen_err_inj_framing (ubaddr_t bbaddr, ngen_framing_cfg_s *cfg, uint8_t port)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *cfg:
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_ngen_err_inj_framing(ubaddr_t bbaddr, ngen_framing_cfg_s* cfg, uint8_t port);

/**
 * @brief  chal_lw_ngen_check_inj_ber (ubaddr_t bbaddr, ngen_inj_ber_cfg_s *cfg, uint8_t port)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *cfg:
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_ngen_check_inj_ber(ubaddr_t bbaddr, ngen_inj_ber_cfg_s* cfg, uint8_t port);

/**
 * @brief  chal_lw_ngen_det_err_conf_msb (ubaddr_t bbaddr, ngen_det_cfg_s *cfg, uint8_t port)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *cfg:
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_ngen_det_err_conf_msb(ubaddr_t bbaddr, ngen_det_cfg_s* cfg, uint8_t port);

/**
 * @brief  chal_lw_ngen_det_err_conf_lsb (ubaddr_t bbaddr, ngen_det_cfg_s *cfg, uint8_t port)
 * @detail 
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *cfg:
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_ngen_det_err_conf_lsb(ubaddr_t bbaddr, ngen_det_cfg_s* cfg, uint8_t port);

/**
 * @brief  chal_lw_poll_ngen_err_inj_done(ubaddr_t bbaddr, uint8_t *ngen_err_inj_done, uint8_t port)
 * @detail poll for NGEN error injection done status bit
 * @public 
 * @private 
 * 
 * @param[in] bbaddr device base address 
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_poll_ngen_err_inj_done(ubaddr_t bbaddr, uint8_t* ngen_err_inj_done, uint8_t port);

/**
 * @brief  chal_ngen_stat_cntr_clr_all (ubaddr_t bbaddr, uint8_t port)
 * @detail pulse clear NGEN error counters in NGEN clock domain
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_pgen_stat_dec_clr_all(ubaddr_t bbaddr, uint8_t port);

/**
 * @brief  chal_lw_ngen_stat_md_latch_all (ubaddr_t bbaddr, uint8_t port)
 * @detail pulse to latch NGEN error counters from NGEN clock domain to MD clock domain
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_ngen_stat_md_latch_all(ubaddr_t bbaddr, uint8_t port);

/**
 * @brief  chal_lw_ngen_stat_md_clr_all (ubaddr_t bbaddr, uint8_t port)
 * @detail pulse to clear NGEN error counters in MD clock domain
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_ngen_stat_md_clr_all(ubaddr_t bbaddr, uint8_t port);

#ifdef __cplusplus
}
#endif

#endif
