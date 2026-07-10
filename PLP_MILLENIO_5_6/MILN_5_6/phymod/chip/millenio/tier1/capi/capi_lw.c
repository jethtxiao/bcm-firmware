/**
 *
 * @file    capi_lw.c
 * @author  Firmware Team
 * @date    01/01/2018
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
#include "type_defns.h"
#include "millenio2_pp_regs_public.h"
#include "access.h"
#include "utils/hr_time.h"
#include "indirectmdio.h"
#include "capi.h"
#include "regs_common.h"
#include "utils/logger.h"
#include "chal_wrapper.h"
#include "chal_kp4_fec.h"
#include "capi_platform_adaptor.h"
#include "capi_cw_portmap.h"
#include "capi_port_mode.h"
#include "capi_cmd_intf.h"
#include "capi_kp4.h"
#include "capi_lw.h"
#include "capi_log.h"

#ifdef __cplusplus
    extern "C" {
#endif
extern capi_port_entry_t plp_millenio_ports[];
extern capi_rate_mode_t plp_millenio_port_rates[];
#ifdef __cplusplus
    }
#endif

typedef struct capi_pll_ratio_s{
    uint16_t div_int_ratio;
    uint32_t div_frac_ratio;
}capi_pll_ratio_t;


#define CMD_GAP_DELAY 10

extern return_result_t plp_millenio_get_port_status(capi_phy_info_t* phy_info_ptr, uint32_t pkg_id, uint8_t port_idx, octal_port_mode_status1_reg_t* pmode_st1, octal_port_mode_status2_reg_t* pmode_st2,octal_port_mode_status3_reg_t* pmode_st3, octal_port_mode_status4_reg_t* pmode_st4);
/*Define the binary=>gray code table*/
#ifdef GTEST
extern const uint8_t plp_millenio_gray_2_binary[32] = { 0x0, 0x1, 0x3, 0x2, 0x7, 0x6, 0x4, 0x5,
    0xf, 0xe, 0xc, 0xd, 0x8, 0x9, 0xb, 0xa,
    0x1f, 0x1e, 0x1c, 0x1d, 0x18, 0x19, 0x1b, 0x1a,
    0x10, 0x11, 0x13, 0x12, 0x17, 0x16, 0x14, 0x15 };
#else
const uint8_t plp_millenio_gray_2_binary[32] = { 0x0, 0x1, 0x3, 0x2, 0x7, 0x6, 0x4, 0x5,
    0xf, 0xe, 0xc, 0xd, 0x8, 0x9, 0xb, 0xa,
    0x1f, 0x1e, 0x1c, 0x1d, 0x18, 0x19, 0x1b, 0x1a,
    0x10, 0x11, 0x13, 0x12, 0x17, 0x16, 0x14, 0x15 };
#endif

#define binary_2_gray(bin_val) ((bin_val) ^ ((bin_val) >> 1))


const uint8_t plp_millenio_p_lane[4] = { 1, 0, 3, 2 };

const static uint8_t plp_millenio_lw_polarity[][2] = {{0x2A, 0x2A},  /*Pkg ID 81724*/
                                          {0xA9, 0x85},  /*Pkg ID 59850*/
                                          {0xA9, 0x85},  /*Pkg ID 81358*/
                                          {0x47, 0xAA},  /*Pkg ID 81181*/
                                          {0xA9, 0x02},  /*Pkg ID 81356, die0 */
                                          {0xAA, 0x14},  /*Pkg ID 81356, die1 */
                                          {0xd0, 0xAA},  /*Pkg ID 81182 */
                                          {0x00, 0x00}};  /*Pkg ID otherwise*/

void plp_millenio_capi_util_get_lw_phy_info(capi_phy_info_t* capi_phy_info_ptr,
                               phy_info_t*      phy_info_ptr,
                               uint8_t          lane_index)
{
    memcpy(phy_info_ptr, capi_phy_info_ptr, sizeof(phy_info_t));

    phy_info_ptr->phy_id   += plp_millenio_capi_util_get_prtad(capi_phy_info_ptr, CORE_IP_LW, lane_index);
    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_top_pam(lane_index);
    phy_info_ptr->lane_mask = 1<<lane_index;

}

static return_result_t plp_millenio_lw_set_disable_command(capi_phy_info_t* phy_info_ptr, lw_rx_tx_t lw_rx_tx, bool disable_enable, uint8_t lane_id)
{
    return_result_t ret;
    capi_phy_info_t lw_phy;

    plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_id);


    if (lw_rx_tx == LW_RX)
        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_RX_DISABLE, disable_enable);
    else if (lw_rx_tx == LW_TX)
        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_DISABLE, disable_enable);

    ret = plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 1<<lane_id, MODE_CHG_CMD_SET_LINE_MODE);
    return ret;
}


/**
 * @brief       plp_millenio_get_port_entry_from_enum(config_mode_st_t* config_info_ptr, capi_port_entry_t** capi_get_port_entry)
 * @details       This API is used to get the port mode entry
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  
 * 
 * @return       returns the performance result of the called methode/function
 */
return_stat_t plp_millenio_get_port_entry_from_enum(config_mode_st_t* config_info_ptr, capi_port_entry_t* capi_get_port_entry)
{
    int i;
    
    return_stat_t ret_code = PORT_NO_MATCH;

   
           
    /* this function receives the config_info_ptr from EPDM layer or cAPI user
     and then returns the matching port_entry found based on LUT with the incoming config_info_ptr 
    after finding a match, the LUT entry retrieved is modified for FEC config related fields like term_regen and fec_type
    */
    /* PLANNED the CAPI_MODULATION_PAM4,... is different from present enum type CW_MOD_PAM4,CW_MOD_NR. Need to change this */
    /* PLANNED the CAPI_FEC_TYPE_NA,... is different from present enum type CW_FEC_NA,CW_FEC_RS544,... Need to change this */

    for (i=0; i < plp_millenio_capi_port_total_entries; i++)
    {
        if ((plp_millenio_ports[i].port_type == config_info_ptr->pmode_st1.fields.port_mode_enum))
        {            
            memcpy(capi_get_port_entry, &plp_millenio_ports[i], sizeof(capi_port_entry_t));
            break;
            /*dprintf("\n Chip port mode find entry %d \r\n", i); */
        }
    }
    if(config_info_ptr->pmode_st1.fields.rate_mode != 0){
            for(i=0; i < plp_millenio_capi_port_total_rate_entries;i++){
                if(plp_millenio_port_rates[i].port_type == config_info_ptr->pmode_st1.fields.port_mode_enum && 
                    plp_millenio_port_rates[i].rate_mode == config_info_ptr->pmode_st1.fields.rate_mode){

                    /* copy the rate overrides to the port entry */
                    capi_get_port_entry->rate_mode = plp_millenio_port_rates[i].rate_mode;
                    capi_get_port_entry->host_cfg.data_rate = plp_millenio_port_rates[i].bh_rate.data_rate;
                    capi_get_port_entry->host_cfg.modulation = plp_millenio_port_rates[i].bh_rate.modulation;
                    capi_get_port_entry->host_cfg.osr = plp_millenio_port_rates[i].bh_rate.osr;
                    capi_get_port_entry->host_cfg.pll_ratio = plp_millenio_port_rates[i].bh_rate.pll_ratio;
                    capi_get_port_entry->line_cfg.data_rate = plp_millenio_port_rates[i].lw_rate.data_rate;
                    capi_get_port_entry->line_cfg.modulation = plp_millenio_port_rates[i].lw_rate.modulation;
                    capi_get_port_entry->line_cfg.osr = plp_millenio_port_rates[i].lw_rate.osr;
                    capi_get_port_entry->line_cfg.pll_ratio = plp_millenio_port_rates[i].lw_rate.pll_ratio;
                    
                   ret_code = PORT_MATCH_FOUND;
                   break;
                }
        }
    } else {
        ret_code = PORT_MATCH_FOUND;
    }
    capi_get_port_entry->line_cfg.lane_mask = config_info_ptr->pmode_st4.fields.line_lane_mask;
    capi_get_port_entry->host_cfg.lane_mask = config_info_ptr->pmode_st3.fields.host_lane_mask;
    return ret_code;
}



return_result_t plp_millenio_lw_get_port_entry(capi_phy_info_t *capi_phy_info_ptr, uint8_t lane_mask, capi_port_entry_t* capi_get_port_entry)
{
    uint8_t port_idx;
    capi_phy_info_t capi_phy_info;
#ifdef MILLENIO_LW_ONLY
    uint8_t port_st_phy=0;
#endif
    uint32_t pkg_id;
    return_result_t ret = RR_SUCCESS;
    config_mode_st_t port_mode;
    octal_port_mode_status1_reg_t port_cfg1_ptr;
    octal_port_mode_status2_reg_t port_cfg2_ptr; 
    octal_port_mode_status3_reg_t port_cfg3_ptr;
    octal_port_mode_status4_reg_t port_cfg4_ptr;

    memset((void *)&capi_phy_info, 0, sizeof(capi_phy_info_t));
    memcpy((void *)&capi_phy_info, capi_phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy_info.core_ip = CORE_IP_LW;
    capi_phy_info.base_addr = OCTAL_TOP_REGS;

    capi_phy_info.phy_id = capi_phy_info_ptr->phy_id;

    pkg_id = plp_millenio_util_get_package_id(&capi_phy_info);
#ifdef MILLENIO_LW_ONLY
    if(pkg_id==0x81724)
        port_st_phy = 2;
    else 
        port_st_phy = 1;
#endif

    for (port_idx = 0; port_idx < MAX_PORT; port_idx++) {
        if (lane_mask & (0x01 << port_idx)) {
#ifndef MILLENIO_LW_ONLY
            plp_millenio_get_port_status(capi_phy_info_ptr, pkg_id, port_idx, &port_cfg1_ptr, &port_cfg2_ptr, &port_cfg3_ptr, &port_cfg4_ptr);
            port_mode.pmode_st1.words =  port_cfg1_ptr.words;
            port_mode.pmode_st2.words =  port_cfg2_ptr.words;
            port_mode.pmode_st3.words =  port_cfg3_ptr.words;
            port_mode.pmode_st4.words =  port_cfg4_ptr.words;
#else
            capi_phy_info.phy_id = port_st_phy;
            capi_phy_info.base_addr = OCTAL_TOP_REGS;
            ERR_HSIP(port_mode_st1.words = (uint16_t)hsip_rd_reg_(&capi_phy_info, OCTAL_PORT_MODE_CONFIG_1_REG_0));

#endif
            if(port_mode.pmode_st1.fields.port_vld) {
                if(plp_millenio_get_port_entry_from_enum(&port_mode, capi_get_port_entry)!=PORT_MATCH_FOUND){
                    CAPI_LOG_ERROR("Wrong get port entry  \r\n");
                    return ret;
                }
                return RR_SUCCESS;
            }
            break;
        }
    }
    return RR_ERROR;
}
/**
 * @brief       plp_millenio_lw_set_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr)
 * @details     This API is used to set the polarity configuration 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  polarity_info_ptr: this pointer carries the necessary information to set polarity
 * 
 * @return       returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr)
{
    uint16_t        rd_reg = 0;
    uint8_t         lane_index, lw_polarity_idx, polarity_dft;
    return_result_t return_result = RR_SUCCESS;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy;
    capi_phy_info_t capi_phy;
    uint32_t        pkg_id;
    uint32_t reg_lane_cfg_status;
    
    memset((void *)&capi_phy, 0, sizeof(capi_phy_info_t));
    memcpy((void *)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.base_addr = OCTAL_TOP_REGS;
    capi_phy.phy_id = phy_info_ptr->phy_id;
    pkg_id = plp_millenio_util_get_package_id(&capi_phy);

    if( pkg_id == 0x81724)
       lw_polarity_idx = 0; 
    else if(pkg_id == 0x59850)
       lw_polarity_idx = 1;
    else if(pkg_id == 0x81358)
       lw_polarity_idx = 2;
    else if(pkg_id == 0x81181)
       lw_polarity_idx = 3;
    else if(pkg_id == 0x81356)
       if (capi_phy.phy_id & 0x2) /* die-1 */
           lw_polarity_idx = 5;
       else
           lw_polarity_idx = 4; /* die-0 */
    else if(pkg_id == 0x81182)
       lw_polarity_idx = 6;
    else
       lw_polarity_idx = 7;
    
   
    CAPI_LOG_INFO("plp_millenio_lw_set_polarity: lane 0x%x dir %d polarity %d\n", phy_info_ptr->lane_mask,
        polarity_info_ptr->direction, polarity_info_ptr->polarity);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip != CORE_IP_CLIENT) /*  LW and Both */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &fw_phy, lane_index);

                if (polarity_info_ptr->direction == DIR_EGRESS || polarity_info_ptr->direction == DIR_BOTH) {
                    /*get default package TX polarity setting*/
                    polarity_dft = (plp_millenio_lw_polarity[lw_polarity_idx][1]&(1<<lane_index))?1:0;
                    ERR_HSIP(rd_reg = hsip_rd_field_(&fw_phy, TLB_TX_PAM_TLB_TX_MISC_CONFIG, TX_PMD_DP_INVERT));

                    switch (polarity_info_ptr->polarity ) {
                    case POLARITY_SWAP:
                        hsip_wr_field_(&fw_phy, TLB_TX_PAM_TLB_TX_MISC_CONFIG, TX_PMD_DP_INVERT, (rd_reg^1));
                    break;
                    case POLARITY_NOT_INVERT:
                        hsip_wr_field_(&fw_phy, TLB_TX_PAM_TLB_TX_MISC_CONFIG, TX_PMD_DP_INVERT, polarity_dft);
                    break;
                    case POLARITY_INVERT:
                        hsip_wr_field_(&fw_phy, TLB_TX_PAM_TLB_TX_MISC_CONFIG, TX_PMD_DP_INVERT, (polarity_dft^1));
                    break;
                    default:
                        break;
                    }
                }
                if (polarity_info_ptr->direction == DIR_INGRESS || polarity_info_ptr->direction == DIR_BOTH) {
                    /*get default package RX polarity setting*/
                    polarity_dft = (plp_millenio_lw_polarity[lw_polarity_idx][0]&(1<<lane_index))?1:0;
                    rd_reg = plp_millenio_capi_lw_get_rx_polarity(&fw_phy);
                    
                    switch (polarity_info_ptr->polarity ) {
                    case POLARITY_SWAP:
                        plp_millenio_capi_lw_set_rx_polarity(&fw_phy, (rd_reg^1));
                    break;
                    case POLARITY_NOT_INVERT:
                        plp_millenio_capi_lw_set_rx_polarity(&fw_phy,  polarity_dft);
                    break;
                    case POLARITY_INVERT:
                        plp_millenio_capi_lw_set_rx_polarity(&fw_phy,  (polarity_dft^1));
                    break;
                    default:
                        break;
                    }
                    /* if lane is in idle (no port was configured), then cAPI return
                     * else, cAPI send RX_disable and RX_enable command to firmware */
                    capi_phy.base_addr = OCTAL_TOP_REGS+(lane_index<<2);
                    capi_phy.phy_id = phy_info_ptr->phy_id;
                    ERR_HSIP(reg_lane_cfg_status = hsip_rd_field_(&capi_phy, INTF_LWTOCW_COMMANDSTATUS_LANE0, LANE_CFG_STATUS));
                    if (reg_lane_cfg_status!=INTF_LANE_ST_IDLE)
                    {
                        return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, true, lane_index);
                        if (return_result == RR_SUCCESS) {
                            plp_millenio_delay_ms(CMD_GAP_DELAY);
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, false, lane_index);
                        }
                    }
                }
            } /*core_ip*/
        } /*if lane_mask*/
    } /*for lane_idx loop*/

    return (return_result);
}

/**
 * @brief       plp_millenio_lw_get_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* config_info_ptr)
 * @details       This API is used to get the configuration information
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] polarity_info_ptr: this pointer return polarity information
 * 
 * @return       returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr)
{
    uint8_t lane_index,lw_polarity_idx,  polarity_dft;
    return_result_t err = RR_SUCCESS;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      lw_phy;
    capi_phy_info_t capi_phy;
    uint32_t        pkg_id;
    
    memset((void *)&capi_phy, 0, sizeof(capi_phy_info_t));
    memcpy((void *)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.base_addr = OCTAL_TOP_REGS;
    capi_phy.phy_id = phy_info_ptr->phy_id;
    pkg_id = plp_millenio_util_get_package_id(&capi_phy);

    if( pkg_id == 0x81724)
       lw_polarity_idx = 0; 
    else if(pkg_id == 0x59850)
       lw_polarity_idx = 1;
    else if(pkg_id == 0x81358)
       lw_polarity_idx = 2;
    else if(pkg_id == 0x81181)
       lw_polarity_idx = 3;
    else if(pkg_id == 0x81356)
       if (capi_phy.phy_id & 0x2) /* die-1 */
           lw_polarity_idx = 5;
       else
           lw_polarity_idx = 4; /* die-0 */
    else if(pkg_id == 0x81182)
       lw_polarity_idx = 6;
    else 
       lw_polarity_idx = 7;
       

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) /*  LW side */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                if (polarity_info_ptr->direction == DIR_EGRESS) {
                    polarity_dft = (plp_millenio_lw_polarity[lw_polarity_idx][1]&(1<<lane_index))?1:0;
                    ERR_HSIP(polarity_info_ptr->polarity = (capi_polarity_t)(hsip_rd_field_(&lw_phy, TLB_TX_PAM_TLB_TX_MISC_CONFIG, TX_PMD_DP_INVERT)^polarity_dft));
                } else if (polarity_info_ptr->direction == DIR_INGRESS) {
                    polarity_dft = (plp_millenio_lw_polarity[lw_polarity_idx][0]&(1<<lane_index))?1:0;
                    polarity_info_ptr->polarity = (capi_polarity_t)(plp_millenio_capi_lw_get_rx_polarity(&lw_phy)^polarity_dft);
                } else {
                    err = RR_ERROR_WRONG_INPUT_VALUE;
                }
                return (err);
            } else {
                err = RR_ERROR_WRONG_INPUT_VALUE;
            }
            return (err);
        }
    }
    return (RR_ERROR_WRONG_INPUT_VALUE);
}


/**
 * @brief      plp_millenio_lw_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
 * @details    This API is used to turn, turn off and toggle the power switch
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  capi_phy_power_ptr: this pointer carries the necessary information to turn on and turn on the power switch
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_SUCCESS;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

            switch (capi_phy_power_ptr->rx) {
            case CAPI_SWITCH_OFF:

                return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, true, lane_index);

                if (return_result != RR_SUCCESS)
                    return return_result;

                if (phy_info_ptr->core_ip == CORE_IP_LW)
                    plp_millenio_chal_lw_rx_pwr_disable_wrapper(&lw_phy, true);


                break;

            case CAPI_SWITCH_ON:
                if (phy_info_ptr->core_ip == CORE_IP_LW)
                    return_result = plp_millenio_chal_lw_rx_pwr_disable_wrapper(&lw_phy, false);


                return_result |= plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, false, lane_index);

                break;

            case CAPI_SWITCH_TOGGLE:

                return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, true, lane_index);

                if (return_result == RR_SUCCESS) {

                    if (phy_info_ptr->core_ip == CORE_IP_LW) {
                        return_result |= plp_millenio_chal_lw_rx_pwr_disable_wrapper(&lw_phy, true);
                        plp_millenio_delay_ms(CMD_GAP_DELAY);
                        return_result |= plp_millenio_chal_lw_rx_pwr_disable_wrapper(&lw_phy, false);
                    }

                    return_result |= plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, false, lane_index);
                }

                break;

            case CAPI_SWITCH_NONE:
                return_result = RR_SUCCESS;
                break;
            default:
                break;
            }

            switch (capi_phy_power_ptr->tx) {
            case CAPI_SWITCH_OFF:
                return_result =  plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, true, lane_index);

                if (return_result != RR_SUCCESS)
                    return return_result;

                if (phy_info_ptr->core_ip == CORE_IP_LW)
                    plp_millenio_chal_lw_tx_pwr_disable_wrapper(&lw_phy, true);

                break;

            case CAPI_SWITCH_ON:
                if (phy_info_ptr->core_ip == CORE_IP_LW)
                    return_result = plp_millenio_chal_lw_tx_pwr_disable_wrapper(&lw_phy, false);
                
                if (return_result != RR_SUCCESS)
                    return return_result;

                return_result |= plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, false, lane_index);

                break;

            case CAPI_SWITCH_TOGGLE:

                return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, true, lane_index);

                if (return_result == RR_SUCCESS) {

                    if (phy_info_ptr->core_ip == CORE_IP_LW) {
                        plp_millenio_chal_lw_tx_pwr_disable_wrapper(&lw_phy, true);
                        plp_millenio_delay_ms(CMD_GAP_DELAY);
                        plp_millenio_chal_lw_tx_pwr_disable_wrapper(&lw_phy, false);
                    }

                    return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, false, lane_index);
                }

                break;

            case CAPI_SWITCH_NONE:
                return_result = RR_SUCCESS;
                break;
            default:
                break;
            }
        }
    }
    return (return_result);
}

/**
 * @brief      plp_millenio_lw_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr);
 * @details    This API is used to get the configuration information
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] capi_phy_power_ptr: this pointer return status of powr switch
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
{
    uint8_t lane_index;
    uint16_t tx_enable;
    uint16_t rx_enable;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                ERR_HSIP(rx_enable = !hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_RX_DISABLE));
                ERR_HSIP(tx_enable = !hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_DISABLE));

            } else {
                return (RR_ERROR);
            }

            capi_phy_power_ptr->rx = (capi_switch_t)rx_enable;
            capi_phy_power_ptr->tx = (capi_switch_t)tx_enable;
            return (RR_SUCCESS);
        }
    }
    return (RR_ERROR);
}

/**
 * @brief      plp_millenio_lw_set_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
 * @details    This API is used to set the loopback mode
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  loopback_ptr: this pointer carries the necessary information to set the loopback mode
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_SUCCESS;
    /*capi_lane_status_t capi_lane_st;
    common_lane_status_reg_t lane_status_reg;*/
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            
            if (phy_info_ptr->core_ip == CORE_IP_LW) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                if (loopback_ptr->mode == CAPI_GLOBAL_PMD_LOOPBACK_MODE) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_GLOOP, loopback_ptr->enable);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return (return_result);
                } else if (loopback_ptr->mode == CAPI_REMOTE_PMD_LOOPBACK_MODE) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_RLOOP, loopback_ptr->enable);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return (return_result);
                } else {
                    return (RR_ERROR_FEATURE_NOT_SUPPORTED);
                }
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (RR_SUCCESS);
}

