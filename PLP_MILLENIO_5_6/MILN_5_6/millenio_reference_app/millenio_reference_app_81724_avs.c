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
 *  Demonstrate AVS configurations at standalone environments.                            *
 *                                                                                        *
 *   1. Connect to the board.                                                             *
 *   2. Initialize the PHY and download the firmware using broadcast method               *
 *   3. Configure the AVS and enable                                                      *
 *   4. Configure TX/RX Polarity                                                          *
 *   5. Configure operating mode parameters for 100G (2xPAM4 to 4XNRZ) mode               *
 *   6. Enable the PRBS Gen on system side and PRBS Monitor on both sides                 *
 *   7. Check link status                                                                 *
 *   8. Check the PRBS status  and clear the PRBS                                         *
 *   9. Disable the AVS                                                                   *
 *   10. Check link status                                                                *
 *   11. Reconfigure the operating mode parameters for 100G (2xPAM4 to 4XNRZ) mode        *
 *   11. Cleanup and close the connection to the board.                                   *
 * ---------------------------------------------------------------------------------------*
 * Note : This sample application is only for 81724 parts.                                *
 * ---------------------------------------------------------------------------------------*/

/* Line side index = 0 System side index = 1 */
unsigned int modulation[]={bcmplpModulationNRZ, bcmplpModulationPAM4};
unsigned int fec_mode[]={bcmplpNoFEC, bcmplpNoFEC};
unsigned int lane_data_rate[]={bcmplpLaneDataRate_25P78125G, bcmplpLaneDataRate_51P5625G};
unsigned int port_speed = 100000;
unsigned int sys_lane_map[]={0x3, 0xC, 0x30, 0xC0};
unsigned int line_lane_map[]={0xF, 0xF0, 0xF00, 0xF000};
unsigned int phy_idx[] = {PHY_ID};
char *millenio = "millenio";

