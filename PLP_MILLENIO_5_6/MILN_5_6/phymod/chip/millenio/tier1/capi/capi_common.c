/**
 *
 * @file    capi_common.c
 * @author  Firmware Team
 * @date    03/24/2017
 * @version 0.1
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief    brief description of the block source file, sequences/flow/etc.
 *
 * @section  description
 *
 */

#include "type_defns.h"
#include "common_def.h"
#include "capi.h"

/**
 * @brief    capi_print(const char * format, ...)
 * @details  To fake the printf
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  format
 * @param[in]  ....
 *
 * @return     returns the performance result of the called methode/function
 */
int plp_millenio_capi_printf(const char * format, ...)
{
    return 0;
}

bool plp_millenio_has_valid_chip_id(phy_info_t* phy_info_ptr)
{
    if ((0x81358 == phy_info_ptr->chip_id) ||
        (0x81359 == phy_info_ptr->chip_id) ||
        (0x81356 == phy_info_ptr->chip_id) ||
        (0x81724 == phy_info_ptr->chip_id) ||
        (0x81725 == phy_info_ptr->chip_id) ||
        (0x59181 == phy_info_ptr->chip_id) ||
        (0x81182 == phy_info_ptr->chip_id) ||
        (0x81181 == phy_info_ptr->chip_id))
    {
        return true;
    }

    return false;
}

uint32_t plp_millenio_chip_id_to_package_id(uint32_t chip_id)
{
    uint32_t pkg_id = 0;

    switch(chip_id)
    {
        case 0x59181:
        case 0x81181:
            pkg_id = 0x81181;
            break;

        case 0x81182:
            pkg_id = 0x81182;
            break;

        case 0x81724:
        case 0x81725:
            pkg_id = 0x81724;
            break;

        case 0x81356:
            pkg_id = 0x81356;
            break;

        case 0x81358:
        case 0x81359:
            pkg_id = 0x81358;
            break;

        default:
            /* no package id listed. Return 0 as pkg_id */
            break;
    }

    return pkg_id;
}

uint8_t plp_millenio_util_get_max_lanes(phy_info_t* phy_info_ptr)
{
    uint8_t          max_lanes = MAX_HOST_LINE_LANES;
    uint32_t         chip_id_lsb = 0;

    if (CORE_IP_CLIENT == phy_info_ptr->core_ip)
    {
        /* If the phy_info_ptr->chip_id is not set with one of the
         * valid chip id, then read chip ID LSB to determine
         * the max lanes.
         */
        if ((0x81358 == phy_info_ptr->chip_id) ||
            (0x81359 == phy_info_ptr->chip_id) ||
            (0x81356 == phy_info_ptr->chip_id) ||
            (0x59181 == phy_info_ptr->chip_id) ||
            (0x81181 == phy_info_ptr->chip_id) ||
            (0x81182 == phy_info_ptr->chip_id))
        { 
            /* do nothing */
            ;
        }
        else
        {
            if ( (0x81724 != phy_info_ptr->chip_id) && (0x81725 != phy_info_ptr->chip_id))
                plp_millenio_capi_get_chip_id_LSB(phy_info_ptr, &chip_id_lsb);

            if ((phy_info_ptr->chip_id == 0x81724) || (chip_id_lsb == 0x1724) || 
                (phy_info_ptr->chip_id == 0x81725) || (chip_id_lsb == 0x1725))
            {
                max_lanes = MAX_81724_BH_LANES;
            }
        }
    }
    return max_lanes;
}


uint8_t plp_millenio_capi_util_get_prtad(phy_info_t* phy_info_ptr, core_ip_t core_ip, uint8_t lane_index)
{
    uint8_t          blk_no    = GET_BLOCK_NBR(lane_index);  /* get port address */
    uint8_t          port_addr = 0;
    uint32_t         chip_id_lsb = 0;

    switch (core_ip)
    {
        case CORE_IP_LW:    /* for LW - max 2 blocks */
            if ((0x81358 == phy_info_ptr->chip_id) ||
                (0x81359 == phy_info_ptr->chip_id) ||
                (0x81356 == phy_info_ptr->chip_id) ||
                (0x59181 == phy_info_ptr->chip_id) ||
                (0x81181 == phy_info_ptr->chip_id) ||
                (0x81182 == phy_info_ptr->chip_id))
            { 
                /* do nothing */
                ;
            }
            else
            {
                /* If chip_id is not set in phy_info_ptr, then read chip_id LSB */
                if ((0x81724 != phy_info_ptr->chip_id) && (0x81725 != phy_info_ptr->chip_id))
                    plp_millenio_capi_get_chip_id_LSB(phy_info_ptr, &chip_id_lsb);
            }

            /* for package 81724,
             * use PRTAD 0 for lane 0..3
             * use PRTAD 2 for lane 4..7
             * multiply blk_no by 2 and add it to phy_id */
            if (((phy_info_ptr->chip_id == 0x81724) || (chip_id_lsb == 0x1724)) || ((phy_info_ptr->chip_id == 0x81725) || (chip_id_lsb == 0x1725)))
            {
                port_addr  = (blk_no * 2);
            }
            else {
                /* for all other packages,
                 * use PRTAD 0 for lane 0..3
                 * use PRTAD 1 for lane 4..7
                 * blk_no same as blk_no */
                port_addr = blk_no;
            }
            break;

        case CORE_IP_CLIENT:    /* for BH - max 4 blocks */
            /* BH core registers. Add PRTAD to phy_id for the access
             * lane  0..3  use PRTAD 0
             * lane  4..7  use PRTAD 1
             * lane  8..11 use PRTAD 2
             * lane 12..15 use PRTAD 3
             * In this case, blk_no same as PRTAD
             */
            port_addr = blk_no;
            break;

        case CORE_IP_DW:
            /* PLANNED */
            break;

        default:
            break;
    }

    return (port_addr);
}

return_result_t plp_millenio_get_status_by_command(uint8_t phy_id, uint8_t lane_id, uint16_t command, uint16_t* status)
{
    *status = 0;
    return (RR_SUCCESS);
}

