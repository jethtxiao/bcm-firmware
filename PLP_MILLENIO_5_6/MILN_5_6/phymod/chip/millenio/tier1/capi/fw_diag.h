/**
 *
 * @file    fw_diag.h
 * @author  Firmware Team
 * @date     9/9/2017
 * @version 0.1
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   this file includes Millenio chip level fault handling definition.
 *
 * @section
 * 
 */

#ifndef FIRMWARE_DIAG_H
#define FIRMWARE_DIAG_H

#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************************************
 *
 * Definition -- enum, structure
 *
******************************************************************************/

#define FW_DIAG_MAX_LANES 4

typedef enum {
    FW_DIAG_DIR_INGRESS = 0,
    FW_DIAG_DIR_EGRESS,
    FW_DIAG_MAX_DIRS
} fw_diag_lane_direction_t;

typedef enum {
    FW_DIAG_CLIENT = 0,
    FW_DIAG_DW,
    FW_DIAG_LW,
    FW_DIAG_CFH
} fw_diag_module_t;

typedef enum {
    FW_DIAG_FAULT_REPORTED = 0,
    FW_DIAG_FAULT_HANDLED,
} fw_diag_fault_action_t;

typedef enum {
    FW_DW_FSM_REPEATER_MODE = 0,
    FW_DW_FSM_JFEC_MODE,
    FW_DW_FSM_GEARBOX_MODE,
    FW_DW_FSM_REVERSE_GEARBOX_MODE,
    FW_DW_FSM_KP4_MODE,
    FW_DW_FSM_SFEC_MODE,
    FW_DW_FSM_MAX_MODES
} fw_diag_dw_fsm_t;

typedef enum {
    CHIP_INIT_SUCCESS = 0,
    CHIP_INIT_RUNNING = -1,
    CHIP_INIT_LW_PLL_LOCK_FAIL = -2,
    CHIP_INIT_BH_PLL_LOCK_FAIL = -3,
    CHIP_INIT_LW_ADC_CAL_FAIL = -4
} chip_init_err_code_t;

typedef struct ALIGNED_(2) {
    uint8_t fsm_state;  
    uint8_t in_mission_count;
} fsm_diag_t;

typedef struct ALIGNED_(2) {
    uint8_t fault_reported_count;
    uint8_t fault_handled_count;    
} fault_diag_t;

/**
 * client diagnostics type
 */
typedef struct ALIGNED_(2) {
    fsm_diag_t fsm_diag;
    fault_diag_t fault_diag;
    /* PLANNED: add debug diagnostics */
} client_diag_t;

/**
 * DCW diagnostics type
 */
typedef struct ALIGNED_(2) {
    fsm_diag_t fsm_diag;
    fault_diag_t fault_diag;    
    /* PLANNED: add debug diagnostics */
} dw_diag_t;

/**
 * line wrapper diagnostics type
 */
typedef struct ALIGNED_(2) {
    fsm_diag_t fsm_diag;
    fault_diag_t fault_diag;    
    /* PLANNED: add debug diagnostics */
} lw_diag_t;

/**
 * central fault handler diagnostics type
 */
typedef struct ALIGNED_(2) {
    /* PLANNED: add debug diagnostics */
    fault_diag_t fault_diag;
} cfh_diag_t;

/**
 * chip init diagnostics type
 */
typedef struct ALIGNED_(2) {
    uint16_t init_duration;
    uint8_t init_state;
    int8_t init_err_code;
} chip_init_diag_t;

/**
 * core diagnostics type
 */
typedef struct ALIGNED_(2) {
    uint8_t bh_boot_fail_count;
} core_diag_t;

/**
 * firmware diagnostics type
 */
typedef struct PACKED_ ALIGNED_(2) {
    uint32_t fw_diag_uuid;
    uint32_t fw_diag_size; /**< Size of firmware diagnostic data used for DSC dump */
    client_diag_t client_diag[FW_DIAG_MAX_LANES][FW_DIAG_MAX_DIRS];
    dw_diag_t dw_diag[FW_DIAG_MAX_LANES][FW_DIAG_MAX_DIRS];
    lw_diag_t lw_diag[FW_DIAG_MAX_LANES][FW_DIAG_MAX_DIRS];
    cfh_diag_t cfh_diag;
    chip_init_diag_t chip_init_diag[2];
    core_diag_t core_diag;
} firmware_diag_t;


/*****************************************************************************
 *
 * Definition -- function prototype
 *
******************************************************************************/

/**
 * @brief      fw_diag_init()
 * @details     This function is used to init firmware diagnostics
 *
 * @ property   None
 * @ public     None
 * @ private    None
 * @example     None
 * 
 */
void fw_diag_init(void);

/**
 * @brief      fw_diag_log_fsm_state()
 * @details     This function is used to log FSM state
 *
 * @ property   None
 * @ public     None
 * @ private    None
 * @example     None
 * 
 */
void fw_diag_log_fsm_state(uint8_t lane_id, fw_diag_lane_direction_t dir,
    fw_diag_module_t module, uint8_t fsm_state, bool enter_mission);


/**
 * @brief      fw_diag_log_fault()
 * @details     This function is used to log faults of client, DW and LW.
 *
 * @ property   None
 * @ public     None
 * @ private    None
 * @example     None
 * 
 */
void fw_diag_log_fault(uint8_t lane_id, fw_diag_lane_direction_t dir,
    fw_diag_module_t module, fw_diag_fault_action_t fault_action);

/**
 * @brief      fw_diag_log_bh_boot_failure()
 * @details     This function is used to log Blackhawk micro booting faulure.
 *
 * @ property   None
 * @ public     None
 * @ private    None
 * @example     None
 * 
 */
void fw_diag_log_bh_boot_failure(void);

#ifdef __cplusplus
}
#endif

#endif /*FIRMWARE_DIAG_H*/

