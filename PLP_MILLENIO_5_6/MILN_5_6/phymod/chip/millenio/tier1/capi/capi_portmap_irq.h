/**
 * @file     capi_portmap_irq.h
 * @author   FW Team
 * @date     9/20/2018
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   port map file
 *
 * @section
 * 
 */

#ifndef CAPI_PORTMAP_IRQ_H
#define CAPI_PORTMAP_IRQ_H

#include "capi_cw_portmap.h"
#include "capi_port_mode.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct capi_pmd_irq_entry_s {
    capi_q0q1_t  irq_quad; 
    uint16_t     cdr_unlock_irq_mask; 
    uint16_t     los_irq_mask; 
} capi_pmd_irq_entry_t; 

typedef struct capi_fecdec_irq_entry_s {
    capi_q0q1_t  irq_quad; 
    uint16_t     igbox_clsn_irq_mask; 
    uint16_t     am_unlock_irq_mask; 
    uint16_t     dgbox_clsn_irq_mask; 
    uint16_t     xdec_err_irq_mask; 
} capi_fecdec_irq_entry_t; 

typedef struct capi_pcsrcv_irq_entry_s {
    capi_q0q1_t      irq_quad; 
    capi_host_inst_t irq_inst; 
    uint16_t         lane_igbox_clsn_irq_mask [4]; 
    uint16_t         lane_lobl_irq_mask [4]; 
    uint16_t         lane_loaml_irq_mask [4]; 
    uint16_t         dskw_loa_irq_mask; 
} capi_pcsrcv_irq_entry_t; 

typedef struct capi_fecenc_irq_entry_s {
    capi_q0q1_t  irq_quad; 
    uint16_t     dgbox_clsn_irq_mask;
    uint16_t     xenc_err_irq_mask;
    uint16_t     ofifo_clsn_irq_mask;
} capi_fecenc_irq_entry_t;

typedef struct capi_pcstmt_irq_entry_s {
    capi_q0q1_t      irq_quad; 
    capi_host_inst_t irq_inst; 
    uint16_t         ogbox_clsn_irq_mask;
} capi_pcstmt_irq_entry_t;

typedef struct capi_fifo_irq_entry_s {
    capi_q0q1_t  irq_quad; 
    uint16_t     afifo_clsn_irq_mask;
    uint16_t     pfifo_clsn_irq_mask [3];
} capi_fifo_irq_entry_t;

typedef struct capi_port_irq_entry_s {
    capi_port_name_t          port_enum; 
    capi_pmd_irq_entry_t      igr_pmd_irq_entry; 
    capi_fecdec_irq_entry_t   igr_fecdec_irq_entry; 
    capi_pcsrcv_irq_entry_t   igr_pcsrcv_irq_entry; 
    capi_fifo_irq_entry_t     igr_fifo_irq_entry; 
    capi_fecenc_irq_entry_t   igr_fecenc_irq_entry; 
    capi_pcstmt_irq_entry_t   igr_pcstmt_irq_entry; 
    capi_pmd_irq_entry_t      egr_pmd_irq_entry; 
    capi_fecdec_irq_entry_t   egr_fecdec_irq_entry; 
    capi_pcsrcv_irq_entry_t   egr_pcsrcv_irq_entry; 
    capi_fifo_irq_entry_t     egr_fifo_irq_entry; 
    capi_fecenc_irq_entry_t   egr_fecenc_irq_entry; 
    capi_pcstmt_irq_entry_t   egr_pcstmt_irq_entry; 
} capi_port_irq_entry_t; 

extern const int plp_millenio_capi_port_irq_entries;

#ifdef __cplusplus
}
#endif
#endif
