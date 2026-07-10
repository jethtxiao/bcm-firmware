/**
 *
 * @file    capi_client.h
 * @author  Firmware Team
 * @date    01/18/2017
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

#ifndef CAPI_CLIENT_H
#define CAPI_CLIENT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "chal_bh_wrapper.h"

typedef struct bh_pll_st_s {
    uint8_t pll_use;
    uint8_t pll_lol;
    uint32_t pll_div;
} bh_pll_st_t;    

typedef struct bh_pll_pick_s {
    boolean use_pll0;
    boolean use_pll1;
    boolean pll_cfg_err;
    boolean pll0_cfg_not_good;
    boolean pll1_cfg_not_good;
} bh_pll_pick_t; 

typedef struct bh_pll_config_s {
    uint8_t pll_id;
    uint32_t div_ratio;
    capi_ref_clk_frq_mode_t ref_clk_freq;
    uint32_t vco_freq;
} bh_pll_config_t; 

/**
 * @brief      plp_millenio_capi_util_get_client_access_address(capi_phy_info_t* phy_info_ptr, uint8_t lane_index)
 * @details    This API is used to get SerDes access info
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  client_error_code: error_code value (client error_code_t type)
 * 
 * @return     returns SerDes access info
 */
srds_access_t plp_millenio_capi_util_get_client_access_address(capi_phy_info_t* phy_info_ptr, uint8_t lane_index);

/**
 * @brief      plp_millenio_client_util_error_code_2_return_result(const err_code_t client_error_code)
 * @details    This API is used to inject error into prbs
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  client_error_code: error_code value (client error_code_t type)
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_util_error_code_2_return_result(const err_code_t client_error_code);


/**
 * @brief       plp_millenio_client_set_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr)
 * @details       This API is used to set the Client side or Line side RX and TX polarity swap <BR>
 *             Note: This function support Line Side, Client side or both Line and Client side <BR>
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
return_result_t plp_millenio_client_set_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr);

/**
 * @brief       plp_millenio_client_get_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* config_info_ptr)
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
return_result_t plp_millenio_client_get_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr);

/**
 * @brief      plp_millenio_client_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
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
return_result_t plp_millenio_client_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr);

/**
 * @brief      plp_millenio_client_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr);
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
return_result_t plp_millenio_client_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr);

/**
 * @brief      plp_millenio_client_set_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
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
return_result_t plp_millenio_client_set_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr);

/**
 * @brief      plp_millenio_client_get_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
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
return_result_t plp_millenio_client_get_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr);



/**
* @brief      plp_millenio_client_get_cdr_lock_status (capi_phy_info_t* phy_info_ptr, uint8_t* lane_cdr_lock_status_ptr)
* @details    This API is used to get the lane cdr lock live status
* information
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] lane_cdr_lock_status_ptr: this pointer return lane cdr lock live status information
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_client_get_cdr_lock_status (capi_phy_info_t* phy_info_ptr, uint8_t* lane_cdr_lock_status_ptr);


/**
 * @brief      plp_millenio_client_get_lane_status_info(capi_phy_info_t* phy_info_ptr, capi_lane_status_info_t* lane_status_info_ptr)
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
return_result_t plp_millenio_client_get_lane_status_info(capi_phy_info_t* phy_info_ptr, capi_lane_status_info_t* lane_status_info_ptr);

/**
 * @brief      plp_millenio_client_get_pmd_info(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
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
return_result_t plp_millenio_client_get_pmd_info(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr);


/**
 * @brief      plp_millenio_client_status_dump(capi_phy_info_t* phy_info_ptr, capi_dump_info_t* dump_info_ptr)
 * @details    This API is used to dump and retrieve the data based on phy_info_ptr and capi_dump_info_t
 *             Depreciated, replaced by plp_millenio_capi_display_config, plp_millenio_capi_display_state and plp_millenio_capi_dsc_dump
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  dump_info_ptr: this pointer contains the information for different dump purpose defined by
 *                             capi_dump_info_t
 * 
 * @return     returns the result of the called methode/function
 */
