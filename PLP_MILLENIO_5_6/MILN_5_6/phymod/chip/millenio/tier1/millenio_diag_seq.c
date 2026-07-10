/*
*
* $Id: millenio_diag_seq.c,  $
*
*
* $Copyright: (c) 2020 Broadcom.
* Broadcom Proprietary and Confidential. All rights reserved.$
*
*/

#include <phymod/phymod.h>
#include <phymod/phymod_diagnostics.h>
#include <phymod/phymod_diagnostics_dispatch.h>
#ifdef PHYMOD_MILLENIO_SUPPORT
#include "millenio_common_adapter.h"
#include "millenio_diag_seq.h"
#include "millenio_diag_seq_adapter.h"

int _plp_millenio_phy_prbs_config_set(millenio_phy_access_t* phy, uint32_t flags, const plp_millenio_phymod_prbs_t* prbs)
{
    capi_phy_info_t   phy_info;
    capi_prbs_info_t  prbs_info;
    millenio_prbs_direction_sel_t tx_rx;
    millenio_prbs_type_t prbs_type = 0;
    PHYMOD_MEMSET(&phy_info,0, sizeof(capi_phy_info_t));
    PHYMOD_MEMSET(&prbs_info,0, sizeof(capi_prbs_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    MILLENIO_PRBS_DIR_SEL(tx_rx, phy->port_loc, flags);
    MILLENIO_PRBS_TYPE_SEL(prbs_type,phy,phy->port_loc,phy->access.flags);

    prbs_info.direction = _plp_millenio_epdm_to_capi_direction(phy, &tx_rx);

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_prbs_type(&prbs_type, &prbs_info));
    if(prbs_info.direction == DIR_BOTH)
    {
        prbs_info.direction = DIR_INGRESS;
        PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_prbs_poly(&prbs->poly, &prbs_info));
        prbs_info.direction = DIR_EGRESS;
        PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_prbs_poly(&prbs->poly, &prbs_info));
        prbs_info.direction = DIR_BOTH;
    }else{
        PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_prbs_poly(&prbs->poly, &prbs_info));
    }
    PHYMOD_DEBUG_INFO(("invert %d\r\n", prbs->invert ));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_prbs_invert(&phy_info, &prbs->invert, &prbs_info));

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_prbs_config(&phy_info, &prbs_info));
    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_prbs_config_get(millenio_phy_access_t* phy, uint32_t flags, plp_millenio_phymod_prbs_t* prbs)
{
    capi_phy_info_t   phy_info;
    capi_prbs_info_t  prbs_info;
    millenio_prbs_direction_sel_t tx_rx;
    millenio_prbs_type_t prbs_type = 0;
    PHYMOD_MEMSET(&phy_info,0, sizeof(capi_phy_info_t));
    PHYMOD_MEMSET(&prbs_info,0, sizeof(capi_prbs_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    MILLENIO_PRBS_DIR_SEL(tx_rx, phy->port_loc, flags);
    MILLENIO_PRBS_TYPE_SEL(prbs_type,phy,phy->port_loc,phy->access.flags);
    prbs_info.direction = _plp_millenio_epdm_to_capi_direction(phy, &tx_rx);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_prbs_type(&prbs_type, &prbs_info));
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_prbs_config(&phy_info, &prbs_info));
    PHYMOD_DEBUG_INFO(("plp_millenio_capi_get_prbs_config %d\n",prbs_info.op.pcfg.poly.bh_poly));

    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_prbs_poly(&prbs_info, &prbs->poly));

    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_prbs_invert(&phy_info, &prbs_info, &prbs->invert));

    return  PHYMOD_E_NONE;
}

