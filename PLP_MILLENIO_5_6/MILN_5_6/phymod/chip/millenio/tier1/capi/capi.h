/**
 *
 * @file    capi.h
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

#ifndef CAPI_PHASE1_H
#define CAPI_PHASE1_H
#ifndef EXCLUDE_STD_HEADERS
#include <sys/types.h>  
#include <sys/timeb.h>  
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <assert.h>
#include <stdarg.h>
#endif
#include "common_def.h"
#include "capi_common.h"

#define ENABLE_BH 1

#ifdef __cplusplus
extern "C" {
#endif
#include "capi_port_mode.h"
#include "capi_fw_intf.h"
#include "millenio2_fw_regs_public.h"

#define CRC_LOCATION 0x0002FF00
#define CAPI_NUM_DFE_TAPS 14 /*MILLENIO_NUM_DFE_TAPS         EPDM parameter */

#define WHOLE_IMAGE_SPI_BASE 0x2000
#define MILLENIO_CHIP_ID 0x81359

#define CRC32_LOCATION 0x2FFF0
#define BH_CRC_LOCATION 0x2FFF4
extern uint8_t plp_millenio_util_get_max_lanes(phy_info_t* phy_info_ptr);

#define MAX_LANES_PER_BLOCK         4   /*!< Max lanes per BH/LW block       */
#define MAX_BH_CORES                4   /*!< Max blackhawk cores in the chip */
#define MAX_PRTAD                   4   /*!< Max port_address supported      */
#define MAX_HOST_LINE_LANES         8   /*!< Max lanes supported             */
#define MAX_81724_BH_LANES          16  /*!< Max BH lanes supported in 81724 */
#define MAX_LOCAL_LANES_PER_BLOCK   4   /*!< Max supported lanes per block   */
#define GET_LOCAL_LANE_ID(x)        (x%MAX_LOCAL_LANES_PER_BLOCK)
                                        /*!< Macro returns block local lane id   */
#define GET_BLOCK_NBR(x)            (x/MAX_LOCAL_LANES_PER_BLOCK)
                                        /*!< Macro returns block number          */
#define MAX_LANES(x)                plp_millenio_util_get_max_lanes(x)
/*
#define NUM_OF_TRACE_POINT_PER_GENERAL 16
#define TRACE_BUFFER_BASE_GENERAL 0x2FA00
*/
/*#define MILLENIO_LW_ONLY */
#ifdef MILLENIO_LW_ONLY
#define MAX_PORT 4
#else
#define MAX_PORT 8
#endif


/* #define INCREMENTAL_MDIO */
#define __HSIP_FUNC_ERR &(__hsip_func_err)

/**
* Used for all child functions
* If child function return RR_ERROR_*; then return immediately from parent function as well
* otherwise it's either RR_WARNING_* or RR_SUCCESS
* if not RR_ERROR_*; continue the processing
*/
#define ERR_FUNC(expr)  \
    do  { \
        int __hsip_func_err; \
        *(__HSIP_FUNC_ERR) = 0; \
        *(__HSIP_FUNC_ERR) = (expr); \
        if ((*(__HSIP_FUNC_ERR) != RR_SUCCESS) && (*(__HSIP_FUNC_ERR) < RR_LAST_ERROR)) \
        {   return  (return_result_t)(*(__HSIP_FUNC_ERR)); }\
        (void)__hsip_func_err; \
    }   while(0)


/**
 * The enumeration of lane command
 */
typedef enum lane_command_e {
    CAPI_LANE_CMD_SET_ALL_MODES = 0x0, /**< Set All Modes (Apply globally, Set lane, Blackhawk and line modes together) */
    CAPI_LANE_CMD_SET_PER_PLL_MODES = 0x1, /**< Set All Modes (Apply globally, apply on per PLL range, such as: lane0 & lane1; lane2 & lane3 */

    CAPI_LANE_CMD_SET_BLACKHAWK_MODE = 0x3, /**< Set Blackhawk Mode (Apply only to Blackhawk Side) */
    CAPI_LANE_CMD_SET_LINE_MODE = 0x4, /**< Set Line Mode (Apply only to Line side) */

    CAPI_LANE_CMD_ASSERT_RESET_BLACKHAWK_LANE = 0x7, /**< Assert Reset Blackhawk Lane (Rx & Tx) */
    CAPI_LANE_CMD_RELEASE_RESET_BLACKHAWK_LANE = 0x8, /**< Release Reset Blackhawk Lane (Rx & Tx) */
    CAPI_LANE_CMD_ASSERT_RESET_LINE_LANE = 0x9, /**< Assert Reset Line Lane (Rx & Tx) */
    CAPI_LANE_CMD_RELEASE_RESET_LINE_LANE = 0xA, /**< Release Reset Line Lane (Rx & Tx) */
    CAPI_LANE_CMD_READ_STATUS_BLACKHAWK_LANE = 0xB, /**< Read Status Blackhawk Lane (LOS, CDR Lock, PLL Lock, SW State) */
    CAPI_LANE_CMD_READ_STATUS_LINE_LANE = 0xC, /**< Read Status Line Lane (LOS, CDR Lock, PLL Lock, SW State) */
    CAPI_LANE_CMD_SUSPEND_LINE_LANE_INGRESS = 0xD, /**<  */
    CAPI_LANE_CMD_RESUME_LINE_LANE_INGRESS = 0xE, /**<  */
    CAPI_LANE_CMD_SUSPEND_LINE_LANE_EGRESS = 0xF, /**<  */
    CAPI_LANE_CMD_RESUME_LINE_LANE_EGRESS = 0x10, /**<  */

    CAPI_LANE_CMD_SUSPEND_BH_LANE_INGRESS = 0x15, /**<  */
    CAPI_LANE_CMD_RESUME_BH_LANE_INGRESS = 0x16, /**<  */
    CAPI_LANE_CMD_SUSPEND_BH_LANE_EGRESS = 0x17, /**<  */
    CAPI_LANE_CMD_RESUME_BH_LANE_EGRESS = 0x18, /**<  */

    CAPI_LANE_CMD_FORCE_LW_BH_CDR_LOCKED = 0x19,
    CAPI_LANE_CMD_FORCE_LW_CDR_LOCKED = 0x20,
    CAPI_LANE_CMD_FORCE_BH_CDR_LOCKED = 0x21,

    CAPI_LANE_CMD_UNFORCE_LW_BH_CDR_LOCKED = 0x22,
    CAPI_LANE_CMD_UNFORCE_LW_CDR_LOCKED = 0x23,
    CAPI_LANE_CMD_UNFORCE_BH_CDR_LOCKED = 0x24,
    
    CAPI_LANE_CMD_GET_LW_STICKY_STATUS = 0x2E,

    CAPI_LANE_CMD_SET_PORTS_FUNCTION_MOKDE = 0x30,
    CAPI_LANE_CMD_ADD_NEW_PROTS = 0x31,
    CAPI_LANE_CMD_DROP_EXITING_PORTS = 0x32,
    CAPI_LANE_CMD_DROP_ALL_EXITING_PORTS = 0x33,
    CAPI_LANE_CMD_ASSERT_DATA_RESET_FOR_PORTS = 0x34,
    CAPI_LANE_CMD_DEASSERT_DATA_RESET_FORT_PORTS = 0x35,
    CAPI_LANE_CMD_ASSERT_POWER_DOWN_FOR_PORTS = 0x36,
    CAPI_LANE_CMD_DEASSERT_POWER_DOWN_FORT_PORTS = 0x37,
    CAPI_LANE_CMD_ADD_NEW_PROTS_LPM = 0x39,
    
    CAPI_LANE_CMD_GET_PORT = 0x38,
} capi_lane_command_t; /**< Lane Command type */

/**
 * The enumeration of reference clock frequency mode
 */
typedef enum ref_clk_frq_mode_e {
    CAPI_REF_CLK_FRQ_156_25_MHZ_ETHERNET = 0 , /**< 156.25Mhz (Ethernet) */
    CAPI_REF_CLK_FRQ_312_5_MHZ_ETHERNET = 1, /**< 312.5Mhz (Ethernet)*/
    CAPI_REF_CLK_FRQ_155_52_MHZ_WAN = 2, /**< 155.52Mhz (WAN)*/
    CAPI_REF_CLK_FRQ_311_04_MHZ_WAN = 3, /**< 311.04Mhz (WAN)*/
    CAPI_REF_CLK_FRQ_106_25_MHZ_FIBER = 4, /**< 106.25Mhz (Fiber Channel)*/
    CAPI_REF_CLK_FRQ_212_5_MHZ_FIBER = 5 , /**< 212.5Mhz (Fiber Channel)*/
    CAPI_REF_CLK_FRQ_425_MHZ_FIBER = 6, /**< 425Mhz (Fiber Channel)*/
    CAPI_REF_CLK_FRQ_RESERVED = 7, /**< Reserved*/
    CAPI_REF_CLK_FRQ_167_41_MHZ_OTU4_4 = 8, /**< 167.41Mhz (OTU4.4)*/
    CAPI_REF_CLK_FRQ_MAX
} capi_ref_clk_frq_mode_t; /**< Reference Clock Frequency Mode type */


typedef enum {

    INTF_LANE_ST_IDLE = 0,             /*No port configured */
    INTF_LANE_ST_IN_PROGRESS = 1,      /*Configuration is in progress*/
    INTF_LANE_ST_READY = 2,            /*Port configured successfully and ready to run*/
    INTF_LANE_ST_FAIL = 3,             /*Port configured but failed with either PLL_LOL or ADC_CAL_DONE_FAIL*/
    INTF_LANE_ST_MAX

} capi_intf_lane_st_t;



/**
 * A structure to represent lane configuration information
 */
typedef struct config_lane_info_s {

    capi_modulation_t modulation;   /**< modulation type    */
    capi_lane_data_rate_t data_rate;  /**< data rate enum type */
    capi_fec_type_t fec_type;   /**< FEC mode */
    uint16_t lane_mask; /**< lane mask related to specified port_mode_enum */

    /*capi_an_config_t an_config; */ /**< AN configuration parameters */
    /*capi_an_status_info_t an_status; */ /**< AN status parameters */

} capi_lane_config_info_t;                                       

typedef struct config_mode_st_s {
    octal_port_mode_status1_reg_t pmode_st1;
    octal_port_mode_status2_reg_t pmode_st2;
    octal_port_mode_status3_reg_t pmode_st3;
    octal_port_mode_status4_reg_t pmode_st4;
}config_mode_st_t;

typedef enum broadcast_enable_e {
    BROADCAST_DISABLE = 0,
    BROADCAST_ENABLE = 1,
} broadcast_enable_t;

typedef enum capi_port_config_status_e {
    CAPI_PORT_CONFIG_STATUS_NOT_CONFIGURED = 0,  /**< Port not configured    */
    CAPI_PORT_CONFIG_STATUS_IN_PROGRESS = 1, /**< Port configurtion is in progress    */
    CAPI_PORT_CONFIG_STATUS_SUCCESS = 2,  /**< Port configuration success    */
    CAPI_PORT_CONFIG_STATUS_FAILED = 3,  /**< Port configuration failed    */
} capi_port_config_status_t;

typedef enum capi_port_power_down_status_e {
    CAPI_PORT_POWER_DOWN_STATUS_POWER_UP=0,  /**< Port is powered up */
    CAPI_PORT_POWER_DOWN_STATUS_POWER_DOWN=1 /**< Port is powered down */
}capi_port_power_down_status_t;

/**
 * A structure to represent chip configuration information
 */

typedef struct config_info_s {
    capi_ref_clk_frq_mode_t ref_clk; /**< Reference clock    */
    capi_function_mode_t    func_mode;        /**< Function Mode      */
    uint8_t hitless_mux_mode;  /**<Hitless mux mode 1 or non-hitless mux mode 0 */

    capi_lane_config_info_t line_lane; /**< line side lane config    */
    capi_lane_config_info_t host_lane;  /**< host side lane config    */
    capi_port_config_status_t status; /**< config port status */
    capi_port_power_down_status_t pwd_status; /**< port power down status */

} capi_config_info_t;                                       


/*#define AVS_TRACE_DEBUG 0*/
typedef struct capi_context_e {

    uint32_t rd_wr_retry_period_msec; /**< Read write retry duration */
    uint32_t rd_wr_max_duration_msec; /**< Max duratoin to read/write a register */

    union {
        uint32_t content[2];

        struct {
#ifdef CAPI_IS_BIG_ENDIAN
            uint32_t reserved : 24;
            uint32_t pmd_info_dump : 1;
            uint32_t get_core_diagnostics : 1;
            uint32_t eyescan : 1;
            uint32_t get_prbs_status : 1;
            uint32_t get_prbs_enable : 1;
            uint32_t set_prbs_enable : 1;
            uint32_t get_prbs_config : 1;
            uint32_t set_prbs_config : 1;
            uint32_t get_command_info : 1;
            uint32_t set_command_info : 1;
            uint32_t get_fw_lane_config : 1;
            uint32_t set_fw_lane_config : 1;
            uint32_t get_fw_core_config : 1;
            uint32_t set_fw_core_config : 1;
            uint32_t get_core_info : 1;
            uint32_t get_fec_info : 1;
            uint32_t set_fec_info : 1;
            uint32_t get_lane_ctrl_info : 1;
            uint32_t set_lane_ctrl_info : 1;
            uint32_t get_rx_info : 1;
            uint32_t set_rx_info : 1;
            uint32_t get_tx_info : 1;
            uint32_t set_tx_info : 1;
            uint32_t status_dump : 1;
            uint32_t write_register : 1;
            uint32_t read_register : 1;
            uint32_t get_lane_status_info : 1;
            uint32_t get_loopback : 1;
            uint32_t set_loopback : 1;
            uint32_t get_phy_power : 1;
            uint32_t set_phy_power : 1;
            uint32_t get_polarity : 1;
            uint32_t set_polarity : 1;
            uint32_t get_config : 1;
            uint32_t set_config : 1;
            uint32_t reset : 1;
            uint32_t get_firmware_status : 1;
            uint32_t download : 1;
            uint32_t get_download_status : 1;
            uint32_t get_chip_info : 1;
#else /* CAPI_IS_LITTLE_ENDIAN */
            uint32_t get_chip_info : 1;
            uint32_t get_download_status : 1;
            uint32_t download : 1;
            uint32_t get_firmware_status : 1;
            uint32_t reset : 1;
            uint32_t set_config : 1;
            uint32_t get_config : 1;
            uint32_t set_polarity : 1;
            uint32_t get_polarity : 1;
            uint32_t set_phy_power : 1;
            uint32_t get_phy_power : 1;
            uint32_t set_loopback : 1;
            uint32_t get_loopback : 1;
            uint32_t get_lane_status_info : 1;
            uint32_t read_register : 1;
            uint32_t write_register : 1;
            uint32_t status_dump : 1;
            uint32_t set_tx_info : 1;
            uint32_t get_tx_info : 1;
            uint32_t set_rx_info : 1;
            uint32_t get_rx_info : 1;
            uint32_t set_lane_ctrl_info : 1;
            uint32_t get_lane_ctrl_info : 1;
            uint32_t set_fec_info : 1;
            uint32_t get_fec_info : 1;
            uint32_t get_core_info : 1;
            uint32_t set_fw_core_config : 1;
            uint32_t get_fw_core_config : 1;
            uint32_t set_fw_lane_config : 1;
            uint32_t get_fw_lane_config : 1;
            uint32_t set_command_info : 1;
            uint32_t get_command_info : 1;
            uint32_t set_prbs_config : 1;
            uint32_t get_prbs_config : 1;
            uint32_t set_prbs_enable : 1;
            uint32_t get_prbs_enable : 1;
            uint32_t get_prbs_status : 1;
            uint32_t eyescan : 1;
            uint32_t get_core_diagnostics : 1;
            uint32_t pmd_info_dump : 1;
            uint32_t reserved : 24;
#endif /* CAPI_IS_BIG_ENDIAN */
        } is;
    } api;
} capi_context_t; /**< CAPI Context */

/**
 * The enumeration of switch types
 */
typedef enum capi_switch_e {
    CAPI_SWITCH_OFF, /**< Switch off */
    CAPI_SWITCH_ON, /**< Switch on */
    CAPI_SWITCH_TOGGLE, /**< Switch toggle */
    CAPI_SWITCH_NONE /**< Switch none */
} capi_switch_t; /**< Switch type */

/**
 * The enumeration of enable
 */
typedef enum capi_enable_e {
    CAPI_DISABLE = 0, /*!< operation disable */
    CAPI_ENABLE = 1 /*!< operation enable */
} capi_enable_t; /*!< Enable/Disable type */


/**

 * A structure to represent Phy information
 * Same as phy_info_t
 */
/*typedef phy_info_t  capi_phy_info_t; */

/*
 * A enumaratoin to represent register type
 */
typedef enum register_type_s {
    CAPI_CHIP_REF_CLOCK_CONFIG_REGISTER, /**< Chip Reference Clock Configuration Register */
    CAPI_CHIP_TEMP_STATUS_REGISTER, /**< Chip Temperture Status Register */
    CAPI_CHIP_VOLTAGE_STATUS_REGISTER, /**< Chip Voltage Status Register */
    CAPI_LANE_MODE_REGISTER, /**< Lane Mode Register */
    CAPI_LANE_COMMAND_REGISTER, /**< Lane Command Register */
    CAPI_LANE_STATUS_REGISTER, /**< Lane Status Register */
    CAPI_CLIENT_LANE_MODE_REGISTER, /**< Client Lain Mode Register */
    CAPI_LINE_WRAPPER_MODE_REGISTER /**< Line Wrapper Mode Register */
} capi_register_t; /**< Register type */

/**
 * The union of chip reference clock configuration register
 */
typedef union chip_ref_clk_conf_reg_u {
    uint16_t content; /** Chip Reference Clock Configuration Register content */

    struct {
#ifdef CAPI_IS_BIG_ENDIAN
        uint16_t ref_clk_valid : 1; /** Rererence Clock Valid */
        uint16_t reserved : 10; /** Reserved */
        uint16_t ref_clock_freq_mode : 5; /** Reference Clock Frequency Mode */
#else
        uint16_t ref_clock_freq_mode : 5; /** Reference Clock Frequency Mode */
        uint16_t reserved : 10; /** Reserved */
        uint16_t ref_clk_valid : 1; /** Rererence Clock Valid */
#endif
    } is;
} capi_chip_ref_clk_conf_reg_t; /** Reference Clock Config Rerigster type */

/**
 * The enumeration of reference clock valid
 */
typedef enum ref_clk_valid_s {
    CAPI_REF_CLOCK_NOT_VALID, /**< Reference clock not valid */
    CAPI_REF_CLOCK_VALID /**< Reference clock valid */
} capi_ref_clk_valid_t; /**< Reference Clock VAlid type*/

/**
 * The union of chip temperature status register
 */
typedef union chip_temp_status_reg_u {
    int16_t temperature;
} capi_temp_status_info_t; /**< Tempurture Status Information type */

/**
 * The union of chip voltage status register
 */
typedef union chip_voltage_status_reg_u {
    uint16_t voltage;
} capi_voltage_status_info_t; /**< Voltage Status Information type */

/**
 * The enumeration of voltage status
 */
typedef enum voltage_status_e {
    CAPI_VOLTAGE_STATUS_0_0_590_VOLT, /**< 0) 0.590 Volt */
    CAPI_VOLTAGE_STATUS_1_0_595_VOLT, /**< 1) 0.595 Volt */
    CAPI_VOLTAGE_STATUS_2_0_600_VOLT, /**< 2) 0.600 Volt */
    CAPI_VOLTAGE_STATUS_3_0_605_VOLT, /**< 3) 0.605 Volt */
    CAPI_VOLTAGE_STATUS_4_0_610_VOLT, /**< 4) 0.610 Volt */
    CAPI_VOLTAGE_STATUS_5_0_615_VOLT, /**< 5) 0.615 Volt */
    CAPI_VOLTAGE_STATUS_6_0_620_VOLT, /**< 6) 0.620 Volt */
    CAPI_VOLTAGE_STATUS_7_0_625_VOLT, /**< 7) 0.625 Volt */
    CAPI_VOLTAGE_STATUS_8_0_630_VOLT, /**< 8) 0.630 Volt */
    CAPI_VOLTAGE_STATUS_9_0_635_VOLT, /**< 9) 0.635 Volt */
    CAPI_VOLTAGE_STATUS_10_0_640_VOLT, /**< 10) 0.640 Volt */
    CAPI_VOLTAGE_STATUS_11_0_645_VOLT, /**< 11) 0.645 Volt */
    CAPI_VOLTAGE_STATUS_12_0_650_VOLT, /**< 12) 0.650 Volt */
    CAPI_VOLTAGE_STATUS_13_0_655_VOLT, /**< 13) 0.655 Volt */
    CAPI_VOLTAGE_STATUS_14_0_660_VOLT, /**< 14) 0.660 Volt */
    CAPI_VOLTAGE_STATUS_15_0_665_VOLT, /**< 15) 0.665 Volt */
    CAPI_VOLTAGE_STATUS_16_0_670_VOLT, /**< 16) 0.670 Volt */
    CAPI_VOLTAGE_STATUS_17_0_675_VOLT, /**< 17) 0.675 Volt */
    CAPI_VOLTAGE_STATUS_18_0_680_VOLT, /**< 18) 0.680 Volt */
    CAPI_VOLTAGE_STATUS_19_0_685_VOLT, /**< 19) 0.685 Volt */
    CAPI_VOLTAGE_STATUS_20_0_690_VOLT, /**< 20) 0.690 Volt */
    CAPI_VOLTAGE_STATUS_21_0_695_VOLT, /**< 21) 0.695 Volt */
    CAPI_VOLTAGE_STATUS_22_0_700_VOLT, /**< 22) 0.700 Volt */
    CAPI_VOLTAGE_STATUS_23_0_705_VOLT, /**< 23) 0.705 Volt */
    CAPI_VOLTAGE_STATUS_24_0_710_VOLT, /**< 24) 0.710 Volt */
    CAPI_VOLTAGE_STATUS_25_0_715_VOLT, /**< 25) 0.715 Volt */
    CAPI_VOLTAGE_STATUS_26_0_720_VOLT, /**< 26) 0.720 Volt */
    CAPI_VOLTAGE_STATUS_27_0_725_VOLT, /**< 27) 0.725 Volt */
    CAPI_VOLTAGE_STATUS_28_0_730_VOLT, /**< 28) 0.730 Volt */
    CAPI_VOLTAGE_STATUS_29_0_735_VOLT, /**< 29) 0.735 Volt */
    CAPI_VOLTAGE_STATUS_30_0_740_VOLT, /**< 30) 0.740 Volt */
    CAPI_VOLTAGE_STATUS_31_0_745_VOLT, /**< 31) 0.745 Volt */
    CAPI_VOLTAGE_STATUS_32_0_750_VOLT, /**< 32) 0.750 Volt */
    CAPI_VOLTAGE_STATUS_33_0_755_VOLT, /**< 33) 0.755 Volt */
    CAPI_VOLTAGE_STATUS_34_0_760_VOLT, /**< 34) 0.760 Volt */
    CAPI_VOLTAGE_STATUS_35_0_765_VOLT, /**< 35) 0.765 Volt */
    CAPI_VOLTAGE_STATUS_36_0_770_VOLT, /**< 36) 0.770 Volt */
    CAPI_VOLTAGE_STATUS_37_0_775_VOLT, /**< 37) 0.775 Volt */
    CAPI_VOLTAGE_STATUS_38_0_780_VOLT, /**< 38) 0.780 Volt */
    CAPI_VOLTAGE_STATUS_39_0_785_VOLT, /**< 39) 0.785 Volt */
    CAPI_VOLTAGE_STATUS_40_0_790_VOLT, /**< 40) 0.790 Volt */
    CAPI_VOLTAGE_STATUS_41_0_795_VOLT, /**< 41) 0.795 Volt */
    CAPI_VOLTAGE_STATUS_42_0_800_VOLT, /**< 42) 0.800 Volt */
    CAPI_VOLTAGE_STATUS_43_0_805_VOLT, /**< 43) 0.805 Volt */
    CAPI_VOLTAGE_STATUS_44_0_810_VOLT, /**< 44) 0.810 Volt */
    CAPI_VOLTAGE_STATUS_45_0_815_VOLT, /**< 45) 0.815 Volt */
    CAPI_VOLTAGE_STATUS_46_0_820_VOLT, /**< 46) 0.820 Volt */
    CAPI_VOLTAGE_STATUS_47_0_825_VOLT, /**< 47) 0.825 Volt */
    CAPI_VOLTAGE_STATUS_48_0_830_VOLT, /**< 48) 0.830 Volt */
    CAPI_VOLTAGE_STATUS_49_0_835_VOLT, /**< 49) 0.835 Volt */
    CAPI_VOLTAGE_STATUS_50_0_840_VOLT, /**< 50) 0.840 Volt */
    CAPI_VOLTAGE_STATUS_51_0_845_VOLT, /**< 51) 0.845 Volt */
    CAPI_VOLTAGE_STATUS_52_0_850_VOLT, /**< 52) 0.850 Volt */
    CAPI_VOLTAGE_STATUS_53_0_855_VOLT, /**< 53) 0.855 Volt */
    CAPI_VOLTAGE_STATUS_54_0_860_VOLT, /**< 54) 0.860 Volt */
    CAPI_VOLTAGE_STATUS_55_0_865_VOLT, /**< 55) 0.865 Volt */
    CAPI_VOLTAGE_STATUS_56_0_870_VOLT, /**< 56) 0.870 Volt */
    CAPI_VOLTAGE_STATUS_57_0_875_VOLT, /**< 57) 0.875 Volt */
    CAPI_VOLTAGE_STATUS_58_0_880_VOLT, /**< 58) 0.880 Volt */
    CAPI_VOLTAGE_STATUS_59_0_885_VOLT, /**< 59) 0.885 Volt */
    CAPI_VOLTAGE_STATUS_60_0_890_VOLT, /**< 60) 0.890 Volt */
    CAPI_VOLTAGE_STATUS_61_0_895_VOLT, /**< 61) 0.895 Volt */
    CAPI_VOLTAGE_NOT_VALID /**< 70) Voltage not valid */
} capi_voltage_status_t; /**< Voltage Status type */

