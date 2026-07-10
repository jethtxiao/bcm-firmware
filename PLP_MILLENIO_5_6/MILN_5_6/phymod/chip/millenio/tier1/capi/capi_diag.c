/**
 *
 * @file    capi_diag.c
 * @author  Firmware Team
 * @date    02/01/2017
 * @version 0.2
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
#include "utils/hr_time.h"
#include "type_defns.h"
#include "access.h"
#include "millenio2_regs_public.h"
#include "millenio2_reg_addr_offset.h"
#include "millenio_memory_map.h"
#include "capi.h"
#include "capi_platform_adaptor.h"
#include "fw_diag.h"
#include "capi_diag.h"
#include "common_util.h"
#ifdef __linux
#include "../millenio_reg_access.h"
#endif

#define NUM_ARRAY_ELEMS(x)  (sizeof(x) / sizeof((x)[0]))

extern CAPI_DOUBLE plp_millenio_refclk[CAPI_REF_CLK_FRQ_MAX];
extern CAPI_DOUBLE plp_millenio_datarate[CAPI_LANE_DATA_RATE_MAX];
static char plp_millenio_port_func_mode_desc[CAPI_MODE_MAX][100] = {
    "",
    "MODE_400",
    "MODE_200",
    "MODE_100",
    "MODE_50G",
    "MODE_40G",
    "MODE_25G",
    "MODE_10G",
    "MODE_1G "
};
static char plp_millenio_port_fec_type_desc[CAPI_FEC_TYPE_MAX][100] = {
    "FEC_TYPE_PCS",
    "FEC_TYPE_FC_FEC",
    "FEC_TYPE_RS528",
    "FEC_TYPE_RS544",
    "FEC_TYPE_RS544_BRLNT",
    "FEC_TYPE_NA",
};

extern void plp_millenio_capi_util_get_lw_phy_info(capi_phy_info_t* capi_phy_info_ptr,
                                      phy_info_t*      phy_info_ptr,
                                      uint8_t          lane_index);
extern void plp_millenio_capi_util_get_client_phy_info(capi_phy_info_t* capi_phy_info_ptr,
                                   phy_info_t*      phy_info_ptr,
                                   uint8_t          lane_index);



return_result_t _plp_millenio_capi_dump_avs_status(capi_phy_info_t* phy_info_ptr, FILE* dump_handle);

static return_result_t plp_millenio_dump_register_values(capi_phy_info_t* phy_info_ptr, uint32_t regBase, uint32_t *regOffset, uint32_t regCount, FILE* dump_handle)
{
    uint32_t i, regValue;
    for (i = 0; i < regCount; i++) {
        ERR_HSIP(regValue = hsip_rd_reg_(phy_info_ptr, (regBase + regOffset[i])));
        fprintf(dump_handle, "{0x%08X, 0x%08X}, ", regBase + regOffset[i], regValue);
        if ((i % 8) == 7) fprintf(dump_handle, "\n");
    }
    fprintf(dump_handle, "};\n");

    return (RR_SUCCESS);
}

return_result_t _plp_millenio_capi_dump_registers(capi_phy_info_t* phy_info_ptr, FILE* dump_handle)
{
    uint32_t i;
    uint32_t regCount;
    uint32_t blackhawk_lane_reg_base[4] = { BLACKHAWL_LANE_REGS_CH0, BLACKHAWL_LANE_REGS_CH1, BLACKHAWL_LANE_REGS_CH2, BLACKHAWL_LANE_REGS_CH3 };
    uint32_t blackhawk_millenio_pll_amba_reg_base[2] = { BLACKHAWK_PLL_0, BLACKHAWK_PLL_0 };
    uint32_t top_pam_amba_reg_base[4] = { TOP_PAM_AMBA_CH0, TOP_PAM_AMBA_CH1, TOP_PAM_AMBA_CH2, TOP_PAM_AMBA_CH3 };
    uint32_t sys_clk_cntl_amba_reg_base[4] = { SYS_CLK_CNTL_REGS_CH0, SYS_CLK_CNTL_REGS_CH1, SYS_CLK_CNTL_REGS_CH2, SYS_CLK_CNTL_REGS_CH3 };
    uint16_t blk, max_bh_blocks;
    capi_chip_info_t chip_info;
    phy_info_t fw_phy;

    fprintf(dump_handle, "/* Millenio register dump: */\n");
    fprintf(dump_handle, "typedef struct {\n");
    fprintf(dump_handle, "    uint32_t addr;\n");
    fprintf(dump_handle, "    uint32_t value;\n");
    fprintf(dump_handle, "} register_dump;\n");

    max_bh_blocks = 2;
    if ((RR_SUCCESS == plp_millenio_capi_get_chip_info(phy_info_ptr, &chip_info)) && ((chip_info.chip_id == 0x81724) || (chip_info.chip_id == 0x81725))) {
        max_bh_blocks = MAX_BH_CORES;
    }

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT || phy_info_ptr->core_ip == CORE_IP_ALL) {
        regCount = NUM_ARRAY_ELEMS(plp_millenio_reg_offset_blackhawk_millenio_com_amba);
        fprintf(dump_handle, "const register_dump blackhawk_millenio_com_amba[%d] = {\n", regCount);
        plp_millenio_dump_register_values(phy_info_ptr,
            BLACKHAWK_COM,
            plp_millenio_reg_offset_blackhawk_millenio_com_amba,
            regCount,
            dump_handle);

        /* PLANNED: for all blocks. need blackhawk_millenio_pll_amba_reg_base for all blocks  */
        regCount = NUM_ARRAY_ELEMS(plp_millenio_reg_offset_blackhawk_millenio_pll_amba);
        for (i = 0; i < 2; i++) {
            fprintf(dump_handle, "const register_dump blackhawk_millenio_pll_amba_%d[%d] = {\n", i, regCount);
            plp_millenio_dump_register_values(phy_info_ptr,
                blackhawk_millenio_pll_amba_reg_base[i],
                plp_millenio_reg_offset_blackhawk_millenio_pll_amba,
                regCount,
                dump_handle);
        }

        regCount = NUM_ARRAY_ELEMS(plp_millenio_reg_offset_blackhawk_lane);

        
        for (blk = 0; blk < max_bh_blocks; blk++)
        {
#ifdef ENABLE_BH
            plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, (blk * 4));
#endif
            for (i = 0; i < MAX_LANES_PER_BLOCK; i++) {
                if (phy_info_ptr->lane_mask & (0x01 << i)) {
                    fprintf(dump_handle, "const register_dump blackhawk_lane_%d[%d] = {\n", i, regCount);
                    plp_millenio_dump_register_values(&fw_phy,
                            blackhawk_lane_reg_base[i],
                            plp_millenio_reg_offset_blackhawk_lane,
                            regCount,
                            dump_handle);
                }
            }
        }
    }


    if (phy_info_ptr->core_ip == CORE_IP_LW || phy_info_ptr->core_ip == CORE_IP_ALL) {
        regCount = NUM_ARRAY_ELEMS(plp_millenio_reg_offset_top_pam_amba);
        for (blk = 0; blk < max_bh_blocks; blk++)
        {
            plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &fw_phy, (blk * 4));
            for (i = 0; i < MAX_LANES_PER_BLOCK; i++) {
                if (phy_info_ptr->lane_mask & (0x01 << i)) {
                    fprintf(dump_handle, "const register_dump top_pam_amba_%d[%d] = {\n", i, regCount);
                    plp_millenio_dump_register_values(&fw_phy,
                            top_pam_amba_reg_base[i],
                            plp_millenio_reg_offset_top_pam_amba,
                            regCount,
                            dump_handle);
                }
            }
        }
    }

    /* PLANNED: millenio: sys_clk_cntl_amba for all lanes */
    if (phy_info_ptr->core_ip == CORE_IP_ALL) {
        regCount = NUM_ARRAY_ELEMS(plp_millenio_reg_offset_sys_clk_cntl_amba);
        for (i = 0; i < MAX_LANES_PER_BLOCK; i++) {
            if (phy_info_ptr->lane_mask & (0x01 << i)) {
                fprintf(dump_handle, "const register_dump sys_clk_cntl_amba_%d[%d] = {\n", i, regCount);
                plp_millenio_dump_register_values(phy_info_ptr,
                    sys_clk_cntl_amba_reg_base[i],
                    plp_millenio_reg_offset_sys_clk_cntl_amba,
                    regCount,
                    dump_handle);
            }
        }
    }
    return RR_SUCCESS;
}

