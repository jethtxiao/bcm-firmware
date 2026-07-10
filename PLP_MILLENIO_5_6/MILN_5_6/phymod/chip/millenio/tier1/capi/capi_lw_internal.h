/**
 *
 * @file    capi_lw_internal.h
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

#ifndef CAPI_LW_INTERNAL_H
#define CAPI_LW_INTERNAL_H
#include "common_def.h"

#ifdef __cplusplus
extern "C" {    
#endif
#include "capi_port_mode.h"
#include "capi_fw_intf.h"

    
typedef struct lw_cfg_override_s {
    uint8_t enable; /**< enable =1 indicate the config value is valid during "SET" */
    uint8_t valid; /**< enable =1 indicate the config value is valid during "GET"*/
    int32_t value; /**<  */
} lw_cfg_override_t; /**< Value Override type */


/**
 * The structure of LW lane config: related both RX/TX data path
 */
typedef struct lw_lane_config_s {

    uint8_t lt_disable_timer; /**< lt_disable_timer */
    uint8_t lt_1st_ppm_step_converge; /**< lt_1st_ppm_step_converge */
    uint8_t tx_ppm_converge_en; /**< tx_ppm_converge_en */
    uint8_t disable_lt_bh_txfir_lmt; /**< disable_lt_bh_txfir_lmt */
    uint8_t disable_lt_rxflt_restart_tx; /**< disable_lt_rxflt_restart_tx */
    uint8_t disable_lt_rxlos_restart_tx; /**< disable_lt_rxlos_restart_tx */
} lw_lane_config_t; /**< LW Lane Config type */



/**
 * The structure of LW RX lane config: related both RX/TX data path
 */
typedef struct lw_lane_rx_config_s {

    lw_cfg_override_t eq_tap_sel; /**< eq_tap_sel: 0-firmware default setting; 1-24 tap; 2-15 tap; 3-9 tap*/
    lw_cfg_override_t rx_symbol_swap; /**< rx_symbol_swap:0- Dont swap the MSB and LSB within a symbol ; 1- swap the MSB and LSB within a symbol */
    lw_cfg_override_t snr_threshold; /**< snr_threshold:0- Dont swap the MSB and LSB within a symbol ; 1- swap the MSB and LSB within a symbol */

    lw_cfg_override_t mtap_coefficient; /**< mtap_coefficient: S5.2 format */
    lw_cfg_override_t pp_mtap_coefficient; /**< pp_mtap_coefficient:  S5.2 format*/

    lw_cfg_override_t phbias_tune_max; /**< phase_bias_max: 0 Default setting. Firmware will take the range 10; None zero value: will be maximum phase bias value for phase bias tune algorithm */
    lw_cfg_override_t phbias_tune_min; /**< phase_bias_min: 0 Default setting. Firmware will take the range -10; None zero value: will be minimum phase bias value for phase bias tune algorithm */
    lw_cfg_override_t disable_static_auto_ph_tune; /**< disable_static_auto_ph_tune: 0 Firmware will run static phase bias tuning algorithm automatically; 1 Disable static phase bias tuning (default value)*/
    lw_cfg_override_t disable_dynamic_auto_ph_tune; /**< disable_dynamic_auto_ph_tune: Note: disable_dynamic_auto_ph_tune is valid only if disable_static_auto_ph_tune is set to 0; 0- enable 1-disable */
    lw_cfg_override_t dynamic_auto_ph_tune_type; /**< dynamic_auto_ph_tune_type: Note: dynamic_auto_ph_tune_type is valid only if both disable_static_auto_ph_tune and disable_dynamic_auto_ph_tune are set to 0; 0-threshold compare; 1--calculation & adjust*/
    lw_cfg_override_t dynamic_auto_ph_tune_shift; /**< dynamic_auto_ph_tune_shift: Note: dynamic_auto_ph_tune_shift is valid only if dynamic_auto_ph_tune_type is 0. But cAPI don't reject this config and firmware will not take it in action*/

    lw_cfg_override_t dpam_cu_adcclip_en; /**< dpam_cu_adcclip_en: Note: in direct copper PAM4 mode, enable adcclip checkup*/
    lw_cfg_override_t dpam_cu_adcclip_th; /**< dpam_cu_adcclip_th: Note: in direct copper PAM4 mode, config different adc clip counter threshold number*/

    lw_cfg_override_t cfg_nrzc_dcoffset_skew_ctrl; /**< cfg_nrzc_dcoffset_skew_ctrl: This parameter only apply for NRZ Copper mode both direct link and link training
                                              0-in default, most NRZ copper will enable integ_ppm_tune, except 100G CR4 or 25G repeater will enable skew & dc_offset ON; 
                                              1-all NRZ copper will force skew & dc_offset OFF
                                              2-all NRZ copper will force skew & dc_offset ON
                                              3-back_compatible original design (2*20G or 2*25G Consortium enable integ_ppm_tune; 25G/eslicer turn SKEW&DC_OFFSET ON; other mode turn SKEW&DC_OFFSET OFF*/
} lw_lane_rx_config_t; /**< LW Lane Config type */


