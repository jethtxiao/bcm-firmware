 /*
  *
  * $Id: millenio_common_adaptor.h,  $
  *
  *
  *
  * $Copyright: (c) 2020 Broadcom.
  * Broadcom Proprietary and Confidential. All rights reserved.$
  *
  */

#ifndef __MILLENIO_COMMON_ADAPTER_H__
#define __MILLENIO_COMMON_ADAPTER_H__
# include "millenio_common.h"

#define MILN_MAX_HOST_LANES        8   /* Max lanes supported */
#define MILN_MAX_81724_BH_LANES    16  /*Max BH lanes supported in 81724 */

int _plp_millenio_epdm_to_capi_port_loc(const millenio_phy_access_t* phy, core_ip_t* core_ip, uint32_t chip_id);
int _plp_millenio_epdm_to_capi_phy_info(const millenio_phy_access_t* phy, capi_phy_info_t* phy_info);
int _plp_millenio_get_max_lanes(const millenio_phy_access_t *phy);
#endif
