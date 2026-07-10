/**
 *
 * @file    capi_log.c
 * @author  Firmware Team
 * @date     02-03-2018
 * @version 1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   
 *
 * @section
 * 
 */
#include "capi_log.h"
#ifndef EXCLUDE_STD_HEADERS
#include <time.h>
#include <stdarg.h>
#endif

/** 
 * NOTE: 
 * 1. Assumption made that all the enums starts with value 0
 * and can be indexed directly with its value.
 * 2. Update the respective enum string array, when a enum is changed.
 * 3. enum having different values cannot use array of strings and may
 *    use switch case of if blocks to give the string values.
 */

static char plp_millenio_g_err_str[32] = "ERROR";
FILE *plp_millenio_f_hdnl = NULL;

#define VALIDATE_INPUT(val, enum_max)    \
    if ((((int)val) < 0) || (((int)val) > enum_max)) {\
        sprintf(plp_millenio_g_err_str, "ERROR (val 0x%x)", val); \
        return plp_millenio_g_err_str; \
    }

/**
 * @brief      plp_millenio_util_log_init()
 * @details     opens log file in the current directory
 *              File name format:
 *              capi_YYMMDD_HHMMSS.log
 *              If failed to open the log file, the logs will be printed
 *              on stdout.
 */
void plp_millenio_util_log_init()
{
    char   file_name[64];
    time_t rawtime;
    struct tm* timeinfo;
    char   time_str[20];

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    memset(&file_name[0], 0, sizeof(file_name));
    memset(&time_str[0], 0, sizeof(time_str));

    if (NULL != timeinfo)
        strftime(time_str, 20, "%Y%m%d_%H%M%S", timeinfo);

    sprintf(file_name, "capi_epdm_%s.log", time_str);

    plp_millenio_f_hdnl = fopen(file_name, "w");
    if (NULL == plp_millenio_f_hdnl)
        printf("Failed to open file %s\n", file_name);
}

/**
 * @brief      plp_millenio_util_log_close()
 * @details    Close the log file
 *
 */
void plp_millenio_util_log_close()
{
    if (plp_millenio_f_hdnl)
        fclose(plp_millenio_f_hdnl);
}

/**
 * @brief     plp_millenio_util_log
 * @details   logs given format onto stdout
 *
 * @return    int
 */
int plp_millenio_util_log(const char* fmt, ...)
{
    va_list argptr;
    va_start(argptr, fmt);
    if (NULL == plp_millenio_f_hdnl)
        vfprintf(stdout, fmt, argptr);
    else
        vfprintf(plp_millenio_f_hdnl, fmt, argptr);
    va_end(argptr);

    return 0;
}

/**
 * @brief      plp_millenio_util_log_time(char* module, char* logLevel)
 * @details    logs time and log level
 *
 * @param      logLevel
 */
void plp_millenio_util_log_time(char* module, char* logLevel)
{
    time_t rawtime;
    struct tm* timeinfo;
    char   time_str[20];

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    /*strftime(time_str, 20, "%Y-%m-%d %H:%M:%S", timeinfo);*/
    memset(&time_str[0], 0, sizeof(time_str));

    if (NULL != timeinfo)
        strftime(time_str, 20, "%H:%M:%S", timeinfo);
    plp_millenio_util_log("[%s][%s][%s] ", module, logLevel, time_str);
}

/**
 * @brief      plp_millenio_util_log_func(char* func, capi_phy_info_t* phy_info_ptr)
 * @details    logs phy_info details along with function name
 *
 * @param      func
 * @param      phy_info_ptr
 */
void plp_millenio_util_log_func(char* func, capi_phy_info_t* phy_info_ptr)
{
#ifndef PHYMOD_MILLENIO_SUPPORT
    time_t rawtime;
    struct tm* timeinfo;
    char   time_str[20];

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    /*strftime(time_str, 20, "%Y-%m-%d %H:%M:%S", timeinfo); */
    memset(&time_str[0], 0, sizeof(time_str));

    if (NULL != timeinfo)
        strftime(time_str, 20, "%H:%M:%S", timeinfo);

    plp_millenio_util_log("[cAPI][I][%s] %s: phy_id %d core_ip %s lane_mask 0x%x\n",
            time_str, func, phy_info_ptr->phy_id,
            plp_millenio_util_core_ip_str(phy_info_ptr->core_ip),
            phy_info_ptr->lane_mask);
#else
    plp_millenio_util_log("[cAPI] %s: phy_id %d core_ip %s lane_mask 0x%x\n",
            func, phy_info_ptr->phy_id,
            plp_millenio_util_core_ip_str(phy_info_ptr->core_ip),
            phy_info_ptr->lane_mask);
#endif
}

/**< core_ip_t num text for logging purpose */
static char plp_millenio_core_ip_text[CORE_IP_PEN_CFG+1][50] = {
    "CORE_IP_ALL",
    "CORE_IP_DW",
    "CORE_IP_LW",
    "CORE_IP_CLIENT",
    "CORE_IP_PCS_RCV",
    "CORE_IP_PCS_TMT",
    "CORE_IP_AM_LOCK_DSKW",
    "CORE_IP_KP4_KR4_FEC_DEC",
    "CORE_IP_DGBOX",
    "CORE_IP_XDEC_200G",
    "CORE_IP_XDEC",
    "CORE_IP_FEC_ENC_TOP",
    "CORE_IP_FEC_DEC_TOP",
    "CORE_IP_PCS_PREMUX",
    "CORE_IP_PCS_POSTMUX",
    "CORE_IP_PCS_DMUX_ING",
    "CORE_IP_TX_LNWRAP",
    "CORE_IP_RX_LNWRAP",
    "CORE_IP_FECENC_DMUX_ING",
    "CORE_IP_QUAD_SLV01",
    "CORE_IP_SLV2",
    "CORE_IP_PEN_CFG"
};
const char* plp_millenio_util_core_ip_str(core_ip_t core_ip)
{
    VALIDATE_INPUT(core_ip, CORE_IP_PEN_CFG);
    return plp_millenio_core_ip_text[core_ip];
}