int _plp_millenio_phy_prbs_enable_set(millenio_phy_access_t* phy, uint32_t flags, uint32_t enable)
{
    capi_phy_info_t   phy_info;
    capi_prbs_info_t  prbs_info;
    millenio_prbs_direction_sel_t tx_rx;
    millenio_prbs_type_t prbs_type = 0;
    PHYMOD_MEMSET(&phy_info,0, sizeof(capi_phy_info_t));
    PHYMOD_MEMSET(&prbs_info,0, sizeof(capi_prbs_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    MILLENIO_PRBS_DIR_SEL(tx_rx, phy->port_loc, flags);
    MILLENIO_PRBS_TYPE_SEL(prbs_type,phy,phy->port_loc,phy->access.flags);
    prbs_info.direction = _plp_millenio_epdm_to_capi_direction(phy, &tx_rx);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_prbs_type(&prbs_type, &prbs_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_prbs_enable(&enable, &prbs_info));

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_prbs_enable(&phy_info, &prbs_info));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_prbs_enable_get(millenio_phy_access_t* phy, uint32_t flags, uint32_t* enable)
{
    capi_phy_info_t   phy_info;
    capi_prbs_info_t  prbs_info;
    millenio_prbs_direction_sel_t tx_rx;
    millenio_prbs_type_t prbs_type = 0;
    PHYMOD_MEMSET(&phy_info,0, sizeof(capi_phy_info_t));
    PHYMOD_MEMSET(&prbs_info,0, sizeof(capi_prbs_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    MILLENIO_PRBS_DIR_SEL(tx_rx, phy->port_loc, flags);
    MILLENIO_PRBS_TYPE_SEL(prbs_type,phy,phy->port_loc,phy->access.flags);
    prbs_info.direction = _plp_millenio_epdm_to_capi_direction(phy, &tx_rx);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_prbs_type(&prbs_type, &prbs_info));

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_prbs_enable(&phy_info, &prbs_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_prbs_enable(&prbs_info, enable));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_prbs_status_get(millenio_phy_access_t* phy, uint32_t flags, plp_millenio_phymod_prbs_status_t* prbs_status)
{
    capi_phy_info_t   phy_info;
    millenio_prbs_type_t prbs_type = 0;
    millenio_prbs_status_t status;
    capi_prbs_status_t capi_prbs_status;
    PHYMOD_MEMSET(&phy_info,0, sizeof(capi_phy_info_t));
    PHYMOD_MEMSET(&status, 0, sizeof(millenio_prbs_status_t));
    PHYMOD_MEMSET(&capi_prbs_status, 0, sizeof(capi_prbs_status_t));

    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    MILLENIO_PRBS_TYPE_SEL(prbs_type,phy,phy->port_loc,phy->access.flags);

    if(prbs_type == millenioPrbsBlackhawk){
        capi_prbs_status.prbs_type = CAPI_PRBS_BLACKHAWK;
    }
    if(prbs_type == millenioPrbsLineWrapper){
        capi_prbs_status.prbs_type = CAPI_PRBS_LINE_WRAPPER;
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_prbs_status(&phy_info, &capi_prbs_status));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_prbs_status(&phy_info, &capi_prbs_status, &status));
    prbs_status->prbs_lock &= status.prbs_lock;
    prbs_status->prbs_lock_loss |= status.prbs_lock_loss;
    if (phy_info.core_ip == CORE_IP_CLIENT) {
        if((prbs_status->error_count + status.err.s_err) > 0x7FFFFFFF) {
            prbs_status->error_count = 0x7FFFFFFF;
        } else {
                    prbs_status->error_count += status.err.s_err;
        }
     } else {
         if ((prbs_status->error_count + status.err.ml_err.msb_err) > 0xFFFFFFFF) {
             prbs_status->error_count = 0xFFFFFFFF;
         } else {
                prbs_status->error_count += status.err.ml_err.msb_err;
                if ((prbs_status->error_count  + status.err.ml_err.lsb_err) > 0xFFFFFFFF) {
                    prbs_status->error_count = 0xFFFFFFFF;
                } else {
                    prbs_status->error_count += status.err.ml_err.lsb_err;
               }
          }
    }
    return PHYMOD_E_NONE;
}


int _plp_millenio_phy_eyescan_run(millenio_phy_access_t* phy, uint32_t flags, plp_millenio_phymod_eyescan_mode_t mode, const plp_millenio_phymod_phy_eyescan_options_t* eyescan_options)
{
    capi_phy_info_t      phy_info;
    capi_eyescan_info_t  eyescan_info;
    capi_eye_margin_proj_info_t eye_proj_info;
    PHYMOD_DEBUG_INFO(("flags = %d, mode = %d\n", flags, mode));
    PHYMOD_MEMSET((void *)&phy_info, 0, sizeof(capi_phy_info_t));
    PHYMOD_MEMSET((void *)&eyescan_info, 0, sizeof(capi_eyescan_info_t));
    PHYMOD_MEMSET((void *)&eye_proj_info, 0, sizeof(eye_proj_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    if (mode == phymodEyescanModeFast) {
          PHYMOD_IF_ERR_RETURN(plp_millenio_capi_eyescan(&phy_info, &eyescan_info));
    } else if (mode == phymodEyescanModeBERProj) {
        eye_proj_info.rate = (double)eyescan_options->linerate_in_khz * 1000 * 1000;
        eye_proj_info.ber_scan_mode = eyescan_options->ber_proj_scan_mode;
        eye_proj_info.timer_control = eyescan_options->ber_proj_timer_cnt;
        eye_proj_info.max_error_control = eyescan_options->ber_proj_err_cnt;
        PHYMOD_IF_ERR_RETURN(plp_millenio_capi_eye_margin_proj(&phy_info, &eye_proj_info));
    }
    return PHYMOD_E_NONE;
}

int _plp_millenio_core_diagnostics_get(millenio_phy_access_t* phy, plp_millenio_phymod_core_diagnostics_t* diag)
{
    capi_phy_info_t         phy_info;
    capi_temp_status_info_t capi_temp;
    capi_voltage_status_info_t capi_voltage;

    PHYMOD_MEMSET((void *)&phy_info, 0, sizeof(capi_phy_info_t));
    PHYMOD_MEMSET(&capi_temp, 0, sizeof(capi_temp_status_info_t));
    PHYMOD_MEMSET(&capi_voltage, 0, sizeof(capi_voltage_status_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_temperture_status(&phy_info, &capi_temp));
    diag->temperature = capi_temp.temperature;
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_voltage_status(&phy_info, &capi_voltage));
    diag->voltage = capi_voltage.voltage;

    return PHYMOD_E_NONE;
}


int _plp_millenio_phy_diagnostics_get(millenio_phy_access_t* phy, phymod_phy_pam4_diagnostics_t*  diag)
{
    capi_phy_info_t  phy_info;
    capi_diag_info_t diag_info; /* Probably we need to allocate dynamic memory otherwise we might risk to ran out of stack memory */

    PHYMOD_MEMSET((void *)&phy_info, 0, sizeof(capi_phy_info_t));
    PHYMOD_MEMSET((void *)&diag_info, 0, sizeof(capi_diag_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));


    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_diagnostics(&phy_info, &diag_info));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_capi_to_epdm_phy_diagnostics(&diag_info, diag));

    return PHYMOD_E_NONE;

}

int _plp_millenio_phy_pmd_info_dump(millenio_phy_access_t* phy, char* type)
{
    PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, (_PHYMOD_MSG("API support is not available")));
}

int _plp_millenio_phy_prbs_error_inject_set(millenio_phy_access_t* phy, phymod_prbs_error_inject_t prbs_error_inject)
{

    capi_phy_info_t  phy_info;
    capi_prbs_err_inject_t prbs_err_inject;

    PHYMOD_MEMSET((void *)&phy_info, 0, sizeof(capi_phy_info_t));
    PHYMOD_MEMSET(&prbs_err_inject, 0, sizeof(capi_prbs_err_inject_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    prbs_err_inject.inject_err_num = prbs_error_inject.no_of_error_bits;
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_prbs_inject_error(&phy_info, &prbs_err_inject));

    return PHYMOD_E_NONE;
}

int _plp_millenio_phy_prbs_error_analyzer_proj(millenio_phy_access_t* phy, uint16_t prbs_error_fec_size, uint8_t hist_errcnt_thresh, uint32_t timeout_s)
{
   capi_phy_info_t  phy_info;

   PHYMOD_MEMSET((void *)&phy_info, 0, sizeof(capi_phy_info_t));
   PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

   PHYMOD_IF_ERR_RETURN(plp_millenio_capi_prbs_error_analyzer_proj(&phy_info, prbs_error_fec_size, hist_errcnt_thresh, timeout_s));

   return PHYMOD_E_NONE;
}

int _plp_millenio_phy_pattern_enable_set(millenio_phy_access_t* phy, uint32_t enable, const plp_millenio_phymod_pattern_t* pattern)
{
   capi_phy_info_t  phy_info;
   capi_test_pattern_cfg_t patt_cfg;

   PHYMOD_MEMSET((void *)&phy_info, 0, sizeof(capi_phy_info_t));
   PHYMOD_MEMSET(&patt_cfg, 0, sizeof(capi_test_pattern_cfg_t));
   PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
   patt_cfg.enable = enable;
   /* coverity[mixed_enums] */
   if (pattern->pattern) {
       patt_cfg.type = *(millenio_pattern_type_t *)pattern->pattern;
   } else {
       PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, (_PHYMOD_MSG("No valid test pattern is provided")));
   }
   patt_cfg.sq_patt_mode = pattern->pattern_len;
   PHYMOD_IF_ERR_RETURN(plp_millenio_capi_set_test_pattern_enable(&phy_info, &patt_cfg));

   return PHYMOD_E_NONE;
}

int _plp_millenio_phy_pattern_enable_get(millenio_phy_access_t* phy, uint32_t *enable, plp_millenio_phymod_pattern_t* pattern)
{
   capi_phy_info_t  phy_info;
   capi_test_pattern_cfg_t patt_cfg;

   PHYMOD_MEMSET((void *)&phy_info, 0, sizeof(capi_phy_info_t));
   PHYMOD_MEMSET(&patt_cfg, 0, sizeof(capi_test_pattern_cfg_t));
   PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
   /* coverity[mixed_enums] */
   if (pattern->pattern) {
       patt_cfg.type = *(millenio_pattern_type_t *)pattern->pattern;
   } else {
       PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, (_PHYMOD_MSG("No valid test pattern is provided")));
   }
   PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_test_pattern_enable(&phy_info, &patt_cfg));
   *enable = patt_cfg.enable;
   pattern->pattern_len = patt_cfg.sq_patt_mode;

   return PHYMOD_E_NONE;
}
#endif /* END PHYMOD_MILLENIO_SUPPORT */