return_result_t _plp_millenio_capi_dump_fw_profiles(capi_phy_info_t* phy_info_ptr, FILE* dump_handle)
{
#ifdef PLANNED
    uint32_t baseAddr, offset;    
    uint32_t dump_region_uuid, dump_region_size;   
    uint8_t i;
    uint32_t data;

    fprintf(dump_handle, "/* Millenio firmware profile dump: */\n");

    /* PLANNED: for millenio */
    baseAddr = FM_PROFILE_START_ADDRESS;            
    for (i = 0; i < 2; i++) {
        ERR_HSIP(dump_region_uuid = hsip_rd_reg_(phy_info_ptr, baseAddr));
        ERR_HSIP(dump_region_size = hsip_rd_reg_(phy_info_ptr, baseAddr + 4));

        if (dump_region_uuid != FM_PROFILE_UUID || dump_region_size > FM_PROFILE_MAX_SIZE) {
            fprintf(dump_handle, "/* firmware profile %d is corrupted, UUID=0x%8X, Size=%d */\n", i, dump_region_uuid, dump_region_size);
        }
        else {
            fprintf(dump_handle, "const unsigned int firmware_profile_%d[] = {\n", i);            
            for (offset = 0; offset < dump_region_size; offset += 4) {
                ERR_HSIP(data = hsip_rd_reg_(phy_info_ptr, (baseAddr + offset)));
                fprintf(dump_handle, "0x%08X, ", data);
                if ((offset % 32) == 28) fprintf(dump_handle, "\n");
            }
            fprintf(dump_handle, "};\n");
        }
        baseAddr += dump_region_size;

    }
#endif    
    return RR_SUCCESS;
}

