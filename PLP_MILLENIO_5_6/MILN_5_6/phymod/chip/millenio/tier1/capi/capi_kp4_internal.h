/**
 *
 * @file    capi_kp4_internal.h
 * @author  Firmware Team
 * @date     12/01/2016
 * @version 1.0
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

#ifndef CAPI_KP4_INTERNAL_H
#define CAPI_KP4_INTERNAL_H

#ifdef __cplusplus
extern "C" {
#endif

    typedef struct egr_kp4_pgen_bndl_s {
        uint8_t premux_quad;        /*!< input: egress path pcs_premux quad num from port_entry table */
        uint8_t premux_inst;        /*!< input: egress path pcs_premux instance num from port_entry table */
        uint8_t premux_bndl;        /*!< input: egress path pcs_premux bundle num from port_entry table */
        uint8_t premux_rdctrl_bndl; /*!< input: egress path am_gap_gen logic bundle num from port_entry table */
        uint8_t premux_rdctrl_quad; /*!< input: egress path am_gap_gen logic quad num from port_entry table */
        uint8_t premux_rdctrl_ckmux;/*!< input: egress path am_gap_gen logic clock mux sel from port_entry table */
        uint8_t fec_dec_fwd_en;     /*!< input: egress path fec_dec_fwd is enabled from port-config status */
    } egr_kp4_pgen_bndl_t;          /*!< egress path kp4 pgen bundle info structure */

    typedef struct igr_kp4_pgen_bndl_s {
        uint8_t pcsdmux_quad;       /*!< input: ingress path pcs_dmux quad num from port_entry table */
        uint8_t pcsdmux_bndl;       /*!< input: ingress path pcs_dmux bundle num from port_entry table */
        uint8_t fec_dec_fwd_en;     /*!< input: ingress path fec_dec_fwd is enabled from port-config status */
    } igr_kp4_pgen_bndl_t;          /*!< ingress path kp4 pgen/pmon bundle info structure */

    typedef struct kp4_fec_deterr_mask_cfg_s {
        uint16_t mask_0;            /*!< input: bit-mask for data[15:0] for error injection */
        uint16_t mask_1;            /*!< input: bit-mask for data[31:16] for error injection */
        uint16_t mask_2;            /*!< input: bit-mask for data[47:32] for error injection */
        uint16_t mask_3;            /*!< input: bit-mask for data[63:48] for error injection */
        uint16_t mask_4;            /*!< input: bit-mask for data[79:64] for error injection */
        uint8_t  mask_col_idx;      /*!< input: column index for which 80-bits bit-mask to be used for error injection */
    } kp4_fec_deterr_mask_cfg_t;    /*!< One Column Index/Mask Configuration for FEC Decoder Deterministic Error Injection */

    typedef struct kp4_fec_deterr_cfg_s {
        kp4_fec_deterr_mask_cfg_t  first_col_cfg [4];   /*!< input: first column error injection index and mask; each array elment indiacates 50g bundle processing */
        kp4_fec_deterr_mask_cfg_t  second_col_cfg [4];  /*!< input: second column error injection index and mask; each array elment indiacates 50g bundle processing */
        uint16_t                   max_frame;           /*!< input: number of fec code-words for error injection; applicable for all 50g bundle processing */
        capi_fec_mode_t            fec_mode;            /*!< input : Client / Line side selection */
    } kp4_fec_deterr_cfg_t;                             /*!< FEC Decoder Determinitic Error Injection config */

    typedef enum kp4_fec_deterr_type_e {
        CAPI_FEC_DETERR_TYPE_UNCORR     = 0,    /*!< FEC Deterministic Error Type - Uncorrectable CW Error */
        CAPI_FEC_DETERR_TYPE_CORR       = 1     /*!< FEC Deterministic Error Type - Correctable CW Error */
    } kp4_fec_deterr_type_t;                    /*!< FEC Deterministic Error Type enum */

    typedef enum kp4_fec_deterr_bitmask_mode_e {
        CAPI_FEC_DETERR_BITMASK_MODE_STATIC     = 0,    /*!< FEC Deterministic Error Injection BitError Mask Type - Static; to use user config value */
        CAPI_FEC_DETERR_BITMASK_MODE_DYNAMIC    = 1     /*!< FEC Deterministic Error Injection BitError Mask Type - Dynamic; to use random config value 0x1..0x3FF */
    } kp4_fec_deterr_bitmask_mode_t;                    /*!< FEC Deterministic Error Injection BitError Mask Type enum */

    typedef enum kp4_fec_deterr_symblerr_mode_e {
        CAPI_FEC_DETERR_SYMBLERR_MODE_STATIC    = 0,    /*!< FEC Deterministic Error Injection Symbol Error Type - Static; to use user defined config for symbol error per CW */
        CAPI_FEC_DETERR_SYMBLERR_MODE_DYNAMIC   = 1     /*!< FEC Deterministic Error Injection Symbol Error Type - Dynamic, to use random confif for symbol error per CW */
    } kp4_fec_deterr_symblerr_mode_t;                   /*!< FEC Deterministic Error Injection Symbol Error Type enum */

    typedef enum kp4_fec_deterr_bndl_sel_e {
        CAPI_FEC_DETERR_BNDL_SEL_FEC_A0  = 0x1,     /*!< for 100g/200g part A_0 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_A1  = 0x2,     /*!< for 100g/200g part A_1 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_A01 = 0x3,     /*!< for 100g/200g part A_01 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_B0  = 0x4,     /*!< for 200g part B_0 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_B1  = 0x8,     /*!< for 200g part B_1 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_B01 = 0xC,     /*!< for 200g part B_01 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_A0B0= 0x5,     /*!< for 200g part A_0+B_0 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_A0B1= 0x9,     /*!< for 200g part A_0+B_1 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_A1B0= 0x6,     /*!< for 200g part A_1+B_0 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_A1B1= 0xA,     /*!< for 200g part A_1+B_1 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_A0B = 0xD,     /*!< for 200g part A_0+B_01 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_A1B = 0xE,     /*!< for 200g part A_0+B_01 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_AB0 = 0x7,     /*!< for 200g part A_01+B_0 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_AB1 = 0xB,     /*!< for 200g part A_01+B_1 */
        CAPI_FEC_DETERR_BNDL_SEL_FEC_AB  = 0xF,     /*!< for 200g part A_01+B_01 */
    } kp4_fec_deterr_bndl_sel_t;                    /*!< FEC Deterministic Error Injection fec bundle enum */

    typedef struct kp4_fec_deterr_config_s {
        kp4_fec_deterr_type_t           err_type;                       /*!< input: Error injection type -- uncorrectable CW or correctable CW */
        uint16_t                        cw_err_count;                   /*!< input: Number of CW for error injection; 0..65535 */
        kp4_fec_deterr_symblerr_mode_t  symbl_err_mode;                 /*!< input: Symbol Error count selection -- static as symbl_err_per_cw or dynamic as randomy selected based on err_type */
        uint16_t                        symbl_err_per_cw;               /*!< input: Number of Symbols per CW for error injection; 0..16 */
        kp4_fec_deterr_bitmask_mode_t   bit_mask_mode;                  /*!< input: Bit Error mask selection -- static as static_biterr_mask_per_symbl or dynamic as randomly selected */
        uint16_t                        biterr_mask_per_symbl;          /*!< input: static bit error mask per symbol (10-bits); 0x000..0x3FF */
        kp4_fec_deterr_bndl_sel_t       bndl_sel;                       /*!< input: bundle selection for 50g processing; applicable for 100g and 200g only */
        capi_fec_mode_t                 fec_mode;                       /*!< input: Client / Line side selection */
    } kp4_fec_deterr_config_t;                                          /*!< FEC Deterministic Error Injection user config structure */

    return_result_t plp_millenio_kp4_set_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

    return_result_t plp_millenio_kp4_get_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

    return_result_t plp_millenio_kp4_set_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

    return_result_t plp_millenio_kp4_get_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

    return_result_t plp_millenio_kp4_prbs_inject_error(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr, capi_prbs_err_inject_t* prbs_err_inj_ptr);

    return_result_t plp_millenio_kp4_get_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_status_t* prbs_st_ptr);

    return_result_t plp_millenio_kp4_clear_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_type_t ptype);

    return_result_t plp_millenio_kp4_set_deterrinj_config (capi_phy_info_t* phy_info_ptr, kp4_fec_deterr_cfg_t* kp4_fec_deterr_cfg_ptr);

    return_result_t kp4_get_deterrinj_config (capi_phy_info_t* phy_info_ptr, kp4_fec_deterr_cfg_t* kp4_fec_deterr_cfg_ptr);

    return_result_t plp_millenio_kp4_get_deterrinj_start (capi_phy_info_t* phy_info_ptr, capi_fec_mode_t* fec_mode_ptr);

    return_result_t plp_millenio_kp4_config_deterr_inject (capi_phy_info_t* phy_info_ptr, kp4_fec_deterr_config_t* fec_deterr_config_ptr);

#ifdef __cplusplus
}
#endif

#endif

