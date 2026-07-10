/*
 *
 * $Id: millenio_common.h Exp $
 *
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 */

#ifndef __MILLENIO_COMMON_H__
#define __MILLENIO_COMMON_H__

#include <phymod/phymod.h>
#include <phymod/phymod_debug.h>
#include "./capi/access.h"
#include "./capi/capi.h"
#include "./capi/capi_log.h"

#define MILLENIO_CHIP_81356       0x81356
#define MILLENIO_CHIP_81358       0x81358
#define MILLENIO_CHIP_81359       0x81359
#define MILLENIO_CHIP_81724       0x81724
#define MILLENIO_CHIP_81725       0x81725
#define MILLENIO_CHIP_81181       0x81181
#define MILLENIO_CHIP_59181       0x59181

#define MILLENIO_SPD_1G     1000
#define MILLENIO_SPD_10G    10000
#define MILLENIO_SPD_20G    20000
#define MILLENIO_SPD_25G    25000
#define MILLENIO_SPD_26P5G  26500
#define MILLENIO_SPD_27P95G 27950
#define MILLENIO_SPD_28G    28000
#define MILLENIO_SPD_40G    40000
#define MILLENIO_SPD_50G    50000
#define MILLENIO_SPD_53G    53000
#define MILLENIO_SPD_54G    54000
#define MILLENIO_SPD_56G    56000
#define MILLENIO_SPD_57G    57000
#define MILLENIO_SPD_100G   100000
#define MILLENIO_SPD_200G   200000
#define MILLENIO_SPD_400G   400000

#define MILLENIO_DATA_RATE_10G    10312
#define MILLENIO_DATA_RATE_20G    20625
#define MILLENIO_DATA_RATE_25G    25781
#define MILLENIO_DATA_RATE_26P5G  26562
#define MILLENIO_DATA_RATE_27P95G 27950
#define MILLENIO_DATA_RATE_28G    27952
#define MILLENIO_DATA_RATE_50G    51562
#define MILLENIO_DATA_RATE_53G    53125
#define MILLENIO_DATA_RATE_54G    54000
#define MILLENIO_DATA_RATE_56G    56000
#define MILLENIO_DATA_RATE_57G    56711

#define MILLENIO_IEEE_AN_10G_KR       1
#define MILLENIO_IEEE_AN_40G_KR4      2
#define MILLENIO_IEEE_AN_40G_CR4      3
#define MILLENIO_IEEE_AN_100G_KR4     4
#define MILLENIO_IEEE_AN_100G_CR4     5
#define MILLENIO_IEEE_AN_25G_CRSKRS   6
#define MILLENIO_IEEE_AN_25G_CR1KR1   7
#define MILLENIO_C50G_AN_25G_CR1KR1   8
#define MILLENIO_C50G_AN_50G_CR2KR2   9
#define MILLENIO_BRCM_AN_50G_KP1      10
#define MILLENIO_BRCM_AN_100G_KP2     11
#define MILLENIO_BRCM_AN_200G_KP4     13


#define MILLENIO_INTERNAL_DUMP 0x8
#define MILLENIO_CHIP_DUMP 0x10
#define MILLENIO_CORE_LANE_DUMP 0x20
#define MILLENIO_DSC_DUMP 0x40
#define MILLENIO_DIAG_REG_DUMP 0x80
#define MILLENIO_EVENT_UC_DUMP 0x100
#define MILLENIO_ALL_DUMP 0x1F8
#define MILLENIO_DUMP_L1 0x200
#define MILLENIO_DUMP_L2 0x400
#define MILLENIO_DUMP_L3 0x800


/*!
 * @enum millenio_firmware_media_type_e
 * @brief media_type for firmware
 */
typedef enum millenio_firmware_media_type_e {
    millenioFirmwareMediaTypePcbTraceBackPlane = 0, /**< back plane */
    millenioFirmwareMediaTypeCopperCable, /**< copper cable */
    millenioFirmwareMediaTypeOptics, /**< optical */
    millenioFirmwareMediaTypePcbTraceC2C, /**< back plane with C2C */
    millenioFirmwareMediaTypePcbTraceC2M, /**< back plane with C2M */
    millenioFirmwareMediaTypePcbTrace10G, /**< back plane with 10G */
    millenioFirmwareMediaTypeCount
} millenio_firmware_media_type_t;


