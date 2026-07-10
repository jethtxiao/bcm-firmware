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
 *  This sample program configures millenio for 40G (4x10G NRZ to 4X10G NRZ) mode.        *
 *  Demonstrate Synce configurations on Line side at standalone environments.             *
 *                                                                                        *
 *   1. Connect to the board.                                                             *
 *   2. Initialize the PHY and download the firmware using broadcast method               *
 *   3. Configure Tx/Rx polarity                                                          *
 *   4. Configure operating mode parameters for 40G 4xNRZ to 4XNRZ) mode                  *
 *   3. Get Default Synce configuration for PIN-0, PIN-1 and PIN-2                        *
 *   4. Enable Synce config on PIN-0, PIN-1 and PIN-2                                     *
 *   5. Get the Synce config on PIN-0, PIN-1 and PIN-2                                    *
 *   6. Enable the Force Squelching after synce enable on PIN-0, PIN-1 and PIN-2          *
 *   7. Get Force Squelch Synce config PIN-0, PIN-1 and PIN-2                             *
 *   8. Set Disable the Synce config on PIN-0, PIN-1 and PIN-2                            *
 *   9. Get Disable the Synce config on PIN-0, PIN-1 and PIN-2                            *
 *   10. Cleanup and close the connection to the board.                                   *
 * ---------------------------------------------------------------------------------------*/

/* Line side index = 0 System side index = 1 */
unsigned int modulation[]={bcmplpModulationNRZ, bcmplpModulationNRZ};
unsigned int fec_mode[]={bcmplpNoFEC, bcmplpNoFEC};
unsigned int lane_data_rate[]={bcmpLplaneDataRate_10P3125G, bcmpLplaneDataRate_10P3125G};
unsigned int port_speed = 40000;
unsigned int sys_lane_map[]={0xF, 0xF0};
unsigned int line_lane_map[]={0xF, 0xF00};
unsigned int phy_idx[] = {PHY_ID};
char *millenio = "millenio";