/**
 * The structure of LW lane config: related TX data path only
 */
typedef struct lw_lane_tx_config_s {
    
    lw_cfg_override_t tx_symbol_swap; /**< tx_symbol_swap */
    lw_cfg_override_t tx_prbs_or_squelch; /**< tx_prbs_or_squelch */
    lw_cfg_override_t tx_datapath_sel; /**< tx_datapath_sel */
    lw_cfg_override_t tx_datapath_prbs; /**< tx_datapath_prbs */
    lw_cfg_override_t tx_txpi_cnvrg_time; /**< tx_txpi_cnvrg_time: 500us as unit */
} lw_lane_tx_config_t; /**< LW Lane Config type */

/* NGEN related structs: reused from chal_lw_ngen*.h */
typedef enum {
    RAND_NOISE,
    DET_NOISE,
} ngen_err_type;

typedef enum {
    NGEN_NO_ERROR = 0,
    MSB_ONLY = 1,
    LSB_ONLY = 2,
    LSB_MSB_BOTH = 3,
} ngen_lsb_msb;

typedef struct {
    uint8_t bypass_ngen; /* bypass NGEN */
    ngen_lsb_msb lsb_msb_mode; /* set up LSB/MSB NGEN */
    ngen_err_type err_type; /* error type */
} ngen_mode_cfg_s;

typedef struct {
    uint16_t max_frame_lo; /* low-16b of 48-bit max_frame */
    uint16_t max_frame_md; /* mid-16b of 48-bit max_frame */
    uint16_t max_frame_hi; /* hi-16b of  48-bit max_frame */
    uint16_t frame_len; /* 16b frame length */
} ngen_framing_cfg_s;

typedef struct {
    uint32_t avg_err_per_1m; /*!< Average number of Gaussian bit errors per 1 million bits (0 ~ 1,000,000) for BERin=avg_err_per_1m/1,000,000 */
    uint32_t max_err_per_1m; /*!< Maximum number of bit errors per FEC frame by assuming FEC frame size is 1 million bits (0 ~ 1,000,000). It is normalized by the real FEC frame size. This value is used for BERmax=max_err_per_1m/1,000,000 to limit the upper Gaussian error distribution or to inject fixed number of bit errors per FEC frame by setting it lower than 'avg_err_per_1m'. For normal Gaussian error injection, this value should be set to a very large value (e.g. 1,000,000) */
    uint32_t fec_frame_size; /*!< Number of bits per 1 FEC frame (0 ~ 2^32-1) to setup maximum number of bit errors per FEC frame */
} ngen_rand_cfg_s;

typedef struct capi_ngen_err_inject_s {
    capi_enable_t enable; /**< NGEN enable info */
    uint32_t inject_err_num; /**< NGEN err */
} capi_ngen_err_inject_t;

typedef struct capi_ngen_err_cnt_s {
    uint64_t ngen_tot_bit0s_inj_cnt;
    uint64_t ngen_tot_bit1s_inj_cnt;
    uint64_t ngen_tot_frames_inj_cnt;
    CAPI_DOUBLE ngen_ber;
    uint8_t clr;
} capi_ngen_err_cnt_t;


typedef enum {
    CAPI_ADC_CAL_NEG,
    CAPI_ADC_CAL_POS,
} capi_pos_or_neg;

#define NUM_OF_SUB_ADC 48

typedef struct {
    uint8_t vcode[NUM_OF_SUB_ADC]; /*! The vcode for each sub adc */
} capi_adc_cal_rslt_t;


