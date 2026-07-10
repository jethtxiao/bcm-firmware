/**
 *
 * @file    capi_port_mode.h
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

/** @file capi_port_mode.h
 *  cAPI prototype definition
 */

#ifndef CAPI_PORT_MODE_H
#define CAPI_PORT_MODE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "capi_cw_portmap.h"  /*script generated header file*/

    

/**
 * The enumeration of chip function mode
 */
typedef enum capi_function_mode_e {
    CAPI_MODE_NONE = 0, /**< No suitable func mode */
    CAPI_MODE_400G = 1, /**< 400G mode */
    CAPI_MODE_200G = 2, /**< 200G mode */
    CAPI_MODE_100G = 3, /**< 100G mode */
    CAPI_MODE_50G = 4, /**< 50G mode */
    CAPI_MODE_40G = 5, /**< 40G mode */
    CAPI_MODE_25G = 6, /**< 25G mode */
    CAPI_MODE_10G = 7, /**< 10G mode */
    CAPI_MODE_1G = 8, /**< 1G mode */
    CAPI_MODE_MAX
} capi_function_mode_t; /**< Chip function mode type */

/**
 * The enumeration of modulation type
 */
typedef enum capi_modulation_e {
    CAPI_MODULATION_NRZ = 0, /**< NRZ modulation type */
    CAPI_MODULATION_PAM4 = 1, /**< PAM4 modulation type */
} capi_modulation_t; /**< Chip port type list*/


/**
 * The enumeration of lane data rate Type
 */
typedef enum capi_lane_data_rate_e {
    CAPI_LANE_DATA_RATE_NONE = 0, /**< Line data rate: None */
    CAPI_LANE_DATA_RATE_1P25 = 1, /**< Line data rate: 1.25G */
    CAPI_LANE_DATA_RATE_10P3125 = 2, /**< Line data rate: 10.3125G  */
    CAPI_LANE_DATA_RATE_20P625 = 3, /**< Line data rate: 20.625G */
    CAPI_LANE_DATA_RATE_25P78125 = 4, /**< Line data rate: 25.78125G  */
    CAPI_LANE_DATA_RATE_26P5625 = 5, /**< Line data rate: 26.5625G */
    CAPI_LANE_DATA_RATE_27P95 = 6, /**< Line data rate: 27.952493G  */
    CAPI_LANE_DATA_RATE_28P125 = 7, /**< Line data rate: 28.125G */
    CAPI_LANE_DATA_RATE_51P5625 = 8, /**< Line data rate: 51.5625G */
    CAPI_LANE_DATA_RATE_53P125 = 9, /**< Line data rate: 53.125 */
    CAPI_LANE_DATA_RATE_54 = 10, /**< Line data rate: 54G ? */
    CAPI_LANE_DATA_RATE_56P25 = 11, /**< Line data rate: 56.25G */
    CAPI_LANE_DATA_RATE_57 = 12, /**< Line data rate: 57G ? */
    CAPI_LANE_DATA_RATE_9P95328 = 13, /**< Line data rate: 9.95328G */
    CAPI_LANE_DATA_RATE_10P52581 = 14, /**< Line data rate: 10.52581G */
    CAPI_LANE_DATA_RATE_10P709 = 15, /**< Line data rate: 10.709G */
    CAPI_LANE_DATA_RATE_10P755 = 16, /**< Line data rate: 10.755G */
    CAPI_LANE_DATA_RATE_11P049 = 17, /**< Line data rate: 11.049G */
    CAPI_LANE_DATA_RATE_11P0957 = 18, /**< Line data rate: 11.0957G */
    CAPI_LANE_DATA_RATE_11P181 = 19, /**< Line data rate: 11.18099736G */
    CAPI_LANE_DATA_RATE_14P025 = 20, /**< Line data rate: 14.025G */
    CAPI_LANE_DATA_RATE_8P5 = 21, /**< Line data rate: 8.5G */
    CAPI_LANE_DATA_RATE_28P05 = 22, /**< Line data rate: 28.05G */
    CAPI_LANE_DATA_RATE_56P1 = 23, /**< Line data rate: 56.1G */
    CAPI_LANE_DATA_RATE_28P0762 = 24, /**< Line data rate: 28.07617699G */
    CAPI_LANE_DATA_RATE_56P1523 = 25, /**< Line data rate: 56.15235398G */
    CAPI_LANE_DATA_RATE_25      = 26, /**< Line data rate: 25.0G */
    CAPI_LANE_DATA_RATE_27P75   = 27, /**< Line data rate: 27.75G */
    CAPI_LANE_DATA_RATE_27P8125 = 28, /**< Line data rate: 27.8125G */
    CAPI_LANE_DATA_RATE_28      = 29, /**< Line data rate: 28.0G */
    CAPI_LANE_DATA_RATE_50      = 30, /**< Line data rate: 50.0G */
    CAPI_LANE_DATA_RATE_55P5    = 31, /**< Line data rate: 55.5G */
    CAPI_LANE_DATA_RATE_55P625  = 32, /**< Line data rate: 55.625G */
    CAPI_LANE_DATA_RATE_56      = 33, /**< Line data rate: 56.0G */
    CAPI_LANE_DATA_RATE_55P905  = 34, /**< Line data rate: 55.904986G */
    CAPI_LANE_DATA_RATE_MAX     = 35

} capi_lane_data_rate_t; /**< Chip lane data rate type*/