/**
 * The union of lane mode register
 */
typedef union lane_mode_reg_u {
    uint16_t content; /** Lane Mode Register content*/

    struct {
#ifdef CAPI_IS_BIG_ENDIAN
        uint16_t client_loopback_alt_mode : 1; /** Client Loopback Alt Mode */
        uint16_t function_mode : 6; /** Function Mode */
        uint16_t fec_mode : 2; /** FEC Mode */
        uint16_t rate_mode : 7; /** Rate Mode */
#else
        uint16_t rate_mode : 7; /** Rate Mode */
        uint16_t fec_mode : 2; /** FEC Mode */
        uint16_t function_mode : 6; /** Function Mode */
        uint16_t client_loopback_alt_mode : 1; /** Client Loopback Alt Mode */
#endif
    } is;
} capi_lane_mode_reg_t; /** Lane Mode Register type */


/**
 * The enumeration of Black Hawk Loopback Alt Mode
 */
typedef enum bh_loopback_alt_mode_e {
    CAPI_BH_LOOPBACK_ALT_MODE_OFF, /**< Blackhawk loopback ALT mode off */
    CAPI_BH_LOOPBACK_ALT_MODE_ON /**< Blackhawk loopback ALT mode on */
} capi_bh_loopback_alt_mode_t; /**< BH Loopback ALT Mode type */

/**
 * The union of lane command register
 */
typedef union lane_command_reg_u {
    uint16_t content; /** Lane Command Register content*/

    struct {
#ifdef CAPI_IS_BIG_ENDIAN
        uint16_t command_change : 1; /** command Change */
        uint16_t reserved : 7; /** Reserved */
        uint16_t command : 8; /** Command */
#else
        uint16_t command : 8; /** Command */
        uint16_t reserved : 7; /** Reserved */
        uint16_t command_change : 1; /** command Change */
#endif
    } is;
} capi_lane_command_reg_t; /** Lane Command Register type */


/**
 * The enumeration of command change
 */
typedef enum command_change_e {
    CAPI_COMMAND_NOT_CHANGED, /**< Command Not Changed */
    CAPI_COMMAND_CHANGED /**< Command Changed */
} capi_command_change_t; /**< Command Change type */

/**
 * The union of lane status register
 */
typedef union lane_status_reg_u {
    uint16_t content; /** Lane Status Register content*/

#ifdef CAPI_IS_BIG_ENDIAN
    struct {
        uint16_t command_accepted : 1; /** Command Accepted */
        uint16_t line_lock : 1; /** Line Lock */
        uint16_t error_code : 6; /** Error Code */

        uint16_t linktrn_error_code : 2; /** Link Training Error Code */
        uint16_t linktrn_done : 1; /** Successfully Completed Link Training */
        uint16_t cdr_lock : 2; /** CDR Lock */
        uint16_t adc_clip_detect : 1; /** Detected Clipping of ADC Signal */
        uint16_t los : 1; /** Lose of Signal */
        uint16_t pll_lock : 1; /** PLL Lock */
    } lw;

    struct {
        uint16_t command_accepted : 1; /** Command Accepted */
        uint16_t line_lock : 1; /** Line Lock */
        uint16_t error_code : 6; /** Error Code */

        uint16_t reserved2 : 1; /** Reserved */
        uint16_t pll_unlock_sticky : 2; /** PLL unlock sticky */
        uint16_t bh2bh_fifo_status : 2; /** Bh2bh fifo status */
        uint16_t cdr_lock : 1; /** CDR Lock */
        uint16_t los : 1; /** Lose of Signal */
        uint16_t pll_lock : 1; /** PLL Lock */
    } client;

#else

    struct {
        uint16_t pll_lock : 1; /** PLL Lock */
        uint16_t los : 1; /** Lose of Signal */
        uint16_t adc_clip_detect : 1; /** Detected Clipping of ADC Signal */
        uint16_t cdr_lock : 2; /** CDR Lock */
        uint16_t linktrn_done : 1; /** Successfully Completed Link Training */
        uint16_t linktrn_error_code : 2; /** Link Training Error Code */

        uint16_t error_code : 6; /** Error Code */
        uint16_t line_lock : 1; /** Line Lock */
        uint16_t command_accepted : 1; /** Command Accepted */
    } lw;

    struct {
        uint16_t pll_lock : 1; /** PLL Lock */
        uint16_t los : 1; /** Lose of Signal */
        uint16_t cdr_lock : 1; /** CDR Lock */
        uint16_t bh2bh_fifo_status : 2; /** Bh2bh fifo status */
        uint16_t pll_unlock_sticky : 2; /** PLL unlock sticky */
        uint16_t reserved2 : 1; /** Reserved */

        uint16_t error_code : 6; /** Error Code */
        uint16_t line_lock : 1; /** Line Lock */
        uint16_t command_accepted : 1; /** Command Accepted */
    } client;

#endif

} capi_lane_status_reg_t; /** Line Wrapper and Client Lane Status Register type */

/**
 * The enumeration of pll lock
 */
typedef enum pll_lock_e {
    CAPI_PLL_OUT_OF_LOCK, /**< PLL out of lock */
    CAPI_PLL_LOCKED /**< PLL Locked */
} capi_pll_lock_t; /**< PLL Lock type*/

/**
 * The enumeration of lose of signal
 */
typedef enum lose_of_signal_e {
    CAPI_NO_LOSE_OF_SIGNAL, /**< No Lose of Signal */
    CAPI_LOSE_OF_SIGNAL /**< Lose of Signal */
} capi_los_t; /**< Lose of Signal type*/

/**
 * The enumeration of lose of signal
 */
typedef enum adc_sig_clipping_e {
    CAPI_NO_ADC_SIGNAL_CLIPPING_DETECTED, /**< No ADC signal clipping detected */
    CAPI_ADC_SIGNAL_CLIPPING_DETECTED /**< ADC signal clipping detected */
} capi_adc_sig_clipping_t; /**< ADC Signal Clipping Detection type*/

/**
 * The enumeration of CDR lock
 */
typedef enum cdr_lock_e {
    CAPI_CDR_UNLOCKED, /**< CDR Locked*/
    CAPI_CDR_LOCKED /**< CDR Unlocked */
} capi_cdr_lock_t; /**< CDR Locked type*/

/**
 * The enumeration of line lock
 */
typedef enum line_lock_e {
    CAPI_LINE_UNLOCKED, /**< Line Un-locked*/
    CAPI_LINE_LOCKED /**< Line Locked */
} capi_line_lock_t; /**< Line Locked type*/

/**
 * The enumeration of client Bh2bh fifo status
 */
typedef enum bh2bh_fifo_status_e {
    CAPI_BH2BH_FIFO_STATUS_NO_COLLISION, /**< No collision */
    CAPI_BH2BH_FIFO_STATUS_IN_COLLISION /**< In collision */
} capi_client_bh2bh_fifo_status_t; /**< bh2bh Fifo Status type*/

/**
 * The enumeration of PLL unlock sticky
 */
typedef enum client_pll_unlock_sticky_e {
    CAPI_PLL_UNLOCK_STICKY_NOT_LOST_LOCK, /**< Not lost lock after first lock up  */
    CAPI_PLL_UNLOCK_STICKY_LOST_LOCK /**< Lost lock after first lock up  */
} capi_client_pll_unlock_sticky_t; /**< bh2bh Fifo Status type*/

/**
 * The enumeration of linked training done
 */
typedef enum linktrn_done_s {
    CAPI_LINKED_TRAINING_NOT_COMPLETED, /**< Linked Training Not Completed */
    CAPI_LINKED_TRAINING_SUCCESSFULLU_COMPLETED /**< Linked Training Successfully Completed */
} capi_linktrn_done_t; /**< Linked Training Done type*/

/**
 * The enumeration of link training error code
 */
typedef enum {

    LNKTRN_ERR_NONE, /*!< 0 no error           */
    LNKTRN_ERR_FRM_LCK, /*!< 1 check frame lock timeout           */
    LNKTRN_ERR_SNR, /*!<2 SNR is lower than threshold */
    LNKTRN_ERR_TIMEOUT, /*!<3 link training timeout */
    LNKTRN_ERR_MAX
} capi_lnktrn_err_t;

/**
 * The enumeration of error code
 */
typedef enum capi_err_code_e {
    CAPI_NO_ERROR /**< No Error Code */
} capi_err_code_t; /**< Error Code type */

/**
 * The enumeration of command accepted
 */
typedef enum command_accepted_e {
    CAPI_COMMAND_NOT_ACCEPTED, /**< Command Not Accepted */
    CAPI_COMMAND_ACCEPTED /**< Command Accepted */
} capi_command_accepted_t; /**< Command Accepted type */

/**
 * The struct of lane status information
 */
typedef struct lane_status_info_s {
    uint16_t error_code; /**< Error Code */
    capi_line_lock_t line_lock; /**< Line Lock */
    capi_cdr_lock_t cdr_lock; /**< CDR Lock */
    capi_los_t los; /**< Lose of Signal */
    capi_pll_lock_t pll_lock; /**< PLL Lock */

    union {
        struct {
            capi_lnktrn_err_t linktrn_err_code; /**< Link Training Error Code */
            capi_linktrn_done_t linktrn_done; /**< Link Training Done */
            capi_adc_sig_clipping_t adc_sig_clipping; /**< ADC Signal Cliping Detected */
        } lw;

        struct {
            capi_client_pll_unlock_sticky_t pll_unlock_sticky; /**< PLL unlock sticky */
            capi_client_bh2bh_fifo_status_t bh2bh_fifo_status; /**< Bh2bh fifo status */
        } client;

    } side;
} capi_lane_status_info_t; /**< Link Status Information t */

/**
 * The union of BH lane mode register
 */

typedef union bh_lane_config_reg_u {
    uint16_t content; /**< BH Lane Mode Register content */

    struct {
#ifdef CAPI_IS_BIG_ENDIAN
        uint16_t rx : 1; /**< Rx disable */
        uint16_t tx : 1; /**< Tx disable */
        uint16_t link_training : 1; /**< Link training */
        uint16_t dfe : 1; /**< DFE */
        uint16_t precoder : 1; /**< Precoder */
        uint16_t ns_es : 1; /**< NS/ES */
        uint16_t medium : 2; /**< Medium */
        uint16_t lane_mode : 2; /**< Lane Mode */
        uint16_t db_lost : 6; /**< DB Lost */
#else
        uint16_t db_lost : 6; /**< DB Lost */
        uint16_t lane_mode : 2; /**< Lane Mode */
        uint16_t medium : 2; /**< Medium */
        uint16_t ns_es : 1; /**< NS/ES */
        uint16_t precoder : 1; /**< Precoder */
        uint16_t dfe : 1; /**< DFE */
        uint16_t link_training : 1; /**< Link training */
        uint16_t tx : 1; /**< Tx disable */
        uint16_t rx : 1; /**< Rx disable */
#endif
    } is;
} bh_lane_config_reg_t; /**< Black Hawk Lane Config Register type */

/**
 * The enumeration of BH DB lost
 */
typedef enum bh_db_lost_e {
    CAPI_BH_DB_LOST_0_9_VSR, /**< DB lost 0-9 VSR */
    CAPI_BH_DB_LOST_10_19_MR, /**< DB lost 10-19 MR */
    CAPI_BH_DB_LOST_20_29_LR /**< DB lost 20-29 LR */
} capi_bh_db_lost_t; /**< Black Hawk DB Lost type */


/**
 * The enumeration of BH medium
 */
typedef enum bh_medium_e {
    CAPI_BH_MEDIUM_PCB, /**< PCB medium */
    CAPI_BH_MEDIUM_COPPER_WIRE, /**< Copper wire medium */
    CAPI_BH_MEDIUM_OPTICAL /**< Optical medium */
} capi_bh_medium_t; /**< BH Medium type */

/**
 * The enumeration of BH Tx
 */
typedef enum bh_tx_e {
    CAPI_BH_tx_ENABLE, /**< Tx enable*/
    CAPI_BH_tx_DISABLE /**< Tx disable*/
} capi_bh_tx_t; /**< Tx type */

/**
 * The enumeration of BH Rx
 */
typedef enum bh_rx_e {
    CAPI_BH_rx_ENABLE, /**< Rx enable*/
    CAPI_BH_rx_DISABLE /**< Rx disable*/
} capi_bh_rx_t; /**< Rx type */

/**
 * The union of line wrapper mode register
 */
typedef union lw_mode_reg_u {
    uint16_t content; /**< Line Wrapper Mode Register content */

    struct {
#ifdef CAPI_IS_BIG_ENDIAN
        uint16_t optical_mode : 1; /**< Optical mode */
        uint16_t phd_mode : 3; /**< Phd Mode */
        uint16_t eq_tap_sel : 2; /**< EQ tap sel */
        uint16_t eqpp : 1; /**< EQPP */
        uint16_t nldet : 1; /**< NLDet */
        uint16_t dfe : 1; /**< DFE */
        uint16_t extended_mode : 1; /**< Extended mode */
        uint16_t r_loop : 1; /**< R loop */
        uint16_t g_loop : 1; /**< G loop */
        uint16_t link_training : 3; /**< Link training */
        uint16_t auto_neg : 1; /**< AutoCL73 */
#else
        uint16_t auto_neg : 1; /**< AutoCL73 */
        uint16_t link_training : 3; /**< Link training */
        uint16_t g_loop : 1; /**< G loop */
        uint16_t r_loop : 1; /**< R loop */
        uint16_t extended_mode : 1; /**< Extended mode */
        uint16_t dfe : 1; /**< DFE */
        uint16_t nldet : 1; /**< NLDet */
        uint16_t eqpp : 1; /**< EQPP */
        uint16_t eq_tap_sel : 2; /**< EQ tap sel */
        uint16_t phd_mode : 3; /**< Phd Mode */
        uint16_t optical_mode : 1; /**< Optical mode */
#endif
    } is;
} lw_mode_reg_t; /**< Line Wrapper mode Register type */

/**
 * The enumeration of LW optical mode
 */
typedef enum lw_optical_mode_e {
    CAPI_LW_OPTICAL_MODE, /**< Optical mode */
    CAPI_LW_COPPER_MODE /**< Copper mode */
} capi_lw_optical_mode_t; /**< Optical Mode type */

/**
 * The enumeration of LW Phd mode
 */
typedef enum lw_phd_mode_e {
    CAPI_LW_PHD_MODE_PRE_CURSOR, /**< Pre-cursor */
    CAPI_LW_PHD_MODE_MMSE, /**< MMSE */
    CAPI_LW_PHD_MODE_SYMMETRICAL, /**< Sumetrical */
    CAPI_LW_PHD_MODE_SYMETRICAL_W_PRECODER /**< Symetrical with precoder */
} capi_lw_phd_mode_t; /**< Phd Mode type */

/**
 * The enumeration of LW EQ tap selection
 */
typedef enum lw_eq_tap_sel_e {
    CAPI_LW_EQ_TAP_SEL_NO_OVERRIDE, /**< No verride */
    CAPI_LW_EQ_TAP_SEL_24_TAPS, /**< 24 taps */
    CAPI_LW_EQ_TAP_SEL_15_TAPS, /**< 15 taps */
    CAPI_LW_EQ_TAP_SEL_9_TAPS, /**< 9 taps */
    CAPI_LW_EQ_TAP_SEL_6_TAPS /**< 6 taps */
} capi_lw_tap_sel_t; /**< EQ Tap Sel type */

/**
 * The enumeration of EQPP
 */
typedef enum lw_eqpp_e {
    CAPI_LW_EQPP_ENABLE, /**< EQPP enable*/
    CAPI_LW_EQPP_DISABLE /**< EQPP disable*/
} capi_lw_eqpp_t; /**< EQPP type */

/**
 * The enumeration of NLDet
 */
typedef enum lw_nldet_e {
    CAPI_LW_NLDET_ENABLE, /**< NLDet enable*/
    CAPI_LW_NLDET_DISABLE /**< NLDet disable*/
} capi_lw_nldet_t; /**< NLDet type */

/**
 * The enumeration of LW DFE
 */
typedef enum lw_dfe_e {
    CAPI_LW_DFE_ENABLE, /**< DFE enable*/
    CAPI_LW_DFE_DISABLE /**< DFE disable*/
} capi_lw_dfe_t; /**< DFE type */

/**
 * The enumeration of BH slicer mode
 */
typedef enum capi_slicer_mode_e {
    CAPI_BH_SLICER_MODE_NS, /**< NS slicer mode */
    CAPI_BH_SLICER_MODE_ES /**< ES slicer mode */
} capi_bh_slicer_mode_t; /**< slicer mode type */

/**
 * The enumeration of BH precoder
 */
typedef enum bh_precoder_e {
    CAPI_BH_PRECODER_ENABLE, /**< Precoder enable */
    CAPI_BH_PRECODER_DISABLE /**< Precoder disable */
} capi_bh_precoder_t; /**< Precoder type */

/**
 * The enumeration of LW extended mode
 */
typedef enum lw_extended_e {
    CAPI_LW_EXTENDED_MODE_NO_OVERRIDE, /**< No override */
    CAPI_LW_EXTENDED_MODE_SLICER, /**< Slicer */
    CAPI_LW_EXTENDED_MODE_REGULAR_SLICER /**< Regular sliver */
} capi_lw_extended_mode_t; /**< Extended Mode type */

/**
 * The enumeration of LW G loop
 */
typedef enum lw_g_loop_e {
    CAPI_LW_G_LOOP_ENABLE, /**< G loop enable */
    CAPI_LW_G_LOO_DISABLE /**< G loop disable */
} capi_lw_g_loop_t; /**< G Loop type */

/**
 * The enumeration of LW R loop
 */
typedef enum lw_r_loop_e {
    CAPI_LW_R_LOOP_ENABLE, /**< R loop enable */
    CAPI_LW_R_LOOP_DISABLE /**< R loop disable */
} capi_lw_r_loop_t; /**< R Loop type */

/**
 * The enumeration of LW link training
 */
typedef enum lw_link_training_e {
    CAPI_LW_LINK_TRAINING_NONE, /**< Link training none */
    CAPI_LW_LINK_TRAINING_CL73, /**< Link training CL73 */
    CAPI_LW_LINK_TRAINING_802_3CD_NRZ, /**< Link training 802.3cd NRZ */
    CAPI_LW_LINK_TRAINING_802_3CD_PAM4, /**< Link training 802.3cd PAM4 */
    CAPI_LW_LINK_TRAINING_802_3CD_PAM4_PRECODER /**< Link training 802.3cd PAM4 precoder */
} capi_lw_link_training_t; /**< Link Training type */

/**
 * The enumeration of LW CL73
 */
typedef enum lw_cl73_e {
    CAPI_BH_CL73_ENABLE, /**< CL73 enable */
    CAPI_BH_CL73_DISABLE /**< CL73 disable */
} capi_lw_cl73_t; /**< CL73 type */

/**
 * The enumeration of data rates
 */
typedef enum data_rate_e {
    CAPI_1G_DATA_RATE, /**< 1 Gbps data rate */
    CAPI_2G_DATA_RATE, /**< 2 Gbps data rate */
    CAPI_10G_DATA_RATE, /**< 25 Gbps data rate */
    CAPI_25G_DATA_RATE, /**< 50 Gbps data rate */
    CAPI_50G_DATA_RATE, /**< 100 Gbps data rate */
    CAPI_200G_DATA_RATE, /**< 200 Gbps data rate */
    CAPI_400G_DATA_RATE, /**< 400 Gbps data rate */
    CAPI_600G_DATA_RATE, /**< 600 Gbps data rate */
    CAPI_800G_DATA_RATE, /**< 800 Gbps data rate */
    CAPI_1000G_DATA_RATE, /**< 1 Tbps data rate */
    CAPI_1200G_DATA_RATE, /**< 1.2 Tbps data rate */
    CAPI_1600G_DATA_RATE, /**< 1.6 Tbps data rate */
    CAPI_2000G_DATA_RATE /**< 2 Tbps data rate */
} capi_data_rate_t; /**< Data Rate type */

/**
 * The enumeration of firmware image type 
 */
typedef enum capi_firmware_image_type_s {
    FIRMWARE_IMAGE_DEFAULT, /**< default image */
    FIRMWARE_IMAGE_J /**< image */
} capi_firmware_image_type_t; /**< fimrware image type */

/**
 * A structure to represent each phy element of the phy list
 */
typedef struct capi_load_phy_list_s {
    uint32_t addr; /**< PHY address (PHYAD) used by this PHY */
    capi_firmware_image_type_t image_type; /**< firmware image type for this PHY */
} capi_load_phy_info_t; /**< represent each phy element of the phy list */

/**
 * A structure to represent phy list
 */
typedef struct capi_firmware_load_phy_list_s {
    capi_load_phy_info_t* phy_info; /**< pointer to the phy list*/
    uint32_t num_of_phy; /**< the number of phys in the phy list*/
} capi_firmware_load_phy_list_t; /**< PHY list */

/**
 * The enumeration of access bus interface
 */
typedef enum capi_bus_intf_e {
    CAPI_ACCESS_MODE_MDIO = 0,
    CAPI_ACCESS_MODE_I2C
} capi_bus_intf_t;

/**
 * The enumeration of Downloading Mechanism
 */
typedef enum download_mode_e {
    CAPI_DOWNLOAD_MODE_MDIO_SRAM, /**< Download via MDIO to SRAM */
    CAPI_DOWNLOAD_MODE_I2C_SRAM, /**< Download via I2C to SRAM*/
    CAPI_DOWNLOAD_MODE_MDIO_EEPROM, /**< Download via MDIO to EEPRM*/
    CAPI_DOWNLOAD_MODE_I2C_EEPROM, /**< Download via I2C to EEPRM*/
} capi_download_mode_t; /**< Downloading Mode type */

/**
 * A structure to represent the status 
 */
typedef struct status_info_s {
    uint32_t version; /**< Version */
    uint32_t sub_version; /**< Sub Version */
    uint32_t crc_check; /**< CRC check */
    uint16_t bh_uc_version_major;
    uint8_t  bh_uc_version_minor;
    boolean result; /**< Download Result */   
    uint32_t read_bh_crc;
} capi_status_info_t; /**< Download Status type */

/**
 * A structure to represent firmware image
 */
typedef struct capi_image_info_s {
    uint32_t* image_ptr;
    uint32_t  image_size;
} capi_image_info_t; /**< firmware info type */

typedef enum chip_default_mode_e {
    CAPI_NO_DEFAULT_MODE = 0,
    CAPI_100G_FWD_GBOX_BIT_MUX_MODE = 1,
    CAPI_100G_KR4FEC_TO_KP4FEC = 2,
    CAPI_50G_PAM4_RPTR_MODE = 3
} chip_default_mode_t;
/**
 * The struct of static_config
 */
typedef struct millenio_static_config_s {
    bool avs_enable;
    chip_default_mode_t chip_default_mode;
} millenio_static_config_t;

/**
 * A structure to represent access interface mechanisms
 */
typedef struct capi_access_intf_s {
    capi_bus_intf_t bus;
    broadcast_enable_t enable;
} capi_broadcast_intf_t;

/**
 * A structure to represent download information
 */