/**
 * @brief      plp_millenio_lw_internal_set_lt_disable_timer(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to config the LT disable timer setting. 0 -- default enable LT timer; 1 -- disable LT timer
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
return_result_t plp_millenio_lw_internal_set_lt_disable_timer(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr);


/**
 * @brief      plp_millenio_lw_internal_get_lt_disable_timer(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to get the LT disable timer setting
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
return_result_t plp_millenio_lw_internal_get_lt_disable_timer(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr);



/**
 * @brief      plp_millenio_lw_internal_set_lt_disable_timer(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to config the LT (LT first case) PPM converge step by step. 0 -- default disable this feature; 1 -- enable this feature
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
return_result_t plp_millenio_lw_internal_set_lt_ppm_step_converge(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr);


/**
 * @brief      plp_millenio_lw_internal_get_lt_ppm_step_converge(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to get the status of the LT (LT first case) PPM converge step by step.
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
return_result_t plp_millenio_lw_internal_get_lt_ppm_step_converge(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr);


/**
 * @brief      plp_millenio_lw_internal_set_lt_ppm_compare(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to config to enable LW TX PPM conveger compare between BH CDR PPM and LW JF PPM.
 *                      0 -- default disable this feature; 1 -- enable this feature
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
return_result_t plp_millenio_lw_internal_set_lt_ppm_compare(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr);


/**
 * @brief      plp_millenio_lw_internal_get_lt_ppm_compare(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to get the status of "LW TX PPM conveger compare between BH CDR PPM and LW JF PPM"..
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
return_result_t plp_millenio_lw_internal_get_lt_ppm_compare(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr);


/**
 * @brief      plp_millenio_lw_internal_set_disable_lt_bh_txfir_lmt(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to config to disable LW LT BH TXFIR LMT. 
 *             if this feature is enabled, then NRZ LT will don't use IEEE standard setting;
 *                      0 -- default disable this feature; 1 -- enable this feature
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
return_result_t plp_millenio_lw_internal_set_disable_lt_bh_txfir_lmt(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr);


/**
 * @brief      plp_millenio_lw_internal_get_disable_lt_bh_txfir_lmt(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to get the status of "disable LW LT BH TXFIR LMT".
 *             if this feature is enabled, then NRZ LT will don't use IEEE standard setting;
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
return_result_t plp_millenio_lw_internal_get_disable_lt_bh_txfir_lmt(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr);


/**
 * @brief      plp_millenio_lw_internal_set_disable_lt_rx_tx_sync(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to config to disable LW LT RX & TX FSM sync-up. 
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
return_result_t plp_millenio_lw_internal_set_disable_lt_rx_tx_sync(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr);


/**
 * @brief      plp_millenio_lw_internal_get_disable_lt_rx_tx_sync(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr)
 * @details    This API is used to get the status of "disable LW LT RX & TX FSM sync-up".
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
return_result_t plp_millenio_lw_internal_get_disable_lt_rx_tx_sync(capi_phy_info_t* phy_info_ptr, lw_lane_config_t* lane_config_ptr);


/**
 * @brief      plp_millenio_lw_internal_set_txpi_ppm_override(capi_phy_info_t* phy_info_ptr, lane_txpi_override_t txpi_ovrd)
 * @details    This API is used to config to LW PPM offset value to the txPI integ override
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  lane_txpi_override_s: this parameter 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_set_txpi_ppm_override(capi_phy_info_t* phy_info_ptr, lane_txpi_override_t txpi_ovrd);

/**
 * @brief    plp_millenio_lw_send_ignore_fault_cmd(capi_phy_info_t* phy_info_ptr, uint8_t enable)
 * @details  This API is used to set the LW fault ignore 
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
return_result_t plp_millenio_lw_send_ignore_fault_cmd(capi_phy_info_t* phy_info_ptr, uint8_t enable);


/**
 * @brief      plp_millenio_lw_internal_set_rx_info(capi_phy_info_t* phy_info_ptr, lw_lane_rx_config_t* lane_rx_config_ptr)
 * @details    This API is used to config to LW RX config:  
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
return_result_t plp_millenio_lw_internal_set_rx_info(capi_phy_info_t* phy_info_ptr, lw_lane_rx_config_t* lane_rx_config_ptr);


/**
 * @brief      plp_millenio_lw_internal_get_rx_info(capi_phy_info_t* phy_info_ptr, lw_lane_rx_config_t* lane_rx_config_ptr)
 * @details    This API is used to get the eq tap type selection.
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
return_result_t plp_millenio_lw_internal_get_rx_info(capi_phy_info_t* phy_info_ptr, lw_lane_rx_config_t* lane_rx_config_ptr);


/**
 * @brief      plp_millenio_lw_internal_get_tx_info(capi_phy_info_t* phy_info_ptr, lw_lane_tx_config_t* lane_tx_config_ptr)
 * @details    This API is used to get the LW TX parameters:  <BR>
 *             symbol swap: swap MSB and LSB within a symbol.  <BR>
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
return_result_t plp_millenio_lw_internal_get_tx_info(capi_phy_info_t* phy_info_ptr, lw_lane_tx_config_t* lane_tx_config_ptr);


/**
 * @brief      plp_millenio_lw_internal_set_tx_info(capi_phy_info_t* phy_info_ptr, lw_lane_tx_config_t* lane_tx_config_ptr)
 * @details    This API is used to config to LW TX parameters:  <BR>
 *             symbol swap: swap MSB and LSB within a symbol.  <BR>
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
return_result_t plp_millenio_lw_internal_set_tx_info(capi_phy_info_t* phy_info_ptr, lw_lane_tx_config_t* lane_tx_config_ptr);

/**
 * @brief      plp_millenio_lw_internal_set_tx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
 * @details    This API is used to squelch or unsquelch line transmit
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : squelch (1) or unsquelch (0) for line transmit.
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_set_tx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable);


/**
 * @brief      plp_millenio_lw_internal_set_rx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
 * @details    This API is used to squelch or unsquelch line receive
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : squelch (1) or unsquelch (0) for line receive.
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_set_rx_squelch(capi_phy_info_t* phy_info_ptr, capi_enable_t enable);

/**
 * @brief      plp_millenio_lw_inject_ngen_error(capi_phy_info_t* phy_info_ptr, capi_ngen_err_inject_t* ngen_err_inj_ptr)
 * @details    This API is used to inject ngen error
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  capi_ngen_err_inject_t: this parameter indicate the NGEN error structure
 *
 * @return     returns the performance result of the called method/function
 */
