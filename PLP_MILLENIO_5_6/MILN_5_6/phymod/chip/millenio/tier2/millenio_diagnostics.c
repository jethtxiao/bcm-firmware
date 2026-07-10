/*
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 */


#include <phymod/phymod.h>
#include <phymod/phymod_diagnostics.h>
#include <phymod/phymod_diagnostics_dispatch.h>
#ifdef PHYMOD_MILLENIO_SUPPORT
#include <millenio_common.h>
#include <millenio_diag_seq.h>
#include <millenio_cfg_seq.h>


int plp_millenio_phy_prbs_config_set(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t flags , const plp_millenio_phymod_prbs_t* prbs)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_prbs_config_set(&phy, flags, prbs));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_prbs_config_get(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t flags , plp_millenio_phymod_prbs_t* prbs)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_prbs_config_get(&phy, flags, prbs));
            break;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_prbs_enable_set(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t flags , uint32_t enable)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_prbs_enable_set(&phy, flags, enable));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_prbs_enable_get(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t flags , uint32_t* enable)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    *enable = 1;

    for (i = 0; i < no_of_dies; i++) {
        uint32_t _enable = 0;
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_prbs_enable_get(&phy, flags, &_enable));
            *enable &= _enable;
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_prbs_status_get(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t flags, plp_millenio_phymod_prbs_status_t* prbs_status)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));
    prbs_status->prbs_lock = 1;
    prbs_status->prbs_lock_loss = 0;
    prbs_status->error_count = 0;

    for (i = 0; i < no_of_dies; i++) {

        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_prbs_status_get(&phy, flags, prbs_status));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_core_diagnostics_get(const plp_millenio_phymod_core_access_t* core, plp_millenio_phymod_core_diagnostics_t* diag)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(core, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, core, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_core_diagnostics_get(&phy, diag));
            break;
        }
    }


    return PHYMOD_E_NONE;
}

int plp_millenio_phy_pam4_diagnostics_get(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_phy_pam4_diagnostics_t* diag)
{

    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_diagnostics_get(&phy, diag));
            break;
        }
    }

    return PHYMOD_E_NONE;

}

int plp_millenio_phy_pmd_info_dump(const plp_millenio_phymod_phy_access_t* phymod_phy, char* type)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_pmd_info_dump(&phy, type));
        }
    }

    return PHYMOD_E_NONE;
}
int plp_millenio_phy_eyescan_run(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t flags, plp_millenio_phymod_eyescan_mode_t mode, const plp_millenio_phymod_phy_eyescan_options_t* eyescan_options)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_eyescan_run(&phy, flags, mode, eyescan_options));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_prbs_error_inject_set(const plp_millenio_phymod_phy_access_t* phymod_phy, phymod_prbs_error_inject_t prbs_error_inject)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_prbs_error_inject_set(&phy, prbs_error_inject));
        }
    }

    return PHYMOD_E_NONE;
}
int plp_millenio_phy_prbs_error_analyzer_proj(const plp_millenio_phymod_phy_access_t* phymod_phy, uint16_t prbs_error_fec_size, uint8_t hist_errcnt_thresh, uint32_t timeout_s)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_prbs_error_analyzer_proj(&phy, prbs_error_fec_size, hist_errcnt_thresh, timeout_s));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_pattern_enable_set(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t enable, const plp_millenio_phymod_pattern_t* pattern)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_pattern_enable_set(&phy, enable, pattern));
        }
    }

    return PHYMOD_E_NONE;
}

int plp_millenio_phy_pattern_enable_get(const plp_millenio_phymod_phy_access_t* phymod_phy, uint32_t *enable, plp_millenio_phymod_pattern_t* pattern)
{
    uint8_t no_of_dies = 0, i = 0;
    uint32_t chip_id = 0;
    millenio_phy_access_t phy;

    PHYMOD_MEMSET(&phy, 0, sizeof(millenio_phy_access_t));
    MILLENIO_PHY_ACCESS(phymod_phy, phy);
    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_phy_id(&phy, &chip_id, &no_of_dies));

    for (i = 0; i < no_of_dies; i++) {
        /* Die addr and Lane map based on die number */
        MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i);
        if (phy.access.lane_mask) {
            PHYMOD_IF_ERR_RETURN(_plp_millenio_phy_pattern_enable_get(&phy, enable, pattern));
        }
    }

    return PHYMOD_E_NONE;
}

#endif /* PHYMOD_MILLENIO_SUPPORT */