typedef struct download_info_s {
    capi_status_info_t status; /**< Download Status */
    capi_download_mode_t mode; /**< Download Mode */
    millenio_static_config_t* millenio_static_config_ptr; /**< static_config */
    capi_image_info_t image_info;
} capi_download_info_t; /**< Download info type */

/**
 * The enumeration of reset modes
 */
typedef enum reset_mode_e {
    CAPI_HARD_RESET_MODE, /**< Hard reset mode */
    CAPI_SOFT_RESET_MODE /**< Soft reset mode */
} capi_reset_mode_t; /**< Reset mode type */


/**
 * The enumeration of serboot
 */
typedef enum serboot_status_e {
    CAPI_SERBOOT_DISABLED, /**< serboot disable */
    CAPI_SERBOOT_ENABLED /**< serboot enable */
} capi_serboot_status_t;

/**
 * The enumeration of interface modes
 */
typedef enum interface_mode_e {
    CAPI_CR_INTERFACE_TYPE, /**< CR interface type */
    CAPI_KR_INTERFACE_TYPE, /**< KR interface type */
    CAPI_XX_INTERFACE_TYPE /**< Count reset type */
} capi_interface_t; /**< Interface type */

/**
 * The enumeration of interface mode
 */
typedef enum capi_interface_mode_e {
    CAPI_IEEE_INTERFACE_MODE, /**< IEEE interface mode */
    CAPI_OTN_INTERFACE_MODE, /**< OTN interface mode */
    CAPI_HIGIG_INTERFACE_MODE /**< HIGIG interface mode */
} capi_interface_mode_t; /**< Interface Mode type */

typedef enum capi_polarity_e {
    POLARITY_NOT_INVERT = 0, /**< Polarity not inverted  */
    POLARITY_INVERT = 1, /**< Polarity inverted  */
    POLARITY_SWAP = 2 /**< Polarity swap  */
} capi_polarity_t; /**< Polarity type */

typedef enum capi_direction_e {
    DIR_INGRESS, /**< Ingress: LINE -> DW -> Serdes -> Switcher  */
    DIR_EGRESS, /**< Egress: Switcher -> Serdes -> DW -> LINE  */
    DIR_BOTH
} capi_direction_t;

typedef struct capi_polarity_info_s {
    capi_direction_t direction; /**< Direction   */
    capi_polarity_t polarity; /**< Polarity setting */
    capi_enable_t en_disable; /**< Enable/Disable*/
} capi_polarity_info_t; /**< Polarity Info type */

typedef struct capi_reg_info_s {
    uint32_t reg_address; /**< Register Address */
    uint32_t content; /**< Register Value */
} capi_reg_info_t;

typedef struct capi_phy_power_s {
    capi_switch_t rx;
    capi_switch_t tx;
} capi_phy_power_t;

/**
 * The enumeration of loopback modes
 */
typedef enum loopback_mode_e {
    CAPI_GLOBAL_LOOPBACK_MODE, /**< Global loopback mode */
    CAPI_GLOBAL_PMD_LOOPBACK_MODE, /**< Global PMD loopback mode, line side deep or G-Loop */
    CAPI_GLOBAL_PCS_LOOPBACK_MODE, /**< Global PCS loopback mode, No PCS for Millenio */
    CAPI_REMOTE_PMD_LOOPBACK_MODE, /**< Remote PMD loopback mode, line side R-LOOP */
    CAPI_REMOTE_PCS_LOOPBACK_MODE, /**< Remote PCS loopback mode, No PCS for Millenio */
    CAPI_SYSTEM_GLOBAL_LOOPBACK_MODE, /**< System global loopback mode */
    CAPI_SYSTEM_GLOBAL_PMD_LOOPBACK_MODE, /**< System global PMD loopback mode, serdes dig or deep loop */
    CAPI_SYSTEM_GLOBAL_PCS_LOOPBACK_MODE, /**< System global PCS loopback mode, No PCS for Millenio */
    CAPI_SYSTEM_REMOTE_PMD_LOOPBACK_MODE, /**< System remote PMD loopback mode, serdes R-LOOP */
    CAPI_SYSTEM_REMOTE_PCS_LOOPBACK_MODE, /**< System remote PCS loopback mode, No PCS for Millenio */
    CAPI_LAST_LOOPBACK_MODE /**< Last loopback mode */
} capi_loopback_mode_t; /**< Loopback Mode type */

typedef struct capi_loopback_s {
    capi_loopback_mode_t mode;
    uint32_t enable;
} capi_loopback_t;

typedef struct pmd_info_s {
    uint32_t pll_lock; /**< serdes pll lock */
    uint32_t cdr_lock; /**< serdes cdr lock */
    uint32_t los; /**< serdes LOS */
    uint32_t tx_squelch; /**< serdes tx_squelch */
} capi_pmd_info_t; /**< PMD Information type */

/*GP interface interface*/
typedef union capi_lane_status_u {
    uint8_t bytes;

#ifdef CAPI_IS_BIG_ENDIAN
    struct {
        uint8_t linktrn_err : 2; /**< (i) LW channel status: 1-link training error */
        uint8_t linktrn_done : 1; /**< (i) LW channel status: 1-link training done */
        uint8_t cdrlock : 1; /**< (i) LW channel status: 1-CDR locked */
        uint8_t tx_ready : 1; /**< (i) LW channel status: TX ready   */
        uint8_t adcclip : 1; /**< (i) LW channel status: 1-Dectect the clipping of ADC */
        uint8_t los : 1; /**< (i) LW channel status: 1-LOS */
        uint8_t plllock : 1; /**< (i) LW channel status: 1-PLL locked   */
    } lw;

    struct {
        uint8_t reserved : 3;
        uint8_t bh2bh_fifo_status : 1;
        uint8_t pll_unlock_sticky : 1; /**< */
        uint8_t cdr_lock : 1; /**< (i) CLIENT channel status: 1-CDR locked */
        uint8_t los : 1; /**< (i) CLIENT channel status: 1-LOS */
        uint8_t pll_lock : 1; /**< (i) CLIENT channel status: 1-PLL locked   */
    } client;
#else /* CAPI_IS_LITTLE_ENDIAN */
    struct {
        uint8_t plllock : 1; /**< (i) LW channel status: 1-PLL locked   */
        uint8_t los : 1; /**< (i) LW channel status: 1-LOS */
        uint8_t adcclip : 1; /**< (i) LW channel status: 1-Dectect the clipping of ADC */
        uint8_t tx_ready : 1; /**< (i) LW channel status: TX ready   */
        uint8_t cdrlock : 1; /**< (i) LW channel status: 1-CDR locked */
        uint8_t linktrn_done : 1; /**< (i) LW channel status: 1-link training done */
        uint8_t linktrn_err : 2; /**< (i) LW channel status: 1-link training error */
    } lw;

    struct {
        uint8_t pll_lock : 1; /**< (i) CLIENT channel status: 1-PLL locked   */
        uint8_t los : 1; /**< (i) CLIENT channel status: 1-LOS */
        uint8_t cdr_lock : 1; /**< (i) CLIENT channel status: 1-CDR locked */
        uint8_t pll_unlock_sticky : 1; /**< */
        uint8_t bh2bh_fifo_status : 1;
        uint8_t reserved : 3;
    } client;
#endif /* CAPI_IS_BIG_ENDIAN */

} capi_lane_status_t;

typedef enum capi_prbs_type_e {
    CAPI_PRBS_LINE_WRAPPER,
    CAPI_PRBS_BLACKHAWK,
    CAPI_PRBS_FEC_INGRESS,
    CAPI_PRBS_FEC_EGRESS,
    CAPI_PRBS_KP4_CLIENT,
    CAPI_PRBS_KP4_LINE,
    CAPI_PRBS_SFEC,
} capi_prbs_type_t;

/**
 * The enumeration of PRBS polynomial type
 */
typedef enum capi_bh_prbs_poly_e {
    CAPI_BH_PRBS_POLY_7 = 0, /**< BH PRBS polynomial 7 */
    CAPI_BH_PRBS_POLY_9 = 1, /**< BH PRBS polynomial 9 */
    CAPI_BH_PRBS_POLY_11 = 2, /**< BH PRBS polynomial 11 */
    CAPI_BH_PRBS_POLY_15 = 3, /**< BH PRBS polynomial 15 */
    CAPI_BH_PRBS_POLY_23 = 4, /**< BH PRBS polynomial 23 */
    CAPI_BH_PRBS_POLY_31 = 5, /**< BH PRBS polynomial 31 */
    CAPI_BH_PRBS_POLY_58 = 6, /**< BH PRBS polynomial 58 */
    CAPI_BH_PRBS_POLY_49 = 7, /**< BH PRBS polynomial 49 */
    CAPI_BH_PRBS_POLY_10 = 8, /**< BH PRBS polynomial 10 */
    CAPI_BH_PRBS_POLY_20 = 9, /**< BH PRBS polynomial 20 */
    CAPI_BH_PRBS_POLY_13 = 10, /**< BH PRBS polynomial 13 */
    CAPI_BH_PRBS_POLY_COUNT /**< BH PRBS polynomial count */
} capi_bh_prbs_poly_t; /**< BH PRBS Polynomial type */

typedef enum capi_lw_prbs_mon_poly_e {
    CAPI_LW_PRBS_MON_POLY_58 = 0, /**< LW PRBS MON polynomial 58 */
    CAPI_LW_PRBS_MON_POLY_31 = 1, /**< LW PRBS MON polynomial 31 */
    CAPI_LW_PRBS_MON_POLY_7 = 2, /**< LW PRBS MON polynomial 7 */
    CAPI_LW_PRBS_MON_POLY_9 = 3, /**< LW PRBS MON polynomial 9 */
    CAPI_LW_PRBS_MON_POLY_10 = 4, /**< LW PRBS MON polynomial 10 */
    CAPI_LW_PRBS_MON_POLY_11 = 5, /**< LW PRBS MON polynomial 11 */
    CAPI_LW_PRBS_MON_POLY_13 = 6, /**< LW PRBS MON polynomial 13 */
    CAPI_LW_PRBS_MON_POLY_15 = 7, /**< LW PRBS MON polynomial 15 */
    CAPI_LW_PRBS_MON_POLY_20 = 8, /**< LW PRBS MON polynomial 20 */
    CAPI_LW_PRBS_MON_POLY_23 = 9, /**< LW PRBS MON polynomial 23 */
    CAPI_LW_PRBS_MON_POLY_49 = 10, /**< LW PRBS MON polynomial 49 */
    CAPI_LW_PRBS_MON_POLY_COUNT /**< LW PRBS MON polynomial count */
} capi_lw_prbs_mon_poly_t; /**< LW PRBS Polynomial type */

/** PRBS Checker Mode Enum */
typedef enum capi_bh_prbs_checker_mode_e {
    CAPI_BH_PRBS_SELF_SYNC_HYSTERESIS = 0,
    CAPI_BH_PRBS_INITIAL_SEED_HYSTERESIS = 1,
    CAPI_BH_PRBS_INITIAL_SEED_NO_HYSTERESIS = 2
} capi_bh_prbs_checker_mode_t;

typedef enum capi_lw_prbs_gen_poly_e {
    CAPI_LW_PRBS_GEN_POLY_7 = 0, /**< LW PRBS GEN polynomial 7 */
    CAPI_LW_PRBS_GEN_POLY_9 = 1, /**< LW PRBS GEN polynomial 9 */
    CAPI_LW_PRBS_GEN_POLY_11 = 2, /**< LW PRBS GEN polynomial 11 */
    CAPI_LW_PRBS_GEN_POLY_15 = 3, /**< LW PRBS GEN polynomial 15 */
    CAPI_LW_PRBS_GEN_POLY_23 = 4, /**< LW PRBS GEN polynomial 23 */
    CAPI_LW_PRBS_GEN_POLY_31 = 5, /**< LW PRBS GEN polynomial 31 */
    CAPI_LW_PRBS_GEN_POLY_58 = 6, /**< LW PRBS GEN polynomial 58 */
    CAPI_LW_PRBS_GEN_POLY_49 = 7, /**< LW PRBS GEN polynomial 49 */
    CAPI_LW_PRBS_GEN_POLY_13 = 8, /**< LW PRBS GEN polynomial 13 */
    CAPI_LW_PRBS_GEN_POLY_10 = 9, /**< LW PRBS GEN polynomial 10 */
    CAPI_LW_PRBS_GEN_POLY_20 = 10, /**< LW PRBS GEN polynomial 20 */
    CAPI_LW_PRBS_GEN_POLY_COUNT /**< LW PRBS GEN polynomial count */
} capi_lw_prbs_gen_poly_t;

typedef enum capi_fec_prbs_gen_poly_e {
    CAPI_FEC_PRBS_GEN_POLY_58 = 0, /**< FEC PRBS GEN polynomial 58 */
    CAPI_FEC_PRBS_GEN_POLY_31 = 1, /**< FEC PRBS GEN polynomial 31 */

    CAPI_FEC_PRBS_GEN_POLY_COUNT /**<FEC PRBS GEN polynomial count */
} capi_fec_prbs_gen_poly_t;

typedef enum capi_dump_type_e {
    CAPI_DUMP_DEFAULT,
    CAPI_DUMP_FSM
} capi_dump_type_t;

/*
#define DUMP_START_ADDRESS 0x2C000
#define DUMP_SIZE 0xF00
*/

typedef struct capi_dump_info_s {
    capi_dump_type_t dump_type;
} capi_dump_info_t;

typedef struct capi_prbs_poly_e {
    capi_bh_prbs_poly_t bh_poly; /**< BH PRBS polynomial */
    capi_lw_prbs_mon_poly_t lw_pmon_poly; /**< LW PRBS MON polynomial */
    capi_lw_prbs_gen_poly_t lw_pgen_poly; /**< LW PRBS GEN polynomial */
    capi_fec_prbs_gen_poly_t fec_pgen_poly; /**< FEC PRBS GEN polynomial */
} capi_prbs_poly_t;

typedef struct capi_prbs_cfg_s {
    capi_prbs_poly_t poly; /**< polynomial */
    capi_bh_prbs_checker_mode_t bh_checker_mode;
    uint32_t rx_invert; /**< RX Invert */
    uint32_t tx_invert; /**< TX Invert */

} capi_prbs_cfg_t;

typedef struct capi_prbs_en_s {
    capi_enable_t enable; /**< PRBS enable info */
    uint32_t interval; /**< PRBS interval */
    uint32_t count; /**< PRBS count */

} capi_prbs_en_t;

typedef struct capi_prbs_err_inject_s {
    capi_enable_t enable; /**< PRBS enable info */
    uint32_t inject_err_num; /**< PRBS err */

} capi_prbs_err_inject_t;

typedef struct prbs_info_s {
    capi_prbs_type_t ptype; /**< PRBS type */
    capi_direction_t direction; /**< Direction or transceiver mode */

    union {
        capi_prbs_cfg_t pcfg; /**< PRBS config info */
        capi_prbs_en_t pen; /**< PRBS enable info */
    } op;
} capi_prbs_info_t; /**< PRBS Information type */

typedef struct prbs_ml_err_s {
#ifdef CAPI_IS_BIG_ENDIAN
    uint32_t msb_err;
    uint32_t lsb_err;
#else
    uint32_t lsb_err;
    uint32_t msb_err;
#endif
} prbs_ml_err_t;

typedef struct prbs_status_s {
    capi_prbs_type_t prbs_type;
    uint32_t lock; /**< Whether PRBS is currently locked */
    uint32_t lock_loss; /**< Whether PRBS was unlocked since last call */

    union {
        uint64_t s_err;
        prbs_ml_err_t ml_err;
    } err; /**< PRBS errors count */
} capi_prbs_status_t; /**< PRBS status type */

/**
 * The structure contain the chip level information
 */
typedef struct capi_chip_info_s {
    uint32_t chip_id; /**< Identification */
    uint32_t chip_revision; /**< Revision */
} capi_chip_info_t; /**< Chip Information type */

/**
 * This Enum contains capi eyescan modes
 */
typedef enum capi_eyescan_mode_e {
    CAPI_EYESCAN_MODE_FAST = 0, /**< Fast eyescan resoultion. */
    CAPI_EYESCAN_MODE_LOW_BER, /**< Allow more aquirate BER resolution */
    CAPI_EYESCAN_MODE_BER_PROJ, /**< Do BER projection */
    CAPI_EYESCAN_MODE_LAST /**< Last Element Counter */
} capi_eyescan_mode_t; /**< Eyescan Mode type */

/**
 * The structure contains capi eyescan options
 */
typedef struct capi_eyescan_option_s {
    uint32_t linerate_in_khz; /**< */
    uint16_t timeout_in_ms; /**< */
    int8_t horz_max; /**< */
    int8_t horz_min; /**< */
    int8_t hstep; /**< */
    int8_t vert_max; /**< */
    int8_t vert_min; /**< */
    int8_t vstep; /**< */
    uint8_t ber_proj_scan_mode; /**< For BER projection Controls the direction and polarity of the test. */
    uint8_t ber_proj_timer_cnt; /**< BER proj total measurement time in units of ~1.3 seconds. */
    uint8_t ber_proj_err_cnt; /**< BER proj the error threshold it uses to step to next measurement in units of 16. */
    int8_t mode; /**< */
} capi_eyescan_option_t; /**< Eyescan Option type */

/**
 * The structure contains capi eyescan information
 */
typedef struct capi_eyescan_info_s {
    uint32_t flags; /**< flags???? */
    capi_eyescan_mode_t mode; /**< mode */
    capi_eyescan_option_t option; /**< option */
} capi_eyescan_info_t; /**< Eyescan Information type */

/** Eye margin projection BER mode settings **/
typedef enum capi_eye_diag_ber_mode_enum {
    CAPI_EYE_DIAG_BER_POS  = 0,
    CAPI_EYE_DIAG_BER_NEG  = 1,
    CAPI_EYE_DIAG_BER_VERT = 0,
    CAPI_EYE_DIAG_BER_HORZ = 1<<1,
    CAPI_EYE_DIAG_BER_PASS = 0,
    CAPI_EYE_DIAG_BER_INTR = 1<<2,
    CAPI_EYE_DIAG_BER_P1_NARROW = 1<<3,
    CAPI_EYE_DIAG_BER_P1_WIDE = 0,
    CAPI_EYE_DIAG_BER_FAST = 1<<6
} capi_eye_diag_ber_mode_t;

/**
 * The structure contains capi eye margin projection info
 */
typedef struct capi_eye_margin_proj_info_s {
    uint64_t rate; /**< data rate in Hz */
    uint8_t ber_scan_mode; /**< the type of test used to take the data(use #capi_eye_diag_ber_mode_t) */
    uint8_t timer_control; /**< the total test time in units of ~1.31 seconds */
    uint8_t max_error_control; /**< the error threshold for test in units of 16.(4=64 errors) */
} capi_eye_margin_proj_info_t; /**< Eyescan Information type */

/**
 * The structure contains capi slicer offset
 */
typedef struct capi_diag_slicer_offset_s {
    uint32_t offset_pe;
    uint32_t offset_ze;
    uint32_t offset_me;
    uint32_t offset_po;
    uint32_t offset_zo;
    uint32_t offset_mo;
} capi_diag_slicer_offset_t; /**< Diagnostic Slicer type */

typedef struct capi_core_diagnostics_s {
    uint32_t temperature;
    uint32_t pll_range;
} capi_core_diagnostics_t;

/**
 * The structure contains capi diagnostisc eyescan
 */
typedef struct capi_diag_eyescan_s {
    uint32_t heye_left;
    uint32_t heye_right;
    uint32_t veye_upper;
    uint32_t veye_lower;
} capi_diag_eyescan_t; /**< Diagnostic Eyescan type */

/**
 * The structure contains capi diagnostic information
 */
typedef struct capi_phy_diag_info_s {
    uint32_t signal_detect;
    uint32_t vga_bias_reduced;
    uint32_t postc_metric;
    uint8_t osr_mode;
    uint8_t pmd_mode;
    uint32_t rx_lock;
    int32_t rx_ppm;
    int32_t tx_ppm;
    uint32_t clk90_offset;
    uint32_t clkp1_offset;
    uint32_t p1_lvl;
    uint32_t m1_lvl;
    uint32_t dfe1_dcd;
    uint32_t dfe2_dcd;
    uint32_t slicer_target;
    capi_diag_slicer_offset_t slicer_offset;
    capi_diag_eyescan_t eyescan;
    uint32_t state_machine_status;
    uint32_t link_time;
    int pf_main;
    int pf_hiz;
    int pf_bst;
    int pf_low;
    int pf2_ctrl;
    int vga;
    int dc_offset;
    int p1_lvl_ctrl;
    int dfe1;
    int dfe2;
    int dfe3;
    int dfe4;
    int dfe5;
    int dfe6;
    int txfir_pre2;
    int txfir_pre;
    int txfir_main;
    int txfir_post1;
    int txfir_post2;
    int txfir_post3;
    int tx_amp_ctrl;
    uint8_t br_pd_en;
    uint32_t state_mfg_diag_inst; /**< Specfic device block */
    int state_mfg_diag_op_type; /**< Operation type */
    int state_mfg_diag_op_cmd; /**< Operation type */
    void* state_mfg_diag_arg; /**< Argument pointer */
    int pf3_ctrl;
    int ffe_enable;
    int ffe1;
    int ffe2;
    int8_t lane_reset_state;
    int8_t tx_reset_state;
    int8_t uc_stop_state;
    int8_t ucv_lane_status;
    int8_t tx_pll_select;
    int8_t rx_pll_select;
    int8_t rx_eye_size;

    CAPI_FLOAT rx_ppm_real;
    CAPI_FLOAT tx_ppm_real;
    uint8_t modulation;
    int8_t dc_offset_array[48];
    CAPI_FLOAT snr;
    CAPI_FLOAT slice_historgram;
    CAPI_FLOAT ffe_real[24];
    uint8_t tr_skew[8];
    uint8_t peaking_filter;
    int8_t capture_mem_adc[576];
    int8_t capture_mem_eq[576];
    int16_t tr_phase;
    CAPI_FLOAT dc_offset_real[48];
    int8_t dpga_array[48];
    CAPI_FLOAT dpga_real[48];
    int32_t channel_id[8];
    uint32_t adcclip_cnt;

} capi_diag_info_t; /**< Diagnostic Information type */

/**
 * The enumeration of lane control
 */
typedef enum capi_lane_ctrl_e {
    LANE_RESET, /**< reset tx data path */
    LANE_SQUELCH_ON, /**< squelch tx */
    LANE_SQUELCH_OFF, /**< squelch tx off */
    LANE_TX_TRAFFIC_DISABLE, /**< disable tx traffic */
    LANE_TX_TRAFFIC_ENABLE, /**< enable tx traffic */
    LANE_TX_ELECTRICAL_IDLE_ENABLE, /**< enable elctrical idle */
    LANE_TX_ELECTRICAL_IDLE_DISABLE /**< disable elctrical idle */
} capi_lane_ctrl_t;

/**
 * The Enumeration of lane control info
 */
typedef struct capi_lane_ctrl_info_s {
    capi_direction_t direction; /**< Tranceiver mode (Duplex, RX, TX) */
    capi_lane_ctrl_t lane_ctrl; /**< Lane Control */
    uint8_t yes_or_nob; /* return value of lane_control_command, 0=no; 1=yes;*/
} capi_lane_ctrl_info_t; /**< Lane Control Info type */

/** TXFIR Tap Enable Enum */
typedef enum capi_bh_txfir_tap_enable_e {
    CAPI_NRZ_LP_3TAP,
    CAPI_NRZ_6TAP,
    CAPI_PAM4_LP_3TAP,
    CAPI_PAM4_6TAP
} capi_bh_txfir_tap_enable_t;

/**
 * The structure of tx info
 */

/** LW in independent mode, TX PRECODE option */
typedef enum capi_lw_tx_precode_indep_e {
    CAPI_LW_INDEP_TX_PRECODE_DEFAULT = 0,
    CAPI_LW_INDEP_TX_PRECODE_OFF = 1,
    CAPI_LW_INDEP_TX_PRECODE_ON = 2
} capi_lw_tx_precode_indep_t;