typedef enum millenio_lane_data_rate_e {
    millenioLaneDataRateNone        = (0),
    millenioLaneDataRate_1P25G      = (1250),
    millenioLaneDataRate_10P3125G   = (10312),
    millenioLaneDataRate_20P625G    = (20625),
    millenioLaneDataRate_25P78125G  = (25781),
    millenioLaneDataRate_26P5625G   = (26562),
    millenioLaneDataRate_27P9525G   = (27952),
    millenioLaneDataRate_28P125G    = (28125),
    millenioLaneDataRate_51P5625G   = (51562),
    millenioLaneDataRate_53P125G    = (53125),
    millenioLaneDataRate_54G        = (54000),
    millenioLaneDataRate_56P25G     = (56250),
    millenioLaneDataRate_57G        = (57000),
    millenioLaneDataRate_9P95328G   = (9953),
    millenioLaneDataRate_10P52581G  = (10525),
    millenioLaneDataRate_10P709G    = (10709),
    millenioLaneDataRate_10P755G    = (10755),
    millenioLaneDataRate_11P049G    = (11049),
    millenioLaneDataRate_11P0957G   = (11095),
    millenioLaneDataRate_11P181G    = (11181),
    millenioLaneDataRate_14P025G    = (14025),
    millenioLaneDataRate_8P5G       = (8500),
    millenioLaneDataRate_28P05G     = (28050),
    millenioLaneDataRate_56P1G      = (56100),
    millenioLaneDataRate_28P0762G   = (28076),
    millenioLaneDataRate_56P1523G   = (56152),
    millenioLaneDataRate_25G        = (25000),
    millenioLaneDataRate_27P75G     = (27750),
    millenioLaneDataRate_27P8125G   = (27812),
    millenioLaneDataRate_28G        = (28000),
    millenioLaneDataRate_50G        = (50000),
    millenioLaneDataRate_55P5G      = (55500),
    millenioLaneDataRate_55P625G    = (55625),
    millenioLaneDataRate_56G        = (56000),
    millenioLaneDataRate_55P9049G   = (55904),
    millenioLaneDataRate_55P90474G  = (55905),
    millenioLaneDataRate_55P9025G   = (55902),
    millenioLaneDataRate_27P95125G  = (27951),
    millenioLaneDataRate_53P6585G   = (53658),
    millenioLaneDataRate_27P34375G  = (27343)
} millenio_lane_data_rate_t;

typedef enum millenio_modulation_e {
    millenioModulationNONE = 0,
    millenioModulationNRZ,
    millenioModulationPAM4,
    millenioModulationCount
} millenio_modulation_t;

typedef enum millenio_fec_type_e {
    millenioNoFEC = 0,
    millenioSFEC,
    millenioKP4FEC, /* RS544 KP4 FEC */
    millenioJFEC,
    millenioPCSFEC, /* 100G, 50G, 25G, 10gG 40G PCS, depending upon mode different IEEE clause is applicable */
    millenioFCFEC,  /* FC_FEC CL74 */
    millenioKR4FEC, /* RS528 KR4 FEC */
    millenioFecCount
} millenio_fec_type_t;

typedef struct millenio_device_aux_modes_s {
    millenio_lane_data_rate_t lane_data_rate;
    millenio_modulation_t modulation_mode;
    millenio_fec_type_t fec_type;
    unsigned char hitless_mux_mode;
    unsigned char hybrid_port_mode;
} millenio_device_aux_modes_t;

typedef struct millenio_phy_access_s {
    plp_millenio_phymod_port_loc_t port_loc;
    plp_millenio_phymod_access_t access;
    uint32_t chip_id;
    uint32_t phy_mode_reverse;
    uint32_t phymod_lanemask;
    uint8_t die_nu;
} millenio_phy_access_t;
/*!
 * @struct millenio_core_firmware_info_s
 * @brief Firmware information
 */
typedef struct millenio_core_firmware_info_s {
    uint32_t fw_version;  /**< Version */
    uint32_t fw_sub_version; /**< Sub Version */
    uint32_t fw_crc;
    uint8_t result;
} millenio_core_firmware_info_t;

/* Millenio FW init parameters set along with FW download*/
typedef struct millenio_fw_init_params_s {
    unsigned char avs_enable; /* Enable= 1 / Disable= 0 AVS */
    unsigned char phy_mode_reverse; /* Enable=1 / Disable=0 */
} millenio_fw_init_params_t;

typedef enum millenio_pattern_type_e {
    millenioPatternTypeSSPRQ = 0, /**< SSPRQ pattern gen */
    millenioPatternTypeQPRBS13,   /**< QPRBS13 pattern gen */
    millenioPatternTypeSQWAVE,    /**< SQUARE_WAVE pattern gen */
    millenioPatternTypePCSScrambleIdle,   /**< PCS Scrambled IDLE pattern */
    millenioPatternTypeKP4PRBS,   /** < KP4 PRBS */
    millenioPatternTypeNONE       /**< NO pattern gen */
} millenio_pattern_type_t;