/**
 * @brief      plp_millenio_lw_get_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
 * @details    This API is used to get the loopback mode <BR>
 *             Note: This function support either Line Side or Client side <BR>
 *                   This funcion only support single-lane operation. <BR>
 *                   If multi-lane mask is passed in, then first valid lane status will be returned. <BR>
 *             when core_ip is CORE_IP_LW, the "mode" value is: <BR>
 *             CAPI_GLOBAL_PMD_LOOPBACK_MODE: digital global loopback from Line side transmitter to receiver <BR>
 *             CAPI_REMOTE_PMD_LOOPBACK_MODE: digital remote loopback from line side receiver to transmitter <BR>
 *             when core_ip is CORE_IP_CLIENT, the "mode" value is: <BR>
 *             CAPI_SYSTEM_GLOBAL_PMD_LOOPBACK_MODE: digital global loopback from System side transmitter to receiver <BR>
 *             CAPI_SYSTEM_REMOTE_PMD_LOOPBACK_MODE: digital remote loopback from System side receiver to transmitter <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] loopback_ptr: this pointer return loopback mode
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;
    uint32_t reg_glpbk_clk_en;
    uint32_t reg_glpbk_rst;
    uint32_t reg_glpbk_en;
    uint32_t reg_glpbk_rst_gbox ;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                if (loopback_ptr->mode == CAPI_GLOBAL_PMD_LOOPBACK_MODE) /* Read LW global loop */
                {
                    ERR_HSIP(reg_glpbk_clk_en = hsip_rd_field_(&lw_phy, TX_TX_CLOCK_CONTROL, TXG_GLPBK_CLK_EN));
                    ERR_HSIP(reg_glpbk_rst  = hsip_rd_field_(&lw_phy, TX_TX_RESET_CONTROL, TXG_GLPBK_RST));
                    ERR_HSIP(reg_glpbk_en = hsip_rd_field_(&lw_phy, TX_GLPBK_FIFO_CTRL, GLPBK_EN));
                    ERR_HSIP(reg_glpbk_rst_gbox = hsip_rd_field_(&lw_phy, TX_GLPBK_FIFO_CTRL, GLPBK_RST_GBOX));
                    if (reg_glpbk_clk_en && (reg_glpbk_rst == 0) &&
                        reg_glpbk_en && (reg_glpbk_rst_gbox == 0)) {
                        loopback_ptr->enable = 1;
                    } else {
                        loopback_ptr->enable = 0;
                    }
                } else if (loopback_ptr->mode == CAPI_REMOTE_PMD_LOOPBACK_MODE) /* Read LW remote LOOP */
                {
                    ERR_HSIP(loopback_ptr->enable = (hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_RLOOP) && hsip_rd_field_(&lw_phy, TX_PI_PAM_TX_PI_CONTROL_5, TX_PI_REPEATER_MODE_EN)==0));
                } else /* Rest are not supported */
                {
                    return (RR_ERROR_FEATURE_NOT_SUPPORTED);
                }
            }
        }
    }

    return (RR_SUCCESS);
}

/**
 * @brief      plp_millenio_lw_get_lane_status_info(capi_phy_info_t* phy_info_ptr, capi_lane_status_info_t* lane_status_info_ptr)
 * @details    This API is used to get the lane status information
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] lane_status_info_ptr: this pointer return lane status information, refer to capi_lane_status_info_t
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_lane_status_info(capi_phy_info_t* phy_info_ptr, capi_lane_status_info_t* lane_status_info_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_SUCCESS;
    common_lane_status_reg_t lane_status_reg;
    capi_lane_status_t capi_lane_st;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) /* LW side process */
            {
                return_result = plp_millenio_capi_send_fw_lane_command(phy_info_ptr,
                    lane_index,
                    CAPI_LANE_CMD_READ_STATUS_LINE_LANE,
                    &lane_status_reg);
                capi_lane_st.bytes = (uint8_t)lane_status_reg.fields.status_return;

                CAPI_LOG_INFO("\n LW:plp_millenio_capi_get_lane_status_info: 0x%x -- 0x%x result %d \n", lane_status_reg.words, capi_lane_st.bytes, capi_lane_st.lw.cdrlock);
                lane_status_info_ptr->line_lock = (capi_line_lock_t)(capi_lane_st.lw.cdrlock & capi_lane_st.lw.tx_ready);
                lane_status_info_ptr->error_code = (uint16_t)lane_status_reg.fields.error_code;
                lane_status_info_ptr->cdr_lock = (capi_cdr_lock_t)capi_lane_st.lw.cdrlock;
                lane_status_info_ptr->los = (capi_los_t)capi_lane_st.lw.los;
                lane_status_info_ptr->pll_lock = (capi_pll_lock_t)capi_lane_st.lw.plllock;
                lane_status_info_ptr->side.lw.linktrn_err_code = (capi_lnktrn_err_t)capi_lane_st.lw.linktrn_err;
                lane_status_info_ptr->side.lw.linktrn_done = (capi_linktrn_done_t)capi_lane_st.lw.linktrn_done;
                lane_status_info_ptr->side.lw.adc_sig_clipping = (capi_adc_sig_clipping_t)capi_lane_st.lw.adcclip;
            } else {
                return_result = RR_ERROR_WRONG_INPUT_VALUE;
            }
        }
    }

    return (return_result);
}

/**
 * @brief      plp_millenio_lw_get_pmd_info(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
 * @details    This API is used to get the PMD information
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] pmd_info_ptr: this pointer return PMD information
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_pmd_info(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
{
    uint8_t lane_index;
    capi_lane_status_t lane_st;
    common_lane_status_reg_t lane_status_reg;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;
    return_result_t return_result = RR_SUCCESS;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                return_result = plp_millenio_capi_send_fw_lane_command(phy_info_ptr, lane_index, MODE_CHG_CMD_READ_STATUS_LINE_LANE, &lane_status_reg);
                if (return_result == RR_SUCCESS) {
                    plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                    lane_st.bytes = (uint8_t)lane_status_reg.fields.status_return;
                    pmd_info_ptr->cdr_lock = lane_st.lw.cdrlock;
                    pmd_info_ptr->pll_lock = lane_st.lw.plllock;
                    pmd_info_ptr->los = lane_st.lw.los;
                    ERR_HSIP(pmd_info_ptr->tx_squelch = hsip_rd_field_(&lw_phy, TX_FED_PAM_TXFIR_MISC_STATUS0, TX_ELEC_IDLE_STATUS) |
                                               hsip_rd_field_(&lw_phy, TX_FED_PAM_TXFIR_MISC_STATUS0, TX_DISABLE_STATUS));
                }
                return (return_result);
            }
            break;
        }
    }

    return (RR_ERROR_WRONG_INPUT_VALUE);
}


/**
 * @brief      plp_millenio_lw_set_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr)
 * @details    This API is used to 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  tx_info_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr)
{
    uint8_t lane_index;
    int16_t th_p = 168, th_n = -168, txfir_sum=0;
    capi_port_entry_t *tport_ptr;
    capi_port_entry_t tport;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;
    capi_tx_info_t tx_info_get={0};
    uint8_t user_ovrd;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                /* LW side process support: pre2, pre1, main, post1, post2, post3 */

                return_result = plp_millenio_lw_get_port_entry(phy_info_ptr, (1<<(lane_index)), &tport);
                if(return_result!=RR_SUCCESS) {
                    CAPI_LOG_ERROR("LW failed to get valid port mode infor %d\r\n", lane_index);
                    return return_result;
                }
                tport_ptr = &tport;
                if (tport_ptr->line_cfg.modulation) {
                    th_p = 168;
                    th_n = -168;
                } else {
                    th_p = 127;
                    th_n = -127;
                }
                txfir_sum = abs(tx_info_ptr->pre2)+abs(tx_info_ptr->pre1)+abs(tx_info_ptr->main)+abs(tx_info_ptr->post1)+abs(tx_info_ptr->post2)+abs(tx_info_ptr->post3);

                /*validate setting parameter*/
                if (tx_info_ptr->pre2 < th_n || tx_info_ptr->pre2 > th_p || tx_info_ptr->pre1 < th_n || tx_info_ptr->pre1 > th_p || tx_info_ptr->main < th_n || tx_info_ptr->main > th_p || tx_info_ptr->post1 < th_n || tx_info_ptr->post1 > th_p || tx_info_ptr->post2 < th_n || tx_info_ptr->post2 > th_p || tx_info_ptr->post3 < th_n || tx_info_ptr->post3 > th_p
                    || txfir_sum>th_p || tx_info_ptr->tx_precode>CAPI_LW_INDEP_TX_PRECODE_ON ||
                    tx_info_ptr->tx_graycode>1 || tx_info_ptr->tx_optical_override>1 ) {
                    CAPI_LOG_ERROR("LW wrong rx value pre2 %d pre1 %d main %d post1 %d post2 %d post3 %d tx_precode %d \r\n",
                        tx_info_ptr->pre2, tx_info_ptr->pre1, tx_info_ptr->main,
                        tx_info_ptr->post1, tx_info_ptr->post2, tx_info_ptr->post3, tx_info_ptr->tx_precode);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                memset((void *)&tx_info_get, 0, sizeof(capi_tx_info_t));
                ERR_HSIP(tx_info_get.tx_precode = (capi_lw_tx_precode_indep_t)hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_PRECODE_INDEP));
                if(tx_info_get.tx_precode!=tx_info_ptr->tx_precode) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_PRECODE_INDEP, tx_info_ptr->tx_precode);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                ERR_HSIP(tx_info_get.tx_graycode = (uint8_t)hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_GRAYCODE));
                if(tx_info_get.tx_graycode!=tx_info_ptr->tx_graycode) {
                 hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_GRAYCODE, tx_info_ptr->tx_graycode);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                ERR_HSIP(tx_info_get.pre2 = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL0, 8, 0));
                ERR_HSIP(tx_info_get.pre1 = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL1, 8, 0));
                ERR_HSIP(tx_info_get.main = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL2, 8, 0));
                ERR_HSIP(tx_info_get.post1 = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL3, 8, 0));
                ERR_HSIP(tx_info_get.post2 = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL4, 8, 0));
                ERR_HSIP(tx_info_get.post3 = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL5, 8, 0));
                if(tx_info_get.pre2!=tx_info_ptr->pre2 || tx_info_get.pre1!=tx_info_ptr->pre1 || tx_info_get.main!=tx_info_ptr->main ||
                    tx_info_get.post1!=tx_info_ptr->post1 || tx_info_get.post2!=tx_info_ptr->post2 || tx_info_get.post3!=tx_info_ptr->post3){
                    ERR_HSIP(user_ovrd = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_USER_OVERRIDE));
                    if(user_ovrd==0) {
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_USER_OVERRIDE, 1);
                        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                        if (return_result != RR_SUCCESS)
                            return return_result;
                    }
                    if(tx_info_get.pre2!=tx_info_ptr->pre2)
                        hsip_wr_field_(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL0, TXFIR_TAP0_COEFF, tx_info_ptr->pre2);
                    hsip_wr_field_(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL1, TXFIR_TAP1_COEFF, tx_info_ptr->pre1);
                    hsip_wr_field_(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL2, TXFIR_TAP2_COEFF, tx_info_ptr->main);
                    hsip_wr_field_(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL3, TXFIR_TAP3_COEFF, tx_info_ptr->post1);
                    hsip_wr_field_(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL4, TXFIR_TAP4_COEFF, tx_info_ptr->post2);
                    hsip_wr_field_(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL5, TXFIR_TAP5_COEFF, tx_info_ptr->post3);

                    hsip_wr_field_(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL0, TXFIR_TAP_LOAD, 0x1);
                    hsip_wr_field_(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL0, TXFIR_TAP_LOAD, 0x0);
                }

                /*module customer request: LW_OPTICAL_USER_OVERRIDE*/
                ERR_HSIP(tx_info_get.tx_optical_override = (uint8_t)hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_OPTICAL_USER_OVERRIDE));
                if(tx_info_get.tx_optical_override!=tx_info_ptr->tx_optical_override) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_OPTICAL_USER_OVERRIDE, tx_info_ptr->tx_optical_override);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS){
                       return return_result;
                    }
                }
                return_result = RR_SUCCESS;
            }
        }
    }

    return (return_result);
}

/**
 * @brief      plp_millenio_lw_get_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr)
 * @details    This API is used to 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] tx_info_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;

    for (lane_index = 0; lane_index <max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                /* LW side process support: pre2, pre1, main, post1, post2, post3 */

                ERR_HSIP(tx_info_ptr->pre2 = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL0, 8, 0));
                ERR_HSIP(tx_info_ptr->pre1 = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL1, 8, 0));
                ERR_HSIP(tx_info_ptr->main = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL2, 8, 0));
                ERR_HSIP(tx_info_ptr->post1 = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL3, 8, 0));
                ERR_HSIP(tx_info_ptr->post2 = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL4, 8, 0));
                ERR_HSIP(tx_info_ptr->post3 = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL5, 8, 0));
                ERR_HSIP(tx_info_ptr->tx_precode = (capi_lw_tx_precode_indep_t)hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_PRECODE_INDEP));
                ERR_HSIP(tx_info_ptr->tx_graycode = (uint8_t)hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_GRAYCODE));
                /*module customer request: LW_OPTICAL_USER_OVERRIDE*/
                ERR_HSIP(tx_info_ptr->tx_optical_override = (uint8_t)hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_OPTICAL_USER_OVERRIDE));

                return (RR_SUCCESS);
            }
        }
    }

    return (RR_ERROR_WRONG_INPUT_VALUE);
}

