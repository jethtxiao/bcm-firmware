/*
 * $Id: phymod_diag_seq.h Exp $
 * 
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$ 
 *         
 */
 
#ifndef __MILLENIO_DIAG_SEQ_H__
#define __MILLENIO_DIAG_SEQ_H__


int _plp_millenio_phy_prbs_config_set(millenio_phy_access_t* phy, uint32_t falgs, const plp_millenio_phymod_prbs_t* prbs);
int _plp_millenio_phy_prbs_config_get(millenio_phy_access_t* phy, uint32_t falgs, plp_millenio_phymod_prbs_t* prbs);
int _plp_millenio_phy_prbs_enable_set(millenio_phy_access_t* phy, uint32_t falgs, uint32_t enable);
int _plp_millenio_phy_prbs_enable_get(millenio_phy_access_t* phy, uint32_t falgs, uint32_t *enable);
int _plp_millenio_phy_prbs_status_get(millenio_phy_access_t* phy, uint32_t falgs, plp_millenio_phymod_prbs_status_t* prbs_status);
int _plp_millenio_phy_eyescan_run(millenio_phy_access_t* phy, uint32_t flags, plp_millenio_phymod_eyescan_mode_t mode, const plp_millenio_phymod_phy_eyescan_options_t* eyescan_options);
int _plp_millenio_core_diagnostics_get(millenio_phy_access_t* phy, plp_millenio_phymod_core_diagnostics_t* diag);
int _plp_millenio_phy_diagnostics_get(millenio_phy_access_t* phy, phymod_phy_pam4_diagnostics_t* diag);
int _plp_millenio_phy_pmd_info_dump(millenio_phy_access_t* phy, char* type);
int _millenio_phy_fec_correctable_counter_get(millenio_phy_access_t* phy, phymod_fec_type_t fec_type, uint32_t* count);
int _millenio_phy_fec_uncorrectable_counter_get(millenio_phy_access_t* phy, phymod_fec_type_t fec_type, uint32_t* count);
int _plp_millenio_phy_prbs_error_inject_set(millenio_phy_access_t* phy, phymod_prbs_error_inject_t prbs_error_inject);
int _plp_millenio_phy_prbs_error_analyzer_proj(millenio_phy_access_t* phy, uint16_t prbs_error_fec_size, uint8_t hist_errcnt_thresh, uint32_t timeout_s);
int _plp_millenio_phy_pattern_enable_set(millenio_phy_access_t* phy, uint32_t enable, const plp_millenio_phymod_pattern_t* pattern);
int _plp_millenio_phy_pattern_enable_get(millenio_phy_access_t* phy, uint32_t *enable, plp_millenio_phymod_pattern_t* pattern);

#endif