return_result_t plp_millenio_lw_inject_ngen_error(capi_phy_info_t* phy_info_ptr, capi_ngen_err_inject_t* ngen_err_inj_ptr);

/**
 * @brief      plp_millenio_lw_get_ngen_ber(capi_phy_info_t* phy_info_ptr, capi_ngen_err_cnt_t* ngen_err_ptr)
 * @details    This API is used to get ngen ber
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  capi_ngen_err_cnt_t: this parameter indicate the NGEN ber structure
 *
 * @return     returns the performance result of the called method/function
 */
return_result_t plp_millenio_lw_get_ngen_ber(capi_phy_info_t* phy_info_ptr, capi_ngen_err_cnt_t* ngen_err_ptr);

/**
 * @brief  plp_millenio_lw_ngen_reset (capi_phy_info_t* phy_info_ptr)
 * @detail reset the NGEN
 * @public
 * @private
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 *
 * @return return_result_t: returns result code
*/
return_result_t plp_millenio_lw_ngen_reset(capi_phy_info_t* phy_info_ptr);

/**
 * @brief      plp_millenio_lw_internal_cfg_disable_los_adcdiv_rst(capi_phy_info_t* phy_info_ptr, uint8_t disable)
 * @details    This API is used to set to disable adcdiv_reset during LOS state
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  disable: 1: disable this feature; 0 : enable this feature (firmware default mode)
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_cfg_disable_los_adcdiv_rst(capi_phy_info_t* phy_info_ptr, uint8_t disable);
    

/**
 * @brief      plp_millenio_lw_internal_cfg_adc_clip_start(capi_phy_info_t* phy_info_ptr)
 * @details    This API is used to start to do adc_clip, need wait for at least 20ms, then start to read the adc_clip counter
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_cfg_adc_clip_start(capi_phy_info_t* phy_info_ptr);

/**
 * @brief      plp_millenio_lw_internal_cfg_adc_clip_read(capi_phy_info_t* phy_info_ptr, uint32_t *adc_clip_cnt)
 * @details    This API is used to read the adc_clip counter
 *             Note: This function include the suspend and resume; Don't apply the suspend & resume sequence external;
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_cfg_adc_clip_read(capi_phy_info_t* phy_info_ptr, uint32_t *adc_clip_cnt);


/**
 * @brief      plp_millenio_lw_internal_get_lvl_snr(capi_phy_info_t* phy_info_ptr, CAPI_DOUBLE *dsnrptr)
 * @details    This API is used to read SNR leveled
 *             Note: This function include the suspend and resume; Don't apply the suspend & resume sequence external;
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out]  dsnrptr: {SNR level number: N, level0 SNR value, level1 SNR value, level N-1 SNR value}
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_get_lvl_snr(capi_phy_info_t* phy_info_ptr, CAPI_DOUBLE *dsnrptr);


/**
 * @brief      plp_millenio_lw_internal_adc_cal_latch_vcode(capi_phy_info_t* phy_info_ptr)
 * @details    This API is used to generate adc cal latch vcode pulse
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_adc_cal_latch_vcode(capi_phy_info_t* phy_info_ptr);


/**
 * @brief      plp_millenio_lw_internal_adc_cal_get_exceed(capi_phy_info_t* phy_info_ptr, uint32_t *adc_clip_cnt)
 * @details    This API is used to get the number of exceed bits
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in] pos: POS or NEG
 * @param[out] exceed_num exceed bit number 
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_adc_cal_get_exceed(capi_phy_info_t* phy_info_ptr, capi_pos_or_neg pos, uint32_t* exceed_num );


/**
 * @brief     plp_millenio_lw_internal_adc_cal_get_vcode(capi_phy_info_t* phy_info_ptr, capi_adc_cal_rslt_t* vcode_ptr )
 * @details    This API is used to get latched code
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] vcode_ptr pointer to vcode stored structure
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_adc_cal_get_vcode(capi_phy_info_t* phy_info_ptr, capi_adc_cal_rslt_t* vcode_ptr );
/**
 * @brief     plp_millenio_lw_display_ffe_slicer_histogram(phy_info_t* phy_info_ptr, uint16_t capmem_count, int display_hist, FILE* dump_handle)
 * @details    This API is used to display ffe slicer histogram
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] vcode_ptr pointer to vcode stored structure
 * 
 * @return     returns the performance result of the called methode/function
 */