typedef struct capi_tx_info_s {
    int16_t pre1;
    int16_t pre2;
    int16_t main;
    int16_t post1;
    int16_t post2;
    int16_t post3;
    int16_t amp;
    int16_t drivermode;
    capi_bh_txfir_tap_enable_t enable_taps;
    int8_t tap_index;
    int16_t tap_value;
    capi_lw_tx_precode_indep_t tx_precode; /**<[0, 1] LW TX pre code enable: 1-enable; 0-disable*/
    uint8_t  tx_graycode; /**<[0, 1] LW TX gray code enable: 1-enable; 0-disable*/
    
    /*module customer request*/
    /**<0 -- Firmware control TX parameter setting; (default)
        1 Optical user setting override active. This is the list from system team:
        TX Analog 
        0x58003000 -- ANA_TX_ANA_TX_CTRL_0
        0x58003004  -- ANA_TX_ANA_TX_CTRL_1
        0x58003008  -- ANA_TX_ANA_TX_CTRL_2
        0x5800300C  -- ANA_TX_ANA_TX_CTRL_3
        TX Level Shift
        0x58001828 -- TX_FIR_CONFIG1
        0x5800182C  -- TX_FIR_CONFIG2
        TX FIR  
        0x580034CC  -- TX_FED_PAM_TXFIR_TAP_CONTROL0
        0x580034D0  -- TX_FED_PAM_TXFIR_TAP_CONTROL1
        0x580034D4  -- TX_FED_PAM_TXFIR_TAP_CONTROL2
        0x580034D8  -- TX_FED_PAM_TXFIR_TAP_CONTROL3
        0x580034DC  -- TX_FED_PAM_TXFIR_TAP_CONTROL4
        0x580034E0  -- TX_FED_PAM_TXFIR_TAP_CONTROL5
        0x580034E4  -- TX_FED_PAM_TXFIR_TAP_CONTROL6
        0x580034E8 -- TX_FED_PAM_TXFIR_TAP_CONTROL7
        0x580034EC -- TX_FED_PAM_TXFIR_TAP_CONTROL8
        0x580034F0 -- TX_FED_PAM_TXFIR_TAP_CONTROL9
        0x580034F4  -- TX_FED_PAM_TXFIR_TAP_CONTROL10
        0x580034F8  -- TX_FED_PAM_TXFIR_TAP_CONTROL11
        */
    uint8_t  tx_optical_override; /**<[0, 1] */
} capi_tx_info_t; /**< Tx Info type */

/**
 * The structure of value override
 */
typedef struct capi_value_override_s {
    uint32_t enable; /**< this parameter indicate the paramter is valid for "set" function*/
    int32_t value; /**<  */
} capi_value_override_t; /**< Value Override type */

/**
 * The structure of rx info
 */
typedef struct capi_rx_info_s {
    capi_value_override_t vga; /**< x */
    uint32_t num_of_dfe_taps; /**< number of elements in DFE array */
    capi_value_override_t dfe[CAPI_NUM_DFE_TAPS]; /**<  MILLENIO_NUM_DFE_TAPS ?????   */
    capi_value_override_t peaking_filter; /**< [0, 31] peaking value in Binary coded */
    capi_value_override_t low_freq_peaking_filter; /**< */
    uint32_t rx_adaptation_on; /**< */
    capi_value_override_t high_freq_peaking_filter; /**< */
    capi_value_override_t ffe1; /**< Feed Forward Equalization */
    capi_value_override_t ffe2; /**< Feed Forward Equalization */
    uint8_t tap_index; /*??? */
    int8_t tap_value; /*??? */

    /*line side */
    capi_value_override_t  dc_wander_mu; /**< [0,4] 3'b000:  mu = 2^-123'b001:  mu = 2^-113'b010:  mu = 2^-103'b011:  mu = 2^-93'b100:  mu = 2^-8 */
    capi_value_override_t  gain_boost;  /**< [0,30] Coarse PGA gain boost code to provide addition gain up to 6dB, Binary coded*/
    capi_value_override_t  nldet_en;   /**< [0, 1] enable/disable Non-Linear Detection in PAM4 mode */
    capi_value_override_t  phase_auto_tune_en;   /**< [0, 1] enable/disable phase auto tuning algorithm */
    capi_value_override_t  los_th_idx;   /**< [0, 11] line side LOS threshold mapping index */
    capi_value_override_t  inlos_th_idx;   /**<[0, 11]line side INLOS threshold mapping index */
    capi_value_override_t  outlos_th_idx;     /**<[0, 11]line side OUTLOS threshold mapping index */
    capi_value_override_t  elos_ignore;     /**<[0, 1]line side ignore ELOS no matter electrical LOS or optical LOS */
    capi_value_override_t  oplos_ignore;     /**<[0, 1]line side ignore OPLOS no matter electrical LOS or optical LOS */
    /*auto phase_bias tuning config */
    capi_value_override_t  dynamic_phase_auto_tune_en;   /**< [0, 1] line side enable dynamic auto phase tuning */
    capi_value_override_t  max_phase_bias_th;   /**< [-16, 15] line side maximum phase bias threshold */
    capi_value_override_t  min_phase_bias_th;   /**< [-16, 15] line side minimum phase bias threshold */

    capi_value_override_t  exslicer; /**< [0, 2] line side 0--firmware use default(optical use regular slicer; copper use extended slicer); 1--regular slicer ; 2--externed slicer*/
    capi_value_override_t  kp_tracking; /**< [0, 7] kp parameters applicable after link up*/
    capi_value_override_t  kf_tracking; /**< [0, 7] kf parameters applicable after link up*/
    capi_value_override_t  kp; /**< [0, 7] kp parameters applicable during link*/
    capi_value_override_t  kf; /**< [0, 7] kf parameters applicable during link*/
    capi_value_override_t  rx_graycode;  /**< [0, 1] LW RX gray code enable: 1-enable; 0-disable*/
    capi_value_override_t  kp_hlf_stp; /**< [0, 1] kp half step parameters applicable during link*/
    capi_value_override_t  kp_tracking_hlf_stp; /**< [0, 1] kp half step parameters applicable after link up*/
    capi_value_override_t  enable_cu_pam_kp_sweep; /**< Eanble PAM4 KP sweep for Copper and PAM4 mode*/
    capi_value_override_t  ffe2_en; /**< [0, 1] Eanble FFE2 features.*/
    capi_value_override_t  analog_rx_bw; /**< [0, 7] or 0xFF; Config RX analog bw. when the value is set to 0xFF, the user forced value will be cleared. Firmware will apply firmware default value;*/
    capi_value_override_t  dpam_pf_init_sweep_en; /**< [0, 1] Config peaking filter initial sweep enabled. In Default, firmware enable this feature;;*/

} capi_rx_info_t; /**< Rx Info type */

/**
 * The enumeration of core version
 */
typedef enum capi_core_version_e {
    CORE_VERSION_A0, /**< A0 Version */
    CORE_VERSION_NONE
} capi_core_version_t; /**< Core Version type */

/**
 * The structure of core info
 */
typedef struct capi_core_info_s {
    capi_core_version_t core_version; /* core version */
    uint32_t serdes_id; /* serdes_id */
    uint32_t phy_id0; /* phy_id0 */
    uint32_t phy_id1; /* phy_id1 */
    char name[30];
} capi_core_info_t; /**< Core Info type */

/**
 * The structure of firmware lane config
 */
typedef struct capi_fw_core_config_s {
    uint32_t core_config_from_pcs; /**< Core Config from PCS*/
    uint32_t vco_rate; /**< vco rate */
    uint32_t disable_write_pll_iqp; /**< When 1 ucode will not update pll_iqp */
} capi_fw_core_config_t; /**< FW Lane Config type */

typedef enum client_rx_tx_e {
    CLIENT_RX,
    CLIENT_TX,
    CLIENT_MAX
} client_rx_tx_t;

typedef enum bh_rx_tx_e {
    LW_RX,
    LW_TX,
    LW_MAX
} lw_rx_tx_t;

/**
 * The enumeration of operation modes
 */
typedef enum {
    CAPI_R_INCOMPATIBLE=0,
    CAPI_R_IEEE_10G_KR=1,
    CAPI_R_IEEE_40G_KR4=2,
    CAPI_R_IEEE_40G_CR4=3,
    CAPI_R_IEEE_100G_KR4=4,
    CAPI_R_IEEE_100G_CR4=5,
    CAPI_R_IEEE_25G_CRSKRS=6,
    CAPI_R_IEEE_25G_CR1KR1=7,
    CAPI_R_C50G_25G_CR1KR1=8,
    CAPI_R_C50G_50G_CR2KR2=9,
    CAPI_R_IEEE_50GKRCR=10,
    CAPI_R_IEEE_100GKR2CR2=11,
    CAPI_R_IEEE_200GKR4CR4=12,
    CAPI_R_BAM_50G_BRCM_FEC_544_CR2_KR2=13,
    CAPI_R_BAM_200G_BRCM_KR4_CR4=14,
    CAPI_R_BAM_100G_BRCM_KR4_CR4=15,
    CAPI_R_BAM_100G_BRCM_FEC_528_KR2_CR2=16,
    CAPI_R_BAM_100G_BRCM_NO_FEC_KR2_CR2=17,
    CAPI_R_BAM_100G_BRCM_NO_FEC_X4=18,
    CAPI_R_C50G_50G_X8=19
} capi_lw_an_req_t;


/**
 enumeration of media type
 */
typedef enum capi_media_type_e {
    CAPI_MEDIA_TYPE_PCB_TRACE_BACK_PLANE, /**< PCB Trace back plane Media */
    CAPI_MEDIA_TYPE_COPPER_CABLE, /**< Copper Cable Media */
    CAPI_MEDIA_TYPE_OPTICAL /**< Optical Media */
} capi_media_type_t; /**< Media type */

/**
 * The structure of firmware lane config
 */
typedef struct capi_fw_lane_config_s {
    uint32_t Lane_config_from_pcs; /**< LaneConfigFromPCS */
    uint32_t auto_neg_on; /**< Autoneg */
    capi_lw_an_req_t an_req; /**< Auto-negotiation request */
    uint8_t an_fec; /**< Auto-negotiation FEC ability */
    uint32_t dfe_on; /**< Enable DFE */
    uint32_t force_baud_rate_dfe; /**< (i) [0, 1] Force client side Baud rate DFE, non-zero value used only for special case debug. 0: If Cl72 is enabled, CDR is automatically chosen, else OS CDR shall be used; 1: BR CDR should be used. dfe_on must also be = 1  */ 
    uint32_t low_power_dfe_on; /**< Enable low power DFE */
    capi_media_type_t media_type; /**< Media Type */
    uint32_t unreliable_los; /**< For optical use */
    uint32_t scrambling_off; /**< disable scrambling */
    uint32_t cl72_auto_pol_en; /**< Forced CL72 */
    uint32_t cl72_rest_to; /**< Forced CL72 */

    uint32_t bh_db_loss;
    uint32_t lp_has_prec_en;
    uint32_t bh_link_training;
    uint8_t  linktrn_restart_timeout_en; /**< (i) [0, 1] 1:automatically restart LT when LT time-out 0: firmware is kept in LT timeout failing status till manual restart command is accepted */
    uint8_t force_es; /**< Force RX to use ES mode. (longer channels).  This will be in effect even if link training is used. Cannot be set at same time as force_ns. Default: 0 */
    uint8_t force_ns; /**< During Link Training, force RX to use NS mode (short channel). This will be in effect even if link training is used. Cannot be set at same time as force_es. Default: 0 */
    uint8_t autopeaking_en;     /**< (i) [0, 1] 1:enable auto peaking algorithm in copper mode link training; 0: disable auto peaking algorithm in copper mode link training  */ 
    uint8_t opposite_cdr_first; /**< (i) [0, 1] 1:wait for opposite cdr_lock is ready before link training start 0: start link training firstly, then check opposite cdr_lock status */
    uint8_t disable_lt_rxflt_restart_tx;     /**< (i) [0, 1] 1:disable LT RX fault to restart tx in training procedure; 0: LT RX fault to restart tx in training procedure  */ 
    uint8_t disable_lt_rxlos_restart_tx;     /**< (i) [0, 1] 1:disable LT RX los to restart tx in training procedure; 0: LT RX los to restart tx in training procedure  */ 

    uint8_t enable_cl72_cl93_preset_req;     /**< (i) [0, 1] 0:disable LT RX send cl72/cl93 preset request (non-IEEE compatible mode); 1: enable LT RX send cl72/cl93 preset request (IEEE compatible mode, default value)  */ 
    uint8_t enable_802_3cd_preset_req;     /**< (i) [0, 1] 0:disable LT RX send 802.3cd preset1 request (non-IEEE compatible mode); 1: enable LT RX send 802.3cd preset1 request (IEEE compatible mode, default value) */ 

    uint8_t enable_pam_lnktrn_tx_amp_tune; /**< (i) [0, 1] 0:default setting; Copper PAM4 Link training, RX adjust LP's TX TXFIR with fixed 7 steps; 1: Copper PAM4 Link training, RX adjust LP's TX TXFIR dynamically   */ 
    uint8_t enable_pam_lnktrn_slicer_auto_sel; /**< (i) [0, 1] 0:default setting; in PAM4 Copper Link training, use elicer mode; 1: in Copper PAM4 Link training, RX select the slicer type based on peaking filter value   */ 

    uint8_t  tx_prbs_or_squelch; /**<[0, 1]; in fault case, TX squelch or send PRBS31; In default, TX will be squelch */
} capi_fw_lane_config_t; /**< FW Lane Config type */

/**
 * The enumeration of command mod
 */
typedef enum capi_command_type_e {
    COMMAND_TYPE_ADAPTATION_RESUME, /**< Adaptation Resume */
    COMMAND_TYPE_RESET, /**< Reset */
    COMMAND_TYPE_REPEATER_MODE, /**< Repeater Mode */
    COMMAND_TYPE_RETIMER_MODE, /**< Retimer Mode */
    COMMAND_TYPE_LPM_MODE /**< LPM Mode */
} capi_command_t; /**< Command type */

/**
 * The enumeration of user command
 */
typedef enum mode_change_command_e {
    MODE_CHG_CMD_SET_ALL_MODES = 0x0, /**< Set All Modes (Apply globally, Set lane, Blackhawk and line modes together) */
    MODE_CHG_CMD_SET_PER_PLL_MODES = 0x1, /**< Set All Modes (Apply globally, apply on per PLL range, such as: lane0 & lane1; lane2 & lane3*/
    MODE_CHG_CMD_SET_LANE_MODE = 0x2, /**< Set Lane Mode (Apply globally) */
    MODE_CHG_CMD_SET_BLACKHAWK_MODE = 0x3, /**< Set Blackhawk Mode (Apply only to Blackhawk Side) */
    MODE_CHG_CMD_SET_LINE_MODE = 0x4, /**< Set Line Mode (Apply only to Line side) */

    MODE_CHG_CMD_ASSERT_GLOBAL_LANE_RESET = 0x5, /**< Assert Global Lane Reset (Apply globally)  */
    MODE_CHG_CMD_RELEASE_GLOBAL_LANE_RESET = 0x6, /**< Release Global Lane Reset (Apply globally) */
    MODE_CHG_CMD_ASSERT_RESET_BLACKHAWK_LANE = 0x7, /**< Assert Reset Blackhawk Lane (Rx & Tx) */
    MODE_CHG_CMD_RELEASE_RESET_BLACKHAWK_LANE = 0x8, /**< Release Reset Blackhawk Lane (Rx & Tx) */
    MODE_CHG_CMD_ASSERT_RESET_LINE_LANE = 0x9, /**< Assert Reset Line Lane (Rx & Tx) */
    MODE_CHG_CMD_RELEASE_RESET_LINE_LANE = 0xA, /**< Release Reset Line Lane (Rx & Tx) */

    MODE_CHG_CMD_READ_STATUS_BLACKHAWK_LANE = 0xB, /**< Read Status Blackhawk Lane (LOS, CDR Lock, PLL Lock, SW State) */
    MODE_CHG_CMD_READ_STATUS_LINE_LANE = 0xC, /**< Read Status Line Lane (LOS, CDR Lock, PLL Lock, SW State) */

    MODE_CHG_CMD_SUSPEND_LINE_LANE_INGRESS = 0xD,
    MODE_CHG_CMD_RESUME_LINE_LANE_INGRESS = 0xE,
    MODE_CHG_CMD_SUSPEND_LINE_LANE_EGRESS = 0xF,
    MODE_CHG_CMD_RESUME_LINE_LANE_EGRESS = 0x10,
    MODE_CHG_CMD_SUSPEND_DUAL_WRAPPER_INGRESS = 0x11,
    MODE_CHG_CMD_RESUME_DUAL_WRAPPER_INGRESS = 0x12,
    MODE_CHG_CMD_SUSPEND_DUAL_WRAPPER_EGRESS = 0x13,
    MODE_CHG_CMD_RESUME_DUAL_WRAPPER_EGRESS = 0x14,
    MODE_CHG_CMD_SUSPEND_BH_LANE_INGRESS = 0x15,
    MODE_CHG_CMD_RESUME_BH_LANE_INGRESS = 0x16,
    MODE_CHG_CMD_SUSPEND_BH_LANE_EGRESS = 0x17,
    MODE_CHG_CMD_RESUME_BH_LANE_EGRESS = 0x18,
#ifdef OLD_CMD
    MODE_CHG_CMD_FORCE_LW_BH_CDR_LOCKED = 0x19,
    MODE_CHG_CMD_FORCE_LW_CDR_LOCKED = 0x20,
    MODE_CHG_CMD_FORCE_BH_CDR_LOCKED = 0x21,

    MODE_CHG_CMD_UNFORCE_LW_BH_CDR_LOCKED = 0x22,
    MODE_CHG_CMD_UNFORCE_LW_CDR_LOCKED = 0x23,
    MODE_CHG_CMD_UNFORCE_BH_CDR_LOCKED = 0x24,
#else
    MODE_CHG_CMD_ENABLE_LW_BH_IGNORE_FAULT = 0x19,
    MODE_CHG_CMD_ENABLE_BH_IGNORE_FAULT = 0x20,
    MODE_CHG_CMD_ENABLE_LW_IGNORE_FAULT = 0x21,

    MODE_CHG_CMD_DISABLE_LW_BH_IGNORE_FAULT = 0x22,
    MODE_CHG_CMD_DISABLE_BH_IGNORE_FAULT = 0x23,
    MODE_CHG_CMD_DISABLE_LW_IGNORE_FAULT = 0x24,
#endif
    MODE_CHG_CMD_SET_JFEC_INGRESS_MODE = 0x25,
    MODE_CHG_CMD_SET_JFEC_EGRESS_MODE = 0x26,
    MODE_CHG_CMD_READ_JFEC_INGRESS_PRBS = 0x27,
    MODE_CHG_CMD_READ_JFEC_EGRESS_PRBS = 0x28,

    MODE_CHG_CMD_SET_KP4_CONFIG = 0x29,
    MODE_CHG_CMD_SET_JFEC_INGRESS_PRBS_GEN = 0x2A,
    MODE_CHG_CMD_SET_JFEC_EGRESS_PRBS_GEN = 0x2B,
    MODE_CHG_CMD_SET_JFEC_INGRESS_PRBS_MON = 0x2C,
    MODE_CHG_CMD_SET_JFEC_EGRESS_PRBS_MON = 0x2D,

    MODE_CHG_CMD_GET_LW_STICKY_STATUS = 0x2E,

    MODE_CHG_CMD_SUSPEND_FW = 0x2F,
    MODE_CHG_CMD_RESUME_FW = 0x30,

    MODE_CHG_CMD_SET_SFEC_CONFIG = 0x31,
    MODE_CHG_CMD_READ_SFEC_INGRESS_FRAME = 0x32,
    MODE_CHG_CMD_READ_SFEC_INGRESS_UNCORR_FRAME = 0x33,
    MODE_CHG_CMD_READ_SFEC_INGRESS_CORR0S = 0x34,
    MODE_CHG_CMD_READ_SFEC_INGRESS_CORR1S = 0x35,
    
    MODE_CHG_CMD_LAST_CMD
} mode_change_command_t;

typedef union dw_line_st_u {
    uint8_t bytes;
    struct {

        uint8_t pgen_enabled : 1;
        uint8_t rev1 : 1;
        uint8_t rev2 : 1;
        uint8_t rev3 : 1;
        uint8_t rev4 : 1;
        uint8_t rev5 : 1;
        uint8_t rev6 : 2;
    } fields;
} dw_line_st_t;
/**
 * The structure of command info
 */
typedef struct capi_command_info_s {
    capi_command_t command; /**< Command type */

    union {
        struct {
            capi_direction_t direction; /**< Tranceiver mode (Duplex, RX, TX) */
        } adapt_resume;

        struct {
            capi_direction_t direction; /**< Tranceiver mode (Duplex, RX, TX) */
            capi_switch_t off_on; /**< Switch On/Off/Toggle */
        } reset;

        struct {
            capi_switch_t off_on; /**< Switch On/Off */
        } repeater; /**< Repeater mode info*/

        struct {
            capi_switch_t off_on; /**< Switch On/Off */
        } retimer; /**< Repeater mode info*/
        
        struct {
            capi_switch_t off_on; /**< Switch On/Off */
        } lpm; /**< Repeater mode info*/

    } type;

} capi_command_info_t; /**< Command Info type */

/**
 * The enumeration of AVS Control
 */
typedef enum capi_avs_ctrl_e {
    CAPI_INTERNAL_AVS_CONTROL, /**< Internal AVS Control */
    CAPI_EXTERNAL_AVS_CONTROL /**< External Chip controlls the AVS */
} capi_avs_ctrl_t; /**< AVS Control Type */

/**
 * The enumeration of status
 */
typedef enum avs_result_e {
    CAPI_INIT_NOT_STARTED = 0,
    CAPI_INIT_DONE_SUCCESS = 1, /**< 1 : init success */
    CAPI_INIT_ERROR = 2, /**< 2 : int fail  */    
    CAPI_ALIVE_DONE = 3, /**< 3 : ALIVE done  */  
} avs_result_t; /**<  avs status */


/**
 * The enumeration of status
 */
typedef struct capi_avs_status_e {
    avs_result_t avs_result;
    uint8_t avs_enable;    
} capi_avs_status_t; /**<  periodical success faile */

/**
 * The structure of AVS Voltage information
 */
typedef struct capi_avs_voltage_info_s {
    uint32_t voltage; /**< AVS voltage controller    */
} capi_avs_voltage_info_t; /**< AVS mode config info type */

/**< AVS mode config info type */
/**
 * The enumeration of AVS number of packages share AVS
 */
typedef enum capi_avs_pack_share_e {
    CAPI_1_PACKAGE_SHARE_AVS, /**< 1 : Package share AVS */
    CAPI_2_PACKAGE_SHARE_AVS, /**< 2 : Packages share AVS */
    CAPI_3_PACKAGE_SHARE_AVS, /**< 3 : Packages share AVS */
    CAPI_4_PACKAGE_SHARE_AVS, /**< 4 : Packages share AVS */
    CAPI_5_PACKAGE_SHARE_AVS, /**< 5 : Packages share AVS */
    CAPI_6_PACKAGE_SHARE_AVS, /**< 6 : Packages share AVS */
    CAPI_7_PACKAGE_SHARE_AVS, /**< 7 : Packages share AVS */
    CAPI_8_PACKAGE_SHARE_AVS /**< 8 : Packages share AVS */
} capi_avs_pack_share_t; /**< AVS Control Type */

/**
 * The enumeration of AVS board DC margin
 */