/**< capi_direction_t enum to string */
static char plp_millenio_capi_direction_text[DIR_BOTH+1][20] = {
    "DIR_INGRESS",
    "DIR_EGRESS",
    "DIR_BOTH"
};
const char* plp_millenio_util_capi_direction_str(capi_direction_t dir)
{
    VALIDATE_INPUT(dir, DIR_BOTH);
    return plp_millenio_capi_direction_text[dir];
}

/**< enum capi_prbs_type_t to string */
static char plp_millenio_capi_prbs_type_text[CAPI_PRBS_SFEC+1][50] = {
    "CAPI_PRBS_LINE_WRAPPER",
    "CAPI_PRBS_BLACKHAWK",
    "CAPI_PRBS_FEC_INGRESS",
    "CAPI_PRBS_FEC_EGRESS",
    "CAPI_PRBS_KP4_CLIENT",
    "CAPI_PRBS_KP4_LINE",
    "CAPI_PRBS_SFEC",
};

const char* plp_millenio_util_capi_prbs_type_str(capi_prbs_type_t ptype)
{
    VALIDATE_INPUT(ptype, CAPI_PRBS_SFEC);
    return plp_millenio_capi_prbs_type_text[ptype];
}

/**< enum capi_bh_prbs_poly_t to string */
static char plp_millenio_capi_bh_prbs_poly_text[CAPI_BH_PRBS_POLY_COUNT][50] = {
    "CAPI_BH_PRBS_POLY_7",
    "CAPI_BH_PRBS_POLY_9",
    "CAPI_BH_PRBS_POLY_11",
    "CAPI_BH_PRBS_POLY_15",
    "CAPI_BH_PRBS_POLY_23",
    "CAPI_BH_PRBS_POLY_31",
    "CAPI_BH_PRBS_POLY_58",
    "CAPI_BH_PRBS_POLY_49",
    "CAPI_BH_PRBS_POLY_10",
    "CAPI_BH_PRBS_POLY_20",
    "CAPI_BH_PRBS_POLY_13"
};
const char* plp_millenio_util_capi_bh_prbs_poly_str(capi_bh_prbs_poly_t poly)
{
    VALIDATE_INPUT(poly, CAPI_BH_PRBS_POLY_13);
    return plp_millenio_capi_bh_prbs_poly_text[poly];
}

/**< enum capi_lw_prbs_mon_poly_t to string */
static char plp_millenio_capi_lw_prbs_mon_poly_text[CAPI_LW_PRBS_MON_POLY_COUNT][50] = {
    "CAPI_LW_PRBS_MON_POLY_58",
    "CAPI_LW_PRBS_MON_POLY_31",
    "CAPI_LW_PRBS_MON_POLY_7",
    "CAPI_LW_PRBS_MON_POLY_9",
    "CAPI_LW_PRBS_MON_POLY_10",
    "CAPI_LW_PRBS_MON_POLY_11",
    "CAPI_LW_PRBS_MON_POLY_13",
    "CAPI_LW_PRBS_MON_POLY_15",
    "CAPI_LW_PRBS_MON_POLY_20",
    "CAPI_LW_PRBS_MON_POLY_23",
    "CAPI_LW_PRBS_MON_POLY_49"
};
const char* plp_millenio_util_capi_lw_prbs_mon_poly_str(capi_lw_prbs_mon_poly_t poly)
{
    VALIDATE_INPUT(poly, CAPI_LW_PRBS_MON_POLY_49);
    return plp_millenio_capi_lw_prbs_mon_poly_text[poly];
}

/**< enum capi_lw_prbs_gen_poly_t to string */
static char plp_millenio_capi_lw_prbs_gen_poly_text[CAPI_LW_PRBS_GEN_POLY_COUNT][50] = {
    "CAPI_LW_PRBS_GEN_POLY_7",
    "CAPI_LW_PRBS_GEN_POLY_9",
    "CAPI_LW_PRBS_GEN_POLY_11",
    "CAPI_LW_PRBS_GEN_POLY_15",
    "CAPI_LW_PRBS_GEN_POLY_23",
    "CAPI_LW_PRBS_GEN_POLY_31",
    "CAPI_LW_PRBS_GEN_POLY_58",
    "CAPI_LW_PRBS_GEN_POLY_49",
    "CAPI_LW_PRBS_GEN_POLY_13",
    "CAPI_LW_PRBS_GEN_POLY_10",
    "CAPI_LW_PRBS_GEN_POLY_20"
};
const char* plp_millenio_util_capi_lw_prbs_gen_poly_str(capi_lw_prbs_gen_poly_t poly)
{
    VALIDATE_INPUT(poly, CAPI_LW_PRBS_GEN_POLY_20);
    return plp_millenio_capi_lw_prbs_gen_poly_text[poly];
}

static char plp_millenio_capi_fec_prbs_gen_poly_text[CAPI_FEC_PRBS_GEN_POLY_COUNT][50] = {
    "CAPI_FEC_PRBS_GEN_POLY_58",
    "CAPI_FEC_PRBS_GEN_POLY_31"
};
const char* plp_millenio_util_capi_fec_prbs_gen_poly_str(capi_fec_prbs_gen_poly_t poly)
{
    VALIDATE_INPUT(poly, CAPI_FEC_PRBS_GEN_POLY_COUNT);
    return plp_millenio_capi_fec_prbs_gen_poly_text[poly];
}

/**< enum capi_enable_t to string */
static char plp_millenio_capi_enable_text[CAPI_ENABLE+1][20] = {
    "CAPI_DISABLE",
    "CAPI_ENABLE"
};