/**
 * The enumeration of FEC mode
 */
typedef enum capi_fec_type_e {
    CAPI_FEC_TYPE_PCS = 0, /**< PCS */
    CAPI_FEC_TYPE_FC_FEC = 1, /**< FC_FEC CL74: 50G NRZ*/
    CAPI_FEC_TYPE_RS528 = 2, /**< RS528 KR4*/
    CAPI_FEC_TYPE_RS544 = 3, /**< RS544 KP4 */
    CAPI_FEC_TYPE_RS544_BRLNT = 4, /**< RS544 BRLNT */
    CAPI_FEC_TYPE_NA = 5, /**< Other FEC type: NA */
    CAPI_FEC_TYPE_MAX
} capi_fec_type_t; /**< FEC Count */



typedef enum capi_pll_ratio_list_e {
    CW_LW_PLL_MULTIPLIER_170 = 0,   /*PLL ratio 170*/
    CW_LW_PLL_MULTIPLIER_165 = 1,   /*PLL ratio 165*/
    CW_LW_PLL_MULTIPLIER_132 = 2,   /*PLL ratio 132*/
    CW_LW_PLL_MULTIPLIER_180 = 3,   /*PLL ratio 180*/
    CW_LW_PLL_TYPE_MAX
} capi_pll_ratio_type_t;



typedef enum capi_bh_pll_ratio_list_e {
    CW_BH_PLL_MULTIPLIER_170 = 0,   /*PLL ratio 170*/
    CW_BH_PLL_MULTIPLIER_165 = 1,   /*PLL ratio 165*/
    CW_BH_PLL_MULTIPLIER_132 = 2,   /*PLL ratio 132*/
    CW_BH_PLL_MULTIPLIER_180 = 3,   /*PLL ratio 180*/
    CW_BH_PLL_TYPE_MAX
} capi_bh_pll_ratio_type_t;

typedef enum capi_egr_port_type_e {
    EGR_PAM4_RPTR =1,
    EGR_NRZ_RPTR =2,
    EGR_P2N_RGB_BM =3,
    EGR_N2P_FGB_BM =4,
    EGR_N2N_RGB_BM =5,
    EGR_N2N_FGB_BM =6,
    EGR_P2N_RGB_FEC =7,
    EGR_N2P_FGB_FEC =8,
    EGR_PAM4_HMUX =9,
    EGR_NRZ_HMUX =10,
    EGR_P2N_RGB_HMUX =11,
    EGR_N2N_RGB_HMUX =12,
} capi_egr_port_type_t;

