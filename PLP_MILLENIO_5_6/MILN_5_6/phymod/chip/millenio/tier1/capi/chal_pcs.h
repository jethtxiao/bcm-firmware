/**
 *
 * @file    chal_pcs.h
 * @author  Firmware Team
 * @date     12/01/2016
 * @version 1.0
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
#ifndef CHAL_PCS_H
#define CHAL_PCS_H

#ifdef __cplusplus
extern "C" {
#endif


typedef enum pcs_lane_bndl_e {
    PCS_1LN_BNDL0   = 0x1,    /*!< 10G_1LN, 25G_1LN */
    PCS_1LN_BNDL1   = 0x2,    /*!< 10G_1LN, 25G_1LN */
    PCS_1LN_BNDL2   = 0x4,    /*!< 10G_1LN, 25G_1LN */
    PCS_1LN_BNDL3   = 0x8,    /*!< 10G_1LN, 25G_1LN */
    PCS_2LN_BNDL0   = 0x3,    /*!< 40G_2LN, 50G_2LN */
    PCS_2LN_BNDL2   = 0xC,    /*!< 40G_2LN, 50G_2LN */
    PCS_4LN_BNDL0   = 0xF,    /*!< 40G_4LN, 100G_4LN */
} pcs_lane_bndl_t;

typedef enum pcs_func_mode_e {
    PCS_MODE_10G   = 0,
    PCS_MODE_25G   = 1,
    PCS_MODE_40G   = 2,
    PCS_MODE_50G   = 3,
    PCS_MODE_100G  = 4,
} pcs_func_mode_t;

typedef enum pcs_inst_idx_e {
    PCS_INST0 = 0,
    PCS_INST1 = 1,
} pcs_inst_idx_t;

typedef enum pcs_bndl_idx_e {
    PCS_BNDL0 = 0,
    PCS_BNDL1 = 1,
    PCS_BNDL2 = 2,
    PCS_BNDL3 = 3,
} pcs_bndl_idx_t;

typedef struct quad_modes_stat_s {
    uint8_t hbundle_4ln_0_m3d; 
    uint8_t hbundle_4ln_4_m3d; 
    uint8_t hbundle_2ln_0_m4d; 
    uint8_t hbundle_2ln_2_m4d; 
    uint8_t hbundle_2ln_4_m4d; 
    uint8_t hbundle_2ln_6_m4d; 
} quad_modes_stat_t;

typedef union pcs_muxswitch_bndl_fault_u {
    uint16_t words;
    struct {
#ifdef CAPI_IS_BIG_ENDIAN
        uint16_t bndl_h7_fault  : 1;    
        uint16_t bndl_h6_fault  : 1;    
        uint16_t bndl_h5_fault  : 1;    
        uint16_t bndl_h4_fault  : 1;    
        uint16_t bndl_h3_fault  : 1;    
        uint16_t bndl_h2_fault  : 1;    
        uint16_t bndl_h1_fault  : 1;    
        uint16_t bndl_h0_fault  : 1;    
        uint16_t bndl_h67_fault : 1;    
        uint16_t bndl_h45_fault : 1;    
        uint16_t bndl_h23_fault : 1;    
        uint16_t bndl_h01_fault : 1;    
        uint16_t rsvd           : 2;
        uint16_t bndl_h47_fault : 1;    
        uint16_t bndl_h03_fault : 1;    
#else
        uint16_t bndl_h03_fault : 1;    
        uint16_t bndl_h47_fault : 1;    
        uint16_t rsvd           : 2;
        uint16_t bndl_h01_fault : 1;    
        uint16_t bndl_h23_fault : 1;    
        uint16_t bndl_h45_fault : 1;    
        uint16_t bndl_h67_fault : 1;    
        uint16_t bndl_h0_fault  : 1;    
        uint16_t bndl_h1_fault  : 1;    
        uint16_t bndl_h2_fault  : 1;    
        uint16_t bndl_h3_fault  : 1;    
        uint16_t bndl_h4_fault  : 1;    
        uint16_t bndl_h5_fault  : 1;    
        uint16_t bndl_h6_fault  : 1;    
        uint16_t bndl_h7_fault  : 1;    
#endif
    } fields;
} pcs_muxswitch_bndl_fault_t;

