
#include "millenio_reg_access.h"

#ifdef PHYMOD_MILLENIO_SUPPORT
unsigned int plp_millenio_rd_reg_ex(unsigned int addr, const void *phy_info_ptr, int* err)
{
    unsigned int reg_val_lsb;
    unsigned int reg_val_msb;
    plp_millenio_phymod_access_t *pa;
    plp_millenio_phymod_access_t local_pa;
    capi_phy_info_t *phy_info_p = (capi_phy_info_t *)phy_info_ptr;

    pa = (plp_millenio_phymod_access_t *)phy_info_p->ref_ptr;
    PHYMOD_MEMSET(&local_pa, 0, sizeof(plp_millenio_phymod_access_t));
    PHYMOD_MEMCPY(&local_pa, pa, sizeof(plp_millenio_phymod_access_t));
    local_pa.addr = phy_info_p->phy_id;
    PHYMOD_IF_ERR_RETURN((*err = plp_millenio_phymod_bus_write(&local_pa, IND_CTRL_REG, 0x20)));
    PHYMOD_IF_ERR_RETURN((*err = plp_millenio_phymod_bus_write(&local_pa, IND_ADDR_L_REG, (addr & 0xFFFF))));
    PHYMOD_IF_ERR_RETURN((*err = plp_millenio_phymod_bus_write(&local_pa, IND_ADDR_H_REG, ((addr >> 16) & 0xFFFF))));
    PHYMOD_IF_ERR_RETURN((*err = plp_millenio_phymod_bus_read(&local_pa, IND_DATA_L_REG, &reg_val_lsb)));
    PHYMOD_IF_ERR_RETURN((*err = plp_millenio_phymod_bus_read(&local_pa, IND_DATA_H_REG, &reg_val_msb)));

    reg_val_lsb |= (reg_val_msb << 16);

    return reg_val_lsb;
}

unsigned int plp_millenio_wr_reg_ex(unsigned int addr, unsigned int data, const void *phy_info_ptr)
{
    plp_millenio_phymod_access_t *pa;
    capi_phy_info_t *phy_info_p = (capi_phy_info_t *)phy_info_ptr;
	plp_millenio_phymod_access_t local_pa;

    pa = (plp_millenio_phymod_access_t *)phy_info_p->ref_ptr;
    PHYMOD_MEMSET(&local_pa, 0, sizeof(plp_millenio_phymod_access_t));
    PHYMOD_MEMCPY(&local_pa, pa, sizeof(plp_millenio_phymod_access_t));
    local_pa.addr = phy_info_p->phy_id;
    PHYMOD_IF_ERR_RETURN(plp_millenio_phymod_bus_write(&local_pa, IND_CTRL_REG, 0x20));
    PHYMOD_IF_ERR_RETURN(plp_millenio_phymod_bus_write(&local_pa, IND_ADDR_L_REG, (addr & 0xFFFF)));
    PHYMOD_IF_ERR_RETURN(plp_millenio_phymod_bus_write(&local_pa, IND_ADDR_H_REG, ((addr >> 16) & 0xFFFF)));
    PHYMOD_IF_ERR_RETURN(plp_millenio_phymod_bus_write(&local_pa, IND_DATA_L_REG, (data & 0xFFFF)));
    PHYMOD_IF_ERR_RETURN(plp_millenio_phymod_bus_write(&local_pa, IND_DATA_H_REG, ((data >> 16) & 0xFFFF)));

    return 0;
}

unsigned int plp_millenio_wr_reg_cl45_addr(unsigned int addr, unsigned int dev_type, const void *phy_info_ptr)
{
    plp_millenio_phymod_access_t *pa;
    capi_phy_info_t *phy_info_p = (capi_phy_info_t *)phy_info_ptr;
    plp_millenio_phymod_access_t local_pa;

    pa = (plp_millenio_phymod_access_t *)phy_info_p->ref_ptr;
    PHYMOD_MEMSET(&local_pa, 0, sizeof(plp_millenio_phymod_access_t));
    PHYMOD_MEMCPY(&local_pa, pa, sizeof(plp_millenio_phymod_access_t));
    local_pa.addr = phy_info_p->phy_id;
                                                   /* ((Register  Addr | Id of incr addr| dev_type <<16) */
    PHYMOD_IF_ERR_RETURN(plp_millenio_phymod_bus_write(&local_pa, ((addr & 0xFFFF) | 0x80000000 | ((dev_type & 0x1F) << 16)), 0x0));

    return 0;
}

unsigned int plp_millenio_wr_reg_cl45_data(unsigned int data, unsigned int dev_type, const void *phy_info_ptr)
{
    plp_millenio_phymod_access_t *pa;
    capi_phy_info_t *phy_info_p = (capi_phy_info_t *)phy_info_ptr;
    plp_millenio_phymod_access_t local_pa;

    pa = (plp_millenio_phymod_access_t *)phy_info_p->ref_ptr;
    PHYMOD_MEMSET(&local_pa, 0, sizeof(plp_millenio_phymod_access_t));
    PHYMOD_MEMCPY(&local_pa, pa, sizeof(plp_millenio_phymod_access_t));
    local_pa.addr = phy_info_p->phy_id;
                                                     /* dev_type << 16, ((Register  Addr | Id of incr data))) */
    PHYMOD_IF_ERR_RETURN(plp_millenio_phymod_bus_write(&local_pa, ((dev_type & 0x1F) << 16), ((data & 0xFFFF) | 0x40000000)));

    return 0;
}

unsigned int plp_millenio_rd16_reg_ex(unsigned int addr, const void *phy_info_ptr)
{
    unsigned int reg_val_lsb;
    plp_millenio_phymod_access_t *pa;
	plp_millenio_phymod_access_t local_pa;
    capi_phy_info_t *phy_info_p = (capi_phy_info_t *)phy_info_ptr;

    pa = (plp_millenio_phymod_access_t *)phy_info_p->ref_ptr;
    PHYMOD_MEMSET(&local_pa, 0, sizeof(plp_millenio_phymod_access_t));
    PHYMOD_MEMCPY(&local_pa, pa, sizeof(plp_millenio_phymod_access_t));
    local_pa.addr = phy_info_p->phy_id;
    PHYMOD_IF_ERR_RETURN(plp_millenio_phymod_bus_read(&local_pa, addr, &reg_val_lsb));

    return reg_val_lsb;
}

unsigned int plp_millenio_wr16_reg_ex(unsigned int addr, unsigned int data, const void *phy_info_ptr)
{
    plp_millenio_phymod_access_t *pa;
	plp_millenio_phymod_access_t local_pa;
    capi_phy_info_t *phy_info_p = (capi_phy_info_t *)phy_info_ptr;

    pa = (plp_millenio_phymod_access_t *)phy_info_p->ref_ptr;
    PHYMOD_MEMSET(&local_pa, 0, sizeof(plp_millenio_phymod_access_t));
    PHYMOD_MEMCPY(&local_pa, pa, sizeof(plp_millenio_phymod_access_t));
    local_pa.addr = phy_info_p->phy_id;
    PHYMOD_IF_ERR_RETURN(plp_millenio_phymod_bus_write(&local_pa, addr, (data & 0xFFFF)));

    return 0;
}
#endif /* End PHYMOD_MILLENIO_SUPPORT */