/**
 * @brief      plp_millenio_lw_set_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr)
 * @details    This API is used to 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  rx_info_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;                
    capi_port_entry_t *tport_ptr;
    capi_port_entry_t tport;
    
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;
    int32_t reg_lw_phbias_min, reg_lw_phbias_max;
    uint16_t reg_lw_disable_s_phbias;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
                return (RR_ERROR_FEATURE_NOT_SUPPORTED);
            } else if (phy_info_ptr->core_ip == CORE_IP_LW) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                /* LW side process support: vga,  peaking filter */
                /*validate setting parameter*/
                if (rx_info_ptr->vga.enable && (rx_info_ptr->vga.value > 46 || rx_info_ptr->vga.value < 0)) {
                    CAPI_LOG_ERROR("LW wrong RX value vga %d \r\n", rx_info_ptr->vga.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->peaking_filter.enable && rx_info_ptr->peaking_filter.value!=0xFF && (rx_info_ptr->peaking_filter.value > 31 || rx_info_ptr->peaking_filter.value < 0)){ 
                    CAPI_LOG_ERROR("LW wrong RX value peacking %d \r\n", rx_info_ptr->peaking_filter.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->dc_wander_mu.enable && (rx_info_ptr->dc_wander_mu.value > 4 || rx_info_ptr->dc_wander_mu.value < 0)){
                    CAPI_LOG_ERROR("LW wrong RX value dc_wander_mu %d \r\n", rx_info_ptr->dc_wander_mu.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->gain_boost.enable && (rx_info_ptr->gain_boost.value >= 0x1F || rx_info_ptr->gain_boost.value < 0)) {
                    CAPI_LOG_ERROR("LW wrong RX value gain_boost %d \r\n", rx_info_ptr->gain_boost.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                
                if (rx_info_ptr->nldet_en.enable){
                
                    return_result = plp_millenio_lw_get_port_entry(phy_info_ptr, (1<<(lane_index)), &tport);
                    if(return_result!=RR_SUCCESS) {
                        CAPI_LOG_ERROR("LW failed to get valid port mode infor %d\r\n", lane_index);
                        return return_result;
                    }
                    tport_ptr = &tport;
                    if(rx_info_ptr->nldet_en.value > 1 || rx_info_ptr->nldet_en.value < 0 ||tport_ptr->line_cfg.modulation==0 ) {

                        CAPI_LOG_ERROR("LW wrong RX value nldet_en %d\r\n", rx_info_ptr->nldet_en.value);
                        return RR_ERROR_WRONG_INPUT_VALUE;
                    }
                }
                if (rx_info_ptr->phase_auto_tune_en.enable && (rx_info_ptr->phase_auto_tune_en.value > 1 || rx_info_ptr->phase_auto_tune_en.value < 0)) {
                    CAPI_LOG_ERROR("LW wrong RX value phase_auto_tune_en %d\r\n", rx_info_ptr->phase_auto_tune_en.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->los_th_idx.enable && (rx_info_ptr->los_th_idx.value >= 0xC || rx_info_ptr->los_th_idx.value < 0)) {
                    CAPI_LOG_ERROR("LW wrong RX value los_th_idx %d \r\n", rx_info_ptr->los_th_idx.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if ((rx_info_ptr->inlos_th_idx.enable && (rx_info_ptr->inlos_th_idx.value >= 0xC || rx_info_ptr->inlos_th_idx.value < 0)) ||
                    (rx_info_ptr->outlos_th_idx.enable && (rx_info_ptr->outlos_th_idx.value >= 0xC || rx_info_ptr->outlos_th_idx.value < 0)) ||
                    rx_info_ptr->inlos_th_idx.enable^rx_info_ptr->outlos_th_idx.enable ||
                    (rx_info_ptr->inlos_th_idx.enable && rx_info_ptr->outlos_th_idx.value<rx_info_ptr->inlos_th_idx.value )) {
                    CAPI_DEBUG_PRINTF("LW wrong RX value inlos_th_idx %d-%d outlos_th_idx %d-%d \r\n", 
                        rx_info_ptr->inlos_th_idx.enable, rx_info_ptr->inlos_th_idx.value, rx_info_ptr->outlos_th_idx.enable, rx_info_ptr->outlos_th_idx.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->elos_ignore.enable && (rx_info_ptr->elos_ignore.value > 1 || rx_info_ptr->elos_ignore.value < 0)) {
                    CAPI_LOG_ERROR("LW wrong RX value elos_ignore %d \r\n", rx_info_ptr->elos_ignore.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->oplos_ignore.enable && (rx_info_ptr->oplos_ignore.value > 1 || rx_info_ptr->oplos_ignore.value < 0)) {
                    CAPI_LOG_ERROR("LW wrong RX value oplos_ignore %d \r\n", rx_info_ptr->oplos_ignore.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->dynamic_phase_auto_tune_en.enable && (rx_info_ptr->dynamic_phase_auto_tune_en.value > 1 || rx_info_ptr->dynamic_phase_auto_tune_en.value < 0)) {
                    CAPI_LOG_ERROR("LW wrong RX value dynamic_phase_auto_tune_en %d \r\n", rx_info_ptr->dynamic_phase_auto_tune_en.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*max_bias_th valid range is [-16~15]*/
                /*max_bias_th must be bigger than min_bias_th*/
                ERR_HSIP(reg_lw_phbias_min = hsip_rd_field_signed(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, 4, 0));
                if (rx_info_ptr->max_phase_bias_th.enable && 
                    (rx_info_ptr->max_phase_bias_th.value > 15 || rx_info_ptr->max_phase_bias_th.value < -16 ||
                    (rx_info_ptr->min_phase_bias_th.enable && rx_info_ptr->max_phase_bias_th.value <= rx_info_ptr->min_phase_bias_th.value) ||
                    (rx_info_ptr->min_phase_bias_th.enable==0 && rx_info_ptr->max_phase_bias_th.value <= reg_lw_phbias_min))) {
                    CAPI_LOG_ERROR("LW wrong RX value max_phase_bias_th %d \r\n", rx_info_ptr->max_phase_bias_th.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                ERR_HSIP(reg_lw_phbias_max = hsip_rd_field_signed(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, 9, 5));
                if (rx_info_ptr->min_phase_bias_th.enable && 
                    (rx_info_ptr->min_phase_bias_th.value > 15 || rx_info_ptr->min_phase_bias_th.value < -16 ||
                    (rx_info_ptr->max_phase_bias_th.enable && rx_info_ptr->max_phase_bias_th.value <= rx_info_ptr->min_phase_bias_th.value) ||
                    (rx_info_ptr->max_phase_bias_th.enable==0 && rx_info_ptr->min_phase_bias_th.value >= reg_lw_phbias_max))) {
                    CAPI_LOG_ERROR("LW wrong RX value min_phase_bias_th %d \r\n", rx_info_ptr->min_phase_bias_th.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->exslicer.enable && (rx_info_ptr->exslicer.value > 2 || rx_info_ptr->exslicer.value < 0)) {
                    CAPI_LOG_ERROR("LW wrong RX value external slicer %d\r\n", rx_info_ptr->exslicer.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->kp_tracking.enable && (rx_info_ptr->kp_tracking.value < 0 || rx_info_ptr->kp_tracking.value > 7)) {
                    CAPI_LOG_ERROR("LW wrong RX value kp tracking %d\r\n", rx_info_ptr->kp_tracking.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->kf_tracking.enable && (rx_info_ptr->kf_tracking.value < 0 || rx_info_ptr->kf_tracking.value > 7)) {
                    CAPI_LOG_ERROR("LW wrong RX value kf tracking %d\r\n", rx_info_ptr->kf_tracking.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                
                if (rx_info_ptr->kp.enable && (rx_info_ptr->kp.value < 0 || rx_info_ptr->kp.value > 7)) {
                    CAPI_LOG_ERROR("LW wrong RX value kp %d\r\n", rx_info_ptr->kp.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->kf.enable && (rx_info_ptr->kf.value < 0 || rx_info_ptr->kf.value > 7)) {
                    CAPI_LOG_ERROR("LW wrong RX value kf  %d\r\n", rx_info_ptr->kf.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->rx_graycode.enable && (rx_info_ptr->rx_graycode.value < 0 || rx_info_ptr->rx_graycode.value > 1)) {
                    CAPI_LOG_ERROR("LW wrong RX value rx_graycode  %d\r\n", rx_info_ptr->rx_graycode.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->kp_hlf_stp.enable && (rx_info_ptr->kp_hlf_stp.value < 0 || rx_info_ptr->kp_hlf_stp.value > 1)) {
                    CAPI_DEBUG_PRINTF("LW wrong RX value kp_hlf_stp %d\r\n", rx_info_ptr->kp_hlf_stp.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->kp_tracking_hlf_stp.enable && (rx_info_ptr->kp_tracking_hlf_stp.value < 0 || rx_info_ptr->kp_tracking_hlf_stp.value > 1)) {
                    CAPI_DEBUG_PRINTF("LW wrong RX value kp tracking half step %d\r\n", rx_info_ptr->kp_tracking_hlf_stp.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->enable_cu_pam_kp_sweep.enable && (rx_info_ptr->enable_cu_pam_kp_sweep.value > 1 || rx_info_ptr->enable_cu_pam_kp_sweep.value < 0)) {
                    CAPI_DEBUG_PRINTF("LW wrong RX value enable_cu_pam_kp_sweep %d \r\n", rx_info_ptr->enable_cu_pam_kp_sweep.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->ffe2_en.enable && (rx_info_ptr->ffe2_en.value > 1 || rx_info_ptr->ffe2_en.value < 0)) {
                    CAPI_DEBUG_PRINTF("LW wrong RX value ffe2_en %d \r\n", rx_info_ptr->ffe2_en.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->analog_rx_bw.enable && rx_info_ptr->analog_rx_bw.value != 0xFF && (rx_info_ptr->analog_rx_bw.value > 7 || rx_info_ptr->analog_rx_bw.value < 0)) {
                    CAPI_DEBUG_PRINTF("LW wrong RX value analog_rx_bw %d \r\n", rx_info_ptr->analog_rx_bw.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                if (rx_info_ptr->dpam_pf_init_sweep_en.enable && (rx_info_ptr->dpam_pf_init_sweep_en.value > 1 || rx_info_ptr->dpam_pf_init_sweep_en.value < 0)) {
                    CAPI_DEBUG_PRINTF("LW wrong RX value dpam_pf_init_sweep_en %d \r\n", rx_info_ptr->dpam_pf_init_sweep_en.value);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
                /*write manual value*/
                if (rx_info_ptr->vga.enable) {
                    hsip_wr_field_(&lw_phy, RX_PGAC_CTRL_0, PGAC_MANUAL_EN, 1);
                    hsip_wr_field_(&lw_phy, RX_PGAC_CTRL_0, PGAC_MANUAL_VAL, rx_info_ptr->vga.value);
                    hsip_wr_field_(&lw_phy, RX_PGAC_CTRL_5, PGAC_CTRL_WR_TOG, 1);
                    hsip_wr_field_(&lw_phy, RX_PGAC_CTRL_5, PGAC_CTRL_WR_TOG, 0);
                }
                return_result = RR_SUCCESS;
                /*Config peaking filter binaray value */
                if (rx_info_ptr->peaking_filter.enable) {
                    /*enable force PF*/
                    if(rx_info_ptr->peaking_filter.value!=0xFF){
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_PEAKING_EN, 1);
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_PEAKING, rx_info_ptr->peaking_filter.value);
                        /*disable both PAM4 and NRZ AutoPeaking*/  
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_COPPER_TRN, 0);
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_CHANNEL_ID_AUTOPK, 0);   
                    }else{ /*0xFF value means to disable Force peaking filter*/
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_PEAKING_EN, 0);
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_PEAKING, 0);
                    }
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }

                /*Config dc_wander_mu value */
                if (rx_info_ptr->dc_wander_mu.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG8_REG, LW_DC_WANDER_MU_OVERRIDE, 1);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG8_REG, LW_DC_WANDER_MU, rx_info_ptr->dc_wander_mu.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config gain_boost bianry value */
                if (rx_info_ptr->gain_boost.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG8_REG, LW_GAIN_BOOST, rx_info_ptr->gain_boost.value+1);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config nldet_en value */
                if (rx_info_ptr->nldet_en.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG4_REG, LW_EQPP_POST, ((rx_info_ptr->nldet_en.value)?4:0));
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config phase_auto_tune_en value */
                if (rx_info_ptr->phase_auto_tune_en.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, LW_DISABLE_S_PHBIAS, (!(rx_info_ptr->phase_auto_tune_en.value)));
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config los_th_idx bianry value */
                if (rx_info_ptr->los_th_idx.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG8_REG, LW_LOS_TH_CFG, rx_info_ptr->los_th_idx.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config inlos_th_idx & outlos_th_idx  value */
                if (rx_info_ptr->inlos_th_idx.enable && rx_info_ptr->outlos_th_idx.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG16_REG, LW_INLOS_TH_CFG, rx_info_ptr->inlos_th_idx.value);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG16_REG, LW_OUTLOS_TH_CFG, rx_info_ptr->outlos_th_idx.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config elos_ignore value */
                if (rx_info_ptr->elos_ignore.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGC_REG, IGNORE_ELOS_CHK, rx_info_ptr->elos_ignore.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config oplos_ignore value */
                if (rx_info_ptr->oplos_ignore.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGC_REG, IGNORE_OPLOS_CHK, rx_info_ptr->oplos_ignore.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config phase bias value */
                if (rx_info_ptr->dynamic_phase_auto_tune_en.enable) {
                    /*dynamic phase bias tuning only could be enabled when the auto tuning algorithm is enabled*/
                    ERR_HSIP(reg_lw_disable_s_phbias = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, LW_DISABLE_S_PHBIAS));
                    if(reg_lw_disable_s_phbias || rx_info_ptr->dynamic_phase_auto_tune_en.value==0) 
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, LW_DISABLE_D_PHBIAS, 1);
                    else
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, LW_DISABLE_D_PHBIAS, 0);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                if (rx_info_ptr->max_phase_bias_th.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, LW_PHBIAS_MAX, rx_info_ptr->max_phase_bias_th.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                if (rx_info_ptr->min_phase_bias_th.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG7_REG, LW_PHBIAS_MIN, rx_info_ptr->min_phase_bias_th.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config external slicer value */
                if (rx_info_ptr->exslicer.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_EXTD_MODE, (rx_info_ptr->exslicer.value));
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config kp tracking value */
                if (rx_info_ptr->kp_tracking.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG3_REG, LW_KP_TRACKING_OVERRIDE, 1);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG3_REG, LW_KP_TRACKING, rx_info_ptr->kp_tracking.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config kf tracking value */
                if (rx_info_ptr->kf_tracking.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG3_REG, LW_KF_OVERRIDE_TRACKING, 1);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG3_REG, LW_KF_TRACKING, rx_info_ptr->kf_tracking.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config kp  value */
                if (rx_info_ptr->kp.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG3_REG, LW_KP_OVERRIDE, 1);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG3_REG, LW_KP, rx_info_ptr->kp.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config kf value */
                if (rx_info_ptr->kf.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG3_REG, LW_KF_OVERRIDE, 1);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG3_REG, LW_KF, rx_info_ptr->kf.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*rx_graycode*/
                if (rx_info_ptr->rx_graycode.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_RX_GRAYCODE, rx_info_ptr->rx_graycode.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config kp half step value */
                if (rx_info_ptr->kp_hlf_stp.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG3_REG, LW_KP_OVERRIDE, 1);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_KP_HALF_STEP, rx_info_ptr->kp_hlf_stp.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config kp half step tracking value */
                if (rx_info_ptr->kp_tracking_hlf_stp.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG3_REG, LW_KP_TRACKING_OVERRIDE, 1);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_KP_TRACKING_HALF_STEP, rx_info_ptr->kp_tracking_hlf_stp.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config enable_cu_pam_kp_sweep value */
                if (rx_info_ptr->enable_cu_pam_kp_sweep.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_ENABLE_CU_PAM_KP_SWEEP, rx_info_ptr->enable_cu_pam_kp_sweep.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config ffe2_en value*/
                if (rx_info_ptr->ffe2_en.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG13_REG, ENABLE_RSLICER_FFE_2, rx_info_ptr->ffe2_en.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config analog_rx_bw value*/
                if (rx_info_ptr->analog_rx_bw.enable) {
                    if(rx_info_ptr->analog_rx_bw.value!=0xFF){
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG15_REG, RX_ANALOG_SET_OVRD, 1);
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG15_REG, RX_ANALOG_SET, rx_info_ptr->analog_rx_bw.value);
                    }else{
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG15_REG, RX_ANALOG_SET_OVRD, 0);
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG15_REG, RX_ANALOG_SET, 0);
                    }
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
                /*Config dpam_pf_init_sweep_en value*/
                if (rx_info_ptr->dpam_pf_init_sweep_en.enable) {
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG13_REG, CFG_DPAM_PF_INIT_SWEEP_EN, rx_info_ptr->dpam_pf_init_sweep_en.value);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                }
            }
        }
    }

    return (return_result);
}

/**
 * @brief      plp_millenio_lw_get_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr)
 * @details    This API is used to 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] rx_info_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;
    uint16_t rd_val = 0;
    common_lw_cfg_st_dump_0_t lw_cfg_dump_0;
    common_lw_cfg_st_dump_1_t lw_cfg_dump_1;
    common_lw_cfg_st_dump_2_t lw_cfg_dump_2;
    common_lw_cfg_st_dump_3_t lw_cfg_dump_3;
    common_lw_cfg_st_dump_4_t lw_cfg_dump_4;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                /* LW side process support: vga, def[CAPI_NUM_DEF_TAPS], peaking filter */
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                
                /*Dump FW config profile*/ 
                ERR_HSIP(lw_cfg_dump_0.words = (uint16_t)hsip_rd_reg_(&lw_phy, COMMON_LW_CFG_ST_DUMP_0));
                ERR_HSIP(lw_cfg_dump_1.words = (uint16_t)hsip_rd_reg_(&lw_phy, COMMON_LW_CFG_ST_DUMP_1));
                ERR_HSIP(lw_cfg_dump_2.words = (uint16_t)hsip_rd_reg_(&lw_phy, COMMON_LW_CFG_ST_DUMP_2));
                ERR_HSIP(lw_cfg_dump_3.words = (uint16_t)hsip_rd_reg_(&lw_phy, COMMON_LW_CFG_ST_DUMP_3));
                ERR_HSIP(lw_cfg_dump_4.words = (uint16_t)hsip_rd_reg_(&lw_phy, COMMON_LW_CFG_ST_DUMP_4));

                /*read manual value*/
                hsip_wr_field_(&lw_phy, RX_PGAC_CTRL_0, PGAC_STAT_UPDATE_TOG, 1);
                hsip_wr_field_(&lw_phy, RX_PGAC_CTRL_0, PGAC_STAT_UPDATE_TOG, 0);
                ERR_HSIP(rx_info_ptr->vga.value = hsip_rd_field_(&lw_phy, RX_PGAC_STAT_0, PGAC_GAIN));

                /*get peaking binary value*/                
                ERR_HSIP(rd_val = (uint16_t) (hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_PEAKING_EN)));
                if(rd_val) /*peaking value is forced, then directly return force value*/
                    ERR_HSIP(rx_info_ptr->peaking_filter.value = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_PEAKING));
                else /*return real value*/
                    ERR_HSIP(rx_info_ptr->peaking_filter.value = plp_millenio_gray_2_binary[hsip_rd_field_(&lw_phy, ANA_RX_ANA_RX_CTRL_MISC_0, RX_PGAC_PEAKNC)]);


                /*get dc_wander_mu value*/
                ERR_HSIP(rx_info_ptr->dc_wander_mu.value = hsip_rd_field_(&lw_phy, EQ_EQ_CTRL_0, DC_WANDER_MU));

                /*get gain_boost binary value*/
                ERR_HSIP(rd_val = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG8_REG, LW_GAIN_BOOST));
                if(rd_val==0)
                    ERR_HSIP(rx_info_ptr->gain_boost.value = plp_millenio_gray_2_binary[hsip_rd_field_(&lw_phy, ANA_RX_ANA_RX_CTRL_MISC_1, RX_PGAC_GBST)]);
                else
                    ERR_HSIP(rx_info_ptr->gain_boost.value = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG8_REG, LW_GAIN_BOOST)-1);


                /*get nldet_en value*/
                rx_info_ptr->nldet_en.value = lw_cfg_dump_0.fields.nldet;

                /*get phase_auto_tune_en value*/
                rx_info_ptr->phase_auto_tune_en.value = !lw_cfg_dump_2.fields.phbias_tune_static_dis;

                /*get los_th_idx value*/
                rx_info_ptr->los_th_idx.value = lw_cfg_dump_3.fields.los_th_idx;

                /*get inlos_th_idx value & outlos_th_idx value  */
                rx_info_ptr->inlos_th_idx.value = lw_cfg_dump_3.fields.inlos_th_idx;
                rx_info_ptr->outlos_th_idx.value = lw_cfg_dump_3.fields.outlos_th_idx;

                /*get elos_ignore value*/
                rx_info_ptr->elos_ignore.value = lw_cfg_dump_3.fields.elos_ignore;
                /*get oplos_ignore value*/
                rx_info_ptr->oplos_ignore.value = lw_cfg_dump_3.fields.oplos_ignore;

                /*Config phase bias value */
                rx_info_ptr->dynamic_phase_auto_tune_en.value = !lw_cfg_dump_2.fields.phbias_tune_dync_dis;
                rx_info_ptr->max_phase_bias_th.value = plp_millenio_capi_ml_signext(lw_cfg_dump_2.fields.phbias_max, msbmask(4));
                rx_info_ptr->min_phase_bias_th.value = plp_millenio_capi_ml_signext(lw_cfg_dump_2.fields.phbias_min, msbmask(4));

                /*get externed slicer value*/
                rx_info_ptr->exslicer.value = lw_cfg_dump_4.fields.exslicer;

                /*get kp tracking value */
                rx_info_ptr->kp_tracking.value = lw_cfg_dump_1.fields.kp_tracking;

                /*get kf tracking value */
                rx_info_ptr->kf_tracking.value = lw_cfg_dump_1.fields.kf_tracking;

                /*get kp value */
                rx_info_ptr->kp.value = lw_cfg_dump_1.fields.kp;

                /*get kf tracking value */
                rx_info_ptr->kf.value = lw_cfg_dump_1.fields.kf;
                
                /*rx_graycode*/
                rx_info_ptr->rx_graycode.value = lw_cfg_dump_0.fields.rx_graycode;
                
                /*get kp half step value */
                rx_info_ptr->kp_hlf_stp.value = lw_cfg_dump_3.fields.kp_hlf_stp;

                /*get kp tracking half step value */
                rx_info_ptr->kp_tracking_hlf_stp.value = lw_cfg_dump_3.fields.kp_tracking_hlf_stp;

                /*get enable_cu_pam_kp_sweep value */
                rx_info_ptr->enable_cu_pam_kp_sweep.value = lw_cfg_dump_4.fields.enable_cu_pam_kp_sweep;

                /*get ffe2_en value */
                rx_info_ptr->ffe2_en.value = lw_cfg_dump_1.fields.ffe_en;

                /*get analog_rx_bw value */
                rx_info_ptr->analog_rx_bw.value = lw_cfg_dump_1.fields.rx_ana_bw;

                /*get dpam_pf_init_sweep_en value */
                rx_info_ptr->dpam_pf_init_sweep_en.value = lw_cfg_dump_4.fields.dpam_pf_init_sweep_en;
                
                return RR_SUCCESS;
            }
        }
    }

    return (RR_ERROR_WRONG_INPUT_VALUE);
}

/**
 * @brief      plp_millenio_lw_get_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
 * @details    This API is used to 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  lane_ctrl_info_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
{
    uint8_t lane_index, lw_status;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                if (lane_ctrl_info_ptr->direction == DIR_EGRESS) {
                    switch (lane_ctrl_info_ptr->lane_ctrl) {
                    case LANE_RESET:
                        ERR_HSIP(lw_status = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_DISABLE));
                        lane_ctrl_info_ptr->yes_or_nob = lw_status ? 1 : 0;
                        return_result = RR_SUCCESS;
                        break;

                    case LANE_SQUELCH_ON:
                        ERR_HSIP(lw_status = hsip_rd_field_(&lw_phy, TX_FED_PAM_TXFIR_MISC_CONTROL0, SDK_TX_DISABLE));
                        lane_ctrl_info_ptr->yes_or_nob = lw_status ? 1 : 0;
                        return_result = RR_SUCCESS;
                        break;

                    case LANE_TX_ELECTRICAL_IDLE_ENABLE:
                        ERR_HSIP(lw_status = hsip_rd_field_(&lw_phy, AMS_TX_PAM_TX_CONTROL_2, AMS_TX_ELEC_IDLE_AUX));
                        lane_ctrl_info_ptr->yes_or_nob = lw_status ? 1 : 0;
                        return_result = RR_SUCCESS;
                        break;

                    case LANE_SQUELCH_OFF:
                        ERR_HSIP(lw_status = hsip_rd_field_(&lw_phy, TX_FED_PAM_TXFIR_MISC_CONTROL0, SDK_TX_DISABLE));
                        lane_ctrl_info_ptr->yes_or_nob = lw_status ? 0 : 1;
                        return_result = RR_SUCCESS;
                        break;

                    case LANE_TX_ELECTRICAL_IDLE_DISABLE:
                        ERR_HSIP(lw_status = hsip_rd_field_(&lw_phy, AMS_TX_PAM_TX_CONTROL_2, AMS_TX_ELEC_IDLE_AUX));
                        lane_ctrl_info_ptr->yes_or_nob = lw_status ? 0 : 1;
                        return_result = RR_SUCCESS;
                        break;

                    case LANE_TX_TRAFFIC_DISABLE:
                        ERR_HSIP(lw_status = !hsip_rd_field_(&lw_phy, COMMON_PAM4_GLB_RESET_CONTROL, TOP_TXD_RSTB_TX_DATAPATH));
                        lane_ctrl_info_ptr->yes_or_nob = lw_status ? 1 : 0;
                        return_result = RR_SUCCESS;
                        break;

                    case LANE_TX_TRAFFIC_ENABLE:
                        ERR_HSIP(lw_status = hsip_rd_field_(&lw_phy, COMMON_PAM4_GLB_RESET_CONTROL, TOP_TXD_RSTB_TX_DATAPATH));
                        lane_ctrl_info_ptr->yes_or_nob = lw_status ? 1 : 0;
                        return_result = RR_SUCCESS;
                        break;

                    default:
                        return (RR_ERROR_WRONG_INPUT_VALUE);
                    } /* switch */
                } /* direction */
                else if (lane_ctrl_info_ptr->direction == DIR_INGRESS) {
                    switch (lane_ctrl_info_ptr->lane_ctrl) {
                    case LANE_RESET:
                    case LANE_SQUELCH_ON:
                        ERR_HSIP(lw_status = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_RX_DISABLE));
                        lane_ctrl_info_ptr->yes_or_nob = lw_status ? 1 : 0;
                        return_result = RR_SUCCESS;
                        break;

                    case LANE_SQUELCH_OFF:
                        ERR_HSIP(lw_status = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_RX_DISABLE));
                        lane_ctrl_info_ptr->yes_or_nob = lw_status ? 0 : 1;
                        return_result = RR_SUCCESS;
                        break;

                    default:
                        return (RR_ERROR_WRONG_INPUT_VALUE);
                    } /* switch */
                } /* direction */
                else if (lane_ctrl_info_ptr->direction == DIR_BOTH) {
                    switch (lane_ctrl_info_ptr->lane_ctrl) {
                    case LANE_RESET:
                    case LANE_SQUELCH_ON:
                        ERR_HSIP(lw_status = ((hsip_rd_field_(&lw_phy, COMMON_PAM4_GLB_RESET_CONTROL, TOP_TXD_RSTB_TX_DATAPATH) | hsip_rd_field_(&lw_phy, COMMON_PAM4_GLB_RESET_CONTROL, TOP_RXD_RSTB_RX_DATAPATH)) == 0));
                        lane_ctrl_info_ptr->yes_or_nob = lw_status ? 1 : 0;
                        return_result = RR_SUCCESS;
                        break;

                    case LANE_SQUELCH_OFF:
                        ERR_HSIP(lw_status = ((hsip_rd_field_(&lw_phy, COMMON_PAM4_GLB_RESET_CONTROL, TOP_TXD_RSTB_TX_DATAPATH) | hsip_rd_field_(&lw_phy, COMMON_PAM4_GLB_RESET_CONTROL, TOP_RXD_RSTB_RX_DATAPATH)) == 0));
                        lane_ctrl_info_ptr->yes_or_nob = lw_status ? 0 : 1;
                        return_result = RR_SUCCESS;
                        break;
                    default:
                        return (RR_ERROR_WRONG_INPUT_VALUE);
                    } /*switch */
                } /*direction */
                else
                    return (RR_ERROR_WRONG_INPUT_VALUE);
            } /*LW block */
            break;
        } /*1st valid lane_idx */
    } /*for loop for lane_idx */

    return (return_result);
}

/**
 * @brief      plp_millenio_lw_set_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
 * @details    This API is used to 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] lane_ctrl_info_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
{
    uint8_t lane_index;
    capi_phy_info_t lw_phy;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    uint16_t reg_val;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                if (lane_ctrl_info_ptr->direction == DIR_EGRESS) {
                    switch (lane_ctrl_info_ptr->lane_ctrl) {
                    case LANE_RESET:
                        return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, true, lane_index);
                        if (return_result == RR_SUCCESS) {
                            plp_millenio_delay_ms(CMD_GAP_DELAY);
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, false, lane_index);
                        }
                        break;

                    case LANE_SQUELCH_ON:
                        hsip_wr_field_(&lw_phy, TX_FED_PAM_TXFIR_MISC_CONTROL0, SDK_TX_DISABLE, 1);
                        return_result = RR_SUCCESS;
                        break;

                    case LANE_SQUELCH_OFF:
                        hsip_wr_field_(&lw_phy, TX_FED_PAM_TXFIR_MISC_CONTROL0, SDK_TX_DISABLE, 0);
                        return_result = RR_SUCCESS;
                        break;

                    case LANE_TX_TRAFFIC_DISABLE:
                        hsip_wr_field_(&lw_phy, COMMON_PAM4_GLB_RESET_CONTROL, TOP_TXD_RSTB_TX_DATAPATH, 0);
                        return_result = RR_SUCCESS;
                        break;

                    case LANE_TX_TRAFFIC_ENABLE:
                        hsip_wr_field_(&lw_phy, COMMON_PAM4_GLB_RESET_CONTROL, TOP_TXD_RSTB_TX_DATAPATH, 1);
                        hsip_wr_field_(&lw_phy, TX_TX_RESET_CONTROL, TXG_BH_INT_PLL_CTRL_RSTB, 0x1);
                        hsip_wr_field_(&lw_phy, TXCOM_CKRST_CTRL_PAM_TXCOM_LANE_CLK_RESET_N_POWERDOWN_CONTROL, TX_LN_DP_S_RSTB, 0x1);
                        hsip_wr_field_(&lw_phy, TXCOM_CKRST_CTRL_PAM_TXCOM_UC_ACK_LANE_CONTROL, TX_UC_ACK_LANE_DP_RESET, 0x1);
                        hsip_wr_field_(&lw_phy, TXCOM_CKRST_CTRL_PAM_TXCOM_UC_ACK_LANE_CONTROL, TX_UC_ACK_LANE_CFG_DONE, 0x1);
                        return_result = RR_SUCCESS;
                        break;

                    case LANE_TX_ELECTRICAL_IDLE_ENABLE:
                        hsip_wr_field_(&lw_phy, AMS_TX_PAM_TX_CONTROL_2, AMS_TX_ELEC_IDLE_AUX, 1);
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_ELEC_IDLE, 1);
                         return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                         if (return_result != RR_SUCCESS)
                             return return_result;
                        break;

                    case LANE_TX_ELECTRICAL_IDLE_DISABLE:
                        hsip_wr_field_(&lw_phy, AMS_TX_PAM_TX_CONTROL_2, AMS_TX_ELEC_IDLE_AUX, 0);
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_ELEC_IDLE, 0);
                         return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                         if (return_result != RR_SUCCESS)
                             return return_result;
                        break;

                    default:
                        return (RR_ERROR_WRONG_INPUT_VALUE);
                    } /**< switch  */
                } /**< direction egress  */
                else if (lane_ctrl_info_ptr->direction == DIR_INGRESS) {
                    switch (lane_ctrl_info_ptr->lane_ctrl) {
                    case LANE_RESET:
                        return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, true, lane_index);
                        if (return_result == RR_SUCCESS) {
                            plp_millenio_delay_ms(CMD_GAP_DELAY);
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, false, lane_index);
                        }
                        break;

                    case LANE_SQUELCH_ON:
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_RX_DISABLE, 1);

                        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                        if (return_result != RR_SUCCESS)
                            return return_result;
                        /*Force the RX LOS ON*/
                        hsip_wr_field_(&lw_phy, RX_LOS_CTRL_0, LOS_BYPASS_VAL, 1);
                        hsip_wr_field_(&lw_phy, RX_LOS_CTRL_0, LOS_BYPASS, 1);
                        break;

                    case LANE_SQUELCH_OFF:
                        hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_RX_DISABLE, 0);

                        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                        if (return_result != RR_SUCCESS)
                            return return_result;
                        /*Force the RX LOS OFF*/
                        
                        ERR_HSIP(reg_val = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGC_REG, IGNORE_ELOS_CHK));
                        if(reg_val==0){
                            hsip_wr_field_(&lw_phy, RX_LOS_CTRL_0, LOS_BYPASS_VAL, 0);
                            hsip_wr_field_(&lw_phy, RX_LOS_CTRL_0, LOS_BYPASS, 0);
                        }
                        break;
                    default:
                        return (RR_ERROR_WRONG_INPUT_VALUE);
                    }
                } /**< direction ingress  */
                else if (lane_ctrl_info_ptr->direction == DIR_BOTH) {
                    switch (lane_ctrl_info_ptr->lane_ctrl) {
                    case LANE_RESET:
                        /*set the command to request LW lane reset */
                        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_ASSERT_RESET_LINE_LANE);
                        if (return_result == RR_SUCCESS) {
                            plp_millenio_delay_ms(CMD_GAP_DELAY);
                            plp_millenio_delay_ms(2000); /*Planned: uc_ready */
                            return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_RELEASE_RESET_LINE_LANE);
                        }
                        break;

                    case LANE_SQUELCH_ON:
                        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_ASSERT_RESET_LINE_LANE);
                        ;
                        if (return_result != RR_SUCCESS)
                            return return_result;
                        /*Force the RX LOS ON*/
                        hsip_wr_field_(&lw_phy, RX_LOS_CTRL_0, LOS_BYPASS_VAL, 1);
                        hsip_wr_field_(&lw_phy, RX_LOS_CTRL_0, LOS_BYPASS, 1);
                        break;

                    case LANE_SQUELCH_OFF:
                        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_RELEASE_RESET_LINE_LANE);
                        if (return_result != RR_SUCCESS)
                            return return_result;
                        /*Force the RX LOS OFF*/
                        hsip_wr_field_(&lw_phy, RX_LOS_CTRL_0, LOS_BYPASS_VAL, 0);
                        hsip_wr_field_(&lw_phy, RX_LOS_CTRL_0, LOS_BYPASS, 0);
                        break;
                    default:
                        return (RR_ERROR_WRONG_INPUT_VALUE);
                    }
                } /**< direction ingress  */
                else
                    return (RR_ERROR_WRONG_INPUT_VALUE);

            } /**< block: LW */
        } /**< valid lane index  */
    } /**< for loop  */

    return (return_result);
}

