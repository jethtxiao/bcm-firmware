  /*
  *
  * $Id: millenio_common_adaptor.c,  $
  *
  *
  *
  * $Copyright: (c) 2020 Broadcom.
  * Broadcom Proprietary and Confidential. All rights reserved.$
  *
  */

#include <phymod/phymod.h>
#include <phymod/phymod.h>
#include <phymod/phymod_dispatch.h>
#include "millenio_common_adapter.h"
#include "millenio_common.h"

int _plp_millenio_epdm_to_capi_port_loc(const millenio_phy_access_t* phy, core_ip_t* core_ip, uint32_t chip_id)
{
    PHYMOD_DEBUG_INFO(("port_loc = %d\n", phy->port_loc));
    switch (phy->port_loc) {
    case phymodPortLocDC:
    case phymodPortLocLine:
        if (phy->phy_mode_reverse) {
            if (chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {
                *core_ip = CORE_IP_LW;
            } else {
                *core_ip = CORE_IP_CLIENT;
            }
        } else {
            if (chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {
                *core_ip = CORE_IP_CLIENT;
            } else {
                *core_ip = CORE_IP_LW;
            }
        }
        break;
    case phymodPortLocSys:
        if (phy->phy_mode_reverse) {
            if (chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {
                *core_ip = CORE_IP_CLIENT;
            } else {
                *core_ip = CORE_IP_LW;
            }
        } else {
            if (chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {
                *core_ip = CORE_IP_LW;
            } else {
                *core_ip = CORE_IP_CLIENT;
            }
        }
        break;
    default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid Port Location side\n"));
    }
    PHYMOD_DEBUG_INFO(("core_ip = %d\n", *core_ip));

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_phy_info(const millenio_phy_access_t* phy, capi_phy_info_t* phy_info)
{
    PHYMOD_MEMSET(phy_info, 0, sizeof(capi_phy_info_t));
    phy_info->phy_id = phy->access.addr;
    PHYMOD_DEBUG_INFO(("phy_id = 0x%x\n", phy_info->phy_id));
    phy_info->chip_id = phy->chip_id;
    PHYMOD_DEBUG_INFO(("chip_id = 0x%x\n", phy_info->chip_id));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_port_loc(phy, &phy_info->core_ip, phy->chip_id));
    phy_info->lane_mask = phy->access.lane_mask;
    PHYMOD_DEBUG_INFO(("lane_mask = 0x%x\n", phy_info->lane_mask));
    phy_info->ref_ptr = (void *)&phy->access;

    return PHYMOD_E_NONE;
}

int _plp_millenio_get_max_lanes(const millenio_phy_access_t *phy)
{
    int max_lanes = MILN_MAX_HOST_LANES;

    if (phy->phy_mode_reverse) {
        if ((phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725) && (phy->port_loc == phymodPortLocSys)) {
            max_lanes = MILN_MAX_81724_BH_LANES;
        }
    } else {
        if ((phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725) && (phy->port_loc == phymodPortLocLine)) {
            max_lanes = MILN_MAX_81724_BH_LANES;
        }
    }

    return max_lanes;
}