const char* plp_millenio_util_capi_enable_str(capi_enable_t enable)
{
    VALIDATE_INPUT(enable, CAPI_ENABLE);
    return plp_millenio_capi_enable_text[enable];
}

/**< enum capi_loopback_mode_t to string */
static char plp_millenio_loopback_mode_text[CAPI_LAST_LOOPBACK_MODE][50] = {
    "CAPI_GLOBAL_LOOPBACK_MODE",
    "CAPI_GLOBAL_PMD_LOOPBACK_MODE",
    "CAPI_GLOBAL_PCS_LOOPBACK_MODE",
    "CAPI_REMOTE_PMD_LOOPBACK_MODE",
    "CAPI_REMOTE_PCS_LOOPBACK_MODE",
    "CAPI_SYSTEM_GLOBAL_LOOPBACK_MODE",
    "CAPI_SYSTEM_GLOBAL_PMD_LOOPBACK_MODE",
    "CAPI_SYSTEM_GLOBAL_PCS_LOOPBACK_MODE",
    "CAPI_SYSTEM_REMOTE_PMD_LOOPBACK_MODE",
    "CAPI_SYSTEM_REMOTE_PCS_LOOPBACK_MODE"
};
const char* plp_millenio_util_capi_loopback_mode_str(capi_loopback_mode_t mode)
{
    VALIDATE_INPUT(mode, CAPI_SYSTEM_REMOTE_PCS_LOOPBACK_MODE);
    return plp_millenio_loopback_mode_text[mode];
}

/**< enum capi_polarity_t to string */
static char plp_millenio_capi_polarity_text[POLARITY_SWAP+1][20] = {
    "POLARITY_NOT_INVERT",
    "POLARITY_INVERT",
    "POLARITY_SWAP"
};
const char* plp_millenio_util_capi_polarity_str(capi_polarity_t polarity)
{
    VALIDATE_INPUT(polarity, POLARITY_SWAP);
    return plp_millenio_capi_polarity_text[polarity];
}

/**< enum capi_reset_mode_t to string */
static char plp_millenio_capi_reset_mode_text[CAPI_SOFT_RESET_MODE+1][32] = {
    "CAPI_HARD_RESET_MODE",
    "CAPI_SOFT_RESET_MODE"
};
const char* plp_millenio_util_capi_reset_mode_str(capi_reset_mode_t mode)
{
    VALIDATE_INPUT(mode, CAPI_SOFT_RESET_MODE);
    return plp_millenio_capi_reset_mode_text[mode];
}

/**< enum capi_download_mode_t to string */
static char plp_millenio_capi_download_mode_text[CAPI_DOWNLOAD_MODE_I2C_EEPROM+1][50] =  {
    "CAPI_DOWNLOAD_MODE_MDIO_SRAM",
    "CAPI_DOWNLOAD_MODE_I2C_SRAM",
    "CAPI_DOWNLOAD_MODE_MDIO_EEPROM",
    "CAPI_DOWNLOAD_MODE_I2C_EEPROM"
};
const char* plp_millenio_util_capi_download_mode_str(capi_download_mode_t mode)
{
    VALIDATE_INPUT(mode, CAPI_DOWNLOAD_MODE_I2C_EEPROM);
    return plp_millenio_capi_download_mode_text[mode];
}

/**< enum capi_media_type_t to string */
static char plp_millenio_capi_media_type_text[CAPI_MEDIA_TYPE_OPTICAL+1][50] = {
    "CAPI_MEDIA_TYPE_PCB_TRACE_BACK_PLANE",
    "CAPI_MEDIA_TYPE_COPPER_CABLE",
    "CAPI_MEDIA_TYPE_OPTICAL"
};
const char* plp_millenio_util_capi_media_type_str(capi_media_type_t type)
{
    VALIDATE_INPUT(type, CAPI_MEDIA_TYPE_OPTICAL);
    return plp_millenio_capi_media_type_text[type];
}

/**< enum capi_ref_clk_frq_mode_t to string */
static char plp_millenio_capi_ref_clk_frq_mode_text[CAPI_REF_CLK_FRQ_MAX][50] = {
    "CAPI_REF_CLK_FRQ_156_25_MHZ_ETHERNET",
    "CAPI_REF_CLK_FRQ_312_5_MHZ_ETHERNET",
    "CAPI_REF_CLK_FRQ_155_52_MHZ_WAN",
    "CAPI_REF_CLK_FRQ_311_04_MHZ_WAN",
    "CAPI_REF_CLK_FRQ_106_25_MHZ_FIBER",
    "CAPI_REF_CLK_FRQ_212_5_MHZ_FIBER",
    "CAPI_REF_CLK_FRQ_425_MHZ_FIBER",
    "CAPI_REF_CLK_FRQ_RESERVED",
    "CAPI_REF_CLK_FRQ_167_41_MHZ_OTU4_4"
};
const char* plp_millenio_util_capi_ref_clk_frq_mode_str(capi_ref_clk_frq_mode_t ref)
{
    VALIDATE_INPUT(ref, CAPI_REF_CLK_FRQ_167_41_MHZ_OTU4_4);
    return plp_millenio_capi_ref_clk_frq_mode_text[ref];
}

/**< enum capi_function_mode_t to string */
static char plp_millenio_capi_function_mode_text[CAPI_MODE_MAX][32] = {
    "CAPI_MODE_NONE",
    "CAPI_MODE_400G",
    "CAPI_MODE_200G",
    "CAPI_MODE_100G",
    "CAPI_MODE_50G",
    "CAPI_MODE_40G",
    "CAPI_MODE_25G",
    "CAPI_MODE_10G",
    "CAPI_MODE_1G"
};
const char* plp_millenio_util_capi_function_mode_str(capi_function_mode_t mode)
{
    VALIDATE_INPUT(mode, CAPI_MODE_1G);
    return plp_millenio_capi_function_mode_text[mode];
}