/**
 * @brief      plp_millenio_lw_set_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
 * @details    This API is used to 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  lane_config_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy, cw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_port_entry_t tport;

    memcpy((void *)&cw_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    cw_phy.base_addr = CORE_WRAPPER_CHAN_0_REGS;
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                return_result = plp_millenio_lw_get_port_entry(phy_info_ptr, (1<<(lane_index)), &tport);
                if(return_result!=RR_SUCCESS) {
                    CAPI_LOG_ERROR("LW failed to get valid port mode infor %d\r\n", lane_index);
                    return return_result;
                }

                /*in LW, lane_config just support: auto_neg_on, dfe_on, media_type.  ?? cl72_auto_pol_en & cl72_rest_to */
                /*optial_mode is used to indicate if port run with optical mode; pcb_bp_or_cu_mode is used to indicate if port run with pcb_trace or backplane mode;*/
                CAPI_LOG_INFO("plp_millenio_capi_set_fw_lane_config -- lane_config_ptr->media_type: %d,  \n ", lane_config_ptr->media_type);
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_OPTICAL_MODE, (lane_config_ptr->media_type == CAPI_MEDIA_TYPE_OPTICAL) ? 0 : 1);
                hsip_wr_fields((&cw_phy), COMMON_LW_CHANNEL_MODE_CFG_REG, 1<<lane_index, ((lane_config_ptr->media_type == CAPI_MEDIA_TYPE_PCB_TRACE_BACK_PLANE) ? 1 : 0)<<lane_index);
               /* hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_AUTO_NEG, lane_config_ptr->auto_neg_on);*/
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG4_REG, LW_EQPP_POST, (lane_config_ptr->dfe_on ? 3 : 0));
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_SYSCDR_FIRST, (lane_config_ptr->opposite_cdr_first & 0x1));
              /*  hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG9_REG, LW_AN_REQ, lane_config_ptr->an_req);
                  hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG9_REG, LW_AN_FEC, lane_config_ptr->an_fec);*/
                /**< (i) 1:once link training is fail/timeout, firmware will automatically restart the link training 0: once link training fail/time-out, firmware wait for user request to restart link training */
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_LNKTRN_AUTO_RESTART, (lane_config_ptr->linktrn_restart_timeout_en & 0x1));        
                if(tport.line_cfg.modulation == CAPI_MODULATION_PAM4)
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_COPPER_TRN, (lane_config_ptr->autopeaking_en & 0x1));
                else
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_CHANNEL_ID_AUTOPK, (lane_config_ptr->autopeaking_en & 0x1));  
                /*If AutoPeaking is enabled, then force PF will be cleared*/
                if(lane_config_ptr->autopeaking_en){ 
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_PEAKING_EN, 0);
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_PEAKING, 0);         
                }
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_LT_DIS_RXFLT_RESTART_TX, (lane_config_ptr->disable_lt_rxflt_restart_tx & 0x1));                
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_LT_DIS_RXLOS_RESTART_TX, (lane_config_ptr->disable_lt_rxlos_restart_tx & 0x1));        
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_NRZ_TRN_REQ_PRESET, (lane_config_ptr->enable_cl72_cl93_preset_req & 0x1));
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_PAM4_TRN_USE_PRESET1, (lane_config_ptr->enable_802_3cd_preset_req & 0x1));
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_PAM_LNKTRN_TX_AMP_TUNE, (lane_config_ptr->enable_pam_lnktrn_tx_amp_tune & 0x1));
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_PAM_LNKTRN_SLICER_AUTO_SEL, (lane_config_ptr->enable_pam_lnktrn_slicer_auto_sel& 0x1));
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG4_REG, LW_EQ_TAP_SEL, (lane_config_ptr->low_power_dfe_on)?2:0);

                /*tx_prbs_or_squelch*/
                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_PRBS_OR_SQUELCH, (lane_config_ptr->tx_prbs_or_squelch& 0x1));
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
            }
        }
    }

    return (return_result);
}

/**
 * @brief      plp_millenio_lw_get_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
 * @details    This API is used to 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] lane_config_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy, cw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_port_entry_t tport;
    

    memcpy((void *)&cw_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    cw_phy.base_addr = CORE_WRAPPER_CHAN_0_REGS;
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                return_result = plp_millenio_lw_get_port_entry(phy_info_ptr, (1<<(lane_index)), &tport);
                if(return_result!=RR_SUCCESS) {
                    CAPI_LOG_ERROR("LW failed to get valid port mode infor %d\r\n", lane_index);
                    return return_result;
                }
                /*optial_mode is used to indicate if port run with optical mode; pcb_bp_or_cu_mode is used to indicate if port run with pcb_trace or backplane mode;*/
                ERR_HSIP(lane_config_ptr->media_type = ((hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_OPTICAL_MODE)) ? CAPI_MEDIA_TYPE_COPPER_CABLE : CAPI_MEDIA_TYPE_OPTICAL));
                if(lane_config_ptr->media_type == CAPI_MEDIA_TYPE_COPPER_CABLE) {
                    ERR_HSIP(lane_config_ptr->media_type = ((hsip_rd_fields((&cw_phy), COMMON_LW_CHANNEL_MODE_CFG_REG, 1<<lane_index)) ? CAPI_MEDIA_TYPE_PCB_TRACE_BACK_PLANE : CAPI_MEDIA_TYPE_COPPER_CABLE));
                }
                ERR_HSIP(lane_config_ptr->auto_neg_on = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_AUTO_NEG));
                ERR_HSIP(lane_config_ptr->dfe_on = ((hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG4_REG, LW_EQPP_POST) == 0x3) ? 1 : 0));
                ERR_HSIP(lane_config_ptr->opposite_cdr_first = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_SYSCDR_FIRST));
                ERR_HSIP(lane_config_ptr->linktrn_restart_timeout_en = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_LNKTRN_AUTO_RESTART));     
                if(tport.line_cfg.modulation == CAPI_MODULATION_PAM4)
                    ERR_HSIP(lane_config_ptr->autopeaking_en = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_COPPER_TRN));
                else
                    ERR_HSIP(lane_config_ptr->autopeaking_en = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_CHANNEL_ID_AUTOPK));    
                ERR_HSIP(lane_config_ptr->disable_lt_rxflt_restart_tx = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_LT_DIS_RXFLT_RESTART_TX));        
                ERR_HSIP(lane_config_ptr->disable_lt_rxlos_restart_tx = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_LT_DIS_RXLOS_RESTART_TX));            
                ERR_HSIP(lane_config_ptr->enable_cl72_cl93_preset_req = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_NRZ_TRN_REQ_PRESET));        
                ERR_HSIP(lane_config_ptr->enable_802_3cd_preset_req = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_PAM4_TRN_USE_PRESET1));       
                ERR_HSIP(lane_config_ptr->enable_pam_lnktrn_tx_amp_tune = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_PAM_LNKTRN_TX_AMP_TUNE));
                ERR_HSIP(lane_config_ptr->enable_pam_lnktrn_slicer_auto_sel = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_PAM_LNKTRN_SLICER_AUTO_SEL));

                /*These parameter are not applible to LW side or can't be changed in repeater mode*/
                lane_config_ptr->Lane_config_from_pcs = 0;
                /*lane_config_ptr->auto_neg_on          = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG9_REG, LW_LNKTRN_AUTO_RESTART);*/
                lane_config_ptr->force_baud_rate_dfe = 0;
                ERR_HSIP(lane_config_ptr->low_power_dfe_on =  hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG4_REG, LW_EQ_TAP_SEL));
                lane_config_ptr->low_power_dfe_on = (lane_config_ptr->low_power_dfe_on==2)?1:0; /*if it use TAP15, then set this flag, or clear this flag*/
                lane_config_ptr->unreliable_los = 0;
                lane_config_ptr->scrambling_off = 0;
                lane_config_ptr->cl72_auto_pol_en = 0;
                lane_config_ptr->cl72_rest_to = 0;

                /*tx_prbs_or_squelch*/
                ERR_HSIP(lane_config_ptr->tx_prbs_or_squelch = (uint8_t)hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_PRBS_OR_SQUELCH));
                return_result = RR_SUCCESS;
            }
            break;
        }
    }

    return (return_result);
}

/**
 * @brief      plp_millenio_lw_set_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t*  cmd_inf_ptr)
 * @details    This API is used to 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  cmd_inf_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t* cmd_inf_ptr)
{
    uint8_t lane_index;
    capi_phy_info_t lw_phy;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                switch (cmd_inf_ptr->command) {
                case COMMAND_TYPE_ADAPTATION_RESUME:
                    return (RR_ERROR_FEATURE_NOT_SUPPORTED);

                case COMMAND_TYPE_RESET: {
                    /* INGRESS direction */
                    if (cmd_inf_ptr->type.reset.direction == DIR_INGRESS) {
                        switch (cmd_inf_ptr->type.reset.off_on) {
                        case CAPI_SWITCH_OFF:
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, true, lane_index);
                            break;

                        case CAPI_SWITCH_ON:
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, false, lane_index);
                            break;

                        case CAPI_SWITCH_TOGGLE:
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, true, lane_index);

                            if (return_result == RR_SUCCESS) {
                                plp_millenio_delay_ms(CMD_GAP_DELAY);
                                return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, false, lane_index);
                            }
                            break;

                        case CAPI_SWITCH_NONE:
                            return_result = RR_SUCCESS;
                            break;
                        default:
                            break;
                        } /* switch */
                    } /* ingress */
                    /* EGRESS direction */
                    if (cmd_inf_ptr->type.reset.direction == DIR_EGRESS) {
                        switch (cmd_inf_ptr->type.reset.off_on) {
                        case CAPI_SWITCH_OFF:
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, true, lane_index);
                            break;

                        case CAPI_SWITCH_ON:
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, false, lane_index);
                            break;

                        case CAPI_SWITCH_TOGGLE:
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, true, lane_index);

                            if (return_result == RR_SUCCESS) {
                                plp_millenio_delay_ms(CMD_GAP_DELAY);
                                return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, false, lane_index);
                            }
                            break;

                        case CAPI_SWITCH_NONE:
                            return_result = RR_SUCCESS;
                            break;
                        default:
                            break;
                        } /* switch */
                    } /* egress  */

                    /* BOTH direction */
                    if (cmd_inf_ptr->type.reset.direction == DIR_BOTH) {
                        switch (cmd_inf_ptr->type.reset.off_on) {
                        case CAPI_SWITCH_OFF:
                            /*set the command to request LW lane reset */
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, true, lane_index);
                            if (return_result != RR_SUCCESS)
                                return return_result;
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, true, lane_index);
                            break;

                        case CAPI_SWITCH_ON:
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, false, lane_index);
                            if (return_result != RR_SUCCESS)
                                return return_result;
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, false, lane_index);
                            break;

                        case CAPI_SWITCH_TOGGLE:
                            /* set the command to request LW lane reset */
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, true, lane_index);
                            if (return_result != RR_SUCCESS)
                                return return_result;
                            return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, true, lane_index);

                            if (return_result == RR_SUCCESS) {
                                plp_millenio_delay_ms(CMD_GAP_DELAY);
                                plp_millenio_delay_ms(1000); /*Planned: replace the uc_ready*/
                                return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_RX, false, lane_index);
                                if (return_result != RR_SUCCESS)
                                    return return_result;
                                return_result = plp_millenio_lw_set_disable_command(phy_info_ptr, LW_TX, false, lane_index);
                            }
                            break;

                        case CAPI_SWITCH_NONE:
                            return_result = RR_SUCCESS;
                            break;
                        default:
                            break;
                        } /* switch */
                    } /* both direction */
                    break;
                }

                case COMMAND_TYPE_REPEATER_MODE:
                    return (RR_ERROR_FEATURE_NOT_SUPPORTED);

                case COMMAND_TYPE_RETIMER_MODE:
                    return (RR_ERROR_FEATURE_NOT_SUPPORTED);

                default:
                    return_result = RR_ERROR_WRONG_INPUT_VALUE;
                    break;
                }
            }
        }
    }

    CAPI_LOG_INFO("plp_millenio_lw_set_command_info return result = %d\n", return_result);
    return (return_result);
}

/**
 * @brief      plp_millenio_lw_get_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t*  cmd_inf_ptr)
 * @details    This API is used to 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  cmd_inf_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t* cmd_inf_ptr)
{

    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    uint32_t reg_lx_rx_disable, reg_lw_tx_disable;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                switch (cmd_inf_ptr->command) {
                case COMMAND_TYPE_ADAPTATION_RESUME:
                    return (RR_ERROR_FEATURE_NOT_SUPPORTED);

                case COMMAND_TYPE_RESET: {

                    /* INGRESS direction */
                    if (cmd_inf_ptr->type.reset.direction == DIR_INGRESS) {
                        ERR_HSIP(reg_lx_rx_disable = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_RX_DISABLE));
                        if (reg_lx_rx_disable)
                            cmd_inf_ptr->type.reset.off_on = CAPI_SWITCH_OFF;
                        else
                            cmd_inf_ptr->type.reset.off_on = CAPI_SWITCH_ON;
                        return_result = RR_SUCCESS;
                    } else if (cmd_inf_ptr->type.reset.direction == DIR_EGRESS) {
                        ERR_HSIP(reg_lw_tx_disable = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_DISABLE));
                        if (reg_lw_tx_disable)
                            cmd_inf_ptr->type.reset.off_on = CAPI_SWITCH_OFF;
                        else
                            cmd_inf_ptr->type.reset.off_on = CAPI_SWITCH_ON;
                        return_result = RR_SUCCESS;
                    } else if (cmd_inf_ptr->type.reset.direction == DIR_BOTH) {
                        ERR_HSIP(reg_lx_rx_disable = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG2_REG, LW_RX_DISABLE));
                        ERR_HSIP(reg_lw_tx_disable = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG5_REG, LW_TX_DISABLE));
                        if (reg_lx_rx_disable && reg_lw_tx_disable)
                            cmd_inf_ptr->type.reset.off_on = CAPI_SWITCH_OFF;
                        else
                            cmd_inf_ptr->type.reset.off_on = CAPI_SWITCH_ON;
                        return_result = RR_SUCCESS;
                    }
                    break;
                }
                case COMMAND_TYPE_REPEATER_MODE:
                    return (RR_ERROR_FEATURE_NOT_SUPPORTED);

                case COMMAND_TYPE_RETIMER_MODE:
                    return (RR_ERROR_FEATURE_NOT_SUPPORTED);

                default:
                    return_result = RR_ERROR_WRONG_INPUT_VALUE;
                    break;
                }
            }
            break; /* get the first valid value, return; */
        }
    }
  
    return (return_result);
}



/**
 * @brief      plp_millenio_lw_set_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
 * @details    This API is used to set the PRBS configuration
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  prbs_info_ptr: this pointer contain PRBS config info
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t  lw_phy;
    capi_port_entry_t tport;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW && prbs_info_ptr->ptype == CAPI_PRBS_LINE_WRAPPER) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                
                return_result = plp_millenio_lw_get_port_entry(phy_info_ptr, (1<<(lane_index)), &tport);
                if(return_result!=RR_SUCCESS) {
                    CAPI_LOG_ERROR("LW failed to get valid port mode infor %d\r\n", lane_index);
                    return return_result;
                }

                if (prbs_info_ptr->direction == DIR_EGRESS || prbs_info_ptr->direction == DIR_BOTH) /*  Egress, LW -> Fiber */
                {
                    return_result = plp_millenio_capi_lw_pgen_conf(&lw_phy,
                        (uint8_t)(prbs_info_ptr->op.pcfg.poly.lw_pgen_poly),
                        (uint8_t)(prbs_info_ptr->op.pcfg.tx_invert));

                    if (return_result != RR_SUCCESS)
                        return (return_result);
                }

                if (prbs_info_ptr->direction == DIR_INGRESS || prbs_info_ptr->direction == DIR_BOTH) /*  Ingress, Fiber -> LW */
                {
                    lw_phy.base_addr += RX_PAM_RX_PMON;
                    return_result = plp_millenio_capi_lw_pam4_pmon_cfg(&lw_phy,
                        (uint8_t)(prbs_info_ptr->op.pcfg.poly.lw_pmon_poly),
                        (uint8_t)(prbs_info_ptr->op.pcfg.rx_invert),
                        (tport.capi_func_mode==CAPI_MODE_1G)?1:0);
                    if (return_result != RR_SUCCESS)
                        return (return_result);
                }
            } 
        }
    }
    return (return_result);
}

/**
 * @brief      plp_millenio_lw_get_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
 * @details    This API is used to get the PRBS status information
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] prbs_info_ptr: this pointer return PRBS config information
 * 
 * @return    returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW && prbs_info_ptr->ptype == CAPI_PRBS_LINE_WRAPPER) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                
                if (prbs_info_ptr->direction == DIR_EGRESS) /*  Egress, LW -> Fiber */
                {
                    return_result = plp_millenio_capi_lw_pam4_pgen_get_cfg(&lw_phy,
                        (void*)&(prbs_info_ptr->op.pcfg));
                }

                if (prbs_info_ptr->direction == DIR_INGRESS) /*  Ingress, Fiber -> LW */
                {
                    lw_phy.base_addr += RX_PAM_RX_PMON;
                    return_result = plp_millenio_capi_lw_pam4_pmon_get_cfg(&lw_phy,
                        (void*)&(prbs_info_ptr->op.pcfg));
                }

                return (return_result); /* only could get the first lane PRBS information; */
            }
        }
    }
    return (return_result);
}


/**
 * @brief      plp_millenio_lw_set_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
 * @details    This API is used to set PRBS enable/disable
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  prbs_info_ptr: this pointer contain PRBS enable information
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    capi_phy_info_t lw_phy;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    /*uint8_t inv_pgen =0, inv_pmon=0;
    uint8_t func_mode;*/

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if ((phy_info_ptr->core_ip == CORE_IP_LW) && (prbs_info_ptr->ptype == CAPI_PRBS_LINE_WRAPPER)) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                if (prbs_info_ptr->direction == DIR_EGRESS || prbs_info_ptr->direction == DIR_BOTH) /*  Egress, LW -> Fiber */
                {
                    /*in MUX mode, if the lane index is 0 or 1, send the BH_FORCE_CDR command based on MUX mapping*/
                    {
                        if (prbs_info_ptr->op.pen.enable)
                            return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 1<<lane_index, MODE_CHG_CMD_ENABLE_LW_IGNORE_FAULT);
                        else
                             return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 1<<lane_index, MODE_CHG_CMD_DISABLE_LW_IGNORE_FAULT);
                    }
                    if (return_result != RR_SUCCESS)
                        return return_result;
                    hsip_wr_field_(&lw_phy, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_EN, prbs_info_ptr->op.pen.enable);
                    return_result = RR_SUCCESS;
                }
                if (prbs_info_ptr->direction == DIR_INGRESS || prbs_info_ptr->direction == DIR_BOTH) /*  Ingress, Fiber -> LW */
                {
                    lw_phy.base_addr += RX_PAM_RX_PMON;
                    hsip_wr_field_(&lw_phy, PMON_CSR0, MD_PMON_ENABLE, 0);

                    hsip_wr_field_(&lw_phy, PMON_CSR2, MD_PMON_LOL_IRQ_CLR, 0x1);
                    hsip_wr_field_(&lw_phy, PMON_CSR2, MD_PMON_LOL_IRQ_CLR, 0x0);
                    hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_OFLOW_CLR, 0x1);
                    hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_OFLOW_CLR, 0x0);
                    hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_CLR, 0x1);
                    hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_CLR, 0x0);

                    hsip_wr_field_(&lw_phy, PMON_CSR0, MD_PMON_ENABLE, prbs_info_ptr->op.pen.enable);
                    return_result = RR_SUCCESS;
                }
            }
        }
    }
    return (return_result);
}