void plp_millenio_lw_display_ffe_slicer_histogram(phy_info_t* phy_info_ptr, uint16_t capmem_count, int display_hist, FILE* dump_handle);


/**
 * @brief    plp_millenio_lw_internal_get_ffe_slicer_histogram(phy_info_t* phy_info_ptr, uint16_t capmem_count, uint32_t *lw_slicer_histogram, int32_t *slicer_mean_value)
 * @details  This API is used to get FFE slicer histogram and mean value
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  capmem_count: capture memeory count
 * @param[out]  lw_slicer_histogram: 256 array output FFE slicer histogram
 * @param[out]  slicer_mean_value: 4 slicer mean values (4 levels)
 * 
 * @return     returns the result of the called methode/function, RR_SUCCESS
 */
return_result_t plp_millenio_lw_internal_get_ffe_slicer_histogram(phy_info_t* phy_info_ptr, uint16_t capmem_count, uint32_t *lw_slicer_histogram, int32_t *slicer_mean_value);


/**
 * @brief      plp_millenio_lw_internal_enable_capture_memory(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
 * @details    This API is used to enable memory capture
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : enable capture (1) or disable capture (0) .
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_enable_capture_memory(capi_phy_info_t* phy_info_ptr, capi_enable_t enable);


/**
 * @brief      plp_millenio_lw_internal_dump_capture_memory(capi_phy_info_t* phy_info_ptr, uint8_t src_sel, int8_t* cm_ptr)
 * @details    This API is used to dump memory capture
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : enable capture (1) or disable capture (0) .
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_dump_capture_memory(capi_phy_info_t* phy_info_ptr, uint8_t src_sel, int8_t* cm_ptr);
/**
 * @brief      plp_millenio_lw_internal_get_phase_error(capi_phy_info_t* phy_info_ptr, int16_t *phs_err_ptr)
 * @details    This API is used to get phase error
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  enable : enable capture (1) or disable capture (0) .
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_get_phase_error(capi_phy_info_t* phy_info_ptr, int16_t *phs_err_ptr);


/**
 * @brief      plp_millenio_lw_internal_get_mse(capi_phy_info_t* phy_info_ptr, uint8_t lvl, uint32_t *mse_ptr)
 * @details    This API is used to read MSE value
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  lvl : SNR level.
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_lw_internal_get_mse(capi_phy_info_t* phy_info_ptr, uint8_t lvl, uint32_t *mse_ptr);
#ifdef __cplusplus
}
#endif

#endif /**< CAPI_LW_INTERNAL_H */