typedef enum capi_igr_port_type_e {
    IGR_PAM4_RPTR =1,
    IGR_NRZ_RPTR =2,
    IGR_N2P_FGB_BM =3,
    IGR_P2N_RGB_BM =4,
    IGR_N2N_FGB_BM =5,
    IGR_N2N_RGB_BM =6,
    IGR_N2P_FGB_FEC =7,
    IGR_P2N_RGB_FEC =8,
    IGR_PAM4_RPTR_BCST =9,
    IGR_NRZ_RPTR_BCSM =10,
    IGR_N2P_FGB_FEC_BCST =11,
    IGR_N2N_FGB_BM_BCST =12,
    IGR_NRZ_RPTR_BCST =13/* ?? */
} capi_igr_port_type_t;


typedef enum capi_host_osr_e {
    CW_BH_OSR_1 = 1,
    CW_BH_OSR_2 = 2,
    CW_BH_OSR_16_5 = 3,
} capi_host_osr_t;


typedef enum capi_line_osr_e {
    CW_LW_OSR_1 = 1,
    CW_LW_OSR_2 = 2,
    CW_LW_OSR_16_5 = 3,
} capi_line_osr_t;


typedef enum capi_q0q1_e {
    CW_QUAD_Q0  = 0,
    CW_QUAD_Q1  = 1,
    CW_QUAD_Q01 = 2
} capi_q0q1_t;


typedef enum capi_host_inst_e {
    CW_INST_HOST_0 = 0,
    CW_INST_HOST_1 = 1,
} capi_host_inst_t;

typedef enum capi_hostline_e {
    CW_INST_LINE = 0, 
    CW_INST_HOST = 1
} capi_hostline_t;


typedef enum capi_ch_e {
    CW_FEC_CORE_CH0A,
    CW_FEC_CORE_CH0B,
    CW_FEC_CORE_CH1A,
    CW_FEC_CORE_CH1B,
} capi_ch_t;

typedef enum capi_rm_ovrd_type_e {
     CAPI_RM_OVRD_NA = 0,  /*Rate mode overridden is not supported*/
     CAPI_RM_OVRD_NO = 1,  /*Rate mode overridden is not.*/
     CAPI_RM_OVRD_YES = 2,  /*Rate mode overridden .*/
} capi_rm_ovrd_type_t;


typedef enum return_stat_e {
   PORT_NO_MATCH = 0,
   PORT_MATCH_FOUND = 1,
   PORT_MATCH_MULTI = 2,
} return_stat_t;

typedef struct cw_bh_config_s {
    capi_lane_data_rate_t data_rate;  /*lane data rate*/
    capi_modulation_t modulation;   /*modulation: 0--NRZ; 1--PAM4*/
    uint8_t osr;   /*Over Sample Rate*/
    capi_bh_pll_ratio_type_t pll_ratio;  /*PLL ratio enum definition; in cAPI will provide another LUT to match with exact interge ratio and fraction ratio*/
    uint16_t lane_mask;  /*lane mask bit mask*/
} capi_bh_lane_lut_info_t;   /*in chip port mode LUT, the lane definition*/

typedef struct cw_lw_config_s {
    capi_lane_data_rate_t data_rate;  /*lane data rate*/
    capi_modulation_t modulation;   /*modulation: 0--NRZ; 1--PAM4*/
    uint8_t osr;   /*Over Sample Rate*/
    capi_pll_ratio_type_t pll_ratio;  /*PLL ratio enum definition; in cAPI will provide another LUT to match with exact interge ratio and fraction ratio*/
    uint16_t lane_mask;  /*lane mask bit mask*/
} capi_lane_lut_info_t;   /*in chip port mode LUT, the lane definition*/


