/*
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 $Id$
 */

/*
 * This sample program is only a reference to demonstrate the usage of
 * bcm_pm_if APIs. This program might not work for all environments.
 *
 * Note: INITIALIZE/MEMSET ALL FUNCTION PARAMETERS TO "0",
 *       TO AVOID FUTURE COMPATIBILITY ISSUES WITH THE DRIVER.
 */

#include "millenio_common.h"
#include "epdm.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* -------------------------------------------------------------------------------------- *
 *                         Millenio reference application                                 *
 * -------------------------------------------------------------------------------------- *
 *  This sample program configures millenio for 100G (2xPAM4 to 4XNRZ) RGB bit mux mode   *
 *  Demonstrate Broadcast FW Download at standalone environments.                         *
 *                                                                                        *
 *   1. Connect to the board.                                                             *
 *   2. Initialize the PHY and download the firmware using broadcast method               *
 *   3. Read FW Version
 *   4. Cleanup and close the connection to the board.                                    *
 * ---------------------------------------------------------------------------------------*/

unsigned int phy_idx[] = {PHY_ID};
char *millenio = "millenio";

int main()
{
    /*++++++++++++++++++++++++++++
      Initializing variables here
      +++++++++++++++++++++++++++++*/
    unsigned int phy_id = 0;
    int rv = 0, p_ctxt=5;
    unsigned int fw_version = 0, fw_crc = 0;
    bcm_plp_access_t  phy_info;
    bcm_plp_millenio_device_aux_modes_t millenio_aux_mode; /* millenio_aux_mode structure defined and memset to 0 for line and system side mode config set/get */
    bcm_plp_millenio_device_aux_modes_t millenio_aux_mode_get;
    memset(&millenio_aux_mode, 0, sizeof(bcm_plp_millenio_device_aux_modes_t));
    memset(&millenio_aux_mode_get, 0, sizeof(bcm_plp_millenio_device_aux_modes_t));
    memset(&phy_info, 0, sizeof(bcm_plp_access_t));
    phy_info.platform_ctxt = &p_ctxt;

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
      Device Open to open the USB Handler
      +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    if(!device_init_open()) {
        printf("Init Success\n");
    } else {
        printf("Init Failed\n");
        device_close();
        return rv;
    }

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
      Initialize chip and download Firmware
      +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

    printf("*************************Firmware download through broadcast ************************\n");
    bcm_plp_firmware_load_type_t firmware_load_type;
    memset(&firmware_load_type, 0, sizeof(bcm_plp_firmware_load_type_t));
    firmware_load_type.firmware_load_method = bcmpmFirmwareLoadMethodInternal;
    /* In force firmware download method, downloads the firmware always */
    firmware_load_type.force_load_method = bcmpmFirmwareLoadForce;

    /* If user wants to select auto firmware download method, it checks firmware version on chip if it is not latest firmware,
     * it downloads otherwise it won't downloads the firmware. User need to select force_load_method as bcmpmFirmwareLoadAuto.
     * if auto download needed, uncomment below code.
     */
    /* firmware_load_type.force_load_method = bcmpmFirmwareLoadAuto; */
    /** Reset the core for all phy ids in mdio bus **/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        if((rv = bcm_plp_init_fw_bcast(millenio, phy_info, mdio_read, mdio_write, &firmware_load_type, bcmpmFirmwareBroadcastCoreReset))!=0)
        {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastFirmwareCoreReset API failed\n");
            device_close();
            return rv;
        } else {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastFirmwareCoreReset API success\n");
        }
    }
    sleep(1); /* After Hard reset sleep */
    /** Enable the broadcast for all phy ids in mdio bus **/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        if((rv = bcm_plp_init_fw_bcast(millenio, phy_info, mdio_read, mdio_write, &firmware_load_type, bcmpmFirmwareBroadcastEnable)) !=0)
        {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastFirmwareEnable API failed\n");
            device_close();
            return rv;
        } else {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastFirmwareEnable API success\n");
        }
    }
    /** Load the FW for only one phy_id, internally it will broadcast firmware of similar type of phys on same mdio bus **/
    phy_id = 0;
    phy_info.phy_addr = phy_idx[phy_id];  /* Load Firmware for any one Phy/Core in BCAST_LIST */
    if((rv = bcm_plp_init_fw_bcast(millenio, phy_info, mdio_read, mdio_write, &firmware_load_type, bcmpmFirmwareBroadcastFirmwareExecute))!=0)
    {
        printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastFirmwareExecute API failed\n");
        device_close();
        return rv;
    } else {
        printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastFirmwareExecute API success\n");
    }

    /** Disable the broadcast for all phy ids on mdio bus  **/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        if((rv = bcm_plp_init_fw_bcast(millenio, phy_info, mdio_read, mdio_write, &firmware_load_type, bcmpmFirmwareBroadcastEnd))!=0)
        {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastFirmwareEnd API failed\n");
            device_close();
            return rv;
        } else {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastFirmwareEnd API success\n");
        }
    }

    /** End the broadcast and FW load verify for all phy ids on mdio bus  **/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        if((rv = bcm_plp_init_fw_bcast(millenio, phy_info, mdio_read, mdio_write, &firmware_load_type, bcmpmFirmwareBroadcastFirmwareVerify))!=0)
        {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastFirmwareVerify API failed\n");
            device_close();
            return rv;
        } else {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastFirmwareVerify API success\n");
        }
    }

    /* FW Version get */
    printf("================= FW Version get ===========================\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        rv  = bcm_plp_firmware_info_get(millenio, phy_info, &fw_version, &fw_crc);
        if (rv != 0) {
            printf("bcm_plp_firmware_info_get failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_firmware_info_get fw_version = 0x%x fw_crc = 0x%x \n",fw_version, fw_crc);
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        rv  = bcm_plp_cleanup(millenio, phy_info);
        if (rv != 0) {
            printf("bcm_plp_cleanup failed with rv:%d\n", rv);
            return rv;
        }
    }

    device_close();
    return rv;
}
