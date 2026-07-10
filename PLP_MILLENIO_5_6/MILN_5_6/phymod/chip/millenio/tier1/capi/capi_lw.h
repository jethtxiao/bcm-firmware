/**
 *
 * @file    capi_lw.h
 * @author  Firmware Team
 * @date    01/18/2018
 * @version 0.2f
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief    brief description of the block source file, sequences/flow/etc.
 *
 * @section    description
 * 
 */

/** @file capi_phase1.h
 *  cAPI prototype definition
 */

#ifndef CAPI_LW_H
#define CAPI_LW_H
#include "common_def.h"

#ifdef __cplusplus
extern "C" {    
#endif
#include "capi_port_mode.h"
#include "capi_fw_intf.h"

/**
 * @brief       et_port_entry_from_enum(config_mode_st_t* config_info_ptr, capi_port_entry_t** capi_get_port_entry)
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
return_stat_t plp_millenio_get_port_entry_from_enum(config_mode_st_t* config_info_ptr, capi_port_entry_t* capi_get_port_entry);
/**
 * @brief       plp_millenio_lw_set_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr)
 * @details       This API is used to set the Line side RX and TX polarity swap <BR>
 *                   This funcion also support mulit-lane operation <BR>
 *             direction: INGRES or EGRESS <BR>
 *             polarity:  not invert, invert or swap <BR>
 *             en_disable:enable or disable   <BR>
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
return_result_t plp_millenio_lw_set_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr);

/**
 * @brief       plp_millenio_lw_get_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* config_info_ptr)
 * @details       This API is used to get the Client side or Line side RX or TX polarity swap <BR>
 *             Note: This function support either Line Side or Client side <BR>
 *                   This funcion only support single-lane operation. <BR>
 *                   If multi-lane mask is passed in, then first valid lane status will be returned. <BR>
 *             direction: INGRES or EGRESS <BR>
 *             polarity:  not invert, invert or swap <BR>
 *             en_disable:enable or disable   <BR>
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
return_result_t plp_millenio_lw_get_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr);

/**
 * @brief      plp_millenio_lw_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
 * @details    This API is used to set the power of Client side or Line side RX and TX of the specified lanes.  <BR>
 *             Note: This function support either Line Side or Client side <BR>
 *                   This funcion also support multi-lane operation <BR>
 *             rx: RX datapath power control: ON, OFF, TOGGLE or do nothing <BR>
 *             tx: RX datapath power control: ON, OFF, TOGGLE or do nothing <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy

 * @param[in]  capi_phy_power_ptr: this pointer carries the necessary information to turn on and turn on the power switch on RX and TX
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr);

/**
 * @brief      plp_millenio_lw_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr);
 * @details    This API is used to get  the power of Client side or Line side RX and TX of the specified lanes.  <BR>
 *             Note: This function support either Line Side or Client side <BR>
 *                   This funcion only support single-lane operation. <BR>
 *                   If multi-lane mask is passed in, then first valid lane status will be returned. <BR>
 *             rx: RX datapath power status <BR>
 *             tx: RX datapath power status <BR>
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
return_result_t plp_millenio_lw_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr);

/**
 * @brief      plp_millenio_lw_set_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
 * @details    This API is used to set the loopback mode <BR>
 *             Note: This function support either Line Side or Client side <BR>
 *                   This funcion also support multi-lane operation <BR>
 *             when core_ip is CORE_IP_LW, the "mode" value is: <BR>
 *             CAPI_GLOBAL_PMD_LOOPBACK_MODE: digital global loopback from Line side transmitter to receiver <BR>
 *             CAPI_REMOTE_PMD_LOOPBACK_MODE: digital remote loopback from Line side receiver to transmitter <BR>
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
 * @param[in]  loopback_ptr: this pointer carries the necessary information to set the loopback mode
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr);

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
return_result_t plp_millenio_lw_get_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr);

/**
 * @brief      plp_millenio_lw_get_lane_status_info(capi_phy_info_t* phy_info_ptr, capi_lane_status_info_t* lane_status_info_ptr)
 * @details    This API is used to get the lane status information <BR>
 *             Note: This function support either Line Side or Client side <BR>
 *                   This funcion only support single-lane operation. <BR>
 *                   If multi-lane mask is passed in, then first valid lane status will be returned. <BR>
 *             when core_ip is CORE_IP_LW, the reported paramters are: <BR>
 *                   plllock      : LW channel status: -PLL locked                      <BR>
 *                   los          : LW channel status: -LOS                              <BR>
 *                   adcclip      : LW channel status: -Dectect the clipping of ADC   <BR>
 *                   tx_ready     : LW channel status: -TX ready                   <BR>
 *                   cdrlock      : LW channel status: -CDR locked                       <BR>
 *                   linktrn_done : LW channel status: -link training done            <BR>
 *                   linktrn_err  : LW channel status: -link training error            <BR>
 *             when core_ip is CORE_IP_CLIENT, the reported paramters are: <BR>
 *                   plllock      : LW channel status: -PLL locked                      <BR>
 *                   los          : LW channel status: -LOS                              <BR>
 *                   cdrlock      : LW channel status: -CDR locked                       <BR>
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
return_result_t plp_millenio_lw_get_lane_status_info(capi_phy_info_t* phy_info_ptr, capi_lane_status_info_t* lane_status_info_ptr);

/**
 * @brief      plp_millenio_lw_get_pmd_info(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
 * @details    This API is used to get the PMD information <BR>
 *             Note: This function support either Line Side or Client side <BR>
 *                   This funcion only support single-lane operation. <BR>
 *                   If multi-lane mask is passed in, then first valid lane status will be returned. <BR>
 *             The reported paramters are for System and Line sides: <BR>
 *                   plllock      : LW/System channel status: -PLL locked   <BR>
 *                   los          : LW/System channel status: -LOS             <BR>
 *                   cdrlock      : LW/System channel status: -CDR locked   <BR> 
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
return_result_t plp_millenio_lw_get_pmd_info(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr);



/**
 * @brief      plp_millenio_lw_set_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t tx_info_ptr)
 * @details    This API is used to set TxFIR setting for Client or Line side   <BR>
 *               Note: For client side, follow the recommended tap value for setting   <BR>
 *                     Invalid setting will be rejected and ignored  <BR>
 *             when core_ip is CORE_IP_LW, the LW configurable below paramters: <BR>
 *                  pre2: TXFIR pre2 coefficient <BR>
 *                  pre1: TXFIR pre1 coefficient <BR>
 *                  main: TXFIR main coefficient <BR>
 *                  post1: TXFIR post1 coefficient <BR>
 *                  post2: TXFIR post2 coefficient <BR>
 *                  post3: TXFIR post3 coefficient <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  tx_info_ptr: a pointer which holds the TxFIR tap value
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr);

/**
 * @brief      plp_millenio_lw_get_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t tx_info_ptr)
 * @details    This API is used to get Tx setting for Client or Line side <BR>
 *             when core_ip is CORE_IP_LW, the LW will return below paramters: <BR>
 *                  pre2: TXFIR pre2 coefficient <BR>
 *                  pre1: TXFIR pre1 coefficient <BR>
 *                  main: TXFIR main coefficient <BR>
 *                  post1: TXFIR post1 coefficient <BR>
 *                  post2: TXFIR post2 coefficient <BR>
 *                  post3: TXFIR post3 coefficient <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] tx_info_ptr: a pointer which holds the read back TxFIR tap value
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr);

/**
 * @brief      plp_millenio_lw_set_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t rx_info_ptr)
 * @details    This API is used to set Rx parameter for Line side only
 *             Note: Client side doesn't support this API <BR>
 *             when core_ip is CORE_IP_LW, the LW configurable below paramters <BR>
 *                  vga: 0~46 manaul PGAC value <BR>
 *                  peaking_filter: 0~31 peaking binary value  <BR>
 *                  dc_wander_mu: 3'b000:  mu = 2^-123'b001:  mu = 2^-113'b010:  mu = 2^-103'b011:  mu = 2^-93'b100:  mu = 2^-8  <BR>
 *                  gain_boost: Coarse PGA gain boost code to provide addition gain up to 6dB, Binary coded  <BR>
 *                  nldet_en: enable/disable Non-Linear Detection in PAM4 mode  <BR>
 *                  phase_auto_tune_en:enable/disable phase auto tuning algorithm  <BR>
 *                  dynamic_phase_auto_tune_en: line side enable dynamic auto phase tuning   <BR>
 *                  max_phase_bias_th: line side maximum phase bias threshold [-16~15]   <BR>
 *                  min_phase_bias_th: line side minimum phase bias threshold [-16~15]   <BR>
 *                  los_th_idx: line side LOS threshold mapping index   <BR>
 *                  Each parameters has enable and value; please set enable to 1 if configed value is valid<BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  rx_info_ptr: a pointer which holds Rx parameters to be set
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr);

/**
 * @brief      plp_millenio_lw_get_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t rx_info_ptr)
 * @details    This API is used to get Rx parameter value from Client side or Line side
 *             when core_ip is CORE_IP_LW, the LW return below paramters: <BR>
 *                  vga: current PGAC value <BR>
 *                  peaking_filter: peaking binary value  <BR>
 *                  num_of_dfe_taps: LW just support 2 DFE in NRZ mode  <BR>
 *                  dfe: DFE value which only is valid in NRZ mode  <BR>
 *                  gain_boost: Coarse PGA gain boost code to provide addition gain up to 6dB, Binary coded  <BR>
 *                  nldet_en: enable/disable Non-Linear Detection in PAM4 mode  <BR>
 *                  phase_auto_tune_en:enable/disable phase auto tuning algorithm  <BR>
 *                  dynamic_phase_auto_tune_en: line side enable dynamic auto phase tuning   <BR>
 *                  max_phase_bias_th: line side maximum phase bias threshold [-16~15]   <BR>
 *                  min_phase_bias_th: line side minimum phase bias threshold [-16~15]   <BR>
 *                  los_th_idx: line side LOS threshold mapping index   <BR>
 *                  Each parameters has enable and value; please set enable to 1 if configed value is valid<BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] rx_info_ptr: a pointer which holds Rx parameters read back from Client or Line 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr);

/**
 * @brief      plp_millenio_lw_set_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
 * @details    This API is used to set lane control of Client or Line side<BR>
 *             direction: INGRESS, EGRESS or both direction <BR>
 *             lane_ctrl: define the request type <BR>
 *             when core_ip is CORE_IP_LW, the LW support below request <BR>
 *                  in EGRESS direction:
 *                       LANE_RESET: reset toggle line TX data path <BR>
 *                       LANE_SQUELCH_ON: squelch line TX data path <BR>
 *                       LANE_SQUELCH_OFF: unsquelch line TX data path <BR>
 *                       LANE_TX_TRAFFIC_DISABLE:  disable line TX traffic <BR>
 *                       LANE_TX_TRAFFIC_ENABLE: re-enable line TX traffic from disable <BR>
 *                       LANE_TX_ELECTRICAL_IDLE_ENABLE: output electric idle signal from line TX <BR>
 *                       LANE_TX_ELECTRICAL_IDLE_DISABLE: line TX normal traffic <BR>
 *                  in INGRESS direction:
 *                       LANE_RESET: reset toggle line RX data path <BR>
 *                       LANE_SQUELCH_ON: disable line RX data path <BR>
 *                       LANE_SQUELCH_OFF: enable line RX data path <BR>
 *                  in both EGRESS and INGRESS direction:
 *                       LANE_RESET: reset toggle line both RX and TX data path <BR>
 *                       LANE_SQUELCH_ON: disable line both RX and TX data path  <BR>
 *                       LANE_SQUELCH_OFF: enable line both RX and TX data path  <BR>
 *             yes_or_nob: No use in set function <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  lane_ctrl_info_ptr: a pointer of lane control command
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr);

/**
 * @brief      plp_millenio_lw_get_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
 * @details    This API is used to get lane control status of Client or Line side <BR>
 *             when core_ip is CORE_IP_LW, the LW support below request <BR>
 *                  in EGRESS direction:
 *                       LANE_RESET: return if line TX data path is in reset; 1:reset; 0:un-reset <BR>
 *                       LANE_SQUELCH_ON: return if line TX data path is in squelch; 1: squelch; 0: unsquelch <BR>
 *                       LANE_SQUELCH_OFF: return if line TX data path is in unsquelch; 1: unsquelch; 0: squelch <BR>
 *                       LANE_TX_TRAFFIC_DISABLE:  return if line TX data path is disable; 1: disable; 0: enable <BR>
 *                       LANE_TX_TRAFFIC_ENABLE: return if line TX data path is disable; 1: enable; 0: disable <BR>
 *                  in INGRESS direction:
 *                       LANE_RESET: return if line RX data path is in reset; 1:reset; 0:un-reset <BR>
 *                       LANE_SQUELCH_ON: return if line RX data path is in squelch; 1: squelch; 0: unsquelch <BR>
 *                       LANE_SQUELCH_OFF: return if line RX data path is in unsquelch; 1: unsquelch; 0: squelch <BR>
 *                  in both EGRESS and INGRESS direction:
 *                       LANE_RESET: return if line side is in reset; 1:reset; 0:un-reset <BR>
 *                       LANE_SQUELCH_ON: return if both line RX and TX data path is disable; 1: both disable; 0: either one or both are enable  <BR>
 *                       LANE_SQUELCH_OFF: return if both line RX and TX data path is enable; 1: both enable; 0: either one or both are disable  <BR>
 *             yes_or_nob: refer to above details <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] lane_ctrl_info_ptr: a pointer of lane control status
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr);


/**
 * @brief      plp_millenio_lw_set_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
 * @details    This API is used to set lane configuration of Client or Line side <BR>
 *             when core_ip is CORE_IP_LW, the LW will support below paramters: <BR>
 *                  media_type: media type, 0-optical mode; 1-copper  <BR>
 *                  dfe_on: turn DFE module, please make sure it only works in NRZ mode <BR>
 *                  autopeaking_en: 1:enable auto peaking algorithm in copper mode link training; 0: disable auto peaking algorithm in copper mode link training <BR>
 *                  opposite_cdr_first: 1:wait for opposite cdr_lock is ready before link training start 0: start link training firstly, then check opposite cdr_lock status <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  lane_config_ptr: a pointer which carries lane configuration 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr);

/**
 * @brief      plp_millenio_lw_get_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
 * @details    This API is used to get lane configuration of Client or Line side
 *             when core_ip is CORE_IP_LW, the LW will report below paramters: <BR>
 *                  media_type: media type, 0-optical mode; 1-copper  <BR>
 *                  dfe_on: DFE module status, please make sure it only works in NRZ mode <BR>
 *                  autopeaking_en: 1:enable auto peaking algorithm in copper mode link training; 0: disable auto peaking algorithm in copper mode link training <BR>
 *                  opposite_cdr_first: 1:wait for opposite cdr_lock is ready before link training start 0: start link training firstly, then check opposite cdr_lock status <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] lane_config_ptr: a pointer which carries lane configuration  
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr);

/**
 * @brief      plp_millenio_lw_set_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t*  cmd_inf_ptr)
 * @details    This API is used to send command to interface, only COMMAND_TYPE_RESET command is supported.
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  cmd_inf_ptr: a pointer which carries command 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_set_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t* cmd_inf_ptr);

/**
 * @brief      plp_millenio_lw_get_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t*  cmd_inf_ptr)
 * @details    This API is used to get command interface status. only COMMAND_TYPE_RESET command is supported.
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  cmd_inf_ptr: a pointer which carries command interface status
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t* cmd_inf_ptr);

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
return_result_t plp_millenio_lw_set_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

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
return_result_t plp_millenio_lw_get_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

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
return_result_t plp_millenio_lw_set_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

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
return_result_t plp_millenio_lw_get_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

/**
 * @brief      plp_millenio_lw_get_prbs_status(capi_phy_info_t*    phy_info_ptr,
 *                                  capi_prbs_status_t* prbs_status_ptr)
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
return_result_t plp_millenio_lw_get_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_status_t* prbs_status_ptr);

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
return_result_t plp_millenio_lw_clear_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_type_t ptype);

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
return_result_t plp_millenio_lw_inject_prbs_error(capi_phy_info_t* phy_info_ptr, capi_prbs_err_inject_t* prbs_err_inj_ptr);

/**
 * @brief      plp_millenio_lw_get_diagnostics(capi_phy_info_t* phy_info_ptr, capi_diag_info_t* diag_info_ptr)
 * @details    This API is used to get lane diagnostics information for Client and Line side <BR>
 *             when core_ip is CORE_IP_LW, the LW will report below paramters: <BR>
 *                  signal_detect: 1:detect signal; 0:LOS  <BR>
 *                  rx_lock: 1:LW CDR lock; 0:LW CDR unlock <BR>
 *                  osr_mode: OSR mode <BR>
 *                  vga: PGAC gain <BR>
 *                  rx_ppm_real: RX PPM in CAPI_FLOAT type <BR>
 *                  rx_ppm: RX PPM in integer type <BR>
 *                  tx_ppm_real: TX PPM in CAPI_FLOAT type <BR>
 *                  tx_ppm: TX PPM in integer type <BR>
 *                  txfir_pre2: TXFIR pre2 coefficience <BR>
 *                  txfir_pre: TXFIR pre1 coefficient <BR>
 *                  txfir_main: TXFIR main coefficient <BR>
 *                  txfir_post1: TXFIR post1 coefficient <BR>
 *                  txfir_post2: TXFIR post2 coefficient <BR>
 *                  txfir_post3: TXFIR post3 coefficient <BR>
 *                  dfe1: dfe value 0 which only is valid for NRZ mode <BR>
 *                  dfe2: dfe value 1 which only is valid for NRZ mode<BR>
 *                  modulation: 0:NRZ; 1:PAM <BR>
 *                  dc_offset_array: 48 DC offset value in integer type <BR>
 *                  dc_offset_real:  48 DC offset value in CAPI_FLOAT type <BR>
 *                  snr: SNR value <BR>
 *                  slice_historgram: slicer historgram <BR>
 *                  ffe_real: 24 FFE tap value in CAPI_FLOAT type  <BR>
 *                  tr_skew: 8 TR skew  <BR>
 *                  peaking_filter: peaking binary value <BR>
 *                  capture_mem_adc: 576 capture memory value from ADC block <BR>
 *                  capture_mem_eq: 576 capture memory value from EQ block <BR>
 *                  tr_phase: TR phase <BR>
 *                  link_time: last time link up time <BR>
 *                  dpga_array: 48 DPGA value in integer type <BR>
 *                  dpga_real:  48 DPGA value in CAPI_FLOAT type <BR>
 *
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  diag_info_ptr: a pointer which carries detail lane diagnostics information
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_get_diagnostics(capi_phy_info_t* phy_info_ptr, capi_diag_info_t* diag_info_ptr );

/**
 * @brief      plp_millenio_lw_set_link_training_info(capi_phy_info_t*           phy_info_ptr,
 *                                         capi_lnktrn_info_t* link_trn_info_ptr)
 * @details    This API is used to set the link training configuration parameters <BR>
 *             Note: This funcion also support multi-lane operation <BR>
 *                   First time enable, please set "restart" paramter to 0 <BR>                                                  <BR>
 *                   When firmware report link training "timeout error", top application need set "restart" to 1              <BR>
 *                   and need keep all config parameter are valid and needed which could be different from                      <BR>
 *                   last configuration. Firmware will use the latest config parameter to re-initialize link training again.  <BR>
 *                   And "restart" parameter only is one-time usage, once firmware finsih re-try, firmware will clear          <BR>
 *                   "restart" status and report the current link training status; 
 *             For System side link training, user only need to set lnktrn_en to enable/disable link training                  <BR>
 *                   lnktrn_en:   System side link training enable/disable                                <BR>
 *             For Line side link training, this funcion parameter need be configed based on different modulation             <BR>
 *                   lnktrn_en:   Line side link training enable/disable                                <BR>
 *                   lnktrn_type: Line side link training type                                           <BR>
 *                   restart:     Line side link restart                                               <BR>
 *             If line side modulation is PAM4, then need config link training follow by spec 802.3cd <BR>
 *                   pam_802_3:   Line side link training cfg for 802.3cd                               <BR>
 *                   lnktrn_frm_size:  Line side link training frame size                          <BR>
 *                   lnktrn_init_cond: Line side link training init condition type for 802.3cd       <BR>
 *             If line side modulation is NRZ, then need config link training follow by spec CL72/CL93<BR>
 *                   nrz_cl:      Line side link training cfg for CL72 & CL93                           <BR>
 *                   lnktrn_cl_init:   Line side link training init condition type for CL72 & CL93<BR>
 *                   lnktrn_cl_preset: Line side link training preset type for CL72 & CL93           <BR>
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
    capi_lnktrn_info_t* link_trn_info_ptr, capi_an_config_t* an_config_ptr);

/**
 * @brief      plp_millenio_lw_get_link_training_info(capi_phy_info_t*           phy_info_ptr,
 *                                         capi_lnktrn_info_t* link_trn_info_ptr)
 * @details    This API is used to get the link training configuration parameters <BR>
 *             Note: This funcion only support single-lane operation. <BR>
 *                   If multi-lane mask is passed in, then first valid lane status will be returned. <BR>
 *             For System side link training, link_trn_info_ptr will be filled with                   <BR>
 *                   lnktrn_en:   System side link training enable/disable                                <BR>
 *                   lnktrn_type: System side link training type                                           <BR>
 *             For Line side link training, Tlink_trn_info_ptr will be filled based on different modulation          <BR>
 *                   lnktrn_en:   Line side link training enable/disable                                <BR>
 *                   lnktrn_type: Line side link training type                                           <BR>
 *                   restart:     Line side link restart                                               <BR>
 *             If line side modulation is PAM4, then spec 802.3cd parameters will be returned         <BR>
 *                   pam_802_3:   Line side link training cfg for 802.3cd                               <BR>
 *                       lnktrn_frm_size:  Line side link training frame size                          <BR>
 *                       lnktrn_init_cond: Line side link training init condition type for 802.3cd       <BR>
 *             If line side modulation is NRZ, then spec CL72/CL93 parameter will be returned         <BR>
 *                   nrz_cl:      Line side link training cfg for CL72 & CL93                           <BR>
 *                       lnktrn_cl_init:   Line side link training init condition type for CL72 & CL93<BR>
 *                       lnktrn_cl_preset: Line side link training preset type for CL72 & CL93           <BR>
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
    capi_lnktrn_info_t* link_trn_info_ptr);

/**
 * @brief      plp_millenio_lw_get_link_training_status(capi_phy_info_t*             phy_info_ptr,
*                                            capi_link_training_status_t* link_trn_status_ptr)
 * @details    This API is used to get link training status <BR>
 *             Note: This function support both System and Line side <BR>
 *                   This funcion only support single-lane operation. <BR>
 *                   If multi-lane mask is passed in, then first valid lane status will be returned. <BR>
 *             The Link training status includes:                                                     <BR>
 *                   lnktrn_en:       Link training enable/disable                         <BR>
 *                   lnktrn_frm_lck:  Link training frame lock                              <BR>
 *                   lnktrn_recv_rdy: Link training receive ready                          <BR>
 *                   lnktrn_done:     Link training link training done                      <BR>
 *                   lnktrn_err:      Link training link training error code                  <BR>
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
    capi_lnktrn_status_t* link_trn_status_ptr);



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
return_result_t plp_millenio_capi_lw_output_recover_clk(capi_phy_info_t* phy_info_ptr, lw_output_recover_clk_cfg_t* lw_rcvr_clk);


/**
 * @brief      plp_millenio_capi_get_lw_sticky_debug_info(capi_phy_info_t* phy_info_ptr, capi_dbg_info_t* sstatus_ptr)
 * @details    This API is used to get the sticky debugging information
 *             Note: This function support Line Side <BR>
 *                   This funcion only support single-lane operation. <BR>
 *                   If multi-lane mask is passed in, then first valid lane status will be returned. <BR>
 *             The reported paramters are for Line sides: <BR>
 *                   s_elos      : LW channel status: - electric los sticky bit   <BR>
 *                   s_oplos     : LW channel status: - optical los sticky bit    <BR>
 *                   s_cdrlol    : LW channel status: - CDR lost of lock sticky bit   <BR> 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] sstatus_ptr: this pointer return sticky debugging information
 * 
 * @return     returns the performance result of the called methode/function
 */

return_result_t plp_millenio_capi_get_lw_sticky_debug_info(capi_phy_info_t* phy_info_ptr, capi_dbg_info_t* sstatus_ptr);


/**
 * @brief      plp_millenio_capi_lw_enable_copper_training(capi_phy_info_t* phy_info_ptr, lw_copper_lnktrn_cfg_t* cfg)
 * @details    This API is used to enable the line side the copper training code
 *             Note: This function support Line Side <BR>
 *                   This funcion support multi-lane operation. <BR>
 *             The config paramters include: <BR>
 *                   enable      : enable this copper link trianing algorithm   <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in] cfg: this pointer carries lw_copper_lnktrn_cfg_t config parameters
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_lw_enable_copper_training(capi_phy_info_t* phy_info_ptr, lw_copper_lnktrn_cfg_t* cfg);

/**
 * @brief      plp_millenio_capi_get_lw_txfir_level_shift(capi_phy_info_t* phy_info_ptr, capi_txfir_level_shift_t* sstatus_ptr)
 * @details    This API is used to get the TXFIR level value, valid range is [0, 127];
 *             Note: This function support Line Side only <BR>
 *                   This funcion support single-lane operation. <BR>
 *                   If multi-lane mask is passed in, then first valid lane TXFIR level will be returned. <BR>
 *             The reported paramters are for Line sides: <BR>
 *                 tx_level_n3: LW TXFIR level -3 value, valid range [0~127];  <BR>
 *                 tx_level_n1: LW TXFIR level -1 value, valid range [0~127];  <BR>
 *                 tx_level_p1: LW TXFIR level +1 value, valid range [0~127];  <BR>
 *                 tx_level_p3: LW TXFIR level +3 value, valid range [0~127];  <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] sstatus_ptr: this pointer return 4 TXFIR level information
 *
 * @return     returns the performance result of the called methode/function
 */

return_result_t plp_millenio_capi_get_lw_txfir_level_shift(capi_phy_info_t* phy_info_ptr, capi_txfir_level_shift_t* tx_level);

/**
 * @brief      plp_millenio_capi_set_lw_txfir_level_shift(capi_phy_info_t* phy_info_ptr, capi_txfir_level_shift_t* sstatus_ptr)
 * @details    This API is used to set the TXFIR level value, valid range is [0, 127];
 *             Note: This function support Line Side only <BR>
 *                   This funcion support multi-lanes operation. <BR>
 *             The config paramters are for Line sides: <BR>
 *                 tx_level_n3: LW TXFIR level -3 value, valid range [0~127];  <BR>
 *                 tx_level_n1: LW TXFIR level -1 value, valid range [0~127];  <BR>
 *                 tx_level_p1: LW TXFIR level +1 value, valid range [0~127];  <BR>
 *                 tx_level_p3: LW TXFIR level +3 value, valid range [0~127];  <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in] sstatus_ptr: this pointer contains 4 TXFIR level information
 *
 * @return     returns the performance result of the called methode/function
 */

return_result_t plp_millenio_capi_set_lw_txfir_level_shift(capi_phy_info_t* phy_info_ptr, capi_txfir_level_shift_t* tx_level);


/**
 * @brief      plp_millenio_capi_config_lw_lnktrn(capi_phy_info_t* phy_info_ptr, capi_lnktrn_cfg_t* cfg)
 * @details    This API is used to config link training extra parameters
 *             Note: This function support Line Side <BR>
 *                   This funcion support multi-lane operation. <BR>
 *             The config paramters include: <BR>
 *                   opposite_cdr_first :  1:wait for opposite cdr_lock is ready before link training start <BR>
 *                                         0: start link training firstly, then check opposite cdr_lock status <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in] cfg: this pointer carries capi_lnktrn_cfg_t config parameters
 *
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_config_lw_lnktrn(capi_phy_info_t* phy_info_ptr, capi_lnktrn_cfg_t* cfg);

/**
 * @brief    plp_millenio_lw_send_cmd_to_fw(capi_phy_info_t* phy_info_ptr, mode_change_command_t cmd)
 * @details  This API is used to send LW command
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
return_result_t plp_millenio_lw_send_cmd_to_fw(capi_phy_info_t* phy_info_ptr, mode_change_command_t cmd);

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
return_result_t plp_millenio_lw_send_resume_lw_cmd(capi_phy_info_t* phy_info_ptr, capi_direction_t direction);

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
return_result_t plp_millenio_lw_send_suspend_lw_cmd(capi_phy_info_t* phy_info_ptr, capi_direction_t direction);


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
return_result_t plp_millenio_lw_set_berlinetta_mode(capi_phy_info_t* phy_info_ptr, uint8_t enable);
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
return_result_t plp_millenio_lw_get_berlinetta_mode(capi_phy_info_t* phy_info_ptr, uint8_t* enable);

return_result_t plp_millenio_lw_get_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr);

return_result_t plp_millenio_lw_set_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr);

return_result_t plp_millenio_lw_init_an_config(capi_phy_info_t* phy_info_ptr, uint16_t lw_lane_mask);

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
return_result_t plp_millenio_host_lw_get_usr_diagnostics(capi_phy_info_t* phy_info_ptr, capi_usr_diag_info_t* vdm_info_ptr);

/**
 * @brief    plp_millenio_capi_lw_prbs_error_analyzer_proj(capi_phy_info_t* phy_info_ptr, uint16_t prbs_err_fec_size, uint32_t timeout_s)
 * @details  This API is used to display PRBS error analyzer projection using LW pseudo FEC
 * The Error Analyzer Projection API observes the number of frame errors in LW pseudo FEC,
 * and then projects it to t=15 errors for KP4 and t=7 for KR4.
 * NOTE: This feature is enabled only if PRBS Checker is configured and enabled
 *
 * @param[in] phy_info_ptr
 * @param[in] prbs_err_fec_size Defines the size of the FEC frames in bits 
 * @param[in] timeout_s Time (in seconds) for which the PRBS errors are accumulated
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_lw_prbs_error_analyzer_proj(capi_phy_info_t* phy_info_ptr, capi_prbs_error_proj_cmd_t cmd, uint16_t prbs_err_fec_size);


#ifdef __cplusplus
}
#endif

#endif /**< CAPI_LW_H */