return_result_t plp_millenio_client_status_dump(capi_phy_info_t* phy_info_ptr, capi_dump_info_t* dump_info_ptr);

/**
 * @brief      plp_millenio_client_set_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t tx_info_ptr)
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
return_result_t plp_millenio_client_set_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr);

/**
 * @brief      plp_millenio_client_get_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t tx_info_ptr)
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
return_result_t plp_millenio_client_get_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr);

/**
 * @brief      plp_millenio_capi_set_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t rx_info_ptr)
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
return_result_t capi_client_set_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr);

/**
 * @brief      plp_millenio_client_get_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t rx_info_ptr)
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
return_result_t plp_millenio_client_get_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr);

/**
 * @brief      plp_millenio_client_set_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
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
return_result_t plp_millenio_client_set_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr);

/**
 * @brief      plp_millenio_client_get_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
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
return_result_t plp_millenio_client_get_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr);

/**
 * @brief      plp_millenio_client_get_core_info(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_info_ptr)
 * @details    This API is used to get pmd core information of Client side only
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  core_info_ptr: a pointer which carries informatino of client side pmd core
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_get_core_info(capi_phy_info_t* phy_info_ptr, capi_core_info_t* core_info_ptr);

/**
 * @brief      plp_millenio_capi_set_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr)
 * @details    This API is obsolete 
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  core_config_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t capi_client_set_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr);

/**
 * @brief      plp_millenio_client_get_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr)
 * @details    This API is used to get core information of system side VCO
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] core_config_ptr: a pointer which carries VCO information 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_get_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr);

/**
 * @brief      plp_millenio_client_set_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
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
return_result_t plp_millenio_client_set_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr);

/**
 * @brief      plp_millenio_client_get_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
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
return_result_t plp_millenio_client_get_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr);

/**
 * @brief      plp_millenio_client_set_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t*  cmd_inf_ptr)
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
return_result_t plp_millenio_client_set_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t* cmd_inf_ptr);

/**
 * @brief      plp_millenio_client_get_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t*  cmd_inf_ptr)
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
return_result_t plp_millenio_client_get_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t* cmd_inf_ptr);

/**
 * @brief      plp_millenio_client_set_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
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
return_result_t plp_millenio_client_set_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

/**
 * @brief      plp_millenio_client_get_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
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
return_result_t plp_millenio_client_get_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

/**
 * @brief      plp_millenio_client_set_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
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
return_result_t plp_millenio_client_set_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

/**
 * @brief      plp_millenio_capi_get_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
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
return_result_t plp_millenio_capi_client_get_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

/**
 * @brief      plp_millenio_client_get_prbs_status(capi_phy_info_t*    phy_info_ptr,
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
return_result_t plp_millenio_client_get_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_status_t* prbs_status_ptr);

/**
 * @brief      capi_get_clear_status(capi_phy_info_t* phy_info_ptr, capi_prbs_type_t ptype)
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
return_result_t plp_millenio_capi_client_clear_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_type_t ptype);

/**
 * @brief      plp_millenio_client_eyescan(capi_phy_info_t* phy_info_ptr, capi_eyescan_info_t* eyescan_info_ptr)
 * @details    This API is used to perform eye_scan on client side only
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  capi_eyescan_info_t: a pointer which carries eyescan info
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_eyescan(capi_phy_info_t* phy_info_ptr, capi_eyescan_info_t* eyescan_info_ptr);

/**
 * @brief      plp_millenio_client_eye_margin_proj(capi_phy_info_t* phy_info_ptr, capi_eye_margin_proj_info_t *eye_proj_info_ptr)
 * @details    This API is used to measure and display BER margin projections on client side only
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  eye_proj_info_ptr: eye margin projection parameters. Use default parameter if it is NULL pointer
 * @param[in]  eye_proj_info_ptr->rate: specifies the data rate in Hz
 * @param[in]  eye_proj_info_ptr->ber_scan_mode: the type of test used to take the data(use #capi_diag_ber_mode_enum)
 * @param[in]  eye_proj_info_ptr->timer_control: sets the total test time in units of ~1.31 seconds
 * @param[in]  eye_proj_info_ptr->max_error_control: sets the error threshold for test in units of 16.(4=64 errors)
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_eye_margin_proj(capi_phy_info_t* phy_info_ptr, capi_eye_margin_proj_info_t *eye_proj_info_ptr);

/**
 * @brief      plp_millenio_client_get_core_diagnostics(capi_phy_info_t* phy_info_ptr, capi_core_diagnostics_t* capi_core_diag_ptr)
 * @details    This API is used to get core diagnostics information for Client or Line side
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] capi_core_diag_ptr: a pointer which carries detail core diagnostics information 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_get_core_diagnostics(capi_phy_info_t* phy_info_ptr, capi_core_diagnostics_t* capi_core_diag_ptr);

/**
 * @brief      plp_millenio_client_get_diagnostics(capi_phy_info_t* phy_info_ptr, capi_diag_info_t* diag_info_ptr)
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
return_result_t plp_millenio_client_get_diagnostics(capi_phy_info_t* phy_info_ptr, capi_diag_info_t* diag_info_ptr);

/**
 * @brief      plp_millenio_client_pmd_info_dump(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
 * @details    This API is used to dump PMD state information for System side
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  pmd_info_ptr: a pointer which carries pmd state info 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_pmd_info_dump(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr);

/**
 * @brief      plp_millenio_client_rx_adaptation_resume(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
 * @details    This API is used for internal testing of System side.
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  md_info_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_rx_adaptation_resume(capi_phy_info_t* phy_info_ptr, capi_enable_t enable);

/**
 * @brief      plp_millenio_client_internal_restart_cdr(capi_phy_info_t* phy_info_ptr)
 * @details    This API is used internal testing
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  md_info_ptr: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_internal_restart_cdr(capi_phy_info_t* phy_info_ptr);

/**
 * @brief      plp_millenio_client_set_link_training_info(capi_phy_info_t*           phy_info_ptr,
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
return_result_t plp_millenio_client_set_link_training_info(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_info_t* link_trn_info_ptr);

/**
 * @brief      plp_millenio_client_get_link_training_info(capi_phy_info_t*           phy_info_ptr,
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
return_result_t plp_millenio_client_get_link_training_info(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_info_t* link_trn_info_ptr);

/**
 * @brief      plp_millenio_client_get_link_training_status(capi_phy_info_t*             phy_info_ptr,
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
return_result_t plp_millenio_client_get_link_training_status(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_status_t* link_trn_status_ptr);

/*---------------------------------------*/
/*  Required Diag/Debug routines  */
/*---------------------------------------*/