typedef enum capi_board_dc_margin_e {
    CAPI_0_MV_MARGIN_ADDED_ON_TOP, /**<  0 :  0 mV margin added on top for board IR drop */
    CAPI_1_MV_MARGIN_ADDED_ON_TOP, /**<  1 :  5 mV margin added on top for board IR drop */
    CAPI_2_MV_MARGIN_ADDED_ON_TOP, /**<  2 : 10 mV margin added on top for board IR drop */
    CAPI_3_MV_MARGIN_ADDED_ON_TOP, /**<  3 : 15 mV margin added on top for board IR drop */
    CAPI_4_MV_MARGIN_ADDED_ON_TOP, /**<  4 : 20 mV margin added on top for board IR drop */
    CAPI_5_MV_MARGIN_ADDED_ON_TOP, /**<  5 : 25 mV margin added on top for board IR drop */
    CAPI_6_MV_MARGIN_ADDED_ON_TOP, /**<  6 : 30 mV margin added on top for board IR drop */
    CAPI_7_MV_MARGIN_ADDED_ON_TOP, /**<  7 : 35 mV margin added on top for board IR drop */
    CAPI_8_MV_MARGIN_ADDED_ON_TOP, /**<  8 : 40 mV margin added on top for board IR drop */
    CAPI_9_MV_MARGIN_ADDED_ON_TOP, /**<  9 : 45 mV margin added on top for board IR drop */
    CAPI_10_MV_MARGIN_ADDED_ON_TOP, /**< 10 : 50 mV margin added on top for board IR drop */
    CAPI_11_MV_MARGIN_ADDED_ON_TOP, /**< 11 : 55 mV margin added on top for board IR drop */
    CAPI_12_MV_MARGIN_ADDED_ON_TOP, /**< 12 : 60 mV margin added on top for board IR drop */
    CAPI_13_MV_MARGIN_ADDED_ON_TOP, /**< 13 : 65 mV margin added on top for board IR drop */
    CAPI_14_MV_MARGIN_ADDED_ON_TOP, /**< 14 : 70 mV margin added on top for board IR drop */
    CAPI_15_MV_MARGIN_ADDED_ON_TOP, /**< 15 : 75 mV margin added on top for board IR drop */
    CAPI_16_MV_MARGIN_ADDED_ON_TOP, /**< 16 : 80 mV margin added on top for board IR drop */
    CAPI_17_MV_MARGIN_ADDED_ON_TOP, /**< 17 : 85 mV margin added on top for board IR drop */
    CAPI_18_MV_MARGIN_ADDED_ON_TOP, /**< 18 : 90 mV margin added on top for board IR drop */
    CAPI_19_MV_MARGIN_ADDED_ON_TOP, /**< 19 : 95 mV margin added on top for board IR drop */
    CAPI_20_MV_MARGIN_ADDED_ON_TOP, /**< 20 : 100 mV margin added on top for board IR drop */
    CAPI_21_MV_MARGIN_ADDED_ON_TOP, /**< 21 : 105 mV margin added on top for board IR drop */
    CAPI_22_MV_MARGIN_ADDED_ON_TOP, /**< 22 : 110 mV margin added on top for board IR drop */
    CAPI_23_MV_MARGIN_ADDED_ON_TOP, /**< 23 : 115 mV margin added on top for board IR drop */
    CAPI_24_MV_MARGIN_ADDED_ON_TOP, /**< 24 : 120 mV margin added on top for board IR drop */
    CAPI_25_MV_MARGIN_ADDED_ON_TOP, /**< 25 : 125 mV margin added on top for board IR drop */
    CAPI_26_MV_MARGIN_ADDED_ON_TOP, /**< 26 : 130 mV margin added on top for board IR drop */
    CAPI_27_MV_MARGIN_ADDED_ON_TOP, /**< 27 : 135 mV margin added on top for board IR drop */
    CAPI_28_MV_MARGIN_ADDED_ON_TOP, /**< 28 : 140 mV margin added on top for board IR drop */
    CAPI_29_MV_MARGIN_ADDED_ON_TOP, /**< 29 : 145 mV margin added on top for board IR drop */
    CAPI_30_MV_MARGIN_ADDED_ON_TOP, /**< 30 : 150 mV margin added on top for board IR drop */
    CAPI_31_MV_MARGIN_ADDED_ON_TOP /**< 31 : 155 mV margin added on top for board IR drop */
} capi_board_dc_margin_t; /**< AVS Board DC Margin type */

/**
 * The enumeration of AVS number of packages share AVS
 */
typedef enum capi_voltage_ctrl_e {
    CAPI_VOLTAGE_INCREASE = -1, /**< 1 : Increase voltage */
    CAPI_VOLTAGE_NO_CHANGE = 0, /**< 2 : No change */
    CAPI_VOLTAGE_DECREASE = 1 /**< 3 : Decrease voltage */
} capi_voltage_ctrl_t; /**< Voltage Controller type */

/**< AVS regulator type */
/**
 * The enumeration of AVS regulator type
 */
typedef enum capi_type_of_regulator_e {  
    CAPI_REGULATOR_4677,  /**< 0 : 4677 regulator */
    CAPI_REGULATOR_7219, /**< 1 : 7219 regulator */
    CAPI_REGULATOR_7180, /**< 2 : 7180 regulator */
    CAPI_REGULATOR_TPS544,   /**< 3 : TPS544 regulator */
    CAPI_REGULATOR_MAX77812,   /**< 4 : MAX77812 regulator */
    CAPI_REGULATOR_20730,   /**< 5 : 20730 regulator */
    CAPI_REGULATOR_4678,  /**<  6 : 4678 regulato */
    CAPI_REGULATOR_TPS846, /**<TI TPSM846 */
} capi_type_of_regulator_t; /**< AVS Control Type */



/**
 * The enumeration of avs disable
 */
typedef enum capi_avs_disable_type_e {
    CAPI_AVS_DISABLE_NO_FIRMWARE_CONTROL = 0, /*!< no firmware control */
    CAPI_AVS_DISABLE_FIRMWARE_CONTROL = 1 /*!<firmware set back volatge */
} capi_avs_disable_type_t; /*!< Enable/Disable type */


/**
 * The enumeration of external control step
 */
typedef enum capi_avs_external_ctrl_step_e {
    CAPI_AVS_EXTERNAL_CONTROL_STEP_1 = 0, /*!< step 1*/
    CAPI_AVS_EXTERNAL_CONTROL_STEP_N = 1 /*!<step N */
} capi_avs_external_ctrl_step_t; /*!< external control step */

/**
 * The structure of AVS mode configuration information
 */
typedef struct capi_avs_mode_config_info_s {
    capi_enable_t avs; /**< AVS enable/disable */
    capi_avs_disable_type_t disable_type; /**< AVS disable either no firmware control or firmware control*/
    capi_avs_ctrl_t avs_ctrl; /**< AVS control */
    capi_avs_pack_share_t package_share; /**< AVS number of package share AVS */
    capi_board_dc_margin_t board_dc_margin; /**< Board DC Margin */
    capi_type_of_regulator_t type_of_regulator; /**< different type of regulator */
    uint8_t   i2c_slave_address[3];
    capi_avs_external_ctrl_step_t external_ctrl_step;
    uint8_t   regulator_i2c_address;
    uint8_t  regulator_legs;
    uint8_t no_wait_for_avs_init_voltage;/**<no_wait_for_avs_init_voltage wait:0: no_wait:1*/
} capi_avs_mode_config_info_t; /**< AVS mode config info type */


/**
 * The structure of fixed mode configuration information
 */
typedef struct capi_fixed_voltage_config_info_s {
    capi_enable_t fixed_voltage_enable; /**< enable/disable */    
    capi_type_of_regulator_t type_of_regulator; /**< different type of regulator */
    uint16_t fixed_voltage;   
    avs_result_t set_status;
    
} capi_fixed_voltage_config_info_t; /**< fixed_voltage config info type */
/**
 * The enum definition of line side link training type
 */
typedef enum {

    LNKTRN_CL72, /*!< 0 - CL72                    */
    LNKTRN_CL93, /*!<1 CL93             */
    LNKTRN_802_3CD, /*!< 2 - 802.3CD            */
    LNKTRN_TYPE_MAX
} capi_lnktrn_type_t;

/**
 * The enum definition of line side link training frame size
 */
typedef enum {

    LNKTRN_FRM_SIZE_4K, /*!< 0 frame size 4K                    */
    LNKTRN_FRM_SIZE_16K, /*!<1 frame size 16K */
    LNKTRN_FRM_SIZE_MAX
} capi_lnktrn_frm_size_t;

/**
 * The enum definition of line side link training initial condition for 802.3cd
 */
typedef enum {

    LNKTRN_INIT_COND_NO, /*!<0 No link training init condition   */
    LNKTRN_INIT_COND_NO_EQ, /*!<1 Link training init condition Preset1 :no EQ    */
    LNKTRN_INIT_COND_MAX
} capi_lnktrn_init_cond_t;

/**
 * The enum definition of line side link training initial condition for CL72/CL93 NRZ mode
 */
typedef enum {

    LNKTRN_CL_INIT_NORMAL, /*!<0 No link training init condition   */
    LNKTRN_CL_INIT_EN, /*!<1 Link training init condition enable  */
    LNKTRN_CL_INIT_MAX
} capi_lnktrn_cl72_cl93_init_t;

/**
 * The enum definition of line side link training preset for CL72/CL93 NRZ mode
 */
typedef enum {

    LNKTRN_CL_PRESET_NORMAL, /*!<0 No link training PRESET, normal operation  */
    LNKTRN_CL_PRESET_EN, /*!<1 Link training PRESET enable: Preset coeffiecients    */
    LNKTRN_CL_PRESET_MAX
} capi_lnktrn_cl72_cl93_preset_t;

/**
 * The structure of line side link training cfg for 802.3cd
 */
typedef struct capi_lnktrn_802_3cd_cfg_s {

    capi_lnktrn_frm_size_t lnktrn_frm_size; /**< Line side link training frame size, this is only valid for 802.3cd rather than CL72 & CL93 */
    capi_lnktrn_init_cond_t lnktrn_init_cond; /**< Line side link training init condition type for 802.3cd */
} capi_lnktrn_802_3cd_cfg_t; /**< Line Side Link Training Config information for 802.3cd type */

/**
 * The structure of line side link training cfg for CL72 and CL93
 */
typedef struct capi_lnktrn_cl72_cl93_cfg_t {

    capi_lnktrn_cl72_cl93_init_t lnktrn_cl_init; /**< Line side link training init condition type for CL72 & CL93 */
    capi_lnktrn_cl72_cl93_preset_t lnktrn_cl_preset; /**< Line side link training preset type for CL72 & CL93 */
} capi_lnktrn_cl72_cl93_cfg_t;

typedef enum {

    CAPI_LT_TIMER_DEFAULT = 0,   /**< Link Training Timer default value: firmware default*/
    CAPI_LT_TIMER_500MS = 1,     /**< Link Training Timer value: 500ms*/
    CAPI_LT_TIMER_1S = 2,        /**< Link Training Timer value: 1s*/
    CAPI_LT_TIMER_1S_500MS = 3,  /**< Link Training Timer value: 1.5s*/
    CAPI_LT_TIMER_2S = 4,        /**< Link Training Timer value: 2s*/
    CAPI_LT_TIMER_2S_500MS = 5,  /**< Link Training Timer value: 2.5s*/
    CAPI_LT_TIMER_3S = 6,        /**< Link Training Timer value: 3s*/
    CAPI_LT_TIMER_3S_500MS = 7,  /**< Link Training Timer value: 3.5s*/
    CAPI_LT_TIMER_4S = 8,        /**< Link Training Timer value: 4s*/
    CAPI_LT_TIMER_4S_500MS = 9,  /**< Link Training Timer value: 4.5s*/
    CAPI_LT_TIMER_5S = 10,       /**< Link Training Timer value: 5s*/
    CAPI_LT_TIMER_5S_500MS = 11, /**< Link Training Timer value: 5.5s*/
    CAPI_LT_TIMER_6S = 12,       /**< Link Training Timer value: 6s*/
    CAPI_LT_TIMER_6S_500MS = 13, /**< Link Training Timer value: 6.5s*/
    CAPI_LT_TIMER_7S = 14,       /**< Link Training Timer value: 7s*/ 
    CAPI_LT_TIMER_7S_500MS = 15, /**< Link Training Timer value: 7.5s*/
 } capi_lt_timer_e;


/**
 * A structure to represent the link training timer
 */
typedef struct capi_link_training_timer_s {
    capi_enable_t disable_lt_timeout;                  /**< CAPI_ENABLE: disable LT timer; CAPI_DISABLE: enable LT timer (in default) */ 
    capi_lt_timer_e   lt_timer_duration;               /**< LT Timer Duration which only is valid when  disable_lt_timeout=CAPI_DISABLE */
} capi_link_training_timer_t;                          /**< Link Training Timer type */

/**
 * The structure of line side link training info
 */
typedef struct capi_lnktrn_info_s {
    capi_enable_t lnktrn_en; /**< Line side link training enable/disable */
    capi_lnktrn_type_t lnktrn_type; /**< Line side link training type */
    uint8_t restart; /**< Line side link restart */
    union {
        capi_lnktrn_802_3cd_cfg_t pam_802_3; /**< Line side link training cfg for 802.3cd */
        capi_lnktrn_cl72_cl93_cfg_t nrz_cl; /**< Line side link training cfg for CL72 & CL93 */
    } cfg;
   capi_link_training_timer_t linktrn_timer;
} capi_lnktrn_info_t; /**< Line Side Link Training Information type */

/**
 * The structure of line side link training status
 */
typedef struct capi_lnktrn_status_s {
    capi_enable_t lnktrn_en; /**< Line side link training enable/disable*/
    uint8_t lnktrn_frm_lck; /**< Line side link training frame lock */
    uint8_t lnktrn_recv_rdy; /**< Line side link training receive ready */
    uint8_t lnktrn_done; /**< Line side link training link training done */
    capi_lnktrn_err_t lnktrn_err; /**< Line side link training link training error code */
} capi_lnktrn_status_t; /**< Line Side Link Training Status type */


typedef enum {
    CAPI_CL73_AN_ENABLE = 1<<0,
    CAPI_CL73_TRANSMIT_DISABLE = 1<<1,
    CAPI_CL73_ABILITY_DETECT = 1<<2,
    CAPI_CL73_ACKNOWLEDGE_DETECT = 1<<3,
    CAPI_CL73_COMPLETE_ACKNOWLEDGE = 1<<4,
    CAPI_CL73_NEXT_PAGE_WAIT = 1<<5,
    CAPI_CL73_AN_GOOD_CHECK = 1<<6,
    CAPI_CL73_AN_GOOD = 1<<7,
} capi_an_state_t;

typedef enum {
    CAPI_TWENTYFIVEGBASE_KRCR = 1<<13,
    CAPI_TWENTYFIVEGBASE_KRSCRS = 1<<12,
    CAPI_ONEHUNDREDGBASE_CR4 = 1<<11,
    CAPI_ONEHUNDREDGBASE_KR4 = 1<<10,
    CAPI_ONEHUNDREDGBASE_KP4 = 1<<9,
    CAPI_ONEHUNDREDGBASE_CR10 = 1<<8,
    CAPI_RSFEC_NEGOTIATED = 1<<7,
    CAPI_FORTYGBASE_CR4 = 1<<6,
    CAPI_FORTYGBASE_KR4 = 1<<5,
    CAPI_KRFEC_NEGOTIATED = 1<<4,
    CAPI_TENGBASE_KR = 1<<3,
    CAPI_TENGBASE_KX4 = 1<<2,
    CAPI_GIGBASE_KX = 1<<1,
    CAPI_BP_AN_ABILITY = 1<<0
} capi_an_ieee_mode_t;

typedef enum {
    CAPI_C50G_25G_CR1KR1 = 1 << 0,
    CAPI_C50G_50G_CR2KR2 = 1 << 1,
    CAPI_BAM_50G_BRCM_FEC_544_CR2_KR2 = 1 << 2,
    CAPI_BAM_200G_BRCM_KR4_CR4 = 1 << 3,
    CAPI_BAM_100G_BRCM_KR4_CR4 = 1 << 4,
    CAPI_BAM_100G_BRCM_FEC_528_KR2_CR2 = 1 << 5,
    CAPI_IEEE_200GKR4CR4 = 1 << 6,
    CAPI_IEEE_100GKR2CR2 = 1 << 7,
    CAPI_IEEE_50GKRCR = 1 << 8,
    CAPI_BAM_100G_BRCM_NO_FEC_KR2_CR2 = 1 << 9,
    CAPI_BAM_100G_BRCM_NO_FEC_X4 = 1 << 10,
    CAPI_C50G_50G_X8 = 1 << 11
} capi_an_c50G_brcm_mode;

typedef enum {
    CAPI_AN_FEC_NO_FEC = 0,
    CAPI_AN_FEC_IEEE10G40G_CAPABLE = 1<<2,
    CAPI_AN_FEC_IEEE10G40G_REQUESTED = 1<<3,
    CAPI_AN_FEC_IEEE25G_RSFEC_REQUESTED = 1<<0,
    CAPI_AN_FEC_IEEE25G_BASERFEC_REQUESTED = 1<<1,
    CAPI_AN_FEC_CG50_RSFEC_CAPABLE = 1<<0,
    CAPI_AN_FEC_CG50_FIRECODEFEC_CAPABLE = 1<<1,
    CAPI_AN_FEC_CG50_RSFEC_REQUESTED = 1<<2,
    CAPI_AN_FEC_CG50_FIRECODEFEC_REQUESED = 1<<3,
    CAPI_AN_FEC_BRCM_RS_544_512_REQUESTED = 1<<2,
    CAPI_AN_FEC_BRCM_RS_544_512_CAPABLE = 1<<3,
} capi_an_fec_t;

typedef enum {
    CAPI_ANNEG_NO_FEC,
    CAPI_ANNEG_BASER_FEC,
    CAPI_ANNEG_RS_FEC
} capi_an_neg_fec_t;

typedef enum capi_an73_ability1_e {
   CAPI_AN73_NO_ABILITY1 = 0,
   CAPI_AN73_IEEE_NONE = 1 << 0,
   CAPI_AN73_IEEE_10G_KR = 1 << 1,
   CAPI_AN73_IEEE_40G_KR4 = 1 << 2,
   CAPI_AN73_IEEE_40G_CR4 = 1 << 3,
   CAPI_AN73_IEEE_100G_KR4 = 1 << 4,
   CAPI_AN73_IEEE_100G_CR4 = 1 << 5,
   CAPI_AN73_IEEE_25G_CRSKRS = 1 << 6,
   CAPI_AN73_IEEE_25G_CR1KR1 = 1 << 7,
   CAPI_AN73_IEEE_50GKRCR = 1 << 8,
   CAPI_AN73_IEEE_100GKR2CR2 = 1 << 9,
   CAPI_AN73_IEEE_200GKR4CR4 = 1 << 10,
   CAPI_AN73_C50G_NONE = 1 << 11,
   CAPI_AN73_C50G_25G_KR1 = 1 << 12,
   CAPI_AN73_C50G_25G_CR1 = 1 << 13,
   CAPI_AN73_C50G_50G_KR2 = 1 << 14,
} capi_an73_ability1_t;

typedef enum capi_an73_ability2_e {
    CAPI_AN73_NO_ABILITY2 = 0,
   CAPI_AN73_C50G_50G_CR2 = 1 << 0,
   CAPI_AN73_C50G_50G_X8  = 1 << 1,
   CAPI_AN73_BRCM_NONE = 1 << 2,
   CAPI_AN73_BAM_50G_BRCM_FEC_544_CR2_KR2 = 1 << 3,
   CAPI_AN73_BAM_200G_BRCM_KR4_CR4 = 1 << 4,
   CAPI_AN73_BAM_100G_BRCM_KR4_CR4 = 1 << 5,
   CAPI_AN73_BAM_100G_BRCM_FEC_528_KR2_CR2 = 1 << 6,
   CAPI_AN73_BAM_100G_BRCM_NO_FEC_KR2_CR2 = 1 << 7,
   CAPI_AN73_BAM_100G_BRCM_NO_FEC_X4 = 1 << 8,
   CAPI_AN73_BAM_50G_BRCM_FEC_544_CR1_KR1 = 1 <<9,
   CAPI_AN73_BAM_50G_BRCM_NO_FEC_CR1_KR1 = 1 <<10,
   CAPI_AN73_BAM_50G_BRCM_FEC_528_CR1_KR1 = 1 <<11,
   CAPI_AN73_BAM_50G_CR4 = 1 <<12,
   CAPI_AN73_BAM_50G_KR4 = 1 <<13,
   CAPI_AN73_BAM_50G_CR2 = 1 <<14
} capi_an73_ability2_t;

typedef enum capi_an73_ability3_e {
  CAPI_AN73_NO_ABILITY3 = 0,
  CAPI_AN73_BAM_400G_BRCM_NO_FEC_KR8_CR8 = 1<< 1,
  CAPI_AN73_BAM_400G_BRCM_FEC_KR8_CR8 = 1<< 2,
  CAPI_AN73_BAM_40G_CR2 = 1<< 3,
  CAPI_AN73_BAM_40G_KR2 = 1<< 4,
  CAPI_AN73_BAM_20G_CR2 = 1<< 5,
  CAPI_AN73_BAM_20G_KR2 = 1<< 6,
  CAPI_AN73_BAM_200G_BRCM_NO_FEC_KR4_CR4 = 1<< 7,
  CAPI_AN73_BAM_25G_CR1 = 1<< 8,
  CAPI_AN73_BAM_25G_KR1 = 1<< 9,
  CAPI_AN73_BAM_20G_CR1 = 1<< 10,
  CAPI_AN73_BAM_20G_KR1 = 1<< 11
}capi_an73_ability3_t;

typedef enum capi_an73_pause_e {
    CAPI_AN73_PAUSE_0,
    CAPI_AN73_PAUSE_1,
    CAPI_AN73_PAUSE_2,
    CAPI_AN73_PAUSE_3,
    CAPI_AN73_PAUSE_4,
    CAPI_AN73_PAUSE_5,
    CAPI_AN73_PAUSE_6,
    CAPI_AN73_PAUSE_7,
}capi_an73_pause_t;

typedef struct capi_an_status_info_s {
    uint32_t auto_neg_en; /**< =1 Enable AutoNeg, =0 Disable AutoNeg */
    capi_lw_an_req_t neg_hcd_mode; /**< Negotiated AN mode ability */
    capi_an_neg_fec_t neg_fec; /**< Negotiated Auto-negotiation FEC ability */
    capi_an_state_t an_state; /**< Current CL73 AN SM states */
    uint16_t lp_ability1; /**< one or more capi_an73_ability1_t LP abilities */
    uint16_t lp_ability2; /**< one or more capi_an73_ability2_t LP abilities */
    uint16_t lp_ability3; /**< one or more capi_an73_ability3_t LP abilities */
    uint16_t lp_fec_ability; /**< FEC LP ability */
    capi_an73_pause_t lp_pause_ability;
} capi_an_status_info_t;


typedef struct capi_an_config_s {
    uint32_t auto_neg_on; /**< Autoneg */
    capi_lw_an_req_t an_req; /**< Auto-negotiation request */
    uint8_t an_fec; /**< Auto-negotiation FEC ability */
    uint8_t an_opposite_side_cdrlock; /**<1=cdr_lock, 0=cdr not locked */
    uint8_t an_master_lane; /**<Line id for the master lane */
    uint8_t an_only_endis; /**< 1- will not write the ability, enable/disable an based on auto_neg_on field */
    uint8_t linkt_training_dis; /**< 0- AN+LT, 1-AN only */
    capi_an73_pause_t pause; /**< pause */
} capi_an_config_t;



typedef enum capi_phy_interface_e {
    CAPI_INTERFACE_Bypass = 0,
    CAPI_INTERFACE_SR,
    CAPI_INTERFACE_SR4,
    CAPI_INTERFACE_KX,
    CAPI_INTERFACE_KX4,
    CAPI_INTERFACE_KR,
    CAPI_INTERFACE_KR2,
    CAPI_INTERFACE_KR4,
    CAPI_INTERFACE_CX,
    CAPI_INTERFACE_CX2,
    CAPI_INTERFACE_CX4,
    CAPI_INTERFACE_CR,
    CAPI_INTERFACE_CR2,
    CAPI_INTERFACE_CR4,
    CAPI_INTERFACE_CR10,
    CAPI_INTERFACE_XFI,
    CAPI_INTERFACE_SFI,
    CAPI_INTERFACE_SFPDAC,
    CAPI_INTERFACE_XGMII,
    CAPI_INTERFACE_1000X,
    CAPI_INTERFACE_SGMII,
    CAPI_INTERFACE_XAUI,
    CAPI_INTERFACE_RXAUI,
    CAPI_INTERFACE_X2,
    CAPI_INTERFACE_XLAUI,
    CAPI_INTERFACE_XLAUI2,
    CAPI_INTERFACE_CAUI,
    CAPI_INTERFACE_QSGMII,
    CAPI_INTERFACE_LR4,
    CAPI_INTERFACE_LR,
    CAPI_INTERFACE_LR2,
    CAPI_INTERFACE_ER,
    CAPI_INTERFACE_ER2,
    CAPI_INTERFACE_ER4,
    CAPI_INTERFACE_SR2,
    CAPI_INTERFACE_SR10,
    CAPI_INTERFACE_CAUI4,
    CAPI_INTERFACE_VSR,
    CAPI_INTERFACE_LR10,
    CAPI_INTERFACE_KR10,
    CAPI_INTERFACE_CAUI4_C2C,
    CAPI_INTERFACE_CAUI4_C2M,
    CAPI_INTERFACE_ZR,
    CAPI_INTERFACE_LRM,
    CAPI_INTERFACE_XLPPI,
    CAPI_INTERFACE_OTN,
    CAPI_INTERFACE_Count
} capi_phy_interface_t;

/*********************************fec set/config  ***********************************/
typedef enum capi_fec_mode_e {
    CAPI_FEC_INGRESS,
    CAPI_FEC_EGRESS,
    CAPI_FEC_LINE,
    CAPI_FEC_CLIENT,
    CAPI_FEC_MODE_MAX
} capi_fec_mode_t;

/**
 * ENUM of jfec_bit_flip_ena
 */
