/*
 *
 * $Id: millenio_diag_seq_adapter.h Exp $
 *
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 */

#ifndef MILLENIO_DIAG_SEQ_ADAPTER_SEQ_H
#define MILLENIO_DIAG_SEQ_ADAPTER_SEQ_H
#include <phymod/phymod_diagnostics.h>
#include "millenio_common.h"
#include "./capi/capi.h"
typedef struct millenio_prbs_ml_err_s {
    uint32_t        msb_err;
    uint32_t        lsb_err;
}millenio_prbs_ml_err_t;

typedef struct millenio_prbs_status_s {
    uint32_t prbs_lock;      /* Whether PRBS is currently locked */
    uint32_t prbs_lock_loss; /* Whether PRBS was unlocked since last call */
    union {
        uint32_t s_err;      /* PRBS errors count */
        millenio_prbs_ml_err_t ml_err;
    }err;
} millenio_prbs_status_t;

typedef enum millenio_prbs_direction_sel_e {
    millenioPrbsDirectionSelTXRX = 0,  /* TXRX: PRBS Generator and Checker */
    millenioPrbsDirectionSelRX,        /* RX: PRBS Checker */
    millenioPrbsDirectionSelTX,        /* TX: PRBS Generator */
    millenioPrbsDirectionSelCount
} millenio_prbs_direction_sel_t;

typedef enum millenio_prbs_type_e {
    millenioPrbsLineWrapper = 0,  /* PRBS on Line Wrapper */
    millenioPrbsBlackhawk,        /* PRBS on Blackhawk */
    millenioPrbsIngressFEC,       /* PRBS on Ingress FEC */
    millenioPrbsEgressFEC,        /* PRBS on Egress FEC */
    millenioPrbsClientFEC,        /* PRBS on Client FEC */
    millenioPrbsLineFEC,          /* PRBS on Line FEC */
    millenioPrbsTypeCount
} millenio_prbs_type_t;

int  _plp_millenio_epdm_to_capi_prbs_type(millenio_prbs_type_t* ptype_ptr,
                                             capi_prbs_info_t*    prbs_info_ptr);
int _plp_millenio_capi_to_epdm_prbs_type(capi_prbs_info_t*    prbs_info_ptr,
                                            millenio_prbs_type_t* ptype_ptr);
capi_direction_t _plp_millenio_epdm_to_capi_direction(millenio_phy_access_t* phy, millenio_prbs_direction_sel_t* prbs_dir_ptr);
int _plp_millenio_epdm_to_capi_prbs_poly(const plp_millenio_phymod_prbs_poly_t* prbs_poly_ptr,
                                     capi_prbs_info_t*          prbs_info_ptr);
int _plp_millenio_epdm_to_capi_prbs_invert(capi_phy_info_t* phy_info_ptr,
                                             const uint32_t*   invert_ptr,
                                             capi_prbs_info_t* prbs_info_ptr);
int _plp_millenio_capi_to_epdm_prbs_poly(capi_prbs_info_t*    prbs_info_ptr,
                                            plp_millenio_phymod_prbs_poly_t* prbs_poly_ptr);

int _plp_millenio_capi_to_epdm_prbs_invert(capi_phy_info_t* phy_info_ptr,
                                             capi_prbs_info_t* prbs_info_ptr,
                                             uint32_t*        invert_ptr);
int _plp_millenio_epdm_to_capi_prbs_enable(uint32_t* prbs_enable_ptr,
                                              capi_prbs_info_t*  prbs_info_ptr);

int _plp_millenio_capi_to_epdm_prbs_enable(capi_prbs_info_t*    prbs_inf_ptr,
                                               uint32_t*           en_ptr);

int _plp_millenio_capi_to_epdm_prbs_status(capi_phy_info_t*   phy_info_ptr,
                                              capi_prbs_status_t*   capi_prbs_status_ptr,
                                              millenio_prbs_status_t* epdm_prbs_status_ptr);

int _plp_millenio_capi_to_epdm_phy_diagnostics(capi_diag_info_t*          diag_info_ptr,
                                                   phymod_phy_pam4_diagnostics_t* phy_diag_ptr);


#endif


