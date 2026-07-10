/**
 * @file    capi_log.h
 * @author  Firmware Team
 * @date     02-12-2018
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
#ifndef CAPI_LOG_H
#define CAPI_LOG_H
#include "common_def.h"
#include "capi.h"

#ifdef __cplusplus
extern "C" {
#endif

int  plp_millenio_util_log(const char* fmt, ...);
void plp_millenio_util_log_time(char* module, char* logLevel);
void plp_millenio_util_log_func(char* func, capi_phy_info_t* phy_info_ptr);
void plp_millenio_util_log_init();
void plp_millenio_util_log_close();

#define CAPI_LOG_INFO_LEVEL     0x01
#define CAPI_LOG_WARN_LEVEL     0x02
#define CAPI_LOG_ERROR_LEVEL    0x04

#ifdef ENABLE_CAPI_LOG
#define CAPI_LOG_LEVEL    (CAPI_LOG_INFO_LEVEL | CAPI_LOG_WARN_LEVEL | CAPI_LOG_ERROR_LEVEL)
#else
#define CAPI_LOG_LEVEL    0
#endif

/* log macros for cAPI. Can use hsip_rd macros in log directly */
#ifndef PHYMOD_MILLENIO_SUPPORT
#define __CAPI_LOG__(format, loglevel, ...)  do {\
    int __hsip_err; \
    plp_millenio_util_log_time("cAPI", loglevel); \
    plp_millenio_util_log(format, ##__VA_ARGS__); \
    (void)__hsip_err; \
} while(0)
#else
#define __CAPI_LOG__(format, loglevel, ...)  do {\
    int __hsip_err; \
    plp_millenio_util_log("[cAPI] "); \
    plp_millenio_util_log(format, ##__VA_ARGS__); \
    (void)__hsip_err; \
} while(0)
#endif

#define __CAPI_LOG_DATA__(format, ...)  do {\
    plp_millenio_util_log("\t"); \
    plp_millenio_util_log(format, ##__VA_ARGS__); \
} while(0)

#if (CAPI_LOG_LEVEL != 0)
#define CAPI_LOG_INIT()     plp_millenio_util_log_init()
#define CAPI_LOG_CLOSE()    plp_millenio_util_log_close()
#else
#define CAPI_LOG_INIT()
#define CAPI_LOG_CLOSE()
#endif

#if (CAPI_LOG_LEVEL & CAPI_LOG_INFO_LEVEL)
#define CAPI_LOG_INFO(format, ...)      __CAPI_LOG__(format, "I", ##__VA_ARGS__)
#define CAPI_LOG_FUNC(func, phy_info)   plp_millenio_util_log_func(func, phy_info)
#define CAPI_LOG_DATA(format, ...)      __CAPI_LOG_DATA__(format, ##__VA_ARGS__)
#else
#define CAPI_LOG_INFO(format, ...)
#define CAPI_LOG_FUNC(func, phy_info)
#define CAPI_LOG_DATA(format, ...)
#endif

#if (CAPI_LOG_LEVEL & CAPI_LOG_WARN_LEVEL)
#define CAPI_LOG_WARN(format, ...)   __CAPI_LOG__(format, "W", ##__VA_ARGS__)
#else
#define CAPI_LOG_WARN(format, ...)
#endif

#if (CAPI_LOG_LEVEL & CAPI_LOG_ERROR_LEVEL)
#define CAPI_LOG_ERROR(format, ...)   __CAPI_LOG__(format, "E", ##__VA_ARGS__)
#else
#define CAPI_LOG_ERROR(format, ...)
#endif

/* utility functions to convert enum value to a string */
const char* plp_millenio_util_core_ip_str(core_ip_t core_ip);
const char* plp_millenio_util_capi_direction_str(capi_direction_t dir);
const char* plp_millenio_util_capi_prbs_type_str(capi_prbs_type_t ptype);
const char* plp_millenio_util_capi_bh_prbs_poly_str(capi_bh_prbs_poly_t poly);
const char* plp_millenio_util_capi_lw_prbs_mon_poly_str(capi_lw_prbs_mon_poly_t poly);
const char* plp_millenio_util_capi_lw_prbs_gen_poly_str(capi_lw_prbs_gen_poly_t poly);
const char* plp_millenio_util_capi_fec_prbs_gen_poly_str(capi_fec_prbs_gen_poly_t poly);
const char* plp_millenio_util_capi_enable_str(capi_enable_t enable);
const char* plp_millenio_util_capi_loopback_mode_str(capi_loopback_mode_t mode);
const char* plp_millenio_util_capi_polarity_str(capi_polarity_t polarity);
const char* plp_millenio_util_capi_reset_mode_str(capi_reset_mode_t mode);
const char* plp_millenio_util_capi_download_mode_str(capi_download_mode_t mode);
const char* plp_millenio_util_capi_media_type_str(capi_media_type_t type);
const char* plp_millenio_util_capi_ref_clk_frq_mode_str(capi_ref_clk_frq_mode_t ref);
const char* plp_millenio_util_capi_function_mode_str(capi_function_mode_t mode);
const char* plp_millenio_util_capi_modulation_str(capi_modulation_t mod);
const char* plp_millenio_util_capi_lane_data_rate_str(capi_lane_data_rate_t lrate);
const char* plp_millenio_util_capi_fec_type_str(capi_fec_type_t fec);
const char* plp_millenio_util_capi_switch_str(capi_switch_t sw);
const char* plp_millenio_util_capi_bh_txfir_tap_enable_str(capi_bh_txfir_tap_enable_t tap);
const char* plp_millenio_util_capi_lane_ctrl_str(capi_lane_ctrl_t lane_ctrl);

/* log structure values */
void plp_millenio_log_capi_config_info(capi_config_info_t* config_ptr);
void plp_millenio_log_capi_tx_info(capi_tx_info_t* tx_info_ptr);
void plp_millenio_log_capi_rx_info(capi_rx_info_t* rx_info_ptr);
void plp_millenio_log_lane_ctrl_info(capi_lane_ctrl_info_t* lane_ctrl_info_ptr);
void plp_millenio_log_fw_lane_config(capi_fw_lane_config_t* lane_config_ptr);
void plp_millenio_log_capi_command_info(capi_command_info_t* cmd_inf_ptr);
void plp_millenio_log_capi_prbs_info(capi_prbs_info_t* prbs_info_ptr);
void plp_millenio_log_capi_lnktrn_info(capi_lnktrn_info_t* link_trn_info_ptr);
void plp_millenio_log_capi_an_config(capi_an_config_t* an_config_ptr);

#define CAPI_LOG_CONFIG_INFO(x)     plp_millenio_log_capi_config_info(x)
#define CAPI_LOG_TX_INFO(x)         plp_millenio_log_capi_tx_info(x)
#define CAPI_LOG_RX_INFO(x)         plp_millenio_log_capi_rx_info(x)
#define CAPI_LOG_LANE_CTRL_INFO(x)  plp_millenio_log_lane_ctrl_info(x)
#define CAPI_LOG_FW_LANE_CONFIG(x)  plp_millenio_log_fw_lane_config(x)
#define CAPI_LOG_COMMAND_INFO(x)    plp_millenio_log_capi_command_info(x)
#define CAPI_LOG_PRBS_INFO(x)       plp_millenio_log_capi_prbs_info(x)
#define CAPI_LOG_LNKTRN_INFO(x)     plp_millenio_log_capi_lnktrn_info(x)
#define CAPI_LOG_AN_CONFIG(x)       plp_millenio_log_capi_an_config(x)

#ifdef __cplusplus
}
#endif

#endif /* ifndef CAPI_LOG_H */