typedef enum jfec_bit_flip_ena_e {
    BIT_FLIP_DISABLE = 0,
    BIT_FLIP_ENABLE
} jfec_bit_flip_ena_t;

/**
 * ENUM of jfec_bit2_swap_ena
 */
typedef enum jfec_bit2_swap_ena_e {
    BIT2_SWAP_DISABLE = 0,
    BIT2_SWAP_ENABLE
} jfec_bit2_swap_ena_t;

/**
 * ENUM of jfec_word_swap_dis
 */
typedef enum jfec_word_swap_dis_e {

    WORD_SWAP_ENABLE = 0,
    WORD_SWAP_DISABLE = 1,
} jfec_word_swap_dis_t;

/**
 * ENUM of jfec_data_swap_ena_t
 */
typedef enum jfec_data_swap_ena_e {
    DATA_SWAP_DISABLE = 0,
    DATA_SWAP_ENABLE
} jfec_data_swap_ena_t;


/**
 * ENUM of dp_mode_sel
 */
typedef enum jfec_dp_mode_sel_e {
    DP_TRAFFIC=0,
    DP_PRBS =2,
    DP_PRBS_GEN =3,
    DP_PRBS_MON =4,
    DP_MAX_COUNT
} jfec_dp_mode_sel_t;


/**
 * ENUM of jfec_dec_bypass_ena
 */
typedef enum jfec_dec_bypass_ena_e {
    FEC_DEC_BYPASS_DISABLE = 0,
    FEC_DEC_BYPASS_ENABLE
} jfec_dec_bypass_ena_t;

/**
 * ENUM of jfec_dec_bypass_ena
 */
typedef enum jfec_enc_bypass_ena_e {
    FEC_ENC_BYPASS_DISABLE = 0,
    FEC_ENC_BYPASS_ENABLE
} jfec_enc_bypass_ena_t;

/**
 * ENUM of jfec_mode_sel
 */
typedef enum jfec_mode_sel_e {
    FEC_MODE_T12 = 0,
    FEC_MODE_T8
} jfec_mode_sel_t;

/**
 * ENUM of fec_uerr_ena
 */
typedef enum jfec_uncorr_err_ena_e {
    UNCORR_ERROR_CREATE_DISABLE = 0,
    UNCORR_ERROR_CREATE_ENABLE,
} jfec_uncorr_err_ena_t;

/**
 * The struct of jfec control
 */

typedef struct common_jfec_lane_config_u {

    jfec_bit_flip_ena_t bit_flip_ena; /*!<jfec_bit_flip_ena_t */
    jfec_bit2_swap_ena_t bit2_swap_ena; /*!<jfec_bit2_swap_ena_t  */
    jfec_word_swap_dis_t word_swap_dis; /*!<jfec_word_swap_dis */
    jfec_data_swap_ena_t data_swap_ena; /*!<jfec_data_swap_ena_t */
    jfec_dp_mode_sel_t dp_mode_sel                            ; /*!<jfec_dp_mode_sel_t*/ 
    jfec_dec_bypass_ena_t fec_dec_bypass_ena; /*!<jfec_dec_bypass_ena */
    jfec_enc_bypass_ena_t fec_enc_bypass_ena; /*!<jfec_enc_bypass_ena_t */
    jfec_mode_sel_t fec_mode_sel; /*!<fec_mode_sel */
    uint16_t align_lock_chk_wdw; /*!<align_lock_chk_wdw */
    uint16_t align_lock_chk_thr; /*!<align_lock_chk_thr  */
    uint16_t align_unlock_thr; /*!align_unlock_thr */
    uint16_t fec_cerr_sel; /*!<fec_cerr_sel */
    jfec_uncorr_err_ena_t fec_uerr_ena; /*!jfec_uncorr_err_ena_t */

} capi_jfec_lane_config_t;

/**
 * ENUM of KP4 mode
 */
typedef enum kp4_50g_mode_e {
    IEEE_802_3CD_50G_MODE = 0,
    CONSORTIUM_RS544_50G_MODE
} kp4_50g_mode_t;

/**
 * ENUM of KP4 FEC format (!bitmx_en)
 */
typedef enum kp4_fec_format_e {
    IEEE_802_3CD = 0,
    NICHOLS_PROPOSAL
} kp4_fec_format_t;

/**
 * ENUM of Message Mode
 */
typedef enum kp4_message_mode_e {
    NO_LEGACY_MESSAGE_MODE = 0,
    LEGACY_MESSAGE_MODE
} kp4_message_mode_t;

/**
 * KP4 Term Encoder bypass 
 */
typedef enum kp4_term_encoder_bypass_e {
    KP4_ENCODER_NO_BYPASS = 0,
    KP4_ENCODER_BYPASS
} kp4_term_encoder_bypass_t;

/**
 * KP4 PRBS Generator and Checker 
 */
typedef enum kp4_prbs_e {
    PRBS_GEN_PMON_DISABLE = 0,
    PRBS_GEN_PMON_ENABLE
} kp4_prbs_t;

/**
 * ENUM of FEC lane converter Enable
 */
typedef enum kp4_fec_lane_converter_enable_e {
    FEC_LANE_CONVERTER_DISABLE = 0,
    FEC_LANE_CONVERTER_ENABLE
} kp4_fec_lane_converter_enable_t;

/**
 * KP4 FEC lane convert format
 */
typedef enum kp4_fec_convert_format_e {
    IEEE_CONVERT_FORMAT = 0,
    LEGACY_CONVERT_FORMAT
} kp4_fec_convert_format_t;

/**
 * The struct of kp4 configuration
 */

typedef struct capi_kp4_lane_config_u {

    kp4_50g_mode_t kp4_50g_comp_mode; /*!<kp4_50g_comp_mode  */
    kp4_fec_format_t kp4_fec_format; /*!<kp4_fec_format  */
    kp4_message_mode_t kp4_message_mode; /*!<kp4_message_mode,   */
    kp4_term_encoder_bypass_t kp4_term_encoder_bypass; /*!<kp4_term_encoder_bypass */
    kp4_prbs_t kp4_prbs; /*!<kp4_prbs_t */
    kp4_fec_lane_converter_enable_t kp4_fec_lane_converter_enable; /*!<fec_lane_converter_enable*/
    kp4_fec_convert_format_t kp4_fec_lane_convert_format; /*!kp4_fec_lane_convert_format */

} capi_kp4_lane_config_t;

/**
* The struct of sfec configuration
*/
typedef struct capi_sfec_lane_config_u {
    uint8_t clnt_bndl;
    uint8_t frm_opt;
    uint8_t txcc_mode;
    uint8_t au_mon;
    uint8_t au_mon_time_thres;
} capi_sfec_lane_config_t;

typedef struct capi_fec_lane_config_u {
    capi_kp4_lane_config_t capi_kp4_lane_config; /*!<capi_kp4_lane_config_*/
    capi_jfec_lane_config_t capi_jfec_lane_config; /*!<capi_jfec_lane_config*/
    capi_sfec_lane_config_t capi_sfec_lane_config; /*!<capi_sfec_lane_config*/
    capi_fec_type_t fec_type;
    capi_fec_mode_t fec_mode; /*!<jfec or k4*/
} capi_fec_lane_config_t;

/* JFEC , each lane and each direction has fec_err_cnt_s instance */
/* 50 G KP4 FEC , 2 lanes (direction */
/* 100G kp4 fec, only 1 lane and each direction */

/*********************************fec get info ***********************************/

#define FEC_FLN_NUM    8
#define FEC_TOT_BITS_CORR_NUM 2
#define FEC_TOT_FRAMES_ERR_NUM 16 /*!<JFEC is 13, KP4 is 16 */

/**
 * The struct of fec status to support both Kp4 and jfec
 */

typedef struct fec_rx_err_cnt_s {    
    uint64_t tot_frame_rev_cnt;
    uint64_t tot_frame_corr_cnt;
    uint64_t tot_frame_uncorr_cnt;
    uint64_t tot_symbols_corr_cnt;                          /*!< based on tot_frames_err_cnt[0..15] */
    uint64_t tot_bits_corr_cnt[FEC_TOT_BITS_CORR_NUM];      /*!< [0] for correctable 0's; [1] for correctable 1's */    
    uint64_t tot_frames_err_cnt[FEC_TOT_FRAMES_ERR_NUM];    /*!< [n] for number of cw with correstable symbol error=n */
} capi_fec_rx_err_cnt_t;

typedef struct ieee_fec_rx_status_s {
    uint16_t ieee_rsfec_ctrl;                           /*!< 1.200 for 50G/100G ; 3.800 for 200G*/
    uint16_t ieee_rsfec_stat;                           /*!< 1.201 for 50G/100G ; 3.801 for 200G */
    uint16_t ieee_fec_lane_mapping;                     /*!< ln0_map[1:0]; ln1_map[3:2]; ln2_map[5:4]; ln3_map[7:6] 1.206 for 100G/50G only */
    uint32_t ieee_corr_cw_cnt;                          /*!< 1.202+1.203 - RS-FEC corrected codewords counter */
    uint32_t ieee_uncorr_cw_cnt;                        /*!< 1.204+1.205 - RS-FEC uncorrected codewords counter */
    uint32_t ieee_symbols_corr_cnt_fln[FEC_FLN_NUM];    /*!< 1.210+1.211..1.216+1.217 - Symbol error per fec lane for 50G(2ln)/100G(4ln); 3.600+3.601..3.614+3.615 for 200G(8ln) */
    uint16_t ieee_fecpcs_alignment_status_1;            /*!< 3.50 - pcs lane align @12 for 200g only */
    uint16_t ieee_fecpcs_alignment_status_3;            /*!< 3.52 - align_status @0..7 for 200g only */
    uint16_t ieee_fecpcs_lane_mapping[8];               /*!< 3.400..3.407 - pcs lane mapping [4:0]; for 200g only */
} capi_ieee_fec_rx_status_t;

/**
 * The structure for faults on KP4 / PCS
 */
typedef enum capi_link_sts_e {
    CAPI_LINK_STATUS_DOWN    = 0,
    CAPI_LINK_STATUS_UP
} capi_link_sts_t;

typedef enum capi_fault_sts_e {
    CAPI_FAULT_STATUS_NOFAULT   = 0,
    CAPI_FAULT_STATUS_INFAULT
} capi_fault_sts_t;

typedef struct fec_rx_status_s {    
    uint8_t igbox_clsn_sticky;              /*!< one-hot encoded intf-gbox clsn per fec lane - read followed by clear */
    uint8_t am_lolock_sticky;               /*!< one-hot encoded am_lolock per fec lane - read followed by clear */
    boolean dgbox_clsn_sticky;              /*!< dgbox clsn for aggr fec traffic - read followed by clear */
    boolean hi_ser_sticky;                  /*!< high SER for aggr fec traffic - read followed by clear */
    boolean xdec_err_sticky;                /*!< Xdecoder error for aggr fec traffic - read followed by clear */
    capi_link_sts_t fec_link_stat;          /*!< 1: link up; 0: link down */
    capi_link_sts_t fec_link_stat_sticky;   /*!< 1: link up; 0: link down - read followed by clear */
} capi_fec_rx_status_t;

typedef struct capi_fec_ber_s {    
    CAPI_FLOAT pre_fec_ber;              /*!< pre fec BER */
    CAPI_FLOAT post_fec_ber;              /*!< post fec BER */
    CAPI_FLOAT post_fec_ber_proj;              /*!< projected post fec BER */
} capi_fec_ber_t;

typedef struct fec_dump_status_u {
    capi_ieee_fec_rx_status_t ieee_fec_sts;        /*!< output: for 25g/50g/100g/200g */
    capi_fec_rx_status_t      fec_sts;             /*!< output: fec status */
    capi_fec_rx_err_cnt_t     fec_a_err_cnt;       /*!< output: fec err counter struct - should latch/clear/update counters separately */
    capi_fec_rx_err_cnt_t     fec_b_err_cnt;       /*!< output: fec err counter struct - only for 200g */
    capi_function_mode_t      func_mode;           /*!< output: Function Mode      */
    capi_fec_type_t           fec_type;            /*!< output: FEC protocol type */
    capi_fec_mode_t           fec_mode;            /*!< input : Client / Line side selection */
    capi_fec_ber_t            fec_ber;            /*!< output: FEC BER */
} capi_fec_dump_status_t;

typedef enum capi_pcs_mode_e {
    CAPI_PCS_INGRESS,
    CAPI_PCS_EGRESS,
    CAPI_PCS_LINE,
    CAPI_PCS_CLIENT,
    CAPI_PCS_MODE_MAX
} capi_pcs_mode_t;

typedef struct ieee_pcs_rx_status_s {
    uint16_t ieee_baser_pcs_status_1;           /*!< 3.32 - block_lock @0 ; high_ber @1 ; receive_link_status @12 */
    uint16_t ieee_baser_pcs_status_2;           /*!< 3.33 - ber_low_cnt @8..13 (count[0:5]) ; latch_high_ber @14 ; latch_block_lock @15 */
    uint16_t ieee_ber_high_order_counter;       /*!< 3.44 - ber_high_cnt @0..15 (count [6:21]) */
    uint16_t ieee_pcs_alignment_status_1;       /*!< 3.50 - lock_status @0..7 (lanes 0..7) ; pcs_lane_align_status @12 */
    uint16_t ieee_pcs_alignment_status_2;       /*!< 3.51 - lock_status @0..11 (lanes 8..19) */
    uint16_t ieee_pcs_alignment_status_3;       /*!< 3.52 - align_status @0..7 (lanes 0..7) */
    uint16_t ieee_pcs_alignment_status_4;       /*!< 3.53 - align_status @0..11 (lanes 8..19) */
    uint16_t ieee_bip_err_count_pcsln[20];      /*!< 3.200..3.219 - bip_error_counter @0..15 ; per pcs lane */
    uint16_t ieee_pcs_lane_mapping[20];         /*!< 3.400..3.419 - pcs_lane_mapping @0..4 ; per pcs lane */
} capi_ieee_pcs_rx_status_t;

typedef struct pcs_rx_status_phylane_s {
    uint8_t  pcs_block_lock_stat;           /*!< per pcs lane for each phy lane - read followed by clear */
    uint8_t  pcs_block_lolock_sticky;       /*!< per pcs lane for each phy lane - read followed by clear */
    uint8_t  pcs_am_lock_stat;              /*!< per pcs lane for each phy lane - read followed by clear */
    uint8_t  pcs_am_lolock_sticky;          /*!< per pcs lane for each phy lane - read followed by clear */
    uint8_t  pcs_dskw_error_sticky;         /*!< per pcs lane for each phy lane - read followed by clear */
    uint8_t  pcs_lane_mapping [5];          /*!< per pcs lane for each phy lane - valid only if corresponding am_lolock=0 */
    uint16_t pcs_bip_err_cnt [5];           /*!< per pcs lane for each phy lane - valid only if corresponding am_lolock=0 */
    uint8_t  pcs_skew_stat [5];             /*!< per pcs lane for each phy lane - valid only if corresponding am_lolock=0 */
} capi_pcs_rx_status_phylane_t;

typedef struct pcs_rx_status_s {
    uint8_t                      pcs_igbox_clsn_sticky;     /*!< per phy lane (one hot encoded) - read followed by clear */
    capi_pcs_rx_status_phylane_t pcs_status_phylane [4];    /*!< per pcs core (max 100G) */
    uint8_t                      pcs_skew_stat_pcsln[20];   /*!< per pcs lane ; valid from idx 0 till (pcsl_num - 1) */
    boolean                      pcs_dskw_align_stat;       /*!< per pcs core (deskew alignment) */
    boolean                      pcs_dskw_align_loss_sticky;/*!< per pcs core (deskew alignment) - read followed by clear */
    boolean                      pcs_hiber_stat;            /*!< per pcs core (high ber) */
    boolean                      pcs_hiber_sticky;          /*!< per pcs core (high ber) - read followed by clear */
    uint32_t                     pcs_ber_cnt;               /*!< per pcs core (high ber counter) - latch and read */
    capi_link_sts_t              pcs_link_stat;             /*!< 1: link up; 0: link down */
    capi_link_sts_t              pcs_link_stat_sticky;      /*!< 1: link up; 0: link down - read followed by clear */
} capi_pcs_rx_status_t;

typedef struct pcs_dump_status_u {
    capi_ieee_pcs_rx_status_t ieee_pcs_sts;     /*!< output: ieee pcs status for 10G/25G/40G/50G/100G */
    capi_pcs_rx_status_t      pcs_sts;          /*!< output: brcm status for 10G/25G/40G/50G/100G */ 
    capi_function_mode_t      func_mode;        /*!< output: functional mode */   
    capi_fec_type_t           fec_type;         /*!< output: PCS protocol type */
    capi_pcs_mode_t           pcs_mode;         /*!< input : client/line side selection */
} capi_pcs_dump_status_t;

typedef enum {
    LW_RECOVER_CLOCK_BAUD_RATE_D32 = 0,
    LW_RECOVER_CLOCK_BAUD_RATE_D48 = 1,
    LW_RECOVER_CLOCK_BAUD_RATE_D64 = 2,
    LW_RECOVER_CLOCK_BAUD_RATE_D96 = 3,
    LW_RECOVER_CLOCK_BAUD_RATE_MAX
}capi_lw_output_recover_clk_divider_e;

typedef struct lw_output_recover_clk_cfg_s {
    capi_lw_output_recover_clk_divider_e clk_divider;    
}lw_output_recover_clk_cfg_t;

typedef struct lw_dbg_info_s {

    uint8_t s_elos;
    uint8_t s_oplos;
    uint8_t s_cdrlol;
    uint8_t s_gplos;

} capi_lw_dbg_info_t; /**< PMD Information type */

typedef union dbg_info_s {

    capi_lw_dbg_info_t  lw_dbg;
} capi_dbg_info_t; /**< Debug Information type */

typedef union capi_lane_dbg_sticky_status_u {
    uint8_t bytes;

#ifdef CAPI_IS_BIG_ENDIAN
    struct {
        uint8_t reserved : 4; /**< (i) LW channel status: reserved */
        uint8_t sgplos : 1; /**< (i) LW channel status: 1-GP interface LOS sticky */
        uint8_t scdrlol : 1;  /**< (i) LW channel status: 1-CDR LoL sticky */
        uint8_t soplos : 1;   /**< (i) LW channel status: 1-optical LOS sticky */
        uint8_t selos : 1;    /**< (i) LW channel status: 1-eLOS sticky */
    } lw;

#else /* CAPI_IS_LITTLE_ENDIAN */
    struct {
        uint8_t selos : 1;    /**< (i) LW channel status: 1-eLOS sticky */
        uint8_t soplos : 1;   /**< (i) LW channel status: 1-optical LOS sticky */
        uint8_t scdrlol : 1;  /**< (i) LW channel status: 1-CDR LoL sticky */
        uint8_t sgplos : 1; /**< (i) LW channel status: 1-GP interface LOS sticky */
        uint8_t reserved : 4; /**< (i) LW channel status: reserved */
    } lw;

#endif /* CAPI_IS_BIG_ENDIAN */

} capi_lane_dbg_sticky_status_t;

typedef struct lw_copper_lnktrn_cfg_s {

    uint8_t enable;

} lw_copper_lnktrn_cfg_t; /**< LW copper link training config */

typedef struct capi_txfir_level_shift_s {

    uint8_t tx_level_n3;    /**< (i) LW TXFIR level -3 value, valid range [0~127]; */
    uint8_t tx_level_n1;    /**< (i) LW TXFIR level -1 value, valid range [0~127]; */
    uint8_t tx_level_p1;    /**< (i) LW TXFIR level +1 value, valid range [0~127]; */
    uint8_t tx_level_p3;    /**< (i) LW TXFIR level +3 value, valid range [0~127]; */

} capi_txfir_level_shift_t; /**< LW copper link training config */

typedef struct capi_lnktrn_cfg_s {
    uint8_t opposite_cdr_first; /**< (i) 1:wait for opposite cdr_lock is ready before link training start 0: start link training firstly, then check opposite cdr_lock status */
}capi_lnktrn_cfg_t;

/* Used by plp_millenio_capi_dsc_dump() to select diagnostics dump filter             */
/* example:                                                           */
/*  dsc_dump_filter = CAPI_DSC_DUMP_REGS | CAPI_DSC_DUMP_PROFILES | CAPI_DSC_DUMP_DIAG | CAPI_DSC_DUMP_TRACEBUF   */
enum capi_dsc_dump_filter_enum {
    CAPI_DSC_DUMP_REGS = 1,    /**< Dump registers   */
    CAPI_DSC_DUMP_PROFILES = 1 << 1,    /**< Dump firmware profiles   */
    CAPI_DSC_DUMP_DIAG = 1 << 2,    /**< Dump firmware diagnostics   */
    CAPI_DSC_DUMP_TRACEBUF = 1 << 3    /**< Dump firmware trace buffer   */
};

/**
 * DSC dump configuration
 */
typedef struct capi_dsc_dump_cfg_s {
    enum capi_dsc_dump_filter_enum dump_filter; /**< DSC dump filter mask */
    bool pause_firmware;
} capi_dsc_dump_cfg_t;

typedef enum capi_special_mode_s {
    CAPI_SPECIAL_BERLINETTA_COMPATIBLE,   /**< (i) Berlinetta compatible bit */
    CAPI_SPECIAL_MODE_MAX
}capi_special_mode_e;

typedef struct capi_speical_mode_cfg_s {
    capi_special_mode_e mode; /**< (i) set special working mode */
    capi_enable_t enable;     /**< (i) 1:enable; 0:disable */
}capi_speical_mode_cfg_t;

typedef enum {
    ITER_START_MINMAX_CAPTURE, /**< Start MinMax capture */
    ITER_STOP_MINMAX_CAPTURE,  /**< Stop MinMax capture */
    ITER_GET_MINMAX_CAPTURE,   /**< Get MinMax capture */
    ITER_BINNING_START,        /**< Start binning iteration */
    ITER_BINNING_STOP,         /**< Stop binning iteration */
    ITER_BINNING_GETFRAME_CNT, /**< Binning get frame count */
    ITER_BINNING_LC,           /**< Binning latch and clear */
    ITER_BINNING_GET_STATUS    /**< Binning get status */
} capi_sfec_binning_cmd_t;

typedef struct {
    uint64_t tot_frame_rcv_cnt; /**< Total frame count */
    uint64_t bin_frame_cnt;     /**< Frame count per bin */
    CAPI_DOUBLE percent_bin;         /**< Bin statistics */
    CAPI_DOUBLE log10_bin;           /**< Bin statistics in log10 format */
} capi_sfec_bin_val_t;

typedef struct {
    uint8_t is_fst;                    /**< Is first time flag */
    uint8_t esecs;
    uint8_t last_bin_val;              /**< Init bin value */
    uint64_t last_total_frm_cnt;       /**< Total frame count from last read */
    uint64_t curr_total_frame_cnt;     /**< Total frame count from current read */
    capi_sfec_bin_val_t val[12];       /**< collection of all bins */
} capi_sfec_bin_vals_t;

typedef struct capi_binning_cmdrsp_s {
    capi_sfec_binning_cmd_t binning_cmd;  /**< Bining command */
    union {
        struct {
            uint8_t min;                  /**< Min statistics */
            uint8_t max;                  /**< Max statistics */
            boolean bWithClr;             /**< Clear flag status */
        } get_minmax;
        uint8_t binning_val;              /**< Binning value */
        uint32_t framecnt;                /**< Total frame count */
        capi_sfec_bin_vals_t get_status;
    } u;
} capi_binning_cmdrsp_t;



typedef struct lane_txpi_override_s {

    uint8_t txpi_override_en; /**< txpi_override_en */
    int16_t ppm; /**< ppm value */
} lane_txpi_override_t; /**< LANE TXPI OVERRIDE structure */

typedef struct capi_fec_override_s {
    capi_fec_type_t host_fec;
    capi_fec_type_t line_fec;
    uint8_t ingress_term_regen;
    uint8_t egress_term_regen;
} capi_fec_override_t;


/* The ENUM definition for display config level      */
typedef enum capi_cfg_dump_level_e {
    CAPI_DISPLAY_CFG_LEVEL_1 = 1,   /*display config level 1: lowest level*/
    CAPI_DISPLAY_CFG_LEVEL_2 = 2,   /*display config level 2: middle level*/
    CAPI_DISPLAY_CFG_LEVEL_3 = 3,   /*display config level 3: highest level*/
}capi_cfg_dump_level_t;


/**
 * diag info type enumeration
 */
typedef enum diag_info_type_e {
    DIAG_INFO_TYPE_NONE = 0,                 /**< Diag info type none                    */
    DIAG_INFO_TYPE_COMMON,                   /**< Diag info type common                  */
    DIAG_INFO_TYPE_RX,                       /**< Diag info type rx                      */
    DIAG_INFO_TYPE_TX,                       /**< Diag info type tx                      */
} diag_info_type_t;                          /**< Diag info type                         */

