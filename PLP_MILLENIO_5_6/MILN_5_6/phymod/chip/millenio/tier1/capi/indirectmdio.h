/**
 * @file     indirectmdio.h
 * @author   FW Team
 * @date     9/20/2018
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   this file is generated from RDB file
 *
 * @section
 * 
 */

/**
 *        cHAL C Hardware Abstract Layer for the Core Wrapper Scrambler & Descrambler blocks
 *
 * @file chal_cw_scrmdscrm.h
 * @author pjackson
 * @date 12-15-2016
 * @brief This file includes Core Wrapper Scrambler & Descrambler block cHAL function prototype definiton

*/

#ifndef INDIRECT_MDIO_H
#define INDIRECT_MDIO_H

#include "type_defns.h"
#include "access.h"

extern void WriteReg32_mdio(uint32_t addr, uint32_t value);
extern void mdio_wr32_inc_write(uint32_t valueH, uint32_t valueL);
extern void mdio_wr32_block(uint32_t addr);

extern void mdio_wr32_block(uint32_t addr);
extern uint32_t ReadReg32_mdio(uint32_t addr);
extern int plp_millenio_sal_current_mdio_port;

void mdio_wr32_inc_write(uint32_t valueH, uint32_t valueL);

void mdio_unset_broadcast(uint8_t phy_id);
void mdio_set_broadcast(uint8_t phy_id);
int16_t mdio_get_broadcast(uint8_t phy_id);
#endif