#define MILLENIO_PHY_ACCESS(phymod_phy, phy)                \
    phy.port_loc = phymod_phy->port_loc;                    \
    phy.access.user_acc = phymod_phy->access.user_acc;      \
    phy.access.bus = phymod_phy->access.bus;                \
    phy.access.flags = phymod_phy->access.flags;            \
    phy.access.lane_mask = phymod_phy->access.lane_mask;    \
    phy.access.addr = phymod_phy->access.addr;              \
    phy.access.devad = phymod_phy->access.devad;            \


#define MILLENIO_PHY_INTF_CONFIG(config, mode_config)        \
    mode_config.interface_type = config->interface_type;    \
    mode_config.interface_modes = config->data_rate;        \
    mode_config.ref_clock = config->ref_clock;              \

#define MILLENIO_EGRESS_DIR_SEL  0x2
#define MILLENIO_INGRESS_DIR_SEL 0x4

#define MILLENIO_PRBS_DIR_SEL(tx_rx, port_loc, flags)       \
    if (PHYMOD_PRBS_DIRECTION_TX_GET(flags)) {             \
        if (port_loc == phymodPortLocLine) {                \
            tx_rx = millenioPrbsDirectionSelTX;             \
        } else {                                           \
            tx_rx = millenioPrbsDirectionSelRX;             \
        }                                                  \
    } else if (PHYMOD_PRBS_DIRECTION_RX_GET(flags)) {      \
        if (port_loc == phymodPortLocLine) {                \
            tx_rx = millenioPrbsDirectionSelRX;             \
        } else {                                           \
            tx_rx = millenioPrbsDirectionSelTX;             \
        }                                                  \
    } else {                                               \
        tx_rx = millenioPrbsDirectionSelTXRX;               \
    }                                                      \


#define MILLENIO_PRBS_TYPE_SEL(prbs_type, phy, p_loc, flags)    \
    if (p_loc == phymodPortLocSys) {                            \
        if (phy->phy_mode_reverse) {                            \
            if(phy->chip_id == MILLENIO_CHIP_81724 ||           \
               phy->chip_id == MILLENIO_CHIP_81725) {           \
                prbs_type = millenioPrbsBlackhawk;              \
            }else{                                              \
                prbs_type = millenioPrbsLineWrapper;            \
            }                                                   \
        } else {                                                \
            if(phy->chip_id == MILLENIO_CHIP_81724 ||           \
               phy->chip_id == MILLENIO_CHIP_81725) {           \
                prbs_type = millenioPrbsLineWrapper;            \
            }else{                                              \
                prbs_type = millenioPrbsBlackhawk;              \
            }                                                   \
        }                                                       \
    } else {                                                    \
        if (phy->phy_mode_reverse) {                            \
            if(phy->chip_id == MILLENIO_CHIP_81724 ||           \
               phy->chip_id == MILLENIO_CHIP_81725) {           \
                prbs_type = millenioPrbsLineWrapper;            \
            }else{                                              \
                prbs_type = millenioPrbsBlackhawk;              \
            }                                                   \
        } else {                                                \
            if(phy->chip_id == MILLENIO_CHIP_81724 ||           \
               phy->chip_id == MILLENIO_CHIP_81725) {           \
                prbs_type = millenioPrbsBlackhawk;              \
            }else{                                              \
                prbs_type = millenioPrbsLineWrapper;            \
            }                                                   \
        }                                                       \
    }                                                           \

#define MILLENIO_VALIDATE_LANE_MASK(phymod_phy, chip_id, phy_mode_reverse)                           \
    if (chip_id == MILLENIO_CHIP_81358) {                                                            \
        if( phymod_phy->access.lane_mask <= 0 || phymod_phy->access.lane_mask > 0xff ) {             \
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, (_PHYMOD_MSG("Invalid lane mask: 0x%x"), phymod_phy->access.lane_mask)); \
        }                                                                                            \
    } else if(chip_id == MILLENIO_CHIP_81356) {                                                      \
        if( phymod_phy->access.lane_mask <= 0 || phymod_phy->access.lane_mask >  0xffff ) {          \
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, (_PHYMOD_MSG("Invalid lane mask: 0x%x"), phymod_phy->access.lane_mask)); \
        }                                                                                            \
    } else if(chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {                    \
        if (phy_mode_reverse) {                                                                      \
            if (phymod_phy->port_loc == phymodPortLocSys) {                                          \
                if(phymod_phy->access.lane_mask <= 0 || phymod_phy->access.lane_mask >  0xffff ) {   \
                    PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, (_PHYMOD_MSG("Invalid lane mask: 0x%x"), phymod_phy->access.lane_mask)); \
                }                                                                                    \
             } else {                                                                                \
                 if ( phymod_phy->access.lane_mask <= 0 || phymod_phy->access.lane_mask > 0xff ) {   \
                    PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, (_PHYMOD_MSG("Invalid lane mask: 0x%x"), phymod_phy->access.lane_mask)); \
                 }                                                                                   \
             }                                                                                       \
        } else {                                                                                     \
            if (phymod_phy->port_loc == phymodPortLocLine) {                                         \
                if(phymod_phy->access.lane_mask <= 0 || phymod_phy->access.lane_mask >  0xffff ) {   \
                    PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, (_PHYMOD_MSG("Invalid lane mask: 0x%x"), phymod_phy->access.lane_mask)); \
                }                                                                                    \
             } else {                                                                                \
                 if ( phymod_phy->access.lane_mask <= 0 || phymod_phy->access.lane_mask > 0xff ) {   \
                    PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, (_PHYMOD_MSG("Invalid lane mask: 0x%x"), phymod_phy->access.lane_mask)); \
                 }                                                                                   \
             }                                                                                       \
        }                                                                                            \
    }                                                                                                \