typedef struct capi_port_entry_s {
    capi_port_name_t port_type;
    uint16_t register_addr;
    uint16_t register_field_mask;
    uint8_t ingress_regen_enable;   /*Ingress FEC Term Regeneration Enable*/
    uint8_t egress_regen_enable;    /*Egress FEC Term Regeneration Enable*/
    capi_fec_type_t host_fec;      /*BH(host) FEC config*/
    capi_fec_type_t line_fec;      /*LW(line) FEC config*/
    uint8_t rate_mode; /*Default Rate Mode*/
    /*removed for cAPI, but keep for CW   */
    /*uint16_t rate_mode_override:1;*/

    uint8_t host_fec_type_config_fixed;  /*BH(host) FEC type is fixed or not*/
    uint8_t line_fec_type_config_fixed;  /*LW(line) FEC type is fixed or not*/
    uint16_t fec_type_register_name;     
    uint16_t fec_type_register_shift;

    capi_bh_lane_lut_info_t host_cfg;   /*host config*/
    capi_lane_lut_info_t line_cfg;   /*line config*/

    capi_q0q1_t egr_pcs_rcv_q0q1;
    capi_host_inst_t egr_pcs_rcv_hostline;
    capi_q0q1_t egr_pcs_tmt_q0q1;
    capi_hostline_t egr_pcs_tmt_line;

    capi_q0q1_t egr_pcs_premux_q0q1;
    capi_host_inst_t egr_pcs_premux_hostline;
    capi_q0q1_t egr_pcs_postmux_q0q1;

    capi_q0q1_t egr_fec_enc_top_q0q1;
    capi_hostline_t egr_fec_enc_top_line;
    capi_q0q1_t egr_fec_dec_top_q0q1;
    capi_hostline_t egr_fec_dec_top_host;

    capi_q0q1_t egr_xdecoder_q0q1;
    capi_hostline_t egr_xdecoder_host;
    capi_q0q1_t egr_xdec200g_q0q1;
    capi_hostline_t egr_xdec200g_host;
    capi_q0q1_t egr_dgbox_q0q1;
    capi_hostline_t egr_dgbox_host;

    capi_q0q1_t egr_am_lock_deskew_q0q1;
    capi_hostline_t egr_am_lock_deskew_host;
    capi_q0q1_t egr_kp4_kp4_fec_dec_q0q1;
    capi_hostline_t egr_kp4_kp4_fec_dec_host;
    capi_ch_t egr_kp4_kp4_fec_dec_ch;

    capi_q0q1_t egr_tx_ln_wrap_q0q1;
    capi_q0q1_t egr_quad_slv01_q0q1;
    capi_q0q1_t igr_pcs_rcv_q0q1;
    capi_hostline_t igr_pcs_rcv_line;  
    capi_q0q1_t igr_pcs_tmt_q0q1;
    capi_host_inst_t igr_pcs_tmt_hostline;

    capi_q0q1_t igr_pcs_dmuxing_q0q1;
    capi_q0q1_t igr_fecenc_dmux_bc_ing_q0q1;
    capi_q0q1_t igr_fec_enc_top_q0q1;
    capi_hostline_t igr_fec_enc_top_host;
    capi_q0q1_t igr_fec_dec_top_q0q1;
    capi_hostline_t igr_fec_dec_top_line;

    capi_q0q1_t igr_xdecoder_q0q1;
    capi_hostline_t igr_xdecoder_line;
    capi_q0q1_t igr_xdec200g_q0q1;
    capi_hostline_t igr_xdec200g_line;
    capi_q0q1_t igr_dgbox_q0q1;
    capi_hostline_t igr_dgbox_line;
    capi_q0q1_t igr_am_lock_deskew_q0q1;
    capi_hostline_t igr_am_lock_deskew_line;
    capi_q0q1_t igr_kp4_kp4_fec_dec_q0q1;
    capi_hostline_t igr_kp4_kp4_fec_dec_line;
    capi_ch_t igr_kp4_kp4_fec_dec_ch;

    capi_q0q1_t igr_rx_ln_wrap_q0q1;
    capi_q0q1_t igr_quad_slv01_q0q1;

    uint8_t egr_pcs_premux;
    uint8_t egr_pcs_postmux;
    uint8_t igr_pcs_dmux_ing;
    uint8_t egr_fec_dec;
    uint8_t igr_fec_enc;
    uint8_t igr_fec_dec;
    uint8_t egr_fec_enc;
    uint8_t igr_am_gapgen;
    uint8_t egr_am_gapgen;
    uint8_t egr_am_gapgen_q0q1;
    uint8_t egr_am_gapgen_clkmux_sel;

    capi_rm_ovrd_type_t capi_rate_mode_ovrd;   /*support rate_mode overide or not*/
    capi_function_mode_t capi_func_mode;     /*function mode: 400G, ...., 1G*/
    uint8_t capi_mux_mode;          /*hitless MUX mode: 0: not MUX; 1: MUX*/
    capi_egr_port_type_t egr_port_type;
    capi_igr_port_type_t igr_port_type;
    uint8_t rgb_port;
    uint8_t retimer_port;
    uint8_t line_cb_en;
    uint8_t host_cb_en;
} capi_port_entry_t;