/* The ENUM definition for LW PRBS error projection      */
typedef enum capi_prbs_error_proj_cmd_e {
    CAPI_PRBS_ERROR_PROJ_START = 0,   /*start PRBS error projection*/
    CAPI_PRBS_ERROR_PROJ_STOP = 1,   /*stop PRBS error projection*/
    CAPI_PRBS_ERROR_PROJ_GET_DATA = 2,   /*get PRBS error projection data*/
} capi_prbs_error_proj_cmd_t;

/**
 * The structure contains lw level snr information
 */
typedef struct usr_lw_level_snr_value_s {
    CAPI_FLOAT sigma_value[4]; /**< sigma_value */
    CAPI_FLOAT mu_value[4]; /**< mu_value */
    uint32_t cmis_snr_value; /**< CMIS SNR value */
    uint32_t cmis_ltp_value; /**< CMIS LTP value */
    CAPI_FLOAT brcm_snr_value; /**< Broadcom SNR value */
} usr_lw_level_snr_value_t; /**< User LW level snr value type */

/**
 * The structure contains client cmis snr and ltp information
 */
typedef struct usr_client_cmis_snr_ltp_s {
    uint32_t cmis_snr_value; /**< CMIS SNR value */
    uint32_t cmis_ltp_value; /**< CMIS LTP value */
} usr_client_cmis_snr_ltp_t; /**< User client cmis snr ltp type */

/**
 * The structure contains client cmis information
 */
typedef struct usr_client_cmis_info_s {
    CAPI_DOUBLE cmis_fec_ber;                    /**< CMIS fec_ber, input from user */
    usr_client_cmis_snr_ltp_t cmis_snr_ltp; /**< CMIS snr, ltp, output to user */
} usr_client_cmis_info_t; /**< User client cmis info type */

/**
 * The structure contains rx diag information
 */
typedef struct diag_info_rx_s {
    union {
        uint32_t content;
        struct {
#ifdef CAPI_IS_BIG_ENDIAN
            uint32_t snr                    : 1;               /**< snr info             */
            uint32_t reserved               :31;               /**< reserved             */
#else  /* CAPI_IS_LITTLE_ENDIAN */
            uint32_t reserved               :31;               /**< reserved             */
            uint32_t snr                    : 1;               /**< snr info             */
#endif /* CAPI_IS_BIG_ENDIAN */
        } is;
    } param;

    struct {
        usr_lw_level_snr_value_t level_snr_value;
        usr_client_cmis_info_t client_cmis_value;
    } value;
} diag_info_rx_t; /**< RX Diagnostic Information type */

/**
 * The structure contains capi usr diag information
 */
typedef struct capi_usr_diag_info_t {
    diag_info_type_t                  diag_info_type;    /**< Diag info type                         */
    union {
        diag_info_rx_t                diag_info_rx;      /**< Diag info rx                           */
    } type;
} capi_usr_diag_info_t;                                  /**< User Diag Info type                    */

/**
 * @brief    plp_millenio_capi_get_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr)
 * @details  This API is used to get the configured AN settings
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] an_config_ptr: this pointer ccontains AN configuration information
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_get_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr);

/**
 * @brief    plp_millenio_capi_set_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr)
 * @details  This API is used to validate and set the AN configuration settings
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in] an_config_ptr: this pointer ccontains AN configuration information
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_set_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr);

return_result_t capi_enable_an(capi_phy_info_t* phy_info_ptr, uint32_t* auto_neg_on);

/**
 * @brief    plp_millenio_capi_get_an_status(capi_phy_info_t* phy_info_ptr, capi_an_status_info_t* an_status_info_ptr)
 * @details  This API is used to get the AN Status
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] an_status_info_ptr: this pointer ccontains AN status information
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_get_an_status( capi_phy_info_t* phy_info_ptr, capi_an_status_info_t* an_status_info_ptr );

/**
 * @brief    plp_millenio_capi_restart_an(capi_phy_info_t* phy_info_ptr)
 * @details  This API is used to restart AN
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
return_result_t plp_millenio_capi_restart_an( capi_phy_info_t* phy_info_ptr );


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
return_result_t plp_millenio_capi_get_chip_info(capi_phy_info_t* phy_info_ptr, capi_chip_info_t* chip_info_ptr);

/**
 * @brief      plp_millenio_capi_get_chip_id_LSB(capi_phy_info_t* phy_info_ptr, uint32_t* chip_id_lsb_ptr)
 * @details    This function returns LSB of the chip_ID using 16bit address format register
 *             read.
 *             This function consumes just two MDIO transactions and intended for optimizing
 *             upper layer code that reads chip_id frequently to determine chip specific
 *             functionality.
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
return_result_t plp_millenio_capi_get_chip_id_LSB(capi_phy_info_t* phy_info_ptr, uint32_t* chip_id_lsb_ptr);

/**
 * @brief    plp_millenio_capi_get_download_status(capi_phy_info_t*      phy_info_ptr,
 *                                    capi_download_info_t* download_info_ptr)
 * @details  This API is used to get firmware download status
 *
 *           for example: 
 *                         capi_phy_info_t capi_phy;
 *                         capi_download_info_t download_info;
 *                         download_info.mode = CAPI_DOWNLOAD_MODE_I2C_SRAM;
 *                         plp_millenio_capi_get_download_status(&capi_phy, &download_info);
 *                          dprintf("crc check:%x, status result:%x, version:%x \n", 
 *                                     download_info.status.crc_check, 
 *                                     download_info.status.result, 
 *                                     download_info.status.version);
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
    capi_download_info_t* download_info_ptr);

/**
 * @brief    plp_millenio_capi_download(capi_phy_info_t* phy_info_ptr,
 *                         capi_download_info_t* download_info_ptr)
 * @details  This API is used to download firmware , require to include  "whole_image_sram.h" for SRAM images.
 *           SPI EEPROM download will support later, in order to compile this CAPI, need to include both 
 *            "whole_image_sram.h" and "whole_image_spi.h" files
 *           for example:   
 *                          #include "whole_image_sram.h"
 *                            #include "whole_image_spi.h"
 *                          capi_phy_info_t capi_phy;
 *                          capi_download_info_t download_info;
 *                          download_info.mode = CAPI_DOWNLOAD_MODE_I2C_SRAM;
 *                          plp_millenio_capi_download(&capi_phy, &download_info);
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
    capi_download_info_t* download_info_ptr);
/**
 * @brief    plp_millenio_capi_get_firmware_status(capi_phy_info_t* phy_info_ptr, capi_status_info_t* status_info_ptr)
 * @details  This API is used to get firmware status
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
return_result_t plp_millenio_capi_get_firmware_status(capi_phy_info_t* phy_info_ptr, capi_status_info_t* status_info_ptr);

/**
 * @brief    plp_millenio_capi_reset(capi_phy_info_t* phy_info_ptr, capi_reset_mode_t* reset_mode_ptr)
 * @details  This API is used to reset the chip 
 *           for example:
 *                capi_phy_info_t capi_phy;
 *                capi_reset_mode_t reset_mode;
 *                reset_mode = CAPI_HARD_RESET_MODE;
 *                ret = plp_millenio_capi_reset(&capi_phy, &reset_mode);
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
return_result_t plp_millenio_capi_reset(capi_phy_info_t* phy_info_ptr, capi_reset_mode_t* reset_mode_ptr);

/**
 * @brief      plp_millenio_capi_set_config(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr)
 * @details    This API is used to set the chip mode configuration information including: <BR>
 *             Note: This function is used for whole lane/whole chip per chip feature <BR>
 *             ref_clk:   Reference clock <BR>
 *             mode_rate: Data rate (please use the client side mode rate if client and line side rate mode is different)  <BR>
 *             fec_mode:  FEC mode   <BR>
 *             func_mode: Function Mode  <BR>
 *             Please call this function before all other configuration funcstion;  <BR>
 *             Refer to design document for each parameter detailed value assignment <BR>
 *             and make sure the paramter combination are valid                      <BR>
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
return_result_t plp_millenio_capi_set_config(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr);

/**
 * @brief      plp_millenio_capi_get_config(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr)
 * @details    This API is used to get the current chip mode configuration information including: <BR>
 *             Note: This function is used for whole lane/whole chip per chip feature <BR>
 *                   This funcion only support single-lane operation. <BR>
 *                   If multi-lane mask is passed in, then first valid lane status will be returned. <BR>
 *             ref_clk:   Reference clock <BR>
 *             mode_rate: Data rate (wll return client side mode rate if client and line side rate mode is different) <BR>
 *             fec_mode:  FEC mode   <BR>
 *             func_mode: Function Mode  <BR>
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
return_result_t plp_millenio_capi_get_config(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr);

/**
 * @brief      plp_millenio_capi_drop_multidie_port(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr)
 * @details    This API is used to drop multi die port: <BR>
 *             Note: This function is used to drop multi die port <BR>
 *                   First need to call plp_millenio_capi_get_config and then pass the config_info to this api <BR>
 *                   This function will validate if its a multi die port and uses the port_index to drop it. <BR>
 *             
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] config_info_ptr: this pointer return from call to plp_millenio_capi_get_config is passed
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_drop_multidie_port(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr);

/**
 * @brief       plp_millenio_capi_set_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr)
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
return_result_t plp_millenio_capi_set_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr);

/**
 * @brief       plp_millenio_capi_get_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* config_info_ptr)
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
return_result_t plp_millenio_capi_get_polarity(capi_phy_info_t* phy_info_ptr, capi_polarity_info_t* polarity_info_ptr);

/**
 * @brief      plp_millenio_capi_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr)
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
return_result_t plp_millenio_capi_set_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr);

/**
 * @brief      plp_millenio_capi_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr);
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
return_result_t plp_millenio_capi_get_phy_power(capi_phy_info_t* phy_info_ptr, capi_phy_power_t* capi_phy_power_ptr);

/**
 * @brief      plp_millenio_capi_set_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr)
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
return_result_t plp_millenio_capi_set_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr);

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
return_result_t plp_millenio_capi_get_loopback(capi_phy_info_t* phy_info_ptr, capi_loopback_t* loopback_ptr);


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
* @param[out] lane_cdr_lock_status_ptr: this pointer return lane status information, refer to capi_lane_status_info_t
* 
* @return     returns the performance result of the called methode/function
*/
return_result_t plp_millenio_capi_get_lane_cdr_lock_status (capi_phy_info_t* phy_info_ptr, uint8_t* lane_cdr_lock_status_ptr);

/**
 * @brief      plp_millenio_capi_get_lane_status_info(capi_phy_info_t* phy_info_ptr, capi_lane_status_info_t* lane_status_info_ptr)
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
return_result_t plp_millenio_capi_get_lane_status_info(capi_phy_info_t* phy_info_ptr, capi_lane_status_info_t* lane_status_info_ptr);

/**
 * @brief      plp_millenio_capi_get_pmd_info(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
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
return_result_t plp_millenio_capi_get_pmd_info(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr);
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
return_result_t plp_millenio_capi_read_register(capi_phy_info_t* phy_info_ptr, capi_reg_info_t* reg_info_ptr);

/**
 * @brief      plp_millenio_capi_write_register(capi_phy_info_t* phy_info_ptr, capi_reg_info_t* reg_info_ptr)
 * @details    This API is used to write register/s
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
return_result_t plp_millenio_capi_write_register(capi_phy_info_t* phy_info_ptr, capi_reg_info_t* reg_info_ptr);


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
return_result_t plp_millenio_capi_status_dump(capi_phy_info_t* phy_info_ptr, capi_dump_info_t* dump_info_ptr);

/**
 * @brief      plp_millenio_capi_set_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t tx_info_ptr)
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
return_result_t plp_millenio_capi_set_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr);

/**
 * @brief      plp_millenio_capi_get_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t tx_info_ptr)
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
return_result_t plp_millenio_capi_get_tx_info(capi_phy_info_t* phy_info_ptr, capi_tx_info_t* tx_info_ptr);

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
return_result_t plp_millenio_capi_set_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr);

/**
 * @brief      plp_millenio_capi_get_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t rx_info_ptr)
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
return_result_t plp_millenio_capi_get_rx_info(capi_phy_info_t* phy_info_ptr, capi_rx_info_t* rx_info_ptr);

/**
 * @brief      plp_millenio_capi_set_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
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
return_result_t plp_millenio_capi_set_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr);

/**
 * @brief      plp_millenio_capi_get_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr)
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
return_result_t plp_millenio_capi_get_lane_ctrl_info(capi_phy_info_t* phy_info_ptr, capi_lane_ctrl_info_t* lane_ctrl_info_ptr);

/**
 * @brief      plp_millenio_capi_get_fec_info(capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* fec_info_ptr)
 * @details    This API is used to get FEC status dump
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  capi_fec_dump_status_ptr: FEC status dump
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_get_fec_info(capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr);

/**
 * @brief      plp_millenio_capi_set_fec_config(capi_phy_info_t* phy_info_ptr, capi_fec_info_t* fec_info_ptr)
 * @details    This API is used to set FEC configurations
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
return_result_t plp_millenio_capi_set_fec_config(capi_phy_info_t* phy_info_ptr, capi_fec_lane_config_t* capi_fec_lane_config_ptr);

/**
 * @brief      plp_millenio_capi_get_fec_config(capi_phy_info_t* phy_info_ptr, capi_fec_lane_config_t* capi_fec_lane_config_ptr)
 * @details    This API is used to get FEC configurations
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
return_result_t plp_millenio_capi_get_fec_config(capi_phy_info_t* phy_info_ptr, capi_fec_lane_config_t* capi_fec_lane_config_ptr);

/**
 * @brief      plp_millenio_capi_get_core_info(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_info_ptr)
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
return_result_t plp_millenio_capi_get_core_info(capi_phy_info_t* phy_info_ptr, capi_core_info_t* core_info_ptr);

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
return_result_t plp_millenio_capi_init_fec_mon (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr, boolean enable);

/**
* @brief      plp_millenio_capi_clear_fec_mon (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr)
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
return_result_t plp_millenio_capi_clear_fec_mon (capi_phy_info_t* phy_info_ptr, capi_fec_dump_status_t* capi_fec_dump_status_ptr);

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
return_result_t plp_millenio_capi_get_pcs_info(capi_phy_info_t* phy_info_ptr, capi_pcs_dump_status_t* capi_pcs_dump_status_ptr);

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
return_result_t plp_millenio_capi_set_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr);

/**
 * @brief      plp_millenio_capi_get_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr)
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
return_result_t plp_millenio_capi_get_fw_core_config(capi_phy_info_t* phy_info_ptr, capi_fw_core_config_t* core_config_ptr);

/**
 * @brief      plp_millenio_capi_set_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
 * @details    This API is used to set lane configuration of Client or Line side <BR>
 *             when core_ip is CORE_IP_LW, the LW will support below paramters: <BR>
 *                  media_type: media type, 0-optical mode; 1-copper 2: PCB_TRACE_BACK_PLANE<BR>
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
return_result_t plp_millenio_capi_set_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr);

/**
 * @brief      plp_millenio_capi_get_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr)
 * @details    This API is used to get lane configuration of Client or Line side
 *             when core_ip is CORE_IP_LW, the LW will report below paramters: <BR>
 *                  media_type: media type, 0-optical mode; 1-copper  PCB_TRACE_BACK_PLANE<BR>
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
return_result_t plp_millenio_capi_get_fw_lane_config(capi_phy_info_t* phy_info_ptr, capi_fw_lane_config_t* lane_config_ptr);

/**
 * @brief      plp_millenio_capi_set_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t*  cmd_inf_ptr)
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
return_result_t plp_millenio_capi_set_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t* cmd_inf_ptr);

return_result_t set_command(uint8_t phy_id, uint8_t lane_id, uint16_t command);

/**
 * @brief      plp_millenio_capi_get_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t*  cmd_inf_ptr)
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
return_result_t plp_millenio_capi_get_command_info(capi_phy_info_t* phy_info_ptr, capi_command_info_t* cmd_inf_ptr);

/**
 * @brief      plp_millenio_capi_prbs_init_tx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
 * @details    This API is used to enable PRBS alignment Tx for KP4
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
return_result_t plp_millenio_capi_prbs_init_tx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

/**
 * @brief      plp_millenio_capi_prbs_init_rx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
 * @details    This API is used to enable PRBS alignment Rx for KP4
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
return_result_t plp_millenio_capi_prbs_init_rx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

/**
 * @brief      plp_millenio_capi_prbs_align_tx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
 * @details    This API is used to enable PRBS alignment Tx for KP4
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
return_result_t plp_millenio_capi_prbs_align_tx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

/**
 * @brief      plp_millenio_capi_prbs_align_rx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr)
 * @details    This API is used to enable PRBS alignment Rx for KP4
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
return_result_t plp_millenio_capi_prbs_align_rx(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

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
return_result_t plp_millenio_capi_set_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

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
return_result_t plp_millenio_capi_get_prbs_config(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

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
return_result_t plp_millenio_capi_set_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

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
return_result_t plp_millenio_capi_get_prbs_enable(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr);

/**
 * @brief      plp_millenio_capi_get_prbs_status(capi_phy_info_t*    phy_info_ptr,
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
return_result_t plp_millenio_capi_get_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_status_t* prbs_status_ptr);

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
return_result_t plp_millenio_capi_clear_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_type_t ptype);

/**
 * @brief      plp_millenio_capi_prbs_inject_error(capi_phy_info_t* phy_info_ptr, capi_prbs_err_inject_t* prbs_err_inj_ptr)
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
return_result_t plp_millenio_capi_prbs_inject_error(capi_phy_info_t* phy_info_ptr, capi_prbs_err_inject_t* prbs_err_inj_ptr);

/**
 * @brief      plp_millenio_capi_eyescan(capi_phy_info_t* phy_info_ptr, capi_eyescan_info_t* eyescan_info_ptr)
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
return_result_t plp_millenio_capi_eyescan(capi_phy_info_t* phy_info_ptr, capi_eyescan_info_t* eyescan_info_ptr);

/**
 * @brief      plp_millenio_capi_eye_margin_proj(capi_phy_info_t* phy_info_ptr, capi_eye_margin_proj_info_t *eye_proj_info_ptr)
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
return_result_t plp_millenio_capi_eye_margin_proj(capi_phy_info_t* phy_info_ptr, capi_eye_margin_proj_info_t *eye_proj_info_ptr);

/**
 * @brief      plp_millenio_capi_get_core_diagnostics(capi_phy_info_t* phy_info_ptr, capi_core_diagnostics_t* capi_core_diag_ptr)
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
return_result_t plp_millenio_capi_get_core_diagnostics(capi_phy_info_t* phy_info_ptr, capi_core_diagnostics_t* capi_core_diag_ptr);

/**
 * @brief      plp_millenio_capi_get_diagnostics(capi_phy_info_t* phy_info_ptr, capi_diag_info_t* diag_info_ptr)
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
return_result_t plp_millenio_capi_get_diagnostics(capi_phy_info_t* phy_info_ptr, capi_diag_info_t* diag_info_ptr);

/**
 * @brief      plp_millenio_capi_pmd_info_dump(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr)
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
return_result_t plp_millenio_capi_pmd_info_dump(capi_phy_info_t* phy_info_ptr, capi_pmd_info_t* pmd_info_ptr);

/**
 * @brief      plp_millenio_capi_rx_adaptation_resume(capi_phy_info_t* phy_info_ptr, capi_enable_t enable)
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
return_result_t plp_millenio_capi_rx_adaptation_resume(capi_phy_info_t* phy_info_ptr, capi_enable_t enable);

/**
 * @brief    capi_set_avs_voltage(capi_phy_info_t*         phy_info_ptr,
 *                                capi_avs_voltage_info_t* avs_voltage_info_ptr)
 * @details  This API is used to set the AVS configuration
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  avs_voltage_info_ptr: this pointer contains AVS voltage information
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t capi_set_avs_voltage(capi_phy_info_t* phy_info_ptr,
    capi_avs_voltage_info_t* avs_voltage_info_ptr);

/**
 * @brief      plp_millenio_capi_internal_restart_cdr(capi_phy_info_t* phy_info_ptr)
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
return_result_t plp_millenio_capi_internal_restart_cdr(capi_phy_info_t* phy_info_ptr);

/**
 * @brief      capi_validate_config(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr)
 * @details    This API is used to validate the configuration information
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
return_result_t capi_validate_config(capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr);

/**
 * @brief      plp_millenio_capi_set_link_training_info(capi_phy_info_t*           phy_info_ptr,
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
return_result_t plp_millenio_capi_set_link_training_info(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_info_t* link_trn_info_ptr);

/**
 * @brief      plp_millenio_capi_get_link_training_info(capi_phy_info_t*           phy_info_ptr,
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
return_result_t plp_millenio_capi_get_link_training_info(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_info_t* link_trn_info_ptr);

/**
 * @brief      plp_millenio_capi_get_link_training_status(capi_phy_info_t*             phy_info_ptr,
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
return_result_t plp_millenio_capi_get_link_training_status(capi_phy_info_t* phy_info_ptr,
    capi_lnktrn_status_t* link_trn_status_ptr);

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
    capi_avs_mode_config_info_t* avs_config_ptr);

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
    capi_avs_mode_config_info_t* avs_config_ptr);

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
    capi_avs_status_t* capi_avs_status_ptr);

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
return_result_t plp_millenio_capi_get_temperture_status(capi_phy_info_t* phy_info_ptr, capi_temp_status_info_t* capi_temp_status_info_ptr);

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
return_result_t plp_millenio_capi_get_voltage_status(capi_phy_info_t* phy_info_ptr, capi_voltage_status_info_t* capi_voltage_status_info_ptr);

#ifdef EXTERNAL_IMAGE_FILE

return_result_t capi_download_by_file(capi_phy_info_t* phy_info_ptr,
    capi_download_info_t* download_info_ptr, char* filename);
#endif

/*---------------------------------------*/
/*  Required Diag/Debug routines  */
/*---------------------------------------*/

/* Used by plp_millenio_capi_display_diag_data() to select diag_level             */
enum capi_diag_level_enum {
    CAPI_DIAG_LANE = 1,
    CAPI_DIAG_CORE = 1 << 1,
    CAPI_DIAG_EVENT = 1 << 2,
    CAPI_DIAG_EYE = 1 << 3,
    CAPI_DIAG_REG_CORE = 1 << 4,
    CAPI_DIAG_REG_LANE = 1 << 5,
    CAPI_DIAG_UC_CORE = 1 << 6,
    CAPI_DIAG_UC_LANE = 1 << 7,
    CAPI_DIAG_LANE_DEBUG = 1 << 8,
    CAPI_DIAG_BER_VERT = 1 << 9,
    CAPI_DIAG_BER_HORZ = 1 << 10,
    CAPI_DIAG_EVENT_SAFE = 1 << 11,
    CAPI_DIAG_TIMESTAMP = 1 << 12,
    CAPI_DIAG_LEVEL_1 = CAPI_DIAG_LANE | CAPI_DIAG_CORE | CAPI_DIAG_EVENT,  
    CAPI_DIAG_LEVEL_2 = CAPI_DIAG_LEVEL_1 | CAPI_DIAG_REG_CORE |
             CAPI_DIAG_REG_LANE | CAPI_DIAG_UC_CORE | CAPI_DIAG_UC_LANE,
    CAPI_DIAG_LEVEL_3 = CAPI_DIAG_LEVEL_2 | CAPI_DIAG_EYE,
    CAPI_DIAG_INTERNAL = CAPI_DIAG_LANE | CAPI_DIAG_EVENT,
    CAPI_DIAG_MINIMAL = 0
};

/* Used by plp_millenio_capi_diag_access() to select type of access */
enum capi_diag_access_enum {
    CAPI_REG_READ,
    CAPI_REG_RMW,
    CAPI_CORE_RAM_READ_BYTE,
    CAPI_CORE_RAM_RMW_BYTE,
    CAPI_CORE_RAM_READ_WORD,
    CAPI_CORE_RAM_RMW_WORD,
    CAPI_LANE_RAM_READ_BYTE,
    CAPI_LANE_RAM_RMW_BYTE,
    CAPI_LANE_RAM_READ_WORD,
    CAPI_LANE_RAM_RMW_WORD,
    CAPI_GLOB_RAM_READ_BYTE,
    CAPI_GLOB_RAM_RMW_BYTE,
    CAPI_GLOB_RAM_READ_WORD,
    CAPI_GLOB_RAM_RMW_WORD,
    CAPI_PROG_RAM_READ_BYTE,
    CAPI_PROG_RAM_READ_WORD,
    CAPI_UC_CMD,
    CAPI_EN_BREAKPOINT,
    CAPI_GOTO_BREAKPOINT,
    CAPI_RD_BREAKPOINT,
    CAPI_DIS_BREAKPOINT,
    CAPI_BER_PROJ_DATA
};