/**
 * @brief      plp_millenio_lw_get_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
 * @details    This API is used to get the PRBS enable/disable status
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] prbs_info_ptr: this pointer return PRBS status information
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    /*jfec_txrx_t jfec_txrx; */
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if ((phy_info_ptr->core_ip == CORE_IP_LW) && (prbs_info_ptr->ptype == CAPI_PRBS_LINE_WRAPPER)) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                if (prbs_info_ptr->direction == DIR_EGRESS) /*  Egress, LW -> Fiber */
                {
                    ERR_HSIP(prbs_info_ptr->op.pen.enable = (capi_enable_t)hsip_rd_field_(&lw_phy,
                        TLB_TX_PAM_PRBS_GEN_CONFIG,
                        PRBS_GEN_EN));
                    return_result = RR_SUCCESS;
                } else if (prbs_info_ptr->direction == DIR_INGRESS) /*  Ingress, Fiber -> LW */
                {
                    lw_phy.base_addr += RX_PAM_RX_PMON;
                    hsip_wr_field_(&lw_phy, PMON_CSR0, MD_PMON_STAT_UPDT, 0x1);
                    hsip_wr_field_(&lw_phy, PMON_CSR0, MD_PMON_STAT_UPDT, 0x0);
                    ERR_HSIP(prbs_info_ptr->op.pen.enable = (capi_enable_t)hsip_rd_field_(&lw_phy,
                        PMON_CSR0,
                        MD_PMON_ENABLE));
                    return_result = RR_SUCCESS;
                }

                return (return_result); /* stop when get first lane information */
            }
        }
    }
    return (return_result);
}

/**
 * @brief      plp_millenio_lw_get_prbs_status(capi_phy_info_t*    phy_info_ptr,
  *                                 capi_prbs_status_t* prbs_st_ptr)
 * @details    This API is used to get the PRBS  status
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] prbs_st_ptr: this pointer return PRBS status information
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_prbs_status(capi_phy_info_t* phy_info_ptr,
                                     capi_prbs_status_t* prbs_st_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint8_t prbs_lock_loss;
    uint64_t lw_msb_ecnt, lw_lsb_ecnt;
    const uint64_t lw_ecnt_th = 0xFFFFFFFF;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;
    uint32_t reg_oflow_even, reg_oflow_odd;

    prbs_st_ptr->lock = 1;
    prbs_st_ptr->lock_loss = 0;
    prbs_st_ptr->err.ml_err.lsb_err = 0;
    prbs_st_ptr->err.ml_err.msb_err = 0;
    lw_msb_ecnt = 0;
    lw_lsb_ecnt = 0;
    prbs_st_ptr->err.s_err = 0;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if ((phy_info_ptr->core_ip == CORE_IP_LW) && (prbs_st_ptr->prbs_type == CAPI_PRBS_LINE_WRAPPER)) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                lw_phy.base_addr += RX_PAM_RX_PMON;

                hsip_wr_field_(&lw_phy, PMON_CSR0, MD_PMON_STAT_UPDT, 0x1);
                hsip_wr_field_(&lw_phy, PMON_CSR0, MD_PMON_STAT_UPDT, 0x0);
                ERR_HSIP(prbs_st_ptr->lock &= hsip_rd_field_(&lw_phy, PMON_CSR0, PMON_MD_LOCK_F));
                ERR_HSIP(prbs_lock_loss = hsip_rd_field_(&lw_phy, PMON_CSR2, PMON_LOL_IRQ));
                prbs_st_ptr->lock_loss |= prbs_lock_loss;
                if (prbs_lock_loss) {
                    hsip_wr_field_(&lw_phy, PMON_CSR2, MD_PMON_LOL_IRQ_CLR, 0x1);
                    hsip_wr_field_(&lw_phy, PMON_CSR2, MD_PMON_LOL_IRQ_CLR, 0x0);
                }
                if (prbs_st_ptr->lock == 0) /* no lock */
                {
                    prbs_st_ptr->err.ml_err.lsb_err = 0;
                    prbs_st_ptr->err.ml_err.msb_err = 0;
                } else {
                    ERR_HSIP(lw_lsb_ecnt += (hsip_rd_field_(&lw_phy, PMON_CHK_CSR6, PMON_MD_BERR_VALUE_EVEN_HI) << 16));
                    ERR_HSIP(lw_lsb_ecnt += hsip_rd_field_(&lw_phy, PMON_CHK_CSR5, PMON_MD_BERR_VALUE_EVEN_LO)); /*  LSB BERs */
                    ERR_HSIP(lw_msb_ecnt += (hsip_rd_field_(&lw_phy, PMON_CHK_CSR4, PMON_MD_BERR_VALUE_ODD_HI) << 16));
                    ERR_HSIP(lw_msb_ecnt += hsip_rd_field_(&lw_phy, PMON_CHK_CSR3, PMON_MD_BERR_VALUE_ODD_LO)); /*  MSB BERs */
                    ERR_HSIP(reg_oflow_even = hsip_rd_field_(&lw_phy, PMON_CHK_CSR0, PMON_MD_BERR_OFLOW_EVEN));
                    ERR_HSIP(reg_oflow_odd = hsip_rd_field_(&lw_phy, PMON_CHK_CSR0, PMON_MD_BERR_OFLOW_ODD));
                    if (lw_lsb_ecnt > lw_ecnt_th || reg_oflow_even
                        || prbs_st_ptr->err.ml_err.lsb_err == (uint32_t)lw_ecnt_th)
                        prbs_st_ptr->err.ml_err.lsb_err = (uint32_t)lw_ecnt_th;
                    else
                        prbs_st_ptr->err.ml_err.lsb_err = (uint32_t)lw_lsb_ecnt;
                    if (lw_msb_ecnt > lw_ecnt_th || reg_oflow_odd
                        || prbs_st_ptr->err.ml_err.msb_err == (uint32_t)lw_ecnt_th)
                        prbs_st_ptr->err.ml_err.msb_err = (uint32_t)lw_ecnt_th;
                    else
                        prbs_st_ptr->err.ml_err.msb_err = (uint32_t)lw_msb_ecnt;
                }

                ERR_HSIP(reg_oflow_even = hsip_rd_field_(&lw_phy, PMON_CHK_CSR0, PMON_MD_BERR_OFLOW_EVEN));
                ERR_HSIP(reg_oflow_odd = hsip_rd_field_(&lw_phy, PMON_CHK_CSR0, PMON_MD_BERR_OFLOW_ODD));
                if (reg_oflow_odd || reg_oflow_even) {
                    /*clear the error counter registers*/
                    hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_OFLOW_CLR, 0x1);
                    hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_OFLOW_CLR, 0x0);
                }
                /*clear the error counter registers*/
                hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_CLR, 0x1);
                hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_CLR, 0x0);
                return_result = RR_SUCCESS;
            }


        }
    }
    return (return_result);
}

/**
 * @brief      plp_millenio_lw_clear_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_type_t ptype)
 * @details    This API is used to clear the PRBS  status
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  ptype: this parameter indicate the PRBS type
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_clear_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_type_t ptype)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                lw_phy.base_addr += RX_PAM_RX_PMON;
                hsip_wr_field_(&lw_phy, PMON_CSR2, MD_PMON_LOL_IRQ_CLR, 0x0);
                hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_OFLOW_CLR, 0x0);
                hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_CLR, 0x0);
                hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_OFLOW_CLR, 0x1);
                hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_CLR, 0x1);
                hsip_wr_field_(&lw_phy, PMON_CSR2, MD_PMON_LOL_IRQ_CLR, 0x1);
                hsip_wr_field_(&lw_phy, PMON_CSR2, MD_PMON_LOL_IRQ_CLR, 0x0);
                hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_OFLOW_CLR, 0x0);
                hsip_wr_field_(&lw_phy, PMON_CHK_CSR0, MD_PMON_BERR_CLR, 0x0);
                return_result = RR_SUCCESS;
            }

        }
    }
    return (return_result);
}

/**
 * @brief      plp_millenio_lw_get_diagnostics(capi_phy_info_t* phy_info_ptr, capi_diag_info_t* diag_info_ptr)
 * @details    This API is used to clear the PRBS  status
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  diag_info_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_diagnostics(capi_phy_info_t* phy_info_ptr, capi_diag_info_t* diag_info_ptr)
{
    uint8_t lane_index, dmode;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    int32_t integ_val;
    uint16_t rd_val, idx;
    capi_lane_status_t lane_st;
    common_lane_status_reg_t lane_status_reg;
    CAPI_DOUBLE lsnr;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;
    uint32_t rd_32val;        
    capi_port_entry_t *tport_ptr;
    capi_port_entry_t tport;
    

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SUSPEND_LINE_LANE_INGRESS);
                if (return_result != RR_SUCCESS)
                   return return_result;
                return_result = plp_millenio_capi_send_fw_lane_command(phy_info_ptr, lane_index, MODE_CHG_CMD_READ_STATUS_LINE_LANE, &lane_status_reg);
                if (return_result == RR_SUCCESS) {
                    lane_st.bytes = (uint8_t)lane_status_reg.fields.status_return;
                    /*adcclip_cnt start*/
                    plp_millenio_capi_lw_cfg_adc_clip_start(&lw_phy);

                    /*signal dectct*/
                    diag_info_ptr->signal_detect = !lane_st.lw.los;
                    CAPI_LOG_INFO("\tLW_diagnostics signal_detect \t    %d\n", diag_info_ptr->signal_detect);
                    diag_info_ptr->rx_lock = lane_st.lw.cdrlock;
                    CAPI_LOG_INFO("\tLW_diagnostics cdr rx_lock \t   %d\n", diag_info_ptr->rx_lock);

                    /*pmd_mode*/    
                    return_result = plp_millenio_lw_get_port_entry(phy_info_ptr, (1<<(lane_index)), &tport);
                    if(return_result!=RR_SUCCESS) {
                        CAPI_LOG_ERROR("LW failed to get valid port mode infor %d\n", lane_index);
                        return return_result;
                    }
                    tport_ptr = &tport;
                    diag_info_ptr->pmd_mode = tport_ptr->line_cfg.modulation;

                    /*osr_mode*/
                    ERR_HSIP(rd_val = hsip_rd_field_(&lw_phy, RX_RX_CONFIG_REGISTER, OSR_MODE));
                    diag_info_ptr->osr_mode = 1 << rd_val;
                    CAPI_LOG_INFO("\tLW_diagnostics osr_mode \t   %d\n", diag_info_ptr->osr_mode);

                    /*vga*/
                    hsip_wr_field_(&lw_phy, RX_PGAC_CTRL_0, PGAC_STAT_UPDATE_TOG, 1);
                    hsip_wr_field_(&lw_phy, RX_PGAC_CTRL_0, PGAC_STAT_UPDATE_TOG, 0);
                    ERR_HSIP(diag_info_ptr->vga = hsip_rd_field_(&lw_phy, RX_PGAC_STAT_0, PGAC_GAIN));
                    CAPI_LOG_INFO("\tLW_diagnostics vga \t   %d\n", diag_info_ptr->vga);

                    /*rx ppm & rx_ppm_real*/
                    integ_val = plp_millenio_capi_lw_rd_integ_ppm(&lw_phy);
                    diag_info_ptr->rx_ppm_real = (CAPI_FLOAT)((((CAPI_FLOAT)integ_val) / (1 << 29)) * 1000000.0 / 48.0 / 128.0);
                    ERR_HSIP(rd_val = hsip_rd_field_(&lw_phy, CDR_MD_CDR_PMD_CONTROL1_REG, EN_ONLY2STP));
                    if(rd_val)
                        diag_info_ptr->rx_ppm_real *= 2;
                    diag_info_ptr->rx_ppm = (int32_t)diag_info_ptr->rx_ppm_real;
                    CAPI_LOG_INFO("\tLW_diagnostics rx_ppm \t   %d  rx_ppm_real  %f \n", diag_info_ptr->rx_ppm, diag_info_ptr->rx_ppm_real);

                    /*tx ppm & tx_ppm_real*/
                    ERR_HSIP(integ_val = hsip_rd_field_signed(&lw_phy, TX_PI_PAM_TX_PI_STATUS_2, 14, 0));
                    diag_info_ptr->tx_ppm_real = (CAPI_FLOAT)((CAPI_FLOAT)integ_val / 10.485);
                    diag_info_ptr->tx_ppm = (int32_t)diag_info_ptr->tx_ppm_real;
                    CAPI_LOG_INFO("\tLW_diagnostics tx_ppm     %d  tx_ppm_real   %f \n", diag_info_ptr->tx_ppm, diag_info_ptr->tx_ppm_real);

                    /*txfir_pre2*/
                    /*txfir_pre*/
                    /*txfir_main*/
                    /*txfir_post1*/
                    /*txfir_post2*/
                    /*txfir_post3*/
                    ERR_HSIP(diag_info_ptr->txfir_pre2  = hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL0, 8, 0));
                    ERR_HSIP(diag_info_ptr->txfir_pre   = hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL1, 8, 0));
                    ERR_HSIP(diag_info_ptr->txfir_main  = hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL2, 8, 0));
                    ERR_HSIP(diag_info_ptr->txfir_post1 = hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL3, 8, 0));
                    ERR_HSIP(diag_info_ptr->txfir_post2 = hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL4, 8, 0));
                    ERR_HSIP(diag_info_ptr->txfir_post3 = hsip_rd_field_signed(&lw_phy, TX_FED_PAM_TXFIR_TAP_CONTROL5, 8, 0));
                    CAPI_LOG_INFO("\tLW_diagnostics txfir_pre2       %d  \n", diag_info_ptr->txfir_pre2);
                    CAPI_LOG_INFO("\tLW_diagnostics txfir_pre        %d \n", diag_info_ptr->txfir_pre);
                    CAPI_LOG_INFO("\tLW_diagnostics txfir_main       %d \n", diag_info_ptr->txfir_main);
                    CAPI_LOG_INFO("\tLW_diagnostics txfir_post1      %d \n", diag_info_ptr->txfir_post1);
                    CAPI_LOG_INFO("\tLW_diagnostics txfir_post2      %d \n", diag_info_ptr->txfir_post2);
                    CAPI_LOG_INFO("\tLW_diagnostics txfir_post3      %d \n", diag_info_ptr->txfir_post3);

                    /*dfe1*/
                    /*dfe2*/
                    ERR_HSIP(rd_val = hsip_rd_field_(&lw_phy, EQ_POST_NDFE_CSR_0, NDFE_ADAPT_DIS));
                    if(rd_val){
                        diag_info_ptr->dfe1 = plp_millenio_capi_lw_ndfe_lms_lut_rd(&lw_phy, 4);
                        diag_info_ptr->dfe2 = plp_millenio_capi_lw_ndfe_lms_lut_rd(&lw_phy, 5);
                    }else{
                        diag_info_ptr->dfe1 = plp_millenio_capi_lw_ndfe_lms_lut_rd(&lw_phy, 0);
                        diag_info_ptr->dfe2 = plp_millenio_capi_lw_ndfe_lms_lut_rd(&lw_phy, 1);
                    }
                    CAPI_LOG_INFO("\tLW_diagnostics dfe1       %d %f \n", diag_info_ptr->dfe1, (CAPI_FLOAT)diag_info_ptr->dfe1/1024/64);
                    CAPI_LOG_INFO("\tLW_diagnostics dfe2       %d %f \n", diag_info_ptr->dfe2, (CAPI_FLOAT)diag_info_ptr->dfe2/1024/64);

                    /* modulation;              */
                    return_result = plp_millenio_lw_get_port_entry(phy_info_ptr, (1<<(lane_index)), &tport);
                    if(return_result!=RR_SUCCESS) {
                        CAPI_LOG_ERROR("LW failed to get valid port mode infor %d\n", lane_index);
                        return return_result;
                    }
                    tport_ptr = &tport;
                    diag_info_ptr->modulation = tport_ptr->line_cfg.modulation;
                    CAPI_LOG_INFO("\tLW_diagnostics modulation      %s \n", diag_info_ptr->modulation ? "PAM4" : "NRZ");
                    /* dc_offset_array[48];      */
                    plp_millenio_capi_lw_rd_dc_offset(&lw_phy, diag_info_ptr->dc_offset_array);
                    /* dc_offset_real[48]*/
                    for (idx = 0; idx < 48; idx++)
                        diag_info_ptr->dc_offset_real[idx] = (CAPI_FLOAT)diag_info_ptr->dc_offset_array[idx] / 4;
                    for (idx = 0; idx < 6; idx++) {
                        CAPI_LOG_INFO("\tLW_diagnostics dc_offset  %d    %d    %d    %d    %d    %d    %d    %d \n",
                            diag_info_ptr->dc_offset_array[idx * 8], diag_info_ptr->dc_offset_array[idx * 8 + 1], diag_info_ptr->dc_offset_array[idx * 8 + 2], diag_info_ptr->dc_offset_array[idx * 8 + 3],
                            diag_info_ptr->dc_offset_array[idx * 8 + 4], diag_info_ptr->dc_offset_array[idx * 8 + 5], diag_info_ptr->dc_offset_array[idx * 8 + 6], diag_info_ptr->dc_offset_array[idx * 8 + 7]);
                    }
                    for (idx = 0; idx < 6; idx++) {
                        CAPI_LOG_INFO("\tLW_diagnostics dc_offset  %f    %f    %f    %f    %f    %f    %f    %f \n",
                            diag_info_ptr->dc_offset_real[idx * 8], diag_info_ptr->dc_offset_real[idx * 8 + 1], diag_info_ptr->dc_offset_real[idx * 8 + 2], diag_info_ptr->dc_offset_real[idx * 8 + 3],
                            diag_info_ptr->dc_offset_real[idx * 8 + 4], diag_info_ptr->dc_offset_real[idx * 8 + 5], diag_info_ptr->dc_offset_real[idx * 8 + 6], diag_info_ptr->dc_offset_real[idx * 8 + 7]);
                    }

                    /* snr;                      */
                    if (diag_info_ptr->modulation) {
                        ERR_HSIP(rd_32val = hsip_rd_field_(&lw_phy, EQ_EQ_CTRL_0, ESLICING_MODE));
                        if (rd_32val)
                            dmode = DMODE_EPAM4;
                        else
                            dmode = DMODE_PAM4;
                    } else {
                        ERR_HSIP(rd_32val = hsip_rd_field_(&lw_phy, EQ_EQ_CTRL_0, EXTENDED_PAM2_MODE));
                        if (rd_32val)
                            dmode = DMODE_EPAM2;
                        else
                            dmode = DMODE_NRZ;
                    }

                    return_result = plp_millenio_capi_lw_get_snr(&lw_phy, dmode, &lsnr);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                    diag_info_ptr->snr = (CAPI_FLOAT)lsnr;
                    CAPI_LOG_INFO("\tLW_diagnostics snr      %f \n", diag_info_ptr->snr);

                    /* slice_historgram;      */
                    return_result = plp_millenio_capi_lw_get_slice_historgram(&lw_phy, &diag_info_ptr->slice_historgram);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                    CAPI_LOG_INFO("\tLW_diagnostics slicer historygram      %f \n", diag_info_ptr->slice_historgram);

                    /* ffe_real[24];          */
                    return_result = plp_millenio_capi_lw_read_tap_all(&lw_phy, 0, diag_info_ptr->ffe_real);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                    for (idx = 0; idx < 4; idx++) {
                        CAPI_LOG_INFO("\tLW_diagnostics ffe value  %f    %f    %f    %f    %f    %f \n",
                            diag_info_ptr->ffe_real[idx * 6], diag_info_ptr->ffe_real[idx * 6 + 1], diag_info_ptr->ffe_real[idx * 6 + 2],
                            diag_info_ptr->ffe_real[idx * 6 + 3], diag_info_ptr->ffe_real[idx * 6 + 4], diag_info_ptr->ffe_real[idx * 6 + 5]);
                    }

                    /* tr_skew[8];              */
                    return_result = plp_millenio_capi_lw_get_tr_skew(&lw_phy, diag_info_ptr->tr_skew);
                    if (return_result != RR_SUCCESS)
                        return return_result;
                    CAPI_LOG_INFO("\tLW_diagnostics tr_skew   %d    %d    %d    %d    %d    %d    %d    %d \n",
                        diag_info_ptr->tr_skew[0], diag_info_ptr->tr_skew[1], diag_info_ptr->tr_skew[2], diag_info_ptr->tr_skew[3],
                        diag_info_ptr->tr_skew[4], diag_info_ptr->tr_skew[5], diag_info_ptr->tr_skew[6], diag_info_ptr->tr_skew[7]);

                    /* peaking_filter;          */
                    ERR_HSIP(diag_info_ptr->peaking_filter = plp_millenio_gray_2_binary[hsip_rd_field_(&lw_phy, ANA_RX_ANA_RX_CTRL_MISC_0, RX_PGAC_PEAKNC)]);
                    CAPI_LOG_INFO("\tLW_diagnostics peaking filter      %d \n", diag_info_ptr->peaking_filter);

                    /* capture_mem_adc[576];    read src_sel=0  */

                    hsip_wr_field_(&lw_phy, RX_RX_CLOCK_CONTROL_2, RXG_CM_CLK_EN, 0x1);
                    hsip_wr_field_(&lw_phy, RX_RX_RESET_CONTROL_2, RXG_CM_RST, 0x0);
                    hsip_wr_field_(&lw_phy, EQ_LMS_CTRL_0, CAPTURE_MEMORY_EN, 1);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CTRL, FRM_CAP_EN, 0);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CTRL, CAP_EN, 0);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CFG, SAMP_LEN, 683);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CFG, FRM_MODE, 0x11);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CFG, SRC_SEL, 0);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CTRL, CAP_EN, 1);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CTRL, FRM_CAP_EN, 1);

                    for (idx = 0; idx < 144; idx++) {
                        ERR_HSIP(rd_32val = hsip_rd_reg_(&lw_phy, CAPMEM_CM_DATA));
                        diag_info_ptr->capture_mem_adc[idx * 4] = rd_32val & 0xFF;
                        diag_info_ptr->capture_mem_adc[idx * 4 + 1] = (rd_32val >> 8) & 0xFF;
                        diag_info_ptr->capture_mem_adc[idx * 4 + 2] = (rd_32val >> 16) & 0xFF;
                        diag_info_ptr->capture_mem_adc[idx * 4 + 3] = (rd_32val >> 24) & 0xFF;
                        CAPI_LOG_INFO("\tLW_diagnostics capture_mem_adc  %d    %d    %d   %d  \n",
                            diag_info_ptr->capture_mem_adc[idx * 4], diag_info_ptr->capture_mem_adc[idx * 4 + 1], diag_info_ptr->capture_mem_adc[idx * 4 + 2], diag_info_ptr->capture_mem_adc[idx * 4 + 3]);
                    }

                    hsip_wr_field_(&lw_phy, RX_RX_CLOCK_CONTROL_2, RXG_CM_CLK_EN, 0x0);
                    hsip_wr_field_(&lw_phy, RX_RX_RESET_CONTROL_2, RXG_CM_RST, 0x1);

                    /* capture_mem_eq[576];    read src_sel=1  */

                    hsip_wr_field_(&lw_phy, RX_RX_CLOCK_CONTROL_2, RXG_CM_CLK_EN, 0x1);
                    hsip_wr_field_(&lw_phy, RX_RX_RESET_CONTROL_2, RXG_CM_RST, 0x0);
                    hsip_wr_field_(&lw_phy, EQ_LMS_CTRL_0, CAPTURE_MEMORY_EN, 1);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CTRL, FRM_CAP_EN, 0);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CTRL, CAP_EN, 0);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CFG, SAMP_LEN, 683);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CFG, FRM_MODE, 0x11);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CFG, SRC_SEL, 1);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CTRL, CAP_EN, 1);
                    hsip_wr_field_(&lw_phy, CAPMEM_CM_CTRL, FRM_CAP_EN, 1);

                    for (idx = 0; idx < 144; idx++) {
                        ERR_HSIP(rd_32val = hsip_rd_reg_(&lw_phy, CAPMEM_CM_DATA));
                        diag_info_ptr->capture_mem_eq[idx * 4] = rd_32val & 0xFF;
                        diag_info_ptr->capture_mem_eq[idx * 4 + 1] = (rd_32val >> 8) & 0xFF;
                        diag_info_ptr->capture_mem_eq[idx * 4 + 2] = (rd_32val >> 16) & 0xFF;
                        diag_info_ptr->capture_mem_eq[idx * 4 + 3] = (rd_32val >> 24) & 0xFF;
                        CAPI_LOG_INFO("\tLW_diagnostics capture_mem_eq  %d    %d    %d   %d  \n",
                            diag_info_ptr->capture_mem_eq[idx * 4], diag_info_ptr->capture_mem_eq[idx * 4 + 1], diag_info_ptr->capture_mem_eq[idx * 4 + 2], diag_info_ptr->capture_mem_eq[idx * 4 + 3]);
                    }

                    hsip_wr_field_(&lw_phy, RX_RX_CLOCK_CONTROL_2, RXG_CM_CLK_EN, 0x0);
                    hsip_wr_field_(&lw_phy, RX_RX_RESET_CONTROL_2, RXG_CM_RST, 0x1);

                    /* tr_phase;              */
                    return_result = plp_millenio_capi_lw_get_tr_phase(&lw_phy, &(diag_info_ptr->tr_phase));
                    CAPI_LOG_INFO("\tLW_diagnostics tr phase   %d \r\n", diag_info_ptr->tr_phase);
                    if (return_result != RR_SUCCESS) {
                        CAPI_LOG_ERROR("LW failed to get tr phase\n");
                        return return_result;
                    }

                    /* linktime  */
                    return_result = plp_millenio_capi_lw_get_linkup_time(&lw_phy, &(diag_info_ptr->link_time));
                    CAPI_LOG_INFO("\tLW_diagnostics linktime (ms)   %d \n", diag_info_ptr->link_time);
                    if (return_result != RR_SUCCESS) {
                        CAPI_LOG_ERROR("LW failed to get linkup time\n");
                        return return_result;
                    }

                    /* dpga_array[48];      */
                    plp_millenio_capi_lw_rd_dpga(&lw_phy, diag_info_ptr->dpga_array);
                    /* dpga_real[48]*/
                    for (idx = 0; idx < 48; idx++)
                        diag_info_ptr->dpga_real[idx] = 1 + (CAPI_FLOAT)diag_info_ptr->dpga_array[idx] / 128;
                    for (idx = 0; idx < 6; idx++) {
                        CAPI_LOG_INFO("\tLW_diagnostics DPGA   %d    %d    %d    %d    %d    %d    %d    %d \n",
                            diag_info_ptr->dpga_array[idx * 8], diag_info_ptr->dpga_array[idx * 8 + 1], diag_info_ptr->dpga_array[idx * 8 + 2], diag_info_ptr->dpga_array[idx * 8 + 3],
                            diag_info_ptr->dpga_array[idx * 8 + 4], diag_info_ptr->dpga_array[idx * 8 + 5], diag_info_ptr->dpga_array[idx * 8 + 6], diag_info_ptr->dpga_array[idx * 8 + 7]);
                    }
                    for (idx = 0; idx < 6; idx++) {
                        CAPI_LOG_INFO("\tLW_diagnostics DPGA real CAPI_FLOAT value   %f    %f    %f    %f    %f    %f    %f    %f \n",
                            diag_info_ptr->dpga_real[idx * 8], diag_info_ptr->dpga_real[idx * 8 + 1], diag_info_ptr->dpga_real[idx * 8 + 2], diag_info_ptr->dpga_real[idx * 8 + 3],
                            diag_info_ptr->dpga_real[idx * 8 + 4], diag_info_ptr->dpga_real[idx * 8 + 5], diag_info_ptr->dpga_real[idx * 8 + 6], diag_info_ptr->dpga_real[idx * 8 + 7]);
                    }

                    /*channel_id[8]*/
                    return_result = plp_millenio_capi_lw_get_channel_id(&lw_phy, diag_info_ptr->channel_id);
                    if (return_result != RR_SUCCESS){
                        CAPI_LOG_ERROR("\r\n LW_diagnostics dump channel_id failed\r\n");
                        return return_result;
                    }
                    CAPI_LOG_INFO("\tLW_diagnostics channel id[0]  %d  id[1]  %d  id[2]  %d  id[3]  %d\r\n", diag_info_ptr->channel_id[0], diag_info_ptr->channel_id[1],
                             diag_info_ptr->channel_id[2], diag_info_ptr->channel_id[3]);
                    CAPI_LOG_INFO("\tLW_diagnostics channel id[4]  %d  id[5]  %d  id[6]  %d  id[7]  %d\r\n", diag_info_ptr->channel_id[4], diag_info_ptr->channel_id[5],
                             diag_info_ptr->channel_id[6], diag_info_ptr->channel_id[7]);


                    /* adcclip_cnt  get        */
                    return_result = plp_millenio_capi_lw_cfg_adc_clip_read(&lw_phy, &diag_info_ptr->adcclip_cnt);
                    if (return_result != RR_SUCCESS){
                        CAPI_LOG_ERROR("\r\n LW_diagnostics dump adcclip_cnt failed\r\n");
                        return return_result;
                    }
                    CAPI_LOG_INFO("\tLW_diagnostics adcclip_cnt        %d \n", diag_info_ptr->adcclip_cnt);

                    return_result |= plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_RESUME_LINE_LANE_INGRESS);
                    if (return_result != RR_SUCCESS) {
                        CAPI_LOG_ERROR("Failed to send command to FW\n");
                        return return_result;
                    }
                    
                }
            }
            break;
        }
    }
    return (return_result);
}