/** Display current Core and Lane configuration.
 * @param phy_info_ptr: a pointer which carries detail information necessary to identify the Phy.
 * @return Error Code, if generated (returns RR_SUCCESS if no errors)
 */
return_result_t plp_millenio_client_display_config(capi_phy_info_t* phy_info_ptr);

/** Display current Core and Lane state.
 * @param phy_info_ptr: a pointer which carries detail information necessary to identify the Phy.
 * @return Error Code, if generated (returns RR_SUCCESS if no errors)
 */
return_result_t plp_millenio_client_display_state(capi_phy_info_t* phy_info_ptr);

/** Parameterized diagnostic function which provides comprehensive diagnostic and debug information
 * @param phy_info_ptr: a pointer which carries detail information necessary to identify the Phy.
 * @param diag_level is a MASK style parameter to enable variable level of display.
 *     enum #capi_diag_level_enum can be used to help set the diag_level \n
 * \verbatim
  bit  0 - 1 = display extended lane state similar to existing falcon ext lane state.
           0 = standard display lane state 
  bit  1 - display core state
  bit  2 - event log
  bit  3 - display fast eye scan
  bit  4 - dump reg_dump 1 (core level registers)
  bit  5 - dump reg_dump 2 (lane level registers)
  bit  6 - dump core uC vars
  bit  7 - dump lane uC vars
  bit  8 - display lane debug state
  bit  9 - display data for ber projection vertical
  bit 10 - display data for ber projection horzontal
  bit 11 - event log (safe), which does not involve micro for read  \endverbatim
 *
 * @return Error Code generated by API (returns RR_SUCCESS if no errors)
 */
