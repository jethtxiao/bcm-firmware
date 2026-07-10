/*
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 $Id$
 */

/*
 * This sample program is only a reference to demonstrate the usage of
 * bcm_pm_if APIs. This program might not work for all environments.
 *
 * Note: INITIALIZE/MEMSET ALL FUNCTION PARAMETERS TO "0"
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
 * This sample program configures millenio for 40G (4x10G NRZ to 4X10G NRZ) mode to        *
 * demonstrate Interrupt configurations in standalone environments.                        *
 *                                                                                         *
 *   1. Connect to the board.                                                              *
 *   2. Initialize the PHY and download the firmware using unicast method                  *
 *   3. Configure operating mode parameters for 40G (4x10G NRZ to 4X10G NRZ) mode          *
 *   4. Configure Tx/Rx polarity                                                           *
 *   ------------------ CHIP level interrupt enable sequence ------------------------------*
 *   5. Call interrupt enable get to read the enabled interrupts on the chip               *
 *   6. Call interrupt enable set to enable the required interrupts on the chip            *
 *   7. Call interrupt enable get to read the enabled interrupts on the chip               *
 *   8. Call interrupt clear to clear the interrupts occurred on the chip                  *
 *   9. Generate the interrupts on the chip with appropriate scenario                      *
 *      NOTE: This step is not coded as part of this reference app. User is supposed to    *
 *      add appropriate scenario, based on interrupt type selected during interrupt enable *
 *      set                                                                                *
 *   10. Call interrupt status get to read interrupts occurred on the chip                 *
 *   11. Call interrupt clear to clear the interrupts occurred on the chip                 *
 *   ------------------ CHIP level interrupt disable sequence -----------------------------*
 *   12. Call interrupt enable get to read the enabled interrupts on the chip              *
 *   13. Call interrupt enable set to disable the configured interrupts on the chip        *
 *   14. Call interrupt enable get to read the enabled interrupts on the chip              *
 *   15. Call interrupt clear to clear the interrupts  occurred on the chip                *
 *   16. Generate the interrupts on the chip with appropriate scenario                     *
 *      NOTE: This step is not coded as part of this reference app. User is supposed to    *
 *      add appropriate scenario, based on interrupt type selected during interrupt enable *
 *      set                                                                                *
 *   17. Call interrupt status get to read interrupts occurred on the chip                 *
 *   ------------------ Port level interrupt enable sequence ------------------------------*
 *   18. Call interrupt enable get to read the enabled interrupts on the chip              *
 *   19. Call interrupt enable set to enable the required interrupts on the chip           *
 *   20. Call interrupt enable get to read the enabled interrupts on the chip              *
 *   21. Call interrupt clear to clear the interrupts occurred on the chip                 *
 *   22. Generate the interrupts on the chip with appropriate scenario                     *
 *      NOTE: This step is not coded as part of this reference app. User is supposed to    *
 *      add appropriate scenario, based on interrupt type selected during interrupt enable *
 *      set                                                                                *
 *   23. Call interrupt status get to read interrupts occurred on the chip                 * 
 *   24. Call interrupt clear to clear the interrupts occurred on the chip                 *
 *   ------------------ Port level interrupt disable sequence -----------------------------*
 *   25. Call interrupt enable get to read the enabled interrupts on the chip.             *
 *   26. Call interrupt enable set to disable the configured interrupts on the chip        *
 *   27. Call interrupt enable get to read the enabled interrupts on the chip.             *
 *   28. Call interrupt clear to clear the interrupts occurred on the chip                 *
 *   29. Generate the interrupts on the chip with appropriate scenario.                    *
 *      NOTE: This step is not coded as part of this reference app. User is supposed to    *
 *      add appropriate scenario, based on interrupt type selected during interrupt enable *
 *      set                                                                                *
 *   30. Call interrupt status get to read interrupts occurred on the chip                 *
 *   31. Call interrupt enable set to disable all chip and port leval interrupts           *
 *   32. Cleanup and close the connection to the board.                                    *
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
    unsigned int index = 0;
    int speed = 0, if_type = 0, ref_clk = 0, if_mode = 0;
    unsigned int intr_type = 0, enable = 0;
    unsigned int tx_pol = 0, rx_pol = 0;
    bcm_plp_an_config_t an_config;
    bcm_plp_millenio_device_aux_modes_t millenio_aux_mode; /* millenio_aux_mode structure defined and memset to 0 for line and system side mode config set/get */
    bcm_plp_millenio_device_aux_modes_t millenio_aux_mode_get;
    bcm_plp_dsrds_firmware_lane_config_t dsrds_lane_config;
    bcm_plp_millenio_fw_init_params_t fw_init_params;
    memset(&an_config, 0, sizeof(bcm_plp_an_config_t));
    memset(&dsrds_lane_config, 0, sizeof(dsrds_lane_config));
    memset(&millenio_aux_mode, 0, sizeof(bcm_plp_millenio_device_aux_modes_t));
    memset(&millenio_aux_mode_get, 0, sizeof(bcm_plp_millenio_device_aux_modes_t));
    memset(&phy_info, 0, sizeof(bcm_plp_access_t));
    memset(&fw_init_params, 0, sizeof(bcm_plp_millenio_fw_init_params_t));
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

    printf("*************************Firmware download through Unicast************************\n");
    bcm_plp_firmware_load_type_t firmware_load_type;
    memset(&firmware_load_type, 0, sizeof(bcm_plp_firmware_load_type_t));
    firmware_load_type.firmware_load_method = bcmpmFirmwareLoadMethodInternal;
    firmware_load_type.force_load_method = bcmpmFirmwareLoadForce;

    phy_info.phy_addr = phy_idx[phy_id];  /* Load Firmware for any one Phy/Core in BCAST_LIST */
    if((rv = bcm_plp_init_fw_bcast(millenio, phy_info, mdio_read, mdio_write, &firmware_load_type, bcmpmFirmwareBroadcastNone))!=0)
    {
        printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastNone API failed\n");
        device_close();
        return rv;
    } else {
        printf("bcm_plp_init_fw_bcast for bcmpmFirmwareBroadcastNone API success\n");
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

    /* Chip Interrupt enable sequence  */
    /* Note: Required to pass all lanes lane map for chip lavel interrupts */
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr get on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF; 
        phy_info.if_side = BCM_LINE_SIDE;
        /* intr_type field is redundant for the bcm_plp_intr_enable_get API */
        rv  = bcm_plp_intr_enable_get(millenio, phy_info, intr_type, &enable);
        if (rv != 0) {
            printf("bcm_plp_intr_enable_get failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_enable_get enable = 0x%x\n", enable);
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr set on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF; 
        phy_info.if_side = BCM_LINE_SIDE;
        intr_type = 0x6;  /* Enable the interrupts 0x6 */ 
        enable = 1;
        rv  = bcm_plp_intr_enable_set(millenio, phy_info, intr_type, enable);
        if (rv != 0) {
            printf("bcm_plp_intr_enable_set failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_enable_set intr_type 0x%x enable = 0x%x\n",intr_type, enable);
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr get on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF;
        phy_info.if_side = BCM_LINE_SIDE;
        /* intr_type field is redundant for the bcm_plp_intr_enable_get API */
        rv  = bcm_plp_intr_enable_get(millenio, phy_info, intr_type, &enable);
        if (rv != 0) {
            printf("bcm_plp_intr_enable_get failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_enable_get enable = 0x%x\n",enable);
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr status clear on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF;
        phy_info.if_side = BCM_LINE_SIDE;
        intr_type = 0x6;
        rv  = bcm_plp_intr_status_clear(millenio, phy_info, intr_type);
        if (rv != 0) {
            printf("bcm_plp_intr_status_clear failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_status_clear intr_type 0x%x \n",intr_type);
    }

    /* NOTE: Generate the interrupt  on the chip with appropriate scenario. This step is not coded as part of this
     * reference app and user supposed to add appropriate scenario based on interrupt type selected during interrupt enable set */


    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr status get on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF;
        phy_info.if_side = BCM_LINE_SIDE;
        intr_type = 0x6;
        rv  = bcm_plp_intr_status_get(millenio, phy_info, intr_type, &enable);
        if (rv != 0) {
            printf("bcm_plp_intr_status_get failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_status_get intr_type 0x%x enable = 0x%x\n",intr_type, enable);
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr status clear on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF;
        phy_info.if_side = BCM_LINE_SIDE;
        intr_type = 0x6;
        rv  = bcm_plp_intr_status_clear(millenio, phy_info, intr_type);
        if (rv != 0) {
            printf("bcm_plp_intr_status_clear failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_status_clear intr_type 0x%x \n",intr_type);
    }

    /* Chip level interrupt disable sequence  */
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr get on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF;
        phy_info.if_side = BCM_LINE_SIDE;
        /* intr_type field is redundant for the bcm_plp_intr_enable_get API */
        rv  = bcm_plp_intr_enable_get(millenio, phy_info, intr_type, &enable);
        if (rv != 0) {
            printf("bcm_plp_intr_enable_get failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_enable_get enable = 0x%x\n", enable);
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr set on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF;
        phy_info.if_side = BCM_LINE_SIDE;
        intr_type = 0x2;  /* Disable the interrupts BCM_PLP_MILLENIO_INTR_TYPE_FW_FAIL*/ 
        enable = 0;
        rv  = bcm_plp_intr_enable_set(millenio, phy_info, intr_type, enable);
        if (rv != 0) {
            printf("bcm_plp_intr_enable_set failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_enable_set intr_type 0x%x enable = 0x%x\n",intr_type, enable);
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr get on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF;
        phy_info.if_side = BCM_LINE_SIDE;
        /* intr_type field is redundant for the bcm_plp_intr_enable_get API */
        rv  = bcm_plp_intr_enable_get(millenio, phy_info, intr_type, &enable);
        if (rv != 0) {
            printf("bcm_plp_intr_enable_get failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_enable_get enable = 0x%x\n", enable);
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr status clear on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF;
        phy_info.if_side = BCM_LINE_SIDE;
        intr_type = 0x4;
        rv  = bcm_plp_intr_status_clear(millenio, phy_info, intr_type);
        if (rv != 0) {
            printf("bcm_plp_intr_status_clear failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_status_clear intr_type 0x%x \n",intr_type);
    }

    /* NOTE: Generate the interrupt  on the chip with appropriate scenario. This step is not coded as part of this
     * reference app and user supposed to add appropriate scenario based on interrupt type selected during interrupt enable set */


    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr status get on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF;
        phy_info.if_side = BCM_LINE_SIDE;
        intr_type = 0x4;
        rv  = bcm_plp_intr_status_get(millenio, phy_info, intr_type, &enable);
        if (rv != 0) {
            printf("bcm_plp_intr_status_get failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_status_get intr_type 0x%x enable = 0x%x\n",intr_type, enable);
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr status clear on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF;
        phy_info.if_side = BCM_LINE_SIDE;
        intr_type = 0x4;
        rv  = bcm_plp_intr_status_clear(millenio, phy_info, intr_type);
        if (rv != 0) {
            printf("bcm_plp_intr_status_clear failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_status_clear intr_type 0x%x \n",intr_type);
    }

    /* Port interrupts enable sequence  */
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr get on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            /* intr_type field is redundant for the bcm_plp_intr_enable_get API */
            rv  = bcm_plp_intr_enable_get(millenio, phy_info, intr_type, &enable);
            if (rv != 0) {
                printf("bcm_plp_intr_enable_get failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_enable_get enable = 0x%x\n", enable);
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr set on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            intr_type = 0xE0E00;  /* Eable the interrupts 0xE0E00 */ 
            enable = 1;
            rv  = bcm_plp_intr_enable_set(millenio, phy_info, intr_type, enable);
            if (rv != 0) {
                printf("bcm_plp_intr_enable_set failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_enable_set intr_type 0x%x enable = 0x%x\n",intr_type, enable);
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr get on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            /* intr_type field is redundant for the bcm_plp_intr_enable_get API */
            rv  = bcm_plp_intr_enable_get(millenio, phy_info, intr_type, &enable);
            if (rv != 0) {
                printf("bcm_plp_intr_enable_get failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_enable_get enable = 0x%x\n", enable);
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr status clear on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            intr_type = 0xE0E00;
            rv  = bcm_plp_intr_status_clear(millenio, phy_info, intr_type);
            if (rv != 0) {
                printf("bcm_plp_intr_status_clear failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_status_clear intr_type 0x%x \n",intr_type);
        }
    }

    /* NOTE: Generate the interrupt  on the chip with appropriate scenario. This step is not coded as part of this
     * reference app and user supposed to add appropriate scenario based on interrupt type selected during interrupt enable set */


    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr status get on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            intr_type = 0xE0E00;
            rv  = bcm_plp_intr_status_get(millenio, phy_info, intr_type, &enable);
            if (rv != 0) {
                printf("bcm_plp_intr_status_get failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_status_get intr_type 0x%x enable = 0x%x\n",intr_type, enable);
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr status clear on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            intr_type = 0xE0E00;
            rv  = bcm_plp_intr_status_clear(millenio, phy_info, intr_type);
            if (rv != 0) {
                printf("bcm_plp_intr_status_clear failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_status_clear intr_type 0x%x \n",intr_type);
        }
    }


    /* Port interrupts disable sequence  */
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr get on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            /* intr_type field is redundant for the bcm_plp_intr_enable_get API */
            rv  = bcm_plp_intr_enable_get(millenio, phy_info, intr_type, &enable);
            if (rv != 0) {
                printf("bcm_plp_intr_enable_get failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_enable_get enable = 0x%x\n",enable);
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr set on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            /* Disable the interrupt types (BCM_PLP_MILLENIO_INTR_TYPE_INGRESS_FAULT | BCM_PLP_MILLENIO_INTR_TYPE_EGRESS_FAULT)  from previous configuration on the chip */
            intr_type = 0x20200;
            enable = 0;
            rv  = bcm_plp_intr_enable_set(millenio, phy_info, intr_type, enable);
            if (rv != 0) {
                printf("bcm_plp_intr_enable_set failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_enable_set intr_type 0x%x enable = 0x%x\n",intr_type, enable);
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr get on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            /* intr_type field is for redundant the bcm_plp_intr_enable_get API */
            rv  = bcm_plp_intr_enable_get(millenio, phy_info, intr_type, &enable);
            if (rv != 0) {
                printf("bcm_plp_intr_enable_get failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_enable_get enable = 0x%x\n", enable);
        }
    }
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr status clear on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            intr_type = 0xC0C00;
            rv  = bcm_plp_intr_status_clear(millenio, phy_info, intr_type);
            if (rv != 0) {
                printf("bcm_plp_intr_status_clear failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_status_clear intr_type 0x%x \n",intr_type);
        }
    }

    /* NOTE: Generate the interrupts on the chip with appropriate scenario. This step is not coded as part of this
     * reference app and user supposed to add appropriate scenario based on interrupt type selected during interrupt enable set */


    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr status get on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            intr_type = 0xC0C00;
            rv  = bcm_plp_intr_status_get(millenio, phy_info, intr_type, &enable);
            if (rv != 0) {
                printf("bcm_plp_intr_status_get failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_status_get intr_type 0x%x enable = 0x%x\n",intr_type, enable);
        }
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr status clear on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            intr_type = 0xC0C00;
            rv  = bcm_plp_intr_status_clear(millenio, phy_info, intr_type);
            if (rv != 0) {
                printf("bcm_plp_intr_status_clear failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_status_clear intr_type 0x%x \n",intr_type);
        }
    }

    /* Disable all chip and port interrupts */
    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr set on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        phy_info.lane_map = 0xFFFF;
        phy_info.if_side = BCM_LINE_SIDE;
        intr_type = 0x2F; /* Disbale including global interrupt pin */ 
        enable = 0;
        rv  = bcm_plp_intr_enable_set(millenio, phy_info, intr_type, enable);
        if (rv != 0) {
            printf("bcm_plp_intr_enable_set failed with rv:%d \n", rv);
            return rv;
        }
        printf("bcm_plp_intr_enable_set intr_type 0x%x enable = 0x%x\n",intr_type, enable);
    }

    for (phy_id = 0; phy_id < sizeof(phy_idx)/sizeof(phy_idx[0]); phy_id++) {
        phy_info.phy_addr = phy_idx[phy_id];
        printf("---------------------intr set on phy_id %d-------------------------------------------\n", phy_info.phy_addr);
        for (index = 0; index < sizeof(line_lane_map)/sizeof(line_lane_map[0]); index++) {
            phy_info.lane_map = line_lane_map[index];
            phy_info.if_side = BCM_LINE_SIDE;
            intr_type = 0xF0F00;
            enable = 0;
            rv  = bcm_plp_intr_enable_set(millenio, phy_info, intr_type, enable);
            if (rv != 0) {
                printf("bcm_plp_intr_enable_set failed with rv:%d \n", rv);
                return rv;
            }
            printf("bcm_plp_intr_enable_set intr_type 0x%x enable = 0x%x\n",intr_type, enable);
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
