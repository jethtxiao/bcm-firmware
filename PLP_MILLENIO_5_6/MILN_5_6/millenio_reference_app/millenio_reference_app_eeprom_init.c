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
 *  This sample program Demonstrate EEPROM FW download at standalone environments         * 
 *                                                                                        *
 *   1. Connect to the board.                                                             *
 *   2. Scenario-1: Initialize the PHY and download the firmware using EEPROM method      *
 *   3. Scenario-2: After HARD Reset Firmware re-loaded from EEPROM to chip               *
 *   4. Call the bcm cleanup                                                              *
 *   5. Scenario-3: Skip the FW download and check the FW version.                        *
 *      If firmware version is 0x8 (Register default) user is expected to reset the chip  *
 *      either externally or using reset API                                              *
 *   6. Scenario-4: EEPROM is programmed externally,                                      *
 *      call reset to load firmware from EEPROM to chip's SRAM using init fw bcast API    *
 *   7. Cleanup and close the connection to the board.                                    *              
 * ---------------------------------------------------------------------------------------*/

char *millenio = "millenio";
unsigned int phy_idx[] = {PHY_ID};

int main()
{
    /*++++++++++++++++++++++++++++
      Initializing variables here 
      +++++++++++++++++++++++++++++*/
    unsigned int phy_id = 0;
    int rv = 0, p_ctxt=5; 
    unsigned int fw_version = 0, fw_crc = 0, rev_id = 0;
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

    /* Scenario-1: Flash the FW to EEPROM */
    printf("++++++++++++++++++++++++ Flash the FW to EEPROM ++++++++++++++++++++++++++++++++\n");
    bcm_plp_firmware_load_type_t firmware_load_type;
    memset(&firmware_load_type, 0, sizeof(bcm_plp_firmware_load_type_t));
    firmware_load_type.firmware_load_method = bcmpmFirmwareLoadMethodProgEEPROM;
    firmware_load_type.force_load_method = bcmpmFirmwareLoadForce;

    for (phy_id = 0; phy_id <sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        if((rv = bcm_plp_init_fw_bcast(millenio, phy_info, mdio_read, mdio_write, &firmware_load_type, bcmpmFirmwareBroadcastNone))!=0)
        {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastNone API failed rv = %d \n", rv);
            device_close();
            return rv;
        } else {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastNone API success\n");
        }
    }
    /* Get chip id and rev id*/
    printf("================= Get Rev ID ===========================\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        rv  = bcm_plp_rev_id(millenio, phy_info, &rev_id); 
        if (rv != 0) {
            printf("bcm_plp_rev_id failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_rev_id rev_id = 0x%x\n",rev_id);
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
    /* Scenario-2 After HARD Reset Firmware re-loaded from EEPROM to chip */
    printf("================= HARD Reset Set ===========================\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        rv  = bcm_plp_reset_set(millenio, phy_info, 0, 0);
        if (rv != 0) {
            printf("bcm_plp_reset_set failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_reset_set success\n");
    }
    sleep(5); /* After Hard reset sleep is required */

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


    /* Scenario-3: Skip the FW download and check the FW version. If firmware version is 0x8 (Register default) user is expected to reset the chip either externally or using reset API */
    printf("Skip the FW download and check the FW version. If firmware version is 0x8 (Register default) user is expected to reset the chip either externally or using reset API \n");
    firmware_load_type.firmware_load_method = bcmpmFirmwareLoadMethodNone;
    firmware_load_type.force_load_method = bcmpmFirmwareLoadSkip;
    
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        if((rv = bcm_plp_init_fw_bcast(millenio, phy_info, mdio_read, mdio_write, &firmware_load_type, bcmpmFirmwareBroadcastNone))!=0)
        {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastNone API failed rv : %d\n",rv);
            device_close();
            return rv;
        } else {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastNone API success\n");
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

    /* Scenario-4: EEPROM is programmed externally, call reset to load firmware from EEPROM to chip's SRAM using init fw bcast API */
    printf("EEPROM is programmed externally, call reset to load firmware from EEPROM to chip's SRAM using init fw bcast API\n");
    firmware_load_type.firmware_load_method = bcmpmFirmwareLoadMethodProgEEPROM;
    firmware_load_type.force_load_method = bcmpmFirmwareLoadForce;
    /** Reset the core for all phy ids in mdio bus **/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        if((rv = bcm_plp_init_fw_bcast(millenio, phy_info, mdio_read, mdio_write, &firmware_load_type, bcmpmFirmwareBroadcastCoreReset))!=0)
        {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastCoreReset API failed rv : %d\n",rv);
            device_close();
            return rv;
        } else {
            printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastCoreReset API success\n");
        }
    }
    sleep(5);  /* After hard reset delay is required to load firmware from EEPROM */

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