/**
 * @brief      plp_millenio_lw_set_link_training_info(capi_phy_info_t*           phy_info_ptr,
 *                                         capi_lnktrn_info_t* link_trn_info_ptr)
 * @details    This API is used to set the link training configuration parameters
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: this pointer carries detail information necessary to identify the Phy
 * @param[in]  capi_lnktrn_info_t: pointer to the line side link training config parameters 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_link_training_info(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_info_t* link_trn_info_ptr, capi_an_config_t* an_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;        
    capi_port_entry_t *tport_ptr;
    capi_port_entry_t tport;
    
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;


    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                return_result = plp_millenio_lw_get_port_entry(phy_info_ptr, (1<<(lane_index)), &tport);
                if(return_result!=RR_SUCCESS) {
                    CAPI_LOG_ERROR("LW failed to get valid port mode infor %d\r\n", lane_index);
                    return return_result;
                }
                tport_ptr = &tport;
                /*check Link training type valid*/
                if (link_trn_info_ptr->lnktrn_en) {
                    if ((tport_ptr->line_cfg.modulation == (capi_modulation_t)CAPI_MODULATION_PAM4&& (link_trn_info_ptr->lnktrn_type == LNKTRN_CL72 || link_trn_info_ptr->lnktrn_type == LNKTRN_CL93)) ||
                        (tport_ptr->line_cfg.modulation == (capi_modulation_t)CAPI_MODULATION_NRZ && link_trn_info_ptr->lnktrn_type == LNKTRN_802_3CD))
                        return (RR_ERROR_WRONG_INPUT_VALUE);
                }
                if(plp_millenio_capi_lw_config_lnktraining_info(&lw_phy, (void *)link_trn_info_ptr) != RR_SUCCESS)
                    return (return_result);
                if(an_config_ptr != NULL){
                    hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_SYSCDR_FIRST, an_config_ptr->an_opposite_side_cdrlock&0x1);
                }
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                if (return_result != RR_SUCCESS)
                    return (return_result);
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (return_result);
}

/**
 * @brief      plp_millenio_lw_get_link_training_info(capi_phy_info_t*           phy_info_ptr,
 *                                         capi_lnktrn_info_t* link_trn_info_ptr)
 * @details    This API is used to get the link training configuration parameters
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: this pointer carries detail information necessary to identify the Phy
 * @param[out] link_trn_info_ptr: this pointer contains link training config parameters
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_link_training_info(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_info_t* link_trn_info_ptr)
{
    uint8_t lane_index, cl_init;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;
    uint32_t reg_link_trn;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                memset((void*)link_trn_info_ptr, 0, sizeof(capi_lnktrn_info_t));
                ERR_HSIP(reg_link_trn = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LINK_TRAINING));
                if (reg_link_trn) {
                    link_trn_info_ptr->lnktrn_en = CAPI_ENABLE;
                    ERR_HSIP(link_trn_info_ptr->lnktrn_type = (capi_lnktrn_type_t)(hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LINK_TRAINING) - 1));
                    if (link_trn_info_ptr->lnktrn_type == LNKTRN_802_3CD) {
                        ERR_HSIP(link_trn_info_ptr->cfg.pam_802_3.lnktrn_frm_size = (capi_lnktrn_frm_size_t)hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_FRAME_SIZE));
                        ERR_HSIP(link_trn_info_ptr->cfg.pam_802_3.lnktrn_init_cond = (capi_lnktrn_init_cond_t)hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_INIT_COND));
                    } else if (link_trn_info_ptr->lnktrn_type == LNKTRN_CL72 || link_trn_info_ptr->lnktrn_type == LNKTRN_CL93) {
                        ERR_HSIP(cl_init = (capi_lnktrn_init_cond_t)hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_INIT_COND));
                        link_trn_info_ptr->cfg.nrz_cl.lnktrn_cl_preset = (capi_lnktrn_cl72_cl93_preset_t)((cl_init & 0x2) >> 1);
                        link_trn_info_ptr->cfg.nrz_cl.lnktrn_cl_init = (capi_lnktrn_cl72_cl93_init_t)(cl_init & 0x1);
                    }
                    ERR_HSIP(link_trn_info_ptr->restart = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_RESTART));
                    ERR_HSIP(link_trn_info_ptr->linktrn_timer.disable_lt_timeout = (capi_enable_t)hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_DISABLE_TIMER));
                    ERR_HSIP(link_trn_info_ptr->linktrn_timer.lt_timer_duration = (capi_lt_timer_e)hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIG12_REG, CFG_LT_TIMER));                            
                } else {
                    link_trn_info_ptr->lnktrn_en = CAPI_DISABLE;
                }
                return (RR_SUCCESS);
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (return_result);
}
/**
 * @brief      plp_millenio_lw_get_link_training_status(capi_phy_info_t*             phy_info_ptr,
*                                            capi_link_training_status_t* link_trn_status_ptr)
 * @details    This API is used to get tx link training status.
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: this pointer carries detail information necessary to identify the Phy
 * @param[out] link_trn_status_ptr: this pointer contains the line side link training status params
 *             which needs to be populated
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_link_training_status(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_status_t* link_trn_status_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    common_lane_status_reg_t lane_status_reg;
    capi_lane_status_t capi_lane_st;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                memset((void*)link_trn_status_ptr, 0, sizeof(capi_lnktrn_status_t));
                ERR_HSIP(link_trn_status_ptr->lnktrn_en = (capi_enable_t)hsip_rd_field_(&lw_phy, LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_CONTROL_REGISTER_150, LINKTRN_IEEE_TRAINING_ENABLE));
                if (link_trn_status_ptr->lnktrn_en) {
                    ERR_HSIP(link_trn_status_ptr->lnktrn_frm_lck = hsip_rd_field_(&lw_phy, LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151, LINKTRN_IEEE_FRAME_LOCK));
                    ERR_HSIP(link_trn_status_ptr->lnktrn_recv_rdy = hsip_rd_field_(&lw_phy, LINKTRN_USER_RX_PAM_LINKTRNUR_STATUS0_REGISTER, LINKTRN_REMOTE_RX_READY));

                    return_result = plp_millenio_capi_send_fw_lane_command(phy_info_ptr,
                        lane_index,
                        CAPI_LANE_CMD_READ_STATUS_LINE_LANE,
                        &lane_status_reg);
                    capi_lane_st.bytes = (uint8_t)lane_status_reg.fields.status_return;

                    link_trn_status_ptr->lnktrn_err = (capi_lnktrn_err_t)capi_lane_st.lw.linktrn_err;
                    link_trn_status_ptr->lnktrn_done = (capi_linktrn_done_t)capi_lane_st.lw.linktrn_done;
                } else
                    return_result = RR_SUCCESS;
                return (return_result);
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (return_result);
}


/**
 * @brief      plp_millenio_lw_inject_prbs_error(capi_phy_info_t* phy_info_ptr, capi_prbs_err_inject_t* prbs_err_inj_ptr)
 * @details    This API is used to inject error into prbs
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  capi_prbs_err_inject_t: this parameter indicate the PRBS error strccuture
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_inject_prbs_error(capi_phy_info_t* phy_info_ptr, capi_prbs_err_inject_t* prbs_err_inj_ptr)
{
    uint32_t i;
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                for (i = 0; i < prbs_err_inj_ptr->inject_err_num; i++) {
                    hsip_wr_field_(&lw_phy, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_ERR_INS, 0);
                    hsip_wr_field_(&lw_phy, TLB_TX_PAM_PRBS_GEN_CONFIG, PRBS_GEN_ERR_INS, 1);
                }
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (RR_SUCCESS);
}

return_result_t plp_millenio_capi_lw_display_config(capi_phy_info_t* phy_info_ptr, capi_cfg_dump_level_t dump_level)
{
    uint8_t laneid;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (laneid = 0; laneid < max_lanes; laneid++) {
        if (phy_info_ptr->lane_mask & (0x01 << laneid)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_lw_dump_info(phy_info_ptr, dump_level);
                break;
            }
        }
    }

    return RR_SUCCESS;
}


/**
 * @brief    plp_millenio_capi_lw_output_recover_clk(capi_phy_info_t* phy_info_ptr, capi_chip_info_t* chip_info_ptr)
 * @details  This API is used to output recover LW clock
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] lw_rcvr_clk: this pointer contains LW recover clock defined by lw_output_recover_clk_cfg_t, which has 
 *                            clock divider
 * 
 * @return     returns the result of the called methode/function, RR_SUCCESS
 */
return_result_t plp_millenio_capi_lw_output_recover_clk(capi_phy_info_t* phy_info_ptr, lw_output_recover_clk_cfg_t* lw_rcvr_clk)
{
    uint8_t lane_index, clane;
    uint8_t  ams_rx[LW_RECOVER_CLOCK_BAUD_RATE_MAX][4] = {{0, 1, 0, 0}, {0, 0, 1, 1}, {0, 1, 0, 0}, {0, 0, 1, 1}};
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy, cblw_phy;

    if (phy_info_ptr->core_ip!=CORE_IP_LW && lw_rcvr_clk->clk_divider>=LW_RECOVER_CLOCK_BAUD_RATE_MAX)
       return (RR_ERROR_WRONG_INPUT_VALUE);
    
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)){
            clane = (lane_index<2)?0:3;
            plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
            plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &cblw_phy, clane);
                        
            /*1) lane 0 & 1 -- 0x58002C44, bit 10 -- 0 for lane 0, 1 for lane 1
               lane 2 & 3 -- 0x5800EC44, bit 10 -- 0 for lane 3, 1 for lane 2 */
            hsip_wr_field_(&cblw_phy, ANA_PLL_ANA_PLL_CTRL_17, TEST_CH_SEL, (lane_index==clane)?0:1);    
            
            /* 2) lane 0 & 1 -- 0x58002C14, bit 6
                  lane 2 & 3 -- 0x5800EC14, bit 6 
                       0 - RX (use this one)
                       1 - TX
            */
            hsip_wr_field_(&cblw_phy, ANA_PLL_ANA_PLL_CTRL_5, ANA_PLL_RSVD_76_76, 0x0);
            /*3) lane 0 & 1 -- 0x58002C24, bit 12 - 10
                 lane 2 & 3 -- 0x5800EC24, bit 12 - 10
                   001 - RX clock
            */
            hsip_wr_field_(&cblw_phy, ANA_PLL_ANA_PLL_CTRL_9, TEST_SEL, 0x1);
            /*4) lane 0 & 1 -- 0x58002C34, bit 12-10
                 lane 2 & 3 -- 0x5800EC34, bit 12-10 */
            /*
                We have options to output baud_rate/32, baud_rate/64, baud_rate/48 or baud_rate/96. 
                If they want baud_rate/64 or baud_rate/96, set ANA_PLL_ANA_PLL_CTRL_13, TEST_CH_DIV = 001, otherwise 000
            */
            switch(lw_rcvr_clk->clk_divider)
            {
            case LW_RECOVER_CLOCK_BAUD_RATE_D32:
            case LW_RECOVER_CLOCK_BAUD_RATE_D48:
                hsip_wr_field_(&cblw_phy, ANA_PLL_ANA_PLL_CTRL_13, TEST_CH_DIV, 0x0);
                break;
                case LW_RECOVER_CLOCK_BAUD_RATE_D64:
                case LW_RECOVER_CLOCK_BAUD_RATE_D96:
                hsip_wr_field_(&cblw_phy, ANA_PLL_ANA_PLL_CTRL_13, TEST_CH_DIV, 0x1);
                break;
            default:
            break;
            }
            
            /*After this, depending on which channel they want to have clock output, program that channel's following registers for the corresponding channels
            ANA_RX_ANA_RX_CTRL_1, ENB_CLK32T = 0 if they want /32 or /64; otherwise don't touch this bit
            ANA_RX_ANA_RX_CTRL_1, CTRL_32T_48T_TEST  = 1 if they want /32 or /64; 0 if they want /48 or /96
            ANA_RX_ANA_RX_CTRL_4, ANA_RX_RSVD_75_71 = 0 if they want /32 or /64; 1 if they want /48 or /96
            ANA_RX_ANA_RX_CTRL_3, EN_RX_TEST_CLK = 0 if they want /32 or /64; 1 if they want /48 or /96 */

            /*
                      
                 ams_rx[LW_RECOVER_CLOCK_BAUD_RATE_MAX][4] = {{0, 1, 0, 0}, {0, 0, 1, 1}, {0, 1, 0, 0}, {0, 0, 1, 1}};
            */
            if (lw_rcvr_clk->clk_divider==LW_RECOVER_CLOCK_BAUD_RATE_D32 || lw_rcvr_clk->clk_divider==LW_RECOVER_CLOCK_BAUD_RATE_D64)
                hsip_wr_field_(&lw_phy, ANA_RX_ANA_RX_CTRL_1, ENB_CLK32T, ams_rx[lw_rcvr_clk->clk_divider][0]);
            hsip_wr_field_(&lw_phy, ANA_RX_ANA_RX_CTRL_1, CTRL_32T_48T_TEST, ams_rx[lw_rcvr_clk->clk_divider][1]);
            hsip_wr_field_(&lw_phy, ANA_RX_ANA_RX_CTRL_4, ANA_RX_RSVD_75_71, ams_rx[lw_rcvr_clk->clk_divider][2]);
            hsip_wr_field_(&lw_phy, ANA_RX_ANA_RX_CTRL_3, EN_RX_TEST_CLK, ams_rx[lw_rcvr_clk->clk_divider][3]);
            
        }
    }
    
    return (RR_SUCCESS);
}

return_result_t plp_millenio_capi_get_lw_sticky_debug_info(capi_phy_info_t* phy_info_ptr, capi_dbg_info_t* sstatus_ptr)
{
    uint8_t lane_index;
    common_lane_status_reg_t lane_status_reg;
    capi_lane_dbg_sticky_status_t  lw_sst;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    return_result_t return_result = RR_SUCCESS;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                return_result = plp_millenio_capi_send_fw_lane_command(phy_info_ptr, lane_index, MODE_CHG_CMD_GET_LW_STICKY_STATUS, &lane_status_reg);
                if (return_result == RR_SUCCESS) {
                    lw_sst.bytes = (uint8_t)lane_status_reg.fields.status_return;
                    sstatus_ptr->lw_dbg.s_elos= lw_sst.lw.selos;
                    sstatus_ptr->lw_dbg.s_oplos= lw_sst.lw.soplos;
                    sstatus_ptr->lw_dbg.s_cdrlol= lw_sst.lw.scdrlol;
                    sstatus_ptr->lw_dbg.s_gplos = lw_sst.lw.sgplos;
                }
                return (return_result);
            }
            break;
        }
    }

    return (RR_ERROR_WRONG_INPUT_VALUE);
}

return_result_t plp_millenio_capi_lw_enable_copper_training(capi_phy_info_t* phy_info_ptr, lw_copper_lnktrn_cfg_t* cfg)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    phy_info_t lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                if(cfg->enable>1)
                    return RR_ERROR_WRONG_INPUT_VALUE;

                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, LW_EN_COPPER_TRN, (cfg->enable & 0x1));
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                if (return_result != RR_SUCCESS)
                    return return_result;
            }
        }
    }
    
    return (return_result);
}

return_result_t plp_millenio_capi_get_lw_txfir_level_shift(capi_phy_info_t* phy_info_ptr, capi_txfir_level_shift_t* tx_level)
{
    uint8_t lane_index, idx;
    int16_t coef = 0, coef_sum=0;
    int16_t lut_dac[4] = {0};
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;
    uint32_t reg_val;

    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                if(tx_level==NULL)
                    return RR_ERROR_WRONG_INPUT_VALUE;
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                ERR_HSIP(reg_val = hsip_rd_field_(&lw_phy, TX_FIR_CONFIG1, DAC_NL_MTAP));
                if(reg_val==0x2) {
                    ERR_HSIP(lut_dac[0] = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FIR_CONFIG1, 13, 7));
                    ERR_HSIP(lut_dac[1] = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FIR_CONFIG1, 6, 0));
                    ERR_HSIP(lut_dac[2] = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FIR_CONFIG2, 13, 7));
                    ERR_HSIP(lut_dac[3] = (int16_t)hsip_rd_field_signed(&lw_phy, TX_FIR_CONFIG2, 6, 0));
                }
                for(idx=0; idx<12; idx++) {
                    plp_millenio_capi_lw_tx_fir_coef_rd(&lw_phy, idx, &coef);
                    coef_sum += abs(coef);
                }
                tx_level->tx_level_n3 = coef_sum*(-3)/8 + 64 + lut_dac[0];
                tx_level->tx_level_n1 = coef_sum*(-1)/8 + 64 + lut_dac[1];
                tx_level->tx_level_p1 = coef_sum/8 + 64 + lut_dac[2];
                tx_level->tx_level_p3 = coef_sum*3/8 + 64 + lut_dac[3];
                return_result = RR_SUCCESS;
            }
        }
    }

    return (return_result);
}


