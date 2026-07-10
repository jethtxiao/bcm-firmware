/**
 *
 * @file    chal_an73.h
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

#ifndef CHAL_AN73_H
#define CHAL_AN73_H

#ifdef __cplusplus
extern "C" {
#endif

/* uncomment for DV */
/*#define RTL_SIM*/

#include "regs_common.h"
#include "chal_lw_cdr1g.h"

typedef enum
{
    an73_incompatible_vco,
    an73_vco20g,
    an73_vco25g,
    an73_vco26g 
} an73_vco_t; /*!< vco running at 20G, 25G or 26G        */

typedef union 
{
    uint16_t word;
    struct 
    {
#ifdef CAPI_IS_BIG_ENDIAN
        uint16_t reserved3 : 3;
        uint16_t cl73_autoneg_complete : 1;
        uint16_t reserved2 : 3;
        uint16_t pmd_rx_dme_en : 1;
        uint16_t reserved1 : 3;
        uint16_t cl73_mr_lp_autoneg_able : 1;
        uint16_t reserved0 : 3;
        uint16_t cl73_mr_autoneg_able : 1;
#else /* LITTLE ENDIAN */
        uint16_t cl73_mr_autoneg_able : 1;
        uint16_t reserved0 : 3;
        uint16_t cl73_mr_lp_autoneg_able : 1;
        uint16_t reserved1 : 3;
        uint16_t pmd_rx_dme_en : 1;
        uint16_t reserved2 : 3;
        uint16_t cl73_autoneg_complete : 1;
        uint16_t reserved3 : 3;
#endif
    } f;
} an73_lpstat_t;

typedef union 
{
    uint16_t word;
    struct 
    {
#ifdef CAPI_IS_BIG_ENDIAN
        uint16_t reserved2 : 6;
        uint16_t parallel_detection_fault : 1;
        uint16_t reserved1 : 1;
        uint16_t extended_next_pagestatus : 1;
        uint16_t page_received : 1;
        uint16_t auto_negotiationcomplete : 1;
        uint16_t remote_fault : 1;
        uint16_t auto_negotiationability : 1;
        uint16_t link_status : 1;
        uint16_t reserved0 : 1;
        uint16_t link_partner_auto_negotiationability : 1;
#else /* LITTLE ENDIAN */
        uint16_t link_partner_auto_negotiationability : 1;
        uint16_t reserved0 : 1;
        uint16_t link_status : 1;
        uint16_t auto_negotiationability : 1;
        uint16_t remote_fault : 1;
        uint16_t auto_negotiationcomplete : 1;
        uint16_t page_received : 1;
        uint16_t extended_next_pagestatus : 1;
        uint16_t reserved1 : 1;
        uint16_t parallel_detection_fault : 1;
        uint16_t reserved2 : 6;
#endif
    } f;
} an73_anstat_t;

typedef enum 
{
    AN_ENABLE = 1 << 0,
    TRANSMIT_DISABLE = 1 << 1,
    ABILITY_DETECT = 1 << 2,
    ACKNOWLEDGE_DETECT = 1 << 3,
    COMPLETE_ACKNOWLEDGE = 1 << 4,
    NEXT_PAGE_WAIT = 1 << 5,
    AN_GOOD_CHECK = 1 << 6,
    AN_GOOD = 1 << 7,
    LINK_STATUS_CHECK = 1 << 8,
    PARALLEL_DETECTION_FAULT = 1 << 9,
    AN_GOOD_CHECK_BAM37 = 1 << 10,
    TRANSMIT_DISABLE_BAM37 = 1 << 11,
} an73_arbfsm_t;

typedef union 
{
    uint16_t word;
    struct 
    {
#ifdef CAPI_IS_BIG_ENDIAN
        uint16_t incompatible_link : 1;
        uint16_t ack_nonce_match : 1;
        uint16_t sigdet_timeout : 1;
        uint16_t link_fail_inhibit_timer_don : 1;
        an73_arbfsm_t arb_fsm : 12;
#else /* LITTLE ENDIAN */
        an73_arbfsm_t arb_fsm : 12;
        uint16_t link_fail_inhibit_timer_don : 1;
        uint16_t sigdet_timeout : 1;
        uint16_t ack_nonce_match : 1;
        uint16_t incompatible_link : 1;
#endif
    } f;
} an73_ustat1_t;

typedef enum 
{
    NONE,
    BASER_FEC,
    RS_FEC
} an73_fec_t;