/**< enum capi_modulation_t to string */
static char plp_millenio_capi_modulation_text[CAPI_MODULATION_PAM4+1][50] = {
    "CAPI_MODULATION_NRZ",
    "CAPI_MODULATION_PAM4"
};
const char* plp_millenio_util_capi_modulation_str(capi_modulation_t mod)
{
    VALIDATE_INPUT(mod, CAPI_MODULATION_PAM4);
    return plp_millenio_capi_modulation_text[mod];
}

/**< enum capi_lane_data_rate_t to string */
static char plp_millenio_capi_lane_data_rate_text[CAPI_LANE_DATA_RATE_MAX][50] = {
    "CAPI_LANE_DATA_RATE_NONE",
    "CAPI_LANE_DATA_RATE_1P25",
    "CAPI_LANE_DATA_RATE_10P3125",
    "CAPI_LANE_DATA_RATE_20P625",
    "CAPI_LANE_DATA_RATE_25P78125",
    "CAPI_LANE_DATA_RATE_26P5625",
    "CAPI_LANE_DATA_RATE_27P95",
    "CAPI_LANE_DATA_RATE_28",
    "CAPI_LANE_DATA_RATE_51P5625",
    "CAPI_LANE_DATA_RATE_53P125",
    "CAPI_LANE_DATA_RATE_54",
    "CAPI_LANE_DATA_RATE_56",
    "CAPI_LANE_DATA_RATE_57"
};
const char* plp_millenio_util_capi_lane_data_rate_str(capi_lane_data_rate_t lrate)
{
    VALIDATE_INPUT(lrate, CAPI_LANE_DATA_RATE_MAX-1);
    return plp_millenio_capi_lane_data_rate_text[lrate];
}

/**< enum capi_fec_type_t to string */
static char plp_millenio_capi_fec_type_text[CAPI_FEC_TYPE_MAX][32] = {
    "CAPI_FEC_TYPE_PCS",
    "CAPI_FEC_TYPE_FC_FEC",
    "CAPI_FEC_TYPE_RS528",
    "CAPI_FEC_TYPE_RS544",
    "CAPI_FEC_TYPE_RS544_BRLNT",
    "CAPI_FEC_TYPE_NA"
};
const char* plp_millenio_util_capi_fec_type_str(capi_fec_type_t fec)
{
    VALIDATE_INPUT(fec, CAPI_FEC_TYPE_NA);
    return plp_millenio_capi_fec_type_text[fec];
}

static char plp_millenio_capi_command_text[COMMAND_TYPE_LPM_MODE+1][32] = {
    "COMMAND_TYPE_ADAPTATION_RESUME",
    "COMMAND_TYPE_RESET",
    "COMMAND_TYPE_REPEATER_MODE",
    "COMMAND_TYPE_RETIMER_MODE",
    "COMMAND_TYPE_LPM_MODE"
};

const char* plp_millenio_util_capi_command_str(capi_command_t cmd)
{
    VALIDATE_INPUT(cmd, COMMAND_TYPE_LPM_MODE);
    return plp_millenio_capi_command_text[cmd];
}

static char plp_millenio_capi_switch_text[CAPI_SWITCH_NONE+1][20] = {
    "CAPI_SWITCH_OFF",
    "CAPI_SWITCH_ON",
    "CAPI_SWITCH_TOGGLE",
    "CAPI_SWITCH_NONE"
};
const char* plp_millenio_util_capi_switch_str(capi_switch_t sw)
{
    VALIDATE_INPUT(sw, CAPI_SWITCH_NONE);
    return plp_millenio_capi_switch_text[sw];
}

static char plp_millenio_capi_bh_txfir_tap_enable_text[CAPI_PAM4_6TAP + 1][20] = {
    "CAPI_NRZ_LP_3TAP",
    "CAPI_NRZ_6TAP",
    "CAPI_PAM4_LP_3TAP",
    "CAPI_PAM4_6TAP"
};
const char* plp_millenio_util_capi_bh_txfir_tap_enable_str(capi_bh_txfir_tap_enable_t tap)
{
    VALIDATE_INPUT(tap, CAPI_PAM4_6TAP);
    return plp_millenio_capi_bh_txfir_tap_enable_text[tap];
}

static char plp_millenio_capi_lw_tx_precode_indep_text[CAPI_LW_INDEP_TX_PRECODE_ON+1][50] = {
    "CAPI_LW_INDEP_TX_PRECODE_DEFAULT",
    "CAPI_LW_INDEP_TX_PRECODE_OFF",
    "CAPI_LW_INDEP_TX_PRECODE_ON"
};
const char* plp_millenio_util_capi_lw_tx_precode_indep_str(capi_lw_tx_precode_indep_t pre)
{
    VALIDATE_INPUT(pre, CAPI_LW_INDEP_TX_PRECODE_ON);
    return plp_millenio_capi_lw_tx_precode_indep_text[pre];
}

static char plp_millenio_capi_lane_ctrl_text[LANE_TX_ELECTRICAL_IDLE_DISABLE+1][32] = {
    "LANE_RESET",
    "LANE_SQUELCH_ON",
    "LANE_SQUELCH_OFF",
    "LANE_TX_TRAFFIC_DISABLE",
    "LANE_TX_TRAFFIC_ENABLE",
    "LANE_TX_ELECTRICAL_IDLE_ENABLE",
    "LANE_TX_ELECTRICAL_IDLE_DISABLE"
};
const char* plp_millenio_util_capi_lane_ctrl_str(capi_lane_ctrl_t lane_ctrl)
{
    VALIDATE_INPUT(lane_ctrl, LANE_TX_ELECTRICAL_IDLE_DISABLE);
    return plp_millenio_capi_lane_ctrl_text[lane_ctrl];
}