return_result_t plp_millenio_capi_set_lw_txfir_level_shift(capi_phy_info_t* phy_info_ptr, capi_txfir_level_shift_t* tx_level)
{
    uint8_t lane_index, idx;
    int16_t coef=0, coef_sum=0;
    int16_t lut_dac[4] = {0};
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;

    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            coef_sum=0;
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                if(tx_level->tx_level_n1>127 || tx_level->tx_level_n3>127 || tx_level->tx_level_p1>127 ||tx_level->tx_level_p3>127)
                    return RR_ERROR_WRONG_INPUT_VALUE;
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                for(idx=0; idx<12; idx++) {
                    plp_millenio_capi_lw_tx_fir_coef_rd(&lw_phy, idx, &coef);
                    coef_sum += abs(coef);
                }

                lut_dac[0] = tx_level->tx_level_n3 - coef_sum*(-3)/8 - 64;
                lut_dac[1] = tx_level->tx_level_n1 - coef_sum*(-1)/8 - 64;
                lut_dac[2] = tx_level->tx_level_p1 - coef_sum/8 - 64;
                lut_dac[3] = tx_level->tx_level_p3 - coef_sum*3/8 - 64;

                hsip_wr_field_(&lw_phy, TX_FIR_CONFIG1, DAC_NL_MTAP, 0x2);
                hsip_wr_field_(&lw_phy, TX_FIR_CONFIG1, LUT_DAC_NL_00, lut_dac[0]);
                hsip_wr_field_(&lw_phy, TX_FIR_CONFIG1, LUT_DAC_NL_01, lut_dac[1]);
                hsip_wr_field_(&lw_phy, TX_FIR_CONFIG2, LUT_DAC_NL_10, lut_dac[2]);
                hsip_wr_field_(&lw_phy, TX_FIR_CONFIG2, LUT_DAC_NL_11, lut_dac[3]);
                return_result = RR_SUCCESS;
            }
        }
    }

    return (return_result);
}


return_result_t plp_millenio_capi_config_lw_lnktrn(capi_phy_info_t* phy_info_ptr, capi_lnktrn_cfg_t* cfg)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t     lw_phy;

    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                if(cfg->opposite_cdr_first>1)
                    return RR_ERROR_WRONG_INPUT_VALUE;

                hsip_wr_field_(&lw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_SYSCDR_FIRST, cfg->opposite_cdr_first);
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                if (return_result != RR_SUCCESS)
                    return return_result;
            }
        }
    }

    return (return_result);
}


return_result_t plp_millenio_lw_send_cmd_to_fw(capi_phy_info_t* phy_info_ptr, mode_change_command_t cmd)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, cmd);
                if (return_result != RR_SUCCESS)
                    return return_result;
            }
        }
    }

    return (return_result);
}


/**
 * @brief    lw_send_suspend_lw_ingress_cmd(capi_phy_info_t* phy_info_ptr, capi_direction_t direction)
 * @details  This API is used to suspend LW INGRESS
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * 
 * @return     returns the result of the called methode/function, RR_SUCCESS
 */
return_result_t plp_millenio_lw_send_suspend_lw_cmd(capi_phy_info_t* phy_info_ptr, capi_direction_t direction)
{
    return_result_t return_result = RR_SUCCESS;
    if(direction==DIR_INGRESS || direction==DIR_BOTH)
        return_result = plp_millenio_lw_send_cmd_to_fw(phy_info_ptr, MODE_CHG_CMD_SUSPEND_LINE_LANE_INGRESS);
    if(direction==DIR_EGRESS || direction==DIR_BOTH)
        return_result = plp_millenio_lw_send_cmd_to_fw(phy_info_ptr, MODE_CHG_CMD_SUSPEND_LINE_LANE_EGRESS);

    return (return_result);
}



/**
 * @brief    plp_millenio_lw_send_resume_lw_cmd(capi_phy_info_t* phy_info_ptr, capi_direction_t direction)
 * @details  This API is used to suspend LW INGRESS
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * 
 * @return     returns the result of the called methode/function, RR_SUCCESS
 */
return_result_t plp_millenio_lw_send_resume_lw_cmd(capi_phy_info_t* phy_info_ptr, capi_direction_t direction)
{
    return_result_t return_result = RR_SUCCESS;
    if(direction==DIR_INGRESS || direction==DIR_BOTH)
        return_result = plp_millenio_lw_send_cmd_to_fw(phy_info_ptr, MODE_CHG_CMD_RESUME_LINE_LANE_INGRESS);
    if(direction==DIR_EGRESS || direction==DIR_BOTH)
        return_result = plp_millenio_lw_send_cmd_to_fw(phy_info_ptr, MODE_CHG_CMD_RESUME_LINE_LANE_EGRESS);

    return (return_result);
}


/**
 * @brief      plp_millenio_lw_set_berlinetta_mode(capi_phy_info_t* phy_info_ptr, uint8_t enable)
 * @details    This API is used to set LW to berlinetta compatible mode
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable: 1: enable this feature; 0 : disable this feature
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_berlinetta_mode(capi_phy_info_t* phy_info_ptr, uint8_t enable)
{
    uint8_t lane_index;
    return_result_t return_result = RR_SUCCESS;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            
            if (phy_info_ptr->core_ip == CORE_IP_LW || phy_info_ptr->core_ip==CORE_IP_ALL ) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

                hsip_wr_field_(&lw_phy,  COMMON_LW_LANE_CONFIGA_REG, BERLINETTA_COMPATIBLE, enable);
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                if (return_result != RR_SUCCESS)
                   return (return_result);
            } else {
                return (RR_ERROR_WRONG_INPUT_VALUE);
            }
        }
    }
    return (RR_SUCCESS);
}



/**
 * @brief      plp_millenio_lw_get_berlinetta_mode(capi_phy_info_t* phy_info_ptr, uint8_t* enable)
 * @details    This API is used to get the Berlinetta compatible mode <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] enable: this pointer return Berlinetta Compatible mode
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_berlinetta_mode(capi_phy_info_t* phy_info_ptr, uint8_t* enable)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    capi_phy_info_t lw_phy;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {

            if (phy_info_ptr->core_ip == CORE_IP_LW || phy_info_ptr->core_ip==CORE_IP_ALL) /* LW side process */
            {
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);

               ERR_HSIP(*enable = hsip_rd_field_(&lw_phy, COMMON_LW_LANE_CONFIGA_REG, BERLINETTA_COMPATIBLE));
            }
        }
    }

    return (RR_SUCCESS);
}

return_result_t plp_millenio_lw_get_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_SUCCESS;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    common_lw_lane_config9_reg_t config9 = {0};
    phy_info_t      fw_phy;
    uint8_t master_lane_index=0xff;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        /* If this lane is in the port */
        if ((phy_info_ptr->lane_mask & (0x01 << lane_index))) {
            plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &fw_phy, lane_index);
            ERR_HSIP(config9.words = (uint16_t)hsip_rd_reg_(&fw_phy, COMMON_LW_LANE_CONFIG9_REG));
            /* Is it the first lane in the port */
            if(master_lane_index == 0xff){
                master_lane_index = 0;
            } else {
                master_lane_index++;
            }
            /* Check if this is  the master lane  */
            if(config9.fields.an_master_lane){
                /* This is the master so read the abilities and pass it on */
                an_config_ptr->an_master_lane = master_lane_index;
                ERR_HSIP(an_config_ptr->auto_neg_on = (uint16_t)hsip_rd_field_(&fw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_AUTO_NEG));
            
                ERR_HSIP(config9.words = (uint16_t)hsip_rd_reg_(&fw_phy, COMMON_LW_LANE_CONFIG9_REG));
                an_config_ptr->an_req =  (capi_lw_an_req_t)(config9.fields.an_req);
                an_config_ptr->an_fec =  (uint8_t)(config9.fields.an_fec); 
                an_config_ptr->pause =  (capi_an73_pause_t)(config9.fields.an_pause); 
                return_result = RR_SUCCESS;
                break;
            }
        }
    }
    return (return_result);
}



void plp_millenio_configure_LT(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr, capi_lnktrn_info_t* lnktrn_info)
{
    capi_lw_an_req_t an_req = an_config_ptr->an_req;
    uint32_t auto_neg_on = an_config_ptr->auto_neg_on;
    if(an_config_ptr->an_only_endis ){
        capi_an_config_t an_config;
        memset(&an_config, 0, sizeof(capi_an_config_t));
        plp_millenio_lw_get_an_config(phy_info_ptr, &an_config);
        an_req = an_config.an_req;
    }
    if(auto_neg_on){
        lnktrn_info->lnktrn_en =CAPI_ENABLE;
    } else {
        lnktrn_info->lnktrn_en = CAPI_DISABLE;
    }
    switch(an_req){
    case CAPI_R_IEEE_10G_KR:
    case CAPI_R_IEEE_40G_KR4:
    case CAPI_R_IEEE_40G_CR4:
        lnktrn_info->lnktrn_type = LNKTRN_CL72;
        lnktrn_info->cfg.nrz_cl.lnktrn_cl_init = LNKTRN_CL_INIT_NORMAL;
        lnktrn_info->cfg.nrz_cl.lnktrn_cl_preset = LNKTRN_CL_PRESET_NORMAL;
        break;
    case CAPI_R_IEEE_25G_CR1KR1:
    case CAPI_R_IEEE_25G_CRSKRS:
    case CAPI_R_C50G_25G_CR1KR1:
    case CAPI_R_C50G_50G_CR2KR2:
    case CAPI_R_IEEE_100G_CR4:
    case CAPI_R_IEEE_100G_KR4:
    case CAPI_R_BAM_50G_BRCM_FEC_544_CR2_KR2:
    case CAPI_R_BAM_100G_BRCM_KR4_CR4:
    case CAPI_R_BAM_100G_BRCM_NO_FEC_X4:
        lnktrn_info->lnktrn_type = LNKTRN_CL93;
        lnktrn_info->cfg.nrz_cl.lnktrn_cl_init = LNKTRN_CL_INIT_NORMAL;
        lnktrn_info->cfg.nrz_cl.lnktrn_cl_preset = LNKTRN_CL_PRESET_NORMAL;
        break;
    case CAPI_R_BAM_200G_BRCM_KR4_CR4:
    case CAPI_R_BAM_100G_BRCM_FEC_528_KR2_CR2:
    case CAPI_R_BAM_100G_BRCM_NO_FEC_KR2_CR2:
    case CAPI_R_IEEE_50GKRCR:
    case CAPI_R_IEEE_100GKR2CR2:
    case CAPI_R_IEEE_200GKR4CR4:
    case CAPI_R_C50G_50G_X8:
        lnktrn_info->lnktrn_type = LNKTRN_802_3CD;
        lnktrn_info->cfg.pam_802_3.lnktrn_frm_size = LNKTRN_FRM_SIZE_16K;
        lnktrn_info->cfg.pam_802_3.lnktrn_init_cond = LNKTRN_INIT_COND_NO;
        break;
  
    case CAPI_R_INCOMPATIBLE:
        break;
    }
    plp_millenio_lw_set_link_training_info(phy_info_ptr, lnktrn_info, an_config_ptr);
}



return_result_t plp_millenio_lw_set_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy;
    common_lw_lane_config9_reg_t config9 = {0};
    uint8_t lane_port_base_index=0xff;
    capi_lnktrn_info_t lnktrn_info;

    memset(&lnktrn_info, 0, sizeof(capi_lnktrn_info_t));
    
     
    

    /* Iterate for all LW lanes in the lane mask for the port */
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        /* want to just enable/disable AN without updating configuration */
        if(an_config_ptr->an_only_endis){
            /* Only if this is the lane in this port then 
            locate the master lane and set the AN Enable/Disable */
            if ( (phy_info_ptr->lane_mask & (0x01 << lane_index)) ){
                /* uint16_t master_lane = 0;*/
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &fw_phy, lane_index);
                ERR_HSIP(config9.words = (uint16_t)hsip_rd_reg_(&fw_phy, COMMON_LW_LANE_CONFIG9_REG));
                /* If this is the master lane then apply AN enable/disable */
                if(config9.fields.an_master_lane){
                    CAPI_LOG_INFO("\n Serdes_lane_%d plp_millenio_lw_set_an_config en/dis: \n", lane_index);
                    if(an_config_ptr->auto_neg_on){
                        plp_millenio_configure_LT(phy_info_ptr, an_config_ptr, &lnktrn_info);
                        hsip_wr_field_(&fw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_AUTO_NEG, an_config_ptr->auto_neg_on);
                        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    } else {
                        
                        hsip_wr_field_(&fw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_AUTO_NEG, an_config_ptr->auto_neg_on);
                        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                        plp_millenio_configure_LT(phy_info_ptr, an_config_ptr, &lnktrn_info);
                        
                    }
                    break;
                }
            }
        } else {
            /* Locate the master lane and set the complete AN config */
            if ( (phy_info_ptr->lane_mask & (0x01 << lane_index)) )
            {
                /* Get the port base index since master lane is relative to the begining of the port */
                if(lane_port_base_index == 0xff)
                    lane_port_base_index= lane_index;
                /* If this is the master lane */
                if((lane_port_base_index + an_config_ptr->an_master_lane) == lane_index ){ 
                    CAPI_LOG_INFO("\n Serdes_lane_%d plp_millenio_lw_set_an_config: \n", lane_index);
                    plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &fw_phy, lane_index);
                    /* update the AN related lane configuration */
                    config9.fields.an_req = an_config_ptr->an_req;
                    config9.fields.an_fec = an_config_ptr->an_fec;
                    config9.fields.an_pause = an_config_ptr->pause;
                    config9.fields.an_opp_side_cdr_lock = an_config_ptr->an_opposite_side_cdrlock;
                    config9.fields.an_master_lane = 1;
                    hsip_wr_reg_(&fw_phy, COMMON_LW_LANE_CONFIG9_REG, config9.words);
                    if(an_config_ptr->auto_neg_on){
                        plp_millenio_configure_LT(phy_info_ptr, an_config_ptr, &lnktrn_info);
                        hsip_wr_field_(&fw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_AUTO_NEG, an_config_ptr->auto_neg_on);
                        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                    } else {
                        hsip_wr_field_(&fw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_AUTO_NEG, an_config_ptr->auto_neg_on);
                        return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 1<<lane_index, MODE_CHG_CMD_SET_LINE_MODE);
                        plp_millenio_configure_LT(phy_info_ptr, an_config_ptr, &lnktrn_info);
                    }
                    break;
                }
            }
        }
    }
    
    return (return_result);
}

/* Initialize the AN GP rgs on the LW side */
return_result_t plp_millenio_lw_init_an_config(capi_phy_info_t* phy_info_ptr, uint16_t lw_lane_mask)
{
    uint8_t lane_index;
    uint16_t        max_lanes;
    phy_info_t      fw_phy;
    phy_info_t      lw_phy;

    /* Create a phy info object to initialize BH side AN config  */
    memcpy(&lw_phy, phy_info_ptr, sizeof(phy_info_t));
    lw_phy.core_ip = CORE_IP_LW;
    lw_phy.lane_mask = lw_lane_mask;
    max_lanes = MAX_LANES(&lw_phy);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        /* If this lane is in the port */
        if ((lw_phy.lane_mask & (0x01 << lane_index))) {
            plp_millenio_capi_util_get_lw_phy_info(&lw_phy, &fw_phy, lane_index);
            hsip_wr_reg_(&fw_phy, COMMON_LW_LANE_CONFIG9_REG, 0);
            hsip_wr_field_(&fw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_AUTO_NEG, 0);
            hsip_wr_field_(&fw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LINK_TRAINING, 0);
            hsip_wr_field_(&fw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_FRAME_SIZE, 0);
            hsip_wr_field_(&fw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_INIT_COND, 0);
            hsip_wr_field_(&fw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_RESTART, 0);
            hsip_wr_field_(&fw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_DISABLE_TIMER, 0);
            hsip_wr_field_(&fw_phy, COMMON_LW_LANE_CONFIG12_REG, CFG_LT_TIMER,0);
            hsip_wr_field_(&fw_phy, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_SYSCDR_FIRST, 1);
        }
    }
    return RR_SUCCESS;
}
static return_result_t plp_millenio_host_lw_get_dmode(capi_phy_info_t* phy_info_ptr, uint8_t lane_index, uint8_t *slc_mode)
{
    uint8_t modulation;
    return_result_t return_result;
    capi_port_entry_t tport;
    uint16_t reg_val;

    /* modulation;              */
    return_result = plp_millenio_lw_get_port_entry(phy_info_ptr, (1<<(lane_index)), &tport);
    if(return_result!=RR_SUCCESS) {
        CAPI_LOG_ERROR("LW failed to get valid port mode infor %d\n", lane_index);
        return return_result;
    }
    modulation = tport.line_cfg.modulation;
    if (modulation) {
        ERR_HSIP(reg_val = hsip_rd_field_(phy_info_ptr, EQ_EQ_CTRL_0, ESLICING_MODE));
        if (reg_val)
            *slc_mode = DMODE_EPAM4;
        else
            *slc_mode = DMODE_PAM4;
    } else {
        ERR_HSIP(reg_val = hsip_rd_field_(phy_info_ptr, EQ_EQ_CTRL_0, EXTENDED_PAM2_MODE));
        if (reg_val)
            *slc_mode = DMODE_EPAM2;
        else
            *slc_mode = DMODE_NRZ;
    }
    return RR_SUCCESS;
}
/**
 * @brief  plp_millenio_host_lw_calculate_brcm_snr(capi_phy_info_t* phy_info_ptr, usr_lw_level_snr_value_t* snr_ptr)
 *
 * @details Calculate SNR from MSE Value  SNR = 10 log (signal_value) - 10 log (MSE/2^28)
 *
 * @param[in] phy_info_ptr  phy_info containing device base address and port
 * @param[out] snr_ptr:     calculated SNR value
 * 
 * @return return_result_t
 */
static return_result_t plp_millenio_host_lw_calculate_brcm_snr(capi_phy_info_t* phy_info_ptr,
    usr_lw_level_snr_value_t* snr_ptr, uint8_t slc_mode)
{
    return_result_t return_result;
    CAPI_DOUBLE snr;

    return_result = plp_millenio_capi_lw_get_snr(phy_info_ptr, slc_mode, &snr);
    snr_ptr->brcm_snr_value = (CAPI_FLOAT)snr;

    return return_result;
}

/**
 * @brief  CAPI_DOUBLE plp_millenio_host_lw_calculate_sigma(ffe_slc_mode_t slc_mode, uint32_t mse_val)
 *
 * @details Calculate sigma from MSE Value  sigma = sqrt(mse)
 *
 * @param[in] slc_mode:    slicer mode
 * @param[in] mse_val:    32-bit MSE Value from FFE or DFE
 *
 * @return sigma value in CAPI_DOUBLE*
 */
static CAPI_DOUBLE plp_millenio_host_lw_calculate_sigma(uint32_t mse_val)
{
    CAPI_DOUBLE mse_int;
    mse_int = ((CAPI_DOUBLE)mse_val) / (1 << 28);
    mse_int = sqrt(mse_int);
    if (mse_int == 0)
        mse_int = 0.0000001;
    return mse_int;
}
/**
 * @brief plp_millenio_host_lw_get_lvl_snr(phy_info_t* phy_info_ptr, uint8_t mode, usr_lw_level_snr_value_t *level_snr_value)
 * Calculate level snr value
 * @param[in]  phy_info_ptr  phy_info containing device base address and port
 * @param[out] level_snr_value: store snr level value
 * @return  0: RR_OK; 0xFF:RR_ERROR
 */
static return_result_t plp_millenio_host_lw_get_lvl_snr(phy_info_t* phy_info_ptr,
    usr_lw_level_snr_value_t *level_snr_value, uint8_t slc_mode)
{
    uint32_t mse_val;
    uint8_t lvl, i;
    /*uint8_t level_multiplier;*/

    switch (slc_mode) {
    case DMODE_NRZ:
        lvl = 2;
        /*level_multiplier = 3;*/    /* should be 0 and 3 */
        break;
    case DMODE_EPAM2:
        lvl = 3;
        /*level_multiplier = 3;*/   /* should be 0, 3 and 6 */
        break;
    case DMODE_PAM4:
        lvl = 4;
        break;
    case DMODE_EPAM4:
        lvl = 7;
        break;
    default:
        lvl = 4;
        break;
    }

    for (i = 0; i < lvl; i++) {
        hsip_wr_field_(phy_info_ptr, EQ_EQ_MSE_CTRL_0, MSE_STROBE, 0);
        hsip_wr_field_(phy_info_ptr, EQ_EQ_MSE_CTRL_0, MSE_STROBE, 1);
        hsip_wr_field_(phy_info_ptr, EQ_EQ_MSE_CTRL_1, MSE_LV, i);
        
        ERR_HSIP(mse_val = (uint32_t)hsip_rd_reg_(phy_info_ptr, EQ_SLICE_SLICE_MSE_STAT_1));
        ERR_HSIP(mse_val = ((mse_val << 16) | hsip_rd_reg_(phy_info_ptr, EQ_SLICE_SLICE_MSE_STAT_0)));
        
        level_snr_value->sigma_value[i] = (CAPI_FLOAT)plp_millenio_host_lw_calculate_sigma(mse_val);
            }
    return RR_SUCCESS;
}

/**
 * @brief  return_result_t plp_millenio_host_lw_calculate_lvl_snr(capi_phy_info_t* phy_info_ptr, usr_lw_level_snr_value_t* snr_ptr)
 *
 * @details Cacluate PAM4 SNR value according to CMIS spec Rev 4.0 7.1.2
 *   SNR = 10* log10(min{SNR0, SNR1, SNR2 }) where SNR[i]= (mu[i+1]- mu[i])/( sigma[i+1]+ sigma[i]), expressed in 1/256 dB units 
 *
 * @param[in] phy_info_ptr: pointer to Phy information
 * @param[out] snr_ptr: SNR value
 * @return return_result_t
 */
static return_result_t plp_millenio_host_lw_calculate_lvl_snr(capi_phy_info_t* phy_info_ptr, usr_lw_level_snr_value_t* snr_ptr, uint8_t dmode)
{
    CAPI_FLOAT snr0, snr1, snr2, min_snr;
    CAPI_FLOAT mu[4], sigma[4];
    uint8_t idx;

    for (idx = 0; idx < 4; idx++) {
        mu[idx] = snr_ptr->mu_value[idx];
        sigma[idx] = snr_ptr->sigma_value[idx];
    }
    snr0 = (mu[1] - mu[0]) / (sigma[1] + sigma[0]);
    min_snr = snr0;
    if (dmode == DMODE_PAM4) { 
        snr1 = (mu[2] - mu[1]) / (sigma[2] + sigma[1]);
        snr2 = (mu[3] - mu[2]) / (sigma[3] + sigma[2]);
        if (min_snr > snr1) min_snr = snr1;
        if (min_snr > snr2) min_snr = snr2;
    }
    snr_ptr->cmis_snr_value = (uint32_t)(256*10*log10(min_snr));
    
    // minimum histogram intensity between PAM levels is actually zero in which case this parameter would be infinite.
    // In this case the special value of FFFFh will be used
    snr_ptr->cmis_ltp_value = 0xFFFF;
    return RR_SUCCESS;
}