/**
* @brief  plp_millenio_chal_egr_pcsrx_igbox_clsn_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl)
* @detail get igbox clsn sticky status for all phy lanes of PCS RCV traffic bundle on egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[in] egr_pcs_rcv_hostline:  pcs_rcv inst for bndl
* @param[out] igbox_clsn_sticky_ptr:  pointer to igbox clsn (one-hot encoded - valid bits 0..3)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_igbox_clsn_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl);

/**
* @brief  plp_millenio_chal_egr_pcsrx_igbox_clsn_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl)
* @detail get igbox clsn sticky status for all phy lanes of PCS RCV traffic bundle on egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[in] egr_pcs_rcv_hostline:  pcs_rcv inst for bndl
* @param[in] igbox_clsn_sticky_ptr:  pointer to igbox clsn (one-hot encoded - valid bits 0..3)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_igbox_clsn_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl);

/**
* @brief  plp_millenio_chal_igr_pcsrx_igbox_clsn_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, pcs_lane_bndl_t lane_bndl)
* @detail get igbox clsn sticky status for all phy lanes of PCS RCV traffic bundle on ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] igbox_clsn_sticky_ptr:  pointer to igbox clsn (one-hot encoded - valid bits 0..3)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_igbox_clsn_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, pcs_lane_bndl_t lane_bndl);

/**
* @brief  plp_millenio_chal_igr_pcsrx_igbox_clsn_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, pcs_lane_bndl_t lane_bndl)
* @detail get igbox clsn sticky status for all phy lanes of PCS RCV traffic bundle on ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[in] igbox_clsn_sticky_ptr:  pointer to igbox clsn (one-hot encoded - valid bits 0..3)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_igbox_clsn_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* igbox_clsn_sticky_ptr, pcs_lane_bndl_t lane_bndl);

/**
* @brief  plp_millenio_chal_pcsrx_phyl_lane_mapping_stat_get (const phy_info_t* phy_info_ptr, uint8_t* pcs_lane_mapping_ptr, pcs_bndl_idx_t lane_idx)
* @detail get lane mapping status for all logical lanes of PCS RCV
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] lane_idx: lane idx for bndl
* @param[in] func_mode:  speed for bndl
* @param[in] pcs_lane_mapping_ptr:  pcs lane mapping status pointer per physical instance of logical lane; valid values from idx=0..<lane_num-1>
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_phyl_lane_mapping_stat_get (const phy_info_t* phy_info_ptr, uint8_t* pcs_lane_mapping_ptr, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_pcsrx_phyl_bip_err_count_get (const phy_info_t* phy_info_ptr, uint16_t* bip_err_count_ptr, pcs_bndl_idx_t lane_idx)
* @detail get lane bip error counter for all logical lanes of PCS RCV
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] lane_bndl:  lane mask for bndl
* @param[in] func_mode:  speed for bndl
* @param[out] bip_err_count_ptr:  pcs lane bip error counter pointer per physical instance of logical lane; valid values from idx=0..<lane_num-1>
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_phyl_bip_err_count_get (const phy_info_t* phy_info_ptr, uint16_t* bip_err_count_ptr, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_pcsrx_bndl_bip_err_count_update (const phy_info_t* phy_info_ptr, pcs_lane_bndl_t lane_bndl)
* @detail clear/latch lane bip error counter for all logical lanes of PCS RCV
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] lane_bndl:  lane mask for bndl
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_bndl_bip_err_count_update (const phy_info_t* phy_info_ptr, pcs_lane_bndl_t lane_bndl);

/**
* @brief  plp_millenio_chal_pcsrx_phyl_block_lock_stat_get (const phy_info_t* phy_info_ptr, uint8_t* block_lock_ptr, pcs_bndl_idx_t lane_idx)
* @detail get live status for block lock for all logical lanes for one phy-lane of PCS RCV traffic bundle 
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] block_lock_ptr:  block lock stat pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_phyl_block_lock_stat_get (const phy_info_t* phy_info_ptr, uint8_t* block_lock_ptr, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_block_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail get sticky status for block lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] block_lolock_sticky_ptr:  block lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_phyl_block_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_block_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail clear sticky status for block lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] block_lolock_sticky_ptr:  block lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_phyl_block_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_block_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, pcs_bndl_idx_t lane_idx)
* @detail get sticky status for block lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] block_lolock_sticky_ptr:  block lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_phyl_block_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_igr_pcsrx_phyl_block_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, pcs_bndl_idx_t lane_idx)
* @detail clear sticky status for block lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] block_lolock_sticky_ptr:  block lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_phyl_block_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* block_lolock_sticky_ptr, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_pcsrx_phyl_am_lock_stat_get (const phy_info_t* phy_info_ptr, uint8_t* am_lock_ptr, pcs_bndl_idx_t lane_idx)
* @detail get live status for am lock for all logical lanes for one phy-lane of PCS RCV traffic bundle 
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] am_lock_ptr:  am lock stat pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_phyl_am_lock_stat_get (const phy_info_t* phy_info_ptr, uint8_t* am_lock_ptr, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_am_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail get sticky status for am lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] am_lolock_ptr:  am lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_phyl_am_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_am_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail clear sticky status for am lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] am_lolock_ptr:  am lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_phyl_am_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_igr_pcsrx_phyl_am_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, pcs_bndl_idx_t lane_idx)
* @detail get sticky status for am lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] am_lolock_ptr:  am lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_phyl_am_lolock_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_igr_pcsrx_phyl_am_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, pcs_bndl_idx_t lane_idx)
* @detail clear sticky status for am lolock for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] am_lolock_ptr:  am lolock sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_phyl_am_lolock_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* am_lolock_ptr, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_dskw_err_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail get sticky status for dskw error for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_err_ptr:  dskw error sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_phyl_dskw_err_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_egr_pcsrx_phyl_dskw_err_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx)
* @detail clear sticky status for dskw error for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_err_ptr:  dskw error sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_phyl_dskw_err_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_igr_pcsrx_phyl_dskw_err_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, pcs_bndl_idx_t lane_idx)
* @detail get sticky status for dskw error for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_err_ptr:  dskw error sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_phyl_dskw_err_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_igr_pcsrx_phyl_dskw_err_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, pcs_bndl_idx_t lane_idx)
* @detail clear sticky status for dskw error for all logical lanes for one phy-lane of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_err_ptr:  dskw error sticky pointer (0..4 bits valid)
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_phyl_dskw_err_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_err_ptr, pcs_bndl_idx_t lane_idx);

/**
* @brief  plp_millenio_chal_pcsrx_dskw_align_stat_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_align_ptr, pcs_lane_bndl_t lane_bndl)
* @detail get live status for dskw align for PCS RCV traffic bundle 
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_align_ptr:  dskw align stat pointer
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_dskw_align_stat_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_align_ptr, pcs_lane_bndl_t lane_bndl);

/**
* @brief  plp_millenio_chal_egr_pcsrx_dskw_loa_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl)
* @detail get sticky status for deskew loss-of-alignment of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] egr_pcs_rcv_hostline:  egress pcs_rcv instance from port entry
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_loa_ptr:  dskw loa sticky pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_dskw_loa_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl);

/**
* @brief  plp_millenio_chal_egr_pcsrx_dskw_loa_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl)
* @detail clear sticky status for deskew loss-of-alignment of PCS RCV traffic bundle from IRQ implementation for egress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] egr_pcs_rcv_hostline:  egress pcs_rcv instance from port entry
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_loa_ptr:  dskw loa sticky pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_dskw_loa_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, capi_host_inst_t egr_pcs_rcv_hostline, pcs_lane_bndl_t lane_bndl);

/**
* @brief  plp_millenio_chal_igr_pcsrx_dskw_loa_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, pcs_lane_bndl_t lane_bndl)
* @detail get sticky status for deskew loss-of-alignment of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_loa_ptr:  dskw loa sticky pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_dskw_loa_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, pcs_lane_bndl_t lane_bndl);

/**
* @brief  plp_millenio_chal_igr_pcsrx_dskw_loa_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, pcs_lane_bndl_t lane_bndl)
* @detail clear sticky status for deskew loss-of-alignment of PCS RCV traffic bundle from IRQ implementation for ingress path
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] igr_pcs_rcv_hostline:  ingress pcs_rcv instance from port entry
* @param[in] lane_bndl:  lane mask for bndl
* @param[out] dskw_loa_ptr:  dskw loa sticky pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_dskw_loa_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* dskw_loa_sticky_ptr, pcs_lane_bndl_t lane_bndl);

/**
* @brief  plp_millenio_chal_egr_pcsrx_hiber_stat_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_ptr, pcs_bndl_idx_t bndl)
* @detail get high ber sticky status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use PCS_PREMUX_QUAD
* @param[in] bndl:  premux bndl for traffic
* @param[out] high_ber_ptr:  high ber live status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_hiber_stat_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_egr_pcsrx_hiber_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl)
* @detail get high ber sticky status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use PCS_PREMUX_QUAD
* @param[in] bndl:  premux bndl for traffic
* @param[out] high_ber_sticky_ptr:  high ber sticky status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_hiber_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_egr_pcsrx_hiber_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl)
* @detail clear high ber sticky status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use PCS_PREMUX_QUAD
* @param[in] bndl:  premux bndl for traffic
* @param[in] high_ber_sticky_ptr:  high ber sticky status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_hiber_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_igr_pcsrx_hiber_stat_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_ptr, pcs_bndl_idx_t bndl)
* @detail get high ber sticky status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[out] high_ber_ptr:  high ber live status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_hiber_stat_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_igr_pcsrx_hiber_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl)
* @detail get high ber sticky status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[out] high_ber_sticky_ptr:  high ber sticky status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_hiber_sticky_get (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_igr_pcsrx_hiber_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl)
* @detail clear high ber sticky status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[in] high_ber_sticky_ptr:  high ber sticky status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_hiber_sticky_clr (const phy_info_t* phy_info_ptr, uint8_t* high_ber_sticky_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_egr_pcsrx_ber_cnt_get (const phy_info_t* phy_info_ptr, uint32_t* ber_cnt_ptr, pcs_bndl_idx_t bndl)
* @detail get ber counter for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use PCS_PREMUX_QUAD
* @param[in] bndl:  premux bndl for traffic
* @param[in] func_mode:  speed for bndl
* @param[out] ber_cnt_ptr:  ber counter pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_ber_cnt_get (const phy_info_t* phy_info_ptr, uint32_t* ber_cnt_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_egr_pcsrx_ber_cnt_update (const phy_info_t* phy_info_ptr, pcs_bndl_idx_t bndl)
* @detail latch/clear ber counter for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use PCS_PREMUX_QUAD
* @param[in] bndl:  premux bndl for traffic
* @param[in] func_mode:  speed for bndl
* @param[out] ber_cnt_ptr:  ber counter pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_ber_cnt_update (const phy_info_t* phy_info_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_igr_pcsrx_ber_cnt_get (const phy_info_t* phy_info_ptr, uint32_t* ber_cnt_ptr, pcs_bndl_idx_t bndl)
* @detail get ber counter for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[in] func_mode:  speed for bndl
* @param[out] ber_cnt_ptr:  ber counter pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_ber_cnt_get (const phy_info_t* phy_info_ptr, uint32_t* ber_cnt_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_igr_pcsrx_ber_cnt_update (const phy_info_t* phy_info_ptr, pcs_bndl_idx_t bndl)
* @detail latch/clear ber counter for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[in] func_mode:  speed for bndl
* @param[out] ber_cnt_ptr:  ber counter pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_ber_cnt_update (const phy_info_t* phy_info_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_egr_pcsrx_link_stat_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_ptr, quad_modes_stat_t* quad_modes_stat_ptr, pcs_inst_idx_t inst, pcs_bndl_idx_t bndl)
* @detail get live link status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] inst:  premux instance for traffic
* @param[in] bndl:  premux bndl for traffic
* @param[out] link_stat_ptr:  link status live status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_egr_pcsrx_link_stat_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_ptr, quad_modes_stat_t* quad_modes_stat_ptr, pcs_inst_idx_t inst, pcs_bndl_idx_t bndl);

/**
 * @brief  plp_millenio_chal_egr_pcsrx_link_sticky_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, quad_modes_stat_t* quad_modes_stat_ptr, pcs_inst_idx_t inst, pcs_bndl_idx_t bndl)
 * @detail get sticky link status for PCS traffic bundle
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] inst:  premux instance for traffic
 * @param[in] bndl:  premux bndl for traffic
 * @param[out] link_stat_sticky_ptr:  sticky link status pointer 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_egr_pcsrx_link_sticky_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, quad_modes_stat_t* quad_modes_stat_ptr, pcs_inst_idx_t inst, pcs_bndl_idx_t bndl);

/**
 * @brief  plp_millenio_chal_egr_pcsrx_link_sticky_clr (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, quad_modes_stat_t* quad_modes_stat_ptr, pcs_inst_idx_t inst, pcs_bndl_idx_t bndl)
 * @detail clear sticky link status for PCS traffic bundle
 * @public 
 * @private 
 * 
 * @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
 * @param[in] inst:  premux instance for traffic
 * @param[in] bndl:  premux bndl for traffic
 * @param[in] link_stat_sticky_ptr:  sticky link status pointer 
 * @return return_result_t: returns result code
 */