static char plp_millenio_capi_lw_an_req_text[CAPI_R_C50G_50G_X8+1][50] = {
    "CAPI_R_INCOMPATIBLE",
    "CAPI_R_IEEE_10G_KR",
    "CAPI_R_IEEE_40G_KR4",
    "CAPI_R_IEEE_40G_CR4",
    "CAPI_R_IEEE_100G_KR4",
    "CAPI_R_IEEE_100G_CR4",
    "CAPI_R_IEEE_25G_CRSKRS",
    "CAPI_R_IEEE_25G_CR1KR1",
    "CAPI_R_C50G_25G_CR1KR1",
    "CAPI_R_C50G_50G_CR2KR2",
    "CAPI_R_IEEE_50GKRCR",
    "CAPI_R_IEEE_100GKR2CR2",
    "CAPI_R_IEEE_200GKR4CR4",
    "CAPI_R_BAM_50G_BRCM_FEC_544_CR2_KR2",
    "CAPI_R_BAM_200G_BRCM_KR4_CR4",
    "CAPI_R_BAM_100G_BRCM_KR4_CR4",
    "CAPI_R_BAM_100G_BRCM_FEC_528_KR2_CR2",
    "CAPI_R_BAM_100G_BRCM_NO_FEC_KR2_CR2",
    "CAPI_R_BAM_100G_BRCM_NO_FEC_X4",
    "CAPI_R_C50G_50G_X8"
};

const char* plp_millenio_util_capi_lw_an_req_str(capi_lw_an_req_t an_req)
{
    VALIDATE_INPUT(an_req, CAPI_R_C50G_50G_X8);
    return plp_millenio_capi_lw_an_req_text[an_req];
}

static char plp_millenio_capi_command_type_text[COMMAND_TYPE_LPM_MODE+1][50] = {
    "COMMAND_TYPE_ADAPTATION_RESUME",
    "COMMAND_TYPE_RESET",
    "COMMAND_TYPE_REPEATER_MODE",
    "COMMAND_TYPE_RETIMER_MODE",
    "COMMAND_TYPE_LPM_MODE"
};
const char* plp_millenio_util_capi_command_type_str(capi_command_t cmd)
{
    VALIDATE_INPUT(cmd, COMMAND_TYPE_LPM_MODE);
    return plp_millenio_capi_command_type_text[cmd];
}
static char plp_millenio_capi_bh_prbs_checker_mode_text[CAPI_BH_PRBS_INITIAL_SEED_NO_HYSTERESIS+1][64] = {
    "CAPI_BH_PRBS_SELF_SYNC_HYSTERESIS",
    "CAPI_BH_PRBS_INITIAL_SEED_HYSTERESIS",
    "CAPI_BH_PRBS_INITIAL_SEED_NO_HYSTERESIS"
};

const char* plp_millenio_util_capi_bh_prbs_checker_mode_str(capi_bh_prbs_checker_mode_t mode)
{
    VALIDATE_INPUT(mode, CAPI_BH_PRBS_INITIAL_SEED_NO_HYSTERESIS);
    return plp_millenio_capi_bh_prbs_checker_mode_text[mode];
}

static char plp_millenio_capi_lnktrn_type_text[LNKTRN_TYPE_MAX][16] = {
    "LNKTRN_CL72",
    "LNKTRN_CL93",
    "LNKTRN_802_3CD"
};

const char* plp_millenio_util_capi_lnktrn_type_str(capi_lnktrn_type_t ltype)
{
    VALIDATE_INPUT(ltype, LNKTRN_802_3CD);
    return plp_millenio_capi_lnktrn_type_text[ltype];
}

static char plp_millenio_capi_lnktrn_frm_size_text[LNKTRN_FRM_SIZE_MAX][32] = {
    "LNKTRN_FRM_SIZE_4K",
    "LNKTRN_FRM_SIZE_16K"
};

const char* plp_millenio_util_capi_lnktrn_frm_size_str(capi_lnktrn_frm_size_t fsize)
{
    VALIDATE_INPUT(fsize, LNKTRN_FRM_SIZE_16K);
    return plp_millenio_capi_lnktrn_frm_size_text[fsize];
}

static char plp_millenio_capi_lnktrn_init_cond_text[LNKTRN_INIT_COND_MAX][32] = {
    "LNKTRN_INIT_COND_NO",
    "LNKTRN_INIT_COND_NO_EQ"
};

const char* plp_millenio_util_capi_lnktrn_init_cond_str(capi_lnktrn_init_cond_t cond)
{
    VALIDATE_INPUT(cond, LNKTRN_INIT_COND_NO_EQ);
    return plp_millenio_capi_lnktrn_init_cond_text[cond];
}

static char plp_millenio_capi_lnktrn_cl72_cl93_init_text[LNKTRN_CL_INIT_MAX][24] = {
    "LNKTRN_CL_INIT_NORMAL",
    "LNKTRN_CL_INIT_EN"
};

const char* plp_millenio_util_capi_lnktrn_cl72_cl93_init_str(capi_lnktrn_cl72_cl93_init_t cl_init)
{
    VALIDATE_INPUT(cl_init, LNKTRN_CL_INIT_EN);
    return plp_millenio_capi_lnktrn_cl72_cl93_init_text[cl_init];
}
    
static char plp_millenio_capi_lnktrn_cl72_cl93_preset_text[LNKTRN_CL_PRESET_MAX][50] = {
    "LNKTRN_CL_PRESET_NORMAL",
    "LNKTRN_CL_PRESET_EN"
};

const char* plp_millenio_util_capi_lnktrn_cl72_cl93_preset_str(capi_lnktrn_cl72_cl93_preset_t pre)
{
    VALIDATE_INPUT(pre, LNKTRN_CL_PRESET_EN);
    return plp_millenio_capi_lnktrn_cl72_cl93_preset_text[pre];
}