return_result_t plp_millenio_client_display_diag_data(capi_phy_info_t* phy_info_ptr, enum capi_diag_level_enum diag_level);

/** Parameterized diagnostic function which access to all blackhawk_millenio control and status bits
 * @param phy_info_ptr: a pointer which carries detail information necessary to identify the Phy.
 * @param type controls the type of access requested specified through enum #capi_diag_access_enum \n
 * \verbatim
 type =  0 - Register Read (param becomes count)
 type =  1 - Register Read-Modify-Write (param becomes mask)
 type =  2 - CORE RAM Read byte  (data becomes count)
 type =  3 - CORE RAM Read-Modify-Write byte (param becomes mask)
 type =  4 - CORE RAM Read word  (data becomes count)
 type =  5 - CORE RAM Read-Modify-Write word (param becomes mask)
 type =  6 - LANE RAM Read byte    (data becomes count)
 type =  7 - LANE RAM Read-Modify-Write byte (param becomes mask)
 type =  8 - LANE RAM Read word  (data becomes count)
 type =  9 - LANE RAM Read-Modify-Write word (param becomes mask)
 type = 10 - Global RAM Read byte  (data becomes count)
 type = 11 - Global RAM Read-Modify-Write byte (param becomes mask)
 type = 12 - Global RAM Read word  (data becomes count)
 type = 13 - Global RAM Read-Modify-Write word (param becomes mask)
 type = 14 - uC Command (addr becomes command; param becomes supp_info)
               See microcode for available commands and further information.
 type = 15 - Enable Breakboint 
 type = 16 - Next or Goto Breakpoint (addr becomes breakpoint #)
 type = 17 - Read Breakpoint
 type = 18 - Disable Breakpoint
 type = 19 - Gather BER projection data (addr becomes ber_mode;data becomes max time;param becomes error threshold)
 
 Note: Global RAM access will ONLY WORK on Cores with direct RAM access \endverbatim
 *
 * @param addr in most cases is the address of the register or RAM location
 * @param data in most cases is the data to be written
 * @param param is the multipurpose parameter and can be mask or other data
*/
return_result_t plp_millenio_client_diag_access(capi_phy_info_t* phy_info_ptr, enum capi_diag_access_enum type, uint16_t addr, uint16_t data, uint16_t param);

/** Display current Core state. Read and displays core status variables and fields.
 * @param phy_info_ptr: a pointer which carries detail information necessary to identify the Phy.
 * @return Error Code, if generated (returns RR_SUCCESS if no errors)
 */
return_result_t plp_millenio_client_display_core_state(capi_phy_info_t* phy_info_ptr);

/*-----------------------------*/
/*  Display Serdes Lane State  */
/*-----------------------------*/
/** Display current lane state.
 * Reads and displays all important lane state values in a single line.
 * \n Note: Call functions plp_millenio_blackhawk_millenio_display_lane_state_hdr() before and plp_millenio_blackhawk_millenio_display_lane_state_legend() after
 * to get a formatted lane state display with legend
 * @param phy_info_ptr: a pointer which carries detail information necessary to identify the Phy.
 * @return Error Code generated by API (returns RR_SUCCESS if no errors)
 */
return_result_t plp_millenio_client_display_lane_state(capi_phy_info_t* phy_info_ptr);