return_result_t plp_millenio_chal_egr_pcsrx_link_sticky_clr (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, quad_modes_stat_t* quad_modes_stat_ptr, pcs_inst_idx_t inst, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_igr_pcsrx_link_stat_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_ptr, pcs_bndl_idx_t bndl)
* @detail get live link status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[out] link_stat_ptr:  link status live status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_link_stat_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_igr_pcsrx_link_sticky_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, pcs_bndl_idx_t bndl)
* @detail get sticky link status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[out] link_stat_sticky_ptr:  sticky link status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_link_sticky_get (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_igr_pcsrx_link_sticky_clr (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, pcs_bndl_idx_t bndl)
* @detail clear sticky link status for PCS traffic bundle
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use QUAD_SLV01_TOP
* @param[in] bndl:  premux bndl for traffic
* @param[in] link_stat_sticky_ptr:  sticky link status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_igr_pcsrx_link_sticky_clr (const phy_info_t* phy_info_ptr, capi_link_sts_t* link_stat_sticky_ptr, pcs_bndl_idx_t bndl);

/**
* @brief  plp_millenio_chal_quad_modes_get (const phy_info_t* phy_info_ptr, quad_modes_stat_t* quad_modes_stat_ptr, uint8_t quad)
* @detail get function for functions modes status for one quad
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer; use OCTAL_TOP_REGS
* @param[in] quad:  logical quad number
* @param[in] quad_modes_stat_ptr:  functional modes status pointer 
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_quad_modes_get (const phy_info_t* phy_info_ptr, quad_modes_stat_t* quad_modes_stat_ptr, uint8_t quad);


/**
* @brief  plp_millenio_chal_pcsrx_phyl_skew_stat_get (const phy_info_t* phy_info_ptr, uint8_t* skew_stat_ptr, pcs_bndl_idx_t lane_idx)
* @detail get lane skew status for all logical lanes of PCS RCV
* @public 
* @private 
* 
* @param[in] phy_info_ptr:  phy_info pointer
* @param[in] lane_idx:  lane index; valid values 0..3 
* @param[out] skew_stat_ptr:  pcs lane skew status pointer per physical instance of logical lane; valid values from idx=0..<lane_num-1>
* @return return_result_t: returns result code
*/
return_result_t plp_millenio_chal_pcsrx_phyl_skew_stat_get (const phy_info_t* phy_info_ptr, uint8_t* skew_stat_ptr, pcs_bndl_idx_t lane_idx);



#ifdef __cplusplus
}
#endif

#endif