/** Display current Core and Lane configuration.
 * @param phy_info_ptr: a pointer which carries detail information necessary to identify the Phy.
 * @return Error Code, if generated (returns RR_SUCCESS if no errors)
 */
return_result_t plp_millenio_capi_display_config(capi_phy_info_t* phy_info_ptr, capi_cfg_dump_level_t dump_level);

/** Display current Core and Lane state.
 * @param phy_info_ptr: a pointer which carries detail information necessary to identify the Phy.
 * @return Error Code, if generated (returns RR_SUCCESS if no errors)
 */
return_result_t plp_millenio_capi_display_state(capi_phy_info_t* phy_info_ptr);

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
return_result_t plp_millenio_capi_display_diag_data(capi_phy_info_t* phy_info_ptr, enum capi_diag_level_enum diag_level);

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
return_result_t plp_millenio_capi_diag_access(capi_phy_info_t* phy_info_ptr, enum capi_diag_access_enum type, uint16_t addr, uint16_t data, uint16_t param);

/** Display current Core state. Read and displays core status variables and fields.
 * @param phy_info_ptr: a pointer which carries detail information necessary to identify the Phy.
 * @return Error Code, if generated (returns RR_SUCCESS if no errors)
 */
return_result_t plp_millenio_capi_display_core_state(capi_phy_info_t* phy_info_ptr);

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
return_result_t plp_millenio_capi_display_lane_state(capi_phy_info_t* phy_info_ptr);

/*-------------*/
/*  Event Log  */
/*-------------*/
/** Get Event Log from uC.
 * Dump uC events from core memory.
 * @param phy_info_ptr: a pointer which carries detail information necessary to identify the Phy.
 * @return Error Code generated by API (returns RR_SUCCESS if no errors)
 */
return_result_t plp_millenio_capi_read_event_log(capi_phy_info_t* phy_info_ptr);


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
 * @brief      capi_get_sticky_debug_info(capi_phy_info_t* phy_info_ptr, capi_dbg_info_t* sstatus_ptr)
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

return_result_t capi_get_sticky_debug_info(capi_phy_info_t* phy_info_ptr, capi_dbg_info_t* sstatus_ptr);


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
 * @brief      capi_get_txfir_level_shift(capi_phy_info_t* phy_info_ptr, capi_txfir_level_shift_t* sstatus_ptr)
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

return_result_t capi_get_txfir_level_shift(capi_phy_info_t* phy_info_ptr, capi_txfir_level_shift_t* tx_level);

/**
 * @brief      capi_set_txfir_level_shift(capi_phy_info_t* phy_info_ptr, capi_txfir_level_shift_t* sstatus_ptr)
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

return_result_t capi_set_txfir_level_shift(capi_phy_info_t* phy_info_ptr, capi_txfir_level_shift_t* tx_level);


/**
 * @brief      capi_config_lnktrn(capi_phy_info_t* phy_info_ptr, capi_lnktrn_cfg_t* cfg)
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
return_result_t capi_config_lnktrn(capi_phy_info_t* phy_info_ptr, capi_lnktrn_cfg_t* cfg);

/**
 * @brief      plp_millenio_capi_dsc_dump(capi_phy_info_t* phy_info_ptr, capi_dsc_dump_cfg_t *dsc_dump_cf)
 * @details    This API is used to dump registers, firmware diagnostics and debug info
 *             Note: This function support Line Side <BR>
 *                   This funcion support multi-lane operation. <BR>
 *             The dsc_dump_cfg paramters include: <BR>
 *                   dump_filter      : dump filter mask   <BR>
 * @param[in] dsc_dump_cfg: this pointer carries capi_dsc_dump_cfg_t config parameters
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_dsc_dump(capi_phy_info_t* phy_info_ptr, capi_dsc_dump_cfg_t *dsc_dump_cfg);

/**
 * @brief      plp_millenio_capi_set_special_mode(capi_phy_info_t* phy_info_ptr, capi_speical_mode_cfg_t* cfg)
 * @details    This API is used to config chip special mode;
 *             Note:
 *                   This funcion support multi-lane operation. <BR>
 *             The config paramters include: <BR>
 *                   mode :  enum definition for different special testing mode <BR>
 *                           0: Berlinetta compatible mode <BR>
 *                   enable: 0: disable special mode; 1: enable special mode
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
return_result_t plp_millenio_capi_set_special_mode(capi_phy_info_t* phy_info_ptr, capi_speical_mode_cfg_t* cfg);

/**
 * @brief      plp_millenio_capi_get_special_mode(capi_phy_info_t* phy_info_ptr, capi_speical_mode_cfg_t* cfg)
 * @details    This API is used to config chip special mode;
 *             Note:
 *                   This funcion support single-lane operation. <BR>
 *             The config paramters include: <BR>
 *                   mode[in] :  enum definition for different special testing mode <BR>
 *                           0: Berlinetta compatible mode <BR>
 *                   enable[out]: 0: disable special mode; 1: enable special mode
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
return_result_t plp_millenio_capi_get_special_mode(capi_phy_info_t* phy_info_ptr, capi_speical_mode_cfg_t* cfg);

/**
 * @brief      capi_get_bin(capi_phy_info_t* phy_info_ptr, capi_sfec_bin_vals_t* val, uint8_t port)
 * @details    This API is used to retrieve binning status and statistics;
 *             Note:
 *                   This funcion support single-lane operation. <BR>
 *             The config paramters include: <BR>
 *                      total frame count from last retrival, current total frame count <BR> 
 *                      val[12] :  individual bin statistics <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  val: this pointer carries capi_sfec_bin_vals_t config parameters
 * @param[in]  port: part of phy_info_ptr
 *
 * @return     returns the performance result of the called method/function
 */
return_result_t capi_get_bin(capi_phy_info_t* phy_info_ptr, capi_sfec_bin_vals_t* val, uint8_t port);

/**
 * @brief      capi_sfec_binning_cmdrsp(capi_phy_info_t* phy_info_ptr, capi_binning_cmdrsp_t* cmdrsp)
 * @details    This API is used to configure binning response;
 *             Note:
 *                   This funcion support single-lane operation. <BR>
 *             The cmdrsp paramters include: <BR>
 *                   overall frame count <BR>
 *                   binning val <BR>
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in]  cmdrsp: this pointer carries capi_binning_cmdrsp_t config parameters
 *
 * @return     returns the performance result of the called method/function
 */
return_result_t capi_sfec_binning_cmdrsp(capi_phy_info_t* phy_info_ptr, capi_binning_cmdrsp_t* cmdrsp);

/**
 * @brief    plp_millenio_capi_get_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr)
 * @details  This API is used to get the configured AN settings
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] an_config_ptr: this pointer ccontains AN configuration information
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_get_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr);

/**
 * @brief    plp_millenio_capi_set_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr)
 * @details  This API is used to validate and set the AN configuration settings
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[in] an_config_ptr: this pointer ccontains AN configuration information
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_set_an_config(capi_phy_info_t* phy_info_ptr, capi_an_config_t* an_config_ptr);

return_result_t capi_enable_an(capi_phy_info_t* phy_info_ptr, uint32_t* auto_neg_on);

/**
 * @brief    plp_millenio_capi_get_an_status(capi_phy_info_t* phy_info_ptr, capi_an_status_info_t* an_status_info_ptr)
 * @details  This API is used to validate and set the AN configuration settings
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
 * @param[out] an_status_info_ptr: this pointer ccontains AN status information
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_get_an_status( capi_phy_info_t* phy_info_ptr, capi_an_status_info_t* an_status_info_ptr );

/**
 * @brief    plp_millenio_capi_prbs_error_analyzer_proj(capi_phy_info_t* phy_info_ptr, uint16_t prbs_err_fec_size, uint8_t hist_errcnt_thresh, uint32_t timeout_s)
 * @details  This API is used to display PRBS error analyzer projection
 * The Error Analyzer Projection API observes the number of frame errors generated  based on hist_threshold value programmed for the given time duration,
 * and then projects it to t=15 errors.
 * NOTE: This feature is enabled only if PRBS Checker is configured and enabled
 * Client side: users call this api with all 3 params, it will clear error projection stats, wait time_s seconds to accumulate data, display stats
 * Line side: users call this api with hist_errcnt_thresh = 0 to enable error projection,
              wait for some times (recommend > 60 seconds), then call this api with hist_errcnt_thresh = 2 to display error projection,
              then call this api with hist_errcnt_thresh = 1 to disable error projection.
 *
 * @param[in] phy_info_ptr
 * @param[in] prbs_err_fec_size Defines the size of the FEC frames in bits 
 * @param[in] hist_errcnt_thresh Client side: Histogram Error Threshold (range [3-8]). Counts the number of errors in frames for x, x+1,..,x+7 errors in the FEC frames
                                 Line side: 0 - start PRBS error projection,
                                            1 - stop PRBS error projection,
                                            2 - display PRBS error projection status
 * @param[in] timeout_s Client side: Time (in seconds) for which the PRBS errors are accumulated, recommend > 60 seconds
                        Line side: unused
 * 
 * @return     returns the performance result of the called methode/function
 */
return_result_t plp_millenio_capi_prbs_error_analyzer_proj(capi_phy_info_t* phy_info_ptr, uint16_t prbs_err_fec_size, uint8_t hist_errcnt_thresh, uint32_t timeout_s);

return_result_t capi_unset_broadcast(capi_phy_info_t* phy_info_ptr);
return_result_t plp_millenio_capi_set_broadcast(capi_phy_info_t* phy_info_ptr, capi_broadcast_intf_t* access_inft_ptr);

/**
 * @brief      plp_millenio_capi_get_broadcast(capi_phy_info_t* phy_info_ptr)
 * @details    This API returns whether broadcast is enabled or not.
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr
 *
 * @return     broadcast_enable_t BROADCAST_ENABLE if broadcast is set
 *                                BROADCAST_DISABLE if broadcast is not set
 */
broadcast_enable_t plp_millenio_capi_get_broadcast(capi_phy_info_t* phy_info_ptr);
return_result_t plp_millenio_capi_get_serboot_status(capi_phy_info_t* phy_info_ptr, capi_serboot_status_t* capi_serboot_status_ptr);

return_result_t plp_millenio_capi_util_wait_for_uc_ready(capi_phy_info_t* phy_info_ptr);
return_result_t plp_millenio_util_wait_for_BH_uc_ready(capi_phy_info_t* phy_info_ptr);
return_result_t plp_millenio_util_get_BH_uc_version(capi_phy_info_t* phy_info_ptr, uint16_t* ptr_ver_maj, uint8_t* ptr_min_ver );
return_result_t plp_millenio_util_check_BH_and_Mgmt_UC_status(capi_phy_info_t* phy_info_ptr);

return_result_t plp_millenio_capi_spi_eeprom_ready(capi_phy_info_t* phy_info_ptr);
return_result_t plp_millenio_capi_pre_mdio_download(capi_phy_info_t* phy_info_ptr);
return_result_t plp_millenio_capi_util_check_avs_wait_for_config(capi_phy_info_t* phy_info_ptr);


/*  pcs fix pattern gen/chk functions   */
/*  =============================   */

/**<  Options for fix pattern word. Written based on the requirement of design.    */
/**<  Design sends the data in little-endian format.  */
#define CAPI_PATT_IDLE   0x000000000000001EULL
#define CAPI_PATT_LF     0x000000000100004BULL
#define CAPI_PATT_RF     0x000000000200004BULL
#define CAPI_PATT_ERROR  0x3C78F1E3C78F1E1EULL
#define CAPI_PATT_ALL0   0x0ULL
#define CAPI_PATT_ALL1   0xFFFFFFFFFFFFFFFFULL

/**<  Options for pattern generator/checker */
typedef enum capi_fix_patt_sh_type_e {
    /**< The data is sent on the network in little endian format. */
    /**<  Hence 0x2 becomes data word in the network. */
    CAPI_SH_DATA_WORD    =   0x2,   /**<  Data Code Word  */
    CAPI_SH_CTRL_WORD    =   0x1,   /**<  Control Code Word   */
} capi_fix_patt_sh_type_t; /**<  Fixed Pattern Generator sync Header type */

/**<  ENUM to capture the various patterns and pass as arguments  */
typedef enum    capi_fix_patt_word_type_e {
    CAPI_FIX_PATT_IDLE   =   0,     /**<  IDLE Pattern    */
    CAPI_FIX_PATT_LF     =   1,     /**<  LF Pattern  */
    CAPI_FIX_PATT_RF     =   2,     /**<  RF Pattern  */
    CAPI_FIX_PATT_ERROR  =   3,     /**<  Error Pattern   */
    CAPI_FIX_PATT_ALL0   =   4,     /**<  00.. Pattern    */
    CAPI_FIX_PATT_ALL1   =   5,     /**<  FF.. Pattern    */
    CAPI_FIX_PATT_MAX               /**<  Number of options for Fixed pattern gen/chk */
}   capi_fix_patt_word_type_t;      /**<  fixed patt gen/chk patt type option */

typedef struct capi_pcs_fixpatt_info_s {
    capi_direction_t            direction;              /*!< selection of data-path - EGR or IGR or BOTH */
    capi_enable_t               enable;                 /*!< selection for enable/disable */
    capi_fix_patt_word_type_t   pattern_type;           /*!< selection of pattern type */
    union {
        struct {
            capi_enable_t       block_errmode_enable;   /*!< enable/disable for block error mode for checker */
        } chk;
    } op;
} capi_pcs_fixpatt_info_t;

typedef struct capi_pcs_fixpatt_status_s {
    capi_direction_t    direction;      /*!< input:  selection of data-path - EGR or IGR */
    uint64_t            err_cnt[4];     /*!< output: error count for each 2x66b bundle */
    uint64_t            tot_err_cnt;    /*!< output: total error count for traffic bundle */
} capi_pcs_fixpatt_status_t;


/**
 * Test pattern gen type
 */
typedef enum capi_test_pattern_type_e {
    SSPRQ           = 0,        /**< SSPRQ pattern */
    QPRBS13         = 1,        /**< QPRBS13 pattern */
    SQUARE_WAVE     = 2,        /**< SQUARE WAVE pattern */
    PCS_SCRM_IDLE   = 3,        /**< PCS Scrambled IDLE pattern */
    KP4_PRBS        = 4,        /**< KP4 PRBS pattern */
    NO_TEST_PATTERN
} capi_test_pattern_type_t;

/**
 * Square wave pattern mode
 */
typedef enum square_wave_pattern_e
{
    ONE_PATTERN_NONE   = 0,
    ONE_2_CONSECUTIVE  = 1,  /**<  2 consecutive 1s */
    ONE_4_CONSECUTIVE  = 2,  /**<  4 consecutive 1s */
    ONE_8_CONSECUTIVE  = 3,  /**<  8 consecutive 1s */
    ONE_16_CONSECUTIVE = 4   /**< 16 consecutive 1s */
} square_wave_pattern_t;

/**
 * Test pattern configuration structure
 */
typedef struct capi_test_pattern_cfg_s {
    capi_enable_t            enable;        /**< test pattern gen enable. 1 - enable and 0 - disable */
    capi_test_pattern_type_t type;          /**< test pattern type - SSPRQ/QPRBS13 */
    square_wave_pattern_t    sq_patt_mode;  /**< square wave pattern mode */

} capi_test_pattern_cfg_t;

/**
 * @brief      plp_millenio_capi_set_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr)
 * @details    capi function to enable or disable test patterns like SSPRQ or QPRBS13
 *
 * @property   None
 * @public     None
 * @private    None
 * @example    None
 *
 * @param      phy_info_ptr: phy_info containing port and core_ip
 * @param      patt_cfg_ptr : pattern configuration
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_capi_set_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr);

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
 * @param      phy_info_ptr : phy_info containing phy_id and core_ip
 * @param      patt_cfg_ptr     :
 *                    type[in]  : pattern type input
 *                  enable[out] : pattern enable status output
 *
 * @return     return_result_t:return status code as success/warning/error
 */
return_result_t plp_millenio_capi_get_test_pattern_enable(capi_phy_info_t* phy_info_ptr, capi_test_pattern_cfg_t* patt_cfg_ptr);

/**< Recovered clock pin selection */
typedef enum capi_rclk_pin_sel_e {
    ENUM_RCLK_PIN_0 = 0,    /**< RCLK Pin 0 */
    ENUM_RCLK_PIN_1 = 1,    /**< RCLK Pin 1 */
    ENUM_RCLK_PIN_2 = 2,    /**< RCLK Pin 2 */
} capi_rclk_pin_sel_t;

typedef enum capi_rclk_squelch_e {
    ENUM_UNSQUELCH = 0,     /**< RClk unsquelch */
    ENUM_SQUELCH   = 1,     /**< RClk squelch */
} capi_rclk_squelch_t;

typedef enum capi_rclk_side_e {
     RCLK_LINE = 0,
     RCLK_CLIENT = 1,
} capi_rclk_side_t;

typedef struct capi_rclk_cfg_s {
    uint8_t             rclk_enable;        /**< this field rclk enable   used for control and enable for status  */
    capi_rclk_side_t    rclk_side;          /**< this defines if line or client side  signals are used for rclk generation */
    capi_rclk_pin_sel_t rclk_out_pin_sel;   /**< this field defines the rclk that is being used for configuration and used for status for get */ 
    uint16_t            rclk_ln_mask;        /**< the lane that is enabled */
    uint8_t             rclk_div_ratio;     /**< this field rclk div ratio  used for control and div ratio for status  */ 
} capi_rclk_cfg_t;

typedef struct capi_squelch_rclk_cfg_s {
    capi_rclk_squelch_t rclk_squelch;        /**< this field squelch   used for control and squelch settings  for status  */
    capi_rclk_pin_sel_t rclk_out_pin_sel;    /**< this field defines the rclk that is being used for configuration and used for status for get */
} capi_squelch_rclk_cfg_t;

/**
 * @brief  return_result_t plp_millenio_capi_set_rclk_cnfg(phy_info_t* phy_info_ptr, capi_rclk_cfg_t* recclk_ptr);
 * @detail - this routine configure/enable/route RCLK out to port from various channel
 *
 * @public
 * @private
 *
 * @param[in] phy_info:  provide PHY ID info
 * @param[in] recclk_ptr: user input command structure
 * @return : results
 */
return_result_t plp_millenio_capi_set_rclk_cnfg(phy_info_t* phy_info_ptr, capi_rclk_cfg_t* recclk_ptr);

/**
 * @brief  return_result_t plp_millenio_capi_get_rclk_cnfg(phy_info_t* phy_info_ptr, capi_rclk_cfg_t* recclk_ptr);
 * @detail - this routine to get rclk configure.
 *
 * @public
 * @private
 *
 * @param[in] phy_info:  provide PHY ID info
 * @param[in] recclk_ptr: return command structure
 * @return : results
 */
return_result_t plp_millenio_capi_get_rclk_cnfg(phy_info_t* phy_info_ptr, capi_rclk_cfg_t* recclk_ptr);

/**
 * @brief  return_result_t plp_millenio_capi_set_rclk_squelch(phy_info_t* phy_info_ptr, capi_squelch_rclk_cfg_t* recclk_ptr)
 * @detail - call this routine to perform squelch or unsquelch on selected port
 *
 * @public
 * @private
 *
 * @param[in] phy_info:
 * @param[in] recclk:
 * @return : results
 */
return_result_t plp_millenio_capi_set_rclk_squelch(phy_info_t* phy_info_ptr, capi_squelch_rclk_cfg_t* recclk_ptr);

/**
 * @brief  return_result_t plp_millenio_capi_get_rclk_squelch(phy_info_t* phy_info_ptr, capi_squelch_rclk_cfg_t* recclk_ptr)
 * @detail - call this routine to perform squelch or unsquelch on selected port
 * @public
 *
 * @private
 *
 * @param[in] phy_info:
 * @param[in] recclk:
 * @return : results
 */
return_result_t plp_millenio_capi_get_rclk_squelch(phy_info_t* phy_info_ptr, capi_squelch_rclk_cfg_t* recclk_ptr);


return_result_t plp_millenio_capi_set_voltage_config(capi_phy_info_t*             phy_info_ptr,
                                    capi_fixed_voltage_config_info_t* fixed_config_ptr);

return_result_t plp_millenio_capi_set_rsfec_patt_gen(capi_phy_info_t* phy_info_ptr, int enable);

return_result_t plp_millenio_capi_set_fec_override(capi_phy_info_t* phy_info_ptr, capi_fec_override_t* overide_fec);


return_result_t plp_millenio_capi_fw_upgrade(capi_phy_info_t* phy_info_ptr,
    capi_download_info_t* download_info_ptr);

typedef enum capi_intr_type_e {
    /* CHIP Level INTR indication */
    CAPI_INTR_TYPE_AVS_FAIL         = 0x1 <<  0, /*!< AVS Fail */
    CAPI_INTR_TYPE_FW_CRASH         = 0x1 <<  1, /*!< FW Fail  */
    CAPI_INTR_TYPE_MSG_OUT          = 0x1 <<  2, /*!< MSG Out  */
    CAPI_INTR_TYPE_FW_SER           = 0x1 <<  3, /*!< FW Memory Single Bit Error Detection */
    CAPI_INTR_TYPE_FW_DED           = 0x1 <<  4, /*!< FW Memory Dual Bits Error Detection  */
    CAPI_INTR_TYPE_INTR_PIN         = 0x1 <<  5, /*!< Global Interrupt Pin Control   */
    CAPI_INTR_TYPE_CHIP             = 0x3F,

    /* PORT level INTR indication (LW to BH) */
    CAPI_INTR_TYPE_RX_LOS_CDR_LOL   = 0x1 <<  8, /*!< Ingress Path LOS / CDR loss-of-Lock */
    CAPI_INTR_TYPE_RX_FAULT         = 0x1 <<  9, /*!< Ingress Path Fault                  */
    CAPI_INTR_TYPE_RX_LINK_UP       = 0x1 << 10, /*!< Ingress Path Link Up Event          */
    CAPI_INTR_TYPE_RX_LINK_DOWN     = 0x1 << 11, /*!< Ingress Path Link Down Event        */

    /* PORT level INTR indication (BH to LW) */
    CAPI_INTR_TYPE_TX_LOS_CDR_LOL   = 0x1 << 16, /*!< Egress Path LOS / CDR loss-of-Lock  */
    CAPI_INTR_TYPE_TX_FAULT         = 0x1 << 17, /*!< Egress Path Fault                   */
    CAPI_INTR_TYPE_TX_LINK_UP       = 0x1 << 18, /*!< Egress Path Link Up Event           */
    CAPI_INTR_TYPE_TX_LINK_DOWN     = 0x1 << 19, /*!< Egress Path Link Down Event         */

    CAPI_INTR_TYPE_PORT             = 0x0F0F00,
    CAPI_INTR_TYPE_PORT_OFFSET      = 8,
} capi_intr_type_t;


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
    return_result_t plp_millenio_capi_intr_enable_set (capi_phy_info_t* phy_info_ptr, uint32_t intr_type, uint32_t enable);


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
     * @param[in]  enable_ptr: one-hot indication INTR catagory / intr_type (chip + port) to be addressed here 
     *             using enum <capi_intr_type_t>
     * @param[out] enable_ptr: active high enable config for one-hot based INTR catagory (chip + port) 
     *             to be addressed here using enum <capi_intr_type_t>
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_capi_intr_enable_get (capi_phy_info_t* phy_info_ptr, uint32_t intr_type, uint32_t* enable_ptr);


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
     * @param[in]  sts_ptr: one-hot indication INTR catagory (chip + port) to be addressed here 
     *             using enum <capi_intr_type_t>
     * @param[out] sts_ptr: active high status for one-hot based INTR catagory (chip + port) 
     *             to be addressed here using enum <capi_intr_type_t>
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_capi_intr_status_get (capi_phy_info_t* phy_info_ptr, uint32_t intr_type, uint32_t* sts_ptr);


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
    return_result_t plp_millenio_capi_intr_status_clear (capi_phy_info_t* phy_info_ptr, uint32_t intr_type);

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
    return_result_t plp_millenio_capi_get_allports_irq_dump_info (capi_phy_info_t* phy_info_ptr, capi_direction_t direction, bool flip);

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
    return_result_t plp_millenio_capi_get_usr_diagnostics(capi_phy_info_t* phy_info_ptr, capi_usr_diag_info_t* usr_diag_info_ptr);

#ifdef __cplusplus
}
#endif

#endif /**< CAPI_PHASE1_H */

