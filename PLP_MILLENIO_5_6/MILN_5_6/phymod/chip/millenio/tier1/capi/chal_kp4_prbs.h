/**
 *
 * @file    chal_kp4_prbs.h
 * @author  Firmware Team
 * @date     02/28/2018
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   this file includes cHAL function implementation.
 *
 * @section
 *
 */

#ifndef CHAL_KP4_PRBS_H
#define CHAL_KP4_PRBS_H


#ifdef __cplusplus
extern "C" {
#endif

    typedef enum kp4_chnl_e {
        FEC_CHNL_A_CH0 = 0,
        FEC_CHNL_A_CH1 = 1,
        FEC_CHNL_B_CH0 = 2,
        FEC_CHNL_B_CH1 = 3,
    } kp4_chnl_t;


    typedef union kp4_pgen_cmn_cfg_u {
        uint16_t words;
        struct {
#ifdef CAPI_IS_BIG_ENDIAN
            uint16_t rsvd0 : 8;
            uint16_t md_en_am_in_prbs : 4;   
            uint16_t md_prbs_test_mode : 4;   
#else
            uint16_t md_prbs_test_mode : 4;   
            uint16_t md_en_am_in_prbs : 4;   
            uint16_t rsvd0 : 8;
#endif
        } fields;
    } kp4_pgen_cmn_cfg_t;

    typedef union kp4_pgen_chnl_cfg_u {
        uint16_t words;
        struct {
#ifdef CAPI_IS_BIG_ENDIAN
            uint16_t md_pgen_stat_updt  : 1;   
            uint16_t rsvd0              : 2;   
            uint16_t md_pgen_err_cont   : 1;   
            uint16_t md_pgen_msb_err    : 1;   
            uint16_t md_pgen_lsb_err    : 1;   
            uint16_t md_pgen_dout_inv   : 1;   
            uint16_t md_pgen_seed_id    : 5;   
            uint16_t md_pgen_seed_load  : 1;   
            uint16_t md_pgen_enable     : 1;   
            uint16_t md_pgen_sw_rstn    : 1;   
            uint16_t md_pgen_clk_dis    : 1;   
#else
            uint16_t md_pgen_clk_dis    : 1;   
            uint16_t md_pgen_sw_rstn    : 1;   
            uint16_t md_pgen_enable     : 1;   
            uint16_t md_pgen_seed_load  : 1;   
            uint16_t md_pgen_seed_id    : 5;   
            uint16_t md_pgen_dout_inv   : 1;   
            uint16_t md_pgen_lsb_err    : 1;   
            uint16_t md_pgen_msb_err    : 1;   
            uint16_t md_pgen_err_cont   : 1;   
            uint16_t rsvd0              : 2;   
            uint16_t md_pgen_stat_updt  : 1;   
#endif
        } fields;
    } kp4_pgen_chnl_cfg_t;

    typedef union kp4_pgen_chnl_sts_u {
        uint16_t words;
        struct {
#ifdef CAPI_IS_BIG_ENDIAN
            uint16_t rsvd0              : 9;   
            uint16_t pgen_md_seed_id    : 5;   
            uint16_t pgen_md_dout_inv   : 1;   
            uint16_t pgen_md_enable     : 1;   
#else
            uint16_t pgen_md_enable     : 1;   
            uint16_t pgen_md_dout_inv   : 1;   
            uint16_t pgen_md_seed_id    : 5;   
            uint16_t rsvd0              : 9;   
#endif
        } fields;
    } kp4_pgen_chnl_sts_t;

#define BITS_UPDATE(X,Y,N)   \
    do {                        \
        if(Y) {                 \
            X |= msbmask(N);    \
        } else {                \
            X &= ~(msbmask(N)); \
        }                       \
    } while(0)


    typedef struct kp4_pgen_cfg_s {
        uint8_t md_pgen_dout_inv;
        uint8_t md_pgen_enable;
    } kp4_pgen_cfg_t;

    typedef struct kp4_pgen_sts_s {
        uint8_t pgen_md_dout_inv;
        uint8_t pgen_md_enable;
    } kp4_pgen_sts_t;

    typedef struct kp4_pgen_errcfg_s {
        uint8_t md_pgen_err_mode;   /* 0: single cycle; 1: continuous */
        uint8_t md_pgen_lsb_err;    /* insert error on lsb bit (rise-edge) */
        uint8_t md_pgen_msb_err;    /* insert error on msb bit (rise-edge) */
    } kp4_pgen_errcfg_t;

    typedef enum kp4_pgen_errtype_e {
        KP4_FEC_PGEN_NO_ERRINSRT        = 0,       /*!< No Error */
        KP4_FEC_PGEN_SINGERR_LSB_ONLY   = 0x2,     /*!< Single error on LSB only*/
        KP4_FEC_PGEN_SINGERR_MSB_ONLY   = 0x1,     /*!< Single error on MSB only*/
        KP4_FEC_PGEN_SINGERR_LSB_MSB    = 0x3,     /*!< Single error on both LSB and MSB */
        KP4_FEC_PGEN_CONTERR_LSB_ONLY   = 0x6,     /*!< Continuous error on LSB only*/
        KP4_FEC_PGEN_CONTERR_MSB_ONLY   = 0x5,     /*!< Continuous error on MSB only */
        KP4_FEC_PGEN_CONTERR_LSB_MSB    = 0x7,     /*!< Continuous error on both LSB and MSB */
    } kp4_pgen_errtype_t;

#define INIT_KP4_FEC_PGEN_CFG(X)    \
    do {                            \
        X.md_pgen_dout_inv     = 0; \
        X.md_pgen_enable       = 0; \
    } while(0)

#define INITPTR_KP4_FEC_PGEN_CFG(X) \
    do {                            \
        X->md_pgen_dout_inv    = 0; \
        X->md_pgen_enable      = 0; \
    } while(0)

#define INIT_KP4_FEC_PGEN_ERRCFG(X) \
    do {                            \
        X.md_pgen_err_mode   = 0;   \
        X.md_pgen_lsb_err    = 0;   \
        X.md_pgen_msb_err    = 0;   \
    } while(0)

#define INITPTR_KP4_FEC_PGEN_ERRCFG(X) \
    do {                            \
        X->md_pgen_err_mode  = 0;   \
        X->md_pgen_lsb_err   = 0;   \
        X->md_pgen_msb_err   = 0;   \
    } while(0)

    typedef enum kp4_pmon_errtype_e {
        KP4_FEC_PMON_NO_ERRINSRT        = 0,       /*!< No Error */
        KP4_FEC_PMON_SINGERR_LSB_ONLY   = 0x2,     /*!< Single error on LSB only*/
        KP4_FEC_PMON_SINGERR_MSB_ONLY   = 0x1,     /*!< Single error on MSB only*/
        KP4_FEC_PMON_SINGERR_LSB_MSB    = 0x3,     /*!< Single error on both LSB and MSB */
        KP4_FEC_PMON_CONTERR_LSB_ONLY   = 0x6,     /*!< Continuous error on LSB only*/
        KP4_FEC_PMON_CONTERR_MSB_ONLY   = 0x5,     /*!< Continuous error on MSB only */
        KP4_FEC_PMON_CONTERR_LSB_MSB    = 0x7,     /*!< Continuous error on both LSB and MSB */
    } kp4_pmon_errtype_t;


#define KP4_PMON_LOCK_THR       2
#define KP4_PMON_UNLOCK_THR     0
#define KP4_PMON_UNLOCK_TOL     16

    typedef union kp4_pmon_cmn_cfg_u {
        uint16_t words;
        struct {
#ifdef CAPI_IS_BIG_ENDIAN
            uint16_t md_dec_prbs_test_mode  : 4;    /*!< RW: pmon test mode for dpath mux */
            uint16_t rsvd0                  : 4;   
            uint16_t md_mask_fec_parity_err : 4;    /*!< RW: 1 for ignoring parity bits for pmon berr; otherwise include it */
            uint16_t md_mask_fec_am_err     : 4;    /*!< RW: 1 for ignoring am bits for pmon berr; otherwise include it */
#else
            uint16_t md_mask_fec_am_err     : 4;   
            uint16_t md_mask_fec_parity_err : 4;   
            uint16_t rsvd0                  : 4;    
            uint16_t md_dec_prbs_test_mode  : 4;   
#endif
        } fields;
    } kp4_pmon_cmn_cfg_t;

    typedef union kp4_pmon_chnl_cfg0_u {
        uint16_t words;
        struct {
#ifdef CAPI_IS_BIG_ENDIAN
            uint16_t pmon_md_lock_f     : 1;    /*!< RO: pmon lock live status */
            uint16_t pmon_md_enable     : 1;    /*!< RO: pmon enable live status */
            uint16_t rsvd1              : 8;   
            uint16_t md_pmon_stat_updt  : 1;    /*!< RW: rise edge detect for live status latch */
            uint16_t rsvd0              : 2;   
            uint16_t md_pmon_enable     : 1;    /*!< RW: pmon enable */
            uint16_t md_pmon_sw_rstn    : 1;    /*!< RW: active low sw reset */
            uint16_t md_pmon_clk_dis    : 1;    /*!< RW: active low clock enable */
#else
            uint16_t md_pmon_clk_dis    : 1;   
            uint16_t md_pmon_sw_rstn    : 1;   
            uint16_t md_pmon_enable     : 1;   
            uint16_t rsvd0              : 2;   
            uint16_t md_pmon_stat_updt  : 1;   
            uint16_t rsvd1              : 8;   
            uint16_t pmon_md_enable     : 1;   
            uint16_t pmon_md_lock_f     : 1;   
#endif
        } fields;
    } kp4_pmon_chnl_cfg0_t;

    typedef union kp4_pmon_chnl_cfg1_u {
        uint16_t words;
        struct {
#ifdef CAPI_IS_BIG_ENDIAN
            uint16_t md_pmon_dout_inv       : 1;    /*!< RW: output inversion */
            uint16_t md_pmon_din_inv        : 1;    /*!< RW: input inversion */
            uint16_t rsvd0                  : 1;    
            uint16_t md_pmon_lock_thr       : 4;    /*!< RW: continuous cycle count for ber less than ber_threshold to declare LOCK */
            uint16_t md_pmon_timer_restart  : 1;    /*!< RW: rise edge detect for restarting TIMER */
            uint16_t md_pmon_timer_irq_clr  : 1;    /*!< RW: TIMER expire sticky status clear */
            uint16_t md_pmon_timer_read     : 1;    /*!< RW: rise edge detect for TIMER status latch */
            uint16_t md_pmon_timer_mode     : 1;    /*!< RW: TIMER mode */
            uint16_t md_pmon_timer_ena      : 1;    /*!< RW: TIMER enable */
            uint16_t pmon_timer_irq         : 1;    /*!< RO: TIMER expire sticky status */
            uint16_t pmon_md_timer_done     : 1;    /*!< RO: TIMER expire live status */
            uint16_t pmon_md_timer_run      : 1;    /*!< RO: TIMER running live status */
#else
            uint16_t pmon_md_timer_run      : 1;   
            uint16_t pmon_md_timer_done     : 1;   
            uint16_t pmon_timer_irq         : 1;   
            uint16_t md_pmon_timer_ena      : 1;   
            uint16_t md_pmon_timer_mode     : 1;   
            uint16_t md_pmon_timer_read     : 1;   
            uint16_t md_pmon_timer_irq_clr  : 1;   
            uint16_t md_pmon_timer_restart  : 1;   
            uint16_t md_pmon_lock_thr       : 4;   
            uint16_t rsvd0                  : 1;   
            uint16_t md_pmon_din_inv        : 1;   
            uint16_t md_pmon_dout_inv       : 1;   
#endif
        } fields;
    } kp4_pmon_chnl_cfg1_t;

    typedef union kp4_pmon_chnl_cfg2_u {
        uint16_t words;
        struct {
#ifdef CAPI_IS_BIG_ENDIAN
            uint16_t pmon_lol_irq           : 1;    /*!< RO: pmon loss of lock sticky status */
            uint16_t md_pmon_lol_irq_clr    : 1;    /*!< RW: pmon loss of lock sticky status clear */
            uint16_t rsvd1                  : 1;    
            uint16_t md_pmon_relock_ena     : 1;    /*!< RW: relock enable; otherwise pmon would be stuck to LoL state */
            uint16_t md_pmon_unlock_thr     : 4;    /*!< RW: continuous cycle count for ber more than ber_threshold to declare LOLOCK */
            uint16_t rsvd0                  : 1;   
            uint16_t md_pmon_unlock_tol     : 7;    /*!< RW: ber threshold for pmon LOCK and LOLOCK */
#else
            uint16_t md_pmon_unlock_tol     : 7;   
            uint16_t rsvd0                  : 1;   
            uint16_t md_pmon_unlock_thr     : 4;   
            uint16_t md_pmon_relock_ena     : 1;   
            uint16_t rsvd1                  : 1;   
            uint16_t md_pmon_lol_irq_clr    : 1;   
            uint16_t pmon_lol_irq           : 1;   
#endif
        } fields;
    } kp4_pmon_chnl_cfg2_t;

    typedef union kp4_pmon_chnl_cfg3_u {
        uint16_t words;
        struct {
#ifdef CAPI_IS_BIG_ENDIAN
            uint16_t pmon_md_dout_inv       : 1;    /*!< RO: output inversion live status */
            uint16_t pmon_md_din_inv        : 1;    /*!< RO: input inversion live status */
            uint16_t rsvd1                  : 3;   
            uint16_t pmon_md_fsm_state      : 3;    /*!< RO: pmon fsm state */
            uint16_t rsvd0                  : 5;   
            uint16_t md_pmon_err_cont       : 1;    /*!< RW: error injection mode: 0 (single); 1 (continuous) */
            uint16_t md_pmon_msb_err        : 1;    /*!< RW: msb bit error; rise edge detect for single error mode */
            uint16_t md_pmon_lsb_err        : 1;    /*!< RW: lsb bit error; rise edge detect for single error mode */
#else
            uint16_t md_pmon_lsb_err        : 1;   
            uint16_t md_pmon_msb_err        : 1;   
            uint16_t md_pmon_err_cont       : 1;   
            uint16_t rsvd0                  : 5;   
            uint16_t pmon_md_fsm_state      : 3;   
            uint16_t rsvd1                  : 3;   
            uint16_t pmon_md_din_inv        : 1;   
            uint16_t pmon_md_dout_inv       : 1;   
#endif
        } fields;
    } kp4_pmon_chnl_cfg3_t;

    typedef union kp4_pmon_chk_chnl_cfg0_u {
        uint16_t words;
        struct {
#ifdef CAPI_IS_BIG_ENDIAN
            uint16_t rsvd2                  : 3;   
            uint16_t pmon_md_berr_oflow_odd : 1;    /*!< RO: ber odd counter oflow sticky indication */
            uint16_t pmon_md_berr_oflow_even: 1;    /*!< RO: ber even counter oflow sticky indication */
            uint16_t rsvd1                  : 3;   
            uint16_t md_pmon_berr_oflow_clr : 1;    /*!< RW: ber counter oflow sticky indication clear */
            uint16_t md_pmon_berr_clr       : 1;    /*!< RW: ber counter clear */
            uint16_t rsvd0                  : 4;   
            uint16_t md_pmon_chk_sw_ena     : 1;    /*!< RW: force enable pmon ber computation */
            uint16_t md_pmon_chk_sw_sel     : 1;    /*!< RW: force select pmon */
#else
            uint16_t md_pmon_chk_sw_sel     : 1;   
            uint16_t md_pmon_chk_sw_ena     : 1;   
            uint16_t rsvd0                  : 4;   
            uint16_t md_pmon_berr_clr       : 1;   
            uint16_t md_pmon_berr_oflow_clr : 1;   
            uint16_t rsvd1                  : 3;   
            uint16_t pmon_md_berr_oflow_even: 1;   
            uint16_t pmon_md_berr_oflow_odd : 1;   
            uint16_t rsvd2                  : 3;   
#endif
        } fields;
    } kp4_pmon_chk_chnl_cfg0_t;

    typedef union kp4_pmon_chk_chnl_cfg1_u {
        uint16_t words;
        struct {
#ifdef CAPI_IS_BIG_ENDIAN
            uint16_t rsvd2                  : 1;   
            uint16_t md_pmon_berr_acc_mode  : 1;   
            uint16_t rsvd1                  : 4;   
            uint16_t md_pmon_burst_err_wdw  : 2;   
            uint16_t rsvd0                  : 1;   
            uint16_t md_pmon_burst_err_thr  : 7;   
#else
            uint16_t md_pmon_burst_err_thr  : 7;   
            uint16_t rsvd0                  : 1;   
            uint16_t md_pmon_burst_err_wdw  : 2;   
            uint16_t rsvd1                  : 4;   
            uint16_t md_pmon_berr_acc_mode  : 1;   
            uint16_t rsvd2                  : 1;   
#endif
        } fields;
    } kp4_pmon_chk_chnl_cfg1_t;

    typedef struct kp4_pmon_cfg_s {
        uint8_t md_pmon_din_inv;
        uint8_t md_pmon_enable;
    } kp4_pmon_cfg_t;

    typedef struct kp4_pmon_sts_s {
        uint8_t pmon_md_fsm_state;  /*!< ST_DISAB=0, ST_INIT=1, ST_ULOCK=3, ST_PLOCK=4, ST_LOCK=5, ST_LOL=6 */
        uint8_t pmon_lol_irq;
        uint8_t pmon_md_lock_f;
        uint8_t pmon_md_din_inv;
        uint8_t pmon_md_enable;
    } kp4_pmon_sts_t;

    typedef struct kp4_pmon_berr_sts_s {
        uint8_t pmon_md_berr_oflow_odd;
        uint8_t pmon_md_berr_oflow_even;
        uint64_t pmon_md_berr_odd;
        uint64_t pmon_md_berr_even;
    } kp4_pmon_berr_sts_t;



    /**
     * @brief    plp_millenio_chal_kp4_pgen_config_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_cfg_t* pvalue_ptr)
     * @detail   block configuration using data structur, enable clock and remove reset
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @param[in] pvalue_ptr: regsiter config data structure; update clock/reset sequencing
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pgen_config_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_cfg_t* pvalue_ptr);


    /**
     * @brief    plp_millenio_chal_kp4_pgen_config_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_cfg_t* pvalue_ptr)
     * @detail   get function for block configuration using data structure
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set first of two consecutive bits for a bundle
     *                             for mode 200 G   -set first of four bits for a bundle
     *
     * @param[out] pvalue_ptr: regsiter config data structure. 
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pgen_config_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_cfg_t* pvalue_ptr);


    /**
     * @brief    plp_millenio_chal_kp4_pgen_status_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_sts_t* pvalue_ptr)
     * @detail   get function for block configuration using data structure
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set first of two consecutive bits for a bundle
     *                             for mode 200 G   -set first of four bits for a bundle
     *
     * @param[out] pvalue_ptr: regsiter config data structure. 
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pgen_status_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_sts_t* pvalue_ptr);


    /**
     * @brief    plp_millenio_chal_kp4_pgen_errcfg_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_errcfg_t* pvalue_ptr)
     * @detail   set function for error insertion config in FEC prbs gen
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @param[in] pvalue_ptr: regsiter config data structure; 
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pgen_errcfg_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_errcfg_t* pvalue_ptr);


    /**
     * @brief    plp_millenio_chal_kp4_pgen_errcfg_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_errcfg_t* pvalue_ptr)
     * @detail   get function for error insertion config in FEC prbs gen
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @param[out] pvalue_ptr: regsiter config data structure; 
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pgen_errcfg_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_errcfg_t* pvalue_ptr);


    /**
     * @brief    plp_millenio_chal_kp4_pgen_errinsrt_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_errtype_t* err_type)
     * @detail   set function for error insertion config in FEC prbs gen
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @param[in] err_type: enum for error insertion type; 
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pgen_errinsrt_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pgen_errtype_t err_type);


    /**
     * @brief    plp_millenio_chal_kp4_pgen_enable_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t enable)
     * @detail   set function for enable/disable of kp4 fec prbs gen
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     *
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @param[in] enable: enable(1) or disable(0) control
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pgen_enable_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t enable);


    /**
     * @brief    plp_millenio_chal_kp4_pgen_enable_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t* enable)
     * @detail   get function for enable/disable of kp4 fec prbs gen
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     *
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @param[out] enable: enable(1) or disable(0) control
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pgen_enable_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t* enable);


    /**
     * @brief    plp_millenio_chal_kp4_pmon_status_updt (phy_info_t* phy_info_ptr, uint8_t chnl_type)
     * @detail   status update function for pmon
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set first of two consecutive bits for a bundle
     *                             for mode 200 G   -set first of four bits for a bundle
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pmon_status_updt (phy_info_t* phy_info_ptr, uint8_t chnl_type);


    /**
     * @brief    plp_millenio_chal_kp4_pmon_berr_status_updt (phy_info_t* phy_info_ptr, uint8_t chnl_type)
     * @detail   status update function for pmon berr
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set first of two consecutive bits for a bundle
     *                             for mode 200 G   -set first of four bits for a bundle
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pmon_berr_status_updt (phy_info_t* phy_info_ptr, uint8_t chnl_type);


    /**
     * @brief    plp_millenio_chal_kp4_pmon_config_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_cfg_t* pvalue_ptr)
     * @detail   block configuration using data structur, enable clock and remove reset
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @param[in] pvalue_ptr: regsiter config data structure; update clock/reset sequencing
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pmon_config_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_cfg_t* pvalue_ptr);

    /**
     * @brief    plp_millenio_chal_kp4_pmon_config_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_cfg_t* pvalue_ptr)
     * @detail   block configuration using data structur, enable clock and remove reset
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @param[in] pvalue_ptr: regsiter config data structure; update clock/reset sequencing
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pmon_config_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_cfg_t* pvalue_ptr);


    /**
     * @brief    plp_millenio_chal_kp4_pmon_status_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_sts_t* pvalue_ptr)
     * @detail   block status using data structure 
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @param[in] pvalue_ptr: regsiter status data structure; 
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pmon_status_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_sts_t* pvalue_ptr);


    /**
     * @brief    plp_millenio_chal_kp4_pmon_status_clr (phy_info_t* phy_info_ptr, uint8_t chnl_type)
     * @detail   clear block status using data structure 
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pmon_status_clr (phy_info_t* phy_info_ptr, uint8_t chnl_type);


    /**
     * @brief    plp_millenio_chal_kp4_pmon_berr_status_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_berr_sts_t* pvalue_ptr)
     * @detail   BER counter status using data structure (latch-and-clear before read count)
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @param[in] pvalue_ptr: regsiter status data structure; 
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pmon_berr_status_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, kp4_pmon_berr_sts_t* pvalue_ptr);


    /**
     * @brief    plp_millenio_chal_kp4_pmon_berr_status_clr (phy_info_t* phy_info_ptr, uint8_t chnl_type)
     * @detail   clear BER counter status using data structure (latch-and-clear before read count)
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pmon_berr_status_clr (phy_info_t* phy_info_ptr, uint8_t chnl_type);


    /**
     * @brief    plp_millenio_chal_kp4_pmon_enable_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t enable)
     * @detail   set function for enable/disable of kp4 fec prbs mon
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     *
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @param[in] enable: enable(1) or disable(0) control
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pmon_enable_set (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t enable);


    /**
     * @brief    plp_millenio_chal_kp4_pmon_enable_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t* enable_ptr)
     * @detail   get function for enable/disable of kp4 fec prbs mon
     * @public
     * @private
     *
     * @param[in] phy_info_ptr:  device base address
     *
     * @param[in] chnl_type[3:0]:  select channel based on corespinding bit -- {8 == b_ch1, 4 == b_ch0, 2 == a_ch1, 1 == a_ch0}
     *                             for mode 25/50 G -set one bit for a bundle
     *                             for mode 100 G   -set two consecutive bits for a bundle
     *                             for mode 200 G   -set four bits for a bundle
     *
     * @param[out] enable_ptr: enable(1) or disable(0) control
     *
     * @return     return_result_t: ENUM return status code as success/warning/error 
     */
    return_result_t plp_millenio_chal_kp4_pmon_enable_get (phy_info_t* phy_info_ptr, uint8_t chnl_type, capi_enable_t* enable_ptr);



#ifdef __cplusplus
}
#endif

#endif