int main()
{
    /*++++++++++++++++++++++++++++
      Initializing variables here
      +++++++++++++++++++++++++++++*/
    unsigned int phy_id = 0;
    int rv = 0, p_ctxt=5;
    bcm_plp_access_t  phy_info;
    unsigned int index = 0;
    int speed = 0, if_type = 0, ref_clk = 0, if_mode = 0;
    unsigned int tx_pol = 0, rx_pol = 0;
    bcm_plp_millenio_device_aux_modes_t millenio_aux_mode; /* millenio_aux_mode structure defined and memset to 0 for line and system side mode config set/get */
    bcm_plp_millenio_device_aux_modes_t millenio_aux_mode_get;
    bcm_plp_synce_cfg_t synce_cfg;
    memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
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
    firmware_load_type.force_load_method = bcmpmFirmwareLoadForce;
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

    /* Set polarity */
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.if_side = BCM_LINE_SIDE;
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        rv = bcm_plp_polarity_get(millenio, phy_info, &tx_pol, &rx_pol);
        if(!rv){
            printf("Line side bcm_plp_polarity_get tx_pol=0x%x rx_pol=0x%x\n",tx_pol, rx_pol);
        }
        tx_pol = 0x8F0F;
        rx_pol  = 0x44FF;
        rv = bcm_plp_polarity_set(millenio, phy_info, tx_pol, rx_pol);
        if(rv){
            printf("bcm_plp_polarity_set Line failed=%d\n",rv);
        }else{
            printf("Polarity set line side passed\n");
        }
        rv = bcm_plp_polarity_get(millenio, phy_info, &tx_pol,&rx_pol);
        if(!rv){
            printf("Line side bcm_plp_polarity_get tx_pol=0x%x rx_pol=0x%x\n",tx_pol,rx_pol);
        }

        phy_info.if_side = BCM_SYSTEM_SIDE;
        phy_info.lane_map = 0xFF;
        rv = bcm_plp_polarity_get(millenio, phy_info, &tx_pol, &rx_pol);
        if(!rv){
            printf("System side bcm_plp_polarity_get tx_pol=0x%x rx_pol=0x%x\n",tx_pol, rx_pol);
        }
        tx_pol = 0xFC;
        rx_pol  = 0;
        rv = bcm_plp_polarity_set(millenio, phy_info, tx_pol, rx_pol);
        if(rv){
            printf("bcm_plp_polarity_set System failed=%d\n",rv);
        }else{
            printf("Polarity set System side passed\n");
        }
        rv = bcm_plp_polarity_get(millenio, phy_info, &tx_pol,&rx_pol);
        if(!rv){
            printf("System side bcm_plp_polarity_get tx_pol=0x%x rx_pol=0x%x\n",tx_pol,rx_pol);
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("================= MODE config set ===========================\n");
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            /* Sys side mode configuration */
            phy_info.if_side = BCM_SYSTEM_SIDE;
            phy_info.lane_map = sys_lane_map[index]; /* port_map*/
            if_type = bcm_pm_InterfaceKR; /* Backplane interface */
            ref_clk = bcm_pm_RefClk156Mhz; /* Reference clock = 156.25MHz */
            millenio_aux_mode.lane_data_rate = lane_data_rate[BCM_SYSTEM_SIDE];
            millenio_aux_mode.modulation_mode = modulation[BCM_SYSTEM_SIDE];
            millenio_aux_mode.fec_mode_sel = fec_mode[BCM_SYSTEM_SIDE];
            speed = port_speed;  /* Port speed */
            rv = bcm_plp_mode_config_set(millenio, phy_info, speed, if_type, ref_clk, if_mode, (void*)&millenio_aux_mode);
            if (rv != 0) {
                printf("bcm_plp_mode_config_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("plp_millenio_Mode config set phy_id = %d,port_map 0x%x Interface = %d, speed = %d if_mode:%d ref_clk:%d\n",
                    phy_info.phy_addr, phy_info.lane_map, if_type, speed, if_mode, ref_clk);

            /* Line side mode configuration */
            phy_info.if_side = BCM_LINE_SIDE;
            phy_info.lane_map = line_lane_map[index];
            millenio_aux_mode.lane_data_rate = lane_data_rate[BCM_LINE_SIDE];
            if_type = bcm_pm_InterfaceKR; /* Line side Backplane interface */
            millenio_aux_mode.modulation_mode = modulation[BCM_LINE_SIDE];
            millenio_aux_mode.fec_mode_sel = fec_mode[BCM_LINE_SIDE];
            speed = port_speed;  /* Port speed */
            rv = bcm_plp_mode_config_set(millenio, phy_info, speed, if_type, ref_clk, if_mode, (void*)&millenio_aux_mode);
            if (rv != 0) {
                printf("bcm_plp_mode_config_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("plp_millenio_Mode config set phy_id = %d,port_map 0x%x Interface = %d, speed = %d if_mode:%d ref_clk:%d\n",
                    phy_info.phy_addr, phy_info.lane_map , if_type, speed, if_mode, ref_clk);
        }
    }

    printf("================= MODE config get ===========================\n");

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.if_side = BCM_SYSTEM_SIDE;
            phy_info.lane_map = sys_lane_map[index]/* port_map*/;
            rv = bcm_plp_mode_config_get(millenio, phy_info, &speed, &if_type, &ref_clk, &if_mode, (void*)&millenio_aux_mode_get);
            if (rv != 0) {
                printf("bcm_plp_mode_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("plp_millenio_Mode config get phy_id = %d,port_map 0x%x Interface = %d, speed = %d if_mode:%d ref_clk:%d\n",
                    phy_info.phy_addr, phy_info.lane_map, if_type, speed, if_mode, ref_clk);
            printf("plp_millenio_Mode config get lane_data_rate = %d modulation_mode = %d fec_mode_sel = %d\n",
                    millenio_aux_mode_get.lane_data_rate,millenio_aux_mode_get.modulation_mode,millenio_aux_mode_get.fec_mode_sel);

            /* Line side mode configuration */
            phy_info.if_side = BCM_LINE_SIDE;
            phy_info.lane_map = line_lane_map[index];
            rv = bcm_plp_mode_config_get(millenio, phy_info, &speed, &if_type, &ref_clk, &if_mode, (void*)&millenio_aux_mode_get);
            if (rv != 0) {
                printf("bcm_plp_mode_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("plp_millenio_Mode config get phy_id = %d,port_map 0x%x Interface = %d, speed = %d if_mode:%d ref_clk:%d\n",
                    phy_info.phy_addr, phy_info.lane_map, if_type, speed, if_mode, ref_clk);
            printf("plp_millenio_Mode config get lane_data_rate = %d modulation_mode = %d fec_mode_sel = %d\n",
                    millenio_aux_mode_get.lane_data_rate,millenio_aux_mode_get.modulation_mode,millenio_aux_mode_get.fec_mode_sel);
        }
    }

    phy_info.if_side = BCM_LINE_SIDE;
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("-----------------------------Get Default config PIN-0-----------------------------------------------\n");
        {
            phy_info.lane_map = 0xFFFF;
            memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
            synce_cfg.rclk_out_pin_sel = bcmplpRclkPin0;
            rv = bcm_plp_synce_config_get(millenio, phy_info, &synce_cfg);
            if (rv != 0) {
                printf("bcm_plp_synce_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("APP:synce_cfg.clkGenSquelchCfg = %d\n", synce_cfg.clkGenSquelchCfg);
            printf("APP:synce_cfg.recoveredClkLane = %d\n", synce_cfg.recoveredClkLane);
            printf("APP:synce_cfg.divider = %d\n", synce_cfg.divider);
            printf("APP:synce_cfg.rclk_out_pin_sel = %d\n", synce_cfg.rclk_out_pin_sel);
            printf("APP:synce_cfg.rclk_if_side = %d\n", synce_cfg.rclk_if_side);
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("-----------------------------Get Default config PIN-1-----------------------------------------------\n");
        {
            phy_info.lane_map = 0xFFFF;
            memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
            synce_cfg.rclk_out_pin_sel = bcmplpRclkPin1;
            rv = bcm_plp_synce_config_get(millenio, phy_info, &synce_cfg);
            if (rv != 0) {
                printf("bcm_plp_synce_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("APP:synce_cfg.clkGenSquelchCfg = %d\n", synce_cfg.clkGenSquelchCfg);
            printf("APP:synce_cfg.recoveredClkLane = %d\n", synce_cfg.recoveredClkLane);
            printf("APP:synce_cfg.divider = %d\n", synce_cfg.divider);
            printf("APP:synce_cfg.rclk_out_pin_sel = %d\n", synce_cfg.rclk_out_pin_sel);
            printf("APP:synce_cfg.rclk_if_side = %d\n", synce_cfg.rclk_if_side);
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("-----------------------------Get Default config PIN-2-----------------------------------------------\n");
        {
            phy_info.lane_map = 0xFFFF;
            memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
            synce_cfg.rclk_out_pin_sel = bcmplpRclkPin2;
            rv = bcm_plp_synce_config_get(millenio, phy_info, &synce_cfg);
            if (rv != 0) {
                printf("bcm_plp_synce_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("APP:synce_cfg.clkGenSquelchCfg = %d\n", synce_cfg.clkGenSquelchCfg);
            printf("APP:synce_cfg.recoveredClkLane = %d\n", synce_cfg.recoveredClkLane);
            printf("APP:synce_cfg.divider = %d\n", synce_cfg.divider);
            printf("APP:synce_cfg.rclk_out_pin_sel = %d\n", synce_cfg.rclk_out_pin_sel);
            printf("APP:synce_cfg.rclk_if_side = %d\n", synce_cfg.rclk_if_side);
        }
    }

    printf("-------------------Enable Rclk config PIN-0 --------------------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.clkGenSquelchCfg = bcmplpClkGenEnSquelchNone;
        synce_cfg.recoveredClkLane = bcmplpRecoveredClkLane0;
        synce_cfg.divider = bcmplpDivider2048;
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin0;
        synce_cfg.rclk_if_side = 0;
        rv = bcm_plp_synce_config_set(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
    }

    printf("-------------------Enable Rclk config PIN-1 --------------------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.clkGenSquelchCfg = bcmplpClkGenEnSquelchNone;
        synce_cfg.recoveredClkLane = bcmplpRecoveredClkLane1;
        synce_cfg.divider = bcmplpDivider2048;
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin1;
        synce_cfg.rclk_if_side = 0;
        rv = bcm_plp_synce_config_set(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
    }

    printf("-------------------Enable Rclk config PIN-2 --------------------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.clkGenSquelchCfg = bcmplpClkGenEnSquelchNone;
        synce_cfg.recoveredClkLane = bcmplpRecoveredClkLane2;
        synce_cfg.divider = bcmplpDivider2048;
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin2;
        synce_cfg.rclk_if_side = 0;
        rv = bcm_plp_synce_config_set(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
    }

    printf("---------------------Get Enable Rclk config PIN-0 -------------------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin0;
        rv = bcm_plp_synce_config_get(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
        printf("APP:synce_cfg.clkGenSquelchCfg = %d\n", synce_cfg.clkGenSquelchCfg);
        printf("APP:synce_cfg.recoveredClkLane = %d\n", synce_cfg.recoveredClkLane);
        printf("APP:synce_cfg.divider = %d\n", synce_cfg.divider);
        printf("APP:synce_cfg.rclk_out_pin_sel = %d\n", synce_cfg.rclk_out_pin_sel);
        printf("APP:synce_cfg.rclk_if_side = %d\n", synce_cfg.rclk_if_side);
    }

    printf("---------------------Get Enable Rclk config PIN-1 -------------------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin1;
        rv = bcm_plp_synce_config_get(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
        printf("APP:synce_cfg.clkGenSquelchCfg = %d\n", synce_cfg.clkGenSquelchCfg);
        printf("APP:synce_cfg.recoveredClkLane = %d\n", synce_cfg.recoveredClkLane);
        printf("APP:synce_cfg.divider = %d\n", synce_cfg.divider);
        printf("APP:synce_cfg.rclk_out_pin_sel = %d\n", synce_cfg.rclk_out_pin_sel);
        printf("APP:synce_cfg.rclk_if_side = %d\n", synce_cfg.rclk_if_side);
    }


    printf("---------------------Get Enable Rclk config PIN-2 -------------------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin2;
        rv = bcm_plp_synce_config_get(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
        printf("APP:synce_cfg.clkGenSquelchCfg = %d\n", synce_cfg.clkGenSquelchCfg);
        printf("APP:synce_cfg.recoveredClkLane = %d\n", synce_cfg.recoveredClkLane);
        printf("APP:synce_cfg.divider = %d\n", synce_cfg.divider);
        printf("APP:synce_cfg.rclk_out_pin_sel = %d\n", synce_cfg.rclk_out_pin_sel);
        printf("APP:synce_cfg.rclk_if_side = %d\n", synce_cfg.rclk_if_side);
    }

    printf("-------------------------Force Squelch after Enable PIN-0 -------------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.clkGenSquelchCfg = bcmplpClkGenEnSquelchForce;
        synce_cfg.recoveredClkLane = bcmplpRecoveredClkLane0;
        synce_cfg.divider = bcmplpDivider2048;
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin0;
        synce_cfg.rclk_if_side = 0;
        rv = bcm_plp_synce_config_set(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
    }

    printf("-------------------------Force Squelch after Enable PIN-1 -------------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.clkGenSquelchCfg = bcmplpClkGenEnSquelchForce;
        synce_cfg.recoveredClkLane = bcmplpRecoveredClkLane1;
        synce_cfg.divider = bcmplpDivider2048;
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin1;
        synce_cfg.rclk_if_side = 0;
        rv = bcm_plp_synce_config_set(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
    }

    printf("-------------------------Force Squelch after Enable PIN-2 -------------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.clkGenSquelchCfg = bcmplpClkGenEnSquelchForce;
        synce_cfg.recoveredClkLane = bcmplpRecoveredClkLane2;
        synce_cfg.divider = bcmplpDivider2048;
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin2;
        synce_cfg.rclk_if_side = 0;
        rv = bcm_plp_synce_config_set(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
    }

    printf("----------------------Get Force Squelch after Enable PIN-0 --------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin0;
        rv = bcm_plp_synce_config_get(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
        printf("APP:synce_cfg.clkGenSquelchCfg = %d\n", synce_cfg.clkGenSquelchCfg);
        printf("APP:synce_cfg.recoveredClkLane = %d\n", synce_cfg.recoveredClkLane);
        printf("APP:synce_cfg.divider = %d\n", synce_cfg.divider);
        printf("APP:synce_cfg.rclk_out_pin_sel = %d\n", synce_cfg.rclk_out_pin_sel);
        printf("APP:synce_cfg.rclk_if_side = %d\n", synce_cfg.rclk_if_side);
    }

    printf("----------------------Get Force Squelch after Enable PIN-1 --------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin1;
        rv = bcm_plp_synce_config_get(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
        printf("APP:synce_cfg.clkGenSquelchCfg = %d\n", synce_cfg.clkGenSquelchCfg);
        printf("APP:synce_cfg.recoveredClkLane = %d\n", synce_cfg.recoveredClkLane);
        printf("APP:synce_cfg.divider = %d\n", synce_cfg.divider);
        printf("APP:synce_cfg.rclk_out_pin_sel = %d\n", synce_cfg.rclk_out_pin_sel);
        printf("APP:synce_cfg.rclk_if_side = %d\n", synce_cfg.rclk_if_side);
    }

    printf("----------------------Get Force Squelch after Enable PIN-2 --------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin2;
        rv = bcm_plp_synce_config_get(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
        printf("APP:synce_cfg.clkGenSquelchCfg = %d\n", synce_cfg.clkGenSquelchCfg);
        printf("APP:synce_cfg.recoveredClkLane = %d\n", synce_cfg.recoveredClkLane);
        printf("APP:synce_cfg.divider = %d\n", synce_cfg.divider);
        printf("APP:synce_cfg.rclk_out_pin_sel = %d\n", synce_cfg.rclk_out_pin_sel);
        printf("APP:synce_cfg.rclk_if_side = %d\n", synce_cfg.rclk_if_side);
    }


    printf("----------------------Disable Rclk and Squelch PIN -0 -----------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.clkGenSquelchCfg = bcmplpClkGenSquelchDisable;
        synce_cfg.recoveredClkLane = bcmplpRecoveredClkLane0;
        synce_cfg.divider = bcmplpDivider2048;
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin0;
        synce_cfg.rclk_if_side = 0;
        rv = bcm_plp_synce_config_set(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
    }

    printf("----------------------Disable Rclk and Squelch PIN -1 -----------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.clkGenSquelchCfg = bcmplpClkGenSquelchDisable; 
        synce_cfg.recoveredClkLane = bcmplpRecoveredClkLane1;
        synce_cfg.divider = bcmplpDivider2048;
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin1;
        synce_cfg.rclk_if_side = 0;
        rv = bcm_plp_synce_config_set(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
    }

    printf("----------------------Disable Rclk and Squelch PIN -2 -----------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.clkGenSquelchCfg = bcmplpClkGenSquelchDisable;
        synce_cfg.recoveredClkLane = bcmplpRecoveredClkLane2;
        synce_cfg.divider = bcmplpDivider2048;
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin2;
        synce_cfg.rclk_if_side = 0;
        rv = bcm_plp_synce_config_set(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
    }


    printf("----------------------Get Disable Rclk and Squelch PIN-0 -----------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin0;
        rv = bcm_plp_synce_config_get(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
        printf("APP:synce_cfg.clkGenSquelchCfg = %d\n", synce_cfg.clkGenSquelchCfg);
        printf("APP:synce_cfg.recoveredClkLane = %d\n", synce_cfg.recoveredClkLane);
        printf("APP:synce_cfg.divider = %d\n", synce_cfg.divider);
        printf("APP:synce_cfg.rclk_out_pin_sel = %d\n", synce_cfg.rclk_out_pin_sel);
        printf("APP:synce_cfg.rclk_if_side = %d\n", synce_cfg.rclk_if_side);
    }

    printf("----------------------Get Disable Rclk and Squelch PIN-1 -----------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin1;
        rv = bcm_plp_synce_config_get(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
        printf("APP:synce_cfg.clkGenSquelchCfg = %d\n", synce_cfg.clkGenSquelchCfg);
        printf("APP:synce_cfg.recoveredClkLane = %d\n", synce_cfg.recoveredClkLane);
        printf("APP:synce_cfg.divider = %d\n", synce_cfg.divider);
        printf("APP:synce_cfg.rclk_out_pin_sel = %d\n", synce_cfg.rclk_out_pin_sel);
        printf("APP:synce_cfg.rclk_if_side = %d\n", synce_cfg.rclk_if_side);
    }

    printf("----------------------Get Disable Rclk and Squelch PIN-2 -----------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.lane_map = 0xFFFF;
        phy_info.phy_addr = phy_idx[phy_id];
        memset(&synce_cfg, 0, sizeof(bcm_plp_synce_cfg_t));
        synce_cfg.rclk_out_pin_sel = bcmplpRclkPin2;
        rv = bcm_plp_synce_config_get(millenio, phy_info, &synce_cfg);
        if (rv != 0) {
            printf("bcm_plp_synce_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
            return rv;
        }
        printf("APP:synce_cfg.clkGenSquelchCfg = %d\n", synce_cfg.clkGenSquelchCfg);
        printf("APP:synce_cfg.recoveredClkLane = %d\n", synce_cfg.recoveredClkLane);
        printf("APP:synce_cfg.divider = %d\n", synce_cfg.divider);
        printf("APP:synce_cfg.rclk_out_pin_sel = %d\n", synce_cfg.rclk_out_pin_sel);
        printf("APP:synce_cfg.rclk_if_side = %d\n", synce_cfg.rclk_if_side);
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