return_result_t _plp_millenio_capi_dump_fw_traces(capi_phy_info_t* phy_info_ptr, FILE* dump_handle)
{
    uint8_t i;
        
    /*uint32_t time, status;*/
#ifdef ENABLE_TRIVIAL
    capi_voltage_status_info_t capi_voltage_status;
#endif
    uint32_t reg_val;
    /*return_result_t ret = RR_SUCCESS;*/
   
    fprintf(dump_handle, "/* Millenio firmware event trace dump: */\n");

    fprintf(dump_handle, "typedef struct {\n");
    fprintf(dump_handle, "    uint32_t time;\n");
    fprintf(dump_handle, "    uint32_t status;\n");
    fprintf(dump_handle, "} fw_event_trace;\n");


    phy_info_ptr->base_addr = 0;
    ERR_HSIP(reg_val = hsip_rd_reg_(phy_info_ptr, 0x5003c050));
    if((reg_val &0x1)==0x1) {
        for (i = 0; i < 6; i++){
            plp_millenio_delay_ms(2000);
            _plp_millenio_capi_dump_avs_status(phy_info_ptr, dump_handle);
#ifdef ENABLE_TRIVIAL
            ret = plp_millenio_capi_get_voltage_status(phy_info_ptr, &capi_voltage_status);
            fprintf(dump_handle,"plp_millenio_capi_get_voltage_status:%x, volatge%d\n", ret, capi_voltage_status.voltage);
#endif
        }

    }
#ifdef PLANNED
     for (i = 0; i < 2; i++) {
         fprintf(dump_handle, "const fw_event_trace avs_trace_%d[] = {\n", i); 
         for(j = 0; j < NUM_OF_TRACE_POINT_PER_GENERAL; j++){                     
            ERR_HSIP(time = hsip_rd_reg_(phy_info_ptr, (TRACE_BUFFER_BASE_GENERAL + (NUM_OF_TRACE_POINT_PER_GENERAL * 8 * i) + (j * 8))));
            ERR_HSIP(status = hsip_rd_reg_(phy_info_ptr, (TRACE_BUFFER_BASE_GENERAL + (NUM_OF_TRACE_POINT_PER_GENERAL * 8 * i) + (j * 8)+4)));
            fprintf(dump_handle, "{0x%08X, 0x%08X}, ", time, status);
            if ((j % 4) == 3) fprintf(dump_handle, "\n");
         }
         fprintf(dump_handle, "};\n");
     }

     for (i = 0; i < 4; i++) {
         fprintf(dump_handle, "const fw_event_trace ingress_trace_lane_%d[] = {\n", i);         
         for(j = 0; j < NUM_OF_TRACE_POINT_PER_LANE; j++){                     
            ERR_HSIP(time = hsip_rd_reg_(phy_info_ptr, (TRACE_BUFFER_BASE_INGRESS + (NUM_OF_TRACE_POINT_PER_LANE * 8 * i) + (j * 8))));
            ERR_HSIP(status = hsip_rd_reg_(phy_info_ptr, (TRACE_BUFFER_BASE_INGRESS + (NUM_OF_TRACE_POINT_PER_LANE * 8 * i) + (j * 8)+4)));
            fprintf(dump_handle, "{0x%08X, 0x%08X}, ", time, status);
            if ((j % 4) == 3) fprintf(dump_handle, "\n");
         }
         fprintf(dump_handle, "};\n");
     }

     for (i = 0; i < 4; i++) {
         fprintf(dump_handle, "const fw_event_trace egress_trace_lane_%d[] = {\n", i);         
         for(j = 0; j < NUM_OF_TRACE_POINT_PER_LANE; j++){                     
            ERR_HSIP(time = hsip_rd_reg_(phy_info_ptr, (TRACE_BUFFER_BASE_EGRESS + (NUM_OF_TRACE_POINT_PER_LANE * 8 * i) + (j * 8))));
            ERR_HSIP(status = hsip_rd_reg_(phy_info_ptr, (TRACE_BUFFER_BASE_EGRESS + (NUM_OF_TRACE_POINT_PER_LANE * 8 * i) + (j * 8)+4)));
            fprintf(dump_handle, "{0x%08X, 0x%08X}, ", time, status);
            if ((j % 4) == 3) fprintf(dump_handle, "\n");
         }
         fprintf(dump_handle, "};\n");
     }    
#endif
    return RR_SUCCESS;
}