/*-------------*/
/*  Event Log  */
/*-------------*/
/** Get Event Log from uC.
 * Dump uC events from core memory.
 * @param phy_info_ptr: a pointer which carries detail information necessary to identify the Phy.
 * @return Error Code generated by API (returns RR_SUCCESS if no errors)
 */
return_result_t plp_millenio_client_read_event_log(capi_phy_info_t* phy_info_ptr);

/**
 * @brief    plp_millenio_capi_prbs_error_analyzer_proj(capi_phy_info_t* phy_info_ptr, uint16_t prbs_err_fec_size, uint8_t hist_errcnt_thresh, uint32_t timeout_s)
 * @details  This API is used to display PRBS error analyzer projection
 * The Error Analyzer Projection API observes the number of frame errors generated  based on hist_threshold value programmed for the given time duration,
 * and then projects it to t=15 errors.
 * NOTE: This feature is enabled only if PRBS Checker is configured and enabled
 *
 * @param[in] phy_info_ptr
 * @param[in] prbs_err_fec_size Defines the size of the FEC frames in bits 
 * @param[in] hist_errcnt_thresh Histogram Error Threshold (range [3-8]). Counts the number of errors in frames for x, x+1,..,x+7 errors in the FEC frames
 * @param[in] timeout_s Time (in seconds) for which the PRBS errors are accumulated
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_client_prbs_error_analyzer_proj(capi_phy_info_t* phy_info_ptr, uint16_t prbs_err_fec_size, uint8_t hist_errcnt_thresh, uint32_t timeout_s);

/**
 * @brief      plp_millenio_client_prbs_inject_error(capi_phy_info_t* phy_info_ptr, capi_prbs_err_inject_t* prbs_err_inj_ptr)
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
return_result_t plp_millenio_client_prbs_inject_error(capi_phy_info_t* phy_info_ptr, capi_prbs_err_inject_t* prbs_err_inj_ptr);


/**
 * @brief      plp_millenio_capi_client_txpi_cnfg(capi_phy_info_t* phy_info_ptr, uint8_t txpi_en_val)
 * @details    This API is used to inject error into prbs
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  txpi_en_val : value to be written for txpi_en.
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_client_txpi_cnfg(capi_phy_info_t* phy_info_ptr, uint8_t txpi_en_val);


/**
 * @brief      plp_millenio_capi_pick_bh_pll(capi_phy_info_t* phy_info_ptr, capi_port_entry_t *port_ptr, 
                               octal_port_mode_config2_reg_t *pm_cfg2_ptr)
 * @details    This API is used to make decision for the BH PLL selection
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  port_ptr : a pointer which carries the mode config information
 * @param[in]  pll_div :  PLL divider of this port
 * @param[out]  port_ptr : a pointer which carries the mode config2 register value
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_pick_bh_pll(capi_phy_info_t* phy_info_ptr, capi_port_entry_t *port_ptr, 
                               uint32_t pll_div, octal_port_mode_config2_reg_t *pm_cfg2_ptr);

return_result_t plp_millenio_client_init_an_config(capi_phy_info_t* phy_info_ptr, uint16_t bh_lane_mask);
return_result_t plp_millenio_client_set_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr);
return_result_t plp_millenio_client_get_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr);

/**
 * @brief       plp_millenio_client_configure_pll(api_phy_info_t* phy_info_ptr, const bh_pll_config_t *pll_config_ptr)
 *
 * @details     This function is used to configure blackhawk pll divider value
 *
 * @ property   None
 * @ public     None
 * @ private    None
 * @example     None
 *
 * @param[in]   phy_info_ptr: phy info pointer
 * @param[in]   pll_config_ptr: PLL configuration
 *
 * @return  returns the performance result of the called methode/function
 */
return_result_t plp_millenio_client_configure_pll(capi_phy_info_t* phy_info_ptr, const bh_pll_config_t *pll_config_ptr);

#ifdef __cplusplus
}
#endif

#endif /**< CAPI_CLIENT_H */

