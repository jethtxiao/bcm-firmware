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
 *  Demonstrate FEC OPTIONS and checks fec status at standalone environments.             *
 *                                                                                        *
 *   1. Connect to the board.                                                             *
 *   2. Initialize the PHY and download the firmware using broadcast method               *
 *   3. Configure TX/RX Polarity                                                          *
 *   4. Configure operating mode parameters for 100G (2xPAM4 to 4XNRZ) mode               *
 *   5. Check link status                                                                 *
 *   6. Read the FEC Status on both system side and line side                             *
 *   7. Cleanup and close the connection to the board.                                    *
 * ---------------------------------------------------------------------------------------*
 * Note : This sample application is only for 81724 parts.                                *
 * ---------------------------------------------------------------------------------------*/

/* Line side index = 0 System side index = 1 */
unsigned int modulation[]={bcmplpModulationNRZ, bcmplpModulationPAM4};
unsigned int fec_mode[]={bcmplpKR4FEC, bcmplpKP4FEC};
unsigned int lane_data_rate[]={bcmplpLaneDataRate_25P78125G, bcmplpLaneDataRate_53P125G};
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
    int speed = 0, if_type = 0, ref_clk = 0, if_mode = 0;
    unsigned int index = 0;
    unsigned int fw_version = 0, fw_crc = 0, rev_id = 0;
    unsigned int tx_pol = 0, rx_pol = 0;
    bcm_plp_access_t  phy_info;
    bcm_plp_millenio_device_aux_modes_t millenio_aux_mode; /* millenio_aux_mode structure defined and memset to 0 for line and system side mode config set/get */
    bcm_plp_millenio_device_aux_modes_t millenio_aux_mode_get;
    bcm_plp_fec_status_t fec_sts;

    memset(&fec_sts, 0, sizeof(bcm_plp_fec_status_t));
    memset(&millenio_aux_mode, 0, sizeof(bcm_plp_millenio_device_aux_modes_t));
    memset(&millenio_aux_mode_get, 0, sizeof(bcm_plp_millenio_device_aux_modes_t));
    memset(&phy_info, 0, sizeof(bcm_plp_access_t));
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
    Check fec status on Sys side
    +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.if_side = BCM_SYSTEM_SIDE;
        printf("---------------------FEC Status on phy_id %d, SYS-side %d -------------------------------------------\n",phy_info.phy_addr,phy_info.if_side);
        for (index = 0; index < sizeof(sys_lane_map)/sizeof(sys_lane_map[0]); index++) {
            int cnt = 0;
            phy_info.lane_map = sys_lane_map[index];
            rv = bcm_plp_fec_status(millenio, phy_info, &fec_sts);
            if (rv != 0) {
                printf("bcm_plp_fec_status Failed %d \n",rv);
                return rv;
            } else {
                printf("bcm_plp_fec_status PASSED on lane map = 0x%x\n",phy_info.lane_map);
            }

            printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_bits_corr_cnt[0]: 0x%llu\n",      fec_sts.fec_dump_status.fec_a_err_cnt.tot_bits_corr_cnt[0]);
            printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_bits_corr_cnt[1]: 0x%llu\n",      fec_sts.fec_dump_status.fec_a_err_cnt.tot_bits_corr_cnt[1]);
            printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_frame_corr_cnt: 0x%llu\n",        fec_sts.fec_dump_status.fec_a_err_cnt.tot_frame_corr_cnt);
            printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_frame_rev_cnt: 0x%llu\n", fec_sts.fec_dump_status.fec_a_err_cnt.tot_frame_rev_cnt);
            printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_frame_uncorr_cnt: 0x%llu\n",      fec_sts.fec_dump_status.fec_a_err_cnt.tot_frame_uncorr_cnt);
            printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_symbols_corr_cnt: 0x%llu\n",      fec_sts.fec_dump_status.fec_a_err_cnt.tot_symbols_corr_cnt);
            for(cnt = 0; cnt<=15;cnt++)
            {
                printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_frames_err_cnt[%d]: 0x%llu \n",cnt, fec_sts.fec_dump_status.fec_a_err_cnt.tot_frames_err_cnt[cnt]);
            }

            printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_bits_corr_cnt[0]: 0x%llu\n",      fec_sts.fec_dump_status.fec_b_err_cnt.tot_bits_corr_cnt[0]);
            printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_bits_corr_cnt[1]: 0x%llu\n",      fec_sts.fec_dump_status.fec_b_err_cnt.tot_bits_corr_cnt[1]);
            printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_frame_corr_cnt: 0x%llu\n",        fec_sts.fec_dump_status.fec_b_err_cnt.tot_frame_corr_cnt);
            printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_frame_rev_cnt: 0x%llu\n", fec_sts.fec_dump_status.fec_b_err_cnt.tot_frame_rev_cnt);
            printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_frame_uncorr_cnt: 0x%llu\n",      fec_sts.fec_dump_status.fec_b_err_cnt.tot_frame_uncorr_cnt);
            printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_symbols_corr_cnt: 0x%llu\n",      fec_sts.fec_dump_status.fec_b_err_cnt.tot_symbols_corr_cnt);
            for(cnt = 0; cnt<=15;cnt++)
            {
                printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_frames_err_cnt[%d]: 0x%llu \n",cnt, fec_sts.fec_dump_status.fec_b_err_cnt.tot_frames_err_cnt[cnt]);
            }

            printf("fec_sts.fec_dump_status.fec_sts.am_lolock_sticky: %d\n",    fec_sts.fec_dump_status.fec_sts.am_lolock_sticky);
            printf("fec_sts.fec_dump_status.fec_sts.dgbox_clsn_sticky: %d\n",   fec_sts.fec_dump_status.fec_sts.dgbox_clsn_sticky);
            printf("fec_sts.fec_dump_status.fec_sts.fec_link_stat: %d\n",       fec_sts.fec_dump_status.fec_sts.fec_link_stat);
            printf("fec_sts.fec_dump_status.fec_sts.fec_link_stat_sticky: %d\n",        fec_sts.fec_dump_status.fec_sts.fec_link_stat_sticky);
            printf("fec_sts.fec_dump_status.fec_sts.hi_ser_sticky: %d\n",       fec_sts.fec_dump_status.fec_sts.hi_ser_sticky);
            printf("fec_sts.fec_dump_status.fec_sts.igbox_clsn_sticky: %d\n",   fec_sts.fec_dump_status.fec_sts.igbox_clsn_sticky);
            printf("fec_sts.fec_dump_status.fec_sts.xdec_err_sticky: %d\n",     fec_sts.fec_dump_status.fec_sts.xdec_err_sticky);

            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_corr_cw_cnt: %d\n",       fec_sts.fec_dump_status.ieee_fec_sts.ieee_corr_cw_cnt);
            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_fec_lane_mapping: %d\n",  fec_sts.fec_dump_status.ieee_fec_sts.ieee_fec_lane_mapping);
            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_fecpcs_alignment_status_1: %d\n", fec_sts.fec_dump_status.ieee_fec_sts.ieee_fecpcs_alignment_status_1);
            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_fecpcs_alignment_status_3: %d\n", fec_sts.fec_dump_status.ieee_fec_sts.ieee_fecpcs_alignment_status_3);
            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_rsfec_ctrl: %d\n",        fec_sts.fec_dump_status.ieee_fec_sts.ieee_rsfec_ctrl);
            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_rsfec_stat: %d\n",        fec_sts.fec_dump_status.ieee_fec_sts.ieee_rsfec_stat);
            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_uncorr_cw_cnt: %d\n",     fec_sts.fec_dump_status.ieee_fec_sts.ieee_uncorr_cw_cnt);

            for(cnt = 0; cnt<8;cnt++)
            {
                printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_fecpcs_lane_mapping[%d]: 0x%u \n",cnt, fec_sts.fec_dump_status.ieee_fec_sts.ieee_fecpcs_lane_mapping[cnt]);
            }
            for(cnt = 0; cnt<8;cnt++)
            {
                printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_symbols_corr_cnt_fln[%d]: 0x%u \n",cnt, fec_sts.fec_dump_status.ieee_fec_sts.ieee_symbols_corr_cnt_fln[cnt]);
            }
        }
    }
    /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    Check fec status on LINE side
    +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        phy_info.if_side = BCM_LINE_SIDE;
        printf("---------------------FEC Status on phy_id %d, SYS-side %d -------------------------------------------\n",phy_info.phy_addr,phy_info.if_side);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            int cnt = 0;
            phy_info.lane_map = line_lane_map[index];
            rv = bcm_plp_fec_status(millenio, phy_info, &fec_sts);
            if (rv != 0) {
                printf("bcm_plp_fec_status Failed %d \n",rv);
                return rv;
            } else {
                printf("bcm_plp_fec_status PASSED on lane map = 0x%x\n",phy_info.lane_map);
            }

            printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_bits_corr_cnt[0]: 0x%llu\n",      fec_sts.fec_dump_status.fec_a_err_cnt.tot_bits_corr_cnt[0]);
            printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_bits_corr_cnt[1]: 0x%llu\n",      fec_sts.fec_dump_status.fec_a_err_cnt.tot_bits_corr_cnt[1]);
            printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_frame_corr_cnt: 0x%llu\n",        fec_sts.fec_dump_status.fec_a_err_cnt.tot_frame_corr_cnt);
            printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_frame_rev_cnt: 0x%llu\n", fec_sts.fec_dump_status.fec_a_err_cnt.tot_frame_rev_cnt);
            printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_frame_uncorr_cnt: 0x%llu\n",      fec_sts.fec_dump_status.fec_a_err_cnt.tot_frame_uncorr_cnt);
            printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_symbols_corr_cnt: 0x%llu\n",      fec_sts.fec_dump_status.fec_a_err_cnt.tot_symbols_corr_cnt);
            for(cnt = 0; cnt<=15;cnt++)
            {
                printf("fec_sts.fec_dump_status.fec_a_err_cnt.tot_frames_err_cnt[%d]: 0x%llu \n",cnt, fec_sts.fec_dump_status.fec_a_err_cnt.tot_frames_err_cnt[cnt]);
            }

            printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_bits_corr_cnt[0]: 0x%llu\n",      fec_sts.fec_dump_status.fec_b_err_cnt.tot_bits_corr_cnt[0]);
            printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_bits_corr_cnt[1]: 0x%llu\n",      fec_sts.fec_dump_status.fec_b_err_cnt.tot_bits_corr_cnt[1]);
            printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_frame_corr_cnt: 0x%llu\n",        fec_sts.fec_dump_status.fec_b_err_cnt.tot_frame_corr_cnt);
            printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_frame_rev_cnt: 0x%llu\n", fec_sts.fec_dump_status.fec_b_err_cnt.tot_frame_rev_cnt);
            printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_frame_uncorr_cnt: 0x%llu\n",      fec_sts.fec_dump_status.fec_b_err_cnt.tot_frame_uncorr_cnt);
            printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_symbols_corr_cnt: 0x%llu\n",      fec_sts.fec_dump_status.fec_b_err_cnt.tot_symbols_corr_cnt);
            for(cnt = 0; cnt<=15;cnt++)
            {
                printf("fec_sts.fec_dump_status.fec_b_err_cnt.tot_frames_err_cnt[%d]: 0x%llu \n",cnt, fec_sts.fec_dump_status.fec_b_err_cnt.tot_frames_err_cnt[cnt]);
            }

            printf("fec_sts.fec_dump_status.fec_sts.am_lolock_sticky: %d\n",    fec_sts.fec_dump_status.fec_sts.am_lolock_sticky);
            printf("fec_sts.fec_dump_status.fec_sts.dgbox_clsn_sticky: %d\n",   fec_sts.fec_dump_status.fec_sts.dgbox_clsn_sticky);
            printf("fec_sts.fec_dump_status.fec_sts.fec_link_stat: %d\n",       fec_sts.fec_dump_status.fec_sts.fec_link_stat);
            printf("fec_sts.fec_dump_status.fec_sts.fec_link_stat_sticky: %d\n",        fec_sts.fec_dump_status.fec_sts.fec_link_stat_sticky);
            printf("fec_sts.fec_dump_status.fec_sts.hi_ser_sticky: %d\n",       fec_sts.fec_dump_status.fec_sts.hi_ser_sticky);
            printf("fec_sts.fec_dump_status.fec_sts.igbox_clsn_sticky: %d\n",   fec_sts.fec_dump_status.fec_sts.igbox_clsn_sticky);
            printf("fec_sts.fec_dump_status.fec_sts.xdec_err_sticky: %d\n",     fec_sts.fec_dump_status.fec_sts.xdec_err_sticky);

            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_corr_cw_cnt: %d\n",       fec_sts.fec_dump_status.ieee_fec_sts.ieee_corr_cw_cnt);
            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_fec_lane_mapping: %d\n",  fec_sts.fec_dump_status.ieee_fec_sts.ieee_fec_lane_mapping);
            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_fecpcs_alignment_status_1: %d\n", fec_sts.fec_dump_status.ieee_fec_sts.ieee_fecpcs_alignment_status_1);
            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_fecpcs_alignment_status_3: %d\n", fec_sts.fec_dump_status.ieee_fec_sts.ieee_fecpcs_alignment_status_3);
            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_rsfec_ctrl: %d\n",        fec_sts.fec_dump_status.ieee_fec_sts.ieee_rsfec_ctrl);
            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_rsfec_stat: %d\n",        fec_sts.fec_dump_status.ieee_fec_sts.ieee_rsfec_stat);
            printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_uncorr_cw_cnt: %d\n",     fec_sts.fec_dump_status.ieee_fec_sts.ieee_uncorr_cw_cnt);

            for(cnt = 0; cnt<8;cnt++)
            {
                printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_fecpcs_lane_mapping[%d]: 0x%u \n",cnt, fec_sts.fec_dump_status.ieee_fec_sts.ieee_fecpcs_lane_mapping[cnt]);
            }
            for(cnt = 0; cnt<8;cnt++)
            {
                printf("fec_sts.fec_dump_status.ieee_fec_sts.ieee_symbols_corr_cnt_fln[%d]: 0x%u \n",cnt, fec_sts.fec_dump_status.ieee_fec_sts.ieee_symbols_corr_cnt_fln[cnt]);
            }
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
