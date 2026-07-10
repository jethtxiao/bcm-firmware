#ifndef MILLENIO_REG_ACCESS_H
#define MILLENIO_REG_ACCESS_H

#include <phymod/phymod.h>
#include <phymod/phymod_diagnostics.h>
#include <phymod/phymod_acc.h>
#include "./capi/capi.h"

#define IND_CTRL_REG        0x1F0004
#define IND_ADDR_L_REG      0x1F0000
#define IND_ADDR_H_REG      0x1F0001
#define IND_DATA_L_REG      0x1F0002
#define IND_DATA_H_REG      0x1F0003 
unsigned int plp_millenio_rd_reg_ex(unsigned int addr, const void *phy_info_ptr, int* err);
unsigned int plp_millenio_wr_reg_ex(unsigned int addr, unsigned int data, const void *phy_info_ptr);
unsigned int plp_millenio_rd16_reg_ex(unsigned int addr, const void *phy_info_ptr);
unsigned int plp_millenio_wr16_reg_ex(unsigned int addr, unsigned int data, const void *phy_info_ptr);
unsigned int plp_millenio_wr_reg_cl45_addr(unsigned int addr, unsigned int dev_type, const void *phy_info_ptr);
unsigned int plp_millenio_wr_reg_cl45_data(unsigned int data, unsigned int dev_type, const void *phy_info_ptr);
#endif