/**
 * @brief      plp_millenio_log_capi_config_info(capi_config_info_t* config_ptr)
 * @details    Logs capi_config_info_t values
 *
 * @param      config_ptr
 */
void plp_millenio_log_capi_config_info(capi_config_info_t* config_ptr)
{
    CAPI_LOG_INFO("capi_config_info -->\n");
    CAPI_LOG_DATA("Ref_clk              : %s\n", plp_millenio_util_capi_ref_clk_frq_mode_str(config_ptr->ref_clk));
    CAPI_LOG_DATA("func_mode            : %s\n", plp_millenio_util_capi_function_mode_str(config_ptr->func_mode));
    CAPI_LOG_DATA("hitless_mux_mode     : %d\n", config_ptr->hitless_mux_mode);
    CAPI_LOG_DATA("line_lane.modulation : %s\n", plp_millenio_util_capi_modulation_str(config_ptr->line_lane.modulation));
    CAPI_LOG_DATA("line_lane.data_rate  : %s\n", plp_millenio_util_capi_lane_data_rate_str(config_ptr->line_lane.data_rate));
    CAPI_LOG_DATA("line_lane.fec_type   : %s\n", plp_millenio_util_capi_fec_type_str(config_ptr->line_lane.fec_type));
    CAPI_LOG_DATA("line_lane.lane_mask  : 0x%x\n", config_ptr->line_lane.lane_mask);
    CAPI_LOG_DATA("host_lane.modulation : %s\n", plp_millenio_util_capi_modulation_str(config_ptr->host_lane.modulation));
    CAPI_LOG_DATA("host_lane.data_rate  : %s\n", plp_millenio_util_capi_lane_data_rate_str(config_ptr->host_lane.data_rate));
    CAPI_LOG_DATA("host_lane.fec_type   : %s\n", plp_millenio_util_capi_fec_type_str(config_ptr->host_lane.fec_type));
    CAPI_LOG_DATA("host_lane.lane_mask  : 0x%x\n", config_ptr->host_lane.lane_mask);
}

/**
 * @brief      plp_millenio_log_capi_tx_info(capi_tx_info_t* tx_info_ptr)
 * @details    log capi_tx_info_t values
 *
 * @param      tx_info_ptr
 */
void plp_millenio_log_capi_tx_info(capi_tx_info_t* tx_info_ptr)
{
    CAPI_LOG_INFO("capi_tx_info -->\n");
    CAPI_LOG_DATA("pre1       : %d\n", tx_info_ptr->pre1);
    CAPI_LOG_DATA("pre2       : %d\n", tx_info_ptr->pre2);
    CAPI_LOG_DATA("main       : %d\n", tx_info_ptr->main);
    CAPI_LOG_DATA("post1      : %d\n", tx_info_ptr->post1);
    CAPI_LOG_DATA("post2      : %d\n", tx_info_ptr->post2);
    CAPI_LOG_DATA("post3      : %d\n", tx_info_ptr->post3);
    CAPI_LOG_DATA("amp        : %d\n", tx_info_ptr->amp);
    CAPI_LOG_DATA("drivermode : %d\n", tx_info_ptr->drivermode);
    CAPI_LOG_DATA("taps       : %s\n", plp_millenio_util_capi_bh_txfir_tap_enable_str(tx_info_ptr->enable_taps));
    CAPI_LOG_DATA("tap_index  : %d\n", tx_info_ptr->tap_index);
    CAPI_LOG_DATA("tap_value  : %d\n", tx_info_ptr->tap_value);
    CAPI_LOG_DATA("tx_precode : %s\n", plp_millenio_util_capi_lw_tx_precode_indep_str(tx_info_ptr->tx_precode));

}