int main()
{
    /*++++++++++++++++++++++++++++
      Initializing variables here 
      +++++++++++++++++++++++++++++*/
    unsigned int phy_id = 0;
    int rv = 0, p_ctxt=5; 
    int speed = 0, if_type = 0, ref_clk = 0, if_mode = 0, poly = bcm_pm_PrbsPoly31;
    unsigned int rx = 1, tx=2, inv = 0, ena_dis = 1, lb = 0,time_val = 1;
    unsigned int sleeptime = 5,  margin = 16, avs_status_enable = 0, avs_status_avs_status = 0;
    unsigned int index = 0, link_sts = 0;
    unsigned int fw_version = 0, fw_crc = 0, rev_id = 0;
    unsigned int tx_pol = 0, rx_pol = 0;
    bcm_plp_access_t  phy_info;
    bcm_plp_avs_pkg_share_t package;
    bcm_plp_core_diagnostics_t core_diag;
    bcm_plp_avs_config_t avs_config;
    bcm_plp_avs_config_t avs_config_r;
    bcm_plp_avs_config_status_t avs_status;
    bcm_plp_millenio_device_aux_modes_t millenio_aux_mode; /* millenio_aux_mode structure defined and memset to 0 for line and system side mode config set/get */
    bcm_plp_millenio_device_aux_modes_t millenio_aux_mode_get;

    memset(&millenio_aux_mode, 0, sizeof(bcm_plp_millenio_device_aux_modes_t));
    memset(&millenio_aux_mode_get, 0, sizeof(bcm_plp_millenio_device_aux_modes_t));
    memset(&phy_info, 0, sizeof(bcm_plp_access_t));
    memset(&core_diag, 0, sizeof(bcm_plp_core_diagnostics_t));
    memset(&avs_config, 0, sizeof(bcm_plp_avs_config_t));
    memset(&avs_config_r, 0, sizeof(bcm_plp_avs_config_t));
    memset(&avs_status, 0, sizeof(bcm_plp_avs_config_status_t));
    phy_info.platform_ctxt = &p_ctxt;

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
      Device Open to open the USB Handler  
      +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    if(!device_init_open()) {
        printf("Device open Success\n");
    } else {
        printf("Device open Failed\n");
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

    printf("================= AVS Config and Enable  ===========================\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        package = bcmplpAvsPackageShare1;
        ena_dis = 1; /* AVS Enable */
        avs_config.avs_ctrl = bcmplpAvsControlInternal;
        avs_config.avs_pkg_share = package;
        avs_config.enable = ena_dis;
        avs_config.avs_dc_margin = margin;
        avs_config.avs_regulator = bcmplpAvsRegulatorTPS544;
        avs_config.ref_clk = bcm_pm_RefClk156Mhz;

        printf("REGULATOR: %d ", avs_config.avs_regulator);
        printf("Reference CLK : %d ", avs_config.ref_clk);
        printf("MARGIN : 0x%x ", avs_config.avs_dc_margin);


        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.lane_map = 0xFF;
        if((rv = bcm_plp_core_diagnostics_get(millenio, phy_info, &core_diag)) != 0){
            printf( "bcm_plp_core_diagnostics_get API failed with rv:%d", rv);
            return rv;
        }
        printf("AVS STATUS: LANEMAP:0x%x VOLTAGE AND TEMPERATURE VALUES GET FROM API bcm_plp_core_diagnostics_get ARE : VOLTAGE: 0x%X TEMPERATURE: 0x%X FOR PHYID: %d \n",phy_info.lane_map, core_diag.voltage, core_diag.temperature, phy_info.phy_addr);

        phy_info.lane_map = 0xFF;
        printf("AVS CONFIG SET FOR lane : 0x%x \n", phy_info.lane_map);
        if((rv = bcm_plp_avs_config_set(millenio, phy_info, avs_config)) != 0){
            printf( "bcm_plp_avs_config_set API failed with rv:%d  for lanemap:0x%x \n", rv, phy_info.lane_map);
            return rv;
        }
        printf("bcm_plp_avs_config_set API Passed with rv:%d for lanemap:0x%x \n", rv, phy_info.lane_map);
        sleep(sleeptime);
        phy_info.lane_map = 0xFF;
        if((rv = bcm_plp_avs_config_get(millenio, phy_info, &avs_config_r)) != 0){
            printf( "bcm_plp_avs_config_get API failed with rv:%d  for lanemap:0x%x \n", rv, phy_info.lane_map);
            return rv;
        }
        printf("bcm_plp_avs_config_get API Passed with rv:%d  for lanemap:0x%x \n", rv, phy_info.lane_map);
        printf("AVS_CONFIG_GET : AVS_CONFIG_R.ENABLE 0x%x AVS_CONFIG_R.AVS_CTRL 0x%x AVS_CONFIG_R.AVS_PKG_SHARE 0x%x\n \
                AVS_CONFIG_R.AVS_DC_MARGIN 0x%x AVS_CONFIG_R.AVS_REGULATOR:%d AVS_CONFIG_R.AVS_REFCLK:%d\n \
                AVS_CONFIG_R.i2c_slave_address:0x%x AVS_CONFIG_R.regulator_i2c_address:0x%x\n", \
                avs_config_r.enable, avs_config_r.avs_ctrl, avs_config_r.avs_pkg_share, avs_config_r.avs_dc_margin,\
                avs_config_r.avs_regulator,avs_config_r.ref_clk,avs_config.i2c_slave_address[0],\
                avs_config.regulator_i2c_address);

        phy_info.lane_map = 0xFF;
        if((rv = bcm_plp_avs_status_get(millenio, phy_info, &avs_status)) != 0) {
            printf("bcm_plp_avs_status_get API failed with rv:%d", rv);
        }
        avs_status_enable = avs_status.enable;
        avs_status_avs_status = avs_status.avs_status;
        printf("AVS_STATUS.ENABLE 0x%x AVS_STATUS.AVS_STATUS 0x%x for lanemap:0x%x \n", avs_status_enable, avs_status_avs_status,phy_info.lane_map);

        phy_info.lane_map = 0xFF;
        if((rv = bcm_plp_core_diagnostics_get(millenio, phy_info, &core_diag)) != 0){
            printf( "bcm_plp_core_diagnostics_get API failed with rv:%d  for lanemap:0x%x \n", rv, phy_info.lane_map);
            return rv;
        }
        printf("AVS STATUS_POST AVS ENABLE: LANEMAP:0x%x VOLTAGE AND TEMPERATURE VALUES GET FROM API bcm_plp_core_diagnostics_get ARE : VOLTAGE: 0x%X TEMPERATURE: 0x%X FOR PHYID: %d \n",phy_info.lane_map, core_diag.voltage, core_diag.temperature, phy_info.phy_addr);
        printf("================= AVS Config and Enable Done proceed to mode config  ===========================\n");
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

    printf("================= MODE config set ===========================\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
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

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    Enable PRBS generator on Sys side
    +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        poly = bcm_pm_PrbsPoly31; /* PRBS Poly PRBS31 is set */
        phy_info.if_side = BCM_SYSTEM_SIDE;
        printf("---------------------PRBS SYS-SIDE SET P-GEN if_sid=%d--------------------------------\n",phy_info.if_side);
        for (index = 0; index < sizeof(sys_lane_map)/sizeof(sys_lane_map[0]); index++) {
            phy_info.lane_map =  sys_lane_map[index];
            rv = bcm_plp_prbs_set(millenio, phy_info, tx, poly, inv, lb, ena_dis);
            if (rv != 0) {
                printf("bcm_plp_prbs_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("PRBS set with poly = %d for port_map = 0x%x on phy_id = %d\n", poly, phy_info.lane_map,  phy_info.phy_addr);
        }
    }

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    Enable PRBS checker on Sys side
    +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        poly = bcm_pm_PrbsPoly31; /* PRBS Poly PRBS31 is set */
        phy_info.if_side = BCM_SYSTEM_SIDE;
        printf("---------------------PRBS SYS-SIDE SET P-MON if_side=%d----------------------------------\n",phy_info.if_side);
        for (index = 0; index < sizeof(sys_lane_map)/sizeof(sys_lane_map[0]); index++) {
            phy_info.lane_map =  sys_lane_map[index];
            rv = bcm_plp_prbs_set(millenio, phy_info, rx, poly, inv, lb, ena_dis);
            if (rv != 0) {
                printf("bcm_plp_prbs_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("PRBS set with poly = %d for port_map = 0x%x on phy_id = %d\n", poly, phy_info.lane_map,  phy_info.phy_addr);
        }
    }

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    Enable PRBS checker on line side
    +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.if_side = BCM_LINE_SIDE;
        poly = bcm_pm_PrbsPoly31; /* PRBS Poly PRBS31 is set */
        printf("---------------------PRBS LINE-SIDE SET P-MON if_sid=%d----------------------------------\n",phy_info.if_side);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            printf("bcm_plp_prbs_set poly %d invert %d\n", poly, inv);
            rv = bcm_plp_prbs_set(millenio, phy_info, rx, poly, inv, lb, ena_dis);
            if (rv != 0) {
                printf("bcm_plp_prbs_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("PRBS set with poly = %d for port_map = 0x%x on phy_id = %d\n", poly, phy_info.lane_map,  phy_info.phy_addr);
        }
    }
    sleep(2);

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    Check Link status on Line side
    +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.if_side = BCM_LINE_SIDE;
        printf("---------------------Link Status on phy_id %d, Line-side %d -------------------------------------------\n",phy_info.phy_addr,phy_info.if_side);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            rv = bcm_plp_link_status_get(millenio, phy_info, &link_sts);
            if (rv != 0) {
                printf("bcm_plp_link_status_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            } else {
                printf("Link status = %d on lane map = 0x%x\n", link_sts, phy_info.lane_map);
            }
        }
    }

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    Check PRBS status on System side
    +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.if_side = BCM_SYSTEM_SIDE;
        printf("---------------------PRBS STAT on phy_id %d, System-side %d -------------------------------------------\n",phy_info.phy_addr,phy_info.if_side);
        for (index = 0; index < sizeof(sys_lane_map)/sizeof(sys_lane_map[0]); index++) {
            phy_info.lane_map = sys_lane_map[index];
            rv = bcm_plp_prbs_rx_stat(millenio, phy_info, time_val);
            if (rv != 0) {
                printf("bcm_plp_prbs_rx_stat failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
        }
    }

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    Check PRBS status on line side
    +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.if_side = BCM_LINE_SIDE;
        printf("---------------------PRBS STAT on phy_id=%d  Line-side %d  -------------------------------------------\n",phy_info.phy_addr, phy_info.if_side);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            rv = bcm_plp_prbs_rx_stat(millenio, phy_info, time_val);
            if (rv != 0) {
                printf("bcm_plp_prbs_rx_stat failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
        }
    }
    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    Clear PRBS on system side
    +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    printf("----------------------PRBS CLEAR--------------------------------------------\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        for (index = 0; index < sizeof(sys_lane_map)/sizeof(sys_lane_map[0]); index++) {
            phy_info.lane_map = sys_lane_map[index];
            phy_info.if_side = BCM_SYSTEM_SIDE;
            rv = bcm_plp_prbs_clear(millenio, phy_info, rx);
            rv = bcm_plp_prbs_clear(millenio, phy_info, tx);
            if (rv != 0) {
                printf("bcm_plp_prbs_clear failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
        }
    }

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    Clear PRBS on line side
    +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.if_side = BCM_LINE_SIDE;
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            rv = bcm_plp_prbs_clear(millenio, phy_info, rx);
            rv = bcm_plp_prbs_clear(millenio, phy_info, tx);
            if (rv != 0) {
                printf("bcm_plp_prbs_clear failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf ("PRBS clear on phy_id:%d port_map:0x%x\n",  phy_info.phy_addr, phy_info.lane_map);
        }
    }

    printf("================= AVS Config and Disable  ===========================\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        memset(&core_diag, 0, sizeof(bcm_plp_core_diagnostics_t));
        memset(&avs_config, 0, sizeof(bcm_plp_avs_config_t));
        memset(&avs_config_r, 0, sizeof(bcm_plp_avs_config_t));
        memset(&avs_status, 0, sizeof(bcm_plp_avs_config_status_t));

        ena_dis = 0; /* AVS DISABLE */
        avs_config.avs_ctrl = bcmplpAvsControlInternal;
        avs_config.avs_pkg_share = package;
        avs_config.enable = ena_dis;
        avs_config.avs_dc_margin = margin;
        avs_config.avs_regulator = bcmplpAvsRegulatorTPS544;
        avs_config.ref_clk = bcm_pm_RefClk156Mhz;

        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.lane_map = 0xFF;
        if((rv = bcm_plp_core_diagnostics_get(millenio, phy_info, &core_diag)) != 0){
            printf( "bcm_plp_core_diagnostics_get API failed with rv:%d for lanemap:0x%x \n", rv, phy_info.lane_map);
            return rv;
        }
        printf("AVS STATUS: LANEMAP:0x%x VOLTAGE AND TEMPERATURE VALUES GET FROM API bcm_plp_core_diagnostics_get ARE : VOLTAGE: 0x%X TEMPERATURE: 0x%X FOR PHYID: %d \n",phy_info.lane_map, core_diag.voltage, core_diag.temperature, phy_info.phy_addr);

        phy_info.lane_map = 0xFF;
        printf("AVS CONFIG SET FOR lane : 0x%x \n", phy_info.lane_map);
        if((rv = bcm_plp_avs_config_set(millenio, phy_info, avs_config)) != 0){
            printf( "bcm_plp_avs_config_set API failed with rv:%d for lanemap:0x%x \n", rv, phy_info.lane_map);
            return rv;
        }
        printf("bcm_plp_avs_config_set API Passed with rv:%d  for lanemap:0x%x \n", rv, phy_info.lane_map);
        sleep(sleeptime);
        phy_info.lane_map = 0xFF;
        if((rv = bcm_plp_avs_config_get(millenio, phy_info, &avs_config_r)) != 0){
            printf( "bcm_plp_avs_config_get API failed with rv:%d for lanemap:0x%x \n", rv, phy_info.lane_map);
            return rv;
        }
        printf("bcm_plp_avs_config_get API Passed with rv:%d \n", rv);
        printf("AVS_CONFIG_GET : AVS_CONFIG_R.ENABLE 0x%x AVS_CONFIG_R.AVS_CTRL 0x%x AVS_CONFIG_R.AVS_PKG_SHARE 0x%x\n \
                AVS_CONFIG_R.AVS_DC_MARGIN 0x%x AVS_CONFIG_R.AVS_REGULATOR:%d AVS_CONFIG_R.AVS_REFCLK:%d\n \
                AVS_CONFIG_R.i2c_slave_address:0x%x AVS_CONFIG_R.regulator_i2c_address:0x%x\n", \
                avs_config_r.enable, avs_config_r.avs_ctrl, avs_config_r.avs_pkg_share, avs_config_r.avs_dc_margin,\
                avs_config_r.avs_regulator,avs_config_r.ref_clk,avs_config.i2c_slave_address[0],\
                avs_config.regulator_i2c_address);

        phy_info.lane_map = 0xFF;
        if((rv = bcm_plp_avs_status_get(millenio, phy_info, &avs_status)) != 0) {
            printf("bcm_plp_avs_status_get API failed with rv:%d for lanemap:0x%x \n", rv, phy_info.lane_map);
        }
        avs_status_enable = avs_status.enable;
        avs_status_avs_status = avs_status.avs_status;
        printf("AVS_STATUS.ENABLE 0x%x AVS_STATUS.AVS_STATUS 0x%x for lanemap:0x%x \n", avs_status_enable, avs_status_avs_status,phy_info.lane_map);

        phy_info.lane_map = 0xFF;
        if((rv = bcm_plp_core_diagnostics_get(millenio, phy_info, &core_diag)) != 0){
            printf("bcm_plp_core_diagnostics_get API failed with rv:%d for lanemap:0x%x \n", rv, phy_info.lane_map);
            return rv;
        }
        printf("AVS STATUS_POST AVS ENABLE: LANEMAP:0x%x VOLTAGE AND TEMPERATURE VALUES GET FROM API bcm_plp_core_diagnostics_get ARE : VOLTAGE: 0x%X TEMPERATURE: 0x%X FOR PHYID: %d \n",phy_info.lane_map, core_diag.voltage, core_diag.temperature, phy_info.phy_addr);
    }
    printf("================= AVS Config and Disable Done proceed to mode config  ===========================\n");


    printf("================= MODE config set ===========================\n");
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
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
