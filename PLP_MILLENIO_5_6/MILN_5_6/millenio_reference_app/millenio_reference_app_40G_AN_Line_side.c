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

/* --------------------------------------------------------------------------------------- *
 *                         Millenio reference application                                  *
 * --------------------------------------------------------------------------------------- *
 * This sample program configures millenio for 40G (4x10G NRZ to 4X10G NRZ) mode.          *
 * Demonstrate Auto Negotiation configurations on Line side at standalone environments.    *
 *                                                                                         *
 *   1. Connect to the board.                                                              *
 *   2. Initialize the PHY and download the firmware using broadcast method                *
 *   3. Configure Tx/Rx polarity                                                           *
 *   4. Configure operating mode parameters for 40G 4xNRZ to 4XNRZ) mode                   *
 *   5. Set the OppositeCdrFirst = 1 using bcm_plp_firmware_lane_config_set api            *
 *   6. Set AN ability and enable AN                                                       *
 *   7. Enable the PRBS Gen on system side and PRBS Monitor on both sides                  *
 *   8. Get AN ability and AN status                                                       *
 *   9. Check prbs status and link status                                                  *
 *   10. Call the PRBS clear, Cleanup and close the connection to the board.               *
 * ----------------------------------------------------------------------------------------*
 * Note : This sample application is only for 81724 parts.                                 *
 * ----------------------------------------------------------------------------------------*/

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
    unsigned int index = 0, link_sts = 0, an_done = 0, an = 0;
    int speed = 0, if_type = 0, ref_clk = 0, if_mode = 0;
    int  poly = bcm_pm_PrbsPoly58;
    unsigned int rx = 1, tx=2, inv = 0, ena_dis = 1, lb = 0, time_val = 1;
    unsigned int tx_pol = 0, rx_pol = 0;
    bcm_plp_an_config_t an_config;
    unsigned short tech_ability = 0, fec_ability = 0, pause_ability = 0;
    bcm_plp_millenio_device_aux_modes_t millenio_aux_mode; /* millenio_aux_mode structure defined and memset to 0 for line and system side mode config set/get */
    bcm_plp_millenio_device_aux_modes_t millenio_aux_mode_get;
    bcm_plp_dsrds_firmware_lane_config_t dsrds_lane_config;
    memset(&an_config, 0, sizeof(bcm_plp_an_config_t));
    memset(&dsrds_lane_config, 0, sizeof(dsrds_lane_config));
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
                    phy_id, phy_info.lane_map, if_type, speed, if_mode, ref_clk);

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
                    phy_id, phy_info.lane_map , if_type, speed, if_mode, ref_clk);
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];	
        printf("================= MODE config get ===========================\n");
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.if_side = BCM_SYSTEM_SIDE;
            phy_info.lane_map = sys_lane_map[index]/* port_map*/;
            rv = bcm_plp_mode_config_get(millenio, phy_info, &speed, &if_type, &ref_clk, &if_mode, (void*)&millenio_aux_mode_get);
            if (rv != 0) {
                printf("bcm_plp_mode_config_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("plp_millenio_Mode config get phy_id = %d,port_map 0x%x Interface = %d, speed = %d if_mode:%d ref_clk:%d\n",
                    phy_id, phy_info.lane_map, if_type, speed, if_mode, ref_clk);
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
                    phy_id, phy_info.lane_map, if_type, speed, if_mode, ref_clk);
            printf("plp_millenio_Mode config get lane_data_rate = %d modulation_mode = %d fec_mode_sel = %d\n",
                    millenio_aux_mode_get.lane_data_rate,millenio_aux_mode_get.modulation_mode,millenio_aux_mode_get.fec_mode_sel);
        }
    }

    /* OppositeCdrFirst = 1 on System side */
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];	
        phy_info.if_side = BCM_SYSTEM_SIDE;
        for (index = 0; index < sizeof(sys_lane_map)/sizeof(sys_lane_map[0]); index++) {
            bcm_plp_dsrds_firmware_lane_config_t lane_config;
            memset(&lane_config, 0, sizeof(bcm_plp_dsrds_firmware_lane_config_t));
            phy_info.lane_map = sys_lane_map[index];
            if((rv = bcm_plp_dsrds_firmware_lane_config_get(millenio, phy_info, &lane_config))){
                printf("bcm_plp_dsrds_firmware_lane_config_get API failed %d \n", rv);
                return rv;
            }
            lane_config.OppositeCdrFirst = 1;
            if((rv = bcm_plp_dsrds_firmware_lane_config_set(millenio, phy_info, lane_config))){
                printf("bcm_plp_dsrds_firmware_lane_config_set API failed %d \n", rv);
                return rv;
            }
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.if_side = BCM_LINE_SIDE;
        printf("---------------------Ability Set on phy_id %d, Line-side -------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            memset(&an_config, 0, sizeof(bcm_plp_an_config_t));
            phy_info.lane_map = line_lane_map[index];
            an_config.cl72_en = 0x1;
            an_config.tech_ability = bcmplpAnCap40G_KR4;
            an_config.master_lane = 0;
            rv = bcm_plp_cl73_ability_set(millenio, phy_info, 0, fec_ability, 0, an_config);
            if (rv != 0) {
                printf("bcm_plp_cl73_ability_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }

        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];	
        phy_info.if_side = BCM_LINE_SIDE;
        printf("---------------------AN Set on phy_id %d, Line-side -------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            rv = bcm_plp_cl73_set(millenio, phy_info, 1);
            if (rv != 0) {
                printf("bcm_plp_cl73_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("AN set on port_map: 0x%x \n", phy_info.lane_map);
        }
    }

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
      Enable PRBS generator on Sys side
      +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];	
        poly = bcm_pm_PrbsPoly58; /* PRBS Poly PRBS58 is set */
        phy_info.if_side = BCM_SYSTEM_SIDE;
        ena_dis = 1;
        printf("---------------------PRBS SYS-SIDE SET P-GEN if_sid=%d--------------------------------\n",phy_info.if_side);
        for (index = 0; index < sizeof(sys_lane_map)/sizeof(sys_lane_map[0]); index++) {
            phy_info.lane_map =  sys_lane_map[index];
            rv = bcm_plp_prbs_set(millenio, phy_info, tx, poly, inv, lb, ena_dis);
            if (rv != 0) {
                printf("bcm_plp_prbs_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("PRBS set with poly = %d for port_map = 0x%x on phy_id = %d\n", poly, phy_info.lane_map, phy_info.phy_addr);
        }
    }

    sleep(5);

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
      Enable PRBS checker on Sys side
      +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        poly = bcm_pm_PrbsPoly58; /* PRBS Poly PRBS58 is set */
        phy_info.if_side = BCM_SYSTEM_SIDE;
        printf("---------------------PRBS SYS-SIDE SET P-MON if_side=%d----------------------------------\n",phy_info.if_side);
        for (index = 0; index < sizeof(sys_lane_map)/sizeof(sys_lane_map[0]); index++) {
            phy_info.lane_map =  sys_lane_map[index];
            rv = bcm_plp_prbs_set(millenio, phy_info, rx, poly, inv, lb, ena_dis);
            if (rv != 0) {
                printf("bcm_plp_prbs_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("PRBS set with poly = %d for port_map = 0x%x on phy_id = %d\n", poly, phy_info.lane_map, phy_info.phy_addr);
        }
    }

    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    Enable PRBS checker on Line side
    +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        poly = bcm_pm_PrbsPoly58; /* PRBS Poly PRBS58 is set */
        phy_info.if_side = BCM_LINE_SIDE;
        printf("---------------------PRBS SYS-SIDE SET P-MON if_side=%d----------------------------------\n",phy_info.if_side);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map =  line_lane_map[index];
            rv = bcm_plp_prbs_set(millenio, phy_info, rx, poly, inv, lb, ena_dis);
            if (rv != 0) {
                printf("bcm_plp_prbs_set failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("PRBS set with poly = %d for port_map = 0x%x on phy_id = %d\n", poly, phy_info.lane_map, phy_info.phy_addr);
        }
    }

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
      Check Link status on Sys side
      +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.if_side = BCM_SYSTEM_SIDE;
        printf("---------------------Link Status on phy_id %d, Sys-side %d -------------------------------------------\n",phy_info.phy_addr,phy_info.if_side);
        for (index = 0; index < sizeof(sys_lane_map)/sizeof(sys_lane_map[0]); index++) {
            phy_info.lane_map = sys_lane_map[index];
            rv = bcm_plp_link_status_get(millenio, phy_info, &link_sts);
            if (rv != 0) {
                printf("bcm_plp_link_status_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            } else {
                printf("Link status = %d on lane map = 0x%x\n", link_sts, phy_info.lane_map);
            }
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.if_side = BCM_LINE_SIDE;
        printf("---------------------Ability Get on phy_id %d, Line-side -------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            memset(&an_config, 0, sizeof(bcm_plp_an_config_t));
            phy_info.lane_map = line_lane_map[index];
            rv = bcm_plp_cl73_ability_get(millenio, phy_info, &tech_ability, &fec_ability, &pause_ability, &an_config);
            if (rv != 0) {
                printf("bcm_plp_cl73_ability_get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("an_config.master_lane = %d an_config.an_cl72 = %x an_config.tech_ability = %x fec_ability = %x\n", an_config.master_lane, an_config.cl72_en, an_config.tech_ability, fec_ability);
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.if_side = BCM_LINE_SIDE;
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------AN Get on phy_id %d, Line-side -------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            rv = bcm_plp_cl73_get(millenio, phy_info, &an, &an_done);
            if (rv != 0) {
                printf("bcm_plp_cl73_Get failed with rv:%d port_map: 0x%x\n", rv, phy_info.lane_map);
                return rv;
            }
            printf("an = 0x%x, an_done = 0x%x an_neg_fec = %d on port_map: 0x%x \n", an, (an_done & 0xFF), ((an_done >> 8) & 0xFF), phy_info.lane_map);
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
      Check Link status on Sys side
      +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.if_side = BCM_SYSTEM_SIDE;
        printf("---------------------Link Status on phy_id %d, Sys-side %d -------------------------------------------\n",phy_info.phy_addr,phy_info.if_side);
        for (index = 0; index < sizeof(sys_lane_map)/sizeof(sys_lane_map[0]); index++) {
            phy_info.lane_map = sys_lane_map[index];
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
      Clear PRBS on system side
      +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("----------------------PRBS CLEAR--------------------------------------------\n");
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
            printf ("PRBS clear on phy_id:%d port_map:0x%x\n", phy_id, phy_info.lane_map);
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
