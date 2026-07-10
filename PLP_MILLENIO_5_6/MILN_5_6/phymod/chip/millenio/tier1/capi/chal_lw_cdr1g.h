/**
 *
 * @file    chal_lw_cdr1g.h
 * @author  Firmware Team
 * @date     12/01/2016
 * @version 1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   this file includes LINE WRAPPER Timing Recovery block cHAL function prototype definition.
 *
 * @section
 * 
 */
#ifndef CHAL_LW_CDR1G_H
#define CHAL_LW_CDR1G_H

#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************************************
 *
 * Definition -- enum, structure
 *
 *****************************************************************************/
typedef enum
{ 
    os16p5,
    os20p625,
    os21p25 
} cdr1g_os_mode_t; /*!< vco running at 20G, 25G or 26G        */

typedef enum 
{ 
    kp1,
    kp4,
    kp8,
    kp16,
    kp32,
    kp64,
    kp128,
    kp256,
    kp512,
    kp1024 
} cdr1g_bw_prop_t;

typedef enum 
{ 
    kf0,
    kf1,
    kf2,
    kf4,
    kf8,
    kf16,
    kf32 
} cdr1g_bw_integ_t;

/*****************************************************************************
 *
 * Definition -- function
 *
 *****************************************************************************/

/**
 * @brief void chal_lw_cdr1g_reset (ubaddr_t bbaddr, uint8_t port)
 *
 * @detail Reset cdr1g
 *
 * @public 
 * @private 
 * 
 * @param[in] port:        8-bit parameter for general purpose
 * @return void
*/
void chal_lw_cdr1g_reset(ubaddr_t bbaddr, uint8_t port);

/* --------------------------------------------------
 * init
 * --------------------------------------------------
 */
/**
 * @brief void chal_lw_cdr1g_init (an73_vco_t vco, bw_prop_1g_t bw_prop_1g, bw_integ_1g_t bw_integ_1g, ubaddr_t bbaddr, uint8_t port)
 *
 * @detail initializes cdr1g subsampling engine to operate with given VCO rate.
 *         switchs RXPI control from main pam to cdr1g
 *         does not change PLL/PMD settings
 *
 * @public 
 * @private 
 * 
 * @param[in] vco:         given vco freq
 * @param[in] bw_prop_1g:  1g proportional control
 * @param[in] bw_integ_1g: 1g integral control
 * @param[in] bbaddr:      device base address
 * @param[in] port:        8-bit parameter for general purpose
 * @return void
*/

void chal_lw_cdr1g_init(cdr1g_os_mode_t os_mode, cdr1g_bw_prop_t bw_prop_1g, cdr1g_bw_integ_t bw_integ_1g, ubaddr_t bbaddr, uint8_t port);

/* --------------------------------------------------
 * Start CDR
 * --------------------------------------------------
 */
/**
 * @brief void chal_lw_cdr1g_start (ubaddr_t bbaddr, uint8_t port)
 *
 * @detail Start cdr1g
 *
 * @public 
 * @private 
 * 
 * @param[in] port:        8-bit parameter for general purpose
 * @return void
*/

void chal_lw_cdr1g_start (ubaddr_t bbaddr, uint8_t port);

/* --------------------------------------------------
 * Powerdown CDR1G
 * --------------------------------------------------
 */
/**
 * @brief void chal_lw_cdr1g_powerdown(ubaddr_t bbaddr, uint8_t port)
 *
 * @detail Put cdr1g in powerdown state
 *
 * @public 
 * @private 
 * 
 * @param[in] port:        8-bit parameter for general purpose
 * @return void
*/

void chal_lw_cdr1g_powerdown(ubaddr_t bbaddr, uint8_t port);

/**
 * @brief void chal_lw_cdr1g_chk_lock (ubaddr_t bbaddr, uint8_t port)
 *
 * @detail Check CDR overflow and underflow status
 * --------------------------------------------------
 * Check 1G CDR lock
 * Check for CDR Lock,  this is only a crude check,
 * Before calling this chal, there should be a
 * wait time.  After the wait time, we check that
 * the Integ did not over/under flow, and declare lock.
 * --------------------------------------------------
 * 
 * @public 
 * @private 
 * 
 * @param[in] port:        8-bit parameter for general purpose
 * @return void
*/

uint8_t chal_lw_cdr1g_chk_lock(ubaddr_t bbaddr, uint8_t port);

/**
 * @brief void chal_lw_cdr1g_set_lock (ubaddr_t bbaddr, uint8_t lock, uint8_t port)
 *
 * @detail Check CDR overflow and underflow status
 * --------------------------------------------------
 * Set 1G CDR lock
 #
 # This is the same CDR Lock as 
 * --------------------------------------------------
 * 
 * @public 
 * @private 
 * 
 * @param[in] port:        8-bit parameter for general purpose
 * @return void
*/

void chal_lw_cdr1g_set_lock(ubaddr_t bbaddr, uint8_t lock, uint8_t port);


#ifdef __cplusplus
}
#endif

#endif