/* resolved mode */
typedef enum 
{
    M_INCOMPATIBLE = 0,
    M_IEEE_10G_KR = 1 << 2,
    M_IEEE_40G_KR4 = 1 << 3,
    M_IEEE_40G_CR4 = 1 << 4,
    M_IEEE_25G_CRSKRS = 1 << 8,
    M_IEEE_25G_CR1KR1 = 1 << 9,
    M_IEEE_100G_KR4 = 1 << 11,
    M_IEEE_100G_CR4 = 1 << 12,
    M_IEEE_50GKRCR = 1 << 15 |  1 << 24,
    M_IEEE_100GKR2CR2 = 1 << 15 |  1 << 23,
    M_IEEE_200GKR4CR4 = 1 << 15 |  1 << 22,
    M_C50G_25G_CR1KR1 = 1 << 15 | 1 << 16,
    M_C50G_50G_CR2KR2 = 1 << 15 | 1 << 17,
    M_BAM_50G_BRCM_FEC_544_CR2_KR2 = 1 << 15 | 1 << 18,
    M_BAM_200G_BRCM_KR4_CR4 = 1 << 15 | 1 << 19,
    M_BAM_100G_BRCM_KR4_CR4 = 1 << 15 | 1 << 20,
    M_BAM_100G_BRCM_FEC_528_KR2_CR2 = 1 << 15 | 1 << 21,
    M_BAM_100G_BRCM_NO_FEC_KR2_CR2 = 1 << 15 | 1 << 25,
    M_BAM_100G_BRCM_NO_FEC_X4 = 1 << 15 | 1 << 26,
    M_C50G_50G_X8 = 1 << 15 | 1 << 27
} lw_mode_t;

void chal_an73_tx_set_squelch(bool enable, ubaddr_t bbaddr, uint8_t port);
void chal_an73_rx_set_squelch(bool enable, ubaddr_t bbaddr, uint8_t port);
void chal_an73_set_linkup(bool up, ubaddr_t bbaddr, uint8_t port);
void chal_an73_debug_set_trap_angood(bool enable, ubaddr_t bbaddr, uint8_t port);
void chal_an73_debug_set_trap_angoodcheck(bool enable, ubaddr_t bbaddr, uint8_t port);
void chal_an73_debug_set_trap_abilitydetect(bool enable, ubaddr_t bbaddr, uint8_t port);
void chal_an73_tx_reset(ubaddr_t bbaddr, uint8_t port);
void chal_an73_rx_reset(ubaddr_t bbaddr, uint8_t port);
void chal_an73_cdr1g_reset(ubaddr_t bbaddr, uint8_t port);
void chal_an73_reset(ubaddr_t bbaddr, ubaddr_t an_bbaddr, bool bIsLine, uint8_t port);
void chal_an73_tx_init (an73_vco_t vco, cdr1g_bw_prop_t bw_prop_1g, cdr1g_bw_integ_t bw_integ_1g, ubaddr_t bbaddr, ubaddr_t an_bbaddr, bool bIsLine, uint8_t port);
void chal_an73_rx_init(ubaddr_t bbaddr, ubaddr_t an_bbaddr, bool bIsLine, uint8_t port);
void chal_an73_init (an73_vco_t vco, cdr1g_bw_prop_t bw_prop_1g, cdr1g_bw_integ_t bw_integ_1g, ubaddr_t bbaddr, ubaddr_t an_bbaddr, bool bIsLine, uint8_t port);
void chal_an73_put_basepage(uint16_t word[], ubaddr_t bbaddr, uint8_t port);
void chal_an73_put_nextpage(uint16_t word[], ubaddr_t bbaddr, uint8_t port);
void chal_an73_get_basepage(uint16_t word[], ubaddr_t bbaddr, uint8_t port);
void chal_an73_get_nextpage(uint16_t word[], ubaddr_t bbaddr, uint8_t port);
void chal_an73_softan_reset(ubaddr_t bbaddr, uint8_t port);
void chal_an73_softan_init(ubaddr_t bbaddr, uint8_t port);
void chal_an73_set_hcd(uint32_t mode, an73_fec_t fec, ubaddr_t bbaddr, uint8_t port);
void chal_an73_force_incompatible_link(ubaddr_t bbaddr, uint8_t port);
uint16_t chal_an73_get_lpstatus(ubaddr_t bbaddr, uint8_t port);
uint16_t chal_an73_get_raw_anstatus(ubaddr_t bbaddr, uint8_t port);
uint16_t chal_an73_get_anstatus(ubaddr_t bbaddr, uint8_t port);
uint16_t chal_an73_get_ustat1(ubaddr_t bbaddr, uint8_t port);
void chal_an73_tmr_set_heartbeat(uint16_t tmr_val, ubaddr_t bbaddr, uint8_t port);
void chal_an73_tmr_set_breaklink(uint16_t tmr_val, ubaddr_t bbaddr, uint8_t port);
void chal_an73_tmr_set_ignorelink(uint16_t tmr_val, ubaddr_t bbaddr, uint8_t port);
void chal_an73_tmr_set_linkfailinhibit(uint16_t tmr_val, ubaddr_t bbaddr, uint8_t port);
void chal_an73_tmr_set_linkfailtimerqual(bool enable, ubaddr_t bbaddr, uint8_t port);
void chal_an73_tmr_set_linkfailtimer_disable(bool disable, ubaddr_t bbaddr, uint8_t port);
void chal_an73_enable (ubaddr_t bbaddr, ubaddr_t an_bbaddr,  bool bIsLine, uint8_t port);

#ifdef __cplusplus
}
#endif
#endif
