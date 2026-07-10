/**
 *
 * @file chal_lw_ngen_rand.h 
 * @author  
 * @date     01/03/2017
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
#ifndef CHAL_LW_NGEN_RAND_H
#define CHAL_LW_NGEN_RAND_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t avg_err_per_1m; /*!< Average number of Gaussian bit errors per 1 million bits (0 ~ 1,000,000) for BERin=avg_err_per_1m/1,000,000 */
    uint32_t max_err_per_1m; /*!< Maximum number of bit errors per FEC frame by assuming FEC frame size is 1 million bits (0 ~ 1,000,000). It is normalized by the real FEC frame size. This value is used for BERmax=max_err_per_1m/1,000,000 to limit the upper Gaussian error distribution or to inject fixed number of bit errors per FEC frame by setting it lower than 'avg_err_per_1m'. For normal Gaussian error injection, this value should be set to a very large value (e.g. 1,000,000) */
    uint32_t fec_frame_size; /*!< Number of bits per 1 FEC frame (0 ~ 2^32-1) to setup maximum number of bit errors per FEC frame */
} ngen_rand_cfg_s;

/**
 * @brief  chal_lw_tx_ngen_rand_err_conf_lsb (ubaddr_t bbaddr, ngen_rand_cfg_s *cfg, uint8_t port)
 * @detail Configure rand error injector nGen at LineWrapper for LSB
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *cfg: Reference for struct data 'ngen_rand_cfg_s'
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_tx_ngen_rand_err_conf_lsb(ubaddr_t bbaddr, ngen_rand_cfg_s* cfg, uint8_t port);

/**
 * @brief  chal_lw_tx_ngen_rand_err_conf_msb (ubaddr_t bbaddr, ngen_rand_cfg_s *cfg, uint8_t port)
 * @detail Configure rand error injector nGen at LineWrapper for MSB
 * @public 
 * @private 
 * 
 * @param[in] bbaddr: device base address
 * @param[in] *cfg: Reference for struct data 'ngen_rand_cfg_s'
 * @param[in] port:  8-bit parameter for general purpose
 * @return return_result_t: returns result code
*/
return_result_t chal_lw_tx_ngen_rand_err_conf_msb(ubaddr_t bbaddr, ngen_rand_cfg_s* cfg, uint8_t port);

#ifdef __cplusplus
}
#endif

#endif
