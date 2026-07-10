/**
 *
 * @file    capi_pcs_common.h
 * @author  Firmware Team
 * @date
 * @version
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

#ifndef CAPI_PCS_COMMON_H
#define CAPI_PCS_COMMON_H

#include "capi_port_mode.h"

#ifdef __cplusplus
extern "C" {
#endif

    typedef enum pcs_function_mode_e {
        PCS_MODE_NONE = 0,  /**<  Data Rate : NA  */
        PCS_MODE_400G = 1,  /**<  Data Rate : 400G    */
        PCS_MODE_200G = 2,  /**<  Data Rate : 200G    */
        PCS_MODE_100G = 3,  /**<  Data Rate : 100G    */
        PCS_MODE_REST = 4,  /**<  Data Rate : 50/40/25G   */
        PCS_MODE_MAX,       /**<  ENUM size marker  */
    } pcs_function_mode_t; /**<  PCS Function Mode */

    typedef enum am_cycle_val_e {
        /*  am_cycle = number of AM/bus width   */
        AM_CYCLE_200G       =   16/8,    /**<  AM Cycle for 200 G   */
        AM_CYCLE_100G       =   20/4,    /**<  AM Cycle for 100 G   */
        AM_CYCLE_50GC       =   4/2,     /**<  AM Cycle for 50 G Consortium */
        AM_CYCLE_50GE       =   4/2,     /**<  AM Cycle for 50 G IEEE   */
        AM_CYCLE_40G_4LN    =   4/4,     /**<  AM Cycle for 40 G_4Ln  */
        AM_CYCLE_40G_2LN    =   4/2,     /**<  AM Cycle for 40 G_2Ln  */
        AM_CYCLE_25G        =   4/1      /**<  AM Cycle for 25 G    */
    }   am_cycle_val_t; /**<  AM Cycle Value */

    typedef enum am_interval_val_e {
        /*  Programmed value is 1 less of actual value  */
        AM_INTERVAL_200G    =   40960-1,    /**<  AM Interval for 200 G   */
        AM_INTERVAL_100G    =   81920-1,    /**<  AM Interval for 100 G   */
        AM_INTERVAL_50GC    =   32768-1,    /**<  AM Interval for 50 G Consortium */
        AM_INTERVAL_50GE    =   40960-1,    /**<  AM Interval for 50 G IEEE   */
        AM_INTERVAL_40G_4LN =   16384-1,    /**<  AM Interval for 40 G_4Ln  */
        AM_INTERVAL_40G_2LN =   32768-1,    /**<  AM Interval for 40 G_2Ln  */
        AM_INTERVAL_25G     =   81920-1,    /**<  AM Interval for 25 G    */
    }   am_interval_val_t; /**<  AM Interval value */

    /**<  This structure captures all the configured values for patt_gen/chk */
    typedef struct patt_cnfg_stat_s {
        /*  These variables are common for gen and check status (no prefix) */
        uint8_t     sync_hdr_stat;          /**<  Fixed-pattern sync-header   */
        uint8_t     word_cnfg_stat;         /**<  Fixed pattern word  */
        uint8_t     dpath_width_stat;       /**<  DPATH width for supplied bundle */
        /*  These variables are only valid for generator status (prefix - gen)  */
        uint8_t     gen_scrm_en_stat;       /**<  scrambler enable status */
        uint8_t     gen_am_ins_en_stat;     /**<  am_ins enable status    */
        uint8_t     gen_am_cycle_ovrd_stat; /**<  am_cycle override enable status */
        uint8_t     gen_am_cycle_oval_stat; /**<  am_cycle override value status  */
        uint8_t     gen_am_gap_ovrd_stat;   /**<  am_gap override enable status   */
        uint8_t     gen_am_gap_oval_stat;   /**<  am_gap override value status    */
        /*  These variables are only valid for checker status (prefix - chk)    */
        uint8_t     chk_sh_mask_stat;       /**<  SH check mask. 0-Check enabled, -Check Disabled */
        uint8_t     chk_dscr_en_stat;       /**<  descrambler enable status   */
    }   patt_cnfg_stat_t; /**<  Fixed pattern generator configuration status */

    /**<  This structure is used for internal processing. */
    typedef struct pcs_glb_info_s {
        /*  premux related variables are required only when patt_gen is from line side (postmux)    */
        uint8_t     premux_inst;        /**<  Used only for line side patt_gen    */
        uint8_t     premux_quad;        /**<  Used only for line side patt_gen    */
        uint8_t     premux_bndl;        /**<  Used only for line side patt_gen    */
        uint8_t     postmux_quad;       /**<  Used only for host side patt_chk    */
        uint8_t     postmux_bndl;       /**<  Used only for host side patt_chk    */
        uint8_t     rd_ctrl_bndl;       /**<  used for rd_ctrl logic  */
        uint8_t     rd_ctrl_quad;       /**<  used for configuring ck_blk_litmt ovrd, value taken from fec_dec_quad  */
        uint8_t     quad_num;           /**<  Quad number in use  */
        uint8_t     bndl_num;           /**<  Quad number in use  */
        uint8_t     sync_hdr[4];        /**<  Selected SYNC-HEADER    */
        uint64_t    word_cnfg[4];       /**<  Selected fix pattern word   */
        uint8_t     chk_mask_sh_err[4]; /**<  0: Enable SH check, 1 : Disable SH check    */
        uint16_t    host_lane_mask;     /**<  Host side lane mask */
        uint16_t    line_lane_mask;     /**<  Line side lane mask */
        capi_fec_type_t     host_fec_type;  /**<  Host side FEC type  */
        capi_fec_type_t     line_fec_type;  /**<  line side FEC type  */
        /*  This structure will be populated when get_patt_info is called   */
        patt_cnfg_stat_t    patt_cnfg_stat;
        /*  Status variables : will be populated when patt_chk_get_err is called    */
        uint16_t    los_stat;           /**<  LOS status.      0 - Rx signal ON (Good), 1 - LOS (Rx signal OFF, Error). This field contains per lane status so every lane of the active port should be checked for getting the complete LOS status. */
        uint16_t    cdr_lock_stat;      /**<  CDR lock status. 0 - CDR Out of Lock,     1 - CDR Locked. This field contains per lane status so every lane of the active port should be checked for getting the complete LOS status.    */
        uint8_t     fec_lock_stat;      /**<  FEC lock status. 0 - FEC Out Of Lock,     1 - FEC Locked. This field contains a consolidated FEC status for the whole port.   */
        uint8_t     pcs_lock_stat;      /**<  PCS lock status. 0 - PCS Out Of Lock,     1 - PCS Locked. This field contains a consolidated PCS status for the whole port.   */
        uint64_t    chk_err_cnt[4];     /**<  Error count from the 4 patt_chk modules. Only the relevant pattern checker's counters will be updated. */
    }   pcs_glb_info_t; /**<  PCS Global Info */


#ifdef __cplusplus
}
#endif

#endif