/**
 * @brief      plp_millenio_host_lw_get_usr_diagnostics(capi_phy_info_t* phy_info_ptr, capi_usr_diag_info_t* usr_diag_info_ptr)
 * @details    This API is used to get user diag information for Line side <BR>
 *             when core_ip is CORE_IP_LW, the LW will report below parameters: <BR>
 *                  snr: SNR value <BR>
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  usr_diag_info_ptr: a pointer which carries detail user diag information
 *
 * @return     returns the performance result of the called method/function
 */
return_result_t plp_millenio_host_lw_get_usr_diagnostics(capi_phy_info_t* phy_info_ptr, capi_usr_diag_info_t* vdm_info_ptr)
{
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint8_t lane_index, slc_mode;
    uint16_t idx, multiplier_idx;
    phy_info_t     lw_phy, lw_phy_cfg;
    usr_lw_level_snr_value_t level_snr_value;
    CAPI_FLOAT mu_values[4] = {-3.0, -1.0, 1.0, 3.0};
    CAPI_FLOAT ffe_slicer_multiplier[3] = {1.0, 2.0, 1.25};
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    for (idx = 0; idx < 4; idx++) {
        level_snr_value.sigma_value[idx] = 0.;
    }

    slc_mode = 0;

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                plp_millenio_host_lw_get_dmode(phy_info_ptr, lane_index, &slc_mode);
                if(slc_mode != DMODE_PAM4)
                    return RR_ERROR_FEATURE_NOT_SUPPORTED;
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy, lane_index);
                plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &lw_phy_cfg, lane_index);
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_SUSPEND_LINE_LANE_INGRESS);
                if (return_result != RR_SUCCESS)
                   return return_result;

                /* calculate Broadcom total SNR value */
                return_result = plp_millenio_host_lw_calculate_brcm_snr(&lw_phy, &vdm_info_ptr->type.diag_info_rx.value.level_snr_value, slc_mode);
                if (return_result != RR_SUCCESS) {
                    CAPI_LOG_ERROR("Failed to get BRCM SNR, lane %d\n", lane_index);
                    return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_RESUME_LINE_LANE_INGRESS);
                    if (return_result != RR_SUCCESS)
                       return return_result;
                }

                /* calculate CMIS SNR value */
                return_result = plp_millenio_host_lw_get_lvl_snr(&lw_phy, &level_snr_value, slc_mode);
                if (return_result == RR_SUCCESS) {
                    lw_phy_cfg.base_addr = TOP_PAM_AMBA_CH1;
                    ERR_HSIP(multiplier_idx = hsip_rd_field_(&lw_phy_cfg, COMMON_LW_LANE_CONFIG20_REG, FFE_SLICER_MULTIPLIER));
#if 0
                    if (multiplier_idx > 2) {
                        CAPI_LOG_ERROR("Wrong FFE_SLICER_MULTIPLIER lane %d\n", lane_index);
                        lane_ctrl_info.lane_ctrl = LANE_RESUME;
                        if (plp_millenio_capi_set_lane_ctrl_info(phy_info_ptr, &lane_ctrl_info)) {
                            CAPI_LOG_ERROR("Failed to resume lane %d\n", lane_index);
                            return RR_ERROR_IPC_HANDSHAKE_FAILED;
                        }
                        return RR_ERROR_BOUNDS;
                    }
#endif
                    for (idx = 0; idx < 4; idx++) {
                        vdm_info_ptr->type.diag_info_rx.value.level_snr_value.mu_value[idx] = mu_values[idx] * ffe_slicer_multiplier[multiplier_idx];
                        vdm_info_ptr->type.diag_info_rx.value.level_snr_value.sigma_value[idx] = level_snr_value.sigma_value[idx];
                    }
                    plp_millenio_host_lw_calculate_lvl_snr(&lw_phy, &vdm_info_ptr->type.diag_info_rx.value.level_snr_value, slc_mode);
                    CAPI_LOG_INFO("\tLW_diagnostics level mu value %f %f %f %f\n",
                        vdm_info_ptr->type.diag_info_rx.value.level_snr_value.mu_value[0],
                        vdm_info_ptr->type.diag_info_rx.value.level_snr_value.mu_value[1],
                        vdm_info_ptr->type.diag_info_rx.value.level_snr_value.mu_value[2],
                        vdm_info_ptr->type.diag_info_rx.value.level_snr_value.mu_value[3]);
                    CAPI_LOG_INFO("\tLW_diagnostics level sigma value %f %f %f %f\n",
                        vdm_info_ptr->type.diag_info_rx.value.level_snr_value.sigma_value[0],
                        vdm_info_ptr->type.diag_info_rx.value.level_snr_value.sigma_value[1],
                        vdm_info_ptr->type.diag_info_rx.value.level_snr_value.sigma_value[2],
                        vdm_info_ptr->type.diag_info_rx.value.level_snr_value.sigma_value[3]);
                } else {
                    CAPI_LOG_ERROR("Failed to get signal levels lane %d\n", lane_index);
                }
                return_result = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<lane_index, MODE_CHG_CMD_RESUME_LINE_LANE_INGRESS);
                if (return_result != RR_SUCCESS)
                   return return_result;
            }
            break;
        }
    }
    return (return_result);
}


/** pseudo FEC configure info */
typedef struct pfec_info_s {
    uint8_t md_clr_all;
    uint8_t md_lock_ovrd;
    uint8_t md_pfec_start;
    uint8_t md_pfec_tmax;
    uint16_t md_pfec_len;
    uint16_t md_pfec_lo;
    uint16_t md_pfec_md;
    uint16_t md_pfec_hi;
} pfec_info_t;

static return_result_t _plp_millenio_lw_set_pfec(phy_info_t* phy_info_ptr, pfec_info_t* pFEC_ptr)
{
    if(pFEC_ptr->md_pfec_start == 0 && pFEC_ptr->md_clr_all == 0) {
        hsip_wr_field_(phy_info_ptr, PFEC_PFEC_TOP_CTRL_REG, MD_PFEC_START, 0);
        hsip_wr_field_(phy_info_ptr, RX_RX_CLOCK_CONTROL, RXG_R20_CLK_EN, 0 );
        hsip_wr_field_(phy_info_ptr, RX_RX_CLOCK_CONTROL_2, RXG_PFEC_CLK_EN, 0 );
        hsip_wr_field_(phy_info_ptr, RX_RX_RESET_CONTROL_2, RXG_PFEC_RST, 1 );
    }
    else if(pFEC_ptr->md_pfec_start == 1 && pFEC_ptr->md_clr_all == 0) {
        uint16_t        pam4_mode = 0;
        
        ERR_HSIP(pam4_mode = hsip_rd_field_(phy_info_ptr, EQ_EQ_CTRL_0, PAM4_MODE));   
        hsip_wr_field_(phy_info_ptr, RX_RX_CLOCK_CONTROL, RXG_R20_CLK_EN, 1 );
        hsip_wr_field_(phy_info_ptr, RX_RX_CLOCK_CONTROL_2, RXG_PFEC_CLK_EN, 1 );
        hsip_wr_field_(phy_info_ptr, RX_RX_RESET_CONTROL_2, RXG_PFEC_RST, 0 );
        hsip_wr_reg_(phy_info_ptr, PFEC_PFEC_CONF_CTRL_2_REG, pFEC_ptr->md_pfec_len);
        hsip_wr_reg_(phy_info_ptr, PFEC_PFEC_CONF_CTRL_3_REG, pFEC_ptr->md_pfec_lo);
        hsip_wr_reg_(phy_info_ptr, PFEC_PFEC_CONF_CTRL_4_REG, pFEC_ptr->md_pfec_md);
        hsip_wr_reg_(phy_info_ptr, PFEC_PFEC_CONF_CTRL_5_REG, pFEC_ptr->md_pfec_hi);
        hsip_wr_field_(phy_info_ptr, PFEC_PFEC_CONF_CTRL_1_REG, MD_PFEC_TMAX, pFEC_ptr->md_pfec_tmax);
        hsip_wr_field_(phy_info_ptr, PFEC_PFEC_TOP_CTRL_REG, MD_LOCK_OVRD, pFEC_ptr->md_lock_ovrd);
        hsip_wr_field_(phy_info_ptr, PFEC_PFEC_TOP_CTRL_REG, MD_NRZ_MODE, (pam4_mode ? 0 : 1));
        hsip_wr_field_(phy_info_ptr, PFEC_PFEC_TOP_CTRL_REG, MD_PFEC_START, 0);
        hsip_wr_field_(phy_info_ptr, PFEC_PFEC_TOP_CTRL_REG, MD_PFEC_START, 1);
    }
    else if(pFEC_ptr->md_pfec_start == 0 && pFEC_ptr->md_clr_all == 1) {

        hsip_wr_field_(phy_info_ptr, PFEC_PFEC_TOP_CTRL_REG, MD_PFEC_START, 0);
        hsip_wr_field_(phy_info_ptr, PFEC_PFEC_TOP_CTRL_REG, MD_CLR_ALL, 1);
        hsip_wr_field_(phy_info_ptr, PFEC_PFEC_TOP_CTRL_REG, DEC_CLR_ALL, 1);
        hsip_wr_field_(phy_info_ptr, PFEC_PFEC_TOP_CTRL_REG, MD_CLR_ALL, 0);
        hsip_wr_field_(phy_info_ptr, PFEC_PFEC_TOP_CTRL_REG, DEC_CLR_ALL, 0);
        hsip_wr_field_(phy_info_ptr, PFEC_PFEC_TOP_CTRL_REG, MD_PFEC_START, 1);
    }
    else {
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }
    
    return (RR_SUCCESS);
}

static return_result_t _plp_millenio_lw_get_pmon_enable(phy_info_t* phy_info_ptr, uint8_t *pmon_enabled)
{
    capi_prbs_info_t capi_prbs_info = {0};
    return_result_t return_result;
	phy_info_t fw_phy = *phy_info_ptr;

    capi_prbs_info.ptype = CAPI_PRBS_LINE_WRAPPER;
    capi_prbs_info.direction = DIR_INGRESS;
    return_result = plp_millenio_capi_get_prbs_enable(&fw_phy, &capi_prbs_info);
    *pmon_enabled = capi_prbs_info.op.pen.enable;
    return return_result;
}

static return_result_t _plp_millenio_lw_get_pmon_lock_status(phy_info_t* phy_info_ptr, uint8_t *pmon_lock, uint8_t *pmon_lock_loss)
{
    capi_prbs_status_t capi_prbs_status = {0};
    return_result_t return_result;
	phy_info_t fw_phy = *phy_info_ptr;

    capi_prbs_status.prbs_type = CAPI_PRBS_LINE_WRAPPER;
    return_result = plp_millenio_capi_get_prbs_status(&fw_phy, &capi_prbs_status);
    *pmon_lock = capi_prbs_status.lock;
    *pmon_lock_loss = capi_prbs_status.lock_loss;
    return return_result;
}

return_result_t plp_millenio_lw_set_pfec_enable(phy_info_t* phy_info_ptr, uint8_t enable)
{
    pfec_info_t pfec_info = {0};
    
    if(enable) {
        pfec_info.md_pfec_start = 1;
        pfec_info.md_lock_ovrd = 0;
        pfec_info.md_pfec_tmax = 15;
        pfec_info.md_pfec_len = 68;
        pfec_info.md_pfec_lo = 0xffff;
        pfec_info.md_pfec_md = 0xffff;
        pfec_info.md_pfec_hi = 0xffff;
    }
    else {
        pfec_info.md_pfec_start = 0;
        pfec_info.md_clr_all = 0;
    }
    return _plp_millenio_lw_set_pfec(phy_info_ptr, &pfec_info);
}

return_result_t plp_millenio_lw_get_pfec_stats(phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr)
{
    capi_fec_rx_err_cnt_t *fec_stats_ptr = &capi_fec_dump_status_ptr->fec_a_err_cnt;
    uint8_t id, regcnt;
    phy_info_t lw_phy = *phy_info_ptr;
    kpr4fec_cnt_s cnt;
    uint32_t regaddress[16] = {
        PFEC_TOT_FRAMES_0ERR_LO_REG,
        PFEC_TOT_FRAMES_1ERR_LO_REG,
        PFEC_TOT_FRAMES_2ERR_LO_REG,
        PFEC_TOT_FRAMES_3ERR_LO_REG,
        PFEC_TOT_FRAMES_4ERR_LO_REG,
        PFEC_TOT_FRAMES_5ERR_LO_REG,
        PFEC_TOT_FRAMES_6ERR_LO_REG,
        PFEC_TOT_FRAMES_7ERR_LO_REG,
        PFEC_TOT_FRAMES_8ERR_LO_REG,
        PFEC_TOT_FRAMES_9ERR_LO_REG,
        PFEC_TOT_FRAMES_10ERR_LO_REG,
        PFEC_TOT_FRAMES_11ERR_LO_REG,
        PFEC_TOT_FRAMES_12ERR_LO_REG,
        PFEC_TOT_FRAMES_13ERR_LO_REG,
        PFEC_TOT_FRAMES_14ERR_LO_REG,
        PFEC_TOT_FRAMES_15ERR_LO_REG
    };

    memset(&cnt, 0, sizeof(kpr4fec_cnt_s));            
                
    hsip_wr_field_(&lw_phy, PFEC_PFEC_TOP_CTRL_REG, MD_LATCH_ALL, 0);
    hsip_wr_field_(&lw_phy, PFEC_PFEC_TOP_CTRL_REG, MD_LATCH_ALL, 1);
    hsip_wr_field_(&lw_phy, PFEC_PFEC_TOP_CTRL_REG, MD_LATCH_ALL, 0);
    
    ERR_HSIP(cnt.kpr4fec_tot_frame_cnt.err.err_cntr_lo = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_FRAMES_RCV_LO_REG));
    ERR_HSIP(cnt.kpr4fec_tot_frame_cnt.err.err_cntr_md = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_FRAMES_RCV_MD_REG));
    ERR_HSIP(cnt.kpr4fec_tot_frame_cnt.err.err_cntr_hi = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_FRAMES_RCV_HI_REG));
    
    ERR_HSIP(cnt.kpr4fec_tot_frame_uncorr_cnt.err.err_cntr_lo = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_FRAMES_UNCORR_LO_REG));
    ERR_HSIP(cnt.kpr4fec_tot_frame_uncorr_cnt.err.err_cntr_md = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_FRAMES_UNCORR_MD_REG));
    ERR_HSIP(cnt.kpr4fec_tot_frame_uncorr_cnt.err.err_cntr_hi = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_FRAMES_UNCORR_HI_REG));

    /* read sum of odd and even bit errors, shoudl we seperate them? */
    /*
    cnt.kpr4fec_tot_bits_corr_cnt[0].err.err_cntr_lo = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_BITS_CORR_LO_REG);
    cnt.kpr4fec_tot_bits_corr_cnt[0].err.err_cntr_md = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_BITS_CORR_MD_REG);
    cnt.kpr4fec_tot_bits_corr_cnt[0].err.err_cntr_hi = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_BITS_CORR_HI_REG);
    */
    ERR_HSIP(cnt.kpr4fec_tot_bits_corr_cnt[0].err.err_cntr_lo = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_BITS_EVN_LO_REG));
    ERR_HSIP(cnt.kpr4fec_tot_bits_corr_cnt[0].err.err_cntr_md = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_BITS_EVN_MD_REG));
    ERR_HSIP(cnt.kpr4fec_tot_bits_corr_cnt[0].err.err_cntr_hi = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_BITS_EVN_HI_REG));
    ERR_HSIP(cnt.kpr4fec_tot_bits_corr_cnt[1].err.err_cntr_lo = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_BITS_ODD_LO_REG));
    ERR_HSIP(cnt.kpr4fec_tot_bits_corr_cnt[1].err.err_cntr_md = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_BITS_ODD_MD_REG));
    ERR_HSIP(cnt.kpr4fec_tot_bits_corr_cnt[1].err.err_cntr_hi = (uint16_t)hsip_rd_reg_(&lw_phy, PFEC_TOT_BITS_ODD_HI_REG));
    
    for (id = 0; id < KP4_FEC_TOT_FRAMES_ERR_NUM; id++) {
        ERR_HSIP(cnt.kpr4fec_tot_frames_err_cnt[id].err.err_cntr_lo = (uint16_t)hsip_rd_reg_(&lw_phy, (regaddress[id])));
        ERR_HSIP(cnt.kpr4fec_tot_frames_err_cnt[id].err.err_cntr_md = (uint16_t)hsip_rd_reg_(&lw_phy, ((regaddress[id])+4)));
        ERR_HSIP(cnt.kpr4fec_tot_frames_err_cnt[id].err.err_cntr_hi = (uint16_t)hsip_rd_reg_(&lw_phy, ((regaddress[id])+8)));
    }
    
    /* FEC Counters */
    fec_stats_ptr->tot_bits_corr_cnt[0] = cnt.kpr4fec_tot_bits_corr_cnt[0].err_cnt;
    //fec_stats_ptr->tot_bits_corr_cnt[1] = 0;
    fec_stats_ptr->tot_bits_corr_cnt[1] = cnt.kpr4fec_tot_bits_corr_cnt[1].err_cnt;
    for (regcnt = 0; regcnt < FEC_TOT_FRAMES_ERR_NUM; regcnt++) {
        fec_stats_ptr->tot_frames_err_cnt[regcnt] = cnt.kpr4fec_tot_frames_err_cnt[regcnt].err_cnt;
    }
    fec_stats_ptr->tot_frame_rev_cnt = cnt.kpr4fec_tot_frame_cnt.err_cnt;
    fec_stats_ptr->tot_frame_uncorr_cnt = cnt.kpr4fec_tot_frame_uncorr_cnt.err_cnt;
    fec_stats_ptr->tot_frame_corr_cnt = fec_stats_ptr->tot_frame_rev_cnt - fec_stats_ptr->tot_frame_uncorr_cnt - fec_stats_ptr->tot_frames_err_cnt[0];

    capi_fec_dump_status_ptr->fec_ber.pre_fec_ber = 1;
    capi_fec_dump_status_ptr->fec_ber.post_fec_ber = 1;
    capi_fec_dump_status_ptr->fec_ber.post_fec_ber_proj = 1;
    plp_millenio_kp4_prbs_calculate_ber(capi_fec_dump_status_ptr, 1);  
    return RR_SUCCESS;
}


/* Start, Stop, Display PRBS Error Analyzer Projection */
return_result_t plp_millenio_lw_display_prbs_error_analyzer_proj(phy_info_t* phy_info_ptr, capi_prbs_error_proj_cmd_t cmd, uint16_t prbs_err_fec_size, uint8_t lane_index) 
{
    return_result_t return_result;
    uint8_t pmon_enabled, pmon_lock, pmon_lock_loss;
    capi_fec_dump_status_t capi_fec_dump_status;

    if (cmd == CAPI_PRBS_ERROR_PROJ_STOP) {
        return plp_millenio_lw_set_pfec_enable(phy_info_ptr, 0);
    }
    
    /* user should enable pmon before starting or get pfec stats */
    return_result = _plp_millenio_lw_get_pmon_enable(phy_info_ptr, &pmon_enabled);
    if (return_result != RR_SUCCESS || pmon_enabled == 0) {
        CAPI_LOG_ERROR("plp_millenio_lw_display_prbs_error_analyzer_proj error, PMON is not enabled\r\n");
        return RR_ERROR;
    }
    
    if (cmd == CAPI_PRBS_ERROR_PROJ_START) {
        return_result = plp_millenio_lw_set_pfec_enable(phy_info_ptr, 1);
    }
    else if (cmd == CAPI_PRBS_ERROR_PROJ_GET_DATA) {
        return_result = _plp_millenio_lw_get_pmon_lock_status(phy_info_ptr, &pmon_lock, &pmon_lock_loss);
        if (return_result != RR_SUCCESS) {
            CAPI_LOG_ERROR("plp_millenio_lw_display_prbs_error_analyzer_proj error, failed to get PMON status\r\n");
        }
        else {
            memset(&capi_fec_dump_status, 0, sizeof(capi_fec_dump_status_t));            
            capi_fec_dump_status.fec_type = (prbs_err_fec_size == 5440) ? CAPI_FEC_TYPE_RS544 : CAPI_FEC_TYPE_RS528;
            capi_fec_dump_status.fec_mode = CAPI_FEC_INGRESS;
            capi_fec_dump_status.fec_sts.fec_link_stat = pmon_lock ? CAPI_LINK_STATUS_UP : CAPI_LINK_STATUS_DOWN;
            capi_fec_dump_status.fec_sts.fec_link_stat_sticky = pmon_lock_loss ? CAPI_LINK_STATUS_DOWN : CAPI_LINK_STATUS_UP;
            return_result = plp_millenio_lw_get_pfec_stats(phy_info_ptr, &capi_fec_dump_status);
        }
    }
    else
        return_result = RR_ERROR_WRONG_INPUT_VALUE;

    return return_result;
}


return_result_t plp_millenio_capi_lw_prbs_error_analyzer_proj(capi_phy_info_t* phy_info_ptr, capi_prbs_error_proj_cmd_t cmd, uint16_t prbs_err_fec_size)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy;

    if (cmd != CAPI_PRBS_ERROR_PROJ_START && cmd != CAPI_PRBS_ERROR_PROJ_STOP && cmd != CAPI_PRBS_ERROR_PROJ_GET_DATA) {
        CAPI_LOG_ERROR("plp_millenio_capi_lw_prbs_error_analyzer_proj: invalid cmd \r\n", cmd);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }
    if (prbs_err_fec_size != 5440 && prbs_err_fec_size != 5280) {
        /* KP4 is 5440, KR4 is 5280 */
        CAPI_LOG_ERROR("plp_millenio_capi_lw_prbs_error_analyzer_proj: prbs_err_fec_size should be 5440 KP4 or 5280 KR4 \r\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &fw_phy, lane_index);
            if (plp_millenio_lw_display_prbs_error_analyzer_proj(&fw_phy, cmd, prbs_err_fec_size, lane_index) != RR_SUCCESS) {
                CAPI_LOG_ERROR("plp_millenio_capi_lw_prbs_error_analyzer_proj: failed on lane %u, cmd %d fec_size %u\n", lane_index, cmd, prbs_err_fec_size);
                return RR_ERROR_DIAGNOSTIC;
            }
        }
    }
    return RR_SUCCESS;   
}

