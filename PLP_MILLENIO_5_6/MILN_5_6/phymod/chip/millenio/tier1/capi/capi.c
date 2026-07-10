/**
 *
 * @file    capi.c
 * @author  Firmware Team
 * @date    02/01/2017
 * @version 0.2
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
#include "type_defns.h"
#include "access.h"
#include "utils/hr_time.h"
#include "whole_image_sram.h"
#include "whole_image_spi.h"
#include "millenio2_spi_program.h"
#include "millenio2_fw_regs_public.h"
#include "chal_bh_wrapper.h"
#include "indirectmdio.h"
#include "common_util.h"
#include "capi.h"
#include "chal_wrapper.h"
#include "regs_common.h"
#include "utils/logger.h"
#include "capi_kp4.h"
#include "capi_pcs.h"
#include "chal_lw_afe.h"
#include "chal_wrapper.h"
#include "millenio_memory_map.h"
#include "capi_diag.h"
#include "capi_platform_adaptor.h"
#include "capi_pcs_internal.h"
#include "capi_pcs_common.h"
#include "capi_pcs_dmux_ing.h"
#include "capi_pcs_premux.h"
#include "capi_pcs_postmux.h"
#include "capi_cw_portmap.h"
#include "capi_port_mode.h"
#include "capi_cmd_intf.h"
#include "capi_lw.h"
#include "capi_client.h"
#include "capi_spi_program.h"
#include "capi_log.h"
#include "chal_an73.h"
#include "capi_test_pattern.h"
#include "capi_pcs_internal.h"
#include "capi_kp4_internal.h"
#include "capi_irq.h"
#include "capi_irq_internal.h"

#include "millenio_blackhawk_ucode_image.h"
#include "chal_bh_wrapper.h"
#include "blackhawk_millenio_functions.h"
#include "srds_api_err_code.h"
#include "blackhawk_millenio_internal_error.h"
#include "capi_rclk.h"
#include "capi_rst.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const capi_port_entry_t plp_millenio_ports[];
extern const capi_rate_mode_t plp_millenio_port_rates[];
#ifdef __cplusplus
}
#endif

#define PHY_QUAD_SEL_REG_ADDR   0x1EB110
#define CHIP_ID_LSB_REG_ADDR    0x1EB2C8

#ifdef __cplusplus
extern "C" {
#endif
extern err_code_t plp_millenio_blackhawk_millenio_INTERNAL_print_err_msg(srds_access_t *sa__, uint16_t err_code, const char *filename, const char *func_name, uint16_t line_num);
#ifdef __cplusplus
}
#endif

return_result_t plp_millenio_get_port_status(capi_phy_info_t* phy_info_ptr, uint32_t pkg_id, uint8_t port_idx, octal_port_mode_status1_reg_t* pmode_st1, octal_port_mode_status2_reg_t* pmode_st2,octal_port_mode_status3_reg_t* pmode_st3, octal_port_mode_status4_reg_t* pmode_st4);

const capi_crossbar_map_t plp_millenio_cb_table[] = {

    {0x000F,0x000F, 1,1,0x00F0, 0x000F},
    {0x00F0,0x00F0, 1,1,0x000F, 0x00F0},
    {0x0F00,0x00F0, 1,1,0xF000, 0x00F0},
    {0x0003,0x0003, 1,1,0x00C0, 0x000C},
    {0x000C,0x000C, 1,1,0x0030, 0x0003},
    {0x0030,0x0030, 1,1,0x000C, 0x00C0},
    {0x00C0,0x00C0, 1,1,0x0003, 0x0030},
    {0x0300,0x0030, 1,1,0xC000, 0x00C0},
    {0x0C00,0x00C0, 1,1,0x3000, 0x0030},
    {0x0001,0x0001, 1,1,0x0080, 0x0008},
    {0x0002,0x0002, 1,1,0x0040, 0x0004},
    {0x0004,0x0004, 1,1,0x0020, 0x0002},
    {0x0008,0x0008, 1,1,0x0010, 0x0001},
    {0x0010,0x0010, 1,1,0x0008, 0x0080},
    {0x0020,0x0020, 1,1,0x0004, 0x0040},
    {0x0040,0x0040, 1,1,0x0002, 0x0020},
    {0x0080,0x0080, 1,1,0x0001, 0x0010},
    {0x0100,0x0010, 1,1,0x8000, 0x0080},
    {0x0200,0x0020, 1,1,0x4000, 0x0040},
    {0x0400,0x0040, 1,1,0x2000, 0x0020},
    {0x0800,0x0080, 1,1,0x1000, 0x0010},
    {0x0F0F,0x00FF, 1,1,0xF0F0, 0x00FF}
};

const int plp_millenio_capi_cb_total_entries = sizeof(plp_millenio_cb_table)/sizeof(capi_crossbar_map_t);

#define CAPI_LANE_DATA_RATE_OVERRIDE_MAX 42

const capi_rate_override_map_t plp_millenio_drate_override_table[CAPI_LANE_DATA_RATE_OVERRIDE_MAX] = {
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_9P95328,  CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_9P95328,  CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_10P3125,  CAPI_LANE_DATA_RATE_10P3125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_10P52581, CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_10P52581, CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_10P3125,  CAPI_LANE_DATA_RATE_10P3125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_10P709,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_10P709,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_10P3125,  CAPI_LANE_DATA_RATE_10P3125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_10P755,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_10P755,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_10P3125,  CAPI_LANE_DATA_RATE_10P3125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_11P049,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_11P049,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_10P3125,  CAPI_LANE_DATA_RATE_10P3125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_11P0957,  CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_11P0957,  CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_10P3125,  CAPI_LANE_DATA_RATE_10P3125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_11P181,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_11P181,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_10P3125,  CAPI_LANE_DATA_RATE_10P3125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_14P025,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_14P025,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_10P3125,  CAPI_LANE_DATA_RATE_10P3125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_8P5,      CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_8P5,      CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_10P3125,  CAPI_LANE_DATA_RATE_10P3125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_20P625,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_20P625,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_25P78125, CAPI_LANE_DATA_RATE_25P78125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_27P95,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_27P95,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_25P78125, CAPI_LANE_DATA_RATE_25P78125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_28P0762,  CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_28P0762,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_25P78125, CAPI_LANE_DATA_RATE_25P78125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_28P05,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_28P05,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_25P78125, CAPI_LANE_DATA_RATE_25P78125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_28P125,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_28P125,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_25P78125, CAPI_LANE_DATA_RATE_25P78125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_25,       CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_25,       CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_25P78125, CAPI_LANE_DATA_RATE_25P78125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_27P75,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_27P75,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_25P78125, CAPI_LANE_DATA_RATE_25P78125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_27P8125,  CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_27P8125,  CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_25P78125, CAPI_LANE_DATA_RATE_25P78125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_28,       CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_28,       CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_25P78125, CAPI_LANE_DATA_RATE_25P78125},

    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_55P905,   CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_55P905,   CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_53P125,   CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_56P1523,  CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_56P1523,  CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_53P125,   CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_56P1,     CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_56P1,     CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_53P125,   CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_56P25,    CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_56P25,    CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_53P125,   CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_50,       CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_50,       CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_53P125,   CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_55P5,     CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_55P5,     CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_53P125,   CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_55P625,   CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_55P625,   CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_53P125,   CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_56,       CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_56,       CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_53P125,   CAPI_LANE_DATA_RATE_53P125},

    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_27P95,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_55P905,   CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_26P5625, CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_28P0762,  CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_56P1523,  CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_26P5625, CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_28P05,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_56P1,     CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_26P5625, CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_28P125,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_56P25,    CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_26P5625, CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_25,       CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_50,       CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_26P5625, CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_27P75,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_55P5,     CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_26P5625, CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_27P8125,  CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_55P625,   CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_26P5625, CAPI_LANE_DATA_RATE_53P125},
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_28,       CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_56,       CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_26P5625, CAPI_LANE_DATA_RATE_53P125},

    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_55P905,   CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_27P95,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_53P125, CAPI_LANE_DATA_RATE_26P5625 },
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_56P1523,  CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_28P0762,  CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_53P125, CAPI_LANE_DATA_RATE_26P5625 },
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_56P1,     CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_28P05,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_53P125, CAPI_LANE_DATA_RATE_26P5625 },
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_56P25,    CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_28P125,   CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_53P125, CAPI_LANE_DATA_RATE_26P5625 },
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_50,       CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_25,       CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_53P125, CAPI_LANE_DATA_RATE_26P5625 },
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_55P5,     CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_27P75,    CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_53P125, CAPI_LANE_DATA_RATE_26P5625 },
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_55P625,   CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_27P8125,  CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_53P125, CAPI_LANE_DATA_RATE_26P5625 },
    {CAPI_RM_OVRD_YES, CAPI_LANE_DATA_RATE_56,       CAPI_MODULATION_PAM4, CAPI_LANE_DATA_RATE_28,       CAPI_MODULATION_NRZ,  CAPI_LANE_DATA_RATE_53P125, CAPI_LANE_DATA_RATE_26P5625 }
};

const int plp_millenio_capi_dr_override_total_entries = sizeof(plp_millenio_drate_override_table)/sizeof(capi_rate_override_map_t);

CAPI_DOUBLE plp_millenio_refclk[CAPI_REF_CLK_FRQ_MAX]={156.25, 312.5, 155.52, 311.04, 106.25, 212.5, 425.0, 1.0, 167.41};
CAPI_DOUBLE plp_millenio_datarate[CAPI_LANE_DATA_RATE_MAX] = {
    0,       /**< CAPI_LANE_DATA_RATE_NONE = 0,  Line data rate: None */
    1250,    /**< CAPI_LANE_DATA_RATE_1P25 = 1,   Line data rate: 1.25G */
    10312.5, /**< CAPI_LANE_DATA_RATE_10P3125 = 2,  Line data rate: 10.3125G  */
    20625,   /**< CAPI_LANE_DATA_RATE_20P625 = 3,  Line data rate: 20.625G */
    25781.5, /**< CAPI_LANE_DATA_RATE_25P78125 = 4,  Line data rate: 25.78125G  */
    26562.5, /**< CAPI_LANE_DATA_RATE_26P5625 = 5,  Line data rate: 26.5625G */
    27952.493,   /**< CAPI_LANE_DATA_RATE_27P95 = 6,  Line data rate: 27.952493G  */
    28125,   /**< CAPI_LANE_DATA_RATE_28P125 = 7,  Line data rate: 28.125G */
    51562.5, /**< CAPI_LANE_DATA_RATE_51P5625 = 8, Line data rate: 51.5625G */
    53125,   /**< CAPI_LANE_DATA_RATE_53P125 = 9,  Line data rate: 53.125 */
    54000,   /**< CAPI_LANE_DATA_RATE_54 = 10, Line data rate: 54G ? */
    56250,   /**< CAPI_LANE_DATA_RATE_56P25 = 11, Line data rate: 56.25G */
    57000,   /**< CAPI_LANE_DATA_RATE_57 = 12,  Line data rate: 57G ? */
    9953.28, /**< CAPI_LANE_DATA_RATE_9P95328 = 13,  Line data rate: 9.95328G */
    10525.81,/**< CAPI_LANE_DATA_RATE_10P52581 = 14,  Line data rate: 10.52581G */
    10709,   /**< CAPI_LANE_DATA_RATE_10P709 = 15,  Line data rate: 10.709G */
    10755,   /**< CAPI_LANE_DATA_RATE_10P755 = 16,  Line data rate: 10.755G */
    11049,   /**< CAPI_LANE_DATA_RATE_11P049 = 17,  Line data rate: 11.049G */
    11095.7, /**< CAPI_LANE_DATA_RATE_11P0957 = 18,  Line data rate: 11.0957G */
    11180.99736, /**< CAPI_LANE_DATA_RATE_11P181 = 19,  Line data rate: 11.181G */
    14025,   /**< CAPI_LANE_DATA_RATE_14P025 = 20,  Line data rate: 14.025G */
    8500,    /**< CAPI_LANE_DATA_RATE_8P5 = 21,  Line data rate: 8.5G */
    28050,   /**< CAPI_LANE_DATA_RATE_28P05 = 22,  Line data rate: 28.05G */
    56100,       /**< CAPI_LANE_DATA_RATE_56P1 = 23,  Line data rate: 56.1G */
    28076.17699, /**< CAPI_LANE_DATA_RATE_28P0762 = 24,  Line data rate: 28.07617699G */
    56152.35398, /**< CAPI_LANE_DATA_RATE_56P1523 = 25,  Line data rate: 56.15235398G */
    25000,       /**< CAPI_LANE_DATA_RATE_25      = 26,  Line data rate: 25.0G */
    27750,       /**< CAPI_LANE_DATA_RATE_27P75   = 27,  Line data rate: 27.75G */
    27812.5,     /**< CAPI_LANE_DATA_RATE_27P8125 = 28,  Line data rate: 27.8125G */
    28000,       /**< CAPI_LANE_DATA_RATE_28      = 29,  Line data rate: 28.0G */
    50000,       /**< CAPI_LANE_DATA_RATE_50      = 30,  Line data rate: 50.0G */
    55500,       /**< CAPI_LANE_DATA_RATE_55P5    = 31,  Line data rate: 55.5G */
    55625,       /**< CAPI_LANE_DATA_RATE_55P625  = 32,  Line data rate: 55.625G */
    56000,       /**< CAPI_LANE_DATA_RATE_56      = 33,  Line data rate: 56.0G */
    55904.986    /**< CAPI_LANE_DATA_RATE_55P905  = 34,  Line data rate: 55.904986G */
};


const uint8_t plp_millenio_lw_osr_mode[CW_LW_OSR_16_5+1] = {1, 1, 2, 1};
const uint8_t plp_millenio_bh_osr_mode[CW_BH_OSR_16_5+1] = {1, 1, 2, 1};

typedef struct capi_pll_ratio_s{
    uint16_t div_int_ratio;
    uint32_t div_frac_ratio;
}capi_pll_ratio_t;

capi_pll_ratio_t plp_millenio_pll_ratio_map[CW_LW_PLL_TYPE_MAX] = {{170, 0}, {165, 0}, {132, 0}, {180, 0}};

/* PLL divider value is calculated from the following formula:
    data_rate * osr_mode *( pam4 ? 0.5 : 1) / plp_millenio_refclk

    (9953.28 * 2 * 1) / 156.25 = 127.401984
    (10525.81 * 2 * 1) / 156.25 = 134.730368
    (10709 * 2 * 1) / 156.25 = 137.0752
    (10755 * 2 * 1) / 156.25 = 137.664
    (11049 * 2 * 1) / 156.25 = 141.4272    
    (11095.7 * 2 * 1) / 156.25 = 142.02496    
    (11181 * 2 * 1) / 156.25 = 143.1168
    (14025 * 2 * 1) / 156.25 = 179.52
    (8500 * 2 * 1) / 156.25 = 108.8
    (27950 * 1 * 1) / 156.25 = 178.88
    (28050 * 1 * 1) / 156.25 = 179.52
    (56100 * 1 * 0.5) / 156.25 = 179.52

   PLL divider fraction is 18 bits, the value must be even number to account for the Blackhawk PLL div2 stage after the VCO 
    ex. PLL div the fraction value of 179.52 divider is 0.52 * 2^18 = 136314.88 = 136314 
*/
/*#define CAPI_CONFIG_RATE_OVERRIDE_USE_LUT */

static uint32_t plp_millenio_lw_bbaddr[4] = {TOP_PAM_AMBA_CH0, TOP_PAM_AMBA_CH1, TOP_PAM_AMBA_CH2, TOP_PAM_AMBA_CH3};

return_result_t set_an_config_from_chip_mode(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr, capi_config_info_t* config_info_ptr);
bool is_an_func_mode(capi_config_info_t* config_info_ptr);

int plp_millenio_sal_current_mdio_port;

#define binary_2_gray(bin_val) ((bin_val) ^ ((bin_val) >> 1))

typedef enum {
    NOT_DROP = 0,
    DROP_ALL = 1,
    DROP_QUAD0 = 2,
    DROP_QUAD1 = 3,
    DROP_MAX
}capi_port_drop_e;


typedef struct {
    uint8_t drop_port_num;
    uint16_t bh_lane_mask;
    uint16_t lw_lane_mask;
    uint8_t blk_offset;
}capi_port_info_t;

static capi_port_info_t plp_millenio_drop_info[DROP_MAX] = {{0}, {MAX_PORT, 0xFFFF, 0xFF, 0}, {MAX_PORT/2, 0xFF, 0xF, 0}, {MAX_PORT/2, 0xFF00, 0xF0, MAX_PORT/2}};
/* Error-check a blackhawk function call, returning RR_ERROR if it fails. */
#define CAPI_CLIENT_EFUN(expr)                      \
        do {                                            \
                err_code_t __err = (err_code_t)expr;        \
                if (__err != ERR_CODE_NONE)                 \
                return RR_ERROR;             \
                } while (0)



return_result_t plp_millenio_capi_send_fw_drop_port_cmd(capi_phy_info_t* phy_info_ptr, uint16_t bh_lane_mask, uint16_t lw_lane_mask, uint16_t command_id)
{
    
    plp_millenio_client_init_an_config(phy_info_ptr, bh_lane_mask);
    plp_millenio_lw_init_an_config(phy_info_ptr, lw_lane_mask);
    return plp_millenio_capi_send_fw_command(phy_info_ptr, bh_lane_mask, lw_lane_mask, command_id);
}

return_result_t plp_millenio_powerdown_port (capi_phy_info_t* phy_info_ptr, int port_index)
{
    ocw_chip_power_down_reg_t power_state;

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    ERR_HSIP(power_state.words = (uint16_t)hsip_rd_reg_((phy_info_ptr), OCW_CHIP_POWER_DOWN_CMD_REG));

    if(port_index==0){
        power_state.fields.p0 = 0x3;
    } else if(port_index==1){
        power_state.fields.p1 = 0x3;
    } else if(port_index==2){
        power_state.fields.p2 = 0x3;
    } else if(port_index==3){
        power_state.fields.p3 = 0x3;
    } else if(port_index==4){
        power_state.fields.p4 = 0x3;
    } else if(port_index==5){
        power_state.fields.p5 = 0x3;
    } else if(port_index==6){
        power_state.fields.p6 = 0x3;
    } else if(port_index==7){
        power_state.fields.p7 = 0x3;
    }
    hsip_wr_reg_(phy_info_ptr, OCW_CHIP_POWER_DOWN_CMD_REG, power_state.words);
    /* Wait for the powerdown to complete */
    while(1){
        ocw_chip_power_down_status_reg_t fw_status;
        phy_info_ptr->base_addr = OCTAL_TOP_REGS;

        ERR_HSIP(fw_status.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, OCW_CHIP_POWER_DOWN_STATUS_REG));
        if( ((port_index==0 && fw_status.fields.p0 == 0x3))||
            ((port_index==1 && fw_status.fields.p1 == 0x3))||
            ((port_index==2 && fw_status.fields.p2 == 0x3))||
            ((port_index==3 && fw_status.fields.p3 == 0x3))||
            ((port_index==4 && fw_status.fields.p4 == 0x3))||
            ((port_index==5 && fw_status.fields.p5 == 0x3))||
            ((port_index==6 && fw_status.fields.p6 == 0x3))||
            ((port_index==7 && fw_status.fields.p7 == 0x3))
            ){
                break;
        } else {
            plp_millenio_delay_ms(10);
        }
    }
    return RR_SUCCESS;
}

return_result_t plp_millenio_powerup_port(capi_phy_info_t* phy_info_ptr, int port_index)
{
    ocw_chip_power_down_reg_t power_state;

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;

    ERR_HSIP(power_state.words = (uint16_t)hsip_rd_reg_((phy_info_ptr), OCW_CHIP_POWER_DOWN_CMD_REG));
    if(port_index==0){
        power_state.fields.p0 = 0x0;
    } else if(port_index==1){
        power_state.fields.p1 = 0x0;
    } else if(port_index==2){
        power_state.fields.p2 = 0x0;
    } else if(port_index==3){
        power_state.fields.p3 = 0x0;
    } else if(port_index==4){
        power_state.fields.p4 = 0x0;
    } else if(port_index==5){
        power_state.fields.p5 = 0x0;
    } else if(port_index==6){
        power_state.fields.p6 = 0x0;
    } else if(port_index==7){
        power_state.fields.p7 = 0x0;
    }
    
    hsip_wr_reg_((phy_info_ptr), OCW_CHIP_POWER_DOWN_CMD_REG, (power_state.words));

    while(1){
        ocw_chip_power_down_status_reg_t fw_status;
        phy_info_ptr->base_addr = OCTAL_TOP_REGS;
        
        ERR_HSIP(fw_status.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, OCW_CHIP_POWER_DOWN_STATUS_REG));
        if( ((port_index==0 && fw_status.fields.p0 == 0))||
            ((port_index==1 && fw_status.fields.p1 == 0))||
            ((port_index==2 && fw_status.fields.p2 == 0))||
            ((port_index==3 && fw_status.fields.p3 == 0))||
            ((port_index==4 && fw_status.fields.p4 == 0))||
            ((port_index==5 && fw_status.fields.p5 == 0))||
            ((port_index==6 && fw_status.fields.p6 == 0))||
            ((port_index==7 && fw_status.fields.p7 == 0))
            ){
                break;
        } else {
            plp_millenio_delay_ms(10);
        }
    }
    return RR_SUCCESS;
}

return_result_t plp_millenio_all_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
{
    return_result_t ret = RR_SUCCESS;
    capi_phy_info_t capi_phy_status;
    octal_port_mode_status1_reg_t port_mode_st1[MAX_PORT] = {{0}};
    octal_port_mode_status2_reg_t port_mode_st2[MAX_PORT] = {{0}};
    /*uint8_t port_st_phy =0;*/
    uint32_t pkg_id;
    octal_port_mode_status1_reg_t port_cfg1_ptr;
    octal_port_mode_status2_reg_t port_cfg2_ptr; 
    octal_port_mode_status3_reg_t port_cfg3_ptr;
    octal_port_mode_status4_reg_t port_cfg4_ptr;
    uint8_t port_idx=0;

    if(capi_phy_power_ptr->rx != capi_phy_power_ptr->tx)
        return RR_ERROR_WRONG_INPUT_VALUE;
    memset((void *)&capi_phy_status, 0, sizeof(capi_phy_info_t));

    capi_phy_status = *phy_info_ptr;

    capi_phy_status.core_ip = CORE_IP_ALL;
    capi_phy_status.base_addr = OCTAL_TOP_REGS;
    pkg_id = plp_millenio_util_get_package_id(&capi_phy_status);
    port_cfg1_ptr.words = 0;
    port_cfg2_ptr.words = 0;
    port_cfg3_ptr.words = 0;
    port_cfg4_ptr.words = 0;
    for (port_idx = 0; port_idx < MAX_PORT; port_idx++) {
        if (phy_info_ptr->lane_mask & (0x01 << port_idx)) {
            plp_millenio_get_port_status(phy_info_ptr, pkg_id, port_idx, &port_cfg1_ptr, &port_cfg2_ptr, &port_cfg3_ptr, &port_cfg4_ptr);
            port_mode_st1[0].words = port_cfg1_ptr.words;
            port_mode_st2[0].words = port_cfg2_ptr.words;
            break;
        }
    }
    switch (capi_phy_power_ptr->rx) {
    case CAPI_SWITCH_OFF:
        if(port_mode_st2[0].fields.power_down_status == 0x1){
            return ret;
        } else if(port_mode_st1[0].fields.port_vld) {
            return plp_millenio_powerdown_port (phy_info_ptr, port_mode_st2[0].fields.port_index);
        } else {
            return ret;
        }
                
        break;

    case CAPI_SWITCH_ON:
        if(port_mode_st2[0].fields.power_down_status == 0){
            return ret;
        } else if(port_mode_st1[0].fields.port_vld) {
            return plp_millenio_powerup_port (phy_info_ptr, port_mode_st2[0].fields.port_index);
        } else {
            return ret;
        }
        break;

    case CAPI_SWITCH_TOGGLE:
        /* Its powered up so power down port */
        if(port_mode_st2[0].fields.power_down_status == 0 && port_mode_st1[0].fields.port_vld){
            return plp_millenio_powerdown_port (phy_info_ptr, port_mode_st2[0].fields.port_index);
        } else if(port_mode_st2[0].fields.power_down_status == 0x1 && port_mode_st1[0].fields.port_vld) {
            return plp_millenio_powerup_port (phy_info_ptr, port_mode_st2[0].fields.port_index);
        } else {
            return ret;
        }
        break;

    case CAPI_SWITCH_NONE:
        ret = RR_SUCCESS;
        break;

    default:
        break;
   }
   return (ret);
}

return_result_t plp_millenio_all_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
{
    return_result_t ret = RR_SUCCESS;
    capi_phy_info_t capi_phy_status;
    octal_port_mode_status1_reg_t port_mode_st1[MAX_PORT] = {{0}};
    octal_port_mode_status2_reg_t port_mode_st2[MAX_PORT] = {{0}};
    /*uint8_t port_st_phy =0;*/
    uint32_t pkg_id;
    octal_port_mode_status1_reg_t port_cfg1_ptr;
    octal_port_mode_status2_reg_t port_cfg2_ptr; 
    octal_port_mode_status3_reg_t port_cfg3_ptr;
    octal_port_mode_status4_reg_t port_cfg4_ptr;
    uint8_t port_idx=0;

    memset((void *)&capi_phy_status, 0, sizeof(capi_phy_info_t));

    capi_phy_status = *phy_info_ptr;

    capi_phy_status.core_ip = CORE_IP_ALL;
    capi_phy_status.base_addr = OCTAL_TOP_REGS;
    pkg_id = plp_millenio_util_get_package_id(&capi_phy_status);
    port_cfg1_ptr.words = 0;
    port_cfg2_ptr.words = 0;
    port_cfg3_ptr.words = 0;
    port_cfg4_ptr.words = 0;
    for (port_idx = 0; port_idx < MAX_PORT; port_idx++) {
        if (phy_info_ptr->lane_mask & (0x01 << port_idx)) {
            plp_millenio_get_port_status(phy_info_ptr, pkg_id, port_idx, &port_cfg1_ptr, &port_cfg2_ptr, &port_cfg3_ptr, &port_cfg4_ptr);
            port_mode_st1[0].words = port_cfg1_ptr.words;
            port_mode_st2[0].words = port_cfg2_ptr.words;
            break;
        }
    }

    if(port_mode_st2[0].fields.power_down_status == 0 && port_mode_st1[0].fields.port_vld){
        capi_phy_power_ptr->rx = CAPI_SWITCH_ON;
        capi_phy_power_ptr->tx = CAPI_SWITCH_ON;
    } else if(port_mode_st2[0].fields.power_down_status == 0x1 && port_mode_st1[0].fields.port_vld) {
        capi_phy_power_ptr->rx = CAPI_SWITCH_OFF;
        capi_phy_power_ptr->tx = CAPI_SWITCH_OFF;
    } else {
        capi_phy_power_ptr->rx = CAPI_SWITCH_NONE;
        capi_phy_power_ptr->tx = CAPI_SWITCH_NONE;
    }

   return (ret);
}

/**
* @brief      plp_millenio_ocw_fw_ignore_fault_hndl (capi_phy_info_t* phy_info_ptr, uint8_t lane_mask, capi_direction_t direction, capi_enable_t ignore_fhdlr)
* @details    This API is used to set ignore fault handling in OCW fw
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  lane_mask: line-side lane-mask for selected PORT
* @param[in]  direction: data-path direction
* @param[in]  ignore_fhdlr: enable(1) or disable(0) for ignoring fault handling
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_ocw_fw_ignore_fault_hndl (capi_phy_info_t* phy_info_ptr, uint8_t lane_mask, capi_direction_t direction, capi_enable_t ignore_fhdlr, boolean is_pgen_fhdlr)
{
    uint16_t wdata, wmask;

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    wmask = (direction==DIR_EGRESS) ? (uint16_t)lane_mask : ((uint16_t)lane_mask)<<8;
    wdata = (ignore_fhdlr==CAPI_ENABLE) ? wmask : 0;
    if(is_pgen_fhdlr){
      hsip_wr_fields(phy_info_ptr,  GP1_GP_REGS1_54_REG, wmask, wdata );
    } else {
       hsip_wr_fields(phy_info_ptr,  GP1_GP_REGS1_1_REG, wmask, wdata );
    }

    return RR_SUCCESS;
}

boolean plp_millenio_find_entry_rate_table(const capi_port_entry_t* pentry , const capi_rate_mode_t** rate_mode, capi_config_info_t* config_info_ptr)
{
    boolean bfound = false;
    int i;
    for(i=0; i < plp_millenio_capi_port_total_rate_entries;i++){
            if(plp_millenio_port_rates[i].port_type == pentry->port_type && 
                plp_millenio_port_rates[i].lw_rate.data_rate == config_info_ptr->line_lane.data_rate &&
                plp_millenio_port_rates[i].bh_rate.data_rate == config_info_ptr->host_lane.data_rate){
                *rate_mode = &plp_millenio_port_rates[i];
                bfound = true;
                break;
            }
        }
        return bfound;
}

return_stat_t plp_millenio_capi_get_port_entry_from_capi(capi_config_info_t* config_info_ptr, capi_port_entry_t* capi_get_port_entry)
{
    int port_idx, cb_idx;
    return_stat_t ret_code = PORT_NO_MATCH;
    const capi_rate_mode_t* prate_mode = NULL;
    uint16_t lw_lane_mask = config_info_ptr->line_lane.lane_mask;
    uint16_t bh_lane_mask = config_info_ptr->host_lane.lane_mask;
 
    /*Check the Crossbar LUT to find if need covert the physical_lane_mask to logical_lane_mask*/
    for(cb_idx=0; cb_idx<plp_millenio_capi_cb_total_entries; cb_idx++) {
        if((plp_millenio_cb_table[cb_idx].lw_physical_lanemask  == config_info_ptr->line_lane.lane_mask) &&
            (plp_millenio_cb_table[cb_idx].bh_physical_lanemask  == config_info_ptr->host_lane.lane_mask)){
            lw_lane_mask = plp_millenio_cb_table[cb_idx].lw_logical_lanemask;
            bh_lane_mask = plp_millenio_cb_table[cb_idx].bh_logical_lanemask;
            break;
        }
    }
    /* this function receives the config_info_ptr from EPDM layer or cAPI user
    and then returns the matching port_entry found based on LUT with the incoming config_info_ptr 
    after finding a match, the LUT entry retrieved is modified for FEC config related fields like term_regen and fec_type
    */
    /* PLANNED the CAPI_MODULATION_PAM4,... is different from present enum type CW_MOD_PAM4,CW_MOD_NR. Need to change this */
    /* PLANNED the CAPI_FEC_TYPE_NA,... is different from present enum type CW_FEC_NA,CW_FEC_RS544,... Need to change this */

    for (port_idx=0; port_idx < plp_millenio_capi_port_total_entries; port_idx++)
    {
        if ((plp_millenio_ports[port_idx].capi_func_mode      == config_info_ptr->func_mode) &&
            (plp_millenio_ports[port_idx].capi_mux_mode       == config_info_ptr->hitless_mux_mode) &&
            (plp_millenio_ports[port_idx].line_cfg.lane_mask  == lw_lane_mask) &&
            (plp_millenio_ports[port_idx].line_cfg.modulation == config_info_ptr->line_lane.modulation) &&
            (plp_millenio_ports[port_idx].host_cfg.lane_mask  == bh_lane_mask) &&
            (plp_millenio_ports[port_idx].host_cfg.modulation  == config_info_ptr->host_lane.modulation))
        {
            if((plp_millenio_ports[port_idx].line_cfg.data_rate  == config_info_ptr->line_lane.data_rate) &&
                (plp_millenio_ports[port_idx].host_cfg.data_rate  == config_info_ptr->host_lane.data_rate)) {
                
                memcpy(capi_get_port_entry, &plp_millenio_ports[port_idx], sizeof(capi_port_entry_t));
            } else {
                /* look for the port in the rate table */
                if(!plp_millenio_find_entry_rate_table(&plp_millenio_ports[port_idx], &prate_mode, config_info_ptr))
                    continue;
                else {
                    /* found it */
                    memcpy(capi_get_port_entry, &plp_millenio_ports[port_idx], sizeof(capi_port_entry_t));
                    capi_get_port_entry->rate_mode = prate_mode->rate_mode;
                    capi_get_port_entry->host_cfg.data_rate = prate_mode->bh_rate.data_rate;
                    capi_get_port_entry->host_cfg.modulation = prate_mode->bh_rate.modulation;
                    capi_get_port_entry->host_cfg.osr = prate_mode->bh_rate.osr;
                    capi_get_port_entry->host_cfg.pll_ratio = prate_mode->bh_rate.pll_ratio;
                    capi_get_port_entry->line_cfg.data_rate = prate_mode->lw_rate.data_rate;
                    capi_get_port_entry->line_cfg.modulation = prate_mode->lw_rate.modulation;
                    capi_get_port_entry->line_cfg.osr = prate_mode->lw_rate.osr;
                    capi_get_port_entry->line_cfg.pll_ratio = prate_mode->lw_rate.pll_ratio;
                }
            }
        
            if(ret_code == PORT_NO_MATCH)
                ret_code = PORT_MATCH_FOUND;
            else {
                CAPI_LOG_INFO("Multiple match found in port entry search!!!\n");
                ret_code = PORT_MATCH_MULTI;
            }
        }
    }
    
    if(ret_code==PORT_MATCH_FOUND){
        /*conver the retrieved port lane_mask into physical*/
        capi_get_port_entry->line_cfg.lane_mask = config_info_ptr->line_lane.lane_mask;
        capi_get_port_entry->host_cfg.lane_mask = config_info_ptr->host_lane.lane_mask;
        if(cb_idx!=plp_millenio_capi_cb_total_entries){
            capi_get_port_entry->line_cb_en = plp_millenio_cb_table[cb_idx].lw_cb_en;
            capi_get_port_entry->host_cb_en = plp_millenio_cb_table[cb_idx].bh_cb_en;
        }
    }
    return ret_code;
}



capi_rm_ovrd_type_t plp_millenio_capi_check_data_rate_override(capi_config_info_t* config_info_ptr, uint8_t *rate_override_lut_id)
{
    uint8_t lut_idx;
    capi_rm_ovrd_type_t is_rate_override = CAPI_RM_OVRD_NO;

    *rate_override_lut_id = 0xFF;
    /*Check the config data rate is listed in the data rate override LUT*/
    for(lut_idx=0; lut_idx<plp_millenio_capi_dr_override_total_entries; lut_idx++) {
        if((plp_millenio_drate_override_table[lut_idx].bh_override_rate  == config_info_ptr->host_lane.data_rate) &&
            (plp_millenio_drate_override_table[lut_idx].bh_modulation == config_info_ptr->host_lane.modulation) &&
            (plp_millenio_drate_override_table[lut_idx].lw_override_rate  == config_info_ptr->line_lane.data_rate) &&
            (plp_millenio_drate_override_table[lut_idx].lw_modulation == config_info_ptr->line_lane.modulation)){
                /*once find matched item, set override flag and save the converted rate into config structure, and later all processing is based on this converted rate*/
                is_rate_override = plp_millenio_drate_override_table[lut_idx].is_override;
                config_info_ptr->line_lane.data_rate = plp_millenio_drate_override_table[lut_idx].lw_converted_rate;
                config_info_ptr->host_lane.data_rate = plp_millenio_drate_override_table[lut_idx].bh_converted_rate;
                *rate_override_lut_id = lut_idx;
            break;
        }
    }
    return is_rate_override;
}

typedef union octal_port_mode_status32_1_reg_u {
    uint32_t dwords;
    struct {
#ifdef CAPI_IS_BIG_ENDIAN
    octal_port_mode_status2_reg_t pmode_st2;
    octal_port_mode_status1_reg_t pmode_st1;
#else /* LITTLE ENDIAN */
    octal_port_mode_status1_reg_t pmode_st1;
    octal_port_mode_status2_reg_t pmode_st2;
#endif
    } fields;
} octal_port_mode_status32_1_reg_t;

typedef union octal_port_mode_status32_2_reg_u {
    uint32_t dwords;
    struct {
#ifdef CAPI_IS_BIG_ENDIAN
    octal_port_mode_status4_reg_t pmode_st4;
    octal_port_mode_status3_reg_t pmode_st3;
#else /* LITTLE ENDIAN */
    octal_port_mode_status3_reg_t pmode_st3;
    octal_port_mode_status4_reg_t pmode_st4;
#endif
    } fields;
} octal_port_mode_status32_2_reg_t;

typedef union octal_port_mode_index32_bh_reg_u {
    uint32_t dwords;
    struct {
#ifdef CAPI_IS_BIG_ENDIAN
    uint8_t bh3;
    uint8_t bh2;
    uint8_t bh1;
    uint8_t bh0;

#else /* LITTLE ENDIAN */
    uint8_t bh0;
    uint8_t bh1;
    uint8_t bh2;
    uint8_t bh3;
#endif
    } fields;
} octal_port_mode_index32_bh_reg_t;


#define PORT_MODE_REG_GAP   8
#define RET_PORT_NUM   3
#define PORT_CFG_LANE_RDY_TIMEOUT  200
#define PORT_CB_QUAD0  0
#define PORT_CB_QUAD1  1
#define PORT_CB_BH     0
#define PORT_CB_LW     1
#define PORT_MODE_REG_GAP   8
#define RET_PORT_NUM   3
#define PORT_CFG_LANE_RDY_TIMEOUT  200
#define PORT_CB_QUAD0  0
#define PORT_CB_QUAD1  1
#define PORT_CB_BH     0
#define PORT_CB_LW     1

static void plp_millenio_calculate_pll_ovrd_rates(capi_config_info_t* config_info_ptr, capi_port_entry_t *port_ptr, uint32_t* bh_pll_ratio_frac, uint32_t* lw_pll_ratio_frac, uint16_t* bh_pll_ratio_int, uint16_t* lw_pll_ratio_int, capi_lane_data_rate_t lw_drate_bk, capi_lane_data_rate_t bh_drate_bk)
{
#ifdef CAPI_CONFIG_RATE_OVERRIDE_USE_LUT        
        *bh_pll_ratio_int = pll_ratio_override_map[rate_override_lut_id].div_int_ratio;
        *bh_pll_ratio_frac = pll_ratio_override_map[rate_override_lut_id].div_frac_ratio;
#else
        CAPI_DOUBLE pam4_multi;
        /* CAPI_DOUBLE pll_ratio_frac_double; */
        uint32_t pll_ratio_mod;
        uint16_t pll_ratio_int;
        uint32_t pll_ratio_frac;

        pam4_multi = (port_ptr->host_cfg.modulation == CAPI_MODULATION_PAM4)?0.5:1.0;

        pll_ratio_mod  = (uint32_t)((((plp_millenio_datarate[bh_drate_bk]*plp_millenio_bh_osr_mode[port_ptr->host_cfg.osr]*pam4_multi)/plp_millenio_refclk[config_info_ptr->ref_clk])*(1<<17))+0.5);
        pll_ratio_int  = pll_ratio_mod >> 17 ;
        pll_ratio_frac = (pll_ratio_mod - (pll_ratio_int << 17)) << 1 ;

        *bh_pll_ratio_int  = pll_ratio_int;
        *bh_pll_ratio_frac = pll_ratio_frac;

#endif

        CAPI_LOG_INFO("Rate override: BH rate %f OSR %d PAM %d divider int=0x%x frac=0x%x \n", plp_millenio_datarate[bh_drate_bk], 
            plp_millenio_bh_osr_mode[port_ptr->host_cfg.osr], port_ptr->host_cfg.modulation, bh_pll_ratio_int, bh_pll_ratio_frac);
        
        /* left shift 2 bits since the top 20 bits of BH PLL divider is fraction, lower 2 bits should be 0 */        
        *bh_pll_ratio_frac = ((*bh_pll_ratio_frac) << 2);

#ifdef CAPI_CONFIG_RATE_OVERRIDE_USE_LUT        
        *lw_pll_ratio_int = pll_ratio_override_map[rate_override_lut_id].div_int_ratio;
        *lw_pll_ratio_frac = pll_ratio_override_map[rate_override_lut_id].div_frac_ratio;
#else

        /*config LW PLL ratio*/
        pam4_multi = (port_ptr->line_cfg.modulation == CAPI_MODULATION_PAM4)?0.5:1.0;


        pll_ratio_mod  = (uint32_t)((((plp_millenio_datarate[lw_drate_bk]*plp_millenio_lw_osr_mode[port_ptr->line_cfg.osr]*pam4_multi)/plp_millenio_refclk[config_info_ptr->ref_clk])*(1<<17))+0.5);
        pll_ratio_int  = pll_ratio_mod >> 17 ;
        pll_ratio_frac = (pll_ratio_mod - (pll_ratio_int << 17)) << 1 ;

        *lw_pll_ratio_int  = pll_ratio_int;
        *lw_pll_ratio_frac = pll_ratio_frac;
        
#endif
}

static return_result_t plp_millenio_evaluate_termgenregen(capi_config_info_t* config_info_ptr, capi_port_entry_t *port_ptr, octal_port_mode_config2_reg_t* port_mode_cfg2)
{
    if ( (((config_info_ptr->func_mode == CAPI_MODE_200G) ||
        (config_info_ptr->func_mode == CAPI_MODE_100G) ||
        (config_info_ptr->func_mode == CAPI_MODE_50G))) && 
        config_info_ptr->hitless_mux_mode == 0 &&
        (port_ptr->egr_port_type == EGR_PAM4_RPTR) &&  (port_ptr->igr_port_type == IGR_PAM4_RPTR) ) {

            if ((config_info_ptr->line_lane.fec_type != CAPI_FEC_TYPE_NA)) {

                if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544) ||
                    (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) {
                        port_mode_cfg2->fields.igr_fec_term = 1;
                }
                else { /* send error because FEC_CONFIG is not requested type */
                    CAPI_LOG_ERROR("Wrong input line fec_type: %d \n",config_info_ptr->line_lane.fec_type);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
            } else {    
                port_mode_cfg2->fields.igr_fec_term = 0;
            }
            if ((config_info_ptr->host_lane.fec_type != CAPI_FEC_TYPE_NA)) 
            {
                if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544) ||
                    (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) 
                {
                    port_mode_cfg2->fields.egr_fec_term = 1;
                }
                else  { /* send error because FEC_CONFIG is not requested type */
                    CAPI_LOG_ERROR("Wrong input host fec_type: %d \n",config_info_ptr->host_lane.fec_type);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
            } else {    
                port_mode_cfg2->fields.egr_fec_term = 0;            
            }
    } else {

        /*in other mode: NOT 200G/100G/50G PAM4 repeater mode, 
        when line_fec_type_config_fixed == 0, cAPI could not check the cAPI fec_type is reasonable or not;
        in current stage, we will depends on the firmware & ASSIC to do this check */
        /*if cAPI provide the fec_type isn't matched with LUT fec_type, then fec_type is wrong*/
        /* PLANNED: line_fec_type_config_fixed not present in the cw_port_entry_t structure  for both line and host */
        if (((port_ptr->line_fec_type_config_fixed) && (port_ptr->line_fec != config_info_ptr->line_lane.fec_type)) || 
            ((port_ptr->host_fec_type_config_fixed) && (port_ptr->host_fec != config_info_ptr->host_lane.fec_type)))
        {
            /* send error because FEC_CONFIG is requested when LUT says FEC is not configurable */
            CAPI_LOG_ERROR("Wrong fec_type. line: LUT %d & %d vs %d \n",port_ptr->line_fec_type_config_fixed,
                port_ptr->line_fec, config_info_ptr->line_lane.fec_type);
            CAPI_LOG_ERROR("Wrong fec_type. host: LUT %d & %d vs %d \n",port_ptr->host_fec_type_config_fixed,
                port_ptr->host_fec, config_info_ptr->host_lane.fec_type);
            return RR_ERROR_WRONG_INPUT_VALUE;
        }
    }
    return RR_SUCCESS;
}

static unsigned int plp_millenio_count_set_bits(uint32_t n)
{
    unsigned int count = 0;
    while (n)
    {
        n &= (n-1) ;
        count++;
    }
    return count;
}

static return_result_t plp_millenio_drop_cb_ports(capi_phy_info_t* phy_info_ptr, capi_port_entry_t *port_ptr, capi_port_entry_t *tport_ptr, capi_config_info_t* config_info_ptr, config_mode_st_t* port_mode, uint32_t pkg_id, uint8_t* drop_st)
{
    uint8_t port_idx;
    uint8_t cb_st_chip=0;
    uint8_t cb_st[2][2]={{0,0},{0,0}};
    return_result_t ret = RR_SUCCESS;
    capi_phy_info_t capi_phy;
    memcpy(&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    for(port_idx=0; port_idx<MAX_PORT; port_idx++)
    {
        if(port_mode[port_idx].pmode_st1.fields.port_vld) {
            cb_st[port_idx>>2][PORT_CB_BH] |= port_mode[port_idx].pmode_st4.fields.host_cb_en;
            cb_st[port_idx>>2][PORT_CB_LW] |= port_mode[port_idx].pmode_st4.fields.line_cb_en;
        }
    }
    /* This is for packages other than 81724, if port on any quad has cb enabled then it is enabled for the chip */
    /* the 0 value could be due to no port configured */
    if(cb_st[PORT_CB_QUAD0][PORT_CB_BH] == 1 || cb_st[PORT_CB_QUAD1][PORT_CB_BH] == 1 || cb_st[PORT_CB_QUAD0][PORT_CB_LW]==1 || cb_st[PORT_CB_QUAD1][PORT_CB_LW]==1){
        cb_st_chip =1;
    } else {
        cb_st_chip =0;
    }
    if(port_ptr->host_cfg.lane_mask==0xFFFF || port_ptr->line_cfg.lane_mask==0xFF ||
    (tport_ptr->capi_mux_mode != config_info_ptr->hitless_mux_mode) || (tport_ptr->host_cfg.lane_mask == 0xF0F0) || (tport_ptr->line_cfg.lane_mask == 0xFF) ||
    (pkg_id!=0x81724 && (cb_st_chip != port_ptr->host_cb_en || cb_st_chip != port_ptr->line_cb_en )))/* host or line side changed from/to cb */
        *drop_st = DROP_ALL;
    else if(pkg_id==0x81724 &&
        (port_ptr->line_cfg.lane_mask&0xF) && (cb_st[PORT_CB_QUAD0][PORT_CB_BH]!=port_ptr->host_cb_en || cb_st[PORT_CB_QUAD0][PORT_CB_LW]!=port_ptr->line_cb_en))
        *drop_st = DROP_QUAD0;
    else if(pkg_id==0x81724 &&
        (port_ptr->line_cfg.lane_mask&0xF0) && (cb_st[PORT_CB_QUAD1][PORT_CB_BH]!=port_ptr->host_cb_en || cb_st[PORT_CB_QUAD1][PORT_CB_LW]!=port_ptr->line_cb_en))
        *drop_st = DROP_QUAD1;

    if(*drop_st)
    {
        CAPI_LOG_INFO("Drop plp_millenio_ports %s \n", *drop_st==DROP_ALL? "ALL":(*drop_st==DROP_QUAD0?"QUAD0":"QUAD1"));
        for(port_idx=plp_millenio_drop_info[*drop_st].blk_offset; port_idx<(plp_millenio_drop_info[*drop_st].blk_offset+plp_millenio_drop_info[*drop_st].drop_port_num); port_idx++) {
            capi_phy.base_addr = OCTAL_TOP_REGS+port_idx*PORT_MODE_REG_GAP;
            capi_phy.phy_id = phy_info_ptr->phy_id;
            hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_1_REG_0, 0);
            hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_2_REG_0, 0);
        }
            
        if(*drop_st == DROP_ALL)
                ret = plp_millenio_capi_send_fw_drop_port_cmd(phy_info_ptr, (pkg_id == 0x81724) ? 0xFFFF : 0xFF, 0xFF, CAPI_LANE_CMD_DROP_ALL_EXITING_PORTS);
        else
            ret = plp_millenio_capi_send_fw_drop_port_cmd(phy_info_ptr, plp_millenio_drop_info[*drop_st].bh_lane_mask, plp_millenio_drop_info[*drop_st].lw_lane_mask, CAPI_LANE_CMD_DROP_EXITING_PORTS);
        if(ret!=RR_SUCCESS) {
            CAPI_LOG_ERROR("Wrong command return for DROP_ALL 0x%x \n", ret);
            return ret;
        }
        /*clear the port config registers*/
        plp_millenio_util_memset((void *)&port_mode[plp_millenio_drop_info[*drop_st].blk_offset], 0, sizeof(config_mode_st_t)*plp_millenio_drop_info[*drop_st].drop_port_num);
    }
    return ret;
}

return_result_t plp_millenio_get_port_status(capi_phy_info_t* phy_info_ptr, uint32_t pkg_id, uint8_t port_idx, octal_port_mode_status1_reg_t* pmode_st1, octal_port_mode_status2_reg_t* pmode_st2,octal_port_mode_status3_reg_t* pmode_st3, octal_port_mode_status4_reg_t* pmode_st4)
{
    capi_phy_info_t ram_status_phy;
    uint32_t config_status_reg = 0;
    uint8_t final_port_index;
    octal_port_mode_status32_1_reg_t config_status_1;
    octal_port_mode_status32_2_reg_t config_status_2;
    uint8_t port_st_phy=0;
    config_status_1.dwords = 0;
    config_status_2.dwords = 0;

    if(pkg_id==0x81724)
        port_st_phy = 2;
    else 
        port_st_phy = 1;

    memcpy(&ram_status_phy, phy_info_ptr, sizeof(phy_info_t));
    ram_status_phy.base_addr = 0x00;    
    ram_status_phy.phy_id = phy_info_ptr->phy_id + port_st_phy;
    final_port_index = port_idx;
    config_status_reg = FM_CW_PROFILE_START_ADDRESS + 8 + final_port_index*8;
    ERR_HSIP(config_status_1.dwords = hsip_rd_reg_(&ram_status_phy, config_status_reg));
    config_status_reg += 4;
    ERR_HSIP(config_status_2.dwords = hsip_rd_reg_(&ram_status_phy, config_status_reg));
    pmode_st1->words = config_status_1.fields.pmode_st1.words;
    pmode_st2->words = config_status_1.fields.pmode_st2.words;
    pmode_st3->words = config_status_2.fields.pmode_st3.words;
    pmode_st4->words = config_status_2.fields.pmode_st4.words;
    return RR_SUCCESS;
}

static return_result_t plp_millenio_get_port_list(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, config_mode_st_t* port_mode, uint8_t* vport_id, uint32_t pkg_id )
{
    uint8_t port_idx;
/*  uint16_t lane_mask; */
    capi_phy_info_t capi_phy;

    uint8_t next_valid_port = 0;

    /*1. Get the current 8 port config status */
    /*2. Collect the Line lane mask and Client lane mask */
    CAPI_LOG_INFO("Scan and collect all plp_millenio_ports' status  \n");



    plp_millenio_util_memset((void *)&capi_phy, 0, sizeof(capi_phy_info_t));
    memcpy((void *)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.phy_id = phy_info_ptr->phy_id;
    capi_phy.base_addr = OCTAL_TOP_REGS;

    
    for (port_idx = 0; port_idx < MAX_PORT; port_idx++) {
        if(next_valid_port == port_idx) {
 /*         lane_mask = (0x01 << port_idx);*/
            plp_millenio_get_port_status(phy_info_ptr, pkg_id, port_idx, &port_mode[port_idx].pmode_st1, &port_mode[port_idx].pmode_st2, &port_mode[port_idx].pmode_st3, &port_mode[port_idx].pmode_st4);
            
            if(port_mode[port_idx].pmode_st1.fields.port_vld){
            if(*vport_id==0xff){
                *vport_id = port_idx;
            }
            next_valid_port = port_idx + plp_millenio_count_set_bits(port_mode[port_idx].pmode_st4.fields.line_lane_mask);
            } else {
                /* No Active port */
                next_valid_port++;
            }
        } else {
            port_mode[port_idx].pmode_st1.words = 0;
            port_mode[port_idx].pmode_st2.words = 0;
            port_mode[port_idx].pmode_st3.words = 0;
            port_mode[port_idx].pmode_st4.words = 0;
        }
    }
    CAPI_LOG_INFO("Find the 1st active port in 0x%x  \n", vport_id);
    return RR_SUCCESS;
}

static return_result_t plp_millenio_drop_port_lane_collision(capi_phy_info_t* phy_info_ptr, capi_port_entry_t *port_ptr,  capi_config_info_t* config_info_ptr, config_mode_st_t* port_mode)
{
    uint8_t port_idx;
    uint16_t host_lane_mask_c=0, line_lane_mask_c=0;
    capi_port_entry_t tport;
    capi_port_entry_t *tport_ptr;
    return_result_t ret = RR_SUCCESS;
    capi_phy_info_t capi_phy;
    
    memcpy(&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    /*2. Collect the Line lane mask and Client lane mask */
    for(port_idx=0; port_idx<MAX_PORT; port_idx++)
    {
        /*3. Check if there is the collision, if any collision, send the "Drop Existing PORTS" */
        if(port_mode[port_idx].pmode_st1.fields.port_vld) {
            if(plp_millenio_get_port_entry_from_enum(&port_mode[port_idx], &tport)!=PORT_MATCH_FOUND){
                CAPI_LOG_ERROR("Wrong get port entry  \n");
                return ret;
            }
            tport_ptr = &tport;
            host_lane_mask_c = tport_ptr->host_cfg.lane_mask;
            line_lane_mask_c = tport_ptr->line_cfg.lane_mask;
            if((host_lane_mask_c&port_ptr->host_cfg.lane_mask) || (line_lane_mask_c&port_ptr->line_cfg.lane_mask))
            {
                CAPI_LOG_INFO("Drop The %d port  \n", port_idx);
                capi_phy.base_addr = OCTAL_TOP_REGS+port_idx*PORT_MODE_REG_GAP;
                capi_phy.phy_id = phy_info_ptr->phy_id;
                hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_1_REG_0, 0);
                hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_2_REG_0, 0);
                        
                plp_millenio_util_memset((void *)&port_mode[port_idx], 0, sizeof(config_mode_st_t));
                ret = plp_millenio_capi_send_fw_drop_port_cmd(phy_info_ptr, host_lane_mask_c, line_lane_mask_c, CAPI_LANE_CMD_DROP_EXITING_PORTS);
                if(ret!=RR_SUCCESS) {
                    CAPI_LOG_ERROR("Wrong command return for DROP_PORT 0x%x \n", ret);
                    return ret;
                }
            }
        }
    }
  return ret; 
}

static return_result_t plp_millenio_lw_get_pll_doubler(capi_phy_info_t* phy_info_ptr, uint16_t div_int_ratio, uint32_t div_frac_ratio, uint8_t * is_doubler)
{
    uint16_t refclk_doubler, refclk_doubler_165;
    
    ERR_HSIP(refclk_doubler = hsip_rd_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG15_REG, ENABLE_PLL_DOUBLE));
    ERR_HSIP(refclk_doubler_165 = hsip_rd_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG14_REG, ENABLE_PLL_DOUBLE_165));
    if((refclk_doubler && (div_int_ratio!=165||(div_int_ratio==165 && div_frac_ratio!=0))) ||
        (refclk_doubler_165 && div_int_ratio==165 && div_frac_ratio==0 ))
        *is_doubler = 1;
    else
        *is_doubler = 0;

    return RR_SUCCESS;
}

static return_result_t plp_millenio_drop_port_lw_pll_rate_collision(capi_phy_info_t* phy_info_ptr, capi_port_entry_t *port_ptr,  capi_config_info_t* config_info_ptr, config_mode_st_t* port_mode, uint32_t pkg_id, capi_rm_ovrd_type_t is_drate_ovrd, uint32_t lw_pll_ratio_frac,  uint16_t lw_pll_ratio_int)
{
    uint8_t port_idx;
    uint16_t host_lane_mask_c=0, line_lane_mask_c=0;
    capi_port_entry_t tport;
    capi_port_entry_t *tport_ptr;
    return_result_t ret = RR_SUCCESS;
    capi_phy_info_t capi_phy;
    uint8_t lw_lane;
    lw_pll_cfg_s lw_pll;
    uint32_t pll_ratio;
    uint8_t refclk_doubler;
    
    memcpy(&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    /*4, Check if there is PLL ratio mis-match, if any mis-match between two lanes, send the "Drop Existing PORTS" */
    /*check LW PLL confliction: 2 lane sharing one PLL */
    for(port_idx=0; port_idx<MAX_PORT; port_idx++)
    {
        if(config_info_ptr->line_lane.lane_mask&(1<<port_idx))
        {
            lw_lane = port_idx^0x1;
            /*Need re-build a phy strcuture for LW information*/
            capi_phy.core_ip = CORE_IP_LW;
            if(pkg_id==0x81724) {
                    capi_phy.base_addr = (lw_lane&0x2)?plp_millenio_lw_bbaddr[3]:plp_millenio_lw_bbaddr[1];
            } else
                    capi_phy.base_addr = (lw_lane&0x2)?plp_millenio_lw_bbaddr[2]:plp_millenio_lw_bbaddr[0];
            capi_phy.phy_id = phy_info_ptr->phy_id + plp_millenio_capi_util_get_prtad(phy_info_ptr, CORE_IP_LW, lw_lane);
            plp_millenio_capi_lw_get_chip_pll_info(&capi_phy, (void *)&lw_pll);
            
            /*check plp_millenio_refclk doubler feature is enable, then need shift the PLL ratio */
            if (plp_millenio_lw_get_pll_doubler(&capi_phy, lw_pll.div_int_ratio, lw_pll.div_frac_ratio, &refclk_doubler) != RR_SUCCESS)
                return RR_ERROR;
            if(refclk_doubler){
                pll_ratio = (lw_pll.div_int_ratio<<18)|lw_pll.div_frac_ratio;
                lw_pll.div_int_ratio = (pll_ratio>>17) & 0x3FF;
                lw_pll.div_frac_ratio = (pll_ratio<<1) & 0x3FFFF;
            }
            /*compare the PLL ratio between pair lane and target pll_ratio*/
            if(port_mode[lw_lane].pmode_st1.fields.port_vld &&
                ((is_drate_ovrd!=CAPI_RM_OVRD_YES && ((lw_pll.div_int_ratio !=  plp_millenio_pll_ratio_map[port_ptr->line_cfg.pll_ratio].div_int_ratio) || 
                (lw_pll.div_frac_ratio !=  plp_millenio_pll_ratio_map[port_ptr->line_cfg.pll_ratio].div_frac_ratio) )) ||
                (is_drate_ovrd==CAPI_RM_OVRD_YES && ((lw_pll.div_int_ratio != lw_pll_ratio_int ) || 
                (lw_pll.div_frac_ratio !=  lw_pll_ratio_frac) ))))
            {
                CAPI_LOG_INFO("lane %d & lane %d have different PLL ratio, Drop The %d port  \n", port_idx, lw_lane, lw_lane);
                if(plp_millenio_get_port_entry_from_enum(&port_mode[lw_lane], &tport)!=PORT_MATCH_FOUND){
                    CAPI_LOG_ERROR("Wrong get port entry  \n");
                    return ret;
                }
                tport_ptr = &tport;
                host_lane_mask_c = tport_ptr->host_cfg.lane_mask;
                line_lane_mask_c = tport_ptr->line_cfg.lane_mask; 
                capi_phy.base_addr = OCTAL_TOP_REGS+lw_lane*PORT_MODE_REG_GAP;
                capi_phy.phy_id = phy_info_ptr->phy_id ;
                hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_1_REG_0, 0);
                hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_2_REG_0, 0);
                plp_millenio_util_memset((void *)&port_mode[lw_lane], 0, sizeof(config_mode_st_t));
                ret = plp_millenio_capi_send_fw_drop_port_cmd(phy_info_ptr,  host_lane_mask_c, line_lane_mask_c, CAPI_LANE_CMD_DROP_EXITING_PORTS);
                if(ret!=RR_SUCCESS) {
                    CAPI_LOG_ERROR("Wrong command return for DROP_PORT 0x%x \n", ret);
                    return ret;
                }
            }/*PLL confliction check*/
        }/*find 1st LW line allignment*/
    }
    return ret;
}

static return_result_t plp_millenio_drop_port_bh_pll_rate_collision(capi_phy_info_t* phy_info_ptr, capi_port_entry_t *port_ptr,  capi_config_info_t* config_info_ptr, config_mode_st_t* port_mode, uint32_t pkg_id, capi_rm_ovrd_type_t is_drate_ovrd, uint32_t bh_pll_ratio_frac,  uint16_t bh_pll_ratio_int)
{
    uint8_t port_idx, lane_idx;
    uint16_t host_lane_mask_c=0, line_lane_mask_c=0;
    capi_port_entry_t tport;
    capi_port_entry_t *tport_ptr;
    return_result_t ret = RR_SUCCESS;
    capi_phy_info_t capi_phy;
    uint8_t host_max_lane;
    uint8_t host_lane;
    uint8_t lane_cfg_rdy;
    srds_access_t* client_access_ptr;
    uint32_t host_pll_div;
    err_code_t __err = ERR_CODE_NONE;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;

    memcpy(&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.core_ip = CORE_IP_CLIENT;
    host_max_lane = MAX_LANES(&capi_phy);
    /*sweep all BH lane to find current config lane mask related lane*/
    for(lane_idx=0; lane_idx<host_max_lane;lane_idx++)
    {
        if(config_info_ptr->host_lane.lane_mask&(1<<lane_idx))
        {
            host_lane = lane_idx^0x1;

            /*Check BH lane config status: lane lock or lane idle*/
            capi_phy.base_addr = OCTAL_TOP_REGS+(host_lane<<2);
            capi_phy.phy_id = phy_info_ptr->phy_id;
            ERR_HSIP(lane_cfg_rdy = hsip_rd_field_(&capi_phy, INTF_BHTOCW_COMMANDSTATUS_LANE0, LANE_CFG_STATUS));
            if(lane_cfg_rdy==INTF_LANE_ST_READY || lane_cfg_rdy==INTF_LANE_ST_FAIL) {
                /*check this BH lane is PLL locked or not; if PLL locked, which PLL did it use, then check PLL ratio*/
                    
                /*find the realted PLL lock & division informaiton*/
                capi_client_sa = plp_millenio_capi_util_get_client_access_address(&capi_phy, host_lane);
                client_access_ptr = &capi_client_sa;
                sa__ = client_access_ptr;
                client_access_ptr->pll_id = rd_pll_select();
                if(client_access_ptr->pll_id)
                    client_access_ptr->bbaddr = BLACKHAWK_PLL_1;
                else
                    client_access_ptr->bbaddr = BLACKHAWK_PLL_0;
                /*CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_INTERNAL_pll_lock_status(client_access_ptr, &host_pll_lck, &host_pll_lol));
                if (host_pll_lck)*/
                {
                    CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_INTERNAL_read_pll_div(client_access_ptr, &host_pll_div));    
                    if((is_drate_ovrd!=CAPI_RM_OVRD_YES && (((host_pll_div&0xFFF) !=  plp_millenio_pll_ratio_map[port_ptr->host_cfg.pll_ratio].div_int_ratio) || 
                        (((host_pll_div>>12)&0xFFFFF) !=  plp_millenio_pll_ratio_map[port_ptr->host_cfg.pll_ratio].div_frac_ratio) ))||
                        (is_drate_ovrd==CAPI_RM_OVRD_YES && (((host_pll_div&0xFFF)!= bh_pll_ratio_int ) || 
                        (((host_pll_div>>12)&0xFFFFF) !=  bh_pll_ratio_frac) )))
                    {        
                        /*after find the pair lane, need scan all valid port if include this lane*/
                        for(port_idx=0; port_idx<MAX_PORT; port_idx++)
                        {
                            if(port_mode[port_idx].pmode_st1.fields.port_vld){
                            
                                if(plp_millenio_get_port_entry_from_enum(&port_mode[port_idx], &tport)!=PORT_MATCH_FOUND){
                                    CAPI_LOG_ERROR("Wrong get port entry  \n");
                                    return ret;
                                }
                                tport_ptr = &tport;
                                if(tport_ptr->host_cfg.lane_mask&(1<<host_lane))
                                    break;
                            }
                        }
                        if(port_idx==MAX_PORT) {
                            CAPI_LOG_ERROR("Failed find the related port on BH lane %d \n", host_lane);
                            return RR_ERROR_UNKNOWN;
                        }
                    
                        CAPI_LOG_INFO("lane %d & lane %d have different PLL ratio, Drop The %d port  \n", lane_idx, host_lane, port_idx);
                        host_lane_mask_c = tport_ptr->host_cfg.lane_mask;
                        line_lane_mask_c = tport_ptr->line_cfg.lane_mask; 
                        capi_phy.base_addr = OCTAL_TOP_REGS+port_idx*PORT_MODE_REG_GAP;
                        capi_phy.phy_id = phy_info_ptr->phy_id ;
                        hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_1_REG_0, 0);
                        hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_2_REG_0, 0);
                        plp_millenio_util_memset((void *)&port_mode[port_idx], 0, sizeof(config_mode_st_t));
                        ret = plp_millenio_capi_send_fw_drop_port_cmd(phy_info_ptr,  host_lane_mask_c, line_lane_mask_c, CAPI_LANE_CMD_DROP_EXITING_PORTS);
                        if(ret!=RR_SUCCESS) {
                            CAPI_LOG_ERROR("Wrong command return for DROP_PORT 0x%x \n", ret);
                            return ret;
                        }
                    }/*PLL confliction check*/
                }/*pll lock with valid port*/
            }/*valid BH port*/
        }/*find 1st LW line allignment*/
    }
    return ret;
}

static return_result_t plp_millenio_configure_bh_ovrd_pll(capi_phy_info_t* phy_info_ptr, capi_port_entry_t *port_ptr,  capi_config_info_t* config_info_ptr, config_mode_st_t* port_mode, uint32_t pkg_id, capi_rm_ovrd_type_t is_drate_ovrd, uint32_t bh_pll_ratio_frac,  uint16_t bh_pll_ratio_int, capi_lane_data_rate_t bh_drate_bk, octal_port_mode_config2_reg_t* port_mode_cfg2)
{
        capi_phy_info_t capi_phy;
        /* config BH PLL ratio if rate override is enabled */
        bh_pll_config_t bh_pll_cfg;
        CAPI_DOUBLE pam4_multi; /**, pll_ratio_frac_double;**/

        pam4_multi = (port_ptr->host_cfg.modulation == CAPI_MODULATION_PAM4)?0.5:1.0;

        memcpy(&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
        bh_pll_cfg.div_ratio = (bh_pll_ratio_int & 0xFFF) | (bh_pll_ratio_frac << 12);
        bh_pll_cfg.ref_clk_freq = config_info_ptr->ref_clk;
        bh_pll_cfg.vco_freq = (uint32_t) (plp_millenio_datarate[bh_drate_bk] * 1000 * pam4_multi * plp_millenio_bh_osr_mode[port_ptr->host_cfg.osr]);
        
        capi_phy.phy_id = phy_info_ptr->phy_id;
        capi_phy.core_ip = CORE_IP_CLIENT;

        if(port_ptr->host_cfg.lane_mask & 0x000f) {
            bh_pll_cfg.pll_id = (uint8_t) port_mode_cfg2->fields.pll_id_bh0;
            capi_phy.lane_mask = 0x000f;            
            plp_millenio_client_configure_pll(&capi_phy, &bh_pll_cfg);
        }
        if(port_ptr->host_cfg.lane_mask & 0x00f0) {
            bh_pll_cfg.pll_id = (uint8_t) port_mode_cfg2->fields.pll_id_bh1;
            capi_phy.lane_mask = 0x00f0;
            plp_millenio_client_configure_pll(&capi_phy, &bh_pll_cfg);
        }
        if(port_ptr->host_cfg.lane_mask & 0x0f00) {
            bh_pll_cfg.pll_id = (uint8_t) port_mode_cfg2->fields.pll_id_bh2;
            capi_phy.lane_mask = 0x0f00;            
            plp_millenio_client_configure_pll(&capi_phy, &bh_pll_cfg);
        }
        if(port_ptr->host_cfg.lane_mask & 0xf000) {
            bh_pll_cfg.pll_id = (uint8_t) port_mode_cfg2->fields.pll_id_bh3;
            capi_phy.lane_mask = 0xf000;            
            plp_millenio_client_configure_pll(&capi_phy, &bh_pll_cfg);
        }      
        return RR_SUCCESS;
}

static return_result_t plp_millenio_add_port(capi_phy_info_t* phy_info_ptr, capi_port_entry_t *port_ptr,  capi_config_info_t* config_info_ptr, capi_rm_ovrd_type_t is_drate_ovrd, octal_port_mode_config1_reg_t* port_mode_cfg1, octal_port_mode_config2_reg_t* port_mode_cfg2, uint32_t pkg_id, uint32_t lw_pll_ratio_frac,  uint16_t lw_pll_ratio_int, uint16_t lpm_st)
{
    uint8_t port_idx, lane_idx;
    capi_phy_info_t capi_phy;
    return_result_t ret = RR_SUCCESS;
    uint32_t pll_ratio;
    uint8_t refclk_doubler;
    uint32_t lw_pll_ratio_frac_local;  
    uint16_t lw_pll_ratio_int_local, lane_mask;
    uint16_t lw_pll_mask[8]={0x3, 0x3, 0xC, 0xC, 0x30, 0x30, 0xC0, 0xC0};
    
    memcpy(&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    
    /*Based on LW lane mask to get the port ID*/
    for(port_idx=0; port_idx<MAX_PORT; port_idx++)
    {
        if(port_ptr->line_cfg.lane_mask&(1<<port_idx))
        {
            capi_phy.base_addr = OCTAL_TOP_REGS;
            capi_phy.phy_id = phy_info_ptr->phy_id ;
            hsip_wr_field_(&capi_phy, CHIP_TOP_CHIP_REFCLK_CONFIG_REG, REF_CLK_FREQ_SELECT, config_info_ptr->ref_clk);
            hsip_wr_field_(&capi_phy, CHIP_TOP_CHIP_REFCLK_CONFIG_REG, REF_CLK_VALID, 1);

            /*chip port mode config1 register fields generation*/
            port_mode_cfg1->fields.port_vld = 1;
            port_mode_cfg1->fields.port_mode_enum = port_ptr->port_type;
            /*Do data rate override config*/
            if(is_drate_ovrd==CAPI_RM_OVRD_YES) {
                /*PLANNED : config BH PLL ratio and do PLL calibration*/
                /*config LW PLL ratio*/
                /*Planned: Do PLL override Config*/                
                capi_phy.core_ip = CORE_IP_LW;
                lane_mask = port_ptr->line_cfg.lane_mask;
                for(lane_idx=0; lane_idx<MAX_LANES(&capi_phy) && lane_mask; lane_idx++){
                   if((1<<lane_idx)&lane_mask ){
                        if(pkg_id==0x81724) {
                             capi_phy.base_addr = (lane_idx&0x2)?plp_millenio_lw_bbaddr[3]:plp_millenio_lw_bbaddr[1];
                        } else
                             capi_phy.base_addr = (lane_idx&0x2)?plp_millenio_lw_bbaddr[2]:plp_millenio_lw_bbaddr[0];
                        capi_phy.phy_id = phy_info_ptr->phy_id + plp_millenio_capi_util_get_prtad(phy_info_ptr, CORE_IP_LW, lane_idx);
                
                        /*check plp_millenio_refclk doubler feature is enable, then need shift the PLL ratio*/
                        if (plp_millenio_lw_get_pll_doubler(&capi_phy, lw_pll_ratio_int, lw_pll_ratio_frac, &refclk_doubler) != RR_SUCCESS)
                            return RR_ERROR;
                        if(refclk_doubler){
                            pll_ratio = (lw_pll_ratio_int<<18)|lw_pll_ratio_frac;
                            lw_pll_ratio_int_local = (pll_ratio>>19) & 0x3FF;
                            lw_pll_ratio_frac_local = (pll_ratio>>1) & 0x3FFFF;
                        }else{
                            lw_pll_ratio_int_local  = lw_pll_ratio_int;
                            lw_pll_ratio_frac_local = lw_pll_ratio_frac ;
                        }
                        plp_millenio_capi_lw_set_chip_pll_ratio(&capi_phy, lw_pll_ratio_int_local, lw_pll_ratio_frac_local);
                        lane_mask &= ~lw_pll_mask[lane_idx];
                   }
                }
                port_mode_cfg1->fields.rate_ovrd = 1;
            }
            else
                port_mode_cfg1->fields.rate_ovrd = 0;
            port_mode_cfg1->fields.rate_mode = port_ptr->rate_mode;
            capi_phy.base_addr = OCTAL_TOP_REGS+port_idx*PORT_MODE_REG_GAP;
            capi_phy.phy_id = phy_info_ptr->phy_id ;
            hsip_wr_reg_(&capi_phy,  OCTAL_PORT_MODE_CONFIG_1_REG_0, port_mode_cfg1->words);

            /*chip port mode config2 register fields generation*/
            port_mode_cfg2->fields.host_fec_type = config_info_ptr->host_lane.fec_type;
            port_mode_cfg2->fields.line_fec_type = config_info_ptr->line_lane.fec_type;
            port_mode_cfg2->fields.line_cb_en = port_ptr->line_cb_en;
            port_mode_cfg2->fields.host_cb_en = port_ptr->host_cb_en;
            hsip_wr_reg_(&capi_phy,  OCTAL_PORT_MODE_CONFIG_2_REG_0, port_mode_cfg2->words);

            CAPI_LOG_INFO("Add The %d port type %d, cfg1 0x%x cfg2 0x%x \n", port_idx, port_ptr->port_type, port_mode_cfg1->words, port_mode_cfg2->words );
            if(lpm_st)
                ret = plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 0, CAPI_LANE_CMD_ADD_NEW_PROTS_LPM);
            else
                ret = plp_millenio_capi_send_fw_command(phy_info_ptr,  config_info_ptr->host_lane.lane_mask, config_info_ptr->line_lane.lane_mask, CAPI_LANE_CMD_ADD_NEW_PROTS);
            if(ret!=RR_SUCCESS) {
                CAPI_LOG_ERROR("Wrong command return for ADD_PORT 0x%x \n", ret);
                return ret;
            }

            break;
        }
    }
    return ret;
}

static return_result_t plp_millenio_check_portconfig_status(capi_phy_info_t* phy_info_ptr, capi_port_entry_t *port_ptr,  capi_config_info_t* config_info_ptr)
{
    capi_phy_info_t capi_phy;
    uint8_t timeout, line_max_lane, host_max_lane, lane_cfg_rdy;
/*    uint8_t line_cfg_st[16]={0}, host_cfg_st[16]={0};*/
    uint8_t line_lane_cfg_rdy=1, host_lane_cfg_rdy=1;
    uint16_t line_lane_cfg_done=0, host_lane_cfg_done=0;
    return_result_t ret_rstl = RR_SUCCESS;
    uint8_t lane_idx;
    uint16_t line_lane_cfg_status,bh_lane_cfg1_status=0, bh_lane_cfg2_status=0; 
    
    
    memcpy(&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));

    capi_phy.core_ip = CORE_IP_LW;
    line_max_lane = MAX_LANES(&capi_phy);
    capi_phy.core_ip = CORE_IP_CLIENT;
    host_max_lane = MAX_LANES(&capi_phy);

    /*check if all related lane get the done*/
    for(timeout=0; timeout<PORT_CFG_LANE_RDY_TIMEOUT; timeout++) {
        plp_millenio_delay_ms(1);
        capi_phy.base_addr = OCTAL_TOP_REGS;
        capi_phy.phy_id = phy_info_ptr->phy_id;
        ERR_HSIP(line_lane_cfg_status =  (uint16_t)(hsip_rd_reg_(&capi_phy, OCW_LW_LANE_CONFIG_ST)));
       
        ERR_HSIP(bh_lane_cfg2_status  =  (uint16_t)(hsip_rd_reg_(&capi_phy, OCW_BH2_LANE_CONFIG_ST)));
       
        ERR_HSIP(bh_lane_cfg1_status  =  (uint16_t)(hsip_rd_reg_(&capi_phy, OCW_BH1_LANE_CONFIG_ST)));
       
        
        for(lane_idx=0; lane_idx<line_max_lane;lane_idx++) {
            /*if no valid lane or lane has responsed status, SKIP*/
            if((port_ptr->line_cfg.lane_mask&(1<<lane_idx))==0 || (line_lane_cfg_done&(1<<lane_idx)))
                continue;
            lane_cfg_rdy = (((line_lane_cfg_status)>>(lane_idx<<1))&0x3);
            
            line_lane_cfg_done |= (((lane_cfg_rdy==INTF_LANE_ST_READY || lane_cfg_rdy==INTF_LANE_ST_FAIL)?1:0)<<lane_idx);
            if(lane_cfg_rdy==INTF_LANE_ST_FAIL)
                line_lane_cfg_rdy = 0;
/*            line_cfg_st[lane_idx] = lane_cfg_rdy; */
        }
        for(lane_idx=0; lane_idx<host_max_lane;lane_idx++) {
            /*if no valid lane or lane has responsed status, SKIP*/
            if((port_ptr->host_cfg.lane_mask&(1<<lane_idx))==0 || (host_lane_cfg_done&(1<<lane_idx)))
                continue;
            if(lane_idx<8)
                lane_cfg_rdy = (((bh_lane_cfg1_status)>>((lane_idx%8)<<1))&0x3);
            else
                lane_cfg_rdy = (((bh_lane_cfg2_status)>>((lane_idx%8)<<1))&0x3);
            
            host_lane_cfg_done |= (((lane_cfg_rdy==INTF_LANE_ST_READY || lane_cfg_rdy==INTF_LANE_ST_FAIL)?1:0)<<lane_idx);
            if(lane_cfg_rdy==INTF_LANE_ST_FAIL)
                host_lane_cfg_rdy = 0;
           /* host_cfg_st[lane_idx] = lane_cfg_rdy; */
        }
        
        if(line_lane_cfg_done==port_ptr->line_cfg.lane_mask && host_lane_cfg_done==port_ptr->host_cfg.lane_mask)
            break;
    }

    /*Check and Wait the cores are ready to confirm the new config is IN*/
    if (timeout>=PORT_CFG_LANE_RDY_TIMEOUT || line_lane_cfg_rdy==0 || host_lane_cfg_rdy==0){
        CAPI_LOG_ERROR("Set config didn't get all lanes ready\n");
        ret_rstl =  RR_ERROR;
    }
    CAPI_LOG_DATA("\n");
    CAPI_LOG_INFO("host side lane config status:");
    CAPI_LOG_DATA("\n");
    CAPI_LOG_INFO("DW lane config status:\n");
    CAPI_LOG_INFO(" BH 0~7  0x%x \n", hsip_rd_reg_(&capi_phy, OCW_BH1_LANE_CONFIG_ST));
    CAPI_LOG_INFO(" BH 8~15 0x%x \n", hsip_rd_reg_(&capi_phy, OCW_BH2_LANE_CONFIG_ST));
    CAPI_LOG_INFO(" LW 0~7  0x%x \n", hsip_rd_reg_(&capi_phy, OCW_LW_LANE_CONFIG_ST));
    return ret_rstl;
}

/**
* @brief      plp_millenio_capi_set_config(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr)
* @details    This API is used to set the configuration information
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  config_info_ptr: this pointer carries the necessary information for configuration procedure
* 
* @return     returns the performance result of the called methode/function
*/


return_result_t plp_millenio_capi_set_config(capi_phy_info_t* phy_info_ptr, capi_config_info_t* in_config_info_ptr)
{
    uint32_t pkg_id;
    uint8_t vport_id = 0xFF,  drop_st=0;
    /*uint8_t port_st_phy=0;*/
    uint16_t lpm_st;
    config_mode_st_t port_mode[MAX_PORT];
    octal_port_mode_config1_reg_t port_mode_cfg1;
    octal_port_mode_config2_reg_t port_mode_cfg2;
    capi_port_entry_t *port_ptr;
    capi_port_entry_t *tport_ptr;
    capi_port_entry_t port;
    capi_port_entry_t tport;
    return_stat_t ret_status;
    capi_phy_info_t capi_phy;
    return_result_t ret_rstl = RR_SUCCESS;
    capi_rm_ovrd_type_t is_drate_ovrd;
    capi_lane_data_rate_t lw_drate_bk, bh_drate_bk;
    uint32_t bh_pll_ratio_frac=0, lw_pll_ratio_frac=0;
    uint16_t bh_pll_ratio_int=0, lw_pll_ratio_int=0;
    uint8_t rate_override_lut_id;
    capi_config_info_t tmp_config_info;
    capi_config_info_t* config_info_ptr;
    
    CAPI_LOG_FUNC("plp_millenio_capi_set_config", phy_info_ptr);
    CAPI_LOG_CONFIG_INFO(in_config_info_ptr);

    plp_millenio_util_memset((void *)&capi_phy, 0, sizeof(capi_phy_info_t));
    memcpy((void *)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.base_addr = OCTAL_TOP_REGS;
    capi_phy.phy_id = phy_info_ptr->phy_id;

    pkg_id = plp_millenio_util_get_package_id(&capi_phy);
    /*Retreve the LPM status*/
    ERR_HSIP(lpm_st = (uint16_t)hsip_rd_reg_(&capi_phy, OCW_CHIP_LPM_FW_REG));
    if (plp_millenio_capi_util_check_avs_wait_for_config(phy_info_ptr) != RR_SUCCESS){
        CAPI_LOG_ERROR("AVS wait for config!\n");
        return  RR_ERROR;
    }

    ret_rstl = plp_millenio_util_check_BH_and_Mgmt_UC_status(phy_info_ptr);
    if(RR_SUCCESS != ret_rstl)
        return ret_rstl;

    plp_millenio_util_memset((void *)port_mode, 0, sizeof(config_mode_st_t)*MAX_PORT);

    port_mode_cfg1.words= 0;
    port_mode_cfg2.words= 0;
    port_mode_cfg2.fields.egr_fec_term = 0;
    port_mode_cfg2.fields.igr_fec_term = 0;
    /*Planned: egr_fec_term & igr_fec_term will set to 1, when PAM4 repeater */

    /* Creating copy of config info pointer since it could be overwritten with rate-ovrd */
    plp_millenio_util_memcpy((void*)&tmp_config_info, in_config_info_ptr, sizeof(capi_config_info_t));
    config_info_ptr = &tmp_config_info;

    if(config_info_ptr->ref_clk!=CAPI_REF_CLK_FRQ_156_25_MHZ_ETHERNET)
    {
        CAPI_LOG_ERROR("Wrong input ref clock %d \n", config_info_ptr->ref_clk);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /*check the data rate override*/
    lw_drate_bk = config_info_ptr->line_lane.data_rate;
    bh_drate_bk = config_info_ptr->host_lane.data_rate;
    is_drate_ovrd = plp_millenio_capi_check_data_rate_override(config_info_ptr, &rate_override_lut_id);

    /* check if the port is there in our registry */
    if((ret_status = plp_millenio_capi_get_port_entry_from_capi(config_info_ptr, &port))!=PORT_MATCH_FOUND)
    {
        if(ret_status == PORT_MATCH_MULTI)
            CAPI_LOG_INFO("Wrong input paramter to get multi port entries. %d \n", port.port_type);
        CAPI_LOG_ERROR("Fail: Could NOT find the valid matched port entry\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }
    /* This is the port we found in our registry that needs to be created */
    port_ptr = &port;
    CAPI_LOG_INFO("Find the correct port entry %d\n", port_ptr->port_type);
    
    /*if data rate of matched entry doesn't support data rate override, then return ERROR */
    if(port_ptr->capi_rate_mode_ovrd==CAPI_RM_OVRD_NA && is_drate_ovrd==CAPI_RM_OVRD_YES) 
    {
        CAPI_LOG_ERROR("Wrong ceitain entry doesn't support data rate override %d \n", is_drate_ovrd);
        return RR_ERROR_WRONG_INPUT_VALUE;
    } 

    /*calculate the related PLL ratio of override data rate */
    if(is_drate_ovrd==CAPI_RM_OVRD_YES) {
        /* Calculate pll rate for overrides */
        plp_millenio_calculate_pll_ovrd_rates(config_info_ptr, port_ptr, &bh_pll_ratio_frac, &lw_pll_ratio_frac, &bh_pll_ratio_int, &lw_pll_ratio_int, lw_drate_bk, bh_drate_bk);

        CAPI_LOG_INFO("Rate override: LW rate %f OSR %d PAM %d DIV int=0x%x frac=0x%x \n", plp_millenio_datarate[lw_drate_bk], 
            plp_millenio_lw_osr_mode[port_ptr->line_cfg.osr], port_ptr->line_cfg.modulation, lw_pll_ratio_int, lw_pll_ratio_frac);
    }

    /*Add port type and package ID checkup: if 0x81724 package, then rgb_port should be 1; else other package, then retimer_port should be 1*/
    if((pkg_id==0x81724 && port_ptr->rgb_port==0) || (pkg_id!=0x81724 && port_ptr->retimer_port==0)){
        CAPI_LOG_ERROR("port type %d isn't supported by specified package ID 0x%x\n", port_ptr->port_type, pkg_id);
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }
    /*Sanity check*/
    /* check fec_type*/
    /* In 200G/100G/50G PAM4 repeater mode, only when FEC type is KP4/Berlinetta KP4, term_regen is set 1, else, term_regen is set to 0*/
    if((ret_rstl = plp_millenio_evaluate_termgenregen(config_info_ptr, port_ptr, &port_mode_cfg2)) != RR_SUCCESS){
        CAPI_LOG_ERROR("plp_millenio_evaluate_termgenregen failed  \n");
        return ret_rstl;
    }
    /* Get the current list of active/inactive plp_millenio_ports */
    if((ret_rstl = plp_millenio_get_port_list(phy_info_ptr, config_info_ptr, port_mode, &vport_id, pkg_id)) != RR_SUCCESS ){
        CAPI_LOG_ERROR("plp_millenio_get_port_list failed  \n");
        return ret_rstl;
    }

    
    /* This is the index for the first port */
    /* Only if there is atleast one port then we need to */
    /* start look at what we need to drop relative to the port that needs to be configured */
    if( vport_id!=0xff){
        if(plp_millenio_get_port_entry_from_enum(&port_mode[vport_id], &tport)!=PORT_MATCH_FOUND){
            CAPI_LOG_ERROR("Wrong get port entry  \n");
            return ret_rstl;
        }
        tport_ptr = &tport;
        /* Find drop state due to mux mode and CB and drop plp_millenio_ports if needed */
         if((ret_rstl = plp_millenio_drop_cb_ports(&capi_phy, port_ptr, tport_ptr, config_info_ptr, port_mode, pkg_id, &drop_st)) != RR_SUCCESS){
            CAPI_LOG_ERROR("plp_millenio_drop_cb_ports failed  \n");
             return ret_rstl;
         }
        /* After CB or mux mode drops don't need to look for further drops */
         if(!drop_st){
            /* Drop plp_millenio_ports that has lanes that intersect the port to be configured */
            if((ret_rstl = plp_millenio_drop_port_lane_collision(&capi_phy, port_ptr,  config_info_ptr, port_mode)) != RR_SUCCESS ){
                CAPI_LOG_ERROR("plp_millenio_drop_port_lane_collision failed  \n");
                return ret_rstl;
            }
            /* Drop port due to the lw pll rates are colliding */
            if((ret_rstl = plp_millenio_drop_port_lw_pll_rate_collision(&capi_phy, port_ptr,  config_info_ptr, port_mode, pkg_id, is_drate_ovrd, lw_pll_ratio_frac, lw_pll_ratio_int)) != RR_SUCCESS ){
                CAPI_LOG_ERROR("plp_millenio_drop_port_lw_pll_rate_collision failed  \n");
                return ret_rstl;
            }
            /* Drop port due to the bh pll rates are colliding */
            if((ret_rstl = plp_millenio_drop_port_bh_pll_rate_collision(&capi_phy, port_ptr,  config_info_ptr, port_mode, pkg_id, is_drate_ovrd, bh_pll_ratio_frac, bh_pll_ratio_int)) != RR_SUCCESS ){
                CAPI_LOG_ERROR("plp_millenio_drop_port_bh_pll_rate_collision failed  \n");
                return ret_rstl;
            }
        }
    }
    
    /*pick BH PLL*/
    {
        uint32_t port_cfg_plldiv;
        if (is_drate_ovrd==CAPI_RM_OVRD_YES) {
            port_cfg_plldiv = (bh_pll_ratio_int & 0xFFF) | (bh_pll_ratio_frac << 12);
        } else {
            const uint32_t bh_pll_div[CW_BH_PLL_TYPE_MAX] = {0xAA, /*CW_BH_PLL_MULTIPLIER_170*/
                                                         0xA5, /*CW_BH_PLL_MULTIPLIER_165*/
                                                         0x84, /*CW_BH_PLL_MULTIPLIER_132*/
                                                         0xB4 /*CW_BH_PLL_MULTIPLIER_180*/};    
            port_cfg_plldiv = bh_pll_div[port_ptr->host_cfg.pll_ratio];
        }
        
        if (plp_millenio_capi_pick_bh_pll(phy_info_ptr, port_ptr, port_cfg_plldiv, &port_mode_cfg2) != RR_SUCCESS)
        {
            /* send error because couldn't pick a good BH PLL for the new port */
            CAPI_LOG_ERROR("Fail to pickup a good BH PLL");
            return RR_ERROR_WRONG_INPUT_VALUE;
        }
    }

    /* configure bh pll override  */
    if(is_drate_ovrd == CAPI_RM_OVRD_YES) {
        if((ret_rstl = plp_millenio_configure_bh_ovrd_pll(&capi_phy, port_ptr,  config_info_ptr, port_mode, pkg_id, is_drate_ovrd, bh_pll_ratio_frac,  bh_pll_ratio_int, bh_drate_bk, &port_mode_cfg2)) != RR_SUCCESS ){
            CAPI_LOG_ERROR("plp_millenio_configure_bh_ovrd_pll failed  \n");
            return ret_rstl;
        }
     }
    
    /* Add port */
    /* Note: The LW override is configured in the plp_millenio_add_port itself if neccessary */
    if((ret_rstl = plp_millenio_add_port(phy_info_ptr, port_ptr,  config_info_ptr, is_drate_ovrd, &port_mode_cfg1, &port_mode_cfg2, pkg_id, lw_pll_ratio_frac,  lw_pll_ratio_int, lpm_st)) != RR_SUCCESS ){
        CAPI_LOG_ERROR("plp_millenio_add_port failed  \n");
        return ret_rstl;
    }
    
    /* If not in low power mode then check the port config status */
    if(lpm_st==0){
        /* check the final port config status */
        if((ret_rstl = plp_millenio_check_portconfig_status(&capi_phy, port_ptr, config_info_ptr)) != RR_SUCCESS ){
            CAPI_LOG_ERROR("plp_millenio_check_portconfig_status failed  \n");
            return ret_rstl;
        }
    }
    return (ret_rstl);
}

#ifdef OLD_SET_CONFIG
return_result_t plp_millenio_capi_set_config(capi_phy_info_t* phy_info_ptr, capi_config_info_t* in_config_info_ptr)
{
    uint8_t port_idx, lane_idx;
    uint32_t pkg_id;
    uint8_t vport_id = 0xFF, cb_st[2][2]={{0,0},{0,0}}, drop_st=0, cb_st_chip=0;
    uint8_t lw_lane, host_lane, port_st_phy=0;
    lw_pll_cfg_s lw_pll;
    uint16_t host_lane_mask_c=0, line_lane_mask_c=0, lpm_st;
    config_mode_st_t port_mode[MAX_PORT];
    octal_port_mode_config1_reg_t port_mode_cfg1;
    octal_port_mode_config2_reg_t port_mode_cfg2;
    capi_port_entry_t *port_ptr;
    capi_port_entry_t *tport_ptr;
    capi_port_entry_t port;
    capi_port_entry_t tport;
    return_stat_t ret_status;
    return_result_t ret;
    capi_phy_info_t capi_phy;
    uint8_t timeout, line_max_lane, host_max_lane, lane_cfg_rdy, lane_cw_cfg_rdy;
    uint8_t line_cfg_st[16]={0}, host_cfg_st[16]={0};
    uint8_t line_lane_cfg_rdy=1, host_lane_cfg_rdy=1;
    uint16_t line_lane_cfg_done=0, host_lane_cfg_done=0;
    return_result_t ret_rstl = RR_SUCCESS;
    srds_access_t* client_access_ptr;
    uint32_t host_pll_div;
    err_code_t __err = ERR_CODE_NONE;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;
    capi_rm_ovrd_type_t is_drate_ovrd;
    capi_lane_data_rate_t lw_drate_bk, bh_drate_bk;
    uint32_t bh_pll_ratio_frac, lw_pll_ratio_frac;
    uint16_t bh_pll_ratio_int, lw_pll_ratio_int;
    uint8_t rate_override_lut_id;
    capi_config_info_t tmp_config_info;
    capi_config_info_t* config_info_ptr;
    
    CAPI_LOG_FUNC("plp_millenio_capi_set_config", phy_info_ptr);
    CAPI_LOG_CONFIG_INFO(in_config_info_ptr);

    plp_millenio_util_memset((void *)&capi_phy, 0, sizeof(capi_phy_info_t));
    memcpy((void *)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.base_addr = OCTAL_TOP_REGS;
    capi_phy.phy_id = phy_info_ptr->phy_id;

    pkg_id = plp_millenio_util_get_package_id(&capi_phy);

    if(pkg_id==0x81724) {
        port_st_phy = 2;
    } else {
        port_st_phy = 1;
    }

    /*Retreve the LPM status*/
    ERR_HSIP(lpm_st = (uint16_t)hsip_rd_reg_(&capi_phy, OCW_CHIP_LPM_FW_REG));
    if (plp_millenio_capi_util_check_avs_wait_for_config(phy_info_ptr) != RR_SUCCESS){
        CAPI_LOG_ERROR("AVS wait for config!\n");
        return  RR_ERROR;
    }
    /* check UC_READY to make sure the chip boot up successfully */
    if (plp_millenio_capi_util_wait_for_uc_ready(phy_info_ptr) != RR_SUCCESS){
        CAPI_LOG_ERROR("uc not ready!\n");
        return  RR_ERROR;
    }
    
    plp_millenio_util_memset((void *)port_mode, 0, sizeof(config_mode_st_t)*MAX_PORT);

    port_mode_cfg1.words= 0;
    port_mode_cfg2.words= 0;
    port_mode_cfg2.fields.egr_fec_term = 0;
    port_mode_cfg2.fields.igr_fec_term = 0;
    /*Planned: egr_fec_term & igr_fec_term will set to 1, when PAM4 repeater */

    /* Creating copy of config info pointer since it could be overwritten with rate-ovrd */
    plp_millenio_util_memcpy((void*)&tmp_config_info, in_config_info_ptr, sizeof(capi_config_info_t));
    config_info_ptr = &tmp_config_info;

    if(config_info_ptr->ref_clk!=CAPI_REF_CLK_FRQ_156_25_MHZ_ETHERNET)
    {
        CAPI_LOG_ERROR("Wrong input ref clock %d \n", config_info_ptr->ref_clk);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    /*check the data rate override*/
    lw_drate_bk = config_info_ptr->line_lane.data_rate;
    bh_drate_bk = config_info_ptr->host_lane.data_rate;
    is_drate_ovrd = plp_millenio_capi_check_data_rate_override(config_info_ptr, &rate_override_lut_id);

    if((ret_status = plp_millenio_capi_get_port_entry_from_capi(config_info_ptr, &port))!=PORT_MATCH_FOUND)
    {
        if(ret_status == PORT_MATCH_MULTI)
            CAPI_LOG_INFO("Wrong input paramter to get multi port entries. %d \n", port.port_type);
        CAPI_LOG_ERROR("Fail: Could NOT find the valid matched port entry\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    port_ptr = &port;
    CAPI_LOG_INFO("Find the correct port entry %d\n", port_ptr->port_type);
    
    /*if data rate of matched entry doesn't support data rate override, then return ERROR */
    if(port_ptr->capi_rate_mode_ovrd==CAPI_RM_OVRD_NA && is_drate_ovrd==CAPI_RM_OVRD_YES) 
    {
        CAPI_LOG_ERROR("Wrong ceitain entry doesn't support data rate override %d \n", is_drate_ovrd);
        return RR_ERROR_WRONG_INPUT_VALUE;
    } 

    /*calculate the related PLL ratio of override data rate */
    if(is_drate_ovrd==CAPI_RM_OVRD_YES) {
#ifdef CAPI_CONFIG_RATE_OVERRIDE_USE_LUT        
        bh_pll_ratio_int = pll_ratio_override_map[rate_override_lut_id].div_int_ratio;
        bh_pll_ratio_frac = pll_ratio_override_map[rate_override_lut_id].div_frac_ratio;
#else
        CAPI_DOUBLE pam4_multi; /**, pll_ratio_frac_double;**/
        uint32_t pll_ratio_mod;
        uint16_t pll_ratio_int;
        uint32_t pll_ratio_frac;

        pam4_multi = (port_ptr->host_cfg.modulation == CAPI_MODULATION_PAM4)?0.5:1.0;

        pll_ratio_mod  = (uint32_t)((((plp_millenio_datarate[bh_drate_bk]*plp_millenio_bh_osr_mode[port_ptr->host_cfg.osr]*pam4_multi)/plp_millenio_refclk[config_info_ptr->ref_clk])*(1<<17))+0.5);
        pll_ratio_int  = pll_ratio_mod >> 17 ;
        pll_ratio_frac = (pll_ratio_mod - (pll_ratio_int << 17)) << 1 ;

        bh_pll_ratio_int  = pll_ratio_int;
        bh_pll_ratio_frac = pll_ratio_frac;

#endif

        CAPI_LOG_INFO("Rate override: BH rate %f OSR %d PAM %d divider int=0x%x frac=0x%x \n", plp_millenio_datarate[bh_drate_bk], 
            plp_millenio_bh_osr_mode[port_ptr->host_cfg.osr], port_ptr->host_cfg.modulation, bh_pll_ratio_int, bh_pll_ratio_frac);
        
        /* left shift 2 bits since the top 20 bits of BH PLL divider is fraction, lower 2 bits should be 0 */        
        bh_pll_ratio_frac = (bh_pll_ratio_frac << 2);

#ifdef CAPI_CONFIG_RATE_OVERRIDE_USE_LUT        
        lw_pll_ratio_int = pll_ratio_override_map[rate_override_lut_id].div_int_ratio;
        lw_pll_ratio_frac = pll_ratio_override_map[rate_override_lut_id].div_frac_ratio;
#else

        /*config LW PLL ratio*/
        pam4_multi = (port_ptr->line_cfg.modulation == CAPI_MODULATION_PAM4)?0.5:1.0;


        pll_ratio_mod  = (uint32_t)((((plp_millenio_datarate[lw_drate_bk]*plp_millenio_lw_osr_mode[port_ptr->line_cfg.osr]*pam4_multi)/plp_millenio_refclk[config_info_ptr->ref_clk])*(1<<17))+0.5);
        pll_ratio_int  = pll_ratio_mod >> 17 ;
        pll_ratio_frac = (pll_ratio_mod - (pll_ratio_int << 17)) << 1 ;

        lw_pll_ratio_int  = pll_ratio_int;
        lw_pll_ratio_frac = pll_ratio_frac;
        
#endif

        CAPI_LOG_INFO("Rate override: LW rate %f OSR %d PAM %d DIV int=0x%x frac=0x%x \n", plp_millenio_datarate[lw_drate_bk], 
            plp_millenio_lw_osr_mode[port_ptr->line_cfg.osr], port_ptr->line_cfg.modulation, lw_pll_ratio_int, lw_pll_ratio_frac);
    }

    /*Add port type and package ID checkup: if 0x81724 package, then rgb_port should be 1; else other package, then retimer_port should be 1*/
    if((pkg_id==0x81724 && port_ptr->rgb_port==0) || (pkg_id!=0x81724 && port_ptr->retimer_port==0)){
        CAPI_LOG_ERROR("port type %d isn't supported by specified package ID 0x%x\n", port_ptr->port_type, pkg_id);
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }
    /*Sanity check*/
    /* check fec_type*/
    /* In 200G/100G/50G PAM4 repeater mode, only when FEC type is KP4/Berlinetta KP4, term_regen is set 1, else, term_regen is set to 0*/

    if ( (((config_info_ptr->func_mode == CAPI_MODE_200G) ||
        (config_info_ptr->func_mode == CAPI_MODE_100G) ||
        (config_info_ptr->func_mode == CAPI_MODE_50G))) && 
        config_info_ptr->hitless_mux_mode == 0 &&
        (port_ptr->egr_port_type == EGR_PAM4_RPTR) &&  (port_ptr->igr_port_type == IGR_PAM4_RPTR) ) {

            if ((config_info_ptr->line_lane.fec_type != CAPI_FEC_TYPE_NA)) {

                if ((config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544) ||
                    (config_info_ptr->line_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) {
                        port_mode_cfg2.fields.igr_fec_term = 1;
                }
                else { /* send error because FEC_CONFIG is not requested type */
                    CAPI_LOG_ERROR("Wrong input line fec_type: %d \n",config_info_ptr->line_lane.fec_type);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
            } else {    
                port_mode_cfg2.fields.igr_fec_term = 0;
            }
            if ((config_info_ptr->host_lane.fec_type != CAPI_FEC_TYPE_NA)) 
            {
                if ((config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544) ||
                    (config_info_ptr->host_lane.fec_type == CAPI_FEC_TYPE_RS544_BRLNT)) 
                {
                    port_mode_cfg2.fields.egr_fec_term = 1;
                }
                else  { /* send error because FEC_CONFIG is not requested type */
                    CAPI_LOG_ERROR("Wrong input host fec_type: %d \n",config_info_ptr->host_lane.fec_type);
                    return RR_ERROR_WRONG_INPUT_VALUE;
                }
            } else {    
                port_mode_cfg2.fields.egr_fec_term = 0;            
            }
    } else {

        /*in other mode: NOT 200G/100G/50G PAM4 repeater mode, 
        when line_fec_type_config_fixed == 0, cAPI could not check the cAPI fec_type is reasonable or not;
        in current stage, we will depends on the firmware & ASSIC to do this check */
        /*if cAPI provide the fec_type isn't matched with LUT fec_type, then fec_type is wrong*/
        /* PLANNED: line_fec_type_config_fixed not present in the cw_port_entry_t structure  for both line and host */
        if (((port_ptr->line_fec_type_config_fixed) && (port_ptr->line_fec != config_info_ptr->line_lane.fec_type)) || 
            ((port_ptr->host_fec_type_config_fixed) && (port_ptr->host_fec != config_info_ptr->host_lane.fec_type)))
        {
            /* send error because FEC_CONFIG is requested when LUT says FEC is not configurable */
            CAPI_LOG_ERROR("Wrong fec_type. line: LUT %d & %d vs %d \n",port_ptr->line_fec_type_config_fixed,
                port_ptr->line_fec, config_info_ptr->line_lane.fec_type);
            CAPI_LOG_ERROR("Wrong fec_type. host: LUT %d & %d vs %d \n",port_ptr->host_fec_type_config_fixed,
                port_ptr->host_fec, config_info_ptr->host_lane.fec_type);
            return RR_ERROR_WRONG_INPUT_VALUE;
        }
    }

    /*1. Get the current 8 port config status */
    /*2. Collect the Line lane mask and Client lane mask */
    CAPI_LOG_INFO("Scan and collect all plp_millenio_ports' status  \n");
    for(port_idx=0; port_idx<MAX_PORT; port_idx++)
    {
        phy_info_ptr->core_ip = CORE_IP_DW;
        ret = plp_millenio_capi_send_fw_command(phy_info_ptr, 0x0, 1<<port_idx, CAPI_LANE_CMD_GET_PORT);
        if(ret!=RR_SUCCESS) {
            CAPI_LOG_ERROR("Wrong command return for GET_PORT 0x%x \n", ret);
            return ret;
        }
        capi_phy.base_addr = TOP_PAM_AMBA_CH0;
        capi_phy.phy_id = phy_info_ptr->phy_id + port_st_phy;
        ERR_HSIP(port_mode[port_idx].pmode_st1.words = (uint16_t)hsip_rd_reg_(&capi_phy, OCTAL_PORT_MODE_STATUS_1_REG));
        ERR_HSIP(port_mode[port_idx].pmode_st2.words = (uint16_t)hsip_rd_reg_(&capi_phy, OCTAL_PORT_MODE_STATUS_2_REG));
        capi_phy.base_addr = TOP_PAM_AMBA_CH1;
        ERR_HSIP(port_mode[port_idx].pmode_st3.words = (uint16_t)hsip_rd_reg_(&capi_phy, OCTAL_PORT_MODE_STATUS_3_REG));
        ERR_HSIP(port_mode[port_idx].pmode_st4.words = (uint16_t)hsip_rd_reg_(&capi_phy, OCTAL_PORT_MODE_STATUS_4_REG));
        /*3. Check if there is the collision, if any collision, send the "Drop Existing PORTS" */
        if(port_mode[port_idx].pmode_st1.fields.port_vld) {
            if(vport_id==0xff)
                vport_id = port_idx;
            cb_st[port_idx>>2][PORT_CB_BH] |= port_mode[port_idx].pmode_st4.fields.host_cb_en;
            cb_st[port_idx>>2][PORT_CB_LW] |= port_mode[port_idx].pmode_st4.fields.line_cb_en;
        }
        /* Do not check to skip */
    }
    CAPI_LOG_INFO("Find the 1st active port in 0x%x  \n", vport_id);

    /* Check if host or line lane_mask cover all plp_millenio_ports, then just send the DROP_ALL command */
    /* or check if the 1st valid port's mux mode is the same as the request mux mode, if it is different, then drop ALL*/
    if( vport_id!=0xff){
        if(plp_millenio_get_port_entry_from_enum(&port_mode[vport_id], &tport)!=PORT_MATCH_FOUND){
            CAPI_LOG_ERROR("Wrong get port entry  \n");
            return ret;
        }
        tport_ptr = &tport;
        /* This is for packages other than 81724, if port on any quad has cb enabled then it is enabled for the chip */
        /* the 0 value could be due to no port configured */
        if(cb_st[PORT_CB_QUAD0][PORT_CB_BH] == 1 || cb_st[PORT_CB_QUAD1][PORT_CB_BH] == 1 || cb_st[PORT_CB_QUAD0][PORT_CB_LW]==1 || cb_st[PORT_CB_QUAD1][PORT_CB_LW]==1){
            cb_st_chip =1;
        } else {
            cb_st_chip =0;
        }
        if(port_ptr->host_cfg.lane_mask==0xFFFF || port_ptr->line_cfg.lane_mask==0xFF ||
            (tport_ptr->capi_mux_mode != config_info_ptr->hitless_mux_mode) ||
            (pkg_id!=0x81724 && (cb_st_chip != port_ptr->host_cb_en || cb_st_chip != port_ptr->line_cb_en )))/* host or line side changed from/to cb */
            drop_st = DROP_ALL;
         else if(pkg_id==0x81724 &&
            (port_ptr->line_cfg.lane_mask&0xF) && (cb_st[PORT_CB_QUAD0][PORT_CB_BH]!=port_ptr->host_cb_en || cb_st[PORT_CB_QUAD0][PORT_CB_LW]!=port_ptr->line_cb_en))
            drop_st = DROP_QUAD0;
         else if(pkg_id==0x81724 &&
            (port_ptr->line_cfg.lane_mask&0xF0) && (cb_st[PORT_CB_QUAD1][PORT_CB_BH]!=port_ptr->host_cb_en || cb_st[PORT_CB_QUAD1][PORT_CB_LW]!=port_ptr->line_cb_en))
            drop_st = DROP_QUAD1;
        if(drop_st)
        {
            CAPI_LOG_INFO("Drop plp_millenio_ports %s \n", drop_st==DROP_ALL? "ALL":(drop_st==DROP_QUAD0?"QUAD0":"QUAD1"));
            for(port_idx=plp_millenio_drop_info[drop_st].blk_offset; port_idx<(plp_millenio_drop_info[drop_st].blk_offset+plp_millenio_drop_info[drop_st].drop_port_num); port_idx++) {
                capi_phy.base_addr = OCTAL_TOP_REGS+port_idx*PORT_MODE_REG_GAP;
                capi_phy.phy_id = phy_info_ptr->phy_id;
                hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_1_REG_0, 0);
                hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_2_REG_0, 0);
            }
            
            if(drop_st == DROP_ALL)
                 ret = plp_millenio_capi_send_fw_drop_port_cmd(phy_info_ptr, (pkg_id == 0x81724) ? 0xFFFF : 0xFF, 0xFF, CAPI_LANE_CMD_DROP_ALL_EXITING_PORTS);
            else
                ret = plp_millenio_capi_send_fw_drop_port_cmd(phy_info_ptr, plp_millenio_drop_info[drop_st].bh_lane_mask, plp_millenio_drop_info[drop_st].lw_lane_mask, CAPI_LANE_CMD_DROP_EXITING_PORTS);
            if(ret!=RR_SUCCESS) {
                CAPI_LOG_ERROR("Wrong command return for DROP_ALL 0x%x \n", ret);
                return ret;
            }
            /*clear the port config registers*/
            plp_millenio_util_memset((void *)&port_mode[plp_millenio_drop_info[drop_st].blk_offset], 0, sizeof(config_mode_st_t)*plp_millenio_drop_info[drop_st].drop_port_num);
        } else {
            /*2. Collect the Line lane mask and Client lane mask */
            for(port_idx=0; port_idx<MAX_PORT; port_idx++)
            {
                /*3. Check if there is the collision, if any collision, send the "Drop Existing PORTS" */
                if(port_mode[port_idx].pmode_st1.fields.port_vld) {
                    if(plp_millenio_get_port_entry_from_enum(&port_mode[port_idx], &tport)!=PORT_MATCH_FOUND){
                        CAPI_LOG_ERROR("Wrong get port entry  \n");
                        return ret;
                    }
                     tport_ptr = &tport;
                    host_lane_mask_c = tport_ptr->host_cfg.lane_mask;
                    line_lane_mask_c = tport_ptr->line_cfg.lane_mask;
                    if((host_lane_mask_c&port_ptr->host_cfg.lane_mask) || (line_lane_mask_c&port_ptr->line_cfg.lane_mask))
                    {
                        CAPI_LOG_INFO("Drop The %d port  \n", port_idx);
                        capi_phy.base_addr = OCTAL_TOP_REGS+port_idx*PORT_MODE_REG_GAP;
                        capi_phy.phy_id = phy_info_ptr->phy_id;
                        hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_1_REG_0, 0);
                        hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_2_REG_0, 0);
                        
                        plp_millenio_util_memset((void *)&port_mode[port_idx], 0, sizeof(config_mode_st_t));
                        ret = plp_millenio_capi_send_fw_drop_port_cmd(phy_info_ptr, host_lane_mask_c, line_lane_mask_c, CAPI_LANE_CMD_DROP_EXITING_PORTS);
                        if(ret!=RR_SUCCESS) {
                            CAPI_LOG_ERROR("Wrong command return for DROP_PORT 0x%x \n", ret);
                            return ret;
                        }
                    }
                }

            }
            /*4, Check if there is PLL ratio mis-match, if any mis-match between two lanes, send the "Drop Existing PORTS" */
            /*check LW PLL confliction: 2 lane sharing one PLL */
            for(port_idx=0; port_idx<MAX_PORT; port_idx++)
            {
                if(config_info_ptr->line_lane.lane_mask&(1<<port_idx))
                {
                    lw_lane = port_idx^0x1;
                    /*Need re-build a phy strcuture for LW information*/
                    capi_phy.core_ip = CORE_IP_LW;
                    if(pkg_id==0x81724) {
                         capi_phy.base_addr = (lw_lane&0x2)?plp_millenio_lw_bbaddr[3]:plp_millenio_lw_bbaddr[1];
                    } else
                         capi_phy.base_addr = (lw_lane&0x2)?plp_millenio_lw_bbaddr[2]:plp_millenio_lw_bbaddr[0];
                    capi_phy.phy_id = phy_info_ptr->phy_id + plp_millenio_capi_util_get_prtad(phy_info_ptr, CORE_IP_LW, lw_lane);
                    plp_millenio_capi_lw_get_chip_pll_info(&capi_phy, (void *)&lw_pll);
                    /*compare the PLL ratio between pair lane and target pll_ratio*/
                    if(port_mode[lw_lane].pmode_st1.fields.port_vld &&
                        ((is_drate_ovrd!=CAPI_RM_OVRD_YES && ((lw_pll.div_int_ratio !=  plp_millenio_pll_ratio_map[port_ptr->line_cfg.pll_ratio].div_int_ratio) || 
                        (lw_pll.div_frac_ratio !=  plp_millenio_pll_ratio_map[port_ptr->line_cfg.pll_ratio].div_frac_ratio) )) ||
                        (is_drate_ovrd==CAPI_RM_OVRD_YES && ((lw_pll.div_int_ratio != lw_pll_ratio_int ) || 
                        (lw_pll.div_frac_ratio !=  lw_pll_ratio_frac) ))))
                    {
                        CAPI_LOG_INFO("lane %d & lane %d have different PLL ratio, Drop The %d port  \n", port_idx, lw_lane, lw_lane);
                        if(plp_millenio_get_port_entry_from_enum(&port_mode[lw_lane], &tport)!=PORT_MATCH_FOUND){
                            CAPI_LOG_ERROR("Wrong get port entry  \n");
                            return ret;
                        }
                         tport_ptr = &tport;
                        host_lane_mask_c = tport_ptr->host_cfg.lane_mask;
                        line_lane_mask_c = tport_ptr->line_cfg.lane_mask; 
                        capi_phy.base_addr = OCTAL_TOP_REGS+lw_lane*PORT_MODE_REG_GAP;
                        capi_phy.phy_id = phy_info_ptr->phy_id ;
                        hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_1_REG_0, 0);
                        hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_2_REG_0, 0);
                        plp_millenio_util_memset((void *)&port_mode[lw_lane], 0, sizeof(config_mode_st_t));
                        ret = plp_millenio_capi_send_fw_drop_port_cmd(phy_info_ptr,  host_lane_mask_c, line_lane_mask_c, CAPI_LANE_CMD_DROP_EXITING_PORTS);
                        if(ret!=RR_SUCCESS) {
                            CAPI_LOG_ERROR("Wrong command return for DROP_PORT 0x%x \n", ret);
                            return ret;
                        }
                    }/*PLL confliction check*/
                }/*find 1st LW line allignment*/
            }
            
            capi_phy.core_ip = CORE_IP_CLIENT;
            host_max_lane = MAX_LANES(&capi_phy);
            /*sweep all BH lane to find current config lane mask related lane*/
            for(lane_idx=0; lane_idx<host_max_lane;lane_idx++)
            {
                if(config_info_ptr->host_lane.lane_mask&(1<<lane_idx))
                {
                    host_lane = lane_idx^0x1;

                    /*Check BH lane config status: lane lock or lane idle*/
                    capi_phy.base_addr = OCTAL_TOP_REGS+(host_lane<<2);
                    capi_phy.phy_id = phy_info_ptr->phy_id;
                    ERR_HSIP(lane_cfg_rdy = hsip_rd_field_(&capi_phy, INTF_BHTOCW_COMMANDSTATUS_LANE0, LANE_CFG_STATUS));
                    if(lane_cfg_rdy==INTF_LANE_ST_READY || lane_cfg_rdy==INTF_LANE_ST_FAIL) {
                        /*check this BH lane is PLL locked or not; if PLL locked, which PLL did it use, then check PLL ratio*/
                    
                        /*find the realted PLL lock & division informaiton*/
                        capi_client_sa = plp_millenio_capi_util_get_client_access_address(&capi_phy, host_lane);
                        client_access_ptr = &capi_client_sa;
                        sa__ = client_access_ptr;
                        client_access_ptr->pll_id = rd_pll_select();
                        if(client_access_ptr->pll_id)
                            client_access_ptr->bbaddr = BLACKHAWK_PLL_1;
                        else
                            client_access_ptr->bbaddr = BLACKHAWK_PLL_0;
                        /*CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_INTERNAL_pll_lock_status(client_access_ptr, &host_pll_lck, &host_pll_lol));
                        if (host_pll_lck)*/
                        {
                            CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_INTERNAL_read_pll_div(client_access_ptr, &host_pll_div));    
                            if((is_drate_ovrd!=CAPI_RM_OVRD_YES && (((host_pll_div&0xFFF) !=  plp_millenio_pll_ratio_map[port_ptr->host_cfg.pll_ratio].div_int_ratio) || 
                                (((host_pll_div>>12)&0xFFFFF) !=  plp_millenio_pll_ratio_map[port_ptr->host_cfg.pll_ratio].div_frac_ratio) ))||
                                (is_drate_ovrd==CAPI_RM_OVRD_YES && (((host_pll_div&0xFFF)!= bh_pll_ratio_int ) || 
                                (((host_pll_div>>12)&0xFFFFF) !=  bh_pll_ratio_frac) )))
                            {        
                                /*after find the pair lane, need scan all valid port if include this lane*/
                                for(port_idx=0; port_idx<MAX_PORT; port_idx++)
                                {
                                    if(port_mode[port_idx].pmode_st1.fields.port_vld){
                            
                                        if(plp_millenio_get_port_entry_from_enum(&port_mode[port_idx], &tport)!=PORT_MATCH_FOUND){
                                            CAPI_LOG_ERROR("Wrong get port entry  \n");
                                            return ret;
                                        }
                                         tport_ptr = &tport;
                                         if(tport_ptr->host_cfg.lane_mask&(1<<host_lane))
                                             break;
                                    }
                                }
                                if(port_idx==MAX_PORT) {
                                    CAPI_LOG_ERROR("Failed find the related port on BH lane %d \n", host_lane);
                                    return RR_ERROR_UNKNOWN;
                                }
                    
                                CAPI_LOG_INFO("lane %d & lane %d have different PLL ratio, Drop The %d port  \n", lane_idx, host_lane, port_idx);
                                host_lane_mask_c = tport_ptr->host_cfg.lane_mask;
                                line_lane_mask_c = tport_ptr->line_cfg.lane_mask; 
                                capi_phy.base_addr = OCTAL_TOP_REGS+port_idx*PORT_MODE_REG_GAP;
                                capi_phy.phy_id = phy_info_ptr->phy_id ;
                                hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_1_REG_0, 0);
                                hsip_wr_reg_(&capi_phy, OCTAL_PORT_MODE_CONFIG_2_REG_0, 0);
                                plp_millenio_util_memset((void *)&port_mode[port_idx], 0, sizeof(config_mode_st_t));
                                ret = plp_millenio_capi_send_fw_drop_port_cmd(phy_info_ptr,  host_lane_mask_c, line_lane_mask_c, CAPI_LANE_CMD_DROP_EXITING_PORTS);
                                if(ret!=RR_SUCCESS) {
                                    CAPI_LOG_ERROR("Wrong command return for DROP_PORT 0x%x \n", ret);
                                    return ret;
                                }
                            }/*PLL confliction check*/
                        }/*pll lock with valid port*/
                    }/*valid BH port*/
                }/*find 1st LW line allignment*/
            }
            /*Planned: check BH PLL confliction. Currently, we just assump BH is same as LW, 2 lane shared one PLL*/
        }
    }
    
    /*pick BH PLL*/
    {
        uint32_t port_cfg_plldiv;
        if (is_drate_ovrd==CAPI_RM_OVRD_YES) {
            port_cfg_plldiv = (bh_pll_ratio_int & 0xFFF) | (bh_pll_ratio_frac << 12);
        } else {
            const uint32_t bh_pll_div[CW_BH_PLL_TYPE_MAX] = {0xAA, /*CW_BH_PLL_MULTIPLIER_170*/
                                                         0xA5, /*CW_BH_PLL_MULTIPLIER_165*/
                                                         0x84, /*CW_BH_PLL_MULTIPLIER_132*/
                                                         0xB4 /*CW_BH_PLL_MULTIPLIER_180*/};    
            port_cfg_plldiv = bh_pll_div[port_ptr->host_cfg.pll_ratio];
        }
        
        if (plp_millenio_capi_pick_bh_pll(phy_info_ptr, port_ptr, port_cfg_plldiv, &port_mode_cfg2) != RR_SUCCESS)
        {
            /* send error because couldn't pick a good BH PLL for the new port */
            CAPI_LOG_ERROR("Fail to pickup a good BH PLL");
            return RR_ERROR_WRONG_INPUT_VALUE;
        }
    }


    if(is_drate_ovrd == CAPI_RM_OVRD_YES) {
        /* config BH PLL ratio if rate override is enabled */
        bh_pll_config_t bh_pll_cfg;

        bh_pll_cfg.div_ratio = (bh_pll_ratio_int & 0xFFF) | (bh_pll_ratio_frac << 12);
        bh_pll_cfg.ref_clk_freq = config_info_ptr->ref_clk;
        bh_pll_cfg.vco_freq = (uint32_t) (plp_millenio_datarate[bh_drate_bk] * 1000 * plp_millenio_bh_osr_mode[port_ptr->host_cfg.osr]);
        
        capi_phy.phy_id = phy_info_ptr->phy_id;
        capi_phy.core_ip = CORE_IP_CLIENT;

        if(port_ptr->host_cfg.lane_mask & 0x000f) {
            bh_pll_cfg.pll_id = (uint8_t) port_mode_cfg2.fields.pll_id_bh0;
            capi_phy.lane_mask = 0x000f;            
            plp_millenio_client_configure_pll(&capi_phy, &bh_pll_cfg);
        }
        if(port_ptr->host_cfg.lane_mask & 0x00f0) {
            bh_pll_cfg.pll_id = (uint8_t) port_mode_cfg2.fields.pll_id_bh1;
            capi_phy.lane_mask = 0x00f0;
            plp_millenio_client_configure_pll(&capi_phy, &bh_pll_cfg);
        }
        if(port_ptr->host_cfg.lane_mask & 0x0f00) {
            bh_pll_cfg.pll_id = (uint8_t) port_mode_cfg2.fields.pll_id_bh2;
            capi_phy.lane_mask = 0x0f00;            
            plp_millenio_client_configure_pll(&capi_phy, &bh_pll_cfg);
        }
        if(port_ptr->host_cfg.lane_mask & 0xf000) {
            bh_pll_cfg.pll_id = (uint8_t) port_mode_cfg2.fields.pll_id_bh3;
            capi_phy.lane_mask = 0xf000;            
            plp_millenio_client_configure_pll(&capi_phy, &bh_pll_cfg);
        }      
    }
    
    /*Based on LW lane mask to get the port ID*/
    for(port_idx=0; port_idx<MAX_PORT; port_idx++)
    {
        if(port_ptr->line_cfg.lane_mask&(1<<port_idx))
        {
            capi_phy.base_addr = OCTAL_TOP_REGS;
            capi_phy.phy_id = phy_info_ptr->phy_id ;
            hsip_wr_field_(&capi_phy, CHIP_TOP_CHIP_REFCLK_CONFIG_REG, REF_CLK_FREQ_SELECT, config_info_ptr->ref_clk);
            hsip_wr_field_(&capi_phy, CHIP_TOP_CHIP_REFCLK_CONFIG_REG, REF_CLK_VALID, 1);

            /*chip port mode config1 register fields generation*/
            port_mode_cfg1.fields.port_vld = 1;
            port_mode_cfg1.fields.port_mode_enum = port_ptr->port_type;
            /*Do data rate override config*/
            if(is_drate_ovrd==CAPI_RM_OVRD_YES) {
                /*PLANNED config BH PLL ratio and do PLL calibration*/
                /*config LW PLL ratio*/
                /*Planned: Do PLL override Config*/                
                capi_phy.core_ip = CORE_IP_LW;
                if(pkg_id==0x81724) {
                     capi_phy.base_addr = (port_idx&0x2)?plp_millenio_lw_bbaddr[3]:plp_millenio_lw_bbaddr[1];
                } else
                     capi_phy.base_addr = (port_idx&0x2)?plp_millenio_lw_bbaddr[2]:plp_millenio_lw_bbaddr[0];
                capi_phy.phy_id = phy_info_ptr->phy_id + plp_millenio_capi_util_get_prtad(phy_info_ptr, CORE_IP_LW, port_idx);
                plp_millenio_capi_lw_set_chip_pll_ratio(&capi_phy, lw_pll_ratio_int, lw_pll_ratio_frac);

                port_mode_cfg1.fields.rate_ovrd = 1;
            }
            else
                port_mode_cfg1.fields.rate_ovrd = 0;
            port_mode_cfg1.fields.rate_mode = port_ptr->rate_mode;
            capi_phy.base_addr = OCTAL_TOP_REGS+port_idx*PORT_MODE_REG_GAP;
            capi_phy.phy_id = phy_info_ptr->phy_id ;
            hsip_wr_reg_(&capi_phy,  OCTAL_PORT_MODE_CONFIG_1_REG_0, port_mode_cfg1.words);

            /*chip port mode config2 register fields generation*/
            port_mode_cfg2.fields.host_fec_type = config_info_ptr->host_lane.fec_type;
            port_mode_cfg2.fields.line_fec_type = config_info_ptr->line_lane.fec_type;
            port_mode_cfg2.fields.line_cb_en = port_ptr->line_cb_en;
            port_mode_cfg2.fields.host_cb_en = port_ptr->host_cb_en;
            hsip_wr_reg_(&capi_phy,  OCTAL_PORT_MODE_CONFIG_2_REG_0, port_mode_cfg2.words);

            CAPI_LOG_INFO("Add The %d port type %d, cfg1 0x%x cfg2 0x%x \n", port_idx, port_ptr->port_type,port_mode_cfg1.words, port_mode_cfg2.words );
            if(lpm_st)
                ret = plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 0, CAPI_LANE_CMD_ADD_NEW_PROTS_LPM);
            else
                ret = plp_millenio_capi_send_fw_command(phy_info_ptr,  config_info_ptr->host_lane.lane_mask, config_info_ptr->line_lane.lane_mask, CAPI_LANE_CMD_ADD_NEW_PROTS);
            if(ret!=RR_SUCCESS) {
                CAPI_LOG_ERROR("Wrong command return for ADD_PORT 0x%x \n", ret);
                return ret;
            }

            break;
        }
    }

    if(lpm_st==0){
        capi_phy.core_ip = CORE_IP_LW;
        line_max_lane = MAX_LANES(&capi_phy);
        capi_phy.core_ip = CORE_IP_CLIENT;
        host_max_lane = MAX_LANES(&capi_phy);
        /*check if all related lane get the done*/
        for(timeout=0; timeout<PORT_CFG_LANE_RDY_TIMEOUT; timeout++) {
            plp_millenio_delay_ms(1);
            for(lane_idx=0; lane_idx<line_max_lane;lane_idx++) {
                /*if no valid lane or lane has responsed status, SKIP*/
                if((port_ptr->line_cfg.lane_mask&(1<<lane_idx))==0 || (line_lane_cfg_done&(1<<lane_idx)))
                    continue;
                capi_phy.base_addr = OCTAL_TOP_REGS+(lane_idx<<2);
                capi_phy.phy_id = phy_info_ptr->phy_id;
                ERR_HSIP(lane_cfg_rdy = hsip_rd_field_(&capi_phy, INTF_LWTOCW_COMMANDSTATUS_LANE0, LANE_CFG_STATUS));
                line_lane_cfg_done |= ((lane_cfg_rdy==INTF_LANE_ST_READY || lane_cfg_rdy==INTF_LANE_ST_FAIL)<<lane_idx);
                if(lane_cfg_rdy==INTF_LANE_ST_FAIL)
                    line_lane_cfg_rdy = 0;
                line_cfg_st[lane_idx] = lane_cfg_rdy;
            }
            for(lane_idx=0; lane_idx<host_max_lane;lane_idx++) {
                /*if no valid lane or lane has responsed status, SKIP*/
                if((port_ptr->host_cfg.lane_mask&(1<<lane_idx))==0 || (host_lane_cfg_done&(1<<lane_idx)))
                    continue;
                capi_phy.base_addr = OCTAL_TOP_REGS+(lane_idx<<2);
                capi_phy.phy_id = phy_info_ptr->phy_id;
                ERR_HSIP(lane_cfg_rdy = hsip_rd_field_(&capi_phy, INTF_BHTOCW_COMMANDSTATUS_LANE0, LANE_CFG_STATUS));
                host_lane_cfg_done |= ((lane_cfg_rdy==INTF_LANE_ST_READY || lane_cfg_rdy==INTF_LANE_ST_FAIL)<<lane_idx);
                if(lane_cfg_rdy==INTF_LANE_ST_FAIL)
                    host_lane_cfg_rdy = 0;
                host_cfg_st[lane_idx] = lane_cfg_rdy;
            }
        
            if(line_lane_cfg_done==port_ptr->line_cfg.lane_mask && host_lane_cfg_done==port_ptr->host_cfg.lane_mask)
                break;
        }
          /*Check and Wait the cores are ready to confirm the new config is IN*/
        if (timeout>=PORT_CFG_LANE_RDY_TIMEOUT || line_lane_cfg_rdy==0 || host_lane_cfg_rdy==0){
            CAPI_LOG_ERROR("Set config didn't get all lanes ready\n");
            ret_rstl =  RR_ERROR;
        }

        /*Check DW LW & BH lane config rdy status*/
       capi_phy.base_addr = OCTAL_TOP_REGS;
       capi_phy.phy_id = phy_info_ptr->phy_id;
        for(lane_idx=0; lane_idx<line_max_lane;lane_idx++) {
            ERR_HSIP(lane_cw_cfg_rdy =((hsip_rd_reg_(&capi_phy, OCW_LW_LANE_CONFIG_ST))>>(lane_idx<<1))&0x3);
            if(lane_cw_cfg_rdy!=line_cfg_st[lane_idx] && (port_ptr->line_cfg.lane_mask&(1<<lane_idx)))
                ret_rstl = RR_ERROR;
        }
        for(lane_idx=0; lane_idx<host_max_lane;lane_idx++) {
            if(lane_idx<8)
                ERR_HSIP(lane_cw_cfg_rdy = ((hsip_rd_reg_(&capi_phy, OCW_BH1_LANE_CONFIG_ST))>>((lane_idx%8)<<1))&0x3);
            else
                ERR_HSIP(lane_cw_cfg_rdy = ((hsip_rd_reg_(&capi_phy, OCW_BH2_LANE_CONFIG_ST))>>((lane_idx%8)<<1))&0x3);
            if(lane_cw_cfg_rdy!=host_cfg_st[lane_idx]&&port_ptr->host_cfg.lane_mask&(1<<lane_idx))
                ret_rstl = RR_ERROR;
        }
        CAPI_LOG_INFO("Line side lane config status:");
        for(lane_idx=0; lane_idx<line_max_lane;lane_idx++) {
            /*if no valid lane or lane has responsed status, SKIP*/
            if(port_ptr->line_cfg.lane_mask&(1<<lane_idx))
                CAPI_LOG_DATA("lane%d-%d;", lane_idx, line_cfg_st[lane_idx]);
        }
        CAPI_LOG_DATA("\n");
        CAPI_LOG_INFO("host side lane config status:");
        for(lane_idx=0; lane_idx<host_max_lane;lane_idx++) {
            /*if no valid lane or lane has responsed status, SKIP*/
            if(port_ptr->host_cfg.lane_mask&(1<<lane_idx))
               CAPI_LOG_DATA("lane%d-%d;", lane_idx, host_cfg_st[lane_idx]);
        }
        CAPI_LOG_DATA("\n");
        CAPI_LOG_INFO("DW lane config status:\n");
        CAPI_LOG_INFO(" BH 0~7  0x%x \n", hsip_rd_reg_(&capi_phy, OCW_BH1_LANE_CONFIG_ST));
        CAPI_LOG_INFO(" BH 8~15 0x%x \n", hsip_rd_reg_(&capi_phy, OCW_BH2_LANE_CONFIG_ST));
        CAPI_LOG_INFO(" LW 0~7  0x%x \n", hsip_rd_reg_(&capi_phy, OCW_LW_LANE_CONFIG_ST));
    }
    return (ret_rstl);
}
#endif


/**
* @brief      plp_millenio_capi_get_config(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr)
* @details    This API is used to get the configuration information
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] config_info_ptr: this pointer return configuration information
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_get_config(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr)
{
    uint8_t port_idx, rflag=0, idx;
    uint16_t lane_mask = 0;
    uint8_t port_st_phy=0;
    uint32_t pkg_id;
    return_result_t ret = RR_SUCCESS;
    capi_port_entry_t *tport_ptr;
    capi_port_entry_t tport;
    config_mode_st_t port_mode;
    capi_phy_info_t capi_phy;
    lw_pll_cfg_s lw_pll;
    CAPI_DOUBLE lw_ovrd_data_rate, bh_ovrd_data_rate;    
    CAPI_DOUBLE pam4_multi=0;
    err_code_t __err = ERR_CODE_NONE;
    srds_access_t* sa__;
    srds_access_t capi_client_sa;
    srds_access_t *client_access_ptr;
    uint8_t host_max_lane;
    uint32_t host_pll_div;
    octal_port_mode_status32_1_reg_t config_status_1;
    octal_port_mode_status32_2_reg_t config_status_2;
    capi_phy_info_t ram_status_phy;
    /* int cfg_index = 0; */
    uint32_t config_status_reg = 0;
    uint32_t config_status_bh_reg;
    octal_port_mode_index32_bh_reg_t index32_bh;
    uint8_t final_port_index = 0;
    uint32_t pll_ratio;
    uint8_t refclk_doubler;

    CAPI_LOG_FUNC("plp_millenio_capi_get_config", phy_info_ptr);
    CAPI_LOG_INFO("line lane_mask 0x%x host lane_mask 0x%x\n",\
            config_info_ptr->line_lane.lane_mask, config_info_ptr->host_lane.lane_mask);

    config_status_1.dwords = 0;
    config_status_2.dwords = 0;

    plp_millenio_util_memset((void *)&capi_phy, 0, sizeof(capi_phy_info_t));
    memcpy((void *)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.phy_id = phy_info_ptr->phy_id;

    /* return error if both line & host lane_mask is non_zero or zero value */
    if((config_info_ptr->host_lane.lane_mask && config_info_ptr->line_lane.lane_mask) ||
        (config_info_ptr->host_lane.lane_mask==0 && config_info_ptr->line_lane.lane_mask==0)){ 
            CAPI_LOG_ERROR("Wrong input line & host lane_mask 0x%x 0x%x \n",config_info_ptr->line_lane.lane_mask, config_info_ptr->host_lane.lane_mask);
            return RR_ERROR_WRONG_INPUT_VALUE;
    }

    if(config_info_ptr->host_lane.lane_mask)
        lane_mask = config_info_ptr->host_lane.lane_mask;
    else if(config_info_ptr->line_lane.lane_mask)
        lane_mask = config_info_ptr->line_lane.lane_mask;
    
    capi_phy.base_addr = OCTAL_TOP_REGS;
    pkg_id = plp_millenio_util_get_package_id(&capi_phy);

    if(pkg_id==0x81724)
        port_st_phy = 2;
    else 
        port_st_phy = 1;



    for (port_idx = 0; port_idx < MAX_PORT*2; port_idx++) {
        if (lane_mask & (0x01 << port_idx)) {
        
            config_status_1.dwords = 0;
            config_status_2.dwords = 0;
            memcpy((void *)&ram_status_phy, phy_info_ptr, sizeof(phy_info_t));
            ram_status_phy.base_addr = 0x00;    
            ram_status_phy.phy_id = phy_info_ptr->phy_id + port_st_phy;
            if(config_info_ptr->host_lane.lane_mask){
                /* The first bytes are uuid and size, the next 64 bytes are four 16 bit status register for 8 plp_millenio_ports */
                config_status_bh_reg = FM_CW_PROFILE_START_ADDRESS  + 8 + 64 + (port_idx/4)*4;
                ERR_HSIP(index32_bh.dwords = hsip_rd_reg_(&ram_status_phy, config_status_bh_reg));
                if(port_idx == 0 || port_idx == 4 || port_idx == 8 || port_idx == 12)
                {
                    final_port_index = index32_bh.fields.bh0;
                } else if(port_idx == 1 || port_idx == 5 || port_idx == 9 || port_idx == 13){
                    final_port_index = index32_bh.fields.bh1;
                } else if(port_idx == 2 || port_idx == 6 || port_idx == 10 || port_idx == 14){
                    final_port_index = index32_bh.fields.bh2;
                } else if(port_idx == 3 || port_idx == 7 || port_idx == 11 || port_idx == 15){
                    final_port_index = index32_bh.fields.bh3;
                }
                /* If its not a valid port then its value is zero */
                if(final_port_index){
                    /* The status index */
                    final_port_index--;
                    config_status_reg = FM_CW_PROFILE_START_ADDRESS + 8 + final_port_index*8;
                    ERR_HSIP(config_status_1.dwords = hsip_rd_reg_(&ram_status_phy, config_status_reg));
                    config_status_reg += 4;
                    ERR_HSIP(config_status_2.dwords = hsip_rd_reg_(&ram_status_phy, config_status_reg));
                } else {
                    config_status_1.dwords = 0;
                    config_status_2.dwords = 0;
                }
            } else {
                final_port_index = port_idx;
                config_status_reg = FM_CW_PROFILE_START_ADDRESS + 8 + final_port_index*8;
                ERR_HSIP(config_status_1.dwords = hsip_rd_reg_(&ram_status_phy, config_status_reg));
                config_status_reg += 4;
                ERR_HSIP(config_status_2.dwords = hsip_rd_reg_(&ram_status_phy, config_status_reg));
            }

         
            port_mode.pmode_st1.words =  config_status_1.fields.pmode_st1.words;
            port_mode.pmode_st2.words =  config_status_1.fields.pmode_st2.words;
            port_mode.pmode_st3.words =  config_status_2.fields.pmode_st3.words;
            port_mode.pmode_st4.words =  config_status_2.fields.pmode_st4.words;
            /* cfg_index += 2; */
            if(port_mode.pmode_st1.fields.port_vld) {
                if(plp_millenio_get_port_entry_from_enum(&port_mode, &tport)!=PORT_MATCH_FOUND){
                    CAPI_LOG_ERROR("Wrong get port entry  \n");
                    return ret;
                }
                tport_ptr = &tport;
                if((config_info_ptr->host_lane.lane_mask && (tport_ptr->host_cfg.lane_mask & lane_mask)) ||
                        (config_info_ptr->line_lane.lane_mask && (tport_ptr->line_cfg.lane_mask & lane_mask))) {
                    rflag = 1;
                }
                break;
            }
            break;
        }
    }
    /*find the specified valid port information*/
    if(rflag)
    {

        /*build parameters of config structure*/
        capi_phy.phy_id = phy_info_ptr->phy_id;
        capi_phy.base_addr = OCTAL_TOP_REGS;
        ERR_HSIP(config_info_ptr->ref_clk = (capi_ref_clk_frq_mode_t)hsip_rd_field_(&capi_phy, CHIP_TOP_CHIP_REFCLK_CONFIG_REG, REF_CLK_FREQ_SELECT));
        config_info_ptr->func_mode = tport_ptr->capi_func_mode;
        config_info_ptr->hitless_mux_mode = tport_ptr->capi_mux_mode;
         if(port_mode.pmode_st1.fields.rate_ovrd == 0) {
            config_info_ptr->line_lane.data_rate = tport_ptr->line_cfg.data_rate;
            config_info_ptr->host_lane.data_rate = tport_ptr->host_cfg.data_rate;
        }
        else {
            /*Read LW PLL ratio from chip */
            capi_phy.core_ip = CORE_IP_CLIENT;
            host_max_lane = MAX_LANES(&capi_phy);
            /*sweep all BH lane to find current config lane mask related lane*/
            for(idx=0; idx<host_max_lane;idx++)
            {
                if( port_mode.pmode_st3.fields.host_lane_mask&(1<<idx))
                {
                    /*Check BH lane config status: lane lock or lane idle*/
                    capi_phy.base_addr = OCTAL_TOP_REGS;
                    capi_phy.phy_id = phy_info_ptr->phy_id;
                    
                    /*find the realted PLL lock & division informaiton*/
                    capi_client_sa = plp_millenio_capi_util_get_client_access_address(&capi_phy, idx);
                    client_access_ptr = &capi_client_sa;
                    sa__ = client_access_ptr;
                    client_access_ptr->pll_id = rd_pll_select();
                    if(client_access_ptr->pll_id)
                        client_access_ptr->bbaddr = BLACKHAWK_PLL_1;
                    else
                        client_access_ptr->bbaddr = BLACKHAWK_PLL_0;
                    CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_INTERNAL_read_pll_div(client_access_ptr, &host_pll_div));  
                    pam4_multi = (tport_ptr->host_cfg.modulation == CAPI_MODULATION_PAM4)?0.5:1.0;
                    bh_ovrd_data_rate = ((CAPI_FLOAT)(host_pll_div&0xFFF) + (CAPI_FLOAT)((host_pll_div>>12)&0xFFFFF)/(1<<20))*plp_millenio_refclk[config_info_ptr->ref_clk]/plp_millenio_bh_osr_mode[tport_ptr->host_cfg.osr]/pam4_multi;
                    for(idx=0; idx<CAPI_LANE_DATA_RATE_MAX; idx++) {
                        if(abs(bh_ovrd_data_rate - plp_millenio_datarate[idx])<1.0)
                            break;
                    }
                    config_info_ptr->host_lane.data_rate = (capi_lane_data_rate_t)idx;
                    break;
                }
            }
            /*Read LW PLL ratio from chip*/
             capi_phy.core_ip = CORE_IP_LW;
             if(pkg_id==0x81724) {
                  capi_phy.base_addr = (final_port_index&0x2)?plp_millenio_lw_bbaddr[3]:plp_millenio_lw_bbaddr[1];
             } else
                  capi_phy.base_addr = (final_port_index&0x2)?plp_millenio_lw_bbaddr[2]:plp_millenio_lw_bbaddr[0];
             capi_phy.phy_id = phy_info_ptr->phy_id + plp_millenio_capi_util_get_prtad(phy_info_ptr, CORE_IP_LW, final_port_index);
             plp_millenio_capi_lw_get_chip_pll_info(&capi_phy, (void *)&lw_pll);
            /*check plp_millenio_refclk doubler feature is enable, then need shift the PLL ratio*/
            if (plp_millenio_lw_get_pll_doubler(&capi_phy, lw_pll.div_int_ratio, lw_pll.div_frac_ratio, &refclk_doubler) != RR_SUCCESS)
                return RR_ERROR;
            
            if(refclk_doubler){
                pll_ratio = (lw_pll.div_int_ratio<<18)|lw_pll.div_frac_ratio;
                lw_pll.div_int_ratio = (pll_ratio>>17) & 0x3FF;
                lw_pll.div_frac_ratio = (pll_ratio<<1) & 0x3FFFF;
            }
             pam4_multi = (tport_ptr->line_cfg.modulation == CAPI_MODULATION_PAM4)?0.5:1.0;
             lw_ovrd_data_rate = ((CAPI_FLOAT)lw_pll.div_int_ratio + (CAPI_FLOAT)lw_pll.div_frac_ratio/(1<<18))*plp_millenio_refclk[config_info_ptr->ref_clk]/plp_millenio_lw_osr_mode[tport_ptr->line_cfg.osr]/pam4_multi;
             for(idx=0; idx<CAPI_LANE_DATA_RATE_MAX; idx++) {
                 if(abs(lw_ovrd_data_rate - plp_millenio_datarate[idx])<1)
                     break;
             }
             config_info_ptr->line_lane.data_rate = (capi_lane_data_rate_t)idx;
        }
        config_info_ptr->line_lane.fec_type = (capi_fec_type_t)port_mode.pmode_st2.fields.line_fec_type;/*tport_ptr->line_fec;*/
        config_info_ptr->host_lane.fec_type = (capi_fec_type_t)port_mode.pmode_st2.fields.host_fec_type;/*tport_ptr->host_fec;*/
        config_info_ptr->pwd_status = (capi_port_power_down_status_t)port_mode.pmode_st2.fields.power_down_status;
        
        config_info_ptr->line_lane.lane_mask = port_mode.pmode_st4.fields.line_lane_mask;/*tport_ptr->line_cfg.lane_mask;*/
        config_info_ptr->host_lane.lane_mask = port_mode.pmode_st3.fields.host_lane_mask;/*tport_ptr->host_cfg.lane_mask;*/
        config_info_ptr->line_lane.modulation = tport_ptr->line_cfg.modulation;
        config_info_ptr->host_lane.modulation = tport_ptr->host_cfg.modulation;
        config_info_ptr->status =  (capi_port_config_status_t)port_mode.pmode_st1.fields.port_config_status;
        CAPI_LOG_CONFIG_INFO(config_info_ptr);

    } else { 
        CAPI_LOG_WARN("Lane_mask dont match! resetting config_info_ptr\n");
        ret = RR_SUCCESS;
        plp_millenio_util_memset((void *)config_info_ptr, 0, sizeof(capi_config_info_t));
    }

    return ret;
}

return_result_t plp_millenio_capi_drop_multidie_port(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr)
{
    return RR_ERROR_FEATURE_NOT_SUPPORTED;
}

/**
* @brief    plp_millenio_capi_get_chip_info(capi_phy_info_t* phy_info_ptr, capi_chip_info_t* chip_info_ptr)
* @details  This API is used to get the Chip information
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] chip_info_ptr: this pointer contains chip info defined by capi_chip_info_t, which has 
*                            chip_id and chip_revision
* 
* @return     returns the result of the called methode/function, RR_SUCCESS
*/
return_result_t plp_millenio_capi_get_chip_info(capi_phy_info_t* phy_info_ptr, capi_chip_info_t* chip_info_ptr)
{
    uint32_t chip_id_msb, chip_id_lsb;

    chip_info_ptr->chip_id = 0;
    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    
    hsip_wr_reg_(phy_info_ptr, MISC_OCTAL_CORE_MISC_REG, 0x1); 

    ERR_HSIP(chip_id_lsb = hsip_rd_reg_(phy_info_ptr, OTP_CHIP_ID_REG_LSB));
    ERR_HSIP(chip_id_msb = hsip_rd_reg_(phy_info_ptr, OTP_CHIP_ID_REG_MSB));
    chip_info_ptr->chip_id = chip_id_msb << 16 | chip_id_lsb;

    ERR_HSIP(chip_info_ptr->chip_revision = hsip_rd_reg_(phy_info_ptr, OTP_REV_ID_REG));

    return (RR_SUCCESS);
}

/**
 * @brief      plp_millenio_capi_get_chip_id_LSB(capi_phy_info_t* phy_info_ptr, uint32_t* chip_id_lsb_ptr)
 * @details    This function returns LSB of the chip_ID using 16bit address format register
 *             read.
 *             This function consumes just two MDIO transactions and intended for optimizing
 *             upper layer code that reads chip_id frequently to determine chip specific
 *             functionality.
 *
 *             (1) Change the octal_core read register base to physical quad-1 with
 *                 the following 16bit register write,
 *                   deviceID 0x1E
 *                   address  0xB110
 *                   wr_value 0x1
 *             (2) Read Chip ID LSB using basic 16bit address format read,
 *                   deviceID 0x1E
 *                   address  0xB2C8
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr    - phy info 
 * @param      chip_id_lsb_ptr - populated with Chip id LSB 
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_capi_get_chip_id_LSB(capi_phy_info_t* phy_info_ptr, uint32_t* chip_id_lsb_ptr)
{

#ifndef I2C_ACCESS
    phy_info_ptr->base_addr = 0x00;

    /* Change octal core read register base to physical quad1 */
    hsip_wr_reg16_(phy_info_ptr, PHY_QUAD_SEL_REG_ADDR, 0x1);

    /* Read chip ID LSB value */
    ERR_HSIP(*chip_id_lsb_ptr = hsip_rd_reg16_(phy_info_ptr, CHIP_ID_LSB_REG_ADDR));
#else
    phy_info_ptr->base_addr = OCTAL_TOP_REGS ;
    hsip_wr_reg_(phy_info_ptr, PHY_QUAD_SEL_REG_ADDR, 0x1);

    /* Read chip ID LSB value */
    ERR_HSIP(*chip_id_lsb_ptr = hsip_rd_reg_(phy_info_ptr, CHIP_ID_LSB_REG_ADDR));
#endif

    return (RR_SUCCESS);
}

/**
* @brief    plp_millenio_capi_get_download_status(capi_phy_info_t*      phy_info_ptr,
*                                    capi_download_info_t* download_info_ptr)
* @details  This API is used to get firmware download status
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  download_info_ptr: this pointer carries the necessary information for downloading status
*                                defined by capi_download_info_t
* 
* @return     returns the  result of the called methode/function, either RR_ERROR or RR_SUCCESS
*/
return_result_t plp_millenio_capi_get_download_status(capi_phy_info_t* phy_info_ptr,
    capi_download_info_t* download_info_ptr)
{
    uint8_t num_of_phy = 2;
    uint8_t phy_num = 0;
    uint32_t phy_id;
    uint32_t read_version = 0;
    uint32_t sub_version = 0;
    uint32_t read_crc = 0; 
    phy_info_t fw_phy;
    uint32_t read_bh_crc =0;
    uint32_t bh_crc_soft_reset =0;
    /*return_result_t retval;*/

    CAPI_LOG_FUNC("plp_millenio_capi_get_download_status", phy_info_ptr);
    CAPI_LOG_INFO("download mode = %s\n", plp_millenio_util_capi_download_mode_str(download_info_ptr->mode));

    download_info_ptr->status.crc_check = 0;

    /*phy_info_ptr->phy_id = (phy_info_ptr->phy_id << 16); */
    memcpy((void *)&fw_phy, phy_info_ptr, sizeof(phy_info_t));

    phy_id = phy_info_ptr->phy_id;

    phy_info_ptr->base_addr = 0x00;
    ERR_HSIP(download_info_ptr->status.crc_check = hsip_rd_reg_(phy_info_ptr, CRC32_LOCATION));

    if (plp_millenio_util_get_package_id(phy_info_ptr) == 0x81724)
    {
        num_of_phy = 4;
    }
    else {
        num_of_phy = 2;
    }

    phy_info_ptr->base_addr = 0x00;
    ERR_HSIP(download_info_ptr->status.crc_check = hsip_rd_reg_(phy_info_ptr, CRC32_LOCATION));
    download_info_ptr->status.result = TRUE;
    ERR_HSIP(download_info_ptr->status.version = hsip_rd_reg_(phy_info_ptr, 0x5003c054));
    ERR_HSIP(download_info_ptr->status.sub_version  = hsip_rd_reg_(phy_info_ptr, 0x5003C05C));     
    ERR_HSIP(download_info_ptr->status.crc_check = hsip_rd_reg_(phy_info_ptr, CRC32_LOCATION));
    ERR_HSIP(download_info_ptr->status.read_bh_crc = hsip_rd_reg_(phy_info_ptr, BH_CRC_LOCATION));
    ERR_HSIP(bh_crc_soft_reset = hsip_rd_reg_(phy_info_ptr, (OCTAL_TOP_REGS + CHIP_TOP_CHIP_SOFTRESET_BHCRC_REG)));

    fw_phy.base_addr = 0x00;
    for (phy_num = 0; phy_num <  num_of_phy; phy_num++){
        CAPI_LOG_INFO("plp_millenio_capi_get_download_status( phy = %x )\n", phy_num);
        fw_phy.phy_id = phy_id + phy_num;
        CAPI_LOG_INFO("plp_millenio_capi_get_download_status( phy_id = %x )\n", fw_phy.phy_id);
        ERR_HSIP(read_version  = hsip_rd_reg_(&fw_phy, 0x5003c054));
        ERR_HSIP(sub_version  = hsip_rd_reg_(&fw_phy, 0x5003C05C));
        ERR_HSIP(read_crc = hsip_rd_reg_(&fw_phy, CRC32_LOCATION));
        ERR_HSIP(read_bh_crc = hsip_rd_reg_(&fw_phy, BH_CRC_LOCATION));

        /*read_version  = hsip_rd_reg_(phy_info_ptr, 0x5003c054, phy_info_ptr->phy_id + phy_num); */
        /*read_crc = hsip_rd_reg_(phy_info_ptr, CRC32_LOCATION, phy_info_ptr->phy_id + phy_num); */

        switch (download_info_ptr->mode) {
        case CAPI_DOWNLOAD_MODE_MDIO_SRAM:
        case CAPI_DOWNLOAD_MODE_I2C_SRAM:
        default:
            if ((read_version != FIRMWARE_VERSION) || (sub_version !=FIRMWARE_VERSION_MINOR)){
                download_info_ptr->status.result = FALSE;
                CAPI_LOG_ERROR("Not matching! FW version: 0x%x_%x vs read_version: 0x%x_%x \n",\
                               FIRMWARE_VERSION, FIRMWARE_VERSION_MINOR, read_version, sub_version);
                return (RR_ERROR_FW_VERSION_MISMATCH);
            }
            if (read_crc != CRC32_CHECK){
                download_info_ptr->status.result = FALSE;
                CAPI_LOG_ERROR("Not matching! crc: 0x%x vs read_crc: 0x%x\n",\
                                 CRC32_CHECK, read_crc);
                return (RR_ERROR_CRC32_MISMATCH);
            }
            if ((read_bh_crc != BLACKHAWK_MILLENIO_UCODE_IMAGE_CRC) && (bh_crc_soft_reset !=0x600d)) {
                download_info_ptr->status.result = FALSE;
                CAPI_LOG_ERROR("Not matching! BH CRC 0x%x vs read_bh_crc 0x%x\n",\
                               BLACKHAWK_MILLENIO_UCODE_IMAGE_CRC, read_bh_crc);
                return (RR_ERROR_BH_CRC_MISMATCH);
            }
            /*else*/
            download_info_ptr->status.result = TRUE;
            break;

        case CAPI_DOWNLOAD_MODE_MDIO_EEPROM:
        case CAPI_DOWNLOAD_MODE_I2C_EEPROM:
            if ((read_version != FIRMWARE_VERSION) || (sub_version !=FIRMWARE_VERSION_MINOR)){
                download_info_ptr->status.result = FALSE;
                CAPI_LOG_ERROR("Not matching! FW version: 0x%x_%x vs read_version: 0x%x_%x \n",\
                               FIRMWARE_VERSION, FIRMWARE_VERSION_MINOR, read_version, sub_version);
                return (RR_ERROR_FW_VERSION_MISMATCH);
            }
            if (read_crc != CRC32_CHECK_SPI){
                download_info_ptr->status.result = FALSE;
                CAPI_LOG_ERROR("Not matching! spi_crc: 0x%x vs read_crc: 0x%x\n",\
                                 CRC32_CHECK_SPI, read_crc);
                return (RR_ERROR_CRC32_SPI_MISMATCH);
            }
            if( (read_bh_crc != BLACKHAWK_MILLENIO_UCODE_IMAGE_CRC) && (bh_crc_soft_reset !=0x600d)){
                download_info_ptr->status.result = FALSE;
                CAPI_LOG_ERROR("Not matching! BH CRC 0x%x vs read_bh_crc 0x%x\n",\
                               BLACKHAWK_MILLENIO_UCODE_IMAGE_CRC, read_bh_crc);
                return (RR_ERROR_BH_CRC_MISMATCH);
            }
            /*else*/
            download_info_ptr->status.result = TRUE;
            break;
        }
    }

    CAPI_LOG_INFO("get download status success\n");
    return (RR_SUCCESS);
}


static return_result_t _plp_millenio_capi_download_spi_internal(capi_phy_info_t* phy_info_ptr,
    const uint32_t* wholeimage_spi_ptr, uint32_t size)
{

    uint32_t data_write = 0;
    uint32_t base_addr = 0;
    uint32_t i = 0;
    return_result_t ret = RR_SUCCESS;
    uint32_t reg_value = 0;
    uint32_t counter = 0;
    uint32_t j =0;
    uint32_t image_read_size =0;
    uint8_t phy_num = 0;
    uint32_t pkg_id = 0x0;
    uint32_t num_of_phy = 0;
    uint32_t original_phy_id = phy_info_ptr->phy_id;
    uint8_t dev_id[RDID_LEN] = {0};
    uint32_t jid;

    original_phy_id = phy_info_ptr->phy_id;
    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    pkg_id = plp_millenio_util_get_package_id(phy_info_ptr);

    if((pkg_id == 0x81724)||(pkg_id == 0x81356)){
        num_of_phy  = 4;
    }
    else {
        num_of_phy  = 2;
    }

    phy_info_ptr->base_addr = 0x00;
    for (phy_num = 0; phy_num <  num_of_phy; phy_num++){
       phy_info_ptr->phy_id = original_phy_id + phy_num;
       hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x3);
      
    }

     for (phy_num = 0; phy_num <  num_of_phy; phy_num++){
        phy_info_ptr->base_addr = SPIF;
        phy_info_ptr->phy_id = original_phy_id + phy_num;
        hsip_wr_field_(phy_info_ptr, COM_COM_CTRL, BOOT_EN_OUT, 0x0);
        hsip_wr_field_(phy_info_ptr,  SPIF_CTRL, SPIFEN, 0x0);
    }

    
    if(pkg_id==0x81724){      
        phy_info_ptr->phy_id = original_phy_id + num_of_phy -1;
    }
    else {
        phy_info_ptr->phy_id = original_phy_id;
    }
  
    
    phy_info_ptr->base_addr = 0x00;
    hsip_wr_reg_(phy_info_ptr, 0x40001080, 0x0);
    hsip_wr_reg_(phy_info_ptr, 0x5003c098, 0x83c0);

    /* flash detect and do erase */
    phy_info_ptr->base_addr = SPIF;
    hsip_wr_field_(phy_info_ptr,  SPIF_CTRL, SPIFEN, 0x1);
    plp_millenio_read_flash_device_id(phy_info_ptr, dev_id);
    jid = dev_id[0]<<16 | dev_id[1]<<8 | dev_id[2];
    if (jid == SST25WF040 || jid == MX25R2035F || jid == MX25U4033E)
        plp_millenio_spi_flash_erase(phy_info_ptr);
    phy_info_ptr->base_addr = SPIF;
    hsip_wr_field_(phy_info_ptr,  SPIF_CTRL, SPIFEN, 0x0);

    for (i = 0; i < sizeof(plp_millenio_spi_program) / 4; i++) {

        data_write = plp_millenio_spi_program[i];
        phy_info_ptr->base_addr = 0x00;
        hsip_wr_reg_(phy_info_ptr, (base_addr + i * 4), data_write);
    }
    for (j = 0 ; j < 2 ; j++) 
    {

         phy_info_ptr->base_addr = 0x00;
         hsip_wr_reg_(phy_info_ptr, 0x2ffdc, (0x0 + j * (size / 2)));
         hsip_wr_reg_(phy_info_ptr, 0x2ffd8, (0x0 + size / 2)); /* spi image size half*/

         hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x3);
         image_read_size = size/8;
         for (i = 0; i < image_read_size; i++) {

                data_write = wholeimage_spi_ptr[i+j*(size/8)];
                hsip_wr_reg_(phy_info_ptr, (WHOLE_IMAGE_SPI_BASE + i * 4), data_write);
         }
         hsip_wr_reg_(phy_info_ptr, 0x2ffe0, 0);
         phy_info_ptr->base_addr = SPIF;
         hsip_wr_field_(phy_info_ptr, SPIF_CTRL, SPIFEN, 0x1);
         /* only apply below to flash parts */
         if (jid == SST25WF040 || jid == MX25R2035F || jid == MX25U4033E) {
             if (j == 0) {
                 ret = plp_millenio_spi_flash_rdsr_poll(phy_info_ptr, 15000, 0);
                 if (ret) {
                     CAPI_LOG_ERROR("plp_millenio_spi_flash_erase timeout!!\n");
                     return ret;
                 }
             }
         }
         phy_info_ptr->base_addr = MGT;
         hsip_wr_field_(phy_info_ptr, COM_COM_CTRL, BOOT_EN_OUT, 0x0);
         phy_info_ptr->base_addr = 0x00;
         hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x3);
         hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x2);
         counter = 0;

         do {
            ERR_HSIP(reg_value = hsip_rd_reg_(phy_info_ptr,  0x2ffe0));
            counter++;

            plp_millenio_delay_ms(1000);

         } while ((reg_value == 0) && (counter < 300));
    }
    if ((reg_value & 0x0001) != 1) {
         phy_info_ptr->phy_id = original_phy_id ;
         CAPI_LOG_ERROR("reg_value : 0x%x\n", reg_value); /* what failure is this? */
         return (RR_ERROR);
    }    
    if(pkg_id==0x81356){   
    
      
            phy_info_ptr->phy_id = original_phy_id +  2;
            hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x3);
            hsip_wr_reg_(phy_info_ptr, 0x40001080, 0x1);
            hsip_wr_field_(phy_info_ptr,  SPIF_CTRL, SPIFEN, 0x1);
            phy_info_ptr->base_addr = OCTAL_TOP_REGS;
            hsip_wr_field_(phy_info_ptr, GP0_FW_GP_REGS0_63_REG, BOOTEN_IN_SEL, 0x0);        
            hsip_wr_field_(phy_info_ptr, GP0_FW_CHIP_GP_CNFG_REG , CHIP_SOFT_RESET, 0x1);
            phy_info_ptr->phy_id = original_phy_id;

    }

    

     hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x3);
     hsip_wr_reg_(phy_info_ptr, 0x40001080, 0x1);
     hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x2);


     phy_info_ptr->base_addr = OCTAL_TOP_REGS;
     hsip_wr_field_(phy_info_ptr, GP0_FW_GP_REGS0_63_REG, BOOTEN_IN_SEL, 0x0);        
     hsip_wr_field_(phy_info_ptr, GP0_FW_CHIP_GP_CNFG_REG , CHIP_SOFT_RESET, 0x1);
        
     phy_info_ptr->phy_id = original_phy_id ;
    return ret;
}
/* #define DEF_CFG_100G_2to1_FEC   1*/
/* #define DEF_CFG_8ln_PAM4_RPTR   1*/
static return_result_t _plp_millenio_apply_default_config(capi_phy_info_t* phy_info_ptr, millenio_static_config_t* millenio_static_config_ptr){
     ocw_default_mode_reg_t default_mode;
     chip_top_chip_refclk_config_reg_t chip_top_chip_refclk_config_reg;
     phy_info_t fw_phy;


     plp_millenio_util_memset(&fw_phy, 0, sizeof(phy_info_t));
     memcpy(&fw_phy, phy_info_ptr, sizeof(phy_info_t));

     default_mode.words = 0;   
     chip_top_chip_refclk_config_reg.words = 0;
     fw_phy.base_addr = OCTAL_TOP_REGS;


     if(millenio_static_config_ptr) {
         if (millenio_static_config_ptr->chip_default_mode == CAPI_NO_DEFAULT_MODE) {
             default_mode.fields.skip = 1 ;
         } else if (millenio_static_config_ptr->chip_default_mode == CAPI_100G_FWD_GBOX_BIT_MUX_MODE) {
            default_mode.fields.pre_programmed = 0;
            default_mode.fields.mode_config = 0;
         } else if (millenio_static_config_ptr->chip_default_mode == CAPI_100G_KR4FEC_TO_KP4FEC) {
            default_mode.fields.pre_programmed = 0;
            default_mode.fields.mode_config = 1;
         } else if (millenio_static_config_ptr->chip_default_mode == CAPI_50G_PAM4_RPTR_MODE) {
            default_mode.fields.pre_programmed = 0;
            default_mode.fields.mode_config = 2;
         } else {
             default_mode.fields.skip = 1 ;
         }
         
         default_mode.fields.avs_enable =  millenio_static_config_ptr->avs_enable;
     }

     hsip_wr_reg_(&fw_phy, OCW_DEFAULT_MODE_REG, default_mode.words);
     hsip_wr_reg_(&fw_phy, CHIP_TOP_CHIP_REFCLK_CONFIG_REG, chip_top_chip_refclk_config_reg.words);

     return RR_SUCCESS;
}

#ifndef BCM_PLP_INCREMENTAL_MDIO
static return_result_t _plp_millenio_capi_download_sram(capi_phy_info_t* phy_info_ptr,
    const uint32_t*  wholeimage_sram_ptr, uint32_t size, millenio_static_config_t* millenio_static_config_ptr)
{
    uint32_t data_write = 0;
    uint32_t base_addr = 0;
    uint32_t i = 0;
    return_result_t ret = RR_SUCCESS;

    CAPI_LOG_INFO("_plp_millenio_capi_download_sram() - CL45 MDIO download\n");

    phy_info_ptr->base_addr = 0x00;
    hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x3);
    hsip_wr_reg_(phy_info_ptr, 0x40001080, 0x0);

    for (i = 0; i < size / 4; i++) {
        data_write = wholeimage_sram_ptr[i];
        hsip_wr_reg_(phy_info_ptr, base_addr + i * 4, data_write);
    }

    _plp_millenio_apply_default_config(phy_info_ptr, millenio_static_config_ptr);
    hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x3);
    hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x2);

    plp_millenio_delay_ms(1000);

    return ret;
}

#else
static return_result_t _plp_millenio_capi_download_sram(capi_phy_info_t* phy_info_ptr,
    const uint32_t*  wholeimage_sram_ptr, uint32_t size, millenio_static_config_t* millenio_static_config_ptr)
{
    uint32_t data_write = 0;
    uint32_t i = 0;
    return_result_t ret = RR_SUCCESS;
    uint16_t data_0, data_1;

    CAPI_LOG_INFO("_plp_millenio_capi_download_sram() - CL45 INCREMENTAL_MDIO download\n");

    phy_info_ptr->base_addr = 0x00;
    hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x3);
    hsip_wr_reg_(phy_info_ptr, 0x40001080, 0x0);

    plp_millenio_wr_reg_cl45_addr(0x04, 0x1F, phy_info_ptr);
    plp_millenio_wr_reg_cl45_data(0x50, 0x1F, phy_info_ptr);

    plp_millenio_wr_reg_cl45_addr(0x00, 0x1F, phy_info_ptr);
    plp_millenio_wr_reg_cl45_data(0x00, 0x1F, phy_info_ptr);

    plp_millenio_wr_reg_cl45_addr(0x01, 0x1F, phy_info_ptr);
    plp_millenio_wr_reg_cl45_data(0x00, 0x1F, phy_info_ptr);

    plp_millenio_wr_reg_cl45_addr(0x02, 0x1F, phy_info_ptr);

    for (i = 0; i < size / 4; i++) {
        data_write = wholeimage_sram_ptr[i];
        data_0 = data_write & 0xffff;
        data_1 = (data_write & 0xffff0000) >> 16;
        plp_millenio_wr_reg_cl45_data(data_0, 0x1F, phy_info_ptr);
        plp_millenio_wr_reg_cl45_data(data_1, 0x1F, phy_info_ptr);
    }

    _plp_millenio_apply_default_config(phy_info_ptr, millenio_static_config_ptr);
    hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x3);
    hsip_wr_reg_(phy_info_ptr, 0x40000000, 0x2);

    plp_millenio_delay_ms(1000);

    return ret;
}

#endif

static return_result_t plp_millenio_util_reset_bh_info_table(capi_phy_info_t* phy_info_ptr)
{
    srds_access_t core_sa__;
    core_sa__.core_id = 0x0;    
    core_sa__.pll_id = 0;
    core_sa__.bbaddr = 0x50000000;
    core_sa__.die_port_id = phy_info_ptr->phy_id;
    core_sa__.cl_ref_ptr = (void*) phy_info_ptr;
    plp_millenio_blackhawk_millenio_reset_blackhawk_millenio_info(&core_sa__);
    return RR_SUCCESS;
}

/**
* @brief    plp_millenio_capi_download(capi_phy_info_t* phy_info_ptr,
*                         capi_download_info_t* download_info_ptr)
* @details  This API is used to download firmware 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  download_info_ptr: This pointer did not return download status because this API only download firmware
*              please use plp_millenio_capi_get_download_status to get download status.
* 
* @return     returns the result of the called methode/function, either RR_ERROR or RR_SUCCESS
*/
return_result_t plp_millenio_capi_download(capi_phy_info_t* phy_info_ptr,
    capi_download_info_t* download_info_ptr)
{
    return_result_t ret = RR_SUCCESS;
    capi_chip_info_t capi_chip_info;
    capi_phy_info_t capi_phy = {0};

    /*PLANNED: need to change after fixing BH CAPI */
#ifdef BH_DOWNLOAD_ALONE
    capi_phy_info_t capi_phy_bh = {0};
    ucode_info_t ucode_info;
    srds_access_t core_sa__;

    memcpy((void *)&capi_phy_bh, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy_bh.base_addr = 0x00;
    core_sa__.core_id = 0x0;    
    core_sa__.pll_id = 0;
    core_sa__.bbaddr = 0x50000000;
    core_sa__.die_port_id = capi_phy_bh.phy_id;
    core_sa__.cl_ref_ptr = (void*) &capi_phy_bh;
#endif

    memcpy((void *)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));

    CAPI_LOG_FUNC("plp_millenio_capi_download", &capi_phy);
    CAPI_LOG_INFO("mode : %s\n", plp_millenio_util_capi_download_mode_str(download_info_ptr->mode));
    
    if( plp_millenio_capi_get_chip_info(&capi_phy, &capi_chip_info) != RR_SUCCESS) {
        CAPI_LOG_ERROR("get chip info failed\n");
        return RR_ERROR;
    }

    switch (download_info_ptr->mode) {

    case CAPI_DOWNLOAD_MODE_MDIO_EEPROM:
    case CAPI_DOWNLOAD_MODE_I2C_EEPROM:
        if((download_info_ptr->image_info.image_ptr == NULL) || (download_info_ptr->image_info.image_size==0)) {
            /* capi_download_spi(phy_info_ptr, &plp_millenio_wholeimage_spi[0], sizeof(plp_millenio_wholeimage_spi)); */
            _plp_millenio_capi_download_spi_internal(&capi_phy, &plp_millenio_wholeimage_spi[0], sizeof(plp_millenio_wholeimage_spi));      
        }
        else {
            /* _capi_download_spi(phy_info_ptr, download_info_ptr->image_info.image_ptr, download_info_ptr->image_info.image_size);  */
            _plp_millenio_capi_download_spi_internal(&capi_phy, download_info_ptr->image_info.image_ptr, download_info_ptr->image_info.image_size);
        }

        break;

    case CAPI_DOWNLOAD_MODE_I2C_SRAM:
    case CAPI_DOWNLOAD_MODE_MDIO_SRAM:
    default:
           capi_phy.base_addr = 0x00;
           hsip_wr_reg_(&capi_phy, 0x40000000, 0x3);
          
#ifdef BH_DOWNLOAD_ALONE
         ucode_info.crc_value = BLACKHAWK_MILLENIO_UCODE_IMAGE_CRC;
         ucode_info.stack_size = BLACKHAWK_MILLENIO_UCODE_STACK_SIZE;
         ucode_info.ucode_size = BLACKHAWK_MILLENIO_UCODE_IMAGE_SIZE;
         
         plp_millenio_blackhawk_millenio_set_ucode_info(&core_sa__, ucode_info.ucode_size, ucode_info.stack_size);
         plp_millenio_blackhawk_millenio_uc_reset_with_info(&core_sa__, 1, ucode_info);
         
         if (plp_millenio_blackhawk_millenio_ucode_mdio_load(&core_sa__, plp_millenio_blackhawk_millenio_ucode_image, BLACKHAWK_MILLENIO_UCODE_IMAGE_SIZE) != ERR_CODE_NONE){
             return RR_ERROR;
         }
#endif

        if((download_info_ptr->image_info.image_ptr == NULL) || (download_info_ptr->image_info.image_size==0)) {
            _plp_millenio_capi_download_sram(&capi_phy, &plp_millenio_wholeimage_sram[0], sizeof(plp_millenio_wholeimage_sram), download_info_ptr->millenio_static_config_ptr);  
        }
        else {
            _plp_millenio_capi_download_sram(&capi_phy, download_info_ptr->image_info.image_ptr, download_info_ptr->image_info.image_size, download_info_ptr->millenio_static_config_ptr);  
        }
        
        break;
    }

    /* reset BH info table after load BH uCode into SRAM */
    plp_millenio_util_reset_bh_info_table(phy_info_ptr);
    
    CAPI_LOG_INFO("FW download complete for chip %x (version: %x, revision: %x)\n\n",
                    capi_chip_info.chip_id,
                    hsip_rd_reg_(&capi_phy, 0x5003c054), hsip_rd_reg_(&capi_phy, 0x5003c05c));
    return ret;
}

/**
* @brief    plp_millenio_capi_get_firmware_status(capi_phy_info_t* phy_info_ptr, capi_status_info_t* status_info_ptr)
* @details  This API is used checking the firmware status
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]    phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out]   status_info_ptr: this pointer retuns the firmware status info defined by capi_status_info_t
* 
* @return    returns the result of the called methode/function, either RR_ERROR or RR_SUCCESS
*/
return_result_t plp_millenio_capi_get_firmware_status(capi_phy_info_t* phy_info_ptr, capi_status_info_t* status_info_ptr)
{
    uint32_t         version[MAX_BH_CORES];
    uint32_t         sub_version[MAX_BH_CORES];
    uint32_t         chip_crc[MAX_BH_CORES];
    uint32_t         read_bh_crc[MAX_BH_CORES];
    uint16_t         max_bh_blocks = 2;
    uint16_t         idx;
    phy_info_t       fw_phy;
    uint32_t         bh_crc_soft_reset =0;

    CAPI_LOG_FUNC("plp_millenio_capi_get_firmware_status", phy_info_ptr);

    plp_millenio_util_memset(&fw_phy, 0, sizeof(phy_info_t));
    memcpy(&fw_phy, phy_info_ptr, sizeof(phy_info_t));
    fw_phy.base_addr = 0x00;
    /* How many BH cores are there? */
    if (plp_millenio_util_get_package_id(&fw_phy) == 0x81724) {
        max_bh_blocks = MAX_BH_CORES;
    }
    fw_phy.phy_id =  phy_info_ptr->phy_id;
    fw_phy.base_addr = 0x00;
    ERR_HSIP(bh_crc_soft_reset =  hsip_rd_reg_(&fw_phy, (OCTAL_TOP_REGS + CHIP_TOP_CHIP_SOFTRESET_BHCRC_REG)));
    fw_phy.base_addr = BLACKHAWK_COM;
    for (idx = 0; idx < max_bh_blocks; idx++)
    {
        fw_phy.phy_id = idx + phy_info_ptr->phy_id;
        fw_phy.base_addr = BLACKHAWK_COM;
        ERR_HSIP(version[idx] = hsip_rd_reg_(&fw_phy, CHIP_TOP_CHIP_FIRMWARE_VERSION_REG));
        ERR_HSIP(sub_version[idx] = hsip_rd_reg_(&fw_phy, CHIP_TOP_GP_REG_7));
        fw_phy.base_addr = 0x0;
        ERR_HSIP(chip_crc[idx] = hsip_rd_reg_(&fw_phy, CRC32_LOCATION));
        ERR_HSIP(read_bh_crc[idx] = hsip_rd_reg_(&fw_phy, BH_CRC_LOCATION));
    }

    for (idx = 0; idx < max_bh_blocks; idx++)
    {
        status_info_ptr->version     = version[idx];
        status_info_ptr->sub_version = sub_version[idx];
        status_info_ptr->crc_check = chip_crc[idx];
         status_info_ptr->read_bh_crc = read_bh_crc[idx];

        if ((status_info_ptr->version     == FIRMWARE_VERSION) &&
            (status_info_ptr->sub_version == FIRMWARE_VERSION_MINOR) &&
            (status_info_ptr->crc_check == CRC32_CHECK) &&
            ((status_info_ptr->read_bh_crc == BLACKHAWK_MILLENIO_UCODE_IMAGE_CRC)||
             (bh_crc_soft_reset ==0x600d))) {
            status_info_ptr->result = true;
        } else {
            status_info_ptr->result = false;
            if ((status_info_ptr->version != FIRMWARE_VERSION) || (status_info_ptr->sub_version !=FIRMWARE_VERSION_MINOR)){
                CAPI_LOG_ERROR("Not matching! FW version: 0x%x_%x - read_version: 0x%x_%x \n",\
                               FIRMWARE_VERSION, FIRMWARE_VERSION_MINOR, status_info_ptr->version, status_info_ptr->sub_version);
            }
            if (status_info_ptr->crc_check != CRC32_CHECK){
                CAPI_LOG_ERROR("Not matching! crc: 0x%x - read_crc: 0x%x\n", CRC32_CHECK, status_info_ptr->crc_check);
            }
           if ((status_info_ptr->read_bh_crc != BLACKHAWK_MILLENIO_UCODE_IMAGE_CRC) && (bh_crc_soft_reset !=0x600d)) {
                CAPI_LOG_ERROR("Not matching! BH CRC 0x%x - read_bh_crc 0x%x\n", BLACKHAWK_MILLENIO_UCODE_IMAGE_CRC, status_info_ptr->read_bh_crc);
            }
            break;
        }
    }

    /*After Hard reset, when the FW is cleared,
     if plp_millenio_util_get_BH_uc_version is called,
     the BH Funciton plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info returns Error.
     To avoid that, do not call the plp_millenio_util_get_BH_uc_version if FW is not downloaded.*/
    if (status_info_ptr->result == true)
    {
        plp_millenio_util_get_BH_uc_version(phy_info_ptr,
                &(status_info_ptr->bh_uc_version_major),
                &(status_info_ptr->bh_uc_version_minor));
    }
    CAPI_LOG_INFO("_capi_get_firmware_status(version = %x, sub_ver = %x crc = 0x%x)\n",
                        status_info_ptr->version, status_info_ptr->sub_version, status_info_ptr->crc_check);

    return (RR_SUCCESS);
}

return_result_t plp_millenio_capi_set_broadcast(capi_phy_info_t* phy_info_ptr, capi_broadcast_intf_t* broadcast_inft_ptr) {

    capi_chip_info_t chip_info;
    uint32_t phy_num = 2;
    uint32_t i = 0;
    capi_phy_info_t local_phy_info;
    broadcast_enable_t broadcast_enable = broadcast_inft_ptr->enable;
    uint16_t rev_id;

    CAPI_LOG_FUNC("plp_millenio_capi_set_broadcast", phy_info_ptr);
    CAPI_LOG_INFO("broadcast_enable : %d\n", broadcast_enable);
    if (plp_millenio_util_get_package_id(phy_info_ptr) == 0x81724)
    {
        phy_num = 4;
    }

    memcpy((void *)&local_phy_info, phy_info_ptr, sizeof(capi_phy_info_t));
    phy_info_ptr->base_addr = 0x00;

    switch (broadcast_inft_ptr->bus)
    {
        case CAPI_ACCESS_MODE_MDIO:

            if (broadcast_enable == BROADCAST_ENABLE)
            {
                if (RR_SUCCESS == plp_millenio_capi_get_chip_info(phy_info_ptr, &chip_info))
                {
                    for (i = 0; i < phy_num; i++)
                    {
                        local_phy_info.base_addr = 0x00;
                        local_phy_info.phy_id = phy_info_ptr->phy_id + i;
                        hsip_wr_reg16_(&local_phy_info, 0x1F000B, 0x1);
                        plp_millenio_delay_ms(10);
                    }
                    return RR_SUCCESS;
                }
                else {
                    CAPI_LOG_ERROR("get chip info failed!\n");
                    return RR_ERROR;
                }
            }
            else if (broadcast_enable == BROADCAST_DISABLE)
            {
                if (RR_SUCCESS == plp_millenio_capi_get_chip_info(phy_info_ptr, &chip_info))
                {
                    for (i = 0; i < phy_num; i++) 
                    {
                        local_phy_info.base_addr = 0x00;
                        local_phy_info.phy_id = phy_info_ptr->phy_id + i;
                        hsip_wr_reg16_(&local_phy_info, 0x1F000B, 0x0);
                    }
                    return RR_SUCCESS;
                }
                else {
                    CAPI_LOG_ERROR("get chip info failed!\n");
                    return RR_ERROR;
                }
            }
            break; /* case CAPI_DOWNLOAD_MODE_MDIO_SRAM */

        case CAPI_ACCESS_MODE_I2C:

            if (broadcast_enable == BROADCAST_ENABLE)
            {
                local_phy_info.base_addr = MGT;
                hsip_wr_reg_(&local_phy_info, I2CS_I2C_ADDR, 0x51);

                local_phy_info.phy_id += 1;
                hsip_wr_reg_(&local_phy_info, I2CS_I2C_ADDR, 0x51);
            }
            else if (broadcast_enable == BROADCAST_DISABLE)
            {
                local_phy_info.base_addr = OCTAL_TOP_REGS;
                ERR_HSIP(rev_id = (uint16_t) hsip_rd_reg_(&local_phy_info, OTP_REV_ID_REG));

                local_phy_info.phy_id += 1;
                local_phy_info.base_addr = MGT;

                if (rev_id == 0xA0) {
                    /* reset MGT0 and MGT1 processors
                     * Force the register address to 0x50
                     * A0 will not see any effect since both MGT are at 0x50 address, A1 will release MGT1 (0x51) processor out of reset
                     * A0 will release both MGT0 (0x50) and MGT1 (0x50, also) processors out of reset. A1 will release MGT0 (0x50) out of reset */
                    hsip_wr_reg_(&local_phy_info, PCR_RST_CTR, 0x3);
                    hsip_wr_reg_(&local_phy_info, I2CS_I2C_ADDR, 0x50);
                    hsip_wr_reg_(&local_phy_info, PCR_RST_CTR, 0x2);
                    local_phy_info.phy_id = phy_info_ptr->phy_id;
                    hsip_wr_reg_(&local_phy_info, PCR_RST_CTR, 0x2);
                }
                else {
                    /* A1 and B0, this sets MGT0 to 0x50 and MGT1 is 0x51, since MGT1 can only become odd address */
                    hsip_wr_reg_(&local_phy_info, I2CS_I2C_ADDR, 0x50);
                }
                plp_millenio_delay_ms(1000);
            }
            break;

        default:
            break;
    }
    return (RR_SUCCESS);
}

broadcast_enable_t plp_millenio_capi_get_broadcast(capi_phy_info_t* phy_info_ptr) {

    CAPI_LOG_FUNC("plp_millenio_capi_get_broadcast", phy_info_ptr);

    phy_info_ptr->base_addr = 0x00;
    if (hsip_rd_reg16_(phy_info_ptr, 0x1F000B)){

        return BROADCAST_ENABLE;
    } 
    else {
        return BROADCAST_DISABLE;
    }
    
    return BROADCAST_DISABLE;
}


/**
* @brief    plp_millenio_capi_reset(capi_phy_info_t* phy_info_ptr, capi_reset_mode_t* reset_mode_ptr)
* @details  This API is used to reset the chip 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  reset_mode_ptr: this pointer carries the necessary information for reseting procedure
*                             defined by capi_reset_mode_t
* 
* @return     returns the  result of the called methode/function
*/
return_result_t plp_millenio_capi_reset(capi_phy_info_t* phy_info_ptr, capi_reset_mode_t* reset_mode_ptr)
{
    uint8_t i = 0;
    uint32_t pkg_id = 0;
    uint32_t phy_num = 0;
    uint32_t phy_id = 0;
    phy_info_t fw_phy;

    CAPI_LOG_FUNC("plp_millenio_capi_reset", phy_info_ptr);
    CAPI_LOG_INFO("reset mode : %s\n", plp_millenio_util_capi_reset_mode_str(*reset_mode_ptr));

    plp_millenio_util_memset(&fw_phy, 0, sizeof(phy_info_t));
    memcpy(&fw_phy, phy_info_ptr, sizeof(phy_info_t));
    fw_phy.base_addr = OCTAL_TOP_REGS;
    pkg_id = plp_millenio_util_get_package_id(&fw_phy);

    if(pkg_id==0x81724){
        phy_num = 4;
    }
    else {
        phy_num = 2;
    }

    phy_id = fw_phy.phy_id;
    /* boot_en_in pin is set */
    if (*reset_mode_ptr == CAPI_SOFT_RESET_MODE) {

        /* Set the bit gp_regs0_63_reg[0], named booten_in_sel to 1 to disable external boot from external SPI ROM.  */
        hsip_wr_field_(&fw_phy, GP0_FW_GP_REGS0_63_REG, BOOTEN_IN_SEL, 0x1);

      
        /* reset the MGT0/1/2/3 P0 */
       
        fw_phy.base_addr = MGT;
        for (i = 0; i < phy_num; i++){
            fw_phy.phy_id = phy_id + i;
            hsip_wr_reg_(&fw_phy, PCR_RST_CTR, 0x3);
        }



        fw_phy.base_addr = MGT;
        for (i = 0; i < phy_num; i++){
            fw_phy.phy_id = phy_id + i;
            hsip_wr_field_(&fw_phy, COM_REMAP, REMAP_EN, 0x0);
        }

        /* Asset the self-clear full chip reset: chip_soft_reset. */
        fw_phy.base_addr = OCTAL_TOP_REGS;       
        hsip_wr_field_(&fw_phy, GP0_FW_CHIP_GP_CNFG_REG , CHIP_SOFT_RESET, 0x1);


        /* Wait for 1us. */
        plp_millenio_delay_ms(1);

          /* reset the MGT0/1/2/3 P0 */
       
        fw_phy.base_addr = MGT;
        for (i = 0; i < phy_num; i++){
            fw_phy.phy_id = phy_id + i;
            hsip_wr_reg_(&fw_phy, PCR_RST_CTR, 0x3);
        }


        fw_phy.base_addr = MGT;
        for (i = 0; i < phy_num; i++){
            fw_phy.phy_id = phy_id + i;
            hsip_wr_field_(&fw_phy, COM_REMAP, REMAP_EN, 0x0);
        }



        /* Release the MGT0/1/2/3 P0 from reset to start booting from previously downloaded SRAM. */ /*? need to put M0 in reset ???*/
        fw_phy.base_addr = MGT;
        for (i = 0; i < phy_num; i++){
            fw_phy.phy_id = phy_id + i;
            hsip_wr_field_(&fw_phy, PCR_RST_CTR, M0P0_SRST_EN, 0x0);
        }

        /* Clear the bit gp_regs0_63_reg[0], named booten_in_sel to 0. */
        fw_phy.base_addr = OCTAL_TOP_REGS;     
        hsip_wr_field_(&fw_phy, GP0_FW_GP_REGS0_63_REG, BOOTEN_IN_SEL, 0x0);
        plp_millenio_delay_ms(200);
        hsip_wr_reg_(&fw_phy, CHIP_TOP_CHIP_SOFTRESET_BHCRC_REG, 0x600D);
    }
    /* boot_en_in pin is set */
    else 
    {  
          /* reset the MGT0/1/2/3 P0 */
        hsip_wr_field_(&fw_phy, GP0_FW_GP_REGS0_63_REG, BOOTEN_IN_SEL, 0x0);
        hsip_wr_reg_(&fw_phy, CHIP_TOP_CHIP_SOFTRESET_BHCRC_REG, 0x0);
        fw_phy.base_addr = MGT;
        for (i = 0; i < phy_num; i++){
            fw_phy.phy_id = phy_id + i;
            hsip_wr_reg_(&fw_phy, PCR_RST_CTR, 0x3);
        }


        fw_phy.base_addr = OCTAL_TOP_REGS;       
        /* Clear only GP_Reg0_1,2,4,25,26,27 registers not cleared by FW. Leave GP_reg0_3 as is since it is reserved for EPDM*/
        for (i = 0; i< 62; i++){
            if((i==1) || (i==2) || (i==4) || (i==25) || (i==26) || (i==27)) {
                hsip_wr_reg_(&fw_phy, (0x704 + (i << 2)),  0x0);
            }
        }

        /* Clear GP_Reg1_28.  */
        for (i = 28; i< 29; i++){            
            hsip_wr_reg_(&fw_phy, (0x800 + (i << 2)),  0x0);
        }


        fw_phy.base_addr = OCTAL_TOP_REGS;
        hsip_wr_field_(&fw_phy, GP0_FW_CHIP_GP_CNFG_REG , CHIP_SOFT_RESET, 0x1);
    
       plp_millenio_delay_ms(2000);
    }

    /* reset BH info table since hard reset will load BH uCode into RAM */
    plp_millenio_util_reset_bh_info_table(phy_info_ptr);
    
    return (RR_SUCCESS);
}


/**
* @brief    plp_millenio_capi_get_serboot_status(capi_phy_info_t* phy_info_ptr, capi_serboot_status_t* capi_serboot_status_ptr)
* @details  This API is get serboot status
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  reset_mode_ptr: 
* 
* @return     returns the  result of the serboot status
*/
return_result_t plp_millenio_capi_get_serboot_status(capi_phy_info_t* phy_info_ptr, capi_serboot_status_t* capi_serboot_status_ptr)
{
    uint32_t pkg_id =0;
    capi_phy_info_t local_phy_info;

    CAPI_LOG_FUNC("plp_millenio_capi_get_serboot_status", phy_info_ptr);

    plp_millenio_util_memset(&local_phy_info, 0, sizeof(capi_phy_info_t));
    memcpy(&local_phy_info, phy_info_ptr, sizeof(capi_phy_info_t));
    local_phy_info.base_addr = OCTAL_TOP_REGS;
    pkg_id = plp_millenio_util_get_package_id(&local_phy_info);

    if(pkg_id==0x81724) {
        local_phy_info.phy_id += 0x3;
    }
    else {
        local_phy_info.phy_id += 0x1;
    }
    local_phy_info.base_addr = MGT;
    ERR_HSIP(*capi_serboot_status_ptr = (capi_serboot_status_t) hsip_rd_field_(&local_phy_info, COM_STATUS, BOOT_EN_IN));
    return RR_SUCCESS;
}

#ifdef ENABLE_TRIVIAL
return_result_t set_command(uint8_t phy_id, uint8_t lane_id, uint16_t command)
{
    common_lane_command_reg_t common_lane_command_reg;
    common_lane_status_reg_t common_lane_status_reg;
    uint16_t try_counter = 0;
    return_result_t ret = RR_SUCCESS;

    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_top_pam(lane_id);

    common_lane_command_reg.words = 0;
    common_lane_command_reg.fields.command = command;
    common_lane_command_reg.fields.command_change = 0x1;

    hsip_wr_reg_(phy_info_ptr, COMMON_LANE_COMMAND_REG, common_lane_command_reg.words);

    do {
        plp_millenio_delay_ms(10);
        try_counter++;

        common_lane_status_reg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, COMMON_LANE_STATUS_REG);

        if (common_lane_status_reg.fields.command_accepted == 1) {
            if (common_lane_status_reg.fields.error_code) {
                ret = RR_ERROR;
            }
            break;
        }

    } while (try_counter < 200);

    common_lane_command_reg.fields.command_change = 0x0;

    hsip_wr_reg_(phy_info_ptr, COMMON_LANE_COMMAND_REG, common_lane_command_reg.words);

    if (try_counter >= 200) {
        ret = RR_ERROR;
    }
    try_counter = 0;
    do {
        plp_millenio_delay_ms(10);
        common_lane_status_reg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, COMMON_LANE_STATUS_REG);
        try_counter++;
        if (common_lane_status_reg.fields.command_accepted == 0) {
            if (common_lane_status_reg.fields.error_code)
                return RR_ERROR;
            else
                break;
        }
    } while (try_counter < 200);
    if (try_counter >= 200) {
        ret = RR_ERROR;
    }
    return (ret);
}

return_result_t plp_millenio_get_status_by_command(capi_phy_info_t* phy_info_ptr, uint8_t lane_id, uint16_t command, uint16_t* status)
{
    common_lane_command_reg_t common_lane_command_reg;
    common_lane_status_reg_t common_lane_status_reg;
    uint16_t try_counter = 0;
    return_result_t ret = RR_SUCCESS;

    phy_info_ptr->base_addr = plp_millenio_get_bbaddr_top_pam(lane_id);

    common_lane_command_reg.words = 0;
    common_lane_command_reg.fields.command = command;
    common_lane_command_reg.fields.command_change = 0x1;

    hsip_wr_reg_(phy_info_ptr, COMMON_LANE_COMMAND_REG, common_lane_command_reg.words);

    do {
        plp_millenio_delay_ms(1);
        try_counter++;
        common_lane_status_reg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, COMMON_LANE_STATUS_REG);
        if (common_lane_status_reg.fields.command_accepted == 1) {
            if (common_lane_status_reg.fields.error_code) {
                ret = RR_ERROR;
                *status = 0;
            }
            *status = common_lane_status_reg.words;
            break;
        }

    } while (try_counter < 2000);

    common_lane_command_reg.fields.command_change = 0x0;

    hsip_wr_reg_(phy_info_ptr, COMMON_LANE_COMMAND_REG, common_lane_command_reg.words);

    if (try_counter >= 2000) {
        ret = RR_ERROR;
    }

    try_counter = 0;
    do {
        plp_millenio_delay_ms(1);
        common_lane_status_reg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, COMMON_LANE_STATUS_REG);
        try_counter++;
        if (common_lane_status_reg.fields.command_accepted == 0) {
            if (common_lane_status_reg.fields.error_code)
                return RR_ERROR;
            else
                break;
        }
    } while (try_counter < 2000);

    if (try_counter >= 2000) {
        ret = RR_ERROR;
    }

    return (ret);
}
#endif
/**
* @brief       plp_millenio_capi_set_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr)
* @details     This API is used to set the polarity configuration 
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
return_result_t plp_millenio_capi_set_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr)
{
    return_result_t return_result = RR_SUCCESS;

    CAPI_LOG_FUNC("plp_millenio_capi_set_polarity", phy_info_ptr);
    CAPI_LOG_INFO("lane 0x%x direction %s polarity %s\n", phy_info_ptr->lane_mask,
        plp_millenio_util_capi_direction_str(polarity_info_ptr->direction),
        plp_millenio_util_capi_polarity_str(polarity_info_ptr->polarity));

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT || phy_info_ptr->core_ip == CORE_IP_ALL)
    {
        return_result = plp_millenio_client_set_polarity(phy_info_ptr, polarity_info_ptr);
    }
    if (phy_info_ptr->core_ip == CORE_IP_LW || phy_info_ptr->core_ip == CORE_IP_ALL) /*  LW and Both */
    {
        return_result = plp_millenio_lw_set_polarity(phy_info_ptr, polarity_info_ptr);
    }
    return (return_result);
}

/**
* @brief       plp_millenio_capi_get_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* config_info_ptr)
* @details       This API is used to get the configuration information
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
return_result_t plp_millenio_capi_get_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_polarity", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
    {
        return plp_millenio_client_get_polarity(phy_info_ptr, polarity_info_ptr);
    }    
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
    {
        return plp_millenio_lw_get_polarity(phy_info_ptr, polarity_info_ptr);
    }
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }
}

/**
* @brief      plp_millenio_capi_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
* @details    This API is used to turn, turn off and toggle the power switch
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  capi_phy_power_ptr: this pointer carries the necessary information to turn on and turn on the power switch
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_set_phy_power", phy_info_ptr);
    CAPI_LOG_INFO("rx : %s tx %s\n", plp_millenio_util_capi_switch_str(capi_phy_power_ptr->rx),
            plp_millenio_util_capi_switch_str(capi_phy_power_ptr->tx));

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
    {
        return plp_millenio_client_set_phy_power(phy_info_ptr, capi_phy_power_ptr);
    }   
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
    {
        return plp_millenio_lw_set_phy_power(phy_info_ptr, capi_phy_power_ptr);
    }
    else if(phy_info_ptr->core_ip == CORE_IP_ALL)
    {
        return plp_millenio_all_set_phy_power(phy_info_ptr, capi_phy_power_ptr);
    } else  {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }
}

/**
* @brief      plp_millenio_capi_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr);
* @details    This API is used to get the configuration information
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
return_result_t plp_millenio_capi_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_phy_power", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
    {
        return plp_millenio_client_get_phy_power(phy_info_ptr, capi_phy_power_ptr);
    }
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
    {
        return plp_millenio_lw_get_phy_power(phy_info_ptr, capi_phy_power_ptr);
    } else if(phy_info_ptr->core_ip == CORE_IP_ALL)
    {
        return plp_millenio_all_get_phy_power(phy_info_ptr, capi_phy_power_ptr);
    }
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }
}

/**
* @brief      plp_millenio_capi_set_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
* @details    This API is used to set the loopback mode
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
return_result_t plp_millenio_capi_set_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_set_loopback", phy_info_ptr);
    CAPI_LOG_INFO("loopback mode: %s enable: %d\n",
            plp_millenio_util_capi_loopback_mode_str(loopback_ptr->mode), loopback_ptr->enable);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_set_loopback(phy_info_ptr, loopback_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_set_loopback(phy_info_ptr, loopback_ptr);
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }
}

/**
 * @brief      plp_millenio_capi_get_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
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
return_result_t plp_millenio_capi_get_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_loopback", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_loopback(phy_info_ptr, loopback_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_loopback(phy_info_ptr, loopback_ptr);
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }
}


/**
* @brief      plp_millenio_capi_get_lane_cdr_lock_status (capi_phy_info_t* phy_info_ptr, uint8_t* lane_cdr_lock_status_ptr)
* @details    This API is used to get the lane cdr lock live status information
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
return_result_t plp_millenio_capi_get_lane_cdr_lock_status (capi_phy_info_t* phy_info_ptr, uint8_t* lane_cdr_lock_status_ptr)
{
    return_result_t ret_val;
    capi_lane_status_info_t lane_status_info;
    CAPI_LOG_FUNC("plp_millenio_capi_get_lane_cdr_lock_status", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
        ret_val = plp_millenio_client_get_cdr_lock_status(phy_info_ptr, lane_cdr_lock_status_ptr);
    } else if (phy_info_ptr->core_ip == CORE_IP_LW) {
        ret_val = plp_millenio_lw_get_lane_status_info(phy_info_ptr, &lane_status_info);
        if (ret_val == RR_SUCCESS)
            *(lane_cdr_lock_status_ptr) = lane_status_info.cdr_lock;
    } else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        ret_val = (RR_ERROR_WRONG_INPUT_VALUE);
    }

    return ret_val;
}


/**
* @brief      plp_millenio_capi_get_lane_status_info(capi_phy_info_t* phy_info_ptr, capi_lane_status_info_t* lane_status_info_ptr)
* @details    This API is used to get the lane status information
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
return_result_t plp_millenio_capi_get_lane_status_info(capi_phy_info_t* phy_info_ptr, capi_lane_status_info_t* lane_status_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_lane_status_info", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_lane_status_info(phy_info_ptr, lane_status_info_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_lane_status_info(phy_info_ptr, lane_status_info_ptr);
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }
}

/**
* @brief      plp_millenio_capi_get_pmd_info(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
* @details    This API is used to get the PMD information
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
return_result_t plp_millenio_capi_get_pmd_info(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_pmd_info", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_pmd_info(phy_info_ptr, pmd_info_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_pmd_info(phy_info_ptr, pmd_info_ptr);
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }
}

/**
* @brief      plp_millenio_capi_read_register(capi_phy_info_t* phy_info_ptr, capi_reg_info_t* reg_info_ptr)
* @details    This API is used to read register/s
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]     phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in/out] reg_info_ptr: when calling, give the 32 bit reg_address element defined in  the capi_reg_info_t
and return content element defined in  the capi_reg_info_t
* 
* @return     returns the result of the called methode/function
*/
return_result_t plp_millenio_capi_read_register(capi_phy_info_t* phy_info_ptr, capi_reg_info_t* reg_info_ptr)
{
    return_result_t ret_code   = RR_ERROR_WRONG_INPUT_VALUE;
    uint8_t         lane_index = 0;
    uint16_t        max_lanes  = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy;

    CAPI_LOG_FUNC("plp_millenio_capi_read_register", phy_info_ptr);
    CAPI_LOG_INFO("register addr: 0x%x\n", reg_info_ptr->reg_address);

    /* If lane_mask is not set, read the register with given phy_id (general reg) */
    if (phy_info_ptr->lane_mask == 0)
    {
        phy_info_ptr->base_addr = 0x0;
        ERR_HSIP(reg_info_ptr->content  = hsip_rd_reg_(phy_info_ptr, reg_info_ptr->reg_address));
        ret_code = RR_SUCCESS;
    }
    else
    {
        memcpy((void *)&fw_phy, phy_info_ptr, sizeof(phy_info_t));
        for (lane_index = 0; lane_index < max_lanes; lane_index++) {
            if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
                uint8_t prtad = plp_millenio_capi_util_get_prtad(phy_info_ptr, phy_info_ptr->core_ip, lane_index);

                /* initialize base address to 0 and update phy_id */
                fw_phy.base_addr       = 0x00;
                fw_phy.phy_id          = phy_info_ptr->phy_id + prtad;
                ERR_HSIP(reg_info_ptr->content  = hsip_rd_reg_(&fw_phy, reg_info_ptr->reg_address));
                ret_code = RR_SUCCESS;
                break;
            }
        }
    }
    return (ret_code);
}

/**
* @brief      plp_millenio_capi_write_register(capi_phy_info_t* phy_info_ptr, capi_reg_info_t* reg_info_ptr)
* @details    This API is used to read register/s
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  reg_info_ptr: this pointer contains the information to write to the register
*                              give the 32 bit reg_address element defined in  the capi_reg_info_t
*                              and register value, content element defined in  the capi_reg_info_t
* 
* @return     returns the result of the called methode/function
*/
return_result_t plp_millenio_capi_write_register(capi_phy_info_t* phy_info_ptr, capi_reg_info_t* reg_info_ptr)
{
    return_result_t ret_code   = RR_ERROR_WRONG_INPUT_VALUE;
    uint8_t         lane_index = 0;
    uint16_t        max_lanes  = MAX_LANES(phy_info_ptr);
    phy_info_t      fw_phy;

    CAPI_LOG_FUNC("plp_millenio_capi_write_register", phy_info_ptr);
    CAPI_LOG_INFO("register addr: 0x%x value 0x%x\n",
            reg_info_ptr->reg_address, reg_info_ptr->content);

    /* If lane_mask is not provided, write to the register with given phy_id (general reg) */
    if (phy_info_ptr->lane_mask == 0)
    {
        phy_info_ptr->base_addr = 0x0;
        hsip_wr_reg_(phy_info_ptr, reg_info_ptr->reg_address, reg_info_ptr->content);
        ret_code = RR_SUCCESS;
    }
    else
    {
        memcpy((void *)&fw_phy, phy_info_ptr, sizeof(phy_info_t));
        for (lane_index = 0; lane_index < max_lanes; lane_index++) {
            if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
                uint8_t prtad = plp_millenio_capi_util_get_prtad(phy_info_ptr, phy_info_ptr->core_ip, lane_index);

                /* initialize base address to 0 and update phy_id */
                fw_phy.base_addr = 0x00;
                fw_phy.phy_id    = phy_info_ptr->phy_id + prtad;
                hsip_wr_reg_(&fw_phy, reg_info_ptr->reg_address, reg_info_ptr->content);
                ret_code = RR_SUCCESS;
                break;
            }
        }
    }
    return (ret_code);
}

/**
* @brief      plp_millenio_capi_status_dump(capi_phy_info_t* phy_info_ptr, capi_dump_info_t* dump_info_ptr)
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
return_result_t plp_millenio_capi_status_dump(capi_phy_info_t* phy_info_ptr, capi_dump_info_t* dump_info_ptr)
{
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);
    chip_top_chip_temp_reading_reg_t chip_top_chip_temp_reading_reg;
    chip_top_chip_volt_reading_reg_t chip_top_chip_volt_reading_reg;

    CAPI_LOG_FUNC("plp_millenio_capi_status_dump", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
        return plp_millenio_client_status_dump(phy_info_ptr, dump_info_ptr);
    }
    else if (phy_info_ptr->core_ip == CORE_IP_ALL) {
        for (lane_index = 0; lane_index < max_lanes; lane_index++) {
            if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_top_pam(lane_index);
                PRINT_ERR_RETURN((" LANE:%d func_mode:%d\n", lane_index, hsip_rd_field_(phy_info_ptr, COMMON_LANE_MODE_REG, FUNCTION_MODE)));
                PRINT_ERR_RETURN((" LANE:%d rate:%d\n", lane_index, hsip_rd_field_(phy_info_ptr, COMMON_LANE_MODE_REG, RATE_MODE)));
                PRINT_ERR_RETURN((" LANE:%d fec_mode :%d\n", lane_index, hsip_rd_field_(phy_info_ptr, COMMON_LANE_MODE_REG, FEC_MODE)));
            }
        }
        phy_info_ptr->base_addr = BLACKHAWK_COM;
        PRINT_ERR_RETURN(("Ref clock: valid: %d, value:%d \n",
            hsip_rd_field_(phy_info_ptr, CHIP_TOP_CHIP_REFCLK_CONFIG_REG, REF_CLK_VALID),
            hsip_rd_field_(phy_info_ptr, CHIP_TOP_CHIP_REFCLK_CONFIG_REG, REF_CLK_FREQ_SELECT)));

        ERR_HSIP(chip_top_chip_temp_reading_reg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, CHIP_TOP_CHIP_TEMP_READING_REG));
        PRINT_ERR_RETURN(("Temperature: valid: %d, value:%d degree C \n",
                chip_top_chip_temp_reading_reg.fields.temp_reading_valid,
                chip_top_chip_temp_reading_reg.fields.temp_reading));

        ERR_HSIP(chip_top_chip_volt_reading_reg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, CHIP_TOP_CHIP_VOLT_READING_REG));
        PRINT_ERR_RETURN(("Voltage: valid: %d, value:%d mV \n",
                chip_top_chip_volt_reading_reg.fields.voltage_reading_valid,
                chip_top_chip_volt_reading_reg.fields.volatge_reading));

        return RR_SUCCESS;
    }
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }
}

/**
* @brief      plp_millenio_capi_set_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  tx_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_set_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_set_tx_info", phy_info_ptr);
    CAPI_LOG_TX_INFO(tx_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_set_tx_info(phy_info_ptr, tx_info_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_set_tx_info(phy_info_ptr, tx_info_ptr);
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }
}

/**
* @brief      plp_millenio_capi_get_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] tx_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_get_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_tx_info", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_tx_info(phy_info_ptr, tx_info_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_tx_info(phy_info_ptr, tx_info_ptr);
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);    
    }
}

/**
* @brief      plp_millenio_capi_set_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  rx_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_set_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr)
{
    uint8_t lane_index;
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    CAPI_LOG_FUNC("plp_millenio_capi_set_rx_info", phy_info_ptr);
    CAPI_LOG_RX_INFO(rx_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
                CAPI_LOG_ERROR("Feature not supported on CLIENT side\n");
                return (RR_ERROR_FEATURE_NOT_SUPPORTED);
            } 
        }
    }

    if (phy_info_ptr->core_ip == CORE_IP_LW)  {
        return_result =  plp_millenio_lw_set_rx_info(phy_info_ptr, rx_info_ptr);
        return return_result;
    }

    return (return_result);
}

static void plp_millenio_initialize_rx_info(capi_rx_info_t* rx_info_ptr)
{
    uint8_t idx;

    rx_info_ptr->vga.enable = 0;
    for(idx=0; idx<CAPI_NUM_DFE_TAPS; idx++)
        rx_info_ptr->dfe[idx].enable = 0;
    rx_info_ptr->peaking_filter.enable = 0;
    rx_info_ptr->low_freq_peaking_filter.enable = 0;
    rx_info_ptr->high_freq_peaking_filter.enable = 0;
    rx_info_ptr->ffe1.enable = 0;
    rx_info_ptr->ffe2.enable = 0;
    
    rx_info_ptr->dc_wander_mu.enable = 0;
    rx_info_ptr->gain_boost.enable = 0;
    rx_info_ptr->nldet_en.enable = 0;
    rx_info_ptr->phase_auto_tune_en.enable = 0;
    rx_info_ptr->los_th_idx.enable = 0;
    rx_info_ptr->inlos_th_idx.enable = 0;
    rx_info_ptr->outlos_th_idx.enable = 0;
    rx_info_ptr->elos_ignore.enable = 0;
    rx_info_ptr->oplos_ignore.enable = 0;   
    rx_info_ptr->dynamic_phase_auto_tune_en.enable = 0;
    rx_info_ptr->max_phase_bias_th.enable = 0;
    rx_info_ptr->min_phase_bias_th.enable = 0;

    rx_info_ptr->exslicer.enable = 0;
    rx_info_ptr->kf.enable = 0;
    rx_info_ptr->kp.enable = 0;
    rx_info_ptr->kf_tracking.enable = 0;
    rx_info_ptr->kp_tracking.enable = 0;
    rx_info_ptr->kp_hlf_stp.enable = 0;
    rx_info_ptr->kp_tracking_hlf_stp.enable = 0;
    rx_info_ptr->rx_graycode.enable = 0;
    rx_info_ptr->enable_cu_pam_kp_sweep.enable = 0;
    rx_info_ptr->ffe2_en.enable = 0;
    rx_info_ptr->dpam_pf_init_sweep_en.enable = 0;
    rx_info_ptr->analog_rx_bw.enable = 0;
}
/**
* @brief      plp_millenio_capi_get_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] rx_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_get_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_rx_info", phy_info_ptr);

    plp_millenio_initialize_rx_info(rx_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_rx_info(phy_info_ptr, rx_info_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_rx_info(phy_info_ptr, rx_info_ptr);
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);  
    }
}

/**
* @brief      plp_millenio_capi_get_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  lane_ctrl_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_get_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_lane_ctrl_info", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_lane_ctrl_info(phy_info_ptr, lane_ctrl_info_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_lane_ctrl_info(phy_info_ptr, lane_ctrl_info_ptr);
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);  
    }
}

/**
* @brief      plp_millenio_capi_set_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] lane_ctrl_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_set_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_set_lane_ctrl_info", phy_info_ptr);
    CAPI_LOG_LANE_CTRL_INFO(lane_ctrl_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_set_lane_ctrl_info(phy_info_ptr, lane_ctrl_info_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_set_lane_ctrl_info(phy_info_ptr, lane_ctrl_info_ptr);
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);  
    }
}

/**
* @brief      plp_millenio_capi_set_fec_info(capi_phy_info_t* phy_info_ptr, capi_fec_info_t* fec_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  fec_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_set_fec_info(capi_phy_info_t* phy_info_ptr, capi_fec_lane_config_t* capi_fec_lane_config_ptr)
{
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    CAPI_LOG_ERROR("Feature not supported!!!\n");

    return (return_result);
}

/**
* @brief      plp_millenio_capi_set_fec_config(capi_phy_info_t* phy_info_ptr, capi_fec_info_t* fec_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  fec_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/

return_result_t plp_millenio_capi_set_fec_config(capi_phy_info_t* phy_info_ptr, capi_fec_lane_config_t* capi_fec_lane_config_ptr)
{
    return plp_millenio_capi_set_fec_info(phy_info_ptr, capi_fec_lane_config_ptr);
}

/**
* @brief      plp_millenio_capi_get_fec_config(capi_phy_info_t* phy_info_ptr, capi_fec_lane_config_t* capi_fec_lane_config_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] capi_fec_lane_config_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_get_fec_config(capi_phy_info_t* phy_info_ptr, capi_fec_lane_config_t* capi_fec_lane_config_ptr)
{
    CAPI_LOG_ERROR("Feature not supported!!!\n");
    return(RR_ERROR_FEATURE_NOT_SUPPORTED);
}

/**
* @brief      plp_millenio_capi_init_fec_mon(capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr, boolean enable)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  fec_info_ptr: this parameter 
* @param[in]  enable: enable (1) or disable (0) for fec monitoring
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_init_fec_mon (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr, boolean enable)
{
    return_result_t ret_val = RR_SUCCESS;
    capi_config_info_t config_info;
    capi_port_entry_t *port_ptr;
    capi_port_entry_t port;

    if (phy_info_ptr->lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \n", phy_info_ptr->lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    
    if ((capi_fec_dump_status_ptr->fec_mode != CAPI_FEC_LINE) && (capi_fec_dump_status_ptr->fec_mode != CAPI_FEC_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \n", capi_fec_dump_status_ptr->fec_mode);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
        config_info.line_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
        config_info.host_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }

    if((ret_val = plp_millenio_capi_get_config(phy_info_ptr, &config_info)) != RR_SUCCESS){
        return ret_val;
    }
    capi_fec_dump_status_ptr->func_mode = config_info.func_mode;
    
    if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
        capi_fec_dump_status_ptr->fec_type  = config_info.line_lane.fec_type;
    } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
        capi_fec_dump_status_ptr->fec_type  = config_info.host_lane.fec_type;
    }

    if ((capi_fec_dump_status_ptr->fec_type != CAPI_FEC_TYPE_RS528) && (capi_fec_dump_status_ptr->fec_type != CAPI_FEC_TYPE_RS544) && (capi_fec_dump_status_ptr->fec_type != CAPI_FEC_TYPE_RS544_BRLNT)) {
        CAPI_LOG_ERROR("Feature Not Supported since no FEC protocol. %d \n", capi_fec_dump_status_ptr->fec_type);
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }

    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port)!=PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input parameter to get multi port entries.\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }
    port_ptr = &port;

    if (enable)
        ret_val = plp_millenio_kp4_fec_stat_init (phy_info_ptr, capi_fec_dump_status_ptr, port_ptr, config_info.func_mode);
    else 
        ret_val = plp_millenio_kp4_fec_stat_deinit (phy_info_ptr, capi_fec_dump_status_ptr, port_ptr, config_info.func_mode);

    return ret_val; 
}

/**
* @brief      plp_millenio_capi_clear_fec_mon (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr)
* @details    This API is used to clear FEC BRCM counters 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  fec_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_clear_fec_mon (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr)
{
    return_result_t ret_val = RR_SUCCESS;
    capi_config_info_t config_info;
    capi_port_entry_t *port_ptr;
     capi_port_entry_t port;
    if (phy_info_ptr->lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \n", phy_info_ptr->lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    
    if ((capi_fec_dump_status_ptr->fec_mode != CAPI_FEC_LINE) && (capi_fec_dump_status_ptr->fec_mode != CAPI_FEC_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \n", capi_fec_dump_status_ptr->fec_mode);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
        config_info.line_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
        config_info.host_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }

    if((ret_val = plp_millenio_capi_get_config(phy_info_ptr, &config_info)) != RR_SUCCESS){
        return ret_val;
    }
    capi_fec_dump_status_ptr->func_mode = config_info.func_mode;

    if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
        capi_fec_dump_status_ptr->fec_type  = config_info.line_lane.fec_type;
    } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
        capi_fec_dump_status_ptr->fec_type  = config_info.host_lane.fec_type;
    }

    if ((capi_fec_dump_status_ptr->fec_type != CAPI_FEC_TYPE_RS528) && (capi_fec_dump_status_ptr->fec_type != CAPI_FEC_TYPE_RS544) && (capi_fec_dump_status_ptr->fec_type != CAPI_FEC_TYPE_RS544_BRLNT)) {
        CAPI_LOG_ERROR("Feature Not Supported since no FEC protocol. %d \n", capi_fec_dump_status_ptr->fec_type);
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }

    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port)!=PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input parameter to get multi port entries.\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }
    port_ptr = &port;

    ret_val = plp_millenio_kp4_fec_stat_clear (phy_info_ptr, capi_fec_dump_status_ptr, port_ptr, config_info.func_mode);

    return ret_val; 
}

/**
* @brief      plp_millenio_capi_get_fec_info(capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] fec_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_get_fec_info(capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr)
{
    return_result_t ret_val = RR_SUCCESS;
    capi_config_info_t config_info;
    capi_port_entry_t *port_ptr;
    capi_port_entry_t port;
    capi_phy_info_t capi_phy;
    rstb_ctrl_t pwrdn = RSTB_DEASSERT;

    if (phy_info_ptr->lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \n", phy_info_ptr->lane_mask);
        return RR_ERROR_INITIALIZATION;
    }

    if ((capi_fec_dump_status_ptr->fec_mode != CAPI_FEC_LINE) && (capi_fec_dump_status_ptr->fec_mode != CAPI_FEC_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \n", capi_fec_dump_status_ptr->fec_mode);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memcpy((void*)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
        config_info.line_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) {
        config_info.host_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }

    if((ret_val = plp_millenio_capi_get_config(phy_info_ptr, &config_info)) != RR_SUCCESS){
        return ret_val;
    }
    capi_fec_dump_status_ptr->func_mode = config_info.func_mode;

    capi_phy.base_addr = OCTAL_TOP_REGS;
    if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_LINE) {
        capi_fec_dump_status_ptr->fec_type  = config_info.line_lane.fec_type;
        ERR_FUNC ( plp_millenio_capi_rst_igr_fec_dec_drstb_ln_cfg_get ((&capi_phy), config_info.line_lane.lane_mask, &pwrdn) );
    } else { /* if (capi_fec_dump_status_ptr->fec_mode == CAPI_FEC_CLIENT) */
        capi_fec_dump_status_ptr->fec_type  = config_info.host_lane.fec_type;
        ERR_FUNC ( plp_millenio_capi_rst_egr_fec_dec_drstb_ln_cfg_get ((&capi_phy), config_info.host_lane.lane_mask, &pwrdn) );
    }

    if ((capi_fec_dump_status_ptr->fec_type != CAPI_FEC_TYPE_RS528) && (capi_fec_dump_status_ptr->fec_type != CAPI_FEC_TYPE_RS544) && (capi_fec_dump_status_ptr->fec_type != CAPI_FEC_TYPE_RS544_BRLNT)) {
        CAPI_LOG_ERROR("Feature Not Supported since no FEC protocol. %d \n", capi_fec_dump_status_ptr->fec_type);
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }

    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port)!=PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input parameter to get multi port entries.\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }
    port_ptr = &port;

    ret_val = plp_millenio_kp4_get_fec_info (phy_info_ptr, capi_fec_dump_status_ptr, port_ptr, ((pwrdn==RSTB_ASSERT)?0x1:0x0));

    return ret_val; 
}

/**
* @brief      plp_millenio_capi_get_core_info(capi_phy_info_t* phy_info_ptr, capi_core_info_t* core_info_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  core_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_get_core_info(capi_phy_info_t* phy_info_ptr, capi_core_info_t* core_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_core_info", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_core_info(phy_info_ptr, core_info_ptr);
    else {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);  
    }
}

/**
 * @brief      plp_millenio_capi_get_pcs_info(capi_phy_info_t* phy_info_ptr, capi_pcs_dump_status_t* capi_pcs_dump_status_ptr)
 * @details    This API is used to get PCS status dump
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  capi_pcs_dump_status_ptr: PCS status dump
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_get_pcs_info(capi_phy_info_t* phy_info_ptr, capi_pcs_dump_status_t* capi_pcs_dump_status_ptr)
{
    return_result_t ret_val = RR_SUCCESS;
    capi_config_info_t config_info;
    capi_port_entry_t *port_ptr;
     capi_port_entry_t port;
    if (phy_info_ptr->lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \n", phy_info_ptr->lane_mask);
        return RR_ERROR_INITIALIZATION;
    }
    if ((capi_pcs_dump_status_ptr->pcs_mode != CAPI_PCS_LINE) && (capi_pcs_dump_status_ptr->pcs_mode != CAPI_PCS_CLIENT)) {
        CAPI_LOG_ERROR("Wrong input for side. %d \n", capi_pcs_dump_status_ptr->pcs_mode);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
    if (capi_pcs_dump_status_ptr->pcs_mode == CAPI_PCS_LINE) {
        config_info.line_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using line-side lane_mask for identifying PORT */
    } else if (capi_pcs_dump_status_ptr->pcs_mode == CAPI_PCS_CLIENT) {
        config_info.host_lane.lane_mask = phy_info_ptr->lane_mask;   /* Using host-side lane_mask for identifying PORT */
    }

    if((ret_val = plp_millenio_capi_get_config(phy_info_ptr, &config_info)) != RR_SUCCESS){
        return ret_val;
    }
    capi_pcs_dump_status_ptr->func_mode = config_info.func_mode;

    if (capi_pcs_dump_status_ptr->fec_type != CAPI_FEC_TYPE_PCS) {
        CAPI_LOG_ERROR("Feature Not Supported since no PCS protocol. %d \n", capi_pcs_dump_status_ptr->fec_type);
        return RR_ERROR_FEATURE_NOT_SUPPORTED;
    }

    if(plp_millenio_capi_get_port_entry_from_capi(&config_info, &port) != PORT_MATCH_FOUND)
    {
        CAPI_LOG_ERROR("Wrong input parameter to get multi port entries.\n");
        return RR_ERROR_WRONG_INPUT_VALUE;
    }
    port_ptr = &port;

    ret_val = plp_millenio_pcs_get_pcsrx_info (phy_info_ptr, capi_pcs_dump_status_ptr, port_ptr, config_info.func_mode);

    return ret_val; 
}

/**
* @brief      plp_millenio_capi_set_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  core_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_set_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr)
{
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
        CAPI_LOG_ERROR("Feature not supported!!!\n");
        return (RR_ERROR_FEATURE_NOT_SUPPORTED); /*It's not allow in Millenio to change vco by itself. Has to go through mode_config*/
    } else {
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }
}

/**
* @brief      plp_millenio_capi_get_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] core_config_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_get_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_fw_core_config", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_fw_core_config(phy_info_ptr, core_config_ptr);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);  
}

/**
* @brief      plp_millenio_capi_set_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
* @details    This API is used to 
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
return_result_t plp_millenio_capi_set_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_set_fw_lane_config", phy_info_ptr);
    CAPI_LOG_FW_LANE_CONFIG(lane_config_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_set_fw_lane_config(phy_info_ptr, lane_config_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_set_fw_lane_config(phy_info_ptr, lane_config_ptr);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);  
}

/**
* @brief      plp_millenio_capi_get_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
* @details    This API is used to 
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
return_result_t plp_millenio_capi_get_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_fw_lane_config", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_fw_lane_config(phy_info_ptr, lane_config_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_fw_lane_config(phy_info_ptr, lane_config_ptr);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);  
}

/**
* @brief      plp_millenio_capi_set_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t*  cmd_inf_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  cmd_inf_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_set_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t* cmd_inf_ptr)
{
    return_result_t return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
    uint32_t reg_lpmode_pol, reg_optlpmode;

    CAPI_LOG_FUNC("plp_millenio_capi_set_command_info", phy_info_ptr);
    CAPI_LOG_COMMAND_INFO(cmd_inf_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_set_command_info(phy_info_ptr, cmd_inf_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_set_command_info(phy_info_ptr, cmd_inf_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_ALL && cmd_inf_ptr->command == COMMAND_TYPE_LPM_MODE ) {
        if(cmd_inf_ptr->type.lpm.off_on == CAPI_SWITCH_OFF || cmd_inf_ptr->type.lpm.off_on == CAPI_SWITCH_ON)
        {
            uint8_t port_st_phy =0;
            uint32_t pkg_id;
            capi_phy_info_t capi_phy_status = *phy_info_ptr;
            
            capi_phy_status.base_addr = OCTAL_TOP_REGS;
            pkg_id = plp_millenio_util_get_package_id(&capi_phy_status);
            if(pkg_id==0x81724) {
                port_st_phy = 2;
            } else {
                port_st_phy = 1;
            }


            capi_phy_status.base_addr = BLACKHAWK_COM;
            capi_phy_status.phy_id = phy_info_ptr->phy_id + port_st_phy;
            hsip_wr_field_(&capi_phy_status, CHIP_TOP_CHIP_OPT_CONFIG, MAN_LPMODE_EN, 0);
            /*if command is different from the current LPM status, then swap the LPM polarity to change LPM status*/
            ERR_HSIP(reg_optlpmode = hsip_rd_field_(&capi_phy_status, CHIP_TOP_PMD_STATUS_REGISTER, OPTLPMODE));
            if (reg_optlpmode != cmd_inf_ptr->type.lpm.off_on) {
                ERR_HSIP(reg_lpmode_pol = hsip_rd_field_(&capi_phy_status, CHIP_TOP_CHIP_OPT_CONFIG, LPMODE_POLARITY));
                hsip_wr_field_(&capi_phy_status, CHIP_TOP_CHIP_OPT_CONFIG, LPMODE_POLARITY, !reg_lpmode_pol);
                if(cmd_inf_ptr->type.lpm.off_on){
                    uint16_t lpm_status;
                    while(1){
                        capi_phy_status.base_addr = OCTAL_TOP_REGS;
                        capi_phy_status.phy_id = phy_info_ptr->phy_id;
                        ERR_HSIP(lpm_status = (uint16_t)hsip_rd_reg_(&capi_phy_status, OCW_CHIP_LPM_FW_REG));
                        if(((cmd_inf_ptr->type.lpm.off_on) && (lpm_status == 1)) || 
                           ((!cmd_inf_ptr->type.lpm.off_on) && (lpm_status == 0))) {
                           break;
                        } else {
                            plp_millenio_delay_ms(100);
                        }
                    }
                }
            }
            return_result =RR_SUCCESS;
        }
        else
            return_result = RR_ERROR_WRONG_INPUT_VALUE;
    }
    return (return_result);
}

/**
* @brief      plp_millenio_capi_get_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t*  cmd_inf_ptr)
* @details    This API is used to 
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  cmd_inf_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_get_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t* cmd_inf_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_command_info", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_command_info(phy_info_ptr, cmd_inf_ptr);    
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_command_info(phy_info_ptr, cmd_inf_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_ALL && cmd_inf_ptr->command == COMMAND_TYPE_LPM_MODE ) {
            uint8_t port_st_phy =0;
            uint32_t pkg_id;
            capi_phy_info_t capi_phy_status = *phy_info_ptr;
            

            pkg_id = plp_millenio_util_get_package_id(&capi_phy_status);
            if(pkg_id==0x81724) {
                port_st_phy = 2;
            } else {
                port_st_phy = 1;
            }


            capi_phy_status.base_addr = BLACKHAWK_COM;
            capi_phy_status.phy_id = phy_info_ptr->phy_id + port_st_phy;
        ERR_HSIP(cmd_inf_ptr->type.lpm.off_on = (capi_switch_t)hsip_rd_field_(&capi_phy_status, CHIP_TOP_PMD_STATUS_REGISTER, OPTLPMODE));
        return RR_SUCCESS;
    }
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);  
}

/**
* @brief      plp_millenio_capi_prbs_init_tx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
* @details    This API is used to start PRBS alignment Tx
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  prbs_info_ptr: this pointer contain PRBS type information
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_prbs_init_tx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;    
    uint8_t lane_index;    
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    CAPI_LOG_FUNC("plp_millenio_capi_prbs_init_tx", phy_info_ptr);
    CAPI_LOG_PRBS_INFO(prbs_info_ptr);

    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_KP4_KR4_FEC_DEC) {
                return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
            }            
        }
    }
    return return_result;
}

/**
* @brief      plp_millenio_capi_prbs_init_rx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
* @details    This API is used to start PRBS alignment Rx
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  prbs_info_ptr: this pointer contain PRBS type information
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_prbs_init_rx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;    
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    CAPI_LOG_FUNC("plp_millenio_capi_prbs_init_rx", phy_info_ptr);
    CAPI_LOG_PRBS_INFO(prbs_info_ptr);
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_KP4_KR4_FEC_DEC) {
                return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
            }
        }
    }
    return return_result;
}

return_result_t plp_millenio_capi_prbs_align_tx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;    
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    CAPI_LOG_FUNC("plp_millenio_capi_prbs_align_tx", phy_info_ptr);
    CAPI_LOG_PRBS_INFO(prbs_info_ptr);
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_KP4_KR4_FEC_DEC) {
                return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
            }            
        }
    }
    return return_result;
}

/**
* @brief      plp_millenio_capi_prbs_align_rx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
* @details    This API is used to start PRBS alignment Rx
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  prbs_info_ptr: this pointer contain PRBS type information
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_prbs_align_rx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;    
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    CAPI_LOG_FUNC("plp_millenio_capi_prbs_align_rx", phy_info_ptr);
    CAPI_LOG_PRBS_INFO(prbs_info_ptr);
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if (phy_info_ptr->lane_mask & (0x01 << lane_index)) {
            if (phy_info_ptr->core_ip == CORE_IP_KP4_KR4_FEC_DEC) {
                return_result = RR_ERROR_FEATURE_NOT_SUPPORTED;
            }            
        }
    }
    return return_result;
}


/**
* @brief      plp_millenio_capi_set_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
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
return_result_t plp_millenio_capi_set_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_set_prbs_config", phy_info_ptr);
    CAPI_LOG_PRBS_INFO(prbs_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
        return plp_millenio_client_set_prbs_config(phy_info_ptr, prbs_info_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_set_prbs_config(phy_info_ptr, prbs_info_ptr);

    return (RR_ERROR_FEATURE_NOT_SUPPORTED);
}

/**
* @brief      plp_millenio_capi_get_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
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
return_result_t plp_millenio_capi_get_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_prbs_config", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
        return plp_millenio_client_get_prbs_config(phy_info_ptr, prbs_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_prbs_config(phy_info_ptr, prbs_info_ptr);

    return (RR_ERROR_FEATURE_NOT_SUPPORTED);
}


/**
* @brief      plp_millenio_capi_set_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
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
return_result_t plp_millenio_capi_set_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_set_prbs_enable", phy_info_ptr);
    CAPI_LOG_PRBS_INFO(prbs_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
        return plp_millenio_client_set_prbs_enable(phy_info_ptr, prbs_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_set_prbs_enable(phy_info_ptr, prbs_info_ptr);

    return (RR_ERROR_FEATURE_NOT_SUPPORTED);
}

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
return_result_t plp_millenio_capi_get_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_prbs_enable", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
        return plp_millenio_capi_client_get_prbs_enable(phy_info_ptr, prbs_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_prbs_enable(phy_info_ptr, prbs_info_ptr);

    return (RR_ERROR_FEATURE_NOT_SUPPORTED);
}

/**
* @brief      plp_millenio_capi_get_prbs_status(capi_phy_info_t*    phy_info_ptr,
*                                 capi_prbs_status_t* prbs_st_ptr)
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
return_result_t plp_millenio_capi_get_prbs_status(capi_phy_info_t* phy_info_ptr,
    capi_prbs_status_t* prbs_st_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_prbs_status", phy_info_ptr);
    prbs_st_ptr->lock = 1;
    prbs_st_ptr->lock_loss = 0;
    prbs_st_ptr->err.ml_err.lsb_err = 0;
    prbs_st_ptr->err.ml_err.msb_err = 0;
    /*lw_msb_ecnt = 0;
    lw_lsb_ecnt = 0;*/
    prbs_st_ptr->err.s_err = 0;

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
        return plp_millenio_client_get_prbs_status(phy_info_ptr, prbs_st_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_prbs_status(phy_info_ptr, prbs_st_ptr);

    return (RR_ERROR_FEATURE_NOT_SUPPORTED);
}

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
return_result_t plp_millenio_capi_clear_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_type_t ptype)
{
    CAPI_LOG_FUNC("plp_millenio_capi_clear_prbs_status", phy_info_ptr);
    CAPI_LOG_INFO("ptype : %s\n", plp_millenio_util_capi_prbs_type_str(ptype));
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
        return plp_millenio_capi_client_clear_prbs_status(phy_info_ptr, ptype);

    if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_clear_prbs_status(phy_info_ptr, ptype);

    return (RR_ERROR_FEATURE_NOT_SUPPORTED);
}

#ifdef ENABLE_BH
/**
* @brief      plp_millenio_capi_eyescan(capi_phy_info_t* phy_info_ptr, capi_eyescan_info_t* eyescan_info_ptr)
* @details    This API is used to get eye diagram
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  ptype: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_eyescan(capi_phy_info_t* phy_info_ptr, capi_eyescan_info_t* eyescan_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_eyescan", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
        return plp_millenio_client_eyescan(phy_info_ptr, eyescan_info_ptr);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);
}

return_result_t plp_millenio_capi_eye_margin_proj(capi_phy_info_t* phy_info_ptr, capi_eye_margin_proj_info_t *eye_proj_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_eye_margin_proj", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
        return plp_millenio_client_eye_margin_proj(phy_info_ptr, eye_proj_info_ptr);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);
}

/**
* @brief      plp_millenio_capi_get_core_diagnostics(capi_phy_info_t* phy_info_ptr, capi_core_diagnostics_t* capi_core_diag_ptr)
* @details    This API is used to clear the PRBS  status
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[out] capi_core_diag_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_get_core_diagnostics(capi_phy_info_t* phy_info_ptr, capi_core_diagnostics_t* capi_core_diag_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_core_diagnostics", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
        return plp_millenio_client_get_core_diagnostics(phy_info_ptr, capi_core_diag_ptr);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);
}
#endif

/**
* @brief      plp_millenio_capi_get_diagnostics(capi_phy_info_t* phy_info_ptr, capi_diag_info_t* diag_info_ptr)
* @details    This API is used to clear the PRBS  status
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  diag_info_ptr: this parameter 
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_get_diagnostics(capi_phy_info_t* phy_info_ptr, capi_diag_info_t* diag_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_diagnostics", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_diagnostics(phy_info_ptr, diag_info_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_diagnostics(phy_info_ptr, diag_info_ptr);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);  
}

#ifdef ENABLE_BH
/**
* @brief      plp_millenio_capi_pmd_info_dump(capi_phy_info_t* phy_info_ptr, capi_pmd_info_type_t* pmd_info_ptr)
* @details    This API is used to clear the PRBS  status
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
return_result_t plp_millenio_capi_pmd_info_dump(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_pmd_info_dump", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_pmd_info_dump(phy_info_ptr, pmd_info_ptr);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);  
}

/**
* @brief      plp_millenio_capi_rx_adaptation_resume(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
* @details    This API is used 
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
return_result_t plp_millenio_capi_rx_adaptation_resume(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
{
    CAPI_LOG_FUNC("plp_millenio_capi_rx_adaptation_resume", phy_info_ptr);
    CAPI_LOG_INFO("enable : %d\n", enable);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_rx_adaptation_resume(phy_info_ptr, enable);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);  
}
#endif
/**
* @brief      plp_millenio_capi_internal_restart_cdr(capi_phy_info_t* phy_info_ptr)
* @details    This API is used 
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
return_result_t plp_millenio_capi_internal_restart_cdr(capi_phy_info_t* phy_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_internal_restart_cdr", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_internal_restart_cdr(phy_info_ptr);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);  
}

/**
* @brief      plp_millenio_capi_set_link_training_info(capi_phy_info_t*           phy_info_ptr,
*                                         capi_lnktrn_info_t* link_trn_info_ptr)
* @details    This API is used to set the link training configuration parameters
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
return_result_t plp_millenio_capi_set_link_training_info(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_info_t* link_trn_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_set_link_training_info", phy_info_ptr);
    CAPI_LOG_LNKTRN_INFO(link_trn_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_set_link_training_info(phy_info_ptr, link_trn_info_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_set_link_training_info(phy_info_ptr, link_trn_info_ptr, NULL);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);  
}

/**
* @brief      plp_millenio_capi_get_link_training_info(capi_phy_info_t*           phy_info_ptr,
*                                         capi_lnktrn_info_t* link_trn_info_ptr)
* @details    This API is used to get the link training configuration parameters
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
return_result_t plp_millenio_capi_get_link_training_info(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_info_t* link_trn_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_link_training_info", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_link_training_info(phy_info_ptr, link_trn_info_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_link_training_info(phy_info_ptr, link_trn_info_ptr);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);  
}
/**
* @brief      plp_millenio_capi_get_link_training_status(capi_phy_info_t*             phy_info_ptr,
*                                            capi_link_training_status_t* link_trn_status_ptr)
* @details    This API is used to get tx link training status.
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
return_result_t plp_millenio_capi_get_link_training_status(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_status_t* link_trn_status_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_link_training_status", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_get_link_training_status(phy_info_ptr, link_trn_status_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_get_link_training_status(phy_info_ptr, link_trn_status_ptr);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);  
}

/**
* @brief    plp_millenio_capi_set_avs_config(capi_phy_info_t*        phy_info_ptr,
*                               capi_avs_config_info_t* avs_config_info_ptr)
* @details  This API is used to set the AVS configuration
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  avs_config_info_ptr: this pointer contains AVS mode configuration defined by capi_avs_mode_config_info_t
* 
* @return     returns the result of the called methode/function
*/

return_result_t plp_millenio_capi_set_avs_config(capi_phy_info_t* phy_info_ptr,
    capi_avs_mode_config_info_t* avs_config_ptr)
{
    chip_top_avs_mode_config_reg_t chip_top_avs_mode_config;
    chip_top_avs_misc_config_reg_t chip_top_avs_misc_config;
    CAPI_LOG_FUNC("plp_millenio_capi_set_avs_config", phy_info_ptr);

    chip_top_avs_mode_config.words = 0;
    chip_top_avs_mode_config.fields.avs_enable = avs_config_ptr->avs;
    chip_top_avs_mode_config.fields.disable_type = avs_config_ptr->disable_type;
    chip_top_avs_mode_config.fields.avs_regulator_control_mode = avs_config_ptr->avs_ctrl;
    chip_top_avs_mode_config.fields.num_of_phy = avs_config_ptr->package_share;
    chip_top_avs_mode_config.fields.avs_dc_margin = avs_config_ptr->board_dc_margin;
    chip_top_avs_mode_config.fields.type_of_regulator = avs_config_ptr->type_of_regulator;
    chip_top_avs_misc_config.words = 0;
    chip_top_avs_misc_config.fields.external_ctrl_step = avs_config_ptr->external_ctrl_step;
    chip_top_avs_misc_config.fields.i2c_slave_address_0 = avs_config_ptr->i2c_slave_address[0];
    chip_top_avs_misc_config.fields.no_wait_for_avs_init_voltage =  avs_config_ptr->no_wait_for_avs_init_voltage;  
    chip_top_avs_misc_config.fields.regulator_legs = avs_config_ptr->regulator_legs;   
  
    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    hsip_wr_reg_(phy_info_ptr, CHIP_TOP_CHIP_AVS_I2C_ADDRESS_REG,  chip_top_avs_misc_config.words);
    hsip_wr_reg_(phy_info_ptr, CHIP_TOP_CHIP_AVS_MODE_CONFIG_REG, chip_top_avs_mode_config.words);
    if(avs_config_ptr->regulator_i2c_address!=0){
        hsip_wr_reg_(phy_info_ptr, CHIP_TOP_CHIP_AVS_REGULATOR_I2C_ADDRESS_REG, (avs_config_ptr->regulator_i2c_address & 0xff));
    }
    CAPI_LOG_INFO("plp_millenio_capi_set_avs_config:%x\n", chip_top_avs_mode_config.words);
    return (RR_SUCCESS);
}

/**
* @brief    plp_millenio_capi_get_avs_config(capi_phy_info_t*        phy_info_ptr,
*                               capi_avs_config_info_t* avs_config_info_ptr)
* @details  This API is used to set the AVS configuration
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  avs_config_info_ptr: this pointer contains AVS mode configuration defined by 
*                                   capi_avs_mode_config_info_t
* 
* @return     returns the result of the called methode/function
*/
return_result_t plp_millenio_capi_get_avs_config(capi_phy_info_t* phy_info_ptr,
    capi_avs_mode_config_info_t* avs_config_ptr)
{
    chip_top_avs_mode_config_reg_t chip_top_avs_mode_config;
    chip_top_avs_misc_config_reg_t chip_top_avs_misc_config;
    CAPI_LOG_FUNC("plp_millenio_capi_get_avs_config", phy_info_ptr);

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    ERR_HSIP(chip_top_avs_mode_config.words = (uint16_t) hsip_rd_reg_(phy_info_ptr, CHIP_TOP_CHIP_AVS_MODE_CONFIG_REG));
    ERR_HSIP(chip_top_avs_misc_config.words = (uint16_t) hsip_rd_reg_(phy_info_ptr, CHIP_TOP_CHIP_AVS_I2C_ADDRESS_REG));
    CAPI_LOG_INFO("plp_millenio_capi_get_avs_config:%x\n", chip_top_avs_mode_config.words);
    plp_millenio_util_memset((void*)avs_config_ptr, 0, sizeof(capi_avs_mode_config_info_t));

    avs_config_ptr->avs = (capi_enable_t)chip_top_avs_mode_config.fields.avs_enable;

    avs_config_ptr->package_share     = (capi_avs_pack_share_t)chip_top_avs_mode_config.fields.num_of_phy;
    avs_config_ptr->board_dc_margin   = (capi_board_dc_margin_t)chip_top_avs_mode_config.fields.avs_dc_margin;
    avs_config_ptr->avs_ctrl          = (capi_avs_ctrl_t)chip_top_avs_mode_config.fields.avs_regulator_control_mode;
    avs_config_ptr->type_of_regulator = (capi_type_of_regulator_t)chip_top_avs_mode_config.fields.type_of_regulator;
    avs_config_ptr->disable_type      = (capi_avs_disable_type_t)chip_top_avs_mode_config.fields.disable_type;
  
    avs_config_ptr->external_ctrl_step = (capi_avs_external_ctrl_step_t) chip_top_avs_misc_config.fields.external_ctrl_step;
    avs_config_ptr->i2c_slave_address[0]  = (uint8_t) chip_top_avs_misc_config.fields.i2c_slave_address_0;
    avs_config_ptr->regulator_legs = (uint8_t)  chip_top_avs_misc_config.fields.regulator_legs;  
   
    return (RR_SUCCESS);
}

/**
* @brief   plp_millenio_capi_get_avs_status(capi_phy_info_t* phy_info_ptr,
*                         capi_avs_status_t* capi_avs_status_ptr)
* @details  This API is used to set the AVS configuration
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  avs_config_info_ptr: this pointer contains AVS mode configuration defined by 
*                                    capi_avs_status_t, also dump avs status if AVS_TRACE_DEBUG is enabled
* 
* @return     returns the result of the called methode/function
*/
return_result_t plp_millenio_capi_get_avs_status(capi_phy_info_t* phy_info_ptr,
    capi_avs_status_t* capi_avs_status_ptr)
{

    chip_top_avs_mode_config_reg_t chip_top_avs_mode_config;

    CAPI_LOG_FUNC("plp_millenio_capi_get_avs_status", phy_info_ptr);

    plp_millenio_util_memset((void*)capi_avs_status_ptr, 0, sizeof(capi_avs_status_t));
    plp_millenio_util_memset((void*)&chip_top_avs_mode_config, 0, sizeof(chip_top_avs_mode_config_reg_t));

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;

    ERR_HSIP(chip_top_avs_mode_config.words = (uint16_t) hsip_rd_reg_(phy_info_ptr, CHIP_TOP_CHIP_AVS_MODE_CONFIG_REG));
    capi_avs_status_ptr->avs_result = (avs_result_t) chip_top_avs_mode_config.fields.avs_status;
    capi_avs_status_ptr->avs_enable = (uint8_t) chip_top_avs_mode_config.fields.avs_enable;
#ifdef AVS_TRACE_DEBUG
    PRINT_DIAG_OUT(("****************************GENERAL TRACE BUFFER *************************\n"));

    phy_info_ptr->base_addr = 0x00;

    for( j=0; j< (0x300/2); j++){
        PRINT_DIAG_OUT(("time:%x: status:%x\n", 
            hsip_rd_reg_(phy_info_ptr, (TRACE_BUFFER_GLOBAL  + (j * 8))),
            hsip_rd_reg_(phy_info_ptr, (TRACE_BUFFER_GLOBAL  + (j * 8)+4))
            ));
    }
   
#endif
    return RR_SUCCESS;
}


/**
* @brief      plp_millenio_capi_get_temperture_status(capi_phy_info_t* phy_info_ptr, capi_temp_status_info_t* temp_status_info_ptr)
* @details    This API is used obtin the temperture in degree C
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  capi_temp_status_info_ptr: this parameter pointed to the temperature infor defined by 
*                                        capi_temp_status_info_t
* 
* @return     returns the result of the called methode/function
*/
return_result_t plp_millenio_capi_get_temperture_status(capi_phy_info_t* phy_info_ptr, capi_temp_status_info_t* capi_temp_status_info_ptr)
{
    return_result_t ret = RR_ERROR;
    chip_top_chip_temp_reading_reg_t chip_top_chip_temp_reading_reg;
    uint32_t count = 200;

    CAPI_LOG_FUNC("plp_millenio_capi_get_temperture_status", phy_info_ptr);
    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    hsip_wr_reg_(phy_info_ptr, CHIP_TOP_CHIP_TEMP_READING_REG, 0x0);

    do {
        ERR_HSIP(chip_top_chip_temp_reading_reg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, CHIP_TOP_CHIP_TEMP_READING_REG));
        if (chip_top_chip_temp_reading_reg.fields.temp_reading_valid == 1) break;
        plp_millenio_delay_ms(10);
        count--;
    } while (count > 0);

    CAPI_LOG_INFO("capi_get_temperture(valid: %d, Temp:%d) \n", chip_top_chip_temp_reading_reg.fields.temp_reading_valid, chip_top_chip_temp_reading_reg.fields.temp_reading);
    capi_temp_status_info_ptr->temperature = 0;
    if (chip_top_chip_temp_reading_reg.fields.temp_reading_valid == 1) {
        ret = RR_SUCCESS;
          if ((chip_top_chip_temp_reading_reg.fields.temp_reading & 0x7000) != 0x7000) {
            capi_temp_status_info_ptr->temperature = (int16_t)(chip_top_chip_temp_reading_reg.fields.temp_reading);
        } else {
            capi_temp_status_info_ptr->temperature = (int16_t)(chip_top_chip_temp_reading_reg.words);
        }
    }

    return ret;
}

/**
* @brief      plp_millenio_capi_get_voltage_status(capi_phy_info_t* phy_info_ptr, capi_voltage_status_info_t* capi_voltage_status_info_ptr)
* @details    This API is used obtin the voltage in MV
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  capi_voltage_status_info_ptr: this parameter pointed to the volatge infor defined by 
*                                             capi_voltage_status_info_t
* 
* @return     returns the result of the called methode/function
*/
return_result_t plp_millenio_capi_get_voltage_status(capi_phy_info_t* phy_info_ptr, capi_voltage_status_info_t* capi_voltage_status_info_ptr)
{
    return_result_t ret = RR_ERROR;
    chip_top_chip_volt_reading_reg_t chip_top_chip_volt_reading_reg;
    uint32_t i = 0;

    CAPI_LOG_FUNC("plp_millenio_capi_get_voltage_status", phy_info_ptr);
    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    hsip_wr_reg_(phy_info_ptr, CHIP_TOP_CHIP_VOLT_READING_REG, 0x0);

    for (i = 0; i < 20; i++)
    {
        ERR_HSIP(chip_top_chip_volt_reading_reg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, CHIP_TOP_CHIP_VOLT_READING_REG));
        if(chip_top_chip_volt_reading_reg.fields.voltage_reading_valid == 1)
            break;

        plp_millenio_delay_ms(100);
    }

    CAPI_LOG_INFO("capi_get_voltage(valid: %d, volatage:%d) \n",
           chip_top_chip_volt_reading_reg.fields.voltage_reading_valid,
           chip_top_chip_volt_reading_reg.fields.volatge_reading);

    capi_voltage_status_info_ptr->voltage = 0;

    if (chip_top_chip_volt_reading_reg.fields.voltage_reading_valid == 1) {
        ret = RR_SUCCESS;
        capi_voltage_status_info_ptr->voltage = (uint16_t)(chip_top_chip_volt_reading_reg.fields.volatge_reading);
    }

    return ret;
}

return_result_t plp_millenio_capi_prbs_inject_error(capi_phy_info_t* phy_info_ptr, capi_prbs_err_inject_t* prbs_err_inj_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_prbs_inject_error", phy_info_ptr);
    CAPI_LOG_INFO("enable : %d inject_err_num : %d\n", prbs_err_inj_ptr->enable, prbs_err_inj_ptr->inject_err_num);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_prbs_inject_error(phy_info_ptr, prbs_err_inj_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_lw_inject_prbs_error(phy_info_ptr, prbs_err_inj_ptr);
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);  
}

/*******************************************/
/*  Diagnostic Functions                   */
/*******************************************/
return_result_t plp_millenio_capi_display_config(capi_phy_info_t* phy_info_ptr, capi_cfg_dump_level_t dump_level)
{
    CAPI_LOG_FUNC("plp_millenio_capi_display_config", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) 
        return plp_millenio_client_display_config(phy_info_ptr);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_capi_lw_dump_info(phy_info_ptr, dump_level);
    else if (phy_info_ptr->core_ip == CORE_IP_ALL)
        return plp_millenio_util_display_chip_config(phy_info_ptr);
    else
        return RR_SUCCESS;
}

return_result_t plp_millenio_capi_display_state(capi_phy_info_t* phy_info_ptr)
{
    chip_top_chip_temp_reading_reg_t chip_top_chip_temp_reading_reg;
    chip_top_chip_volt_reading_reg_t chip_top_chip_volt_reading_reg;
    CAPI_LOG_FUNC("plp_millenio_capi_display_state", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT || phy_info_ptr->core_ip == CORE_IP_ALL)
        plp_millenio_client_display_state(phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_ALL) {

        phy_info_ptr->base_addr = BLACKHAWK_COM;

        ERR_HSIP(chip_top_chip_temp_reading_reg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, CHIP_TOP_CHIP_TEMP_READING_REG));
        PRINT_DIAG_OUT(("Temperature: valid: %d, value:%d degree C \n",
                chip_top_chip_temp_reading_reg.fields.temp_reading_valid,
                chip_top_chip_temp_reading_reg.fields.temp_reading));

        ERR_HSIP(chip_top_chip_volt_reading_reg.words = (uint16_t)hsip_rd_reg_(phy_info_ptr, CHIP_TOP_CHIP_VOLT_READING_REG));
        PRINT_DIAG_OUT(("Voltage: valid: %d, value:%d mV \n",
                chip_top_chip_volt_reading_reg.fields.voltage_reading_valid,
                chip_top_chip_volt_reading_reg.fields.volatge_reading));
    }
    return RR_SUCCESS;
}


#ifdef ENABLE_BH
return_result_t plp_millenio_capi_display_diag_data(capi_phy_info_t* phy_info_ptr, enum capi_diag_level_enum diag_level)
{
    CAPI_LOG_FUNC("plp_millenio_capi_display_diag_data", phy_info_ptr);
    CAPI_LOG_INFO("diag_level : %d\n", diag_level);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT || phy_info_ptr->core_ip == CORE_IP_ALL)
    return plp_millenio_client_display_diag_data(phy_info_ptr, diag_level);
    else
        return RR_ERROR_WRONG_INPUT_VALUE;
}

return_result_t plp_millenio_capi_diag_access(capi_phy_info_t* phy_info_ptr, enum capi_diag_access_enum type, uint16_t addr, uint16_t data, uint16_t param)
{
    CAPI_LOG_FUNC("plp_millenio_capi_diag_access", phy_info_ptr);
    CAPI_LOG_INFO("addr : %d data : %d param : %d\n", addr, data, param);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT || phy_info_ptr->core_ip == CORE_IP_ALL)
        return plp_millenio_client_diag_access(phy_info_ptr, type, addr, data, param);
    else
        return RR_ERROR_WRONG_INPUT_VALUE;
}

return_result_t plp_millenio_capi_display_core_state(capi_phy_info_t* phy_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_display_core_state", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT || phy_info_ptr->core_ip == CORE_IP_ALL)
        return plp_millenio_client_display_core_state(phy_info_ptr);
    else
        return RR_ERROR_WRONG_INPUT_VALUE;

}

return_result_t plp_millenio_capi_display_lane_state(capi_phy_info_t* phy_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_display_lane_state", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT || phy_info_ptr->core_ip == CORE_IP_ALL)
        return plp_millenio_client_display_lane_state(phy_info_ptr);
    else
        return RR_ERROR_WRONG_INPUT_VALUE;
}

return_result_t plp_millenio_capi_read_event_log(capi_phy_info_t* phy_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_read_event_log", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT || phy_info_ptr->core_ip == CORE_IP_ALL)
        return plp_millenio_client_read_event_log(phy_info_ptr);
    else
        return RR_ERROR_WRONG_INPUT_VALUE;
}
#endif

return_result_t plp_millenio_capi_dsc_dump(capi_phy_info_t* phy_info_ptr, capi_dsc_dump_cfg_t *dsc_dump_cfg)
{
    FILE* dump_handle = stdout;
    uint8_t lane_index;
    uint16_t max_lanes = MAX_LANES(phy_info_ptr);

    CAPI_LOG_FUNC("plp_millenio_capi_dsc_dump", phy_info_ptr);
    phy_info_ptr->base_addr = 0x00;

    CAPI_LOG_INFO("FW version 0x%x dump_filter : 0x%x\n",
             hsip_rd_reg_(phy_info_ptr, 0x5003c054), dsc_dump_cfg->dump_filter);

    /* do not need to suspend firmware for register dump, 
       will add the support when firmware profile/diagnostics/event dump is implemented */
    dsc_dump_cfg->pause_firmware = false;
    
    /* suspend firmware running on all lanes before DSC dump */
    if (dsc_dump_cfg->pause_firmware)
    {
        for (lane_index = 0; lane_index < max_lanes;)
        {
            /*PLANNED: should this be sent to BH lanes as well? */
            if (RR_SUCCESS != plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 1<<lane_index, MODE_CHG_CMD_SUSPEND_FW))
            {
                CAPI_LOG_ERROR("Failed to suspend firmware\n");
                return RR_ERROR_SYSTEM_UNAVAILABLE;
            }
            lane_index += 2;
        }
    }


    if (dsc_dump_cfg->dump_filter & CAPI_DSC_DUMP_REGS) {
        _plp_millenio_capi_dump_registers(phy_info_ptr, dump_handle);
    }

    if ((dsc_dump_cfg->dump_filter & CAPI_DSC_DUMP_PROFILES) ||
        (dsc_dump_cfg->dump_filter & CAPI_DSC_DUMP_DIAG)) {
        _plp_millenio_capi_dump_fw_profiles(phy_info_ptr, dump_handle);
    }
#ifdef PLANNED
    /* not using, but not deleting, just in case for future referene */
    if (dsc_dump_cfg->dump_filter & CAPI_DSC_DUMP_TRACEBUF) {
        _plp_millenio_capi_dump_fw_traces(phy_info_ptr, dump_handle);
    }
#endif
    /* resume firmware running on all lanes after DSC dump */
    if (dsc_dump_cfg->pause_firmware)
    {
        for (lane_index = 0; lane_index < max_lanes;)
        {
            if (RR_SUCCESS != plp_millenio_capi_send_fw_command(phy_info_ptr, 0, 1<<lane_index, MODE_CHG_CMD_RESUME_FW))
            {
                CAPI_LOG_ERROR("Failed to resume firmware\n");
                return RR_ERROR_SYSTEM_UNAVAILABLE;
            }
            lane_index += 2;
        }
    }
    
    CAPI_LOG_INFO("DSC dump completed\n");
    return RR_SUCCESS;
}


return_result_t plp_millenio_capi_set_special_mode(capi_phy_info_t* phy_info_ptr, capi_speical_mode_cfg_t* cfg)
{
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;

    CAPI_LOG_FUNC("plp_millenio_capi_set_special_mode", phy_info_ptr);
    CAPI_LOG_INFO("mode : %d enable : %d\n", cfg->mode, cfg->enable);

    if (phy_info_ptr->core_ip == CORE_IP_ALL) {
       if(cfg->enable>1 || cfg->mode>=CAPI_SPECIAL_MODE_MAX)
           return RR_ERROR_WRONG_INPUT_VALUE;

       switch(cfg->mode) {
       case CAPI_SPECIAL_BERLINETTA_COMPATIBLE:
           return_result = plp_millenio_lw_set_berlinetta_mode(phy_info_ptr, cfg->enable);
           break;
       default:
           break;
       }
    }

    return (return_result);
}


return_result_t plp_millenio_capi_get_special_mode(capi_phy_info_t* phy_info_ptr, capi_speical_mode_cfg_t* cfg)
{
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;

    CAPI_LOG_FUNC("plp_millenio_capi_get_special_mode", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_ALL) {
        if(cfg->mode>=CAPI_SPECIAL_MODE_MAX)
            return RR_ERROR_WRONG_INPUT_VALUE;
        switch(cfg->mode) {
        case CAPI_SPECIAL_BERLINETTA_COMPATIBLE:
            return_result = plp_millenio_lw_get_berlinetta_mode(phy_info_ptr, (uint8_t *)&cfg->enable);
            return return_result;
        default:
            break;
        }
    }
    return (return_result);
}

return_result_t plp_millenio_capi_set_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr)
{
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    CAPI_LOG_FUNC("plp_millenio_capi_set_an_config", phy_info_ptr);
    /* set config to set the ability, then validate */
    if(an_config_ptr->an_only_endis==0 && an_config_ptr->pause > 7){
        return return_result;
    }
    else if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
        return_result = plp_millenio_client_set_an_config(phy_info_ptr, an_config_ptr);
    } else if(phy_info_ptr->core_ip == CORE_IP_LW) {
        return_result = plp_millenio_lw_set_an_config(phy_info_ptr, an_config_ptr);
    } 
    return return_result;
}

return_result_t plp_millenio_capi_get_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr)
{
    return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE;
    CAPI_LOG_FUNC("plp_millenio_capi_get_an_config", phy_info_ptr);
    /* In case get junk values, since now always success is returned, so this is the safegaurd */
    memset(an_config_ptr, 0, sizeof(capi_an_config_t));
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT) {
        return_result = plp_millenio_client_get_an_config(phy_info_ptr, an_config_ptr);
    } else  if (phy_info_ptr->core_ip == CORE_IP_LW) {
        return_result = plp_millenio_lw_get_an_config(phy_info_ptr, an_config_ptr);
    }
    return return_result;
}
capi_lw_an_req_t plp_millenio_bpether_stat_to_anstat (uint16_t val)
{
    if(((CAPI_BP_AN_ABILITY | CAPI_TENGBASE_KR) & val) == ((CAPI_BP_AN_ABILITY | CAPI_TENGBASE_KR))) {
        return CAPI_R_IEEE_10G_KR;
    } else  if(((CAPI_BP_AN_ABILITY | CAPI_FORTYGBASE_KR4) & val) == (CAPI_BP_AN_ABILITY | CAPI_FORTYGBASE_KR4)){
        return CAPI_R_IEEE_40G_KR4;
    } else  if(((CAPI_BP_AN_ABILITY | CAPI_FORTYGBASE_CR4) & val) == (CAPI_BP_AN_ABILITY | CAPI_FORTYGBASE_CR4))  {
        return CAPI_R_IEEE_40G_CR4;
    } else  if(((CAPI_BP_AN_ABILITY |  CAPI_ONEHUNDREDGBASE_KR4) & val) == (CAPI_BP_AN_ABILITY | CAPI_ONEHUNDREDGBASE_KR4)){
        return CAPI_R_IEEE_100G_KR4;
    } else  if(((CAPI_BP_AN_ABILITY |  CAPI_ONEHUNDREDGBASE_CR4) & val) == (CAPI_BP_AN_ABILITY |  CAPI_ONEHUNDREDGBASE_CR4)){
        return CAPI_R_IEEE_100G_CR4;
    } else  if(((CAPI_BP_AN_ABILITY | CAPI_TWENTYFIVEGBASE_KRSCRS) & val) == (CAPI_BP_AN_ABILITY | CAPI_TWENTYFIVEGBASE_KRSCRS)){
        return CAPI_R_IEEE_25G_CRSKRS;
    } else  if(((CAPI_BP_AN_ABILITY | CAPI_TWENTYFIVEGBASE_KRCR) & val) == (CAPI_BP_AN_ABILITY | CAPI_TWENTYFIVEGBASE_KRCR)){
        return CAPI_R_IEEE_25G_CR1KR1;
    } else {
        return CAPI_R_INCOMPATIBLE;
    }
}

capi_lw_an_req_t plp_millenio_cg50_brcm_stat_to_an_stat(uint16_t val)
{
    if(val & CAPI_C50G_25G_CR1KR1){
        return CAPI_R_C50G_25G_CR1KR1;
    } else if(val & CAPI_C50G_50G_CR2KR2){
        return CAPI_R_C50G_50G_CR2KR2;
    } else if(val & CAPI_BAM_50G_BRCM_FEC_544_CR2_KR2){
        return CAPI_R_BAM_50G_BRCM_FEC_544_CR2_KR2;
    } else if(val & CAPI_BAM_200G_BRCM_KR4_CR4){
        return CAPI_R_BAM_200G_BRCM_KR4_CR4;
    } else if(val & CAPI_BAM_100G_BRCM_KR4_CR4){
        return CAPI_R_BAM_100G_BRCM_KR4_CR4;
    } else if(val & CAPI_IEEE_200GKR4CR4){
        return CAPI_R_IEEE_200GKR4CR4;
    }else if(val & CAPI_IEEE_100GKR2CR2){
        return CAPI_R_IEEE_100GKR2CR2;
    }else if(val & CAPI_IEEE_50GKRCR){
        return CAPI_R_IEEE_50GKRCR;
    }else if(val & CAPI_BAM_100G_BRCM_FEC_528_KR2_CR2){
        return CAPI_R_BAM_100G_BRCM_FEC_528_KR2_CR2;
    }else if(val & CAPI_BAM_100G_BRCM_NO_FEC_KR2_CR2){
        return CAPI_R_BAM_100G_BRCM_NO_FEC_KR2_CR2;
    }else if(val & CAPI_BAM_100G_BRCM_NO_FEC_X4){
        return CAPI_R_BAM_100G_BRCM_NO_FEC_X4;
    }else if(val & CAPI_C50G_50G_X8){
        return CAPI_R_C50G_50G_X8;
    }else {
        return CAPI_R_INCOMPATIBLE;
    }
}

return_result_t plp_millenio_capi_get_an_status( capi_phy_info_t* phy_info_ptr, capi_an_status_info_t* an_status_info_ptr )
{

    capi_an_config_t an_config;
    return_result_t ret_val;
    phy_info_t         fw_phy;
    uint8_t lane_index;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);
    uint16_t rdata1, rdata2;
    uint32_t baser_enable, rsfec_enable;

    plp_millenio_util_memset(&fw_phy, 0, sizeof(phy_info_t));
    memcpy(&fw_phy, phy_info_ptr, sizeof(phy_info_t));
    memset(&an_config, 0, sizeof(capi_an_config_t));

    /* Get the master lane index */
    if((ret_val = plp_millenio_capi_get_an_config(phy_info_ptr, &an_config)) != RR_SUCCESS){
        return ret_val;
    }
    /* AN is not enabled so can't get the status */
    if(!an_config.auto_neg_on){
        an_status_info_ptr->auto_neg_en = an_config.auto_neg_on;
        return RR_SUCCESS;
    }
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if ((phy_info_ptr->lane_mask & (0x01 << lane_index))){
            /* Found the starting, add the offset to the starting port address */
            lane_index += an_config.an_master_lane;
            break;
        }
    }

    if(phy_info_ptr->core_ip == CORE_IP_CLIENT){
        plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);
        fw_phy.base_addr = BLACKHAWK_COM;
        /* Right now AN would be used only where mdio is being used */
        hsip_wr_reg_(&fw_phy, CHIP_TOP_AN_SEL_MDIO_REG, 0x1);
    } else if(phy_info_ptr->core_ip == CORE_IP_LW){
        plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &fw_phy, lane_index);
        fw_phy.base_addr = BLACKHAWK_COM;
        /* Right now AN would be used only where mdio is being used */
        hsip_wr_reg_(&fw_phy, CHIP_TOP_AN_SEL_MDIO_REG, 0x0);
    }
    if((ret_val = plp_millenio_capi_get_an_config(phy_info_ptr, &an_config)) != RR_SUCCESS) {
        return ret_val;
    }
    an_status_info_ptr->auto_neg_en = an_config.auto_neg_on;
    if(an_status_info_ptr->auto_neg_en == 1){
        an73_ustat1_t ustat1;

        fw_phy.base_addr = plp_millenio_get_bbaddr_top_pam(lane_index);

        ERR_HSIP(hsip_rd_reg_(&fw_phy, CL73_USERB0_CL73_USTAT1S)); /* read twice to get current state */
        ERR_HSIP(ustat1.word = (uint16_t)hsip_rd_reg_(&fw_phy, CL73_USERB0_CL73_USTAT1S));

        ERR_HSIP(an_status_info_ptr->lp_ability1 = (uint16_t)hsip_rd_reg_(&fw_phy, CL73_USERB2_CL73_MISC_3));
        ERR_HSIP(an_status_info_ptr->lp_ability2 = (uint16_t)hsip_rd_reg_(&fw_phy, CL73_USERB2_CL73_MISC_4));
        ERR_HSIP(an_status_info_ptr->lp_ability3 = (uint16_t)hsip_rd_reg_(&fw_phy, CL73_USERB2_CL73_MISC_5));
        ERR_HSIP(an_status_info_ptr->lp_fec_ability = (uint16_t)hsip_rd_reg_(&fw_phy, CL73_USERB2_CL73_MISC_6));
        ERR_HSIP(an_status_info_ptr->lp_pause_ability = (capi_an73_pause_t)hsip_rd_reg_(&fw_phy, CL73_USERB2_CL73_MISC_7));
         
        /* coverity[mixed_enums] */
        an_status_info_ptr->an_state = (capi_an_state_t)ustat1.f.arb_fsm;
        if(an_status_info_ptr->an_state == CAPI_CL73_AN_GOOD_CHECK || an_status_info_ptr->an_state == CAPI_CL73_AN_GOOD){
            /* Check if its a 50G or BRCM mode  */
            ERR_HSIP(rdata1 = (uint16_t) hsip_rd_reg_(&fw_phy, CL73_USERB1_CL73_SOFTAN_2));
            if(rdata1 & (0x8000)) {
                ERR_HSIP(rdata2 = (uint16_t)hsip_rd_reg_(&fw_phy, CL73_USERB2_CL73_MISC_1));
                an_status_info_ptr->neg_hcd_mode = plp_millenio_cg50_brcm_stat_to_an_stat(rdata2);
            } else {
                ERR_HSIP(rdata2 = (uint16_t)hsip_rd_reg_(&fw_phy, IEEE3_AN_BLK_BACKPLANE_ETHERNET_STATUS_REGISTER));
                an_status_info_ptr->neg_hcd_mode = plp_millenio_bpether_stat_to_anstat(rdata2);
            }

            ERR_HSIP(baser_enable = hsip_rd_field_( &fw_phy, CL73_USERB1_CL73_SOFTAN_0, SOFTAN_FEC_BASER_ENABLE));
            ERR_HSIP(rsfec_enable = hsip_rd_field_( &fw_phy, CL73_USERB1_CL73_SOFTAN_0, SOFTAN_FEC_RSFEC_ENABLE));
            if(baser_enable){
                an_status_info_ptr->neg_fec = CAPI_ANNEG_BASER_FEC;
            } else if(rsfec_enable){
                an_status_info_ptr->neg_fec = CAPI_ANNEG_RS_FEC;
            } else {
                an_status_info_ptr->neg_fec = CAPI_ANNEG_NO_FEC;
            }
        }
    }

    return RR_SUCCESS;
}

return_result_t plp_millenio_capi_restart_an( capi_phy_info_t* phy_info_ptr )
{
    return_result_t ret_val;
    phy_info_t         fw_phy;
    capi_an_config_t an_config;
    uint8_t lane_index;
    uint16_t        max_lanes = MAX_LANES(phy_info_ptr);

    plp_millenio_util_memset(&fw_phy, 0, sizeof(phy_info_t));
    memcpy(&fw_phy, phy_info_ptr, sizeof(phy_info_t));
    plp_millenio_util_memset(&an_config, 0, sizeof(capi_an_config_t));

    /* Get the master lane index */
    if((ret_val = plp_millenio_capi_get_an_config(phy_info_ptr, &an_config)) != RR_SUCCESS){
        return ret_val;
    }
    /* AN is not enabled so can't restart */
    if(!an_config.auto_neg_on){
        return RR_SUCCESS;
    }
    for (lane_index = 0; lane_index < max_lanes; lane_index++) {
        if ((phy_info_ptr->lane_mask & (0x01 << lane_index))){
            /* Found the starting, add the offset to the starting port address */
            lane_index += an_config.an_master_lane;
            break;
        }
    }

    if(phy_info_ptr->core_ip == CORE_IP_CLIENT){
        plp_millenio_capi_util_get_client_phy_info(phy_info_ptr, &fw_phy, lane_index);
        fw_phy.base_addr = BLACKHAWK_COM;
        /* Right now AN would be used only where mdio is being used */
        hsip_wr_reg_(&fw_phy, CHIP_TOP_AN_SEL_MDIO_REG, 0x1);
    } else if(phy_info_ptr->core_ip == CORE_IP_LW){
        plp_millenio_capi_util_get_lw_phy_info(phy_info_ptr, &fw_phy, lane_index);
        fw_phy.base_addr = BLACKHAWK_COM;
        /* Right now AN would be used only where mdio is being used */
        hsip_wr_reg_(&fw_phy, CHIP_TOP_AN_SEL_MDIO_REG, 0x0);
    }

    fw_phy.base_addr = plp_millenio_get_bbaddr_top_pam(lane_index);
    hsip_wr_field_(&fw_phy, IEEE0_AN_BLK_AN_CONTROL_REGISTER, RESTART_AUTO_NEGOTIATION, 0x1);
 
    return RR_SUCCESS;
}

#ifdef ENABLE_AN
 if (an73 == CAPI_R_IEEE_10G_KR ||
        an73 == CAPI_R_IEEE_25G_CR1KR1 ||
        an73 == CAPI_R_IEEE_25G_CRSKRS ||
        an73 == CAPI_R_C50G_25G_CR1KR1 ||
        an73 == CAPI_R_INCOMPATIBLE ||
        an73 == CAPI_R_BRCM_50G_KP1
        )
        return 1;
    else if ( an73  == CAPI_R_C50G_50G_CR2KR2 ||
        an73== CAPI_R_BRCM_100G_KP2
        )
        return 2;
    else if ( an73 == CAPI_R_IEEE_40G_KR4 || 
        an73 == CAPI_R_IEEE_40G_CR4 ||
        an73 == CAPI_R_IEEE_100G_CR4 ||
        an73 == CAPI_R_IEEE_100G_KR4 ||
        an73 == CAPI_R_BRCM_200G_KP4
        )
        return 4;
    else
        return 0;
}

return_result_t plp_millenio_capi_get_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* config_ptr)
{
    return_result_t ret_val;
    capi_fw_lane_config_t capi_lane_cfg;

    CAPI_LOG_FUNC("plp_millenio_capi_get_an_config", phy_info_ptr);
    if((ret_val = plp_millenio_capi_get_fw_lane_config(phy_info_ptr, &capi_lane_cfg)) != RR_SUCCESS){
        return ret_val;
    }
    config_ptr->auto_neg_on = capi_lane_cfg.auto_neg_on;
    config_ptr->an_req = capi_lane_cfg.an_req;
    config_ptr->an_fec = capi_lane_cfg.an_fec;
    if ((ret_val = plp_millenio_capi_get_link_training_info(phy_info_ptr, &config_ptr->lnktrn_info)) != RR_SUCCESS) {
        return ret_val;
    }
    return ret_val;
}

bool validate_an_fec(capi_an_config_t* config_ptr)
{
    switch(config_ptr->an_req)
    {
    case CAPI_R_IEEE_10G_KR:
    case CAPI_R_IEEE_40G_KR4:
    case CAPI_R_IEEE_40G_CR4:
        if(config_ptr->an_fec == CAPI_AN_FEC_NO_FEC || 
            config_ptr->an_fec == CAPI_AN_FEC_IEEE10G40G_CAPABLE || 
            config_ptr->an_fec == (CAPI_AN_FEC_IEEE10G40G_CAPABLE|CAPI_AN_FEC_IEEE10G40G_REQUESTED)) /* Check if the right FEC setting */
            return true;
        else
            return false;
    case CAPI_R_IEEE_25G_CR1KR1:
        if(config_ptr->an_fec == CAPI_AN_FEC_NO_FEC ||
            config_ptr->an_fec == CAPI_AN_FEC_IEEE25G_RSFEC_REQUESTED ||
            config_ptr->an_fec == CAPI_AN_FEC_IEEE25G_BASERFEC_REQUESTED ||
            config_ptr->an_fec == (CAPI_AN_FEC_IEEE25G_RSFEC_REQUESTED|CAPI_AN_FEC_IEEE25G_BASERFEC_REQUESTED)
            )
            return true;
        else
            false;
    case CAPI_R_IEEE_25G_CRSKRS:
        if(config_ptr->an_fec == CAPI_AN_FEC_NO_FEC ||
            config_ptr->an_fec == CAPI_AN_FEC_IEEE25G_BASERFEC_REQUESTED
            )
            return true;
        else
            false;
    case CAPI_R_C50G_25G_CR1KR1:
    case CAPI_R_C50G_50G_CR2KR2:
        if(config_ptr->an_fec == CAPI_AN_FEC_NO_FEC ||
            config_ptr->an_fec == CAPI_AN_FEC_CG50_RSFEC_CAPABLE ||
            config_ptr->an_fec == (CAPI_AN_FEC_CG50_RSFEC_CAPABLE|CAPI_AN_FEC_CG50_RSFEC_REQUESTED) ||
            config_ptr->an_fec == CAPI_AN_FEC_CG50_FIRECODEFEC_CAPABLE ||
            config_ptr->an_fec == (CAPI_AN_FEC_CG50_FIRECODEFEC_CAPABLE|CAPI_AN_FEC_CG50_FIRECODEFEC_REQUESED)
            )
            return true;
        else
            false;
    case CAPI_R_BRCM_50G_KP1:
    case CAPI_R_BRCM_100G_KP2:
    case CAPI_R_BRCM_200G_KP4:
        config_ptr->an_fec = (CAPI_AN_FEC_BRCM_RS_544_512_CAPABLE|CAPI_AN_FEC_BRCM_RS_544_512_REQUESTED);
        return true;
    case CAPI_R_IEEE_100G_CR4:
    case CAPI_R_IEEE_100G_KR4:
        if(config_ptr->an_fec == CAPI_AN_FEC_NO_FEC ||
            config_ptr->an_fec == CAPI_AN_FEC_IEEE25G_RSFEC_REQUESTED ||
            config_ptr->an_fec == CAPI_AN_FEC_IEEE25G_BASERFEC_REQUESTED ||
            config_ptr->an_fec == (CAPI_AN_FEC_IEEE25G_RSFEC_REQUESTED|CAPI_AN_FEC_IEEE25G_BASERFEC_REQUESTED)
            )
            return true;
        else
            false;
    }
    return false;
}

bool validate_an_mode(capi_an_config_t* config_ptr, capi_config_info_t* config_info_ptr)
{

    switch(config_ptr->an_req){
    case CAPI_R_IEEE_10G_KR:
    case CAPI_R_IEEE_40G_KR4:
    case CAPI_R_IEEE_40G_CR4:
        /* Check if in the right function mode and rate mode */
        if(config_info_ptr->func_mode == CAPI_MODE4_4X25G_NRZ_TO_4x25G_NRZ && (config_info_ptr->mode_rate == 0))
            return true;
        else 
            return false;
    case CAPI_R_IEEE_25G_CR1KR1:
        if(config_info_ptr->func_mode == CAPI_MODE4_4X25G_NRZ_TO_4x25G_NRZ && (config_info_ptr->mode_rate == 3 || config_info_ptr->mode_rate == 4))
            return true;
        else 
            return false;
    case CAPI_R_IEEE_25G_CRSKRS:
        if((config_info_ptr->func_mode == CAPI_MODE4_4X25G_NRZ_TO_4x25G_NRZ && (config_info_ptr->mode_rate == 3 || config_info_ptr->mode_rate == 4)))
            return true;
        else 
            return false;
    case CAPI_R_C50G_25G_CR1KR1:
        if(config_info_ptr->func_mode == CAPI_MODE4_4X25G_NRZ_TO_4x25G_NRZ && (config_info_ptr->mode_rate == 3 || config_info_ptr->mode_rate == 4))
            return true;
        else 
            return false;
    case CAPI_R_C50G_50G_CR2KR2:
        if(config_info_ptr->func_mode == CAPI_MODE4_4X25G_NRZ_TO_4x25G_NRZ && (config_info_ptr->mode_rate == 3 || config_info_ptr->mode_rate == 4) )
            return true;
        else 
            return false;
    case CAPI_R_BRCM_50G_KP1:
        if((config_info_ptr->func_mode == CAPI_MODE10_2x25G_NRZ_TO_1x53G_PAM_50G_KP4  && (config_info_ptr->mode_rate == 44 || config_info_ptr->mode_rate == 3)))
            return true;
        else 
            return false;
    case CAPI_R_BRCM_100G_KP2:
        if(config_info_ptr->func_mode == CAPI_MODE16_4x25G_NRZ_TO_2X53G_PAM_100G_KP4 && config_info_ptr->mode_rate == 44 )
            return true;
        else 
            return false;
    case CAPI_R_BRCM_200G_KP4:
        if(config_info_ptr->func_mode == CAPI_MODE22_4x53G_PAM_TO_4x53G_PAM_2_100G_KP4_TERM && config_info_ptr->mode_rate == 44 )
            return true;
        else 
            return false;
    case CAPI_R_IEEE_100G_CR4:
    case CAPI_R_IEEE_100G_KR4:
        if(config_info_ptr->func_mode == CAPI_MODE4_4X25G_NRZ_TO_4x25G_NRZ && (config_info_ptr->mode_rate == 3 || config_info_ptr->mode_rate == 4))
            return true;
        else 
            return false;
    case CAPI_R_INCOMPATIBLE:
        return false;
    }
    return false;
}

bool is_an_func_mode(capi_config_info_t* config_info_ptr)
{

    if((config_info_ptr->func_mode == CAPI_MODE4_4X25G_NRZ_TO_4x25G_NRZ && config_info_ptr->mode_rate == 3) ||
        (config_info_ptr->func_mode == CAPI_MODE4_4X25G_NRZ_TO_4x25G_NRZ && config_info_ptr->mode_rate == 0) ||
        (config_info_ptr->func_mode == CAPI_MODE10_2x25G_NRZ_TO_1x53G_PAM_50G_KP4 && (config_info_ptr->mode_rate == 44 || config_info_ptr->mode_rate == 3)) ||
        (config_info_ptr->func_mode == CAPI_MODE16_4x25G_NRZ_TO_2X53G_PAM_100G_KP4 && (config_info_ptr->mode_rate == 44 || config_info_ptr->mode_rate == 3)) ||
        (config_info_ptr->func_mode == MODE22_4x53G_PAM_TO_4x53G_PAM && config_info_ptr->mode_rate == 44)
        )
        return true;
    else
        return false;
}

void plp_millenio_configure_LT(capi_an_config_t* an_config_ptr)
{
    switch(an_config_ptr->an_req){
    case CAPI_R_IEEE_10G_KR:
    case CAPI_R_IEEE_40G_KR4:
    case CAPI_R_IEEE_40G_CR4:
        an_config_ptr->lnktrn_info.lnktrn_type = LNKTRN_CL72;
        break;
    case CAPI_R_IEEE_25G_CR1KR1:
    case CAPI_R_IEEE_25G_CRSKRS:
    case CAPI_R_C50G_25G_CR1KR1:
    case CAPI_R_C50G_50G_CR2KR2:
        an_config_ptr->lnktrn_info.lnktrn_type = LNKTRN_CL93;
        break;
    case CAPI_R_BRCM_50G_KP1:
    case CAPI_R_BRCM_100G_KP2:
    case CAPI_R_BRCM_200G_KP4:
        an_config_ptr->lnktrn_info.lnktrn_type = LNKTRN_802_3CD;
        break;
    case CAPI_R_IEEE_100G_CR4:
    case CAPI_R_IEEE_100G_KR4:
        an_config_ptr->lnktrn_info.lnktrn_type = LNKTRN_CL93;
        break;
    case CAPI_R_INCOMPATIBLE:
        break;
    }
}

void configure_Lanes(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr, capi_config_info_t* config_info_ptr)
{

    switch(an_config_ptr->an_req){
    case CAPI_R_IEEE_10G_KR:
    case CAPI_R_IEEE_40G_KR4:
    case CAPI_R_IEEE_40G_CR4:
        break;
    case CAPI_R_IEEE_25G_CR1KR1:
    case CAPI_R_IEEE_25G_CRSKRS:
    case CAPI_R_C50G_25G_CR1KR1:
    case CAPI_R_C50G_50G_CR2KR2:
        break;
    case CAPI_R_BRCM_50G_KP1:
        config_info_ptr->fec_mode = CAPI_FEC_MODE_KP4_FEC;
        if(phy_info_ptr->lane_mask == 0x0f){
            phy_info_ptr->lane_mask = ((1 << 0)|(1 << 1));
        }
        break;
    case CAPI_R_BRCM_100G_KP2:
        phy_info_ptr->lane_mask = (1 << 0);
        config_info_ptr->fec_mode = CAPI_FEC_MODE_KP4_FEC;
        break;
    case CAPI_R_BRCM_200G_KP4:
        config_info_ptr->fec_mode = CAPI_FEC_MODE_KP4_FEC;
        break;
    case CAPI_R_IEEE_100G_CR4:
    case CAPI_R_IEEE_100G_KR4:
        break;
    case CAPI_R_INCOMPATIBLE:
        break;
    }
}

return_result_t set_an_config_from_chip_mode(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr, capi_config_info_t* config_info_ptr)
{
    int num_lanes = line_side_num_lanes(an_config_ptr->an_req);
    int idx;
    uint8_t lane_mask_bk = phy_info_ptr->lane_mask;
    return_result_t ret_val;

#define LANE_0 0
#define LANE_1 1
#define LANE_2 2
#define LANE_3 3

#define LANE_MAKS_0 (1 << 0)
#define LANE_MAKS_1 (1 << 1)
#define LANE_MAKS_2 (1 << 2)
#define LANE_MAKS_3 (1 << 3)
    static uint8_t lane_mask[4] = { LANE_MAKS_0, LANE_MAKS_1, LANE_MAKS_2, LANE_MAKS_3 };

    /* If its not AN mode and function mode so let the chip config proceed */
    if((an_config_ptr->an_req == CAPI_R_INCOMPATIBLE) || !is_an_func_mode(config_info_ptr))
        return RR_SUCCESS;
    configure_Lanes(phy_info_ptr, an_config_ptr, config_info_ptr);
    /* For 2 lane modes, AN can be configured only on the lane 0 and lane 2 */
    /* For 4 lane modes, AN can be configured only on lane 0 */
    if((num_lanes == 2 && (phy_info_ptr->lane_mask == LANE_MAKS_1 || phy_info_ptr->lane_mask == LANE_MAKS_3)) ||
        (num_lanes == 4 && (phy_info_ptr->lane_mask == LANE_MAKS_1 || phy_info_ptr->lane_mask == LANE_MAKS_2 || phy_info_ptr->lane_mask == LANE_MAKS_3))){
            return RR_ERROR_WRONG_INPUT_VALUE;
    }
    if(!validate_an_mode(an_config_ptr, config_info_ptr)){
        return RR_ERROR_WRONG_INPUT_VALUE;
    } else if(!validate_an_fec(an_config_ptr)){
        return RR_ERROR_WRONG_INPUT_VALUE;
    }
    if(an_config_ptr->auto_neg_on != 0)
        an_config_ptr->lnktrn_info.lnktrn_en = 1;
    else 
        an_config_ptr->lnktrn_info.lnktrn_en = 0;
    plp_millenio_configure_LT(an_config_ptr);

    for(idx=0; idx < 4; idx++){
        int lane_id_mask =(phy_info_ptr->lane_mask & (0x1 << idx));
        capi_phy_info_t phy;
        uint8_t cl_init;

        memcpy((void *)&phy, phy_info_ptr, sizeof(capi_phy_info_t));
        phy.lane_mask = (0x1 << idx);
        /* millenio PLANNED: more lanes in millenio */
        /* For one lane mode AN can configure on any lane, */
        /* For 2 lane mode AN can configure on lane 0 and 2 */
        /* For 4 lane mode AN can configure on lane 0 only */
        if (  
            ( (num_lanes == 1) && lane_id_mask ) ||
            ( (num_lanes == 2) && (lane_id_mask == LANE_MAKS_0 || lane_id_mask == LANE_MAKS_2)) ||
            ( (num_lanes == 4) && (lane_id_mask == LANE_MAKS_0))
            ) {
                phy_info_ptr->base_addr = plp_millenio_get_bbaddr_top_pam(idx);
                hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_AUTO_NEG, an_config_ptr->auto_neg_on);
        }
        /*Config Link training interface*/
        phy_info_ptr->base_addr = plp_millenio_get_bbaddr_top_pam(idx);
        if(an_config_ptr->lnktrn_info.lnktrn_en == 1){
            hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LINK_TRAINING, (an_config_ptr->lnktrn_info.lnktrn_type + 1));
            if (an_config_ptr->lnktrn_info.lnktrn_type == LNKTRN_802_3CD) {
                hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_FRAME_SIZE, an_config_ptr->lnktrn_info.cfg.pam_802_3.lnktrn_frm_size);
                hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_INIT_COND, an_config_ptr->lnktrn_info.cfg.pam_802_3.lnktrn_init_cond);
            } else {
                cl_init = ((an_config_ptr->lnktrn_info.cfg.nrz_cl.lnktrn_cl_preset == LNKTRN_CL_PRESET_EN) ? 1 : 0) << 1 | ((an_config_ptr->lnktrn_info.cfg.nrz_cl.lnktrn_cl_init == LNKTRN_CL_INIT_EN) ? 1 : 0);
                hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_FRAME_SIZE, 0);
                hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_INIT_COND, cl_init);
            }
        }   
        else {
            hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LINK_TRAINING, 0);
            hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_FRAME_SIZE, 0);
            hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_INIT_COND, 0);
        }

    }
    return RR_SUCCESS;
}

return_result_t plp_millenio_capi_set_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr)
{
    int num_lanes = line_side_num_lanes(an_config_ptr->an_req);
    int idx;
    uint8_t lane_mask_bk = phy_info_ptr->lane_mask;
    return_result_t ret_val;
    capi_config_info_t config_info_ptr;
#define LANE_0 0
#define LANE_1 1
#define LANE_2 2
#define LANE_3 3

#define LANE_MAKS_0 (1 << 0)
#define LANE_MAKS_1 (1 << 1)
#define LANE_MAKS_2 (1 << 2)
#define LANE_MAKS_3 (1 << 3)
    static uint8_t lane_mask[4] = { LANE_MAKS_0, LANE_MAKS_1, LANE_MAKS_2, LANE_MAKS_3 };

    CAPI_LOG_FUNC("plp_millenio_capi_set_an_config", phy_info_ptr);
    CAPI_LOG_AN_CONFIG(an_config_ptr);

    /* For 2 lane modes, AN can be configured only on the lane 0 and lane 2 */
    /* For 4 lane modes, AN can be configured only on lane 0 */
    if((num_lanes == 2 && (phy_info_ptr->lane_mask == LANE_MAKS_1 || phy_info_ptr->lane_mask == LANE_MAKS_3)) ||
        (num_lanes == 4 && (phy_info_ptr->lane_mask == LANE_MAKS_1 || phy_info_ptr->lane_mask == LANE_MAKS_2 || phy_info_ptr->lane_mask == LANE_MAKS_3))){
            return RR_ERROR_WRONG_INPUT_VALUE;
    }
    /*    if(an_config_ptr->auto_neg_on != 0) { */
    if((ret_val = plp_millenio_capi_get_config(phy_info_ptr, &config_info_ptr)) != RR_SUCCESS){
        return ret_val;
    } else if(!validate_an_mode(an_config_ptr, &config_info_ptr)){
        return RR_ERROR_WRONG_INPUT_VALUE;
    } else if(!validate_an_fec(an_config_ptr)){
        return RR_ERROR_WRONG_INPUT_VALUE;
    }
    if(an_config_ptr->auto_neg_on != 0)
        an_config_ptr->lnktrn_info.lnktrn_en = 1;
    else 
        an_config_ptr->lnktrn_info.lnktrn_en = 0;
    plp_millenio_configure_LT(an_config_ptr);
    /*    } */

    for(idx=0; idx < 4; idx++){
        int lane_id_mask =(phy_info_ptr->lane_mask & (0x1 << idx));
        capi_phy_info_t phy;
        memcpy((void *)&phy, phy_info_ptr, sizeof(capi_phy_info_t));
        phy.lane_mask = (0x1 << idx);
        /* For one lane mode AN can configure on any lane, */
        /* For 2 lane mode AN can configure on lane 0 and 2 */
        /* For 4 lane mode AN can configure on lane 0 only */
        if (  
            ( (num_lanes == 1) && lane_id_mask ) ||
            ( (num_lanes == 2) && (lane_id_mask == LANE_MAKS_0 || lane_id_mask == LANE_MAKS_2)) ||
            ( (num_lanes == 4) && (lane_id_mask == LANE_MAKS_0))
            ) {

                capi_fw_lane_config_t capi_lane_cfg;

                if((ret_val = plp_millenio_capi_get_fw_lane_config(&phy,&capi_lane_cfg)) != RR_SUCCESS) {
                    return ret_val;
                }
                capi_lane_cfg.auto_neg_on = an_config_ptr->auto_neg_on;
                capi_lane_cfg.an_req = an_config_ptr->an_req;
                capi_lane_cfg.an_fec = an_config_ptr->an_fec;

                if((ret_val = plp_millenio_capi_set_fw_lane_config(&phy,&capi_lane_cfg)) != RR_SUCCESS){
                    return ret_val;
                }
        }
        /* NOTE: This is the case where link training is not enabled and want to store the link training config in GPR  */
        if(an_config_ptr->lnktrn_info.lnktrn_en != 1){
            uint8_t cl_init;
            /*return_result_t return_result = RR_ERROR_WRONG_INPUT_VALUE; */
            /*Config Link training interface*/
            phy_info_ptr->base_addr = plp_millenio_get_bbaddr_top_pam(idx);
            hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LINK_TRAINING, (an_config_ptr->lnktrn_info.lnktrn_type + 1));
            if (an_config_ptr->lnktrn_info.lnktrn_type == LNKTRN_802_3CD) {
                hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_FRAME_SIZE, an_config_ptr->lnktrn_info.cfg.pam_802_3.lnktrn_frm_size);
                hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_INIT_COND, an_config_ptr->lnktrn_info.cfg.pam_802_3.lnktrn_init_cond);
            } else {
                cl_init = ((an_config_ptr->lnktrn_info.cfg.nrz_cl.lnktrn_cl_preset == LNKTRN_CL_PRESET_EN) ? 1 : 0) << 1 | ((an_config_ptr->lnktrn_info.cfg.nrz_cl.lnktrn_cl_init == LNKTRN_CL_INIT_EN) ? 1 : 0);
                hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_FRAME_SIZE, 0);
                hsip_wr_field_(phy_info_ptr, COMMON_LW_LANE_CONFIG1_REG, LW_LNK_TRN_INIT_COND, cl_init);
            }
        } else {
            if ((ret_val = plp_millenio_capi_set_link_training_info(&phy, &an_config_ptr->lnktrn_info)) != RR_SUCCESS) {
                return ret_val;
            }
        }
    }

    return RR_SUCCESS;
}

return_result_t capi_enable_an(capi_phy_info_t* phy_info_ptr, uint32_t* auto_neg_on)
{
    return_result_t ret_val;
    capi_an_config_t an_config_ptr;

    CAPI_LOG_FUNC("capi_enable_an", phy_info_ptr);
    CAPI_LOG_INFO("auto_neg_on : %d\n", *auto_neg_on);
    if((ret_val = plp_millenio_capi_get_an_config(phy_info_ptr, &an_config_ptr)) != RR_SUCCESS) {
        return ret_val;
    }
    an_config_ptr.auto_neg_on = *auto_neg_on;
    return plp_millenio_capi_set_an_config(phy_info_ptr, &an_config_ptr);
}

capi_lw_an_req_t plp_millenio_bpether_stat_to_anstat (uint16_t val)
{
    if(((CAPI_BP_AN_ABILITY | CAPI_TENGBASE_KR) & val) == ((CAPI_BP_AN_ABILITY | CAPI_TENGBASE_KR))) {
        return CAPI_R_IEEE_10G_KR;
    } else  if(((CAPI_BP_AN_ABILITY | CAPI_FORTYGBASE_KR4) & val) == (CAPI_BP_AN_ABILITY | CAPI_FORTYGBASE_KR4)){
        return CAPI_R_IEEE_40G_KR4;
    } else  if(((CAPI_BP_AN_ABILITY | CAPI_FORTYGBASE_CR4) & val) == (CAPI_BP_AN_ABILITY | CAPI_FORTYGBASE_CR4))  {
        return CAPI_R_IEEE_40G_CR4;
    } else  if(((CAPI_BP_AN_ABILITY |  CAPI_ONEHUNDREDGBASE_KR4) & val) == (CAPI_BP_AN_ABILITY | CAPI_ONEHUNDREDGBASE_KR4)){
        return CAPI_R_IEEE_100G_KR4;
    } else  if(((CAPI_BP_AN_ABILITY |  CAPI_ONEHUNDREDGBASE_CR4) & val) == (CAPI_BP_AN_ABILITY |  CAPI_ONEHUNDREDGBASE_CR4)){
        return CAPI_R_IEEE_100G_CR4;
    } else  if(((CAPI_BP_AN_ABILITY | CAPI_TWENTYFIVEGBASE_KRSCRS) & val) == (CAPI_BP_AN_ABILITY | CAPI_TWENTYFIVEGBASE_KRSCRS)){
        return CAPI_R_IEEE_25G_CRSKRS;
    } else  if(((CAPI_BP_AN_ABILITY | CAPI_TWENTYFIVEGBASE_KRCR) & val) == (CAPI_BP_AN_ABILITY | CAPI_TWENTYFIVEGBASE_KRCR)){
        return CAPI_R_IEEE_25G_CR1KR1;
    } else {
        return CAPI_R_INCOMPATIBLE;
    }
}

capi_lw_an_req_t plp_millenio_cg50_brcm_stat_to_an_stat(uint16_t val)
{
    if(val & CAPI_C50G_25G_CR1KR1){
        return CAPI_R_C50G_25G_CR1KR1;
    } else if(val & CAPI_C50G_50G_CR2KR2){
        return CAPI_R_C50G_50G_CR2KR2;
    } else if(val & CAPI_BRCM_50G_KP1){
        return CAPI_R_BRCM_50G_KP1;
    } else if(val & CAPI_BRCM_100G_KP2){
        return CAPI_R_BRCM_100G_KP2;
    } else if(val & CAPI_BRCM_200G_KP4){
        return CAPI_R_BRCM_200G_KP4;
    }
}

return_result_t plp_millenio_capi_get_an_status( capi_phy_info_t* phy_info_ptr, capi_an_status_info_t* an_status_info_ptr )
{
    return RR_SUCCESS;
}
#endif


#ifdef ENABLE_BH
return_result_t plp_millenio_capi_prbs_error_analyzer_proj(capi_phy_info_t* phy_info_ptr, uint16_t prbs_err_fec_size, uint8_t hist_errcnt_thresh, uint32_t timeout_s)
{
    CAPI_LOG_FUNC("plp_millenio_capi_prbs_error_analyzer_proj", phy_info_ptr);
    CAPI_LOG_INFO("prbs_err_fec_size : %d hist_errcnt_thresh : %d timeout_s : %d\n", prbs_err_fec_size, hist_errcnt_thresh, timeout_s);
    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
        return plp_millenio_capi_client_prbs_error_analyzer_proj(phy_info_ptr, prbs_err_fec_size, hist_errcnt_thresh, timeout_s);
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_capi_lw_prbs_error_analyzer_proj(phy_info_ptr, (capi_prbs_error_proj_cmd_t)hist_errcnt_thresh, prbs_err_fec_size);
    else
        return RR_ERROR_WRONG_INPUT_VALUE;
}
#endif


#define CORE_RDY_TIMER  400  /*4sec for bringup stage*/

return_result_t plp_millenio_util_wait_for_BH_uc_ready(capi_phy_info_t* phy_info_ptr)
{
    srds_access_t  core_sa__;
    srds_access_t *sa__ = &core_sa__;
    err_code_t err;
    phy_info_t cl_phy;

    memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
    core_sa__ = plp_millenio_capi_util_get_client_access_address(&cl_phy, 0);

    err = plp_millenio_blackhawk_millenio_wait_uc_active(sa__);

    if (err == ERR_CODE_MICRO_INIT_NOT_DONE)
    {
        /* ucode version mismatch */
        return RR_ERROR_BH_UC_NOT_READY;
    }
    else
        return RR_SUCCESS;
}

return_result_t plp_millenio_util_get_BH_uc_version(capi_phy_info_t* phy_info_ptr, uint16_t* ptr_ver_maj, uint8_t* ptr_min_ver) 
{
    srds_access_t  core_sa__;
    srds_access_t *sa__ = &core_sa__;
    err_code_t __err;
    uint8_t error_seen = 0;
    uint16_t   ucode_version_major;
    uint8_t    ucode_version_minor;
    phy_info_t cl_phy;

    memcpy(&cl_phy, phy_info_ptr, sizeof(phy_info_t));
    core_sa__ = plp_millenio_capi_util_get_client_access_address(&cl_phy, 0);
    CAPI_CLIENT_EFUN(plp_millenio_blackhawk_millenio_init_blackhawk_millenio_info(sa__));

    CHECK_ERR(ucode_version_major = rdcv_common_ucode_version());
    CHECK_ERR(ucode_version_minor = rdcv_common_ucode_minor_version());

    *ptr_ver_maj = ucode_version_major;
    *ptr_min_ver = ucode_version_minor;

    if(error_seen == 0)
        return RR_SUCCESS;
    else
        return RR_ERROR_WRONG_INPUT_VALUE;
}

return_result_t plp_millenio_capi_util_wait_for_uc_ready(capi_phy_info_t* phy_info_ptr)
{
    uint32_t pkg_id;
    uint16_t core_rdy_mask=0, core_rdy_time=0, reg_uc_rdy;

    capi_phy_info_t capi_phy;

    plp_millenio_util_memset((void *)&capi_phy, 0, sizeof(capi_phy_info_t));
    memcpy((void *)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.base_addr = OCTAL_TOP_REGS;

    pkg_id = plp_millenio_util_get_package_id(&capi_phy);

    if(pkg_id==0x81724) {

#ifdef MILLENIO_LW_ONLY
        core_rdy_mask = 0xB;
#else
        core_rdy_mask = 0x7F;
#endif
    } else {
        core_rdy_mask = 0x1F;
    }
    /*Check and Wait the cores are ready to receive new config*/
    ERR_HSIP(reg_uc_rdy = (uint16_t) hsip_rd_reg_(&capi_phy, UC_READY_REG));
    while(((reg_uc_rdy&core_rdy_mask) != core_rdy_mask) &&  (core_rdy_time<CORE_RDY_TIMER)) {
        plp_millenio_delay_ms(10);
        core_rdy_time++;
        ERR_HSIP(reg_uc_rdy = (uint16_t) hsip_rd_reg_(&capi_phy, UC_READY_REG));
    }

    if(core_rdy_time>=CORE_RDY_TIMER){
        PRINT_DIAG_OUT(("Fail: Core isn't ready 0x%x \r\n", hsip_rd_reg_(&capi_phy, UC_READY_REG) ));
        return  RR_ERROR_MGMT_UC_NOT_READY;
    }
    else
        return RR_SUCCESS;
}

return_result_t plp_millenio_util_check_BH_and_Mgmt_UC_status(capi_phy_info_t* phy_info_ptr)
{
    return_result_t retval; 
    phy_info_t      fw_phy;
    uint8_t phy_num = 0;
    uint8_t num_of_phy = 2;
    uint32_t phy_id;

    /* check UC_READY to make sure the chip boot up successfully */
    retval = plp_millenio_capi_util_wait_for_uc_ready(phy_info_ptr);
    if (retval != RR_SUCCESS){
        CAPI_LOG_ERROR("uc not ready!\n");
        return RR_ERROR_MGMT_UC_NOT_READY;
    }

    /* Check BH UC ready */
    memcpy((void *)&fw_phy, phy_info_ptr, sizeof(phy_info_t));
    fw_phy.base_addr = 0x00;
    phy_id = phy_info_ptr->phy_id;

    if (plp_millenio_util_get_package_id(phy_info_ptr) == 0x81724)
    {
        num_of_phy = 4;
    }
    else {
        num_of_phy = 2;
    }

    for (phy_num = 0; phy_num < num_of_phy; phy_num++){
        CAPI_LOG_INFO("plp_millenio_capi_set_config( phy = %x )\n", phy_num);
        fw_phy.phy_id = phy_id + phy_num;
        CAPI_LOG_INFO("plp_millenio_capi_set_config( phy_id = %x )\n", fw_phy.phy_id);

        CAPI_LOG_INFO(("Calling plp_millenio_util_wait_for_BH_uc_ready...\n"));
        retval = plp_millenio_util_wait_for_BH_uc_ready(&fw_phy);
        if(retval == RR_ERROR_BH_UC_NOT_READY)
        {
            CAPI_LOG_ERROR("BH UC not ready!\n");
            return retval;
        }
    }

    return RR_SUCCESS;

}

return_result_t plp_millenio_capi_util_check_avs_wait_for_config(capi_phy_info_t* phy_info_ptr)
{
    chip_top_chip_rvtmon_avs_reg_t chip_top_chip_rvtmon_avs_reg;  
    ocw_default_mode_reg_t default_mode;
    
    capi_phy_info_t capi_phy;

    plp_millenio_util_memset((void *)&capi_phy, 0, sizeof(capi_phy_info_t));
    memcpy((void *)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));
    capi_phy.base_addr = OCTAL_TOP_REGS;
    ERR_HSIP(default_mode.words = (uint16_t) hsip_rd_reg_(&capi_phy, OCW_DEFAULT_MODE_REG));
    ERR_HSIP(chip_top_chip_rvtmon_avs_reg.words = (uint16_t) hsip_rd_reg_(&capi_phy, CHIP_TOP_CHIP_RVTMON_AVS_STATUS));
    if((chip_top_chip_rvtmon_avs_reg.fields.wait_for_avs_config==0x1) &&
      (default_mode.fields.avs_enable==0x1)) {
        PRINT_DIAG_OUT(("Fail: AVS waiting for config 0x%x \r\n", hsip_rd_reg_(&capi_phy,  CHIP_TOP_CHIP_RVTMON_AVS_STATUS)) );
        return  RR_ERROR;
    }
    return RR_SUCCESS;
   
}

return_result_t plp_millenio_capi_spi_eeprom_ready(capi_phy_info_t* phy_info_ptr){

    return plp_millenio_spi_eeprom_ready(phy_info_ptr);

}

/* for each PHYs disable SPI boot by setting the bit gp_regs0_63_reg[0], named booten_in_sel to 1
   For each PHY assert the self_clear soft_reset bit
*/
return_result_t plp_millenio_capi_pre_mdio_download(capi_phy_info_t* phy_info_ptr)
{
    uint32_t pkg_id = 0;
    uint32_t phy_num = 0;
    phy_info_t fw_phy;
    capi_chip_info_t capi_chip_info;
    return_result_t ret_val = RR_SUCCESS;

    CAPI_LOG_FUNC("plp_millenio_capi_pre_mdio_download", phy_info_ptr);

    plp_millenio_util_memset(&fw_phy, 0, sizeof(phy_info_t));
    memcpy(&fw_phy, phy_info_ptr, sizeof(phy_info_t));

    pkg_id = plp_millenio_util_get_package_id(&fw_phy);


    if(pkg_id==0x81724){
        phy_num = 4;
    }
    else {
        phy_num = 2;
    }
   
    fw_phy.base_addr = OCTAL_TOP_REGS;
    hsip_wr_field_(&fw_phy, GP0_FW_CHIP_GP_CNFG_REG , CHIP_SOFT_RESET, 0x1);

    fw_phy.phy_id = phy_info_ptr->phy_id + phy_num -1;
    ret_val = plp_millenio_capi_get_chip_info(&fw_phy, &capi_chip_info);

    return ret_val;
}


/**
 * @brief      plp_millenio_capi_set_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
 * @details    capi function to enable or disable test patterns like SSPRQ or QPRBS13
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr : phy_info containing port and core_ip
 * @param      patt_cfg_ptr : pattern configuration
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_capi_set_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
{
    return_result_t ret_code = RR_ERROR_WRONG_INPUT_VALUE;
    capi_pcs_fixpatt_info_t pcs_fixpatt_info;
    capi_prbs_info_t prbs_info;
    CAPI_LOG_FUNC("plp_millenio_capi_set_test_pattern_enable", phy_info_ptr);

    plp_millenio_util_memset((void*)&pcs_fixpatt_info, 0, sizeof(capi_pcs_fixpatt_info_t));
    plp_millenio_util_memset((void*)&prbs_info, 0, sizeof(capi_prbs_info_t));

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
    {
        if (patt_cfg_ptr->type == PCS_SCRM_IDLE) {
            pcs_fixpatt_info.direction = DIR_INGRESS;
            pcs_fixpatt_info.enable = patt_cfg_ptr->enable;
            pcs_fixpatt_info.pattern_type = CAPI_FIX_PATT_IDLE;
            ret_code = plp_millenio_pcs_set_fixpatt_enable(phy_info_ptr, (&pcs_fixpatt_info));
        } else if (patt_cfg_ptr->type == KP4_PRBS) {
            if (patt_cfg_ptr->enable == CAPI_ENABLE) {
                prbs_info.direction = DIR_INGRESS;
                prbs_info.ptype = CAPI_PRBS_KP4_CLIENT;
                ret_code = plp_millenio_kp4_set_prbs_config(phy_info_ptr, (&prbs_info));
                if (ret_code != RR_SUCCESS) return ret_code;
            }
            prbs_info.direction = DIR_INGRESS;
            prbs_info.op.pen.enable = patt_cfg_ptr->enable;
            prbs_info.ptype = CAPI_PRBS_KP4_CLIENT;
            ret_code = plp_millenio_kp4_set_prbs_enable(phy_info_ptr, (&prbs_info));
        } else {
            ret_code = plp_millenio_client_util_set_test_pattern_enable(phy_info_ptr, patt_cfg_ptr);
        }
    }
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
    {
        if (patt_cfg_ptr->type == PCS_SCRM_IDLE) {
            pcs_fixpatt_info.direction = DIR_EGRESS;
            pcs_fixpatt_info.enable = patt_cfg_ptr->enable;
            pcs_fixpatt_info.pattern_type = CAPI_FIX_PATT_IDLE;
            ret_code = plp_millenio_pcs_set_fixpatt_enable(phy_info_ptr, (&pcs_fixpatt_info));
        } else if (patt_cfg_ptr->type == KP4_PRBS) {
            if (patt_cfg_ptr->enable == CAPI_ENABLE) {
                prbs_info.direction = DIR_EGRESS;
                prbs_info.ptype = CAPI_PRBS_KP4_LINE;
                ret_code = plp_millenio_kp4_set_prbs_config(phy_info_ptr, (&prbs_info));
                if (ret_code != RR_SUCCESS) return ret_code;
            }
            prbs_info.direction = DIR_EGRESS;
            prbs_info.op.pen.enable = patt_cfg_ptr->enable;
            prbs_info.ptype = CAPI_PRBS_KP4_LINE;
            ret_code = plp_millenio_kp4_set_prbs_enable(phy_info_ptr, (&prbs_info));
        } else {
            ret_code = plp_millenio_line_util_set_test_pattern_enable(phy_info_ptr, patt_cfg_ptr);
        }
    }

    return ret_code;
}

/**
 * @brief      plp_millenio_capi_get_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
 * @details    Get test pattern config status will be returned for the given type.
 *             patt_cfg_ptr->type is user input, to be set with the test pattern type
 *             patt_cfg_ptr->enable is output, will be populated with enable status
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr[in] : phy info containing phy_id, core_ip and lane_mask
 * @param      patt_cfg_ptr     :
 *                    type[in]  : pattern type input
 *                  enable[out] : pattern enable status output
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_capi_get_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
{
    return_result_t ret_code = RR_ERROR_WRONG_INPUT_VALUE;
    CAPI_LOG_FUNC("plp_millenio_capi_get_test_pattern_enable", phy_info_ptr);

    if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
    {
        ret_code = plp_millenio_client_util_get_test_pattern_enable(phy_info_ptr, patt_cfg_ptr);
    }
    else if (phy_info_ptr->core_ip == CORE_IP_LW)
    {
        ret_code = plp_millenio_line_util_get_test_pattern_enable(phy_info_ptr, patt_cfg_ptr);
    }

    return ret_code;
}

/**
 * @brief  return_result_t plp_millenio_capi_set_rclk_cnfg(phy_info_t* phy_info, capi_rclk_cfg_t* recclk_ptr);
 *
 * @detail - This is an intermediate function that can be used for selection and
 *           configurations of various rclk plp_millenio_ports. It  will be used by the test cases. 
 *
 * @param[in] phy_info:
 * @param[in] recclk:
 * @return : results
 */
return_result_t plp_millenio_capi_set_rclk_cnfg(phy_info_t* phy_info_ptr, capi_rclk_cfg_t* recclk_ptr )
{
    return_result_t ret_code;

    if(recclk_ptr->rclk_out_pin_sel == ENUM_RCLK_PIN_0) {
        ret_code = plp_millenio_rclk_p0 (phy_info_ptr, recclk_ptr );
    }
    else if (recclk_ptr->rclk_out_pin_sel == ENUM_RCLK_PIN_1) {
        ret_code = plp_millenio_rclk_p1 (phy_info_ptr, recclk_ptr );
    }
    else if (recclk_ptr->rclk_out_pin_sel == ENUM_RCLK_PIN_2) {
        ret_code = plp_millenio_rclk_p2 (phy_info_ptr, recclk_ptr );
    }
    else {
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }

    return ret_code;
}

/**
 * brief  return_result_t plp_millenio_capi_get_rclk_cnfg(phy_info_t* phy_info_ptr, capi_rclk_cfg_t* recclk_ptr)
 *
 * @detail - This routine to get rclk configurion and populates structures,
 *           this can be used to query current rclk0 ,1 and 2 settings. 
 *
 * @param[in]  phy_info:  provide PHY ID info
 * @param[out] recclk_ptr output structure for rclkp settings 
 * @return :   results
 */
return_result_t plp_millenio_capi_get_rclk_cnfg(phy_info_t* phy_info_ptr, capi_rclk_cfg_t* recclk_ptr)
{
    uint16_t bh_recvclk_en;
    uint16_t lw_recvclk_en;
    uint16_t recvdiv_en;
    phy_info_t local_phy_info;

    memcpy(&local_phy_info, phy_info_ptr, sizeof(phy_info_t));
    local_phy_info.base_addr = OCTAL_TOP_REGS;

    if (recclk_ptr->rclk_out_pin_sel == ENUM_RCLK_PIN_0) {
        /* read the registers for rclk 0 and populate the return datastructure*/
        ERR_HSIP(bh_recvclk_en = (int16_t)hsip_rd_reg_(&local_phy_info, MISC_OCTAL_CORE_BH_RECVCLK_EN0_REG));
        ERR_HSIP(lw_recvclk_en = (int16_t)hsip_rd_reg_(&local_phy_info, MISC_OCTAL_CORE_LW_RECVCLK_EN0_REG));
        ERR_HSIP(recvdiv_en    = (int16_t)hsip_rd_reg_(&local_phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG));
        recclk_ptr->rclk_out_pin_sel = ENUM_RCLK_PIN_0;
    }
    else if (recclk_ptr->rclk_out_pin_sel == ENUM_RCLK_PIN_1) {
        /* read the registers for rclk 1 and populate the return datastructure*/
        ERR_HSIP(bh_recvclk_en = (int16_t)hsip_rd_reg_(&local_phy_info, MISC_OCTAL_CORE_BH_RECVCLK_EN1_REG));
        ERR_HSIP(lw_recvclk_en = (int16_t)hsip_rd_reg_(&local_phy_info, MISC_OCTAL_CORE_LW_RECVCLK_EN1_REG));
        ERR_HSIP(recvdiv_en    = (int16_t)hsip_rd_reg_(&local_phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG));
        recclk_ptr->rclk_out_pin_sel = ENUM_RCLK_PIN_1;
    }
    else if (recclk_ptr->rclk_out_pin_sel == ENUM_RCLK_PIN_2) {
        /* read the registers for rclk 2 and populate the return datastructure*/
        ERR_HSIP(bh_recvclk_en = (int16_t)hsip_rd_reg_(&local_phy_info, MISC_OCTAL_CORE_BH_RECVCLK_EN2_REG));
        ERR_HSIP(lw_recvclk_en = (int16_t)hsip_rd_reg_(&local_phy_info, MISC_OCTAL_CORE_LW_RECVCLK_EN2_REG));
        ERR_HSIP(recvdiv_en    = (int16_t)hsip_rd_reg_(&local_phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG));
        recclk_ptr->rclk_out_pin_sel = ENUM_RCLK_PIN_2;
    }
    else {

        return RR_ERROR_WRONG_INPUT_VALUE;
    }


    if (bh_recvclk_en != 0 || lw_recvclk_en != 0)
        recclk_ptr->rclk_enable = 1;
    else
        recclk_ptr->rclk_enable = 0;


    if (bh_recvclk_en) {
        recclk_ptr->rclk_side = RCLK_CLIENT;
        recclk_ptr->rclk_ln_mask = bh_recvclk_en;
    }
    else if (lw_recvclk_en) {
        recclk_ptr->rclk_side = RCLK_LINE;
        recclk_ptr->rclk_ln_mask = lw_recvclk_en;
    }
    else {
        recclk_ptr->rclk_side = RCLK_CLIENT;
        recclk_ptr->rclk_ln_mask = 0;
    }

    if ((recvdiv_en & 0x7) != 0)
        recclk_ptr->rclk_div_ratio = recvdiv_en & 0x7;
    else
        recclk_ptr->rclk_div_ratio = (recvdiv_en & 0x70) >> 4;


    return RR_SUCCESS;
}

/**
 * @brief  return_result_t plp_millenio_capi_set_rclk_squelch(phy_info_t* phy_info, capi_squelch_rclk_cfg_t* recclk_ptr);
 * @detail - This is an intermediate function used by the test cases.
 *
 * @public : yes
 * @private: no
 *
 * @param[in] phy_info:  provide PHY ID info
 * @param[in] recclk_ptr
 * @return : results
 */
return_result_t plp_millenio_capi_set_rclk_squelch(phy_info_t* phy_info_ptr, capi_squelch_rclk_cfg_t* recclk_ptr )
{
    if(recclk_ptr->rclk_out_pin_sel == ENUM_RCLK_PIN_0) {
        plp_millenio_rclk_p0_squelch (phy_info_ptr, recclk_ptr );
    }
    else if (recclk_ptr->rclk_out_pin_sel == ENUM_RCLK_PIN_1) {
        plp_millenio_rclk_p1_squelch (phy_info_ptr, recclk_ptr );
    }
    else if (recclk_ptr->rclk_out_pin_sel == ENUM_RCLK_PIN_2) {
        plp_millenio_rclk_p2_squelch (phy_info_ptr, recclk_ptr );
    }
    else {

        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    return RR_SUCCESS;
}

/**
 * @brief  return_result_t plp_millenio_capi_get_rclk_squelch(phy_info_t* phy_info, capi_squelch_rclk_cfg_t* recclk_ptr);
 * @detail - This is an intermediate function used by the test cases.
 *
 * @public : yes
 * @private: no
 *
 * @param[in] phy_info:  provide PHY ID info
 * @param[in] recclk_ptr
 * @return : results
 */
return_result_t plp_millenio_capi_get_rclk_squelch(phy_info_t* phy_info_ptr, capi_squelch_rclk_cfg_t* recclk_ptr)
{
    uint16_t recvdiv_en;
    phy_info_t local_phy_info;

    memcpy(&local_phy_info, phy_info_ptr, sizeof(phy_info_t));
    local_phy_info.base_addr = OCTAL_TOP_REGS;

    if (recclk_ptr->rclk_out_pin_sel == ENUM_RCLK_PIN_0) {
        /* read the registers for rclk 0 and populate the return datastructure*/
        ERR_HSIP(recvdiv_en = (int16_t)hsip_rd_reg_(&local_phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG));
    }
    else if (recclk_ptr->rclk_out_pin_sel == ENUM_RCLK_PIN_1) {
        /* read the registers for rclk 1 and populate the return datastructure*/
        ERR_HSIP(recvdiv_en = (int16_t)hsip_rd_reg_(&local_phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG));
    }
    else if (recclk_ptr->rclk_out_pin_sel == ENUM_RCLK_PIN_2) {
        /* read the registers for rclk 2 and populate the return datastructure*/
        ERR_HSIP(recvdiv_en = (int16_t)hsip_rd_reg_(&local_phy_info, MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG));
    }
    else {

        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    recclk_ptr->rclk_squelch = (recvdiv_en & 0x8) || (recvdiv_en & 0x80) ? ENUM_UNSQUELCH : ENUM_SQUELCH;

    return RR_SUCCESS;
}

/**
 * @brief    plp_millenio_capi_set_voltage_config(capi_phy_info_t*        phy_info_ptr,
 *                               capi_avs_config_info_t* avs_config_info_ptr)
 * @details  This API is used to set the fixed volatge 
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  avs_config_info_ptr: this pointer contains AVS mode configuration defined by capi_avs_mode_config_info_t
 * 
 * @return     returns the result of the called methode/function
 */
return_result_t plp_millenio_capi_set_voltage_config(capi_phy_info_t*             phy_info_ptr,
                                    capi_fixed_voltage_config_info_t* fixed_config_ptr)
{
    chip_top_fixed_voltage_config_reg_t chip_top_fixed_voltage_config_reg;
    uint16_t value = 0;
    capi_phy_info_t fw_phy;
    uint32_t try_cnt =0;

    plp_millenio_util_memset(&fw_phy, 0, sizeof(phy_info_t));
    memcpy(&fw_phy, phy_info_ptr, sizeof(phy_info_t));

    chip_top_fixed_voltage_config_reg.words = 0;
    chip_top_fixed_voltage_config_reg.fields.fixed_enable = fixed_config_ptr->fixed_voltage_enable;    
   
    
    if((fixed_config_ptr->fixed_voltage==0) || (fixed_config_ptr->fixed_voltage < 500)){
        value = 500;
    }
    else {
        value = fixed_config_ptr->fixed_voltage;
    }

    hsip_wr_reg_(&fw_phy, CHIP_TOP_CHIP_FIXED_VOLTAGE_INPUT_REG, value);
    hsip_wr_reg_(&fw_phy, CHIP_TOP_CHIP_FIXED_VOLTAGE_CONFIG_REG,  chip_top_fixed_voltage_config_reg.words);
    CAPI_DEBUG_PRINTF(" capi_set_fixed voltage_config:%x\n", chip_top_fixed_voltage_config_reg.words);

    do  {
        ERR_HSIP(chip_top_fixed_voltage_config_reg.words = (uint16_t)hsip_rd_reg_(&fw_phy, CHIP_TOP_CHIP_FIXED_VOLTAGE_CONFIG_REG));
        if ((chip_top_fixed_voltage_config_reg.fields.fixed_enable==0) && (chip_top_fixed_voltage_config_reg.fields.set_status==1)){
           hsip_wr_reg_(&fw_phy, CHIP_TOP_CHIP_FIXED_VOLTAGE_CONFIG_REG,  0x0);
          return(RR_SUCCESS);

       }
       plp_millenio_delay_ms(100);
       try_cnt++;
    } while( try_cnt < 100);

    if(try_cnt >=100) {
        return(RR_ERROR);
    }
     hsip_wr_reg_(&fw_phy, CHIP_TOP_CHIP_FIXED_VOLTAGE_CONFIG_REG,  0x0);
     return(RR_SUCCESS);
}

return_result_t plp_millenio_capi_set_rsfec_patt_gen(capi_phy_info_t* phy_info_ptr, int enable)
{
    return_result_t ret = RR_SUCCESS;
    CAPI_LOG_FUNC("capi_set_patt_gen", phy_info_ptr);
    CAPI_LOG_INFO("enable : %s tx \n", plp_millenio_util_capi_switch_str(enable));

   
    if(phy_info_ptr->core_ip == CORE_IP_ALL)
    {
        ret = plp_millenio_capi_send_fw_command(phy_info_ptr, 0, phy_info_ptr->lane_mask, (enable)?CAPI_FW_CMD_ENABLE_PATT_GEN:CAPI_FW_CMD_DISABLE_PATT_GEN);
    } else  {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }
    return ret;
}

return_result_t plp_millenio_capi_set_fec_override(capi_phy_info_t* phy_info_ptr, capi_fec_override_t* overide_fec)
{
    return_result_t ret = RR_SUCCESS;
    capi_phy_info_t fw_phy;
    octal_port_mode_config_override_fec_reg_t overide_fec_val;

    CAPI_LOG_FUNC("plp_millenio_capi_set_fec_override", phy_info_ptr);
    /*CAPI_LOG_INFO("enable : %s tx \n", plp_millenio_util_capi_switch_str(enable));*/
    
    plp_millenio_util_memset(&fw_phy, 0, sizeof(phy_info_t));
    memcpy(&fw_phy, phy_info_ptr, sizeof(phy_info_t));
    if(phy_info_ptr->core_ip == CORE_IP_ALL)
    {
        
        overide_fec_val.fields.host_fec_type = overide_fec->host_fec;
        overide_fec_val.fields.line_fec_type = overide_fec->line_fec;
        overide_fec_val.fields.igr_fec_term = overide_fec->ingress_term_regen;
        overide_fec_val.fields.egr_fec_term = overide_fec->egress_term_regen;
        overide_fec_val.fields.rsvd = 0;
    
        hsip_wr_reg_(&fw_phy, OCW_CHIP_CONFIG_OVERRIDE_FEC, overide_fec_val.words);
        ret = plp_millenio_capi_send_fw_command(phy_info_ptr, 0, phy_info_ptr->lane_mask, CAPI_FW_CMD_OVERRIDE_FEC);
    } else  {
        CAPI_LOG_ERROR("Wrong core ip : %d\n", phy_info_ptr->core_ip);
        return (RR_ERROR_WRONG_INPUT_VALUE);
    }
    return ret;
}


/**
* @brief    plp_millenio_capi_fw_upgrade(capi_phy_info_t* phy_info_ptr,
*                         capi_download_info_t* download_info_ptr)
* @details  This API is used to upgrading firmware at the flash but not boot from flash 
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  download_info_ptr: This pointer did not return download status because this API only download firmware
*              please use plp_millenio_capi_get_download_status to get download status.
* 
* @return     returns the result of the called methode/function, either RR_ERROR or RR_SUCCESS
*/
return_result_t plp_millenio_capi_fw_upgrade(capi_phy_info_t* phy_info_ptr,
    capi_download_info_t* download_info_ptr)
{
    return_result_t ret = RR_SUCCESS;
    capi_chip_info_t capi_chip_info;
    capi_phy_info_t capi_phy = {0};



    memcpy((void *)&capi_phy, phy_info_ptr, sizeof(capi_phy_info_t));

    CAPI_LOG_FUNC("plp_millenio_capi_download", &capi_phy);
    CAPI_LOG_INFO("mode : %s\n", plp_millenio_util_capi_download_mode_str(download_info_ptr->mode));
    
    if( plp_millenio_capi_get_chip_info(&capi_phy, &capi_chip_info) != RR_SUCCESS) {
        CAPI_LOG_ERROR("get chip info failed\n");
        return RR_ERROR;
    }

   
    if((download_info_ptr->image_info.image_ptr == NULL) || (download_info_ptr->image_info.image_size==0)) {
        
       ret=  _plp_millenio_capi_fw_upgrade(&capi_phy, &plp_millenio_wholeimage_spi[0], sizeof(plp_millenio_wholeimage_spi));   
         
    }
    else {
           
       ret = _plp_millenio_capi_fw_upgrade(&capi_phy, download_info_ptr->image_info.image_ptr, download_info_ptr->image_info.image_size);
          
    }

   if (ret!=RR_SUCCESS){
       CAPI_LOG_ERROR("upgrade failed \n");
   }
   
    return ret;
}

/**
 * @brief      plp_millenio_capi_intr_enable_set (capi_phy_info_t* phy_info_ptr, uint32_t intr_type, uint32_t enable)
 * @details    This API is used to set chip + port INTR enable config 
 *             Using LW physical lane_mask for identifying PORT 
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  intr_type: one-hot indication INTR catagory (chip + port) to be addressed here 
 *             using enum <capi_intr_type_t>
 * @param[in]  enable: active high one-hot based propagation enable to be addressed here 
 *             using enum <capi_intr_type_t>
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_intr_enable_set (capi_phy_info_t* phy_info_ptr, uint32_t intr_type, uint32_t enable)
{
    capi_phy_info_t capi_phy;
    uint16_t chip_intr_enable=0, port_intr_enable=0;
    uint16_t chip_intr_type=0, port_intr_type=0;
    uint8_t port_mask=0;

    plp_millenio_util_memcpy ((void*)(&capi_phy), phy_info_ptr, sizeof(capi_phy_info_t));
    chip_intr_type   = (uint16_t) (intr_type & CAPI_INTR_TYPE_CHIP);
    port_intr_type   = (uint16_t) ((intr_type & CAPI_INTR_TYPE_PORT) >> CAPI_INTR_TYPE_PORT_OFFSET);
    chip_intr_enable = (uint16_t) (enable & CAPI_INTR_TYPE_CHIP);
    port_intr_enable = (uint16_t) ((enable & CAPI_INTR_TYPE_PORT) >> CAPI_INTR_TYPE_PORT_OFFSET);

    if ((phy_info_ptr->lane_mask == 0) && port_intr_type) {
        CAPI_LOG_ERROR("Invalid Lane Mask for PORT based INTR catagory. %d \n", phy_info_ptr->lane_mask);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    if (chip_intr_type | port_intr_type) {
        /* Chip Level INTR */
        if (chip_intr_type) {
            ERR_FUNC ( plp_millenio_capi_chip_irq_ena_set ((&capi_phy), chip_intr_type, chip_intr_enable) );
        }

        /* Port Level INTR */
        if (port_intr_type) {
            if ((port_mask = plp_millenio_util_get_port_mask(&capi_phy)) == 0) {
                CAPI_LOG_ERROR("Invalid Port Mask retrieved for PORT based INTR catagory. core_ip=%d, lane_mask=%d \n", phy_info_ptr->core_ip, phy_info_ptr->lane_mask);
                return RR_ERROR_WRONG_INPUT_VALUE;
            }

            ERR_FUNC ( plp_millenio_capi_port_irq_ena_set ((&capi_phy), port_mask, port_intr_type, port_intr_enable) );
        }

    } else {
        CAPI_LOG_ERROR("Invalid intr_type 0x%X input. \n", intr_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_intr_enable_get (capi_phy_info_t* phy_info_ptr, uint32_t intr_type, uint32_t* enable_ptr)
 * @details    This API is used to get chip + port INTR propagation enable config 
 *             Using LW physical lane_mask for identifying PORT 
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  intr_type: one-hot indication INTR catagory (chip + port) to be addressed here 
 *             using enum <capi_intr_type_t>
 * @param[out] enable_ptr: active high enable config for one-hot based INTR catagory (chip + port) 
 *             to be addressed here using enum <capi_intr_type_t>
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_intr_enable_get (capi_phy_info_t* phy_info_ptr, uint32_t intr_type, uint32_t* enable_ptr)
{
    capi_phy_info_t capi_phy;
    uint16_t chip_intr_enable=0, port_intr_enable=0;
    uint8_t port_mask=0;

    if (enable_ptr == (uint32_t*)NULL) {
        CAPI_LOG_ERROR("Invalid pointer argument. \n");
        return RR_ERROR_INITIALIZATION;
    }

    if ((phy_info_ptr->lane_mask == 0) && (intr_type & CAPI_INTR_TYPE_PORT)) {
        CAPI_LOG_ERROR("Invalid Lane Mask for PORT based INTR catagory. %d \n", phy_info_ptr->lane_mask);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memcpy ((void*)(&capi_phy), phy_info_ptr, sizeof(capi_phy_info_t));

    if (intr_type & (CAPI_INTR_TYPE_CHIP | CAPI_INTR_TYPE_PORT)) {
        (*enable_ptr) = 0;

        /* Chip Level INTR */
        if (intr_type & CAPI_INTR_TYPE_CHIP) {
            ERR_FUNC ( plp_millenio_capi_chip_irq_ena_get ((&capi_phy), &chip_intr_enable) );
            *(enable_ptr) |= (chip_intr_enable & CAPI_INTR_TYPE_CHIP);
        }

        /* Port Level INTR */
        if (intr_type & CAPI_INTR_TYPE_PORT) {
            if ((port_mask = plp_millenio_util_get_port_mask(&capi_phy)) == 0) {
                CAPI_LOG_ERROR("Invalid Port Mask retrieved for PORT based INTR catagory. core_ip=%d, lane_mask=%d \n", phy_info_ptr->core_ip, phy_info_ptr->lane_mask);
                return RR_ERROR_WRONG_INPUT_VALUE;
            }

            ERR_FUNC ( plp_millenio_capi_port_irq_ena_get ((&capi_phy), port_mask, &port_intr_enable) );
            *(enable_ptr) |= (((uint32_t)port_intr_enable) << CAPI_INTR_TYPE_PORT_OFFSET) & CAPI_INTR_TYPE_PORT;
        }

    } else {
        CAPI_LOG_ERROR("Invalid intr_type 0x%X input. \n", intr_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_intr_status_get (capi_phy_info_t* phy_info_ptr, uint32_t intr_type, uint32_t* sts_ptr)
 * @details    This API is used to get chip + port INTR status 
 *             Using LW physical lane_mask for identifying PORT 
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  intr_type: one-hot indication INTR catagory (chip + port) to be addressed here 
 *             using enum <capi_intr_type_t>
 * @param[out] sts_ptr: active high status for one-hot based INTR catagory (chip + port) 
 *             to be addressed here using enum <capi_intr_type_t>
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_intr_status_get (capi_phy_info_t* phy_info_ptr, uint32_t intr_type, uint32_t* sts_ptr)
{
    capi_phy_info_t capi_phy;
    uint16_t chip_intr_status=0, port_intr_status=0;
    uint16_t chip_intr_type=0, port_intr_type=0;
    uint8_t  port_mask=0;

    if (sts_ptr == (uint32_t*)NULL) {
        CAPI_LOG_ERROR("Invalid pointer argument. \n");
        return RR_ERROR_INITIALIZATION;
    }

    chip_intr_type = (uint16_t)(intr_type & CAPI_INTR_TYPE_CHIP);
    port_intr_type = (uint16_t) ((intr_type & CAPI_INTR_TYPE_PORT) >> CAPI_INTR_TYPE_PORT_OFFSET);

    if ((phy_info_ptr->lane_mask == 0) && port_intr_type) {
        CAPI_LOG_ERROR("Invalid Lane Mask for PORT based INTR catagory. %d \n", phy_info_ptr->lane_mask);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memcpy ((void*)(&capi_phy), phy_info_ptr, sizeof(capi_phy_info_t));

    if (chip_intr_type | port_intr_type) {
        (*sts_ptr) = 0;

        /* Chip Level INTR */
        if (chip_intr_type) {
            ERR_FUNC ( plp_millenio_capi_chip_irq_sts_get ((&capi_phy), chip_intr_type, &chip_intr_status) );
            (*sts_ptr) |= (chip_intr_status & CAPI_INTR_TYPE_CHIP);
        }

        /* Port Level INTR */
        if (port_intr_type) {
            if ((port_mask = plp_millenio_util_get_port_mask(&capi_phy)) == 0) {
                CAPI_LOG_ERROR("Invalid Port Mask retrieved for PORT based INTR catagory. core_ip=%d, lane_mask=%d \n", phy_info_ptr->core_ip, phy_info_ptr->lane_mask);
                return RR_ERROR_WRONG_INPUT_VALUE;
            }

            ERR_FUNC ( plp_millenio_capi_port_irq_sts_get ((&capi_phy), port_mask, port_intr_type, &port_intr_status) );
            (*sts_ptr) |= (((uint32_t)port_intr_status) << CAPI_INTR_TYPE_PORT_OFFSET) & CAPI_INTR_TYPE_PORT;
        }

    } else {
        CAPI_LOG_ERROR("Invalid intr_type 0x%X input. \n", intr_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    return RR_SUCCESS;
}


/**
 * @brief      plp_millenio_capi_intr_status_clear (capi_phy_info_t* phy_info_ptr, uint32_t intr_type)
 * @details    This API is used to clear chip + port INTR status 
 *             Using LW physical lane_mask for identifying PORT 
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  intr_type: active high one-hot based INTR catagory (chip + port) 
 *             to be addressed here using enum <capi_intr_type_t>
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_intr_status_clear (capi_phy_info_t* phy_info_ptr, uint32_t intr_type)
{
    capi_phy_info_t capi_phy;
    uint16_t chip_intr_type=0, port_intr_type=0;
    uint8_t port_mask=0;

    if ((phy_info_ptr->lane_mask == 0) && (intr_type & CAPI_INTR_TYPE_PORT)) {
        CAPI_LOG_ERROR("Invalid Lane Mask for PORT based INTR catagory. %d \n", phy_info_ptr->lane_mask);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    plp_millenio_util_memcpy ((void*)(&capi_phy), phy_info_ptr, sizeof(capi_phy_info_t));
    chip_intr_type = (uint16_t) (intr_type & CAPI_INTR_TYPE_CHIP);
    port_intr_type = (uint16_t) ((intr_type & CAPI_INTR_TYPE_PORT) >> CAPI_INTR_TYPE_PORT_OFFSET);

    if (chip_intr_type | port_intr_type) {
        /* Chip Level INTR */
        if (chip_intr_type) {
            ERR_FUNC ( plp_millenio_capi_chip_irq_sts_clr ((&capi_phy), chip_intr_type) );
        }

        /* Port Level INTR */
        if (port_intr_type) {
            if ((port_mask = plp_millenio_util_get_port_mask(&capi_phy)) == 0) {
                CAPI_LOG_ERROR("Invalid Port Mask retrieved for PORT based INTR catagory. core_ip=%d, lane_mask=%d \n", phy_info_ptr->core_ip, phy_info_ptr->lane_mask);
                return RR_ERROR_WRONG_INPUT_VALUE;
            }

            ERR_FUNC ( plp_millenio_capi_port_irq_sts_clr ((&capi_phy), port_mask, port_intr_type) );
        }

    } else {
        CAPI_LOG_ERROR("Invalid intr_type 0x%X input. \n", intr_type);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    return RR_SUCCESS;
}

/**
 * @brief      plp_millenio_capi_get_allports_irq_dump_info (capi_phy_info_t* phy_info_ptr, capi_direction_t direction, bool flip)
 * @details    This API is used to dump the port IRQ status for ingress+egress path of selected PORT
 *             Using line-side lane_mask for identifying PORT 
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  flip: indication to flip EGR and IGR path
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_get_allports_irq_dump_info (capi_phy_info_t* phy_info_ptr, capi_direction_t direction, bool flip)

{
    capi_phy_info_t phy_info;
    capi_config_info_t config_info;
    uint16_t lane_mask, lane_mask_used;
    uint8_t lane;
    return_result_t ret_val;

    if (phy_info_ptr->lane_mask == 0) {
        CAPI_LOG_ERROR("Invalid Lane Mask. %d \n", phy_info_ptr->lane_mask);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }
    if ((phy_info_ptr->core_ip != CORE_IP_CLIENT) && (phy_info_ptr->core_ip != CORE_IP_LW)) {
        CAPI_LOG_ERROR("Invalid Core IP. %d \n", phy_info_ptr->core_ip);
        return RR_ERROR_WRONG_INPUT_VALUE;
    }

    lane_mask_used = 0;
    plp_millenio_util_memcpy ((void*)(&phy_info), phy_info_ptr, sizeof(capi_phy_info_t));

    for (lane=0; lane<16; lane++) {
        if (!(lane_mask_used & msbmask(lane)) && (phy_info_ptr->lane_mask & msbmask(lane))) {
            phy_info.lane_mask = msbmask(lane);

            plp_millenio_util_memset(&config_info, 0, sizeof(capi_config_info_t));
            if (phy_info_ptr->core_ip == CORE_IP_LW) {
                config_info.line_lane.lane_mask = msbmask(lane);   
            } else {
                config_info.host_lane.lane_mask = msbmask(lane);   
            }

            ERR_FUNC ( plp_millenio_capi_get_config((&phy_info), &config_info) );
            if (config_info.func_mode == CAPI_MODE_NONE) {
                CAPI_LOG_WARN("plp_millenio_capi_get_config returns with NOT PORT FOUND error for %s-side lane_mask=0x%04X and flip=%s. \r\n", ((phy_info_ptr->core_ip == CORE_IP_LW) ? "line":"system"), phy_info.lane_mask, (flip?"enabled":"disabled"));
                continue;
            }

            lane_mask_used |= (phy_info_ptr->core_ip == CORE_IP_LW) ? config_info.line_lane.lane_mask : config_info.host_lane.lane_mask;
            lane_mask = config_info.line_lane.lane_mask;
            phy_info.lane_mask = lane_mask;

            if ((ret_val = plp_millenio_capi_get_port_irq_dump_info ((&phy_info), &config_info, direction, flip)) != RR_SUCCESS) {
                CAPI_LOG_ERROR("plp_millenio_capi_get_port_irq_dump_info returns with ERROR for lw_lane_mask=0x%02X. Error Code %d", lane_mask, ret_val);
                return ret_val;
            }
        }
    }

    return RR_SUCCESS;
}

/**
* @brief      plp_millenio_capi_get_usr_diagnostics(capi_phy_info_t* phy_info_ptr, capi_usr_diag_info_t* usr_diag_info_ptr)
* @details    This API is used to get the user diag info
*
* @ property  None
* @ public    None
* @ private   None
* @ example   None
*
* @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
* @param[in]  usr_diag_info_ptr: this parameter
*
* @return     returns the performance result of the called method/function
*/
return_result_t plp_millenio_capi_get_usr_diagnostics(capi_phy_info_t* phy_info_ptr, capi_usr_diag_info_t* usr_diag_info_ptr)
{
    CAPI_LOG_FUNC("plp_millenio_capi_get_usr_diagnostics", phy_info_ptr);
    if (phy_info_ptr->core_ip == CORE_IP_LW)
        return plp_millenio_host_lw_get_usr_diagnostics(phy_info_ptr, usr_diag_info_ptr);
#if 0
    else if (phy_info_ptr->core_ip == CORE_IP_CLIENT)
        return host_client_get_usr_diagnostics(phy_info_ptr, usr_diag_info_ptr);
#endif
    else
        return (RR_ERROR_WRONG_INPUT_VALUE);
}