#define CAPI_LOG_OVERRIDE(x) \
    CAPI_LOG_DATA("%s.enable : %d\n", #x, x.enable); \
    CAPI_LOG_DATA("%s.value : %d\n", #x, x.value);
#define CAPI_LOG_OVERRIDE_ARR(x, i) \
    CAPI_LOG_DATA("%s[%d].enable : %d\n", #x, i, x[i].enable); \
    CAPI_LOG_DATA("%s[%d].value : %d\n", #x, i, x[i].value);

/**
 * @brief      plp_millenio_log_capi_rx_info(capi_rx_info_t* rx_info_ptr)
 * @details    Log capi_rx_info_t values
 *
 * @param      rx_info_ptr
 */
void plp_millenio_log_capi_rx_info(capi_rx_info_t* rx_info_ptr)
{
    int i;

    CAPI_LOG_INFO("capi_rx_info_t -->\n");
    CAPI_LOG_OVERRIDE(rx_info_ptr->vga)
    CAPI_LOG_DATA("rx_info_ptr->num_of_dfe_taps : %d\n", rx_info_ptr->num_of_dfe_taps);
    for (i = 0; i < CAPI_NUM_DFE_TAPS-1; i++)
        CAPI_LOG_OVERRIDE_ARR(rx_info_ptr->dfe,i)

    CAPI_LOG_OVERRIDE(rx_info_ptr->peaking_filter)
    CAPI_LOG_OVERRIDE(rx_info_ptr->low_freq_peaking_filter)
    CAPI_LOG_DATA("rx_info_ptr->rx_adaptation_on : %d\n", rx_info_ptr->rx_adaptation_on);
    CAPI_LOG_OVERRIDE(rx_info_ptr->high_freq_peaking_filter)
    CAPI_LOG_OVERRIDE(rx_info_ptr->ffe1)
    CAPI_LOG_OVERRIDE(rx_info_ptr->ffe2)
    CAPI_LOG_DATA("rx_info_ptr->tap_index : %d\n", rx_info_ptr->tap_index);
    CAPI_LOG_DATA("rx_info_ptr->tap_value : %d\n", rx_info_ptr->tap_value);

    CAPI_LOG_DATA("line side:\n");
    CAPI_LOG_OVERRIDE(rx_info_ptr->dc_wander_mu)
    CAPI_LOG_OVERRIDE(rx_info_ptr->gain_boost)
    CAPI_LOG_OVERRIDE(rx_info_ptr->nldet_en)
    CAPI_LOG_OVERRIDE(rx_info_ptr->phase_auto_tune_en)
    CAPI_LOG_OVERRIDE(rx_info_ptr->los_th_idx)
    CAPI_LOG_OVERRIDE(rx_info_ptr->inlos_th_idx)
    CAPI_LOG_OVERRIDE(rx_info_ptr->outlos_th_idx)
    CAPI_LOG_DATA("auto phase_bias tuning config: \n");
    CAPI_LOG_OVERRIDE(rx_info_ptr->dynamic_phase_auto_tune_en)
    CAPI_LOG_OVERRIDE(rx_info_ptr->max_phase_bias_th)
    CAPI_LOG_OVERRIDE(rx_info_ptr->min_phase_bias_th)
    CAPI_LOG_OVERRIDE(rx_info_ptr->exslicer)
}

/**
 * @brief      plp_millenio_log_lane_ctrl_info(capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
 * @details    log capi_lane_ctrl_info_t values
 *
 * @param      lane_ctrl_info_ptr
 */
void plp_millenio_log_lane_ctrl_info(capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
{
    CAPI_LOG_DATA("capi_lane_ctrl_info-->\n");
    CAPI_LOG_DATA("direction  : %s\n", plp_millenio_util_capi_direction_str(lane_ctrl_info_ptr->direction));
    CAPI_LOG_DATA("lane_ctrl  : %s\n", plp_millenio_util_capi_lane_ctrl_str(lane_ctrl_info_ptr->lane_ctrl));
    CAPI_LOG_DATA("yes_or_nob : %d\n", lane_ctrl_info_ptr->yes_or_nob);
}

/**
 * @brief      plp_millenio_log_fw_lane_config(capi_fw_lane_config_t* lane_config_ptr)
 * @details    Log capi_fw_lane_config_t values
 *
 * @param      lane_config_ptr
 */
void plp_millenio_log_fw_lane_config(capi_fw_lane_config_t* lane_config_ptr)
{
    CAPI_LOG_DATA("capi_fw_lane_config_t-->\n");
    CAPI_LOG_DATA("Lane_config_from_pcs       : %d\n", lane_config_ptr->Lane_config_from_pcs);
    CAPI_LOG_DATA("auto_neg_on                : %d\n", lane_config_ptr->auto_neg_on);
    CAPI_LOG_DATA("an_req                     : %s\n", plp_millenio_util_capi_lw_an_req_str(lane_config_ptr->an_req));
    CAPI_LOG_DATA("an_fec                     : %d\n", lane_config_ptr->an_fec);
    CAPI_LOG_DATA("dfe_on                     : %d\n", lane_config_ptr->dfe_on);
    CAPI_LOG_DATA("force_baud_rate_dfe        : %d\n", lane_config_ptr->force_baud_rate_dfe);
    CAPI_LOG_DATA("low_power_dfe_on           : %d\n", lane_config_ptr->low_power_dfe_on);
    CAPI_LOG_DATA("media_type                 : %s\n", plp_millenio_util_capi_media_type_str(lane_config_ptr->media_type));
    CAPI_LOG_DATA("unreliable_los             : %d\n", lane_config_ptr->unreliable_los);
    CAPI_LOG_DATA("scrambling_off             : %d\n", lane_config_ptr->scrambling_off);
    CAPI_LOG_DATA("cl72_auto_pol_en           : %d\n", lane_config_ptr->cl72_auto_pol_en);
    CAPI_LOG_DATA("cl72_rest_to               : %d\n", lane_config_ptr->cl72_rest_to);
    CAPI_LOG_DATA("bh_db_loss                 : %d\n", lane_config_ptr->bh_db_loss);
    CAPI_LOG_DATA("lp_has_prec_en             : %d\n", lane_config_ptr->lp_has_prec_en);
    CAPI_LOG_DATA("force_es                  : %d\n", lane_config_ptr->force_es);
    CAPI_LOG_DATA("force_ns                  : %d\n", lane_config_ptr->force_ns);
    CAPI_LOG_DATA("bh_link_training           : %d\n", lane_config_ptr->bh_link_training);
    CAPI_LOG_DATA("linktrn_restart_timeout_en : %d\n", lane_config_ptr->linktrn_restart_timeout_en);
    CAPI_LOG_DATA("autopeaking_en             : %d\n", lane_config_ptr->autopeaking_en);
    CAPI_LOG_DATA("opposite_cdr_first         : %d\n", lane_config_ptr->opposite_cdr_first);
}

/**
 * @brief      plp_millenio_log_capi_command_info(capi_command_info_t* cmd_inf_ptr)
 * @details    Log capi_command_info_t values
 *
 * @param      cmd_inf_ptr
 */
void plp_millenio_log_capi_command_info(capi_command_info_t* cmd_inf_ptr)
{
    CAPI_LOG_DATA("capi_command_info_t-->\n");
    CAPI_LOG_DATA("command  : %s\n", plp_millenio_util_capi_command_str(cmd_inf_ptr->command));

    switch(cmd_inf_ptr->command)
    {
        case COMMAND_TYPE_RESET:
            CAPI_LOG_DATA("direction : %s\n", plp_millenio_util_capi_direction_str(cmd_inf_ptr->type.reset.direction));
            CAPI_LOG_DATA("off_on    : %s\n", plp_millenio_util_capi_switch_str(cmd_inf_ptr->type.reset.off_on));
            break;

        case COMMAND_TYPE_REPEATER_MODE:
            CAPI_LOG_DATA("off_on    : %s\n", plp_millenio_util_capi_switch_str(cmd_inf_ptr->type.repeater.off_on));
            break;
        case COMMAND_TYPE_RETIMER_MODE:
            CAPI_LOG_DATA("off_on    : %s\n", plp_millenio_util_capi_switch_str(cmd_inf_ptr->type.retimer.off_on));
            break;
        case COMMAND_TYPE_ADAPTATION_RESUME:
            CAPI_LOG_DATA("direction : %s\n", plp_millenio_util_capi_direction_str(cmd_inf_ptr->type.adapt_resume.direction));
            break;
        case COMMAND_TYPE_LPM_MODE:
            CAPI_LOG_DATA("off_on    : %s\n", plp_millenio_util_capi_switch_str(cmd_inf_ptr->type.lpm.off_on));
            break;
        default:
            break;
    }
}

/**
 * @brief      plp_millenio_log_capi_prbs_info(capi_prbs_info_t* prbs_info_ptr)
 * @details    Log capi_prbs_info_t values
 *
 * @param      prbs_info_ptr
 */
void plp_millenio_log_capi_prbs_info(capi_prbs_info_t* prbs_info_ptr)
{
    CAPI_LOG_DATA("capi_prbs_info_t-->\n");

    CAPI_LOG_DATA("ptype                    : %s\n", plp_millenio_util_capi_prbs_type_str(prbs_info_ptr->ptype));
    CAPI_LOG_DATA("direction                : %s\n", plp_millenio_util_capi_direction_str(prbs_info_ptr->direction));

    CAPI_LOG_DATA("pcfg.poly.bh_poly        : %s\n", plp_millenio_util_capi_bh_prbs_poly_str(prbs_info_ptr->op.pcfg.poly.bh_poly));
    CAPI_LOG_DATA("pcfg.poly.lw_pmon_poly   : %s\n", plp_millenio_util_capi_lw_prbs_mon_poly_str(prbs_info_ptr->op.pcfg.poly.lw_pmon_poly));
    CAPI_LOG_DATA("pcfg.poly.lw_pgen_poly   : %s\n", plp_millenio_util_capi_lw_prbs_gen_poly_str(prbs_info_ptr->op.pcfg.poly.lw_pgen_poly));
    CAPI_LOG_DATA("pcfg.poly.fec_pgen_poly  : %d\n", prbs_info_ptr->op.pcfg.poly.fec_pgen_poly);
    CAPI_LOG_DATA("pcfg.bh_checker_mode     : %s\n", plp_millenio_util_capi_bh_prbs_checker_mode_str(prbs_info_ptr->op.pcfg.bh_checker_mode));

    CAPI_LOG_DATA("pen.enable               : %s\n", plp_millenio_util_capi_enable_str(prbs_info_ptr->op.pen.enable));
    CAPI_LOG_DATA("pen.interval             : %d\n", prbs_info_ptr->op.pen.interval);
    CAPI_LOG_DATA("pen.count                : %d\n", prbs_info_ptr->op.pen.count);
}

/**
 * @brief      plp_millenio_log_capi_lnktrn_info(capi_lnktrn_info_t* link_trn_info_ptr)
 * @details    Log capi_lnktrn_info_t values
 *
 * @param      link_trn_info_ptr
 */
void plp_millenio_log_capi_lnktrn_info(capi_lnktrn_info_t* link_trn_info_ptr)
{
    CAPI_LOG_DATA("capi_lnktrn_info_t-->\n");
    CAPI_LOG_DATA("lnktrn_en                  : %s\n", plp_millenio_util_capi_enable_str(link_trn_info_ptr->lnktrn_en));
    CAPI_LOG_DATA("lnktrn_type                : %s\n", plp_millenio_util_capi_lnktrn_type_str(link_trn_info_ptr->lnktrn_type));
    CAPI_LOG_DATA("restart                    : %d\n", link_trn_info_ptr->restart);

    CAPI_LOG_DATA("pam_802_3.lnktrn_frm_size  : %s\n", plp_millenio_util_capi_lnktrn_frm_size_str(link_trn_info_ptr->cfg.pam_802_3.lnktrn_frm_size));
    CAPI_LOG_DATA("pam_802_3.lnktrn_init_cond : %s\n", plp_millenio_util_capi_lnktrn_init_cond_str(link_trn_info_ptr->cfg.pam_802_3.lnktrn_init_cond));
    CAPI_LOG_DATA("nrz_cl.lnktrn_cl_init      : %s\n", plp_millenio_util_capi_lnktrn_cl72_cl93_init_str(link_trn_info_ptr->cfg.nrz_cl.lnktrn_cl_init));
    CAPI_LOG_DATA("nrz_cl.lnktrn_cl_preset    : %s\n", plp_millenio_util_capi_lnktrn_cl72_cl93_preset_str(link_trn_info_ptr->cfg.nrz_cl.lnktrn_cl_preset));

}

/**
 * @brief      plp_millenio_log_capi_an_config(capi_an_config_t* an_config_ptr)
 * @details    Log capi_an_config_t values
 *
 * @param      an_config_ptr
 */
void plp_millenio_log_capi_an_config(capi_an_config_t* an_config_ptr)
{
    CAPI_LOG_DATA("capi_an_config_t-->\n");
    CAPI_LOG_DATA("auto_neg_on : %d\n", an_config_ptr->auto_neg_on);
    CAPI_LOG_DATA("an_req      : %s\n", plp_millenio_util_capi_lw_an_req_str(an_config_ptr->an_req));
    CAPI_LOG_DATA("an_fec      : %d\n", an_config_ptr->an_fec);
   /* plp_millenio_log_capi_lnktrn_info(&(an_config_ptr->lnktrn_info)); */
}