typedef enum cw_bh_vco_rate_e {
    CW_BH_VCO_20P625 = 0,
    CW_BH_VCO_25P78125,
    CW_BH_VCO_26P5625,
    CW_BH_VCO_28P125,
    CW_BH_VCO_MAX
} cw_bh_vco_rate_t ;

typedef enum cw_lw_vco_rate_e {
    CW_LW_VCO_20P625,
    CW_LW_VCO_25P78125,
    CW_LW_VCO_26P5625,
    CW_LW_VCO_28P125,
    CW_LW_VCO_MAX
} cw_lw_vco_rate_t ;

typedef struct capi_bh_rate_s {
    capi_lane_data_rate_t data_rate;  /*lane data rate*/
    capi_modulation_t modulation;   /*modulation: 0--NRZ; 1--PAM4*/
    uint8_t osr;   /*Over Sample Rate*/
    capi_bh_pll_ratio_type_t pll_ratio;  /*PLL ratio enum definition; in cAPI will provide another LUT to match with exact interge ratio and fraction ratio*/
    cw_bh_vco_rate_t vco;
} capi_bh_rate_info_t;   /*in chip port mode LUT, the lane definition*/

typedef struct capi_lw_rate_s {
    capi_lane_data_rate_t data_rate;  /*lane data rate*/
    capi_modulation_t modulation;   /*modulation: 0--NRZ; 1--PAM4*/
    uint8_t osr;   /*Over Sample Rate*/
    capi_pll_ratio_type_t pll_ratio;  /*PLL ratio enum definition; in cAPI will provide another LUT to match with exact interge ratio and fraction ratio*/
    cw_lw_vco_rate_t vco;
} capi_lw_rate_info_t;   /*in chip port mode LUT, the lane definition*/

typedef struct capi_rate_mode_s {
    capi_port_name_t port_type;
    uint8_t rate_mode;
    capi_bh_rate_info_t bh_rate;
    capi_lw_rate_info_t lw_rate;
} capi_rate_mode_t;

typedef struct capi_crossbar_map_s {
    uint16_t bh_logical_lanemask;
    uint16_t lw_logical_lanemask;
    uint8_t bh_cb_en;
    uint8_t lw_cb_en;
    uint16_t bh_physical_lanemask;
    uint16_t lw_physical_lanemask;
} capi_crossbar_map_t;


typedef struct capi_rate_override_map_s {
    capi_rm_ovrd_type_t is_override;
    capi_lane_data_rate_t bh_override_rate;
    capi_modulation_t bh_modulation;
    capi_lane_data_rate_t lw_override_rate;
    capi_modulation_t lw_modulation;
    capi_lane_data_rate_t  bh_converted_rate;
    capi_lane_data_rate_t  lw_converted_rate;
} capi_rate_override_map_t;

#ifdef __cplusplus
}
#endif


#endif /**< CAPI_PORT_MODE_H */