#define MILLENIO_CORE_ADDR_CONFIG(phy, phymod_phy, chip_id, i) {                             \
    phy.chip_id = chip_id;                                                                   \
    if((chip_id == MILLENIO_CHIP_81356) || (chip_id == MILLENIO_CHIP_81358) ||               \
       (chip_id == MILLENIO_CHIP_81359) || (chip_id == MILLENIO_CHIP_81181) ||               \
       (chip_id == MILLENIO_CHIP_59181)) {                                                   \
        phy.access.addr = (phymod_phy->access.addr + i * 2);                                 \
        phy.access.lane_mask = ((phymod_phy->access.lane_mask >> (i*8)) & 0xFF);             \
    } else if (chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {           \
        phy.access.addr = (phymod_phy->access.addr + i);                                     \
        if (phy.phy_mode_reverse) {                                                          \
            if (phymod_phy->port_loc == phymodPortLocLine) {                                 \
                phy.access.lane_mask = ((phymod_phy->access.lane_mask >> (i*8)) & 0xFF);     \
            } else {                                                                         \
                phy.access.lane_mask = ((phymod_phy->access.lane_mask >> (i*16)) & 0xFFFF);  \
            }                                                                                \
        } else {                                                                             \
            if (phymod_phy->port_loc == phymodPortLocSys) {                                  \
                phy.access.lane_mask = ((phymod_phy->access.lane_mask >> (i*8)) & 0xFF);     \
            } else {                                                                         \
                phy.access.lane_mask = ((phymod_phy->access.lane_mask >> (i*16)) & 0xFFFF);  \
            }                                                                                \
        }                                                                                    \
    } else {                                                                                 \
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, ("Invalid chip_id: 0x%x", chip_id));        \
    }                                                                                        \
}                                                                                            \


#define MILLENIO_PHY_ADDR_CONFIG(phy, phymod_phy, chip_id, i)                                \
    phy.chip_id = chip_id;                                                                   \
    phy.die_nu = i;                                                                          \
    phy.phymod_lanemask = phymod_phy->access.lane_mask;                                      \
    MILLENIO_VALIDATE_LANE_MASK(phymod_phy, chip_id, phy.phy_mode_reverse);                  \
    if((chip_id == MILLENIO_CHIP_81356) || (chip_id == MILLENIO_CHIP_81358) ||               \
       (chip_id == MILLENIO_CHIP_81359) || (chip_id == MILLENIO_CHIP_81181) ||               \
       (chip_id == MILLENIO_CHIP_59181)) {                                                   \
        phy.access.addr = (phymod_phy->access.addr + i * 2);                                 \
        phy.access.lane_mask = ((phymod_phy->access.lane_mask >> (i*8)) & 0xFF);             \
    } else if (chip_id == MILLENIO_CHIP_81724 || chip_id == MILLENIO_CHIP_81725) {           \
        phy.access.addr = (phymod_phy->access.addr + i);                                     \
        if (phy.phy_mode_reverse) {                                                          \
            if (phymod_phy->port_loc == phymodPortLocLine) {                                 \
                phy.access.lane_mask = ((phymod_phy->access.lane_mask >> (i*8)) & 0xFF);     \
            } else {                                                                         \
                phy.access.lane_mask = ((phymod_phy->access.lane_mask >> (i*16)) & 0xFFFF);  \
            }                                                                                \
        } else {                                                                             \
            if (phymod_phy->port_loc == phymodPortLocSys) {                                  \
                phy.access.lane_mask = ((phymod_phy->access.lane_mask >> (i*8)) & 0xFF);     \
            } else {                                                                         \
                phy.access.lane_mask = ((phymod_phy->access.lane_mask >> (i*16)) & 0xFFFF);  \
            }                                                                                \
        }                                                                                    \
    } else {                                                                                 \
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_UNAVAIL, ("Invalid chip_id: 0x%x", chip_id));        \
    }                                                                                        \

#endif