return_result_t _plp_millenio_capi_dump_avs_status(capi_phy_info_t* phy_info_ptr, FILE* dump_handle)
{
    uint8_t i, j;    
    /*uint32_t time, status; */
    int __hsip_err; /* workaround */
   
    fprintf(dump_handle, "/* Millenio firmware AVS Status dump: */\n");

    fprintf(dump_handle, "****************************GENERAL TRACE BUFFER *************************\n");
    
    for( j=0; j<NUM_OF_TRACE_POINT_PER_GENERAL * 2; j++){
        fprintf(dump_handle,"time:%x: status:%x\n", 
               hsip_rd_reg_(phy_info_ptr, (TRACE_BUFFER_BASE_GENERAL-0x100  + (j * 8))),
               hsip_rd_reg_(phy_info_ptr, (TRACE_BUFFER_BASE_GENERAL-0x100  + (j * 8)+4))
               );
    }
         
    for (i=0; i< 2;i++){
         fprintf(dump_handle, "***************************instance:%d *************************\n", i);
         for( j=0; j<NUM_OF_TRACE_POINT_PER_GENERAL; j++){
             fprintf(dump_handle,"time:%x: status:%x\n", 
                 hsip_rd_reg_(phy_info_ptr, TRACE_BUFFER_BASE_GENERAL + (NUM_OF_TRACE_POINT_PER_GENERAL * 8 * i) + (j * 8)),
                 hsip_rd_reg_(phy_info_ptr, TRACE_BUFFER_BASE_GENERAL + (NUM_OF_TRACE_POINT_PER_GENERAL * 8 * i) + (j * 8)+4)
                 );
         }
    }
     for( j=0; j< 10; j++){
            fprintf(dump_handle,"Comm 0:%x, 1: %x, 2:%x\n", 
                 hsip_rd_reg_(phy_info_ptr, 0x4000A000),
                 hsip_rd_reg_(phy_info_ptr, 0x4000A004),
                 hsip_rd_reg_(phy_info_ptr, 0x4000A008));
                 
     }
     (void) __hsip_err;
    
    return RR_SUCCESS;
}

/**
 * @brief      plp_millenio_util_display_chip_config(capi_phy_info_t* phy_info_ptr)
 * @details    Displays chip configuration
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr : phy_info containing phy_id and core_ip
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_util_display_chip_config(capi_phy_info_t* phy_info_ptr)
{
    capi_config_info_t capi_cfg;
    uint8_t            port_idx;
    uint8_t            port = 0;
    uint16_t           lane_mask = 0;

    PRINT_ERR_RETURN(("\n"));
    PRINT_ERR_RETURN(("Chip config:\n"));
    for (port_idx=0; port_idx<MAX_PORT; port_idx++)
    {
        if (!(lane_mask & (1 << port_idx )))
        {
            plp_millenio_util_memset((void *)&capi_cfg, 0, sizeof(capi_config_info_t));

            capi_cfg.line_lane.lane_mask = 1<<port_idx;
            if(plp_millenio_capi_get_config(phy_info_ptr, &capi_cfg)==RR_SUCCESS ) {
                if( capi_cfg.func_mode){
                    lane_mask = capi_cfg.line_lane.lane_mask;
                    PRINT_ERR_RETURN(("PORT %d: %g %s %d Host: {%gG, %s, %s, 0x%x} Line: {%gG, %s, %s, 0x%x} \r\n",
                                        port,
                                        plp_millenio_refclk[capi_cfg.ref_clk],
                                        plp_millenio_port_func_mode_desc[capi_cfg.func_mode],
                                        capi_cfg.hitless_mux_mode,
                                        (plp_millenio_datarate[capi_cfg.host_lane.data_rate])/1000,
                                        plp_millenio_port_fec_type_desc[capi_cfg.host_lane.fec_type],
                                        capi_cfg.host_lane.modulation?"PAM4":"NRZ",
                                        capi_cfg.host_lane.lane_mask,
                                        (plp_millenio_datarate[capi_cfg.line_lane.data_rate])/1000,
                                        plp_millenio_port_fec_type_desc[capi_cfg.line_lane.fec_type],
                                        capi_cfg.line_lane.modulation?"PAM4":"NRZ",
                                        capi_cfg.line_lane.lane_mask
                                        ));
                    port++;
                }
            }
        }
    }

    return RR_SUCCESS;
}
