e*
 *         
 * $Id: epdm_documentation.h $
 * 
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$ 
 *         
 *     
 */

/*! \class bcm_plp_error_codes
 * Error codes\n
 *         0  - No error (SOC_E_NONE) or No error (ERR_CODE_NONE)\n
 *        -1  - Internal error returned by PHYMOD layer\n
 *        -2  - Memory Allocation error returned by PHYMOD layer\n
 *        -3  - I/O Error returned by PHYMOD layer\n
 *        -4  - Invalid Param error returned by PHYMOD layer\n
 *        -5  - Core error returned by PHYMOD layer or Empty (SOC_E_EMPTY)\n
 *        -6  - Phy error returned by PHYMOD layer or Full (SOC_E_FULL)\n
 *        -7  - Busy error returned by PHYMOD layer or Not found (SOC_E_NOT_FOUND)\n
 *        -8  - Failure error returned by PHYMOD layer or Exists (SOC_E_EXISTS)\n
 *        -9  - Timeout returned by PHYMOD layer\n
 *       -10  - Resource error returned by PHYMOD layer or Busy (SOC_E_BUSY)\n
 *       -11  - Configuration error returned by PHYMOD layer or Failure (SOC_E_FAIL)\n
 *       -12  - Unavailable error returned by PHYMOD layer or Disabled (SOC_E_DISABLED)\n
 *       -13  - Initialization error returned by PHYMOD layer or Bad ID (SOC_E_BADID)\n
 *       -14  - Out of bound error returned by PHYMOD layer or Resource error (SOC_E_RESOURCE)\n
 *       -15  - Config error (SOC_E_CONFIG)\n
 *       -16  - Unavailable (SOC_E_UNAVAIL)\n
 *       -17  - Initialization error (SOC_E_INIT)\n
 *       -18  - Port error (SOC_E_PORT)\n
 *       -19  - Limit error (SOC_E_LIMIT)\n
 *       -20  - Chip not found returned by BCM API layer\n
 *       -21  - Memory allocation failed returned by BCM API layer\n
 *       -22  - Particular core not found returned by BCM API layer\n
 *       -23  - Internal code error returned by BCM API layer\n
 *       -24  - Trying to initialize existing/initialized PHY returned by BCM API layer\n
 *       -25  - Method not applicable returned by BCM API layer\n
 *       -26  - Invalid PHY (Mismatched IDs) returned by BCM API layer\n
 *       -27  - Functionality not supported or unavailable returned by BCM API layer\n
 *       -28  - Invalid Parameter returned by BCM API layer\n
 *      -121  - Bounds Warning (RR_WARNING_BOUNDS)\n
 *      -122  - Warning: system unavailable (RR_WARNING_SYSTEM_UNAVAILABLE)\n
 *      -123  - Warning: wrong input value (RR_WARNING_WRONG_INPUT_VALUE)\n
 *      -124  - Warning: initialization issue (RR_WARNING_INITIALIZATION)\n
 *      -125  - Warning: not initialized (RR_WARNING_NOT_INITIALIZED)\n
 *      -126  - Warning: busy, try later (RR_WARNING_BUSY_TRY_LATER)\n
 *      -127  - Warning (RR_WARNING)\n
 *      -229  - SRAM size incorrect (RR_ERROR_SRAM_SIZE_INCORRECT)\n
 *      -230  - SRAM program verify failed (RR_ERROR_SRAM_PROGRAM_VERIFY_FAILED)\n
 *      -231  - SRAM programming not acknowledged (RR_ERROR_SRAM_PROGRAM_NOT_ACK)\n
 *      -233  - SRAM burst write error (RR_ERROR_SRAM_BURST_WRITE_ERROR)\n
 *      -234  - SPI size incorrect (RR_ERROR_SPI_SIZE_INCORRECT)\n
 *      -235  - SPI program verify failed (RR_ERROR_SPI_PROGRAM_VERIFY_FAILED)\n
 *      -236  - SPI program not acknowledged (RR_ERROR_SPI_PROGRAM_NOT_ACK)\n
 *      -237  - SPI burst write error (RR_ERROR_SPI_BURST_WRITE_ERROR)\n
 *      -238  - SERDES microcode management not ready (RR_ERROR_MGMT_UC_NOT_READY)\n
 *      -239  - SERDES microcode not ready (RR_ERROR_BH_UC_NOT_READY)\n
 *      -240  - SERDES microcode version mismatch (RR_ERROR_BH_UC_VERSION_MISMATCH)\n
 *      -241  - SERDES microcode CRC mismatch (RR_ERROR_BH_CRC_MISMATCH)\n
 *      -242  - CR32 mismatch (RR_ERROR_CRC32_MISMATCH) or CR32 SPI mismatch (RR_ERROR_CRC32_SPI_MISMATCH)\n
 *      -243  - Firmware version mismatch (RR_ERROR_FW_VERSION_MISMATCH)\n
 *      -244  - EEPROM not ready (RR_ERROR_EEPROM_NOT_READY)\n
 *      -245  - MDIO error (RR_ERROR_MDIO)\n
 *      -246  - Diagnostics error (RR_ERROR_DIAGNOSTIC)\n
 *      -247  - Global fault (RR_ERROR_GLOBAL_FAULT)\n
 *      -248  - Feature not supported (RR_ERROR_FEATURE_NOT_SUPPORTED)\n
 *      -249  - Value out of bounds (RR_ERROR_BOUNDS)\n
 *      -250  - System unavailable (RR_ERROR_SYSTEM_UNAVAILABLE)\n
 *      -251  - Wrong input value (RR_ERROR_WRONG_INPUT_VALUE)\n
 *      -252  - Initialization error (RR_ERROR_INITIALIZATION)\n
 *      -253  - Not Initialized (RR_ERROR_NOT_INITIALIZED)\n
 *      -254  - Unknown error (RR_ERROR_UNKNOWN)\n
 *      -255  - Error (RR_ERROR)\n
 *         1  - Invalid RAM address (ERR_CODE_INVALID_RAM_ADDR) or Error (RR_ERROR)\n
 *         2  - Serdes delay (ERR_CODE_SERDES_DELAY)or Unknown error (RR_ERROR_UNKNOWN)\n
 *         3  - Polling timeout (ERR_CODE_POLLING_TIMEOUT)or Not Initialized (RR_ERROR_NOT_INITIALIZED)\n
 *         4  - Invalid pattern (ERR_CODE_CFG_PATT_INVALID_PATTERN)or Initialization error (RR_ERROR_INITIALIZATION)\n
 *         5  - Invalid pattern legth (ERR_CODE_CFG_PATT_INVALID_PATT_LENGTH) or Wrong input value (RR_ERROR_WRONG_INPUT_VALUE)\n
 *         6  - Pattern length mismatch (ERR_CODE_CFG_PATT_LEN_MISMATCH) or Wrong output value (RR_ERROR_WRONG_OUTPUT_VALUE)\n
 *         7  - Pattern length bigger than maximum length (ERR_CODE_CFG_PATT_PATTERN_BIGGER_THAN_MAXLEN) or Wrong core IP value (RR_ERROR_WRONG_CORE_IP_VALUE)\n
 *         8  - Invalid pattern hex number (ERR_CODE_CFG_PATT_INVALID_HEX) or Wrong lane index (RR_ERROR_WRONG_LANE_INDEX)\n
 *         9  - Invalid pattern binary to hex conversion (ERR_CODE_CFG_PATT_INVALID_BIN2HEX) or System unavailable (RR_ERROR_SYSTEM_UNAVAILABLE)\n
 *        10  - Invalid pattern sequence write (ERR_CODE_CFG_PATT_INVALID_SEQ_WRITE) or Firmware not ready (RR_ERROR_FIRMWARE_NOT_READY)\n
 *        11  - Invalid pattern mode selection (ERR_CODE_PATT_GEN_INVALID_MODE_SEL) or IPC handshake failed (RR_ERROR_IPC_HANDSHAKE_FAILED)\n
 *        12  - Invalid microcode length (ERR_CODE_INVALID_UCODE_LEN) or Polarity command failed (RR_ERROR_POLARITY_CMD_FAILED)\n
 *        13  - Microcode initialization not done (ERR_CODE_MICRO_INIT_NOT_DONE) or Wrong port configuration (RR_ERROR_WRONG_PORT_CONFIGURATION)\n
 *        14  - Microcode load failure (ERR_CODE_UCODE_LOAD_FAIL) or PLL not locked (RR_ERROR_PLL_NOT_LOCKED)\n
 *        15  - Microcode verification failure (ERR_CODE_UCODE_VERIFY_FAIL) or Out of bounds error (RR_ERROR_BOUNDS)\n
 *        16  - Invalid temperature Index (ERR_CODE_INVALID_TEMP_IDX) or Feature not supported (RR_ERROR_FEATURE_NOT_SUPPORTED)\n
 *        17  - Invalid PLL configuration (ERR_CODE_INVALID_PLL_CFG) or Global fault (RR_ERROR_GLOBAL_FAULT)\n
 *        18  - Invalid tx HPF (ERR_CODE_TX_HPF_INVALID) or Diagnostics error (RR_ERROR_DIAGNOSTIC)\n
 *        19  - Invalid VGA (ERR_CODE_VGA_INVALID) or MDIO Error (RR_ERROR_MDIO)\n
 *        20  - Invalid Peaking Filer (PF) value (ERR_CODE_PF_INVALID or Download failure (RR_ERROR_DOWNLOAD_FAILED))\n
 *        21  - Tx amplitude control is invalid (ERR_CODE_TX_AMP_CTRL_INVALID) or EEPROM not ready (RR_ERROR_EEPROM_NOT_READY)\n
 *        22  - Invalid event log write ($ERR_CODE_INVALID_EVENT_LOG_WRITE) or Firmware version mismatch (RR_ERROR_FW_VERSION_MISMATCH)\n
 *        23  - Invalid event log read (ERR_CODE_INVALID_EVENT_LOG_READ) or CRC32 mismatch (RR_ERROR_CRC32_MISMATCH)\n
 *        24  - Micocode command return error (ERR_CODE_UC_CMD_RETURN_ERROR) or SPI ROM CRC32 mismatch (RR_ERROR_CRC32_SPI_MISMATCH)\n
 *        25  - Data not available (ERR_CODE_DATA_NOTAVAIL) or AVS initialization timeout (RR_ERROR_AVS_INITIALIZATION_TIME_OUT)\n
 *        26  - Bad pointer or invalid input (ERR_CODE_BAD_PTR_OR_INVALID_INPUT) or AVS initialization failed (RR_ERROR_AVS_INITIALIZATION_FAILED)\n
 *        27  - Microcode not stopped (ERR_CODE_UC_NOT_STOPPED) or Command can't be handled while link training is enabled (RR_WARNING_WRONG_COMMAND_LINK_TRAINING_ENABLED) \n
 *        28  - Microcode CRC mismatch (ERR_CODE_UC_CRC_NOT_MATCH) or Client: CRC mismatch (RR_ERROR_CLIENT_CRC_MISMATCH)\n
 *        29  - Core DP not reset (ERR_CODE_CORE_DP_NOT_RESET) or Client: invalid RAM (RR_ERROR_CLIENT_INVALID_RAM_ADDR)\n
 *        30  - Lane DP not reset (ERR_CODE_LANE_DP_NOT_RESET) or Client: SERDES delay (RR_ERROR_CLIENT_SERDES_DELAY)\n
 *        31  - Exception error (ERR_CODE_EXCEPTION or Client: Polling timeout (RR_ERROR_CLIENT_POLLING_TIMEOUT)\n
 *        32  - Info table error (ERR_CODE_INFO_TABLE_ERROR) or Client: Invalid pattern configuration (RR_ERROR_CLIENT_CFG_PATT_INVALID_PATTERN))\n
 *        33  - Reference clock frequency is invalid (ERR_CODE_REFCLK_FREQUENCY_INVALID) or Client: Invalid pattern length (RR_ERROR_CLIENT_CFG_PATT_INVALID_PATT_LENGTH)\n
 *        34  - PLL divider is invalid (ERR_CODE_PLL_DIV_INVALID) or Client: pattern length mismatch (RR_ERROR_CLIENT_CFG_PATT_LEN_MISMATCH)\n
 *        35  - VCO frequency is invalid (ERR_CODE_VCO_FREQUENCY_INVALID) or Client: conigured pattern is bigger than maximum length allowed (RR_ERROR_CLIENT_CFG_PATT_PATTERN_BIGGER_THAN_MAXLEN)\n
 *        36  - Insufficient parameters (ERR_CODE_INSUFFICIENT_PARAMETERS) or Client: Invaid HEX pattern (RR_ERROR_CLIENT_CFG_PATT_INVALID_HEX)\n
 *        37  - Conflicting parameters (ERR_CODE_CONFLICTING_PARAMETERS) or Client: Invalid bin2hex pattern (RR_ERROR_CLIENT_CFG_PATT_INVALID_BIN2HEX)\n
 *        38  - Bad lane count (ERR_CODE_BAD_LANE_COUNT) or Client: invalid sequence write (RR_ERROR_CLIENT_CFG_PATT_INVALID_SEQ_WRITE)\n
 *        39  - Bad lane (ERR_CODE_BAD_LANE or Client: invalid mode selected (RR_ERROR_CLIENT_PATT_GEN_INVALID_MODE_SEL)\n
 *        40  - Microcode not reset (ERR_CODE_UC_NOT_RESET) or Client: invalid micrcode length (RR_ERROR_CLIENT_INVALID_UCODE_LEN))\n
 *        41  - FFE tap is invalid (ERR_CODE_FFE_TAP_INVALID or Client: microcode init not completed ((RR_ERROR_CLIENT_MICRO_INIT_NOT_DONE)\n
 *        42  - FFE not available (ERR_CODE_FFE_NOT_AVAILABLE) or Client: microcode load filure (RR_ERROR_CLIENT_UCODE_LOAD_FAIL))\n
 *        43  - Invalid RX PAM mode (ERR_CODE_INVALID_RX_PAM_MODE) or Client: microcode verification failed (RR_ERROR_CLIENT_UCODE_VERIFY_FAIL)\n
 *        44  - Invalid PRBS error analyzer FEC size (ERR_CODE_INVALID_PRBS_ERR_ANALYZER_FEC_SIZE) or Client: invalid temperature index (RR_ERROR_CLIENT_INVALID_TEMP_IDX)\n
 *        45  - Invalid PRBS error analyzer error threshold (ERR_CODE_INVALID_PRBS_ERR_ANALYZER_ERR_THRESH) or Client: invalid PLL configuration (RR_ERROR_CLIENT_INVALID_PLL_CFG)\n
 *        46  - Invalid PRBS error analyzer hist error threshold (ERR_CODE_INVALID_PRBS_ERR_ANALYZER_HIST_ERR_THRESH) or Client: Transmitt HPF is invalid (RR_ERROR_CLIENT_TX_HPF_INVALID)\n 
 *        47  - Pattern is invalid (ERR_CODE_CFG_PATT_INVALID_PAM4) or Client: invalid VGA (RR_ERROR_CLIENT_VGA_INVALID)\n
 *        48  - TDT pattern for HW mode is invalid (ERR_CODE_INVALID_TDT_PATTERN_FOR_HW_MODE) or Client: Invalid PF (RR_ERROR_CLIENT_PF_INVALID)\n
 *        49  - Odd pre or post tap input (ERR_CODE_ODD_PRE_OR_POST_TAP_INPUT) or  Client: invalid TX amp control (RR_ERROR_CLIENT_TX_AMP_CTRL_INVALID)\n
 *        50  - Rx PI display MSB status is 1 (ERR_CODE_RX_PI_DISP_MSB_STATUS_IS_1) or Client: invalid even log write (RR_ERROR_CLIENT_INVALID_EVENT_LOG_WRITE)\n
 *        51  - Image size is not supported (ERR_CODE_IMAGE_SIZE_NOT_SUPPORTED) or Client: invalid event log read (RR_ERROR_CLIENT_INVALID_EVENT_LOG_READ)\n
 *        52  - TDT clipped waweform (ERR_CODE_TDT_CLIPPED_WAVEFORM) or Client: microcode command return error (RR_ERROR_CLIENT_UC_CMD_RETURN_ERROR)\n
 *        53  - DB stop is not working (ERR_CODE_DBSTOP_NOT_WORKING) or Client: data not available (RR_ERROR_CLIENT_DATA_NOTAVAIL)\n
 *        54  - Microcode command polling timeout (ERR_CODE_UC_CMD_POLLING_TIMEOUT) or Client: bad pointer or invalid input (RR_ERROR_CLIENT_BAD_PTR_OR_INVALID_INPUT)\n
 *        55  - Invalid info table address (ERR_CODE_INVALID_INFO_TABLE_ADDR) or Client: microcode has not stopped (RR_ERROR_CLIENT_UC_NOT_STOPPED)\n
 *        56  - PRBS check HW timers are not expired (ERR_CODE_PRBS_CHK_HW_TIMERS_NOT_EXPIRED) or Client: microcode CRC mismatch (RR_ERROR_CLIENT_UC_CRC_NOT_MATCH)\n
 *        57  - Invalid value (ERR_CODE_INVALID_VALUE) or Client: core DP not reset (RR_ERROR_CLIENT_CORE_DP_NOT_RESET)\n
 *        58  - SERDES register access failure (ERR_CODE_SRDS_REG_ACCESS_FAIL) or Client: lane DP not reset (RR_ERROR_CLIENT_LANE_DP_NOT_RESET)\n
 *        59  - Client: exception (RR_ERROR_CLIENT_EXCEPTION)\n
 *        60  - Client: information table error (RR_ERROR_CLIENT_INFO_TABLE_ERROR)\n
 *        61  - Client: reference clock frequency invalid (RR_ERROR_CLIENT_REFCLK_FREQUENCY_INVALID)\n
 *        62  - Client: invalid PLL divider (RR_ERROR_CLIENT_PLL_DIV_INVALID)\n
 *        63  - Client: invalid VCO frequency (RR_ERROR_CLIENT_VCO_FREQUENCY_INVALID)\n
 *        64  - Client: insufficient parameters (RR_ERROR_CLIENT_INSUFFICIENT_PARAMETERS)\n
 *        65  - Client: conflicting parameters (RR_ERROR_CLIENT_CONFLICTING_PARAMETERS)\n
 *        66  - Client: bad lane count (RR_ERROR_CLIENT_BAD_LANE_COUNT)\n
 *        67  - Client: bad lane (RR_ERROR_CLIENT_BAD_LANE)\n
 *        68  - Client: microcode not present (RR_ERROR_CLIENT_UC_NOT_RESET)\n
 *        69  - Client: microcode not ready (RR_ERROR_CLIENT_UC_NOT_READY)\n
 *        70  - Client: invalid FFE tap (RR_ERROR_CLIENT_FFE_TAP_INVALID)\n
 *        71  - Client: FFE not available (RR_ERROR_CLIENT_FFE_NOT_AVAILABLE)\n
 *        72  - Client: Invalid RX PAM mode (RR_ERROR_CLIENT_INVALID_RX_PAM_MODE)\n
 *        73  - Client: invalid PRBS analyzer FEC size ((RR_ERROR_CLIENT_INVALID_PRBS_ERR_ANALYZER_FEC_SIZE)\n
 *        74  - Client: invalid PRBS error analyzer error threshold (RR_ERROR_CLIENT_INVALID_PRBS_ERR_ANALYZER_ERR_THRESH)\n
 *        75  - Client: invalid PRBS error analyzer historical error threshold (RR_ERROR_CLIENT_INVALID_PRBS_ERR_ANALYZER_HIST_ERR_THRESH)\n
 *        76  - Client: invalid PRBS analyzer no PLL lock (RR_ERROR_CLIENT_INVALID_PRBS_ERR_ANALYZER_NO_PLL_LOCK)\n
 *        77  - Client: invalid PAM4 pattern configured (RR_ERROR_CLIENT_CFG_PATT_INVALID_PAM4)\n
 *        78  - Client: invalid TDT pattern for HW mode (RR_ERROR_CLIENT_INVALID_TDT_PATTERN_FOR_HW_MODE)\n
 *        79  - Client: odd pre or post tap input (RR_ERROR_CLIENT_ODD_PRE_OR_POST_TAP_INPUT)\n
 *        80  - Client: receive PI display MSB status is 1 (RR_ERROR_CLIENT_RX_PI_DISP_MSB_STATUS_IS_1)\n
 *        81  - Client: image size not supported (RR_ERROR_CLIENT_IMAGE_SIZE_NOT_SUPPORTED)\n
 *        82  - Client: TDT clipped waveform (RR_ERROR_CLIENT_TDT_CLIPPED_WAVEFORM)\n
 *        83  - Client: DB stop not working(RR_ERROR_CLIENT_DBSTOP_NOT_WORKING)\n
 *        84  - Client: PRBS HW timers not expired (RR_ERROR_CLIENT_PRBS_CHK_HW_TIMERS_NOT_EXPIRED)\n
 *        85  - Client: invalid value (RR_ERROR_CLIENT_INVALID_VALUE)\n
 *        86  - Client: microcode command polling timeout (RR_ERROR_CLIENT_UC_CMD_POLLING_TIMEOUT)\n
 *        87  - Client: invalid info table address (RR_ERROR_CLIENT_INVALID_INFO_TABLE_ADDR)\n
 *        88  - Client: TX FIR error (RR_ERROR_CLIENT_TXFIR)\n
 *        89  - Client: DFE tap error (RR_ERROR_CLIENT_DFE_TAP)\n
 *        90  - Client: diagnostics error (RR_ERROR_CLIENT_DIAG)\n
 *        91  - Client: TDT pattern length write failed (RR_ERROR_CLIENT_TDT_PATTERN_LENGTH_WR_FAILED)\n
 *        92  - Client: API invoke error (RR_ERROR_CLIENT_API_INVOKE_ERROR)\n
 *        93  - Client: PAM mode FRC failed (RR_ERROR_CLIENT_PAM_MODE_FRC_FAILED)\n
 *        94  - SPI ROM burst error write failure (RR_ERROR_SPI_BURST_WRITE_ERROR)\n
 *        95  - SPI ROM program not acknowledged (RR_ERROR_SPI_PROGRAM_NOT_ACK)\n
 *        96  - SPI ROM programming verification failed (RR_ERROR_SPI_PROGRAM_VERIFY_FAILED)\n
 *        97  - SPI ROM size is incorrect (RR_ERROR_SPI_SIZE_INCORRECT)\n
 *        98  - SRAM burst error write failure (RR_ERROR_SRAM_BURST_WRITE_ERROR)\n
 *        99  - SRAM program not acknowledged (RR_ERROR_SRAM_PROGRAM_NOT_ACK)\n
 *       100  - SRAM programming verification failed (RR_ERROR_SRAM_PROGRAM_VERIFY_FAILED)\n
 *       101  - SRAM size is incorrect (RR_ERROR_SRAM_SIZE_INCORRECT)\n
 *       102  - Microcode not ready (RR_ERROR_MGMT_UC_NOT_READY)\n
 *       103  - EPDM archived data size exceeded (RR_ERROR_EPDM_ARCHIVED_DATA_SIZE_EXCEEDED)\n
 *       104  - Invalid fec term set by MCAPI (RR_ERROR_INVALID_FEC_TERM) \n
 *       105  - Last error (RR_LAST_ERROR)\n
 *       106  - Warning (RR_WARNING)\n
 *       107  - Warning: Busy, try later (RR_WARNING_BUSY_TRY_LATER)\n
 *       108  - Warning: not initialized (RR_WARNING_NOT_INITIALIZED)\n
 *       109  - Warning: initialization (RR_WARNING_INITIALIZATION)\n
 *       110  - Warning: wrong input value (RR_WARNING_WRONG_INPUT_VALUE)\n
 *       111  - Warning: system unavailable (RR_WARNING_SYSTEM_UNAVAILABLE)\n
 *       112  - Warning: bounds exceeded (RR_WARNING_BOUNDS) or 256  - Tx FIR error (ERR_CODE_TXFIR    (1 << 8))\n
 *       113  - Warning: not compatible with current PLL setting (RR_WARNING_NOT_COMPATIBLE_WITH_CURRENT_PLL_SETTING)\n
 *       114  - Warning: AN cannot be enabled if AN master lane is not configured. (RR_WARNING_AN_MASTER_LANE_NOT_CONFIGURED)\n
 *       115  - Last warning (RR_LAST_WARNING)\n
 *       512  - DFE tap error (ERR_CODE_DFE_TAP  (2 << 8))\n
 *       768  - Diagnostics error (ERR_CODE_DIAG    (3 << 8))\n
 *       255  - TD pattern length write failed (ERR_TDT_PATTERN_LENGTH_WR_FAILED)\n
 *       257  - Tx FIR pre value is invalid (ERR_CODE_TXFIR_PRE_INVALID)\n
 *       258  - Tx FIR main is invalid (ERR_CODE_TXFIR_MAIN_INVALID)\n
 *       259  - Tx FIR post1 value is invalid (ERR_CODE_TXFIR_POST1_INVALID)\n
 *       260  - Tx FIR post2 value is invalid (ERR_CODE_TXFIR_POST2_INVALID)\n
 *       272  - Tx FIR post3 value is invalid (ERR_CODE_TXFIR_POST3_INVALID)\n
 *       288  - TX FIR V2 limit reached (ERR_CODE_TXFIR_V2_LIMIT)\n
 *       320  - TX FIR sum limit reached (ERR_CODE_TXFIR_SUM_LIMIT )\n
 *       384  - TX FIR pre, post1, and sum limit reached (ERR_CODE_TXFIR_PRE_POST1_SUM_LIMIT)\n
 *       513  - DFE1 is invalid (ERR_CODE_DFE1_INVALID)\n
 *       514  - DFE2 is invalid (ERR_CODE_DFE2_INVALID)\n
 *       516  - DFE2 is invalid (ERR_CODE_DFE3_INVALID)\n
 *       520  - DFE4 is invalid (ERR_CODE_DFE4_INVALID)\n
 *       528  - DFE5 is invalid (ERR_CODE_DFE5_INVALID)\n
 *       544  - DFE tap index is invalid (ERR_CODE_DFE_TAP_IDX_INVALID)\n
 *       769  - Timeout (ERR_CODE_DIAG_TIMEOUT)\n
 *       770  - Invalid status return (ERR_CODE_DIAG_INVALID_STATUS_RETURN)\n
 *       771  - Not completed (ERR_CODE_DIAG_SCAN_NOT_COMPLETE)\n
 *       772  - Timestamp failure (ERR_CODE_DIAG_TIMESTAMP_FAIL)\n
 *       773  - No PMD lock (ERR_CODE_DIAG_SCAN_NO_PMD_LOCK)\n
 * 
 *     \note This is a superset of all error codes at the top layer and not all APIs support all error codes.\n
*/

class bcm_plp_error_codes{};

/*! \brief Static configurations
 *
 *  This API initializes the software database with static configurations
 *  specified by the user for the specified PHY ID. Static configurations
 *  are one time configurations. User needs to call this API before
 *  calling bcm_plp_init. But user can still skip calling this function,
 *  in which case the default configurations are applied to the device.
 *
 *  @param chip_name          String representing the chip family name
 *  @param phy_info           Structure for phy access information
 *  @param bcm_static_config  Static configuration structure
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_static_config_set(char* chip_name, bcm_plp_access_t phy_info, void* bcm_static_config);

/*! \brief Static configurations
 *
 *  This API retrieves static configurations from software database
 *  for the PHY ID specified by the user.
 *  If no configurations specified by user through bcm_plp_static_config_set,
 *      this API returns default configurations.
 *
 *  @param chip_name          String representing the chip family name
 *  @param phy_info           Structure for phy access information
 *  @param bcm_static_config  Static configuration structure
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_static_config_get(char* chip_name, bcm_plp_access_t phy_info, void* bcm_static_config);

/*! \brief Initialize PHY
 *
 *  This API initializes the specified PHY-ID by creating software database and
 *  downloading firmware for the specified PHY-ID, This API needs to be called for each PHY-ID.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info              Structure for phy access information
 *  @param read                  User defined Function pointer for reading register.
 *  @param write                 User defined Function pointer for writing register.
 *  @param firmware_load_method  Represents Firmware download method to be followed
 *                               during initialization.
 *                               0 - Do not download  FW
 *                               1 - FW download through MDIO
 *                               2 - Load FW by a given function. This is for future use
 *                               3 - Load FW through MDIO and flash it on to EEPROM
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_init(char* chip_name, bcm_plp_access_t phy_info,
             int (*read)(void* user_acc, unsigned int core_addr, unsigned int reg_addr, unsigned int* val), 
             int (*write)(void* user_acc, unsigned int core_addr, unsigned int reg_addr, unsigned int val), 
             bcm_pm_firmware_load_method_t firmware_load_method);

/*! \brief Cleanup the PHY
 *
 *  This API cleans up the allocated SW database and invalidates the given PHY-ID.
 *  If chip supports MAC, bcm_plp_mac_cleanup should be called before cleaning up the PHY. 
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_cleanup(char* chip_name, bcm_plp_access_t phy_info);

/*! \brief Retrives the link status.
 *
 *  This API retrives link status of the specified PHY. If PHY supports PCS it will
 *  return PCS live link status, if not PMD link status will be returned.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information
 *  @param link_status     [OUT] Retrives PMD/PCS link status
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_link_status_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int *link_status);

/*! \brief Mode Configuration
 *
 *  This API configures speed, interface, reference clock and auxilary modes on the specified PHY-id.
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information
 *  @param speed           Represents datarate of a port(mentioned through lane_map) in PHY in Mbps
 *                         eg: speed = 40000 for 40G
 *  @param if_type         Represents electrical interface type of the PHY. For supported interface types see bcm_pm_interface_t in epdm_bcm_common_defines.h \n
 *
 *  @param ref_clk         Represents reference clock of the PHY. For supported reference clock types see bcm_pm_ref_clk_t in epdm_bcm_common_defines.h\n
 *
 *  @param interface_mode  Represents interface mode of the PHY. For supported interface modes see bcm_plp_pm_interface_mode_t and bcm_plp_interface_mode_t in epdm_bcm_common_defines.h\n
 *
 *                         Interface mode can be set by user in three ways.
 *                         i) Basic mode support for the software backward compatibility usig bcm_plp_pm_interface_mode_t
 *                             0 - bcm_pm_Interface_mode_IEEE\n
 *                             1 - bcm_pm_Interface_mode_HIGIG \n
 *                             2 - bcm_pm_Interface_mode_OTN \n
 *                             11 - bcm_pm_Interface_mode_proprietary \n
 *
 *
 *                         ii) Basic and enhanced mode support using bcm_plp_interface_mode_t
 *                             0x100000 - bcmplpInterfaceModeIEEE\n
 *                             0x10     - bcmplpInterfaceModeHIGIG\n
 *                             0x20     - bcmplpInterfaceModeOS2\n
 *                             0x40     - bcmplpInterfaceModeSCR\n
 *                             0x80     - bcmplpInterfaceModeHALFDUPLEX\n
 *                             0x100    - bcmplpInterfaceModeFIBER\n
 *                             0x200    - bcmplpInterfaceModeTRIPLECORE\n
 *                             0x400    - bcmplpInterfaceModeTC343\n
 *                             0x800    - bcmplpInterfaceModeTC442\n
 *                             0x1000   - bcmplpInterfaceModeTC244\n
 *                             0x2000   - bcmplpInterfaceModeBACKPLANE\n
 *                             0x4000   - bcmplpInterfaceModeCOPPER\n
 *                             0x8000   - bcmplpInterfaceModeOTN\n
 *                             0x10000  - bcmplpInterfaceModeSIMPLEX\n
 *                             0x20000  - bcmplpInterfaceModeUNRELIABLELOS\n
 *
 *                         iii) 10GBase-T PHY support
 *                             0x00 - USXGMII disabled
 *                             0x01 - USXGMII Single  mode
 *                             0x02 - USXGMII Dual    mode
 *                             0x04 - USXGMII Quad    mode
 *                             0x08 - USXGMII Octal   mode
 *                             0x10 - USXGMII AutoNeg mode
 *
 *                         Method i) is for legacy users. Method ii) is for others.
 *
 *  @param device_aux_modes Structure that contains chip specific mode information such as pass-through or gear box\n
 *                          For details see epdm_bcm_common_defines.h \n
 *
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_mode_config_set(char* chip_name, bcm_plp_access_t phy_info, int speed, int if_type,
                            int ref_clk, int interface_mode, void* device_aux_modes);

/*! \brief Retrive the configured mode.
 *
 *  This API retrives speed, interface, refclock and auxilary mode of specified PHY-id.
 *
 *  @param chip_name        String representing the chip family name
 *  @param phy_info         Structure for phy access information\n
 *  @param speed            [OUT] Represents datarate of the PHY \n
 *  @param if_type          [OUT] Represents interface of the PHY, interface are as follows,\n
 *  @param ref_clk          [OUT] Represents reference clock of the PHY \n
 *  @param interface_mode   [OUT] Represents interface mode of the PHY\n
 *
 *                          i) Basic and enhanced mode support using bcm_plp_interface_mode_t
 *                             0x100000 - bcmplpInterfaceModeIEEE\n
 *                             0x10     - bcmplpInterfaceModeHIGIG\n
 *                             0x20     - bcmplpInterfaceModeOS2\n
 *                             0x40     - bcmplpInterfaceModeSCR\n
 *                             0x80     - bcmplpInterfaceModeHALFDUPLEX\n
 *                             0x100    - bcmplpInterfaceModeFIBER\n
 *                             0x200    - bcmplpInterfaceModeTRIPLECORE\n
 *                             0x400    - bcmplpInterfaceModeTC343\n
 *                             0x800    - bcmplpInterfaceModeTC442\n
 *                             0x1000   - bcmplpInterfaceModeTC244\n
 *                             0x2000   - bcmplpInterfaceModeBACKPLANE\n
 *                             0x4000   - bcmplpInterfaceModeCOPPER\n
 *                             0x8000   - bcmplpInterfaceModeOTN\n
 *                             0x10000  - bcmplpInterfaceModeSIMPLEX\n
 *                             0x20000  - bcmplpInterfaceModeUNRELIABLELOS\n
 *
 *                          ii) 10GBase-T PHY support
 *                             0x00 - USXGMII disabled
 *                             0x01 - USXGMII Single  mode
 *                             0x02 - USXGMII Dual    mode
 *                             0x04 - USXGMII Quad    mode
 *                             0x08 - USXGMII Octal   mode
 *  @param device_aux_modes [OUT] Structure that contains chip specific mode information such as pass-through or gear box\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_mode_config_get(char* chip_name, bcm_plp_access_t phy_info, int *speed, 
                            int *if_type, int *ref_clk, int *interface_mode,
                            void *device_aux_modes);

/*! \brief Driver SW version.
 *
 *  This API is used to retrive driver SW version
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Represents PHY access \n
 *  @param phy_chip_name   [OUT] Retrives phy chip name
 *  @param major_ver       [OUT] Retrives major version number
 *  @param minor_ver       [OUT] Retrives minor version number
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_driver_version_get(char* chip_name, bcm_plp_access_t phy_info, char *phy_chip_name, unsigned short *major_ver, unsigned short *minor_ver);

/*! \brief PRBS configuration.
 *
 *  This API configures PRBS and enable/disable generator(TX) and checker(Rx) for PRBS operation.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param tx_rx           Represents Transmit, receive or both\n
 *                         0 = Both transmit and receive PRBS \n 1 = Receive side PRBS\n 2 = Transmit side PRBS
 *  @param poly            Represents PRBS polynomial type \n
 *                         0 = PRBS polynomial 7 \n
 *                         1 = PRBS polynomial 9 \n
 *                         2 = PRBS polynomial 11\n
 *                         3 = PRBS polynomial 15\n
 *                         4 = PRBS polynomial 23\n
 *                         5 = PRBS polynomial 31\n
 *                         6 = PRBS polynomial 58\n
 *                         7 = PRBS polynomial 49\n
 *                         8 = PRBS polynomial 10\n
 *                         9 = PRBS polynomial 20\n
 *                         10 = PRBS polynomial 13
 *  @param invert          Represents PRBS inversion \n
 *                         1 = Set invert,\n 0 = reset invert
 *  @param loopback        Reserved for future use only
 *  @param ena_dis         Represents PRBS Enable/Disable\n
 *                         1 - Enable PRBS\n
 *                         0 - Disable PRBS
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_prbs_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int tx_rx, 
                     unsigned int poly, unsigned int invert,
                     unsigned int loopback, unsigned int ena_dis);

/*! \brief PRBS configuration get.
 *
 *  This API retives the configured TX/RX PRBS.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param tx_rx           Represents Transmit, receive or both\n
 *                         0 = Both transmit and receive PRBS \n 1 = Receive side PRBS\n 2 = Transmit side PRBS
 *  @param poly            [OUT] Represents PRBS polynomial type \n
 *                         0 = polynomial 7 \n
 *                         1 = polynomial 9 \n
 *                         2 = polynomial 11\n
 *                         3 = polynomial 15\n
 *                         4 = polynomial 23\n
 *                         5 = polynomial 31\n
 *                         6 = polynomial 58\n
 *                         7 = polynomial 49\n
 *                         8 = polynomial 10\n
 *                         9 = polynomial 20\n
 *                         10 = polynomial 13
 *  @param invert          [OUT] Represents PRBS inversion \n
 *                         1 = Invert got enable \n 0 = Invert got not enable
 *  @param loopback        Reserved for future use only
 *  @param ena_dis         [OUT] Represents PRBS Enable/Disable \n
 *                         1 - Enable PRBS \n
 *                         0 - Disable PRBS
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_prbs_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int tx_rx,
                     unsigned int *poly, unsigned int *invert,
                     unsigned int *loopback, unsigned int *ena_dis);

/*! \brief Dump PRBS Status.
 *
 *  This API dump PRBS Checker(RX) Status.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param time            Represents delay between the PRBS RX status read's
 *                         i.e. Read Rx STATUS;wait till 'time' expires; Re-read Rx status
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_prbs_rx_stat(char* chip_name, bcm_plp_access_t phy_info, unsigned int time);

/*! \brief Clear PRBS
 *
 *  This API disable PRBS Generator(TX) / Checker(Rx) .
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param tx_rx           Represents Tx/Rx PRBS\n
 *                         1 = Receive side PRBS \n 2 = Transmit side PRBS\n
 *                         0 = Both Tranmit and Receive side
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_prbs_clear(char* chip_name, bcm_plp_access_t phy_info, unsigned int tx_rx);

/*! \brief Get PRBS configuration.
 *
 *  This API used to retrieve TX/RX PRBS configurations for the specified lane
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param tx_rx           Represents Tx/Rx PRBS\n
 *                         1 = Receive side PRBS \n 2 = Transmit side PRBS\n
 *                         0 = Both Tranmit and Receive side
 *  @param poly            [OUT] Represents PRBS polynomial type\n
 *                         0 = polynomial 7\n
 *                         1 = polynomial 9\n
 *                         2 = polynomial 11\n
 *                         3 = polynomial 15\n
 *                         4 = polynomial 23\n
 *                         5 = polynomial 31\n
 *                         6 = polynomial 58\n
 *                         7 = polynomial 49\n
 *                         8 = polynomial 10\n
 *                         9 = polynomial 20\n
 *                         10 = polynomial 13
 *
 *  @param invert          [OUT] Represents PRBS inversion\n
 *                         1 = invert\n 0 = no inversion \n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_prbs_config_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int tx_rx,
                            unsigned int *poly, unsigned int *invert);

/*! \brief Get PRBS Status.
 *
 *  This API retrives Rx checker status of the specified lane. It
 *  also provide lock lost and error count.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param prbs_lock       [OUT] Represents whether PRBS is currently locked
 *  @param prbs_lock_loss  [OUT] Represents PRBS was unlocked since last call
 *  @param error_count     [OUT] Represents PRBS errors count
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_prbs_status_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int *prbs_lock,
                            unsigned int *prbs_lock_loss, unsigned int *error_count);

/*! \brief Register Write
 *
 *  This API is used to perform register write.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param devaddr         List of device addresses for applicable PHYs:\n
 *                          0  - Reserved\n
 *                          1  - PMA/PMD\n
 *                          2  - WIS\n
 *                          3  - PCS\n
 *                          4  - PHY XS\n
 *                          5  - DTE XS\n
 *                          7  - AN\n
 *                          30 - Vendor specific\n
 *  @param regaddr         Register address of the device
 *  @param data            Value to be written to Register
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_reg_value_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int devaddr,
                          unsigned int regaddr, unsigned int data);

/*! \brief Register Read
 *
 *  This API is used to read the specified register address.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param devaddr         List of device addresses for applicable PHYs:\n
 *                          0  - Reserved\n
 *                          1  - PMA/PMD\n
 *                          2  - WIS\n
 *                          3  - PCS\n
 *                          4  - PHY XS\n
 *                          5  - DTE XS\n
 *                          7  - AN\n
 *                          30 - Vendor specific\n
 *  @param regaddr         Register address to read
 *  @param data            [OUT] Value of the specified register
 *
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_reg_value_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int devaddr,
                          unsigned int regaddr, unsigned int *data);

/*! \brief Polarity set
 *
 *  This API is used to set the polarity of the specified lane or lanes depending on PHY family.  See details in corresponding PHY family user guide.\n
 *
 *  @param chip_name       String representing the chip family name\n
 *  @param phy_info        Structure for phy access information\n
 *  @param tx_pol          Tx Polarity\n
 *                             0 - no inversion\n
 *                             1 - invert polarity\n
 *  @param rx_pol          Rx Polarity\n
 *                             0 - no inversion\n
 *                             1 - invert polarity\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.\n
 */
int bcm_plp_polarity_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int tx_pol,
                         unsigned int rx_pol);

/*! \brief Polarity get
 *
 *  This API is used to get the polarity of a specified lane or lanes depending on PHY family.  See details in corresponding PHY family user
 guide.\n
 *
 *  @param chip_name       String representing the chip family name\n
 *  @param phy_info        Structure for phy access information\n
 *  @param tx_pol          [OUT] Tx polarity\n
 *                                 0 - no inversion on the specified lane\n
 *                                 1 - Represents lane polarity inverted\n
 *  @param rx_pol          [OUT] Rx Polarity \n
 *                                 0 - no inversion on the specified lane\n
 *                                 1 - lane polarity inverted\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.\n
 */
int bcm_plp_polarity_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int *tx_pol,
                         unsigned int *rx_pol);

/*! \brief Get RX PMD lock
 *
 *  This API is used to get RX PMD live lock status
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param rx_pmd_lock     [OUT]Status of Rx PMD, When lane map is multicast,
 *                         rx_pmd_lock consists 'AND' of all the lane status.
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_rx_pmd_lock_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int* rx_pmd_lock);

/*! \brief Chip revision ID
 *
 *  This API is used to retrieve revision id of the specified PHY
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param rev_id          [OUT] Chip Revision ID
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_rev_id(char* chip_name, bcm_plp_access_t phy_info, unsigned int* rev_id);

/*! \brief Loopback set
 *
 *  This API is used to set the Remote or Digital loopback
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param lb_mode         Represents loopback mode.  See bcm_plp_loopback_mode_t for further usage info\n
 *                         1 - Digital PMD loopback
 *                         2 - Remote PMD loopback \n
 *                         3 - Analog internal loopback \n
 *  @param enable          Represents Enable/Disable\n
 *                         0 - disable\n
 *                         1 - enable
 *
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_loopback_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int lb_mode,
                         unsigned int enable);

/*! \brief Loopback get
 *
 *  This API is used to get the status of specified loopback whether or not enabled
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param lb_mode         Represents loopback mode.  See bcm_plp_loopback_mode_t for further usage info\n
 *                         1 - Digital PMD loopback
 *                         2 - Remote PMD loopback \n
 *                         3 - Analog internal loopback \n
 *  @param enable          [OUT] Represents whether specified loopback is enabled or not.\n
 *                         0 - Loopback disabled\n
 *                         1 - Loopback enabled
 *
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_loopback_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int lb_mode,
                         unsigned int *enable);

/*! \brief Set Tx analog values
 *
 *  This API is used to set Transmitter pre, main, post, post2 and post3 taps.
 *  It also sets Tx current.
 *
 * @param phy_info        Represents PHY access
 * @param tx              <pre>Transmitter analog parameter
 *                          pre       Pre tap value
 *                          main      Main tap value
 *                          post      Post tap value
 *                          post2     Post2 tap value
 *                          post3     Post3 tap value
 *                          amp       Current value
 *                          tx_hpf    TX_HPF value (10GBase-T only)
 *                          serdes_speed   Speed of SerDes (10GBase-T only)</pre>
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_tx_set(bcm_plp_access_t phy_info,  bcm_plp_tx_t* tx);

/*! \brief Get Tx analog values
 *
 *  This API is used to get Transmitter pre, main, post, post2 and post3 taps.
 *  It also gets Tx current.
 *
 *  @param phy_info        Represents PHY access
 *  @param tx              <pre>[OUT]   Transmitter analog parameter
 *                          pre       Pre tap value
 *                          main      Main tap value
 *                          post      Post tap value
 *                          post2     Post2 tap value
 *                          post3     Post3 tap value
 *                          amp       Current value
 *                          tx_hpf    TX_HPF value (10GBase-T only)
 *                          serdes_speed   Speed of SerDes (10GBase-T only)</pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_tx_get(bcm_plp_access_t phy_info,  bcm_plp_tx_t* tx);

/*! \brief Set PAM4 Tx analog values
 *
 *  This API is used to set Transmitter pre, main, post, post2 and post3 taps.
 *  It also set Tx current.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param tx              <pre>Transmitter analog parameter\n
 *                          pre       Pre tap value \n
 *                          main      Main tap value\n
 *                          post      Post tap value\n
 *                          post2     Post2 tap value\n
 *                          post3     Post3 tap value\n
 *                          amp       current value\n
 *                          drivermode drivermode value\n
 *                          pre2      Pre2 tap value \n
 *                          serdes_tx_tap_mode Serdes tx tap mode.\n
 *                          tx_precode Independent mode, TX PRECODE option \n
 *                          pre3      Pre3tap value \n
 *                          tx_symbol_swap    Tx symbol swap for PAM4 mode: 0- No swap  1- Swap \n
 *                          tx_graycode       Tx gray code enable for PAM4 mode: 0- Disable; 1- Enable \n
 *                          bcm_plp_serdes_tx_tap_mode_t  This enum is applicable only for PAM4 Supported chips \n
 *                               bcmplpTapModeNRZ_LP_3TAP    This mode configures pre, main and post taps \n
 *                               bcmplpTapModeNRZ_6TAP       This mode configures pre2, pre, main, post, post2 and post3 taps \n
 *                               bcmplpTapModePAM4_LP_3TAP   This mode configures pre, main and post taps \n
 *                               bcmplpTapModePAM4_6TAP      This mode configures pre, main and post taps \n
 *                          bcm_plp_indep_tx_precode_t  This enum is applicable only for DSP SerDes \n
 *                              bcmplpIndepTxPrecodeDefault Chip default \n
 *                              bcmplpIndepTxPrecodeOff     Disable the Independent mode, TX PRECODE option \n
 *                              bcmplpIndepTxPrecodeOn      Enable the Independent mode, TX PRECODE option \n</pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_pam4_tx_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pam4_tx_t* tx);

/*! \brief Get pam4 Tx analog values
 *
 *  This API is used to get Transmitter pre, main, post, post2 and post3 taps.
 *  It also get Tx current.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param tx               <pre>Transmitter analog parameter
 *                          [OUT]pre       Pre tap value \n
 *                          [OUT]main      Main tap value\n
 *                          [OUT]post      Post tap value\n
 *                          [OUT]post2     Post2 tap value\n
 *                          [OUT]post3     Post3 tap value\n
 *                          [OUT]amp       current value\n 
 *                          [OUT]drivermode drivermode value\n
 *                          [OUT]pre2      Pre2 tap value \n
 *                          [IN/OUT] serdes_tx_tap_mode  Serdes tx tap mode which provides correct\n
 *                                   tap mode in case input is different from chip configured mode.\n
 *                          [OUT]tx_precode Independent mode, TX PRECODE option \n
 *                          [OUT]pre3                    Pre3tap value \n
 *                          [OUT]tx_symbol_swap          Tx symbol swap for PAM4 mode: 0- No swap  1- Swap \n
 *                          [OUT]tx_graycode             Tx gray code enable for PAM4 mode: 0- Disable; 1- Enable \n
 *                          bcm_plp_serdes_tx_tap_mode_t  This enum is applicable only for PAM4 Supported Chips \n
 *                               bcmplpTapModeNRZ_LP_3TAP    This mode configures the pre, main and post taps \n
 *                               bcmplpTapModeNRZ_6TAP       This mode configures the pre2, pre, main, post, post2 and post3 taps \n
 *                               bcmplpTapModePAM4_LP_3TAP   This mode configures the pre, main and post taps \n
 *                               bcmplpTapModePAM4_6TAP      This mode configures the pre, main and post taps \n
 *                         bcm_plp_indep_tx_precode_t  This enum is applicable only for DSP SerDes \n
 *                               bcmplpIndepTxPrecodeDefault Chip default \n
 *                               bcmplpIndepTxPrecodeOff     Disable the Independent mode, TX PRECODE option \n
 *                               bcmplpIndepTxPrecodeOn      Enable the Independent mode, TX PRECODE option \n</pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_pam4_tx_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pam4_tx_t* tx);

/*! \brief Set Rx analog values
 *
 *  This API is used to set value of the receiver analog parameters
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param rx              <pre>Receiver analog parameter\n
 *                         vga->enable               vga->value will be programmed only if enable is set
 *                         0 - disable; 1 - enable\n
 *                         vga->value                Value to be set to vga\n
 *                         num_of_dfe_taps           Number of DFE to program \n
 *                         dfe[i]->enable            This needs to be set for programming dfe[i]->value
 *                         0 - disable; 1 - enable\n
 *                         dfe[i]->value             value to set to DFE[i]\n
 *                         peaking_filter->enable    This has to be set for programming peaking_filter->value
 *                         0 - disable; 1 - enable\n
 *                         peaking_filter->value    value to be programmed to peaking_filter\n
 *                         low_freq_peaking_filter->enable This needs to be set for programming low_freq_peaking_filter->value
 *                         0 - disable; 1 - enable\n
 *                         low_freq_peaking_filter->value   Value to be set for low_freq_peaking_filter  \n
 *                         high_freq_peaking_filter->enable This needs to be set for programming high_freq_peaking_filter->value
 *                         0 - disable; 1 - enable\n
 *                         high_freq_peaking_filter->value   Value to be set for high_freq_peaking_filter  \n
 *                         ffe1->enable This needs to be set for programming ffe1->value.
 *                         0 - disable; 1 - enable\n
 *                         ffe1->value   Value to be set for Feed Forward Equalization1  \n
 *                         ffe2->enable This needs to be set for programming ffe2->value.
 *                         0 - disable; 1 - enable\n
 *                         ffe2->value   Value to be set for Feed Forward Equalization2  \n
 *                         0 - disable; 1 - enable\n
 *                         kp_sweep->enable This needs to be set for programming kp_sweep->value.
 *                         0 - disable; 1 - enable\n
 *                         kp_sweep->value  Eanble PAM4 KP sweep for Copper and PAM4 mode\n
 *                         0 - disable; 1 - enable\n
 *                         fga->enable      fga->value will be programmed only if enable is set
 *                         0 - disable; 1 - enable\n
 *                         fga->value       Value to be set for Fixed Gain Amplifier\n
 *                         rx_symbol_swap   Rx symbol swap for PAM4 mode: 0- No swap  1- Swap \n
 *                         rx_graycode      Rx gray code enable for PAM4 mode: 0- Disable; 1- Enable \n</pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_rx_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_rx_t* rx);

/*! \brief Get Rx analog values
 *
 *  This API is used to get value of the receiver analog parameters
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Represents PHY access\n
 *  @param rx              <pre>Receiver analog parameter\n
 *                          vga->enable               vga->value will be programmed only if enable is set
 *                          0 - disable; 1 - enable\n
 *                          vga->value                Value to be set to vga\n
 *                          num_of_dfe_taps           Number of DFE to program \n
 *                          dfe[i]->enable            This needs to be set for programming dfe[i]->value
 *                          0 - disable; 1 - enable\n
 *                          dfe[i]->value             value to set to DFE[i]\n
 *                          peaking_filter->enable    This has to be set for programming peaking_filter->value
 *                          0 - disable; 1 - enable\n
 *                          peaking_filter->value    value to be programmed to peaking_filter\n
 *                          low_freq_peaking_filter->enable This needs to be set for programming low_freq_peaking_filter->value
 *                          0 - disable; 1 - enable\n
 *                          low_freq_peaking_filter->value   Value to be set for low_freq_peaking_filter  \n
 *                          high_freq_peaking_filter->enable This needs to be set for programming high_freq_peaking_filter->value
 *                          0 - disable; 1 - enable\n
 *                          high_freq_peaking_filter->value   Value to be set for high_freq_peaking_filter  \n
 *                          ffe1->enable This needs to be set for programming ffe1->value.
 *                          0 - disable; 1 - enable\n
 *                          ffe1->value   Value to be set for Feed Forward Equalization1  \n
 *                          ffe2->enable This needs to be set for programming ffe2->value.
 *                          0 - disable; 1 - enable\n
 *                          ffe2->value   Value to be set for Feed Forward Equalization2  \n
 *                          kp_sweep->enable This needs to be set for programming kp_sweep->value.
 *                          0 - disable; 1 - enable\n
 *                          kp_sweep->value  Eanble PAM4 KP sweep for Copper and PAM4 mode\n
 *                          0 - disable; 1 - enable\n
 *                          fga->enable
 *                          0 - disable; 1 - enable\n
 *                          fga->value       value programmed in Fixed Gain Amplifier\n
 *                          rx_symbol_swap   Rx symbol swap for PAM4 mode: 0- No swap  1- Swap \n
 *                          rx_graycode      Rx gray code enable for PAM4 mode: 0- Disable; 1- Enable \n</pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_rx_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_rx_t* rx);

/*! \brief Chip Reset
 *
 *  This API is used to do Hard/Soft reset on the specified PHY.
 *  Hard reset erases firmware along with the contents of PHY registers.
 *  Soft reset preserves firmware and erases the contents of PHY registers.
 *
 *  @param chip_name     String representing the chip family name
 *  @param phy_info      Structure for phy access information\n
 *  @param reset_mode    Reset modes\n
 *                        0 - Hard reset\n
 *                        1 - Soft reset
 *  @param reset_val     Reserved for future use
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_reset_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int reset_mode,
                      unsigned int reset_val);

/*! \brief AFE Datapath Reset
 *
 *  This API is used to reset Tx/Rx Datapath. Perlane datapath also supported.
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Structure for phy access information\n
 *  @param reset          TX/RX Reset direction,
 *                         0 - In\n
 *                         1 - Out\n
 *                         2 - In Out (toggle)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_phy_lane_reset_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pm_phy_reset_t* reset);

/*! \brief Datapath Reset get
 *
 *  This API is used to get the reset that are programmmed using bcm_plp_phy_lane_reset_set
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param reset           [OUT] TX/RX Reset direction\n
 *                         0 - In\n
 *                         1 - Out\n
 *                         2 - In Out (toggle)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_phy_lane_reset_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pm_phy_reset_t* reset);

/*! \brief Lane control set
 *
 *  This API is used to perform Tx datapath reset/Traffic disable/Squelch for a specified lane and
 *  for a specified interface side. (system or line side)
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param tx_control      Represents Tx lane control structure \n
 *                         0 - Traffic disable  \n
 *                         1 - Traffic enable \n
 *                         2 - Tx Datapath reset\n
 *                         3 - Tx Squelch on\n
 *                         4 - Tx Squelch off\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_tx_lane_control_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pm_phy_tx_lane_control_t tx_control);

/*! \brief Rx Lane control set
 *
 *  This API is used to perform Rx datapath reset /Traffic disable/Squelch for a specified lane and
 *  for a specified interface side. (system or line side)
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param rx_control      Represents Rx lane control struct\n
 *                         0 - Rx datapath reset \n
 *                         1 - Rx squelch on\n
 *                         2 - Rx squelch off
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_rx_lane_control_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pm_phy_rx_lane_control_t rx_control);

/*! \brief Lane control get
 *
 *  This API is used to get the Tx datapath reset /Traffic disable/Squelch for a specified lane and
 *  for a specified interface side. (system or line side)
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
  * @param tx_control      [OUT]Represet Tx lane control structure\n
 *                         0 - Traffic disable\n
 *                         1 - Traffic enable\n
 *                         2 - Tx Datapath reset\n
 *                         3 - Tx Squelch on\n
 *                         4 - Tx Squelch off
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_tx_lane_control_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pm_phy_tx_lane_control_t *tx_control);

/*! \brief Rx Lane control set
 *
 *  This API is used to perform Rx datapath reset /Traffic disable/Squelch for a specified lane and
 *  for a specified interface side. (system or line side)
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param rx_control      [OUT]Represents Rx lane control struct\n
 *                         0 - Rx datapath reset\n
 *                         1 - Rx squelch on\n
 *                         2 - Rx squelch off
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_rx_lane_control_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pm_phy_rx_lane_control_t *rx_control);

/*! \brief Perform cross switch map
 *
 *  This API is used to perform cross switch mapping between the specified source and destination lane
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param tx_source_array Represents Tx lane of specified side to be mapped to Rx of the other side
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_lane_cross_switch_map_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int* tx_source_array);

/*! \brief Get cross switch map
 *
 *  This API is used to retrieve lane number to which the specified lane is mapped.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param mapped_to       Represents Tx lane of specified side to be mapped to Rx of the other side
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_lane_cross_switch_map_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int *mapped_to);

/*! \brief Perform Force Tx Training
 *
 *  This API is used enable or disable force tx training for a specified interface side (system or line side)
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info       Represents PHY access\n
 *  @param enable          Enable/Disable link training\n
 *                         0 - disable \n
 *                         1 - enable  \n
 *                         Please see chip specific user guide for enable field usage\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_force_tx_training_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int enable);

/*! \brief Force Tx training get
 *
 *  This API is used to get force Tx Training enable status for a specified interface side.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param enable         [OUT] Represents Tx training enable status\n
 *                         0 - disable \n
 *                         1 - enable  \n
 *                         Please see chip specific user guide for enable field usage\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_force_tx_training_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int *enable);

/*! \brief Force Tx training status get
 *
 *  This API is used to get force Tx Training status for a specified interface side.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param enabled         [OUT] Represents Tx training enabled status\n
 *                         0 - disabled \n
 *                         1 - enabled
 *  @param training_failure [OUT] Represents Tx training status\n
 *                          0 - no failure detected\n
 *                          1 - failure detected
 *                          Note: For chips supporting PAM4, Training failure represents,\n
 *                          0 - No Error\n
 *                          1 - Frame lock error\n
 *                          2 - SNR lower then threshold \n
 *                          3 - Link training timeout\n
 *  @param trained         [OUT] Represents Rx status\n
 *                         0 - receiver not trained\n
 *                         1 - receiver trained
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_force_tx_training_status_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int *enabled,
                                         unsigned int *training_failure, unsigned int *trained);

/*! \brief BASE-T Auto Negotiation Ability set 
 *
 *  This API is used to set BASE-T Auto Negotiation ability
 *  @param chip_name                String representing the chip family name
 *  @param phy_info                 Represents PHY access
 *  @param ability                  Points to the structure containing ability information\n
 *  ability.speed_half_duplex :     Mask for setting speed abilities of half duplex mode\n
 *                                  (See bcm_plp_base_t_speed_t in common defines header file for all the options available)\n
 *  ability.speed_full_duplex :     Mask for setting speed abilities of full duplex mode\n
 *                                  (See bcm_plp_base_t_speed_t in common defines header file for all the options available)\n
 *  ability.pause             :     Mask for setting pause abilities\n
 *                                  (See bcm_plp_base_t_pause_t in common defines header file for all the options available)\n
 *  ability.eee               :     Mask for setting EEE abilities\n
 *                                  (See bcm_plp_base_t_eee_ability_t in common defines header file for all the options available)\n
 *  ability.speed_2pair       :     Mask for setting 2-pair ethernet mode abilities\n
 *                                  (See bcm_plp_base_t_speed_t in common defines header file for all the options available)\n
 *  ability.an_side           :     Not supported in bcm_plp_base_t_autoneg_ability_set\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_base_t_autoneg_ability_set(char* chip_name, bcm_plp_access_t phy_info,
                                   bcm_plp_base_t_ability_t *ability);

/*! \brief BASE-T Auto Negotiation Ability get 
 *
 *  This API is used to get BASE-T Auto Negotiation ability
 *  @param chip_name                String representing the chip family name
 *  @param phy_info                 Represents PHY access
 *  @param ability                  Points to the structure containing ability information\n
 *  ability.speed_half_duplex :     Mask for setting speed abilities of half duplex mode\n
 *                                  (See bcm_plp_base_t_speed_t in common defines header file for all the options available)\n
 *  ability.speed_full_duplex :     Mask for setting speed abilities of full duplex mode\n
 *                                  (See bcm_plp_base_t_speed_t in common defines header file for all the options available)\n
 *  ability.pause             :     Mask for setting pause abilities\n
 *                                  (See bcm_plp_base_t_pause_t in common defines header file for all the options available)\n
 *  ability.eee               :     Mask for setting EEE abilities\n
 *                                  (See bcm_plp_base_t_eee_ability_t in common defines header file for all the options available)\n
 *  ability.speed_2pair        :    Current 2-pair ethernet mode abilities\n
 *                                  (See bcm_plp_base_t_speed_t in common defines header file for all the options available)\n
 *  ability.an_side            :    Auto negotiation side, 0 -> Get local AN ability, 1 -> Get remote AN ability\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_base_t_autoneg_ability_get(char* chip_name, bcm_plp_access_t phy_info,
                                   bcm_plp_base_t_ability_t *ability);

/*! \brief BASE-T Auto Negotiation Enable/Disable 
 *
 *  This API is used to enable/Disable BASE-T Auto Negotiation   
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access
 *  @param enable         [IN] Represent enable/disable\n
 *	                           0 = Disable    1 = enable
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_base_t_autoneg_set(char* chip_name, bcm_plp_access_t phy_info, int enable);

/*! \brief Get BASE-T Auto Negotiation completion state 
 *
 *  This API is used to get BASE-T Auto Negotiation completion state
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access
 *  @param enable          [OUT] Represent whether AN is enabled/disabled\n
 *	                             0 = Disabled    1 = enabled
 *  @param an_done         [OUT] Represent AN done state\n
 *	                             0 = AN in porgress    1 = AN done
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_base_t_autoneg_get(char* chip_name, bcm_plp_access_t phy_info, int *enable, int *an_done);

/*! \brief EEE set 
 *
 *  This API is used to config EEE (energy efficient ethernet) 
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access\n
 *  @param eee_conf       point to the structure containing EEE config parameters
 *      
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_base_t_eee_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_base_t_eee_t *eee_conf);

/*! \brief EEE get 
 *
 *  This API is used to get EEE (energy efficient ethernet) config and statistics information
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access\n
 *  @param eee_conf       point to the structure containing EEE config parameters
 *      
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_base_t_eee_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_base_t_eee_t *eee_conf);

/*! \brief Power Mode set 
 *
 *  This API is used to config Power Mode 
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access\n
 *  @param power_mode     Power mode: 0 = Full
 *                                    1 = Low
 *                                    2 = Auto (not supported by all PHYs)
 *      
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_base_t_power_mode_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_base_t_power_mode_t power_mode);

/*! \brief Power Mode get 
 *
 *  This API is used to get Power Mode 
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access\n
 *  @param power_mode     Power mode: 0 = Full
 *                                    1 = Low
 *                                    2 = Auto (not supported by all PHYs)
 *      
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_base_t_power_mode_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_base_t_power_mode_t *power_mode);

/*! \brief PHY Cable Diagnostics 
 *
 *  This API is used to retrieve PHY Cable Diagnostics information
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Represents PHY access
 *  @param cdiag           point to the structure containing Cable Diagnostics information
 *                         (for details see bcm_plp_base_t_cable_diag_t in common defines header file)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_base_t_cable_diag(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_base_t_cable_diag_t *cdiag);

/*! \brief PHY State/Manufacturing Diagnostics 
 *
 *  This API is used to retrieve PHY State/Manufacturing Diagnostics information
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Represents PHY access
 *  @param inst            The specific device block
 *  @param op_type         Operation type
 *  @param op_cmd          Operation command code
 *  @param arg             Command argument
 * 
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_base_t_state_mfg_diag(char* chip_name, bcm_plp_access_t phy_info, unsigned int inst,
                              bcm_plp_base_t_diag_ctrl_type_t op_type,
                              bcm_plp_base_t_diag_ctrl_cmd_t  op_cmd, void *arg);

/*! \brief CL73 Auto Negotiation Ability set
 *
 *  This API is used to set CL73 Auto Negotiation ability
 *  @param chip_name                String representing the chip family name
 *  @param phy_info                 Structure for phy access information\n
 *  @param tech_ability             Represents 16-bit tech ability\n
 *                                  1 = AN_CAP_1G_KX\n
 *                                  2 = AN_CAP_10G_KX4\n
 *                                  4 = AN_CAP_10G_KR\n
 *                                  8 = AN_CAP_40G_KR4\n
 *                                  0x10 = AN_CAP_40G_CR4\n
 *                                  0x20 = AN_CAP_100G_CR10\n
 *                                  0x40 = AN_CAP_100G_CR4\n
 *                                  0x80 = AN_CAP_100G_KR4\n
 *                                  0x1000 = AN_CAP_25G_KRS1[IEEE]\n
 *                                  0x2000 = AN_CAP_25G_CRS1[IEEE]\n
 *                                  0x4000 = AN_CAP_25G_KR[IEEE]\n
 *                                  0x8000 = AN_CAP_25G_CR[IEEE]\n
 *                                  0x100 = AN_CAP_50G_KR2[Consortium]\n
 *                                  0x200 = AN_CAP_50G_CR2[Consortium]\n
 *                                  0x400 = AN_CAP_25G_KR1[Consortium]\n
 *                                  0x800 = AN_CAP_25G_CR1[Consortium]\n
 *                                  Note 1: for 100M and 10M, set the mode as 100/10M and
 *                                  pass tech ability as "0"(HARDWARE DEFAULT)\n
 *                                  Note 2: For tech ability above 16 bits user needs to
 *                                  use an_config.tech_ability parameter
 *  @param fec_ability              Represents FEC ability\n
 *                                  0x0  = Hardware default \n
 *                                  0x1  = FEC Ability\n
 *                                  0x2  = FEC requested
 *                                  0x4  = FEC 91/RS FEC Ability/Capable \n
 *                                  0x8  = FEC 91/RS FEC requested \n
 *                                  0x10 = RS FEC 528
 *                                  0x20 = RS FEC 544
 *                                  0x40 = RS FEC 272
 *                                  0x8000 = NONE or NO FEC \n
 *  @param pause_ability            Represents pause ability\n
 *                                  0     = Hardware default \n
 *                                  0x40  = AN_CAPABILITIES_SYMM_PAUSE \n
 *                                  0x80  = AN_CAPABILITIES_ASYM_PAUSE
 *  @param an_config                This parameter is used for following settings\n
 *  an_config.master_lane           master lane through which Autonegotiation takes place\n
 *                                  value can be between 0 to 11 based on the mode\n 
 *                                     10G - This parameter is not used\n
 *                                     40G PT - master lane can be between 0 to 3\n
 *                                     40G Demux - master lane can be between 0 to 3\n
 *                                     40G Mux - master lane can be between 0 to 1\n
 *                                     100G Gbox - master lane can be between 0 to 3\n
 *                                     100G PT0/ 100G PT1/ 100G PT2 - master lane can be between 0 to 9\n
 *  an_config.cl72_en           Enable or disable CL72 during the process of autonegotiation\n
 *                                 0 - Disable CL72\n
 *                                 1 - Enable CL72\n
 *                              Note: For chips supporting PAM4,\n
 *                              User needs to construct "an_config.cl72_en" as follows\n
 *                              bit 3:0 represents enable(1)/disable(0) training\n
 *                              bit 7:4 represents training frame size, used only in case of PAM4\n
 *                                 0 : 4K Frame\n
 *                                 1 : 16K Frame \n
 *                              bit 11:8 represents training init condition applicable for both NRZ and PAM4,\n
 *                                 0 : No link training init condition \n
 *                                 1 : Link training init condition enable\n
 *                              bit 15:12 represents preset type for NRZ mode,\n
 *                                 0: No link training Preset Normal: normal operation\n
 *                                 1: Link training Preset Enable: Preset coeffiecients\n
 *                              bit 19:16 represents restart ,\n
 *                                 0: No restart\n
 *                                 1: restart training\n
 *                              bit 23:20 represents Link Training timer timeout duration which is valid only when \n
 *                              bit 24 set to 0: Enable LT timer
 *                                 0 : Link Training Timer default value: firmware default
 *                                 1 : Link Training Timer value: 500ms
 *                                 2 : Link Training Timer value: 1s
 *                                 3 : Link Training Timer value: 1.5s
 *                                 4 : Link Training Timer value: 2s
 *                                 5 : Link Training Timer value: 2.5s
 *                                 6 : Link Training Timer value: 3s
 *                                 7 : Link Training Timer value: 3.5s
 *                                 8 : Link Training Timer value: 4s
 *                                 9 : Link Training Timer value: 4.5s
 *                                 10: Link Training Timer value: 5s
 *                                 11: Link Training Timer value: 5.5s
 *                                 12: Link Training Timer value: 6s
 *                                 13: Link Training Timer value: 6.5s
 *                                 14: Link Training Timer value: 7s
 *                                 15: Link Training Timer value: 7.5s
 *                              bit 24 : Used to disable the link training timer \n
 *                                 0: Enable LT timer
 *                                 1: Disable LT timer
 *                              bit 31:25 : Reserved for future use\n 
 *
 *  an_config.tech_ability          Represents 32 bit tech ability\n
 *                                  1 = AN_CAP_1G_KX\n
 *                                  2 = AN_CAP_10G_KX4\n
 *                                  4 = AN_CAP_10G_KR\n
 *                                  8 = AN_CAP_40G_KR4\n
 *                                  0x10 = AN_CAP_40G_CR4\n
 *                                  0x20 = AN_CAP_100G_CR10\n
 *                                  0x40 = AN_CAP_100G_CR4\n
 *                                  0x80 = AN_CAP_100G_KR4\n
 *                                  0x1000 = AN_CAP_25G_KRS1[IEEE]\n
 *                                  0x2000 = AN_CAP_25G_CRS1[IEEE]\n
 *                                  0x4000 = AN_CAP_25G_KR[IEEE]\n
 *                                  0x8000 = AN_CAP_25G_CR[IEEE]\n
 *                                  0x100 = AN_CAP_50G_KR2[Consortium]\n
 *                                  0x200 = AN_CAP_50G_CR2[Consortium]\n
 *                                  0x400 = AN_CAP_25G_KR1[Consortium]\n
 *                                  0x800 = AN_CAP_25G_CR1[Consortium]\n
 *                                  0x10000 = AN_CAP_50G_CR_KR\n
 *                                  0x20000 = AN_CAP_100G_CR2_KR2\n
 *                                  0x40000 = AN_CAP_200G_CR4_KR4\n
 *                                  0x80000 = AN_CAP_50G_KP\n
 *                                  0x100000 = AN_CAP_100G_KP2\n
 *                                  0x200000 = AN_CAP_200G_KP4\n 
 *                                  0x400000 = AN_CAP_400G_CR8_KR8\n
 *                                  0x800000 = AN_CAP_50G_CR1_KR1[Consortium] \n
 *                                  0x1000000 = AN_CAP_BAM_50G_CR1_KR1[Proprietary] \n
 *                                  0x2000000 = AN_CAP_BAM_50G_CR2_KR2[Proprietary] \n
 *                                  0x4000000 = AN_CAP_BAM_100G_CR2_KR2[Proprietary] \n
 *                                  0x8000000 = AN_CAP_BAM_100G_CR4_KR4[Proprietary] \n
 *                                  0x10000000 = AN_CAP_BAM_200G_CR4_KR4[Proprietary] \n
 *                                  0x20000000 = AN_CAP_BAM_400G_CR8_KR8[Proprietary] \n
 *  Note : For 32-bit tech ability user has to use an_config.tech_ability parameter
 *
 *  an_config.tech_ability_ext  Represents 32-bit tech ability extension\n
 *                                  0x1    = AN_CAP_BAM_20G_CR1[Proprietary] \n
 *                                  0x2    = AN_CAP_BAM_20G_KR1[Proprietary] \n
 *                                  0x4    = AN_CAP_BAM_20G_CR2[Proprietary] \n
 *                                  0x8    = AN_CAP_BAM_20G_KR2[Proprietary] \n
 *                                  0x10   = AN_CAP_BAM_25G_CR1[Proprietary] \n
 *                                  0x20   = AN_CAP_BAM_25G_KR1[Proprietary] \n
 *                                  0x40   = AN_CAP_BAM_40G_CR2[Proprietary] \n
 *                                  0x80   = AN_CAP_BAM_40G_KR2[Proprietary] \n
 *                                  0x100  = AN_CAP_BAM_50G_CR4[Proprietary] \n
 *                                  0x200  = AN_CAP_BAM_50G_KR4[Proprietary] \n
 *                                  0x400  = AN_CAP_BAM_100G_CR1_KR1[Proprietary] \n
 *                                  0x800  = AN_CAP_100G_CR1_KR1[IEEE] \n
 *                                  0x1000 = AN_CAP_200G_CR2_KR2[IEEE] \n
 *                                  0x2000 = AN_CAP_400G_CR4_KR4[IEEE] \n
 *                                  0x4000 = AN_CAP_MSA_100G_CR2_KR2[Consortium] \n
 *                                  0x8000 = AN_CAP_MSA_200G_CR4_KR4[Consortium] \n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_cl73_ability_set(char* chip_name, bcm_plp_access_t phy_info, unsigned short tech_ability,
                             unsigned short fec_ability, unsigned short pause_ability, bcm_plp_an_config_t an_config);

/*! \brief CL73 AN Ability get
 *
 *  This API is used to get configured CL73 Auto Negotiation ability
 *
 *  @param chip_name            String representing the chip family name
 *  @param phy_info             Structure for phy access information\n
 *  @param tech_ability         [OUT] Represents 16-bit tech ability\n
 *                              1 = AN_CAP_1G_KX\n
 *                              2 = AN_CAP_10G_KX4\n
 *                              4 = AN_CAP_10G_KR\n
 *                              8 = AN_CAP_40G_KR4\n
 *                              0x10 = AN_CAP_40G_CR4\n
 *                              0x20 = AN_CAP_100G_CR10\n
 *                              0x40 = AN_CAP_100G_CR4\n
 *                              0x80 = AN_CAP_100G_KR4\n
 *                              0x1000 = AN_CAP_25G_KRS1[IEEE]\n
 *                              0x2000 = AN_CAP_25G_CRS1[IEEE]\n
 *                              0x4000 = AN_CAP_25G_KR[IEEE]\n
 *                              0x8000 = AN_CAP_25G_CR[IEEE]\n
 *                              0x100 = AN_CAP_50G_KR2[Consortium]\n
 *                              0x200 = AN_CAP_50G_CR2[Consortium]\n
 *                              0x400 = AN_CAP_25G_KR1[Consortium]\n
 *                              0x800 = AN_CAP_25G_CR1[Consortium]
 *  @param fec_ability          [OUT] Represents FEC ability\n
 *                              0   = Hardware default \n
 *                              1   = FEC Ability\n
 *                              2   = FEC requested \n
 *                              4   = FEC 91/RS FEC Ability/Capable \n
 *                              8   = FEC 91/RS FEC requested \n
 *                              0x10 = RS FEC 528 \n
 *                              0x20 = RS FEC 544 \n
 *                              0x40 = RS FEC 272 \n
 *                              0x8000 = NONE or NO FEC \n
 *                              Note: Evora/Europa family returns fec_ability as FEC requested (0x2) if user configures either FEC Ability (0x1) or FEC requested (0x2).
 *                              Similarly, FEC 91/RS FEC requested (0x8) is returned when user configures FEC 91/RS FEC Ability/Capable (0x4) or FEC 91/RS FEC requested (0x8).
 *  @param pause_ability        [OUT] Represents pause ability\n
 *                              0   = Hardware default \n
 *                              0x40  = AN_CAPABILITIES_SYMM_PAUSE \n
 *                              0x80  = AN_CAPABILITIES_ASYM_PAUSE 
 *  @param an_config            This parameter is used to get master lane and CL72 enable/disable status\n 
 *  an_config.master_lane       [OUT] master lane through which Autonegotiation takes place\n
 *                              value can be between 0 to 11 based on the mode\n 
 *                                 10G - This parameter is not used\n
 *                                 40G PT - master lane can be between 0 to 3\n
 *                                 40G Demux - master lane can be between 0 to 3\n
 *                                 40G Mux - master lane can be between 0 to 1\n
 *                                 100G Gbox - master lane can be between 0 to 3\n
 *                                 100G PT0/ 100G PT1/ 100G PT2 - master lane can be between 0 to 9\n
 *  an_config.cl72_en      [OUT] Enable or disable CL72 during the process of autonegotiation\n
 *                                 0 - Disable CL72\n
 *                                 1 - Enable CL72\n
 *                         Note: For some chips supporting PAM4,\n
 *                         User needs to interpret "an_config.cl72_en" as follows\n
 *                         bit 3:0 represents enable(1)/disable(0) training\n
 *                         bit 7:4 represents training frame size, used only in case of PAM4\n
 *                                 0 : 4K Frame\n
 *                                 1 : 16K Frame \n
 *                         bit 11:8 represents training init condition applicable for both NRZ and PAM4,\n
 *                                 0 : No link training init condition \n
 *                                 1 : Link training init condition enable\n
 *                         bit 15:12 represents preset type for NRZ mode,\n
 *                                 0: No link training Preset Normal: normal operation\n
 *                                 1: Link training Preset Enable: Preset coeffiecients\n
 *                         bit 19:16 represents restart ,\n
 *                                 0: No restart\n
 *                                 1: restart training\n
 *                         bit 23:20 represents Link Training timer timeout duration which is valid only when \n
 *                         bit 24 set to 0: Enable LT timer
 *                                 0 : Link Training Timer default value: firmware default
 *                                 1 : Link Training Timer value: 500ms
 *                                 2 : Link Training Timer value: 1s
 *                                 3 : Link Training Timer value: 1.5s
 *                                 4 : Link Training Timer value: 2s
 *                                 5 : Link Training Timer value: 2.5s
 *                                 6 : Link Training Timer value: 3s
 *                                 7 : Link Training Timer value: 3.5s
 *                                 8 : Link Training Timer value: 4s
 *                                 9 : Link Training Timer value: 4.5s
 *                                 10: Link Training Timer value: 5s
 *                                 11: Link Training Timer value: 5.5s
 *                                 12: Link Training Timer value: 6s
 *                                 13: Link Training Timer value: 6.5s
 *                                 14: Link Training Timer value: 7s
 *                                 15: Link Training Timer value: 7.5s
 *                         bit 24 : Used to disable the link training timer \n
 *                                 0: Enable LT timer
 *                                 1: Disable LT timer
 *                         bit 31:25 : Reserved for future use\n 
 * an_config.tech_ability       [OUT]   Represents 32-bit tech ability\n
 *                              1 = AN_CAP_1G_KX\n
 *                              2 = AN_CAP_10G_KX4\n
 *                              4 = AN_CAP_10G_KR\n
 *                              8 = AN_CAP_40G_KR4\n
 *                              0x10 = AN_CAP_40G_CR4\n
 *                              0x20 = AN_CAP_100G_CR10\n
 *                              0x40 = AN_CAP_100G_CR4\n
 *                              0x80 = AN_CAP_100G_KR4\n
 *                              0x1000 = AN_CAP_25G_KRS1[IEEE]\n
 *                              0x2000 = AN_CAP_25G_CRS1[IEEE]\n
 *                              0x4000 = AN_CAP_25G_KR[IEEE]\n
 *                              0x8000 = AN_CAP_25G_CR[IEEE]\n
 *                              0x100 = AN_CAP_50G_KR2[Consortium]\n
 *                              0x200 = AN_CAP_50G_CR2[Consortium]\n
 *                              0x400 = AN_CAP_25G_KR1[Consortium]\n
 *                              0x800 = AN_CAP_25G_CR1[Consortium]\n
 *                              0x10000 = AN_CAP_50G_CR_KR\n
 *                              0x20000 = AN_CAP_100G_CR2_KR2\n
 *                              0x40000 = AN_CAP_200G_CR4_KR4\n
 *                              0x80000 = AN_CAP_50G_KP\n
 *                              0x100000 = AN_CAP_100G_KP2\n
 *                              0x200000 = AN_CAP_200G_KP4\n 
 *                              0x400000 = AN_CAP_400G_CR8_KR8\n
 *                              0x800000 = AN_CAP_50G_CR1_KR1[Consortium] \n
 *                              0x1000000 =  AN_CAP_BAM_50G_CR1_KR1[Proprietary] \n
 *                              0x2000000 = AN_CAP_BAM_50G_CR2_KR2[Proprietary] \n
 *                              0x4000000 = AN_CAP_BAM_100G_CR2_KR2[Proprietary] \n
 *                              0x8000000 = AN_CAP_BAM_100G_CR4_KR4[Proprietary] \n
 *                              0x10000000 = AN_CAP_BAM_200G_CR4_KR4[Proprietary] \n
 *                              0x20000000 = AN_CAP_BAM_400G_CR8_KR8[Proprietary] \n
 *  Note : For 32-bit tech ability user has to use an_config.tech_ability parameter
 *  an_config.tech_ability_ext  [OUT]   Represents 32-bit tech ability extension\n
 *                              0x1 = AN_CAP_BAM_20G_CR1[Proprietary] \n
 *                              0x2 = AN_CAP_BAM_20G_KR1[Proprietary] \n
 *                              0x4 = AN_CAP_BAM_20G_CR2[Proprietary] \n
 *                              0x8 = AN_CAP_BAM_20G_KR2[Proprietary] \n
 *                              0x10 = AN_CAP_BAM_25G_CR1[Proprietary] \n
 *                              0x20 = AN_CAP_BAM_25G_KR1[Proprietary] \n
 *                              0x40 = AN_CAP_BAM_40G_CR2[Proprietary] \n
 *                              0x80 = AN_CAP_BAM_40G_KR2[Proprietary] \n
 *                              0x100 = AN_CAP_BAM_50G_CR4[Proprietary] \n
 *                              0x200 = AN_CAP_BAM_50G_KR4[Proprietary] \n
 *                              0x400 = AN_CAP_BAM_100G_CR1_KR1[Proprietary] \n
 *                              0x800 = AN_CAP_100G_CR1_KR1[IEEE] \n
 *                              0x1000 = AN_CAP_200G_CR2_KR2[IEEE] \n
 *                              0x2000 = AN_CAP_400G_CR4_KR4[IEEE] \n
 *                              0x4000 = AN_CAP_MSA_100G_CR2_KR2[Consortium] \n
 *                              0x8000 = AN_CAP_MSA_200G_CR4_KR4[Consortium] \n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_cl73_ability_get(char* chip_name, bcm_plp_access_t phy_info, unsigned short *tech_ability,
                             unsigned short *fec_ability, unsigned short *pause_ability, bcm_plp_an_config_t* an_config);
/*! \brief CL73 Enable/Disable
 *
 *  This API is used to enable/Disable CL73
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param ena_dis         Represents enable/disable\n
 *                         0 = Disable\n  1 = enable\n
 *                         For Millenio Chip Family\n
 *                         2 = restart\n
 *	Note: To enable CL37 and to set SGMII master mode for Miura, please use 
 *        phy_info flags(BCM_PLP_AN_MODE_CL37, BCM_PLP_CL37_SGMII_MASTER_MODE)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_cl73_set(char* chip_name, bcm_plp_access_t phy_info, unsigned short ena_dis);

/*! \brief Get CL73 completion state
 *
 *  This API is used to get CL73 completion state
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param an              [OUT] Represents whether AN is enabled/disabled
 *  @param an_done         [OUT] Represents AN done state
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_cl73_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int *an,
                     unsigned int *an_done);

/*! \brief Eyescan
 *
 *  This API is used to display eyescan for a given lane
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 *
 *  ***************************************************************************\n
 *            Legend of Entries in display_lane_state  header\n
 *  ***************************************************************************\n
 *  \n
 *  LN               : lane index within IP core\n
 *  (CDRxN,UC_CFG)   : CDR type x OSR ratio, micro lane configuration variable\n
 *  SD               : signal detect\n
 *  LOCK             : pmd_rx_lock\n
 *  RXPPM            : Frequency offset of local reference clock with respect to RX data in ppm\n
 *  CLK90            : Delay of zero crossing slicer, m1, wrt to data in PI codes\n
 *  CLKP1            : Delay of diagnostic/lms slicer, p1, wrt to data in PI codes\n
 *  PF(M,L)          : Peaking Filter Main (0..15) and Low Frequency (0..7) settings\n
 *  VGA              : Variable Gain Amplifier settings (0..42)\n
 *  DCO              : DC offset DAC control value\n
 *  P1mV             : Vertical threshold voltage of p1 slicer\n
 *  DFE taps         : ISI correction taps in units of 2.35mV (for 1 & 2 even values are displayed, dcd = even-odd)\n
 *  SLICER(ze,zo,pe,po,me,mo) : Slicer calibration control codes\n
 *  TXPPM            : Frequency offset of local reference clock with respect to TX data in ppm\n
 *  TXEQ(n1,m,p1,p2) : TX equalization FIR tap weights in units of 1Vpp/60 units\n
 *  EYE(L,R,U,D)     : Eye margin @ 1e-5 as seen by internal diagnostic slicer in mUI and mV\n
 *  LINK_TIME        : Link time in milliseconds\n
 *  \n
 *  ***************************************************************************\n
 */
int bcm_plp_display_eye_scan(char* chip_name, bcm_plp_access_t phy_info);

/*! \brief Firmware info
 *
 *    This API is used to get the firmware version and CRC.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param fw_version      [OUT] Firmware version
 *  @param fw_crc          [OUT] Firmware checksum
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_firmware_info_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int *fw_version,
                              unsigned int *fw_crc);

/*! \brief Firmware set
 *
 *  This API is used to program firmware to non-volatile memory.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_firmware_set(char* chip_name, bcm_plp_access_t phy_info);

/*! \brief Set Tx/Rx swap
 *
 *  This API is used to set the Tx/Rx swap
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access\n
 *  @param laneswap_map     Tx/Rx swap
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_rxtx_laneswap_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_laneswap_map_t* laneswap_map);

/*! \brief Get Tx/Rx swap
 *
 *  This API is used to get the Tx/Rx pair swap 
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access\n
 *  @param laneswap_map   Tx/Rx swap
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_rxtx_laneswap_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_laneswap_map_t* laneswap_map);

/*! \brief PLL sequencer restart
 *
 *    This API is used to restart the PLL sequencer
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param flags           Reserved for future use
 *  @param operation       PLL operation to be performed\n
 *                         2 = bcmpmSeqOpRestart
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_pll_sequencer_restart(char* chip_name, bcm_plp_access_t phy_info, unsigned char flags,
                                  bcm_pm_sequencer_operation_t operation);

/*! \brief Enable/Disable FEC 
 *
 *  This API is used to Enable/Disable FEC 
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Represents PHY access\n
 *  @param enable          enable or disable CL74/CL91/CL108 FEC \n
 *                         0x00000 - disable CL91  FEC\n
 *                         0x00001 - enable  CL91  FEC\n
 *                         0x10000 - disable CL74  FEC\n
 *                         0x10001 - enable  CL74  FEC\n
 *                         0x20000 - disable CL108 FEC\n
 *                         0x20001 - enable  CL108 FEC\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_fec_enable_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int enable);

/*! \brief FEC enable get 
 *
 *  This API is used to retrive FEC enable status
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Represents PHY access\n
 *  @param enable          (INOUT) Represent enabled status of CL74/CL91/CL108\n
 *                         bit 16-31 act as input and bit 0 to 15 act as output.\n
 *                         0x0xxxx : Get FEC enabled status for CL91\n
 *                         0x1xxxx : Get FEC enabled status for CL74\n
 *                         0x2xxxx : Get FEC enabled status for CL108\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_fec_enable_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int* enable);

/*! \brief PHY status dump
 *
 *  This API is used to dump status about PHY and its lanes
 *  Supports following debug levels:
 *      - BCM_PLP_INTERNAL_DUMP
 *      - BCM_PLP_INTERNAL_DUMP_L1
 *      - BCM_PLP_INTERNAL_DUMP_L2
 *      - BCM_PLP_INTERNAL_DUMP_L3
 *      - BCM_PLP_CUSTOM_DIAG_DUMP
 *  The debug levels should be configured via "flags" parameter of the phy_info structure.
 *  Please see chip specific user guide for the supported debug levels.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_phy_status_dump(char* chip_name, bcm_plp_access_t phy_info);

/*! \brief PHY DSC Diagnostics
 *
 *  This API is used to retrieve PHY DSC Diagnostics for a given lane
 *  Supports following diagnostics levels:
 *      - BCM_PLP_CUSTOM_DIAG_DUMP
 *  The diagnostics levels should be configured via "flags" parameter of the phy_info structure.
 *  Please see chip specific user guide for the supported diagnostics levels.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param diag            [OUT]Attributes for Lane based diagnostics 
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_phy_diagnostics_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pm_phy_diagnostics_t* diag);


/*! \brief PHY PAM4 DSC Diagnostics
 *
 *  This API is used to retrieve PAM4 PHY DSC information for a given lane
 *
 *  @param chip_name       <pre>String representing the chip family name
 *  @param phy_info         Represents PHY access\n
 *  @param diag       [OUT]Attributes for Lane based diagnostics </pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_pam4_diag_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pm_phy_pam4_diagnostics_t* diag);

/*! \brief Interrupt status get
 *
 *  This API is used to get interrupt stauts
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param intr_type       Type of interrupt \n
 *                         Interrupt type varies based on the chip. \n
 *                         Refer to $(CHIP_NAME)/bcm_pm_if/bcm_pm_if_api.c : bcm_plp_<chip_name>_intr_status_get
 *  @param intr_status     [OUT] Interrupt status
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_intr_status_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int intr_type,
                            unsigned int* intr_status);

/*! \brief Interrupt enable set
 *
 *  This API is used enable specified interrupt
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param intr_type       Type of interrupt, \n
 *                         Interrupt type varies based on the chip. \n
 *                         Refer to $(CHIP_NAME)/bcm_pm_if/bcm_pm_if_api.c : bcm_plp_<chip_name>_intr_enable_set
 *  @param enable          Enable/Disable\n
 *                         1 - Enable\n
 *                         0 - Disable
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_intr_enable_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int intr_type,
                            unsigned int enable);

/*! \brief Interrupt enable get
 *
 *  This API is used get enabled interrupt
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param intr_type       Type of interrupt,
 *                         Interrupt type varies based on the chip. \n
 *                         Refer to $(CHIP_NAME)/bcm_pm_if/bcm_pm_if_api.c : bcm_plp_<chip_name>_intr_enable_get
 *  @param enable          Get Enabled status of specified interrupts in bitmapped form. Bitmapping varies based on the chip. \n
 *                         Refer to $(CHIP_NAME)/bcm_pm_if/bcm_pm_if_api.c : bcm_plp_<chip_name>_intr_enable_get\n
 *                         '1' - Enable\n
 *                         '0' - Disable
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_intr_enable_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int intr_type,
                            unsigned int* enable);

/*! \brief Interrupt status clear
 *
 *  This API is used clear the interrupt status
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param intr_type       Type of interrupt
 *                         Interrupt type varies based on the chip. \n
 *                         Refer to $(CHIP_NAME)/bcm_pm_if/bcm_pm_if_api.c : bcm_plp_<chip_name>_intr_status_clear
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_intr_status_clear(char* chip_name, bcm_plp_access_t phy_info, unsigned int intr_type);

/*! \brief Fiber channel/PCS checker enable
 *
 *  This API is used to Enable/Diable fiber/PCS checker
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param fcpcs_chkr_mode checker mode\n
 *                         PCS49_1x10G   = 0x0, 10G-KR/LR/SR\n
 *                         PCS82_4x10G   = 0x1, 40G-KR4/LR4/SR4/CR4\n
 *                         PCS82_2x25G   = 0x2, 50G-KR2\n
 *                         PCS82_4x25G   = 0x3, 100G-KR4/LR4/CR4\n
 *                         FC4           = 0x4,\n
 *                         FC8           = 0x5,\n
 *                         FC16          = 0x6,\n
 *                         FC32          = 0x7,\n
 * @param enable           Represents enable/disable fc/pcs checker \n
 *                         1 - Enable\n
 *                         0 - Disable
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_fc_pcs_chkr_enable_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int fcpcs_chkr_mode,
                                   unsigned int enable);

/*! \brief FC PCS chkr enable get
 *
 *   This API is used to get status whether FC PCS checker enabled
 *    or disabled
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param fcpcs_chkr_mode FC/PCS checker mode\n
 *                         PCS49_1x10G   = 0x0, 10G-KR/LR/SR\n
 *                         PCS82_4x10G   = 0x1, 40G-KR4/LR4/SR4/CR4\n
 *                         PCS82_2x25G   = 0x2, 50G-KR2\n
 *                         PCS82_4x25G   = 0x3, 100G-KR4/LR4/CR4\n
 *                         FC4           = 0x4,\n
 *                         FC8           = 0x5,\n
 *                         FC16          = 0x6,\n
 *                         FC32          = 0x7,
 *  @param enable          [OUT] Retrives enabled status\n
 *                         1 - Enable\n
 *                         0 - Disable
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_fc_pcs_chkr_enable_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int fcpcs_chkr_mode,
                                   unsigned int* enable);

/*! \brief FC PCS chkr status get
 *
 *    This API is used to get the status of PCS checker
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param lock_status     [OUT] Represents lock status\n
 *                         1 - Locked\n
 *                         0 - Unlocked\n
 *  @param lock_lost_lh    [OUT] Represents loss of lock status\n
 *                         1 - Loss of lock set\n
 *                         0 - Loss of lock not set\n
 *  @param error_count     [OUT] Represents error count
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_fc_pcs_chkr_status_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int *lock_status,
                                   unsigned int* lock_lost_lh, unsigned int* error_count);
#ifdef SERDES_API_FLOATING_POINT
/*! \brief Eye margin Projection
 *
 *  This API is used to display eye margin for a given lane
 *
 *  @param chip_name         String representing the chip family name
 *  @param phy_info          Structure for phy access information\n
 *  @param rate              Line rate in MHz used to calculate BER (for applicable PHYs)\n
 *                              - ignored by 10GBaset-T PHYs\n
 *  @param ber_scan_mode     Controls the direction and polarity of the test
 *  @param timer_control     Total measurement time in units of ~1.3 seconds
 *  @param max_error_control The error threshold it uses to step to next measurement in units of 16
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_eye_margin_proj(char* chip_name, bcm_plp_access_t phy_info, double rate,
                            unsigned char ber_scan_mode, unsigned char timer_control,
                            unsigned char max_error_control);
#else 
/*! \brief Eye margin Projection
 *
 *  This API is used to display eye margin for a given lane
 *
 *  @param chip_name         String representing the chip family name
 *  @param phy_info          Structure for phy access information\n
 *  @param rate              Line rate in MHz used to calculate BER (for applicable PHYs)\n
 *                              - ignored by 10GBaset-T PHYs\n
 *                           Note: Datatype of rate will be float 
 *                           if user defined SERDES_API_FLOATING_POINT
 *  @param ber_scan_mode     Controls the direction and polarity of the test
 *  @param timer_control     Total measurement time in units of ~1.3 seconds
 *  @param max_error_control The error threshold it uses to step to next measurement in units of 16
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_eye_margin_proj(char* chip_name, bcm_plp_access_t phy_info, int rate,
                            unsigned char ber_scan_mode, unsigned char timer_control,
                            unsigned char max_error_control);
#endif

/*! \brief Repeater mode
 *
 *  This API is used to get enable/Disable status Repeater/Retimer
 *
 *  @param chip_name         String representing the chip family name
 *  @param phy_info          Structure for phy access information\n
 *  @param ena_dis           Represents enable/disable\n
 *                            0 - retimer mode
 *                            1 - repeater mode
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_repeater_mode_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int *ena_dis);

/*! \brief Repeater mode
 *
 *  This API is used to enable/Disable Repeater/Retimer
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param ena_dis         Represents enable/disable\n
 *                          0 - retimer mode
 *                          1 - repeater mode
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_repeater_mode_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int ena_dis);

/*! \brief Module Read
 *    This API is used read the data with I2C command on selected module
 *    on specified PHY-id.
 *
 *  @param chip_name         String representing the chip family name
 *    @param phy_info        Structure for phy access information\n
 *    @param slv_dev_addr    Module slave address (for supported Module types)
 *    @param start_addr      Start address of i2c Slave to be accessed
 *    @param no_of_bytes     No of bytes to be read.
 *    @param read_data       [OUT] Contains array of bytes read from the module
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_module_read(char* chip_name, bcm_plp_access_t phy_info, unsigned int slv_dev_addr,
                        unsigned int start_addr, unsigned int no_of_bytes,
                        unsigned char *read_data);

/*! \brief Module Write
 *   This API is used write the data with I2C command on selected module
 *   on specified PHY-id.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param slv_dev_addr    Module slave address (for supported Module types)
 *  @param start_addr      Start address of i2c Slave to be accessed
 *  @param no_of_bytes     No of bytes to be read.
 *  @param write_data      Contains array of bytes to be written to the module
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_module_write(char* chip_name, bcm_plp_access_t phy_info, unsigned int slv_dev_addr,
                         unsigned int start_addr, unsigned int no_of_bytes,
                         unsigned char *write_data);

/*! \brief I/O Peripheral Device Control
 *   This API is used for setting/getting I/O device's parameters/properties
 *
 *  @param phy_info             Represents PHY access\n
 *  @param peripheral_dev       I/O device type (I2c, MDIO, SPI, GPIO, ...)
 *  @param peripheral_dev_ctrl  parameter or property to be controlled
 *  @param ctrl_data            pointer pointing to the structure containing control value
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_peripheral_device_control(bcm_plp_access_t phy_info,
                                  int peripheral_dev, int peripheral_dev_ctrl,
                                  bcm_plp_peripheral_dev_ctrl_data_t *ctrl_data);

/*! \brief Config set for GPIO pins
 *  Config set the GPIO pins
 *  This API is used to set the GPIO pins pull up or pull down
 *  This is generic API provided to user to configure GPIOs based on user need
 *  User has to just Pass Register address and direction & Pull function
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param gpio_pin_number GPIO pin number (0-n)\n
 *                         NOTE: "n" depends on no of pins supported by chip
 *                         For details see phymod/chip/{chip name}/tier2/{chip name}.c file
 *  @param cfg_direction   Configuration direction
 *                         1 - in
 *                         0 - out
 *  @param cfg_pull        Configure the pull up or pull down
 *                         1 -  pull up
 *                         0 -  pull down
 *  @param pin_value       Configure the pin value
 *                         1 -  High driven on Pin in o/p mode
 *                         0 -  Low driven on Pin in o/p mode
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_cfg_gpio_pin_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int gpio_pin_number,
                             unsigned int cfg_direction, unsigned int cfg_pull,
                             unsigned int pin_value);

/*! \brief Config get for GPIO pins
 *  Config get the GPIO pins
 *  This API is used to set the GPIO pins pull up or pull down
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param gpio_pin_number GPIO pin number (0-n)
 *                         NOTE: "n" depends on no of pins supported by chip
 *                         For details see phymod/chip/{chip name}/tier2/{chip name}.c file
 *  @param cfg_direction   Configuration direction
 *                          1 - in
 *                          0 - out
 *  @param cfg_pull         [OUT] Configure the pull up or pull down
 *                           0 -  pull down
 *                           1 -  pull up
 *                           2 -  no pull up / no pull down
 *  @param pin_value       pin value
 *                           0 - Logic low
 *                           1 - Logic high
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_cfg_gpio_pin_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int gpio_pin_number,
                             unsigned int *cfg_direction, unsigned int *cfg_pull,
                             unsigned int *pin_value);

/*! \brief Power Set
 *
 *  This API is used to set the power of a transmitter or receiver of the specified lane.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param power_rx        Represents Rx power  \n
 *                         0 - PowerOff \n
 *                         1 - PowerOn \n
 *                         2 - PowerOffOn\n
 *                         3 - PowerNoChange,
 *  @param power_tx        Represents Tx power \n
 *                         0 - PowerOff \n
 *                         1 - PowerOn \n
 *                         2 - PowerOffOn\n
 *                         3 - PowerNoChange,
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_power_set(char* chip_name, bcm_plp_access_t phy_info,  unsigned int power_rx, unsigned int power_tx);

/*! \brief Power get
 *
 *  This API is used to get the power status of a specified lane from
 *  specified interface side
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Structure for phy access information\n
 *  @param power_rx        [OUT] Receiver power status\n
 *                         0 - PowerOff \n
 *                         1 - PowerOn
 *  @param power_tx        [OUT] Transmitter power status\n
 *                         0 - PowerOff \n
 *                         1 - PowerOn
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_power_get(char* chip_name, bcm_plp_access_t phy_info,  unsigned int *power_rx, unsigned int *power_tx);

/*! \brief Firmware Lane config set
 *
 *  This API is used to set lane config parameter such as DFE settings.
 *
 *  @param chip_name    <pre>String representing the chip family name
 *  @param phy_info     Structure for phy access information
 *  @param firmware_lane_config  Represents lane config parameters
 *                        firmware_mode
 *                            0 - default mode
 *                            1 - dfe mode
 *                            2 - osdfe mode
 *                            3 - baud rate dfe mode
 *                            4 - low power dfe mode
 *                            5 - media type sfp dac
 *                            6 - media type xlaui
 *                            7 - media type optical sr4
 *                            8 - bcm_pm_fw_firmware_mode_none
 *                        ena_dis
 *                            0 - disable
 *                            1 - enable
 *                        LaneConfigFromPCS
 *                            1 - Lane config from PCS
 *                        AnEnabled
 *                            1 - Autonegotiation enabled
 *                            0 - Autonegotiation disabled
 *                        MediaType
 *                            0 - bmplpFirmwareMediaTypePcbTraceBackPlane
 *                            1 - bcmplpFirmwareMediaTypeCopperCable
 *                            2 - bcmplpFirmwareMediaTypeOptics
 *                        UnreliableLos
 *                            1 - UnReliable LOS
 *                        ScramblingDisable
 *                            1 - Scrambling Disable
 *                        Cl72AutoPolEn
 *                            1 - Forced CL72 AutoPolEn
 *                        Cl72RestTO
 *                            1 - Forced CL72 RestTO
 *                        ForceES 
 *                            1 - Force ES Mode
 *                        ForceNS 
 *                            1 - Force NS Mode
 *                        LinkPartnerPrecoderEn 
 *                            1 - Link Partner has Precoder En
 *                        ForcePAM4Mode 
 *                            1 - Override the PAM4 mode pin with PAM4_MODE
 *                        ForceNRZMode 
 *                            1 - Override the PAM4 mode pin with NRZ_MODE
 *                        DbLoss 
 *                            DB Loss value: Value range is as per data sheet
 *                        LinkTrainingReStartTimeOut 
 *                            1 - Link Training restart timeout enable
 *                        OppositeCdrFirst 
 *                             1 - Wait for opposite cdr_lock to be ready before starting link training
 *                             0 - Start link training first, then check opposite cdr_lock status
 *                        AnTimer 
 *                             0 - IEEE standard 3s link inhibit timer
 *                             1 - 6s  link inhibit timer
 *                             Applicable only for PAM4 modes\n
 *                        DfeOn 
 *                             0 - No dfe mode
 *                             1 - dfe mode
 *                        LpDfeOn
 *                             0 - No low power dfe mode
 *                             1 - low power dfe mode
 *                        ForceBrDfe
 *                             0 - No baud rate dfe mode
 *                             1 - baud rate dfe mode</pre>
 *                        TxSquelchOrPrbs \n
 *                             0 - Squelch TX
 *                             1 - Send PRBS58
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_firmware_lane_config_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pm_firmware_lane_config_t* firmware_lane_config);

/*! \brief Firmware lane config get
 *
 *  This API is used to get the lane config settings for the specified lane
 *
 *  @param chip_name       <pre>String representing the chip family name
 *  @param phy_info        Structure for phy access information
 *  @param firmware_lane_config     Represents lane config parameters
 *                          firmware_mode
 *                              0 - default mode
 *                              1 - dfe mode
 *                              2 - osdfe mode
 *                              3 - baud rate dfe mode
 *                              4 - low power dfe mode
 *                              5 - media type sfp dac
 *                              6 - media type xlaui
 *                              7 - media type optical sr4
 *                              8 - bcm_pm_fw_firmware_mode_none
 *                          LaneConfigFromPCS
 *                              1 - Lane config from PCS
 *                          AnEnabled
 *                              1 - Autonegotiation enabled
 *                              0 - Autonegotiation disabled
 *                          MediaType
 *                              0 - bmplpFirmwareMediaTypePcbTraceBackPlane
 *                              1 - bcmplpFirmwareMediaTypeCopperCable
 *                              2 - bcmplpFirmwareMediaTypeOptics
 *                          UnreliableLos
 *                              1 - UnReliable LOS
 *                          ScramblingDisable
 *                              1 - Scrambling Disable
 *                          Cl72AutoPolEn
 *                              1 - Forced CL72 AutoPolEn\n
 *                          Cl72RestTO
 *                              1 - Forced CL72 RestTO
 *                          ForceES 
 *                              1 - Force ES Mode
 *                          ForceNS 
 *                              1 - Force NS Mode
 *                          LinkPartnerPrecoderEn 
 *                              1 - Override the PAM4 mode pin with PAM4_MODE
 *                          ForcePAM4Mode 
 *                              1 - Override the PAM4 mode pin with NRZ_MODE
 *                          ForceNRZMode 
 *                              1 - Override the PAM4 mode pin
 *                          DbLoss 
 *                              DB Loss value: Value range is as per data sheet
 *                          LinkTrainingReStartTimeOut 
 *                              1 - Link Training restart timeout enable
 *                          OppositeCdrFirst 
 *                              1 - Wait for opposite cdr_lock to be ready before starting link training
 *                              0 - Start link training first, then check opposite cdr_lock status
 *                          AnTimer 
 *                              0 - IEEE standard 3s link inhibit timer
 *                              1 - 6s  link inhibit timer
 *                              Applicable only for PAM4 modes
 *                         DfeOn 
 *                             0 - No dfe mode
 *                             1 - dfe mode
 *                         LpDfeOn
 *                             0 - No low power dfe mode
 *                             1 - low power dfe mode
 *                         ForceBrDfe
 *                             0 - No baud rate dfe mode
 *                             1 - baud rate dfe mode</pre>
 *                        TxSquelchOrPrbs \n
 *                             0 - Squelch TX
 *                             1 - Send PRBS58
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_firmware_lane_config_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pm_firmware_lane_config_t* firmware_lane_config);

/*! \brief Initialize PHY.
 *
 *  This API initialize the specified PHY-ID by creating software database and
 *  downloading firmware for the specified PHY-ID, This API needs to be called for each PHY-ID.
 *
 *  @param chip_name           String representing the chip family name
 *  @param phy_info            Structure for phy access information\n
 *  @param read                User defined Function pointer for reading register.
 *  @param write               User defined Function pointer for writing register.
 *  @param firmware_load_type  Represents Firmware download method and force download option to be followed
 *                              during initialization. \n
 *                              firmware_load_type.firmware_load_method
 *                              0 - bcmpmFirmwareLoadMethodNone
 *                              1 - bcmpmFirmwareLoadMethodInternal
 *                              2 - bcmpmFirmwareLoadMethodExternal
 *                              3 - bcmpmFirmwareLoadMethodProgEEPROM
 *                              4 - bcmpmFirmwareLoadMethodAuto
 *                              5 - bcmpmFirmwareLoadMethodExternalNVM \n
 *                              firmware_load_type.force_load_method
 *                              0 - bcmpmFirmwareLoadSkip
 *                              1 - bcmpmFirmwareLoadForce
 *                              2 - bcmpmFirmwareLoadAuto
 *                              3 - bcmpmFirmwareLoadEEPROMUpgrade \n
 *  @param broadcast_method   Represents firmware broadcast sequence to be followed in subsequent call to this function \n
 *                              0 - bcmpmFirmwareBroadcastCoreReset    Reset the core for all phy id in mdio bus \n
 *                              1 - bcmpmFirmwareBroadcastEnable         Enable the broadcast for all phy id in mdio bus \n
 *                              2 - bcmpmFirmwareBroadcastFirmwareExecute  Load the FW for only one phy_id, internally it will broadcast firmware
 *                                                                                               of similar type of phys on same mdio bus \n
 *                              3 - bcmpmFirmwareBroadcastFirmwareVerify  Disable the broadcast and FW load verify for all phy id in mdio bus \n
 *                              4 - bcmpmFirmeareBroadcastEnd             End of the broadcast sequence for all phy id in mdio bus \n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_init_fw_bcast(char* chip_name, bcm_plp_access_t phy_info,
                  int (*read)(void* user_acc, unsigned int core_addr, unsigned int reg_addr, unsigned int* val),
                  int (*write)(void* user_acc, unsigned int core_addr, unsigned int reg_addr, unsigned int val),
                  bcm_plp_firmware_load_type_t *firmware_load_type,
                  bcm_plp_firmware_broadcast_method_t broadcast_method);

/*! \brief Failover mode set
 *
 *    This API is used to set failover mode
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Structure for phy access information\n
 *  @param failover_mode  Represents failovermode to set \n
 *                         0 - bcmFailovermodeNone\n
 *                         1 - bcmFailovermodeEnable\n
 *                  For Millenio Family Chips \n
 *                         0 - bcmplpFailovermodePrimary\n
 *                         1 - bcmplpFailovermodeSecondary\n
 *                  For Barchetta Family Chips \n
 *                         0x00 - bcmplpFailovermodeNone (Fail over mode not enabled. This option is not supported during set operation)\n
 *                         0x01 - bcmplpFailovermodeEnable (Performs state less switch over )\n
 *                         0x21 - bcmplpFailovermodeSwitchToPrimary (Performs switch over to primary path)\n
 *                         0x31 - bcmplpFailovermodeSwitchToSecondary (Performs switch over to secondary path)\n
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_failover_mode_set(char* chip_name, bcm_plp_access_t phy_info,unsigned int failover_mode);

/*! \brief Failover mode get
 *
 *    This API is used to get failover mode
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Structure for phy access information\n
 *  @param failover_mode  [OUT] Represents failover mode \n
 *                         0 - bcmFailovermodeNone\n
 *                         1 - bcmFailovermodeEnable\n
 *                  For Millenio Family Chips \n
 *                         0 - bcmplpFailovermodePrimary\n
 *                         1 - bcmplpFailovermodeSecondary\n
 *                  For Barchetta Family Chips \n
 *                         Bit[3:0] :- 0x00 : bcmplpFailovermodeNone\n
 *                                  :- 0x01 : bcmplpFailovermodeEnable\n
 *                         Bit[7:0] :- 0x21 : bcmplpFailovermodeSwitchToPrimary\n
 *                                  :- 0x31 : bcmplpFailovermodeSwitchToSecondary\n
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_failover_mode_get(char* chip_name, bcm_plp_access_t phy_info,unsigned int *failover_mode);


/*! \ failover config set
 *
 *  This API is used to set failover config
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Structure for phy access information\n
 *  @param failover_config Represents failover config to set \n
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_failover_config_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_failover_config_t failover_config);

/*! \ failover config get
 *
 *  This API is used to get failover config
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Structure for phy access information\n
 *  @param failover_config [OUT]Represents failover config to get \n
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_failover_config_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_failover_config_t *failover_config);

/*! \brief EDC receiver select
 *
 *    This API is used to select EDC receiver
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Structure for phy access information\n
 *  @param edc_method     EDC receiver configuration method \n
 *                         0 - bcmEdcConfigMethodNone \n
 *                         1 - bcmEdcConfigMethodHardware  EDC mode is set automatically by hardware  \n
 *                         2-  bcmEdcConfigMethodSoftware EDC mode is selected by driver software \n
 *  @param edc_value      Device-specific EDC mode value (valid only when software configuration method is used)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_edc_config_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int edc_method, unsigned int edc_value);

/*! \brief EDC receiver get configuration
 *
 *    This API is used to get EDC receiver configuration
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Structure for phy access information\n
 *  @param edc_method     [OUT] EDC receiver configuration method \n
 *                         0 - bcmEdcConfigMethodNone \n
 *                         1 - bcmEdcConfigMethodHardware  EDC mode is set automatically by hardware  \n
 *                         2-  bcmEdcConfigMethodSoftware EDC mode is selected by driver software \n
 *  @param edc_value     [OUT] Device-specific EDC mode value (valid only when software configuration method is used)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_edc_config_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int *edc_method, unsigned int *edc_value);

/*! \brief SHORT channel mode
 *
 *  This API is used to enable/Disable SHORT channel mode
 *
 *  @param chip_name     String representing the chip family name
 *  @param phy_info      Structure for phy access information\n
 *  @param ena_dis       Represents enable/disable\n
 *                        0 - To disable SHORT channel mode
 *                        1 - To enable SHORT channel mode
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_short_channel_mode_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int ena_dis);

/*! \brief SHORT channel mode
 *
 *  This API is used to get the status of SHORT channel mode
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Structure for phy access information\n
 *  @param ena_dis        Represents enable/disable\n
 *                         0 - disable SHORT channel mode
 *                         1 - enable SHORT channel mode
 *  @param status         Represents short channel status of enable/disable\n
 *                         0 - disable SHORT channel mode
 *                         1 - enable SHORT channel mode
 *
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_short_channel_mode_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int *ena_dis, unsigned int *status); 

/*! \brief FEC corrected error counter.
 *
 *	This API is used to retrive FEC corrected code word counter.
 *  Counts once for each corrected FEC codeword processed when fec_align_status is true.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Represents PHY access\n
 *  @param fec_type        [IN] Represents FEC type,\n
 *                          0 - bcmplpFecType91\n
 *                          1 - bcmplpFecType74\n
 *                          2 - bcmplpFecType108\n
 *  @param count           [OUT] FEC corrected word counter
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int
bcm_plp_fec_corrected_error_counter(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_fec_type_t fec_type, unsigned int *count);

/*! \brief FEC uncorrected error counter.
 *
 *	This API is used to retrive FEC uncorrected code word counter.
 *  Counts once for each uncorrected FEC codeword processed when fec_align_status is true.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Represents PHY access\n
 *  @param fec_type        [IN] Represents FEC type,\n
 *                          0 - bcmplpFecType91\n
 *                          1 - bcmplpFecType74\n
 *                          2 - bcmplpFecType108\n
 *  @param count           [OUT] FEC uncorrected word counter
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int
bcm_plp_fec_uncorrected_error_counter(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_fec_type_t fec_type, unsigned int *count);

/*! \brief Event get 
 *
 *  This API is used to get HW event. To clear HW event user needs to call bcm_plp_intr_status_clear with appropriate event type.  
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access\n
 *  @param event_type      Type of event \n
 *                         Event type varies based on the chip. \n
 *                         Refer to $(CHIP_NAME)/bcm_pm_if/bcm_pm_if_api.c : bcm_plp_<chip_name>_event_status_get
 *
 *  @param event_status     [OUT] Event status
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */

int bcm_plp_event_status_get(char* chip_name, bcm_plp_access_t phy_info,  unsigned int event_type, unsigned int* event_status);


/*! \brief Set mutex information for a PHY.
 *
 *  This API sets mutex information for a given PHY. This API enables/ensures
 *  multi-threading support for all the other APIs
 *  User needs to call this API before calling
 *  bcm_plp_static_config_set and bcm_plp_init to enable
 *  multithreading support for all the APIs except bcm_plp_cleanup.
 *
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Represents PHY access
 *  @param mutex_info      Structure contains the function pointer
 *                          for lock and unlock mutex callbacks for a given PHY
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int
bcm_plp_mutex_info_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_mutex_info_t *mutex_info);

/*!
 * bcm_plp_l1_intr_status_get
 *
 * @brief L1 interrupt status
 *
 *  This API is used to read the Level 1 interrupts status of the specified PHYID.
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access
 *  @param [out] l1_intr_status   Level 1 Interrupt Status
 *
 *  NOTE: This API gives status of Level 1 interrupts.
 *    Each bit of L1 interrupt status output gives interrupt status of one type of interrupt.
 *    It is expected user need to read more details from "External Interrupt Status" register
 *    to call particular L2 interrupts status API(If chip supported).
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_l1_intr_status_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_l1_intr_status_t *l1_intr_status);


/*! \brief 1588 TimeSync config set 
 *
 *  This API is used to config PTP IEEE1588 TimeSync 
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access
 *  @param config         Points to the structure containing 1588 TimeSync config parameters
 *                        (for details see bcm_plp_timesync_config_t in common defines header file)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_config_set(char* chip_name, bcm_plp_access_t phy_info,
                                bcm_plp_timesync_config_t* config);

/*! \brief 1588 TimeSync config get 
 *
 *  This API is used to get PTP IEEE1588 TimeSync config parameters and information
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access
 *  @param config         Points to the structure containing 1588 TimeSync config parameters
 *                        (for details see bcm_plp_timesync_config_t in common defines header file)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_config_get(char* chip_name, bcm_plp_access_t phy_info,
                                bcm_plp_timesync_config_t* config);

/*! \brief 1588 TimeSync enable set 
 *
 *  This API is used to enable/disable PTP IEEE1588 TimeSync
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Represents PHY access
 *  @param flags           See PHYMOD_TS_DIRECTION
 *  @param enable          Timesync enable/disable
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_enable_set(char* chip_name, bcm_plp_access_t phy_info,
                                uint32_t flags, uint32_t enable);

/*! \brief 1588 TimeSync enable get 
 *
 *  This API is used to get PTP IEEE1588 TimeSync enable/disable status
 *  @param chip_name       String representing the chip family name
 *  @param phy_info        Represents PHY access
 *  @param flags           See PHYMOD_TS_DIRECTION
 *  @param enable          Timesync enable/disable
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_enable_get(char* chip_name, bcm_plp_access_t phy_info,
                                uint32_t flags, uint32_t* enable);

/*!
 * bcm_plp_timesync_mpls_set
 *
 * @brief Set timesync MPLS
 *
 * @param  phy_info        Represents PHY access
 * @param  flags           MPLS lable matching direction (1=Rx, 2=Tx, 3=RxTx)
 * @param  enable          Enable/Disable MPLS
 * @param  mpls_ctrl       Pointer to the data structure containing MPLS parameters
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_mpls_set(bcm_plp_access_t phy_info, unsigned int flags,
                          int enable, bcm_plp_timesync_mpls_ctrl_t *mpls_ctrl);

/*!
 * bcm_plp_timesync_mpls_get
 *
 * @brief Get timesync MPLS
 *
 * @param  phy_info        Represents PHY access
 * @param  flags           MPLS lable matching direction (1=Rx, 2=Tx, 3=RxTx)
 * @param  enable          MPLS Enable/Disable status
 * @param  mpls_ctrl       Pointer to the data structure containing MPLS parameters
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_mpls_get(bcm_plp_access_t phy_info, unsigned int flags,
                          int enable, bcm_plp_timesync_mpls_ctrl_t *mpls_ctrl);

/*!
 * bcm_plp_timesync_pch_set
 *
 * @brief Set timesync PCH (packet control header)
 *
 * @param  phy_info        Represents PHY access
 * @param  flags           Reserved for future use
 * @param  pch             Pointer to the data structure containing PCH parameters
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_pch_set(bcm_plp_access_t phy_info,
                         unsigned int flags, bcm_plp_timesync_pch_t *pch);
/*!
 * bcm_plp_timesync_pch_get
 *
 * @brief Get the setting of timesync PCH (packet control header)
 *
 * @param  phy_info        Represents PHY access
 * @param  flags           Reserved for future use
 * @param  pch             Pointer to the data structure containing PCH parameters
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_pch_get(bcm_plp_access_t phy_info,
                         unsigned int flags, bcm_plp_timesync_pch_t *pch);

/*!
 * bcm_plp_timesync_inband_filter_set
 *
 * @brief Set timesync inband filter
 *
 * @param  phy_info        Represents PHY access
 * @param  flags           Rx/Ingress or Tx/Egress, set 1 for Rx, 2 for Tx
 * @param  index           Filter Index, set one of 32 indices in range 0-31
 * @param  config          Filter Config pointer, set using bcm_plp_timesync_inband_filter_ctrl_t
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_inband_filter_set(bcm_plp_access_t phy_info, unsigned int flags,
                                   int index, bcm_plp_timesync_inband_filter_ctrl_t *config);

/*!
 * bcm_plp_timesync_inband_filter_get
 *
 * @brief Get timesync inband filter
 *
 * @param  phy_info        Represents PHY access
 * @param  flags           Rx/Ingress or Tx/Egress, set 1 for Rx, 2 for Tx
 * @param  index           Filter Index, set one of 32 indices in range 0-31
 * @param  config          Filter Config pointer, set using bcm_plp_timesync_inband_filter_ctrl_t
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_inband_filter_get(bcm_plp_access_t phy_info, unsigned int flags,
                                   int index, bcm_plp_timesync_inband_filter_ctrl_t *config);

/*! 
 * bcm_plp_timesync_nco_addend_set
 *
 * @brief Set the frequency control word in nanoseconds
 *
 * @param chip_name       String representing the chip family name
 * @param phy_info        Represents PHY access
 * @param flags           See PHYMOD_TS_DIRECTION
 * @param freq_step       NCO frequency control word (device-specific)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_nco_addend_set(char* chip_name, bcm_plp_access_t phy_info,
                                uint32_t flags, uint32_t freq_step);

/*! 
 * bcm_plp_timesync_nco_addend_get
 *
 * @brief Get the frequency control word in nanoseconds
 *
 * @param chip_name        String representing the chip family name
 * @param  phy_info        Represents PHY access
 * @param  flags           See PHYMOD_TS_DIRECTION
 * @param  freq_step       NCO frequency control word (device-specific)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_nco_addend_get(char* chip_name, bcm_plp_access_t phy_info, uint32_t flags, uint32_t* freq_step);

/*! 
 * bcm_plp_timesync_framesync_mode_set
 *
 * @brief Set framesync mode 
 *
 * @param chip_name       String representing the chip family name
 * @param phy_info        Represents PHY access
 * @param flags           See PHYMOD_TS_DIRECTION
 * @param framesync       Framesync mode
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_framesync_mode_set(char* chip_name, bcm_plp_access_t phy_info, uint32_t flags,
                                    bcm_plp_timesync_framesync_t* framesync);
/*! 
 * bcm_plp_timesync_framesync_mode_get
 *
 * @brief Get framesync mode 
 *
 * @param chip_name        String representing the chip family name
 * @param  phy_info        Represents PHY access
 * @param  flags           See PHYMOD_TS_DIRECTION
 * @param  framesync       Framesync mode
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_framesync_mode_get(char* chip_name, bcm_plp_access_t phy_info, uint32_t flags,
                                    bcm_plp_timesync_framesync_t* framesync);

/*! 
 * bcm_plp_timesync_local_time_set
 *
 * @brief Set local time 
 *
 * @param chip_name       String representing the chip family name
 * @param phy_info        Represents PHY access
 * @param flags           See PHYMOD_TS_DIRECTION
 * @param local_time      Local time (device-specific)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_local_time_set(char* chip_name, bcm_plp_access_t phy_info,
                                uint32_t flags, uint64_t local_time);

/*! 
 * bcm_plp_timesync_local_time_get
 *
 * @brief Get local time 
 *
 * @param chip_name        String representing the chip family name
 * @param  phy_info        Represents PHY access
 * @param  flags           See PHYMOD_TS_DIRECTION
 * @param  local_time      Local time (device-specific)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_local_time_get(char* chip_name, bcm_plp_access_t phy_info,
                                uint32_t flags, uint64_t* local_time);

/*! 
 * bcm_plp_timesync_load_ctrl_set
 *
 * @brief Set load mode for loading shadow registers
 *
 * @param chip_name       String representing the chip family name
 * @param phy_info        Represents PHY access
 * @param flags           See PHYMOD_TS_DIRECTION
 * @param load_once       Load control mask for one-time shadow register load
 * @param load_always     Load control mask for loading shadow register persistently across FrameSync)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_load_ctrl_set(char* chip_name, bcm_plp_access_t phy_info, uint32_t flags,
                               uint32_t load_once, uint32_t load_always);

/*! 
 * bcm_plp_timesync_load_ctrl_get
 *
 * @brief Get load mode for loading shadow registers 
 *
 * @param chip_name       String representing the chip family name
 * @param phy_info        Represents PHY access
 * @param flags           See PHYMOD_TS_DIRECTION
 * @param load_once       Load control mask for one-time shadow register load
 * @param load_always     Load control mask for loading shadow register persistently across FrameSync)
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_load_ctrl_get(char* chip_name, bcm_plp_access_t phy_info, uint32_t flags,
                               uint32_t* load_once, uint32_t* load_always);

/*! 
 * bcm_plp_timesync_timing_control_set
 *
 * @brief Set TimeSync timing control timer/clock/frequency value
 *
 * @param phy_info              PHY access structure
 * @param flags                 reserved for future use
 * @param time_ctrl             .type       =  Timing control type\n
 *                              .time_value =  Timing control value
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_timing_control_set(bcm_plp_access_t phy_info, unsigned int flags,
                                    bcm_plp_timesync_time_value_t *time_ctrl);
/*!
 * bcm_plp_timesync_timing_control_get
 *
 * @brief Get TimeSync timing control timer/clock/frequency value
 *
 * @param phy_info               PHY access structure
 * @param flags                  reserved for future use
 * @param time_ctrl             .type       =  Timing control type\n
 *                              .time_value =  Timing control value\n
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_timing_control_get(bcm_plp_access_t phy_info, unsigned int flags,
                                    bcm_plp_timesync_time_value_t *time_ctrl);

/*!
 * bcm_plp_timesync_link_delay_set
 *
 * @brief Set TimeSync Link Delay
 *
 * @param phy_info              PHY access structure
 * @param flags                 reserved for future use
 * @param linkdelay             .direction  =  1: Rx  (only Rx supported)\n
 *                              .op         =  1: add, 2: subtract\n
 *                              .type       =  PTP message types bitmap\n
 *                              .time_value =  TimeSync link delay value\n
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_link_delay_set(bcm_plp_access_t phy_info, unsigned int flags,
                                bcm_plp_timesync_time_value_t *linkdelay);
/*!
 * bcm_plp_timesync_link_delay_get
 *
 * @brief Get TimeSync Link Delay
 *
 * @param phy_info              PHY access structure
 * @param flags                 reserved for future use
 * @param linkdelay             .direction  =  1: Rx  (only Rx supported)\n
 *                              .op         =  1: add, 2: subtract\n
 *                              .type       =  PTP message types bitmap\n
 *                              .time_value =  TimeSync link delay value\n
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_link_delay_get(bcm_plp_access_t phy_info, unsigned int flags,
                                bcm_plp_timesync_time_value_t *linkdelay);

/*!
 * bcm_plp_timesync_timestamp_offset_set
 *
 * @brief Set TimeSync Tx/Rx AFE countstamp offset
 *
 * @param phy_info              PHY access structure
 * @param flags                 reserved for future use
 * @param ts_offset             .direction  =  0: Tx & Rx, 1: Rx, 2: Tx\n
 *                              .op         =  1: add, 2: subtract\n
 *                              .type       =  PTP message types bitmap\n
 *                              .time_value =  AFE countstamp offset in ns\n
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_timestamp_offset_set(bcm_plp_access_t phy_info, unsigned int flags,
                                      bcm_plp_timesync_time_value_t *ts_offset);
/*!
 * bcm_plp_timesync_timestamp_offset_get
 *
 * @brief Get TimeSync Tx/Rx AFE countstamp offset
 *
 * @param phy_info              PHY access structure
 * @param flags                 reserved for future use
 * @param ts_offset             .direction  =  0: Tx & Rx, 1: Rx, 2: Tx\n
 *                              .op         =  1: add, 2: subtract\n
 *                              .type       =  PTP message types bitmap\n
 *                              .time_value =  AFE countstamp offset in ns\n
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_timestamp_offset_get(bcm_plp_access_t phy_info, unsigned int flags,
                                      bcm_plp_timesync_time_value_t *ts_offset);

/*!
 * bcm_plp_timesync_tx_timestamp_offset_set
 *
 * @brief Set timesync Tx AFE countstamp offset
 *
 * @param chip_name       String representing the chip family name
 * @param phy_info        Represents PHY access
 * @param flags           See PHYMOD_TS_DIRECTION
 * @param ts_offset       Tx AFE countstamp offset in ns
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_tx_timestamp_offset_set(char* chip_name, bcm_plp_access_t phy_info,
                                         uint32_t flags, uint32_t ts_offset);
/*! 
 * bcm_plp_timesync_tx_timestamp_offset_get
 *
 * @brief Get timesync Tx AFE countstamp offset 
 *
 * @param chip_name        String representing the chip family name
 * @param  phy_info        Represents PHY access
 * @param  flags           See PHYMOD_TS_DIRECTION
 * @param  ts_offset       Tx AFE countstamp offset in ns
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_tx_timestamp_offset_get(char* chip_name, bcm_plp_access_t phy_info,
                                         uint32_t flags, uint32_t* ts_offset);

/*! 
 * bcm_plp_timesync_rx_timestamp_offset_set
 *
 * @brief Set timesync Rx AFE countstamp offset 
 *
 * @param chip_name       String representing the chip family name
 * @param phy_info        Represents PHY access
 * @param flags           See PHYMOD_TS_DIRECTION
 * @param ts_offset       Rx AFE countstamp offset in ns
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_rx_timestamp_offset_set(char* chip_name, bcm_plp_access_t phy_info,
                                         uint32_t flags, uint32_t ts_offset);

/*! 
 * bcm_plp_timesync_rx_timestamp_offset_get
 *
 * @brief Get timesync Rx AFE countstamp offset 
 *
 * @param chip_name        String representing the chip family name
 * @param  phy_info        Represents PHY access
 * @param  flags           See PHYMOD_TS_DIRECTION
 * @param  ts_offset       Rx AFE countstamp offset in ns
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_rx_timestamp_offset_get(char* chip_name, bcm_plp_access_t phy_info,
                                         uint32_t flags, uint32_t* ts_offset);

/*!
 * bcm_plp_timesync_time_code_set
 *
 * @brief Set TimeSync Time Code
 *
 * @param phy_info              PHY access structure
 * @param flags                 reserved for future use
 * @param timecode              .seconds     =  second value\n
 *                              .nanoseconds =  nanosecond value\n
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_time_code_set(bcm_plp_access_t phy_info, unsigned int flags,
                               bcm_plp_timesync_timespec_t *timecode);
/*!
 * bcm_plp_timesync_time_code_get
 *
 * @brief Get TimeSync Time Code
 *
 * @param phy_info              PHY access structure
 * @param flags                 reserved for future use
 * @param timecode              .seconds     =  second value\n
 *                              .nanoseconds =  nanosecond value\n
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_time_code_get(bcm_plp_access_t phy_info, unsigned int flags,
                               bcm_plp_timesync_timespec_t *timecode);

/*!
 * bcm_plp_timesync_capture_timestamp_get
 *
 * @brief Capture timesync timestamp
 *
 * @param chip_name        String representing the chip family name
 * @param  phy_info        Represents PHY access
 * @param  flags           See PHYMOD_TS_DIRECTION
 * @param  cap_ts          Capture timestamp
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_capture_timestamp_get(char* chip_name, bcm_plp_access_t phy_info,
                                       uint32_t flags, uint64_t* cap_ts);

/*!
 * bcm_plp_timesync_heartbeat_timestamp_get
 *
 * @brief Get timesync heartbeat
 *
 * @param chip_name        String representing the chip family name
 * @param  phy_info        Represents PHY access
 * @param  flags           See PHYMOD_TS_DIRECTION
 * @param  hb_ts           Heartbeat timestamp
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_heartbeat_timestamp_get(char* chip_name, bcm_plp_access_t phy_info,
                                         uint32_t flags, uint64_t* hb_ts);

/*!
 * bcm_plp_timesync_sopmem_set
 *
 * @brief Set the properties of IEEE1588 SOP_FIFO/SOPmem (start of packet memory)
 *
 * @param phy_info      PHY access structure
 * @param flags         Reserved for future use
 * @param index         Reserved for future use
 * @param sopentry      Points to the structure containing SOPmem entry contents\n
 *                      - lookup_key_mask: select one of 4 PCH Timestamp Capture modes\n
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_sopmem_set(bcm_plp_access_t phy_info, unsigned int flags,
                                int index, bcm_plp_timesync_sopmem_t *sopentry);

/*!
 * bcm_plp_timesync_sopmem_get
 *
 * @brief Retrieve an SOPmem (start of packet memory) entry
 *
 * @param phy_info              PHY access structure
 * @param flags                 0:lookup valid entries, 1:lookup all entries, 2:clear one entry, 4: clear all
 * @param index                 Reserved for future use
 * @param sopentry              Points to the structure containing SOPmem entry contents\n
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timesync_sopmem_get(bcm_plp_access_t phy_info, unsigned int flags,
                                int index, bcm_plp_timesync_sopmem_t *sopentry);

/*!
 * bcm_plp_timestamp_univ_set
 *
 * @brief Set universal timestamp timers.  This is a generic API an it can be used to 
 *        set any type of timestamp timer.  
 *
 * @param  phy_info        Represents PHY access
 * @param  flags           Reserved for future use
 * @param  type            Timer type
 * @param  timeuniv        Timer value and operation
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timestamp_univ_set(bcm_plp_access_t phy_info, unsigned int flags,
                           int type, bcm_plp_timestamp_univ_t *timeuniv);
/*!
 * bcm_plp_timestamp_univ_get
 *
 * @brief Get universal timestamp timers.  This API is used in conjunction with
 *        bcm_plp_timestamp_univ_set.
 *
 * @param  phy_info        Represents PHY access
 * @param  flags           Reserved for future use
 * @param  type            Timer type
 * @param  timeuniv        Timer value and operation
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_timestamp_univ_get(bcm_plp_access_t phy_info, unsigned int flags,
                           int type, bcm_plp_timestamp_univ_t *timeuniv);

/*!
 * bcm_timesync_ptp_action_set
 *
 * @brief Set PTP lookup action mode
 *
 * @param  phy_info        Represents PHY access
 * @param  flags           Reserved for future use
 * @param  direction       1=Rx  2=Tx
 * @param  mode            PTP lookup-action mode (see bcm_plp_timesync_ptp_action_mode_t)
 * @param  user_def        pointer to the data structure containing
 *                         user-defined actions for classified PTP messages
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_timesync_ptp_action_set(bcm_plp_access_t phy_info, unsigned int flags,
                                bcm_plp_timesync_txrx_t  direction,
                                bcm_plp_timesync_ptp_action_mode_t mode, void *user_def);

/*!
 * bcm_timesync_ptp_action_get
 *
 * @brief Get PTP lookup action mode
 *
 * @param  phy_info        Represents PHY access
 * @param  flags           Reserved for future use
 * @param  direction       1=Rx  2=Tx
 * @param  mode            PTP lookup-action mode (see bcm_plp_timesync_ptp_action_mode_t)
 * @param  user_def        pointer to the data structure containing
 *                         user-defined actions for classified PTP messages
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_timesync_ptp_action_get(bcm_plp_access_t phy_info, unsigned int flags,
                                bcm_plp_timesync_txrx_t  direction,
                                bcm_plp_timesync_ptp_action_mode_t *mode, void *user_def);

/*!
 * bcm_plp_timesync_do_sync
 *
 * @brief Force a framesync event 
 *
 * @param chip_name        String representing the chip family name
 * @param phy_info         Represents PHY access
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_timesync_do_sync(char* chip_name, bcm_plp_access_t phy_info);

/*! \brief Configure JFEC
 *
 *  This API is used to configure JFEC
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info <pre> Represents PHY access\n
 *  @param jfec_config    Represent the configuration parameters of JFEC</pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */

int bcm_plp_jfec_config_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_jfec_config_t jfec_config);

/*! \brief Get Configured JFEC
 *
 *  This API is used to get configured JFEC
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info <pre> Represents PHY access\n
 *  @param jfec_config    [out]Represent the configuration parameters of JFEC</pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_jfec_config_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_jfec_config_t *jfec_config);

/*! \brief Configure KP4 FEC
 *
 *  This API is used to configure KP4 FEC and KP4 PRBS
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info <pre> Represents PHY access\n
 *  @param kp4_fec_config    Represent the configuration parameters of kp4</pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_kp4_fec_config_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_kp4_fec_config_t kp4_fec_config);

/*! \brief Get Configured KP4 FEC
 *
 *  This API is used to get configured KP4 and KP4 PRBS
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info <pre> Represents PHY access\n
 *  @param kp4_fec_config    Represent the configuration parameters of kp4</pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_kp4_fec_config_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_kp4_fec_config_t *kp4_fec_config);


/*! \brief Get KP4/JFEC status
 *
 *  This API is used to get status of KP4 / JFEC
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info <pre> Represents PHY access\n
 *  @param fec_status   Status of KP4/JFEC fec</pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */

int bcm_plp_fec_status(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_fec_status_t *fec_status);

/*! \brief Core Diagnostics
 *
 *  This API is used to retrieve Core Diagnostics of a core
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info <pre> Represents PHY access\n
 *  @param core_diag      [OUT]Attributes for core diagnosis </pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_core_diagnostics_get(char* chip_name, bcm_plp_access_t phy_info,  bcm_plp_core_diagnostics_t* core_diag);

/*!
 * bcm_avs_config_set
 *
 * @brief AVS configuration
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info <pre> Represents PHY access\n
 *  @param [in]  avs_config      AVS configuration </pre>
 */
int bcm_plp_avs_config_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_avs_config_t avs_config);

/*!
 * bcm_plp_avs_config_get
 *
 * @brief AVS configuration
 *
 * @param chip_name      String representing the chip family name
 * @param phy_info <pre> Represents PHY access\n
 * @param [out]  avs_config      AVS configuration </pre>
 */
int bcm_plp_avs_config_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_avs_config_t* avs_config);

/*!
 * bcm_plp_avs_status_get
 *
 * @brief AVS configuration
 *
 * @param chip_name      String representing the chip family name
 * @param phy_info <pre> Represents PHY access\n
 * @param [out]  avs_status      AVS configuration status </pre>
 */
int bcm_plp_avs_status_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_avs_config_status_t* avs_status);

/*!
 * bcm_plp_prbs_error_inject_set
 *
 * @brief Set prbs error injection
 *
 * @param chip_name      String representing the chip family name
 * @param phy_info <pre> Represents PHY access\n
 * @param prbs_error_inject   - prbs error inject </pre>
 */
int bcm_plp_prbs_error_inject_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_prbs_error_inject_t prbs_error_inject);

/*!
 * bcm_plp_logical_lane_set
 *
 * @brief Map logical lanes to physical lane Tx and Rx. User should
 *        call this API twice to map system and line lanes.
 *
 * @param chip_name      String representing the chip family name
 * @param phy_info <pre> Represents PHY access\n
 * @param [in] logical_lane  - Represents logical lane mapping list </pre>
 */
int bcm_plp_logical_lane_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_logical_lane_map_t logical_lane);

/*!
 * bcm_plp_logical_lane_get
 *
 * @brief Get mapped physical lane Tx and Rx.
 *
 * @param chip_name      String representing the chip family name
 * @param phy_info <pre> Represents PHY access\n
 * @param [out] logical_lane  - Represents logical lane mapping list </pre>
 */
int bcm_plp_logical_lane_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_logical_lane_map_t *logical_lane);


/*! 
 *  bcm_plp_prbs_error_analyzer_proj
 *
 *  @brief Display PRBS Error Analyzer Projection 
 *
 *  The Error Analyzer Projection API observes the number of frame errors generated based on hist_threshold 
 *  value programmed for the given time duration,
 *
 *  NOTE: This feature is enabled only if PRBS Checker is configured and enabled
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info <pre> Represents PHY access\n
 *  @param prbs_error_fec_size    Defines the size of the FEC frames in bits\n
 *  @param hist_errcnt_thresh     Histogram Error Threshold (range [3-8]). Counts the number of errors in frames for x, x+1,..,x+7 errors in the FEC frames\n
 *  @param timeout_s     Time (in seconds) for which the PRBS errors are accumulated\n</pre>
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_prbs_error_analyzer_proj(char *chip_name, bcm_plp_access_t phy_info, uint16_t prbs_error_fec_size, uint8_t hist_errcnt_thresh, uint32_t timeout_s);

/*!
 *  bcm_plp_dsrds_firmware_lane_config_set
 *
 *  This API is used to set DSP SerDes lane config parameter such as DFE settings.
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access\n
 *  @param firmware_lane_config   Represents lane config parameters\n
 *
 *                 DfeOn \n
 *                     0 - No dfe mode
 *                     1 - dfe mode
 *                 AnEnabled\n
 *                     1 - Autonegotiation enabled\n
 *                     0 - Autonegotiation disabled\n
 *                 MediaType\n
 *                     0 - bmplpFirmwareMediaTypePcbTraceBackPlane\n
 *                     1 - bcmplpFirmwareMediaTypeCopperCable\n
 *                     2 - bcmplpFirmwareMediaTypeOptics\n
 *                 AutoPeakingEnable \n
 *                     1  - Enable, 0 - Disable : Auto peaking algorithm in copper mode link training
 *                 OppositeCdrFirst \n
 *                     0 - Start link training firstly, then check opposite cdr_lock status
 *                     1 - Wait for opposite cdr_lock is ready before link training start \n
 *                 DcWanderMu \n
 *                     Range is 0-4 : Step size for baseline wander on rx data path \n
 *                 ExSlicer \n
 *                     0 - No override (default)
 *                     1 - Use regular slicer
 *                     2 - Use extended slicer
 *                 LinkTrainingReStartTimeOut \n
 *                     1 - Link Training restart timeout enable
 *                 LinkTrainingCL72_CL93PresetEn \n
 *                     LT RX send cl72/cl93 preset request:
 *                     0:Disable (non-IEEE compatible mode)
 *                     1: Enable(IEEE compatible mode, default value)
 *                 LinkTraining802_3CDPresetEn \n
 *                     LT RX send 802.3cd preset1 request:
 *                     0:Disable (non-IEEE compatible mode)
 *                     1: Enable (IEEE compatible mode, default value)
 *                 LpDfeOn \n
 *                     0 - No Low power dfe mode
 *                     1 - Low power dfe mode
 *                 AnTimer \n
 *                     0 - IEEE standard 3s link inhibit timer
 *                     1 - 6s  link inhibit timer
 *                     Applicable only for PAM4 modes
 *                TxSquelchOrPrbs \n
 *                     0 - Squelch TX
 *                     1 - Send PRBS58
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */

int bcm_plp_dsrds_firmware_lane_config_set(char *chip_name, bcm_plp_access_t phy_info, bcm_plp_dsrds_firmware_lane_config_t firmware_lane_config);

/*!
 *  bcm_plp_dsrds_firmware_lane_config_get
 *
 *  This API is used to set DSP SerDes lane config parameter such as DFE settings.
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info       Represents PHY access\n
 *  @param firmware_lane_config   Represents lane config parameters\n
 *
 *                 DfeOn \n
 *                     0 - No dfe mode
 *                     1 - dfe mode
 *                 AnEnabled\n
 *                     1 - Autonegotiation enabled\n
 *                     0 - Autonegotiation disabled\n
 *                 MediaType\n
 *                     0 - bmplpFirmwareMediaTypePcbTraceBackPlane\n
 *                     1 - bcmplpFirmwareMediaTypeCopperCable\n
 *                     2 - bcmplpFirmwareMediaTypeOptics\n
 *                 AutoPeakingEnable \n
 *                     1  - Enable, 0 - Disable : Auto peaking algorithm in copper mode link training
 *                 OppositeCdrFirst \n
 *                     0 - Start link training firstly, then check opposite cdr_lock status
 *                     1 - Wait for opposite cdr_lock is ready before link training start \n
 *                 DcWanderMu \n
 *                     Range is 0-4 : Step size for baseline wander on rx data path \n
 *                 ExSlicer \n
 *                     0 - No override (default)
 *                     1 - Use regular slicer
 *                     2 - Use extended slicer
 *                 LinkTrainingReStartTimeOut \n
 *                     1 - Link Training restart timeout enable
 *                 LinkTrainingCL72_CL93PresetEn \n
 *                     LT RX send cl72/cl93 preset request:
 *                     0:Disable (non-IEEE compatible mode)
 *                     1: Enable(IEEE compatible mode, default value)
 *                 LinkTraining802_3CDPresetEn \n
 *                     LT RX send 802.3cd preset1 request:
 *                     0:Disable (non-IEEE compatible mode)
 *                     1: Enable (IEEE compatible mode, default value)
 *                 LpDfeOn \n
 *                     0 - No Low power dfe mode
 *                     1 - Low power dfe mode
 *                 AnTimer \n
 *                     0 - IEEE standard 3s link inhibit timer
 *                     1 - 6s  link inhibit timer
 *                     Applicable only for PAM4 modes
 *                TxSquelchOrPrbs \n
 *                     0 - Squelch TX
 *                     1 - Send PRBS58
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */

int bcm_plp_dsrds_firmware_lane_config_get(char *chip_name, bcm_plp_access_t phy_info, bcm_plp_dsrds_firmware_lane_config_t* firmware_lane_config);

/*!
 *
 * @brief This API is used to set SyncE Configuration on the PHY
 *
 *  @param chip_name  String representing the chip family name
 *  @param phy_info   Represents PHY access\n
 *  @param [in] synce_cfg  Represents SyncE config parameters\n
 *      clkGenSquelchCfg - Clock Generation and Squelch Mode Configruation.\n
 *          -bcmplpClkGenSquelchDisable - Disable Clk Gen and Squelch.\n
 *          -bcmplpClkGenEnSquelchNone - Enable Clk Gen only, no squelch needed (Clock is always sent out)\n
 *          -bcmplpClkGenEnSquelchLOS - Enable Clk Gen and Squelch clock on Loss of Signal (LOS)\n
 *          -bcmplpClkGenEnSquelchLOL - Enable Clk Gen with Squelch clock on Loss of Lock (LOL)\n
 *          -bcmplpClkGenSquelchLOSOrLOL - Enable Clk Gen with Squelch clock on Loss of Signal (LOS) or Loss of Lock (LOL)\n
 *          -bcmplpClkGenSquelchForce - Enable Clk Gen with force Squelch\n
 *          ** 10G copper PHYs support ClkGenSquelchDisable & ClkGenEnSquelchNone only\n
 *               and only need the parameter 'rclk_out_pin_sel' below. Other parameters are not supported.
 *      recoveredClkLane - Recovered Clock Lane selection.\n
 *          -bcmplpRecoveredClkLane0 to bcmplpRecoveredClkLane15 - Select Lane 0 - 15 for recovered Clock Generation.\n
 *      squelchMonitorLanemap - Package Lanes that need to be monitored for Loss of Signal or Loss of Line.\n
 *          -Valid values are 0x1 to 0xF.\n
 *      divider - Divider selection to apply on Line/Lane rate before outputting clock.\n
 *          -bcmplpDivider20   - Divide by 20\n
 *          -bcmplpDivider40   - Divide by 40\n
 *          -bcmplpDivider80   - Divide by 80\n
 *          -bcmplpDivider160  - Divide by 160\n
 *          -bcmplpDivider400  - Divide by 400\n
 *          -bcmplpDivider1000 - Divide by 1000\n
 *          -bcmplpDivider64   - Divide by 64 \n
 *          -bcmplpDivider128  - Divide by 128\n
 *          -bcmplpDivider256  - Divide by 256\n
 *          -bcmplpDivider512  - Divide by 512\n
 *          -bcmplpDivider1024 - Divide by 1024\n
 *          -bcmplpDivider2048 - Divide by 2048\n
 *          -bcmplpDivider4096 - Divide by 4096\n
 *          -bcmplpDivider8192 - Divide by 8192\n
 *          -bcmplpDivider32   - Divide by 32\n
 *          -bcmplpDivider120  - Divide by 120\n
 *          -bcmplpDivider240  - Divide by 240\n
 *          -bcmplpDivider520  - Divide by 520\n
 *          -bcmplpDivider2040 - Divide by 2040\n
 *          -bcmplpDivider4080 - Divide by 4080\n
 *          -bcmplpDivider1    - Divide by 1\n
 *          -bcmplpDivider2    - Divide by 2\n
 *          -bcmplpDivider4    - Divide by 4\n
 *          -bcmplpDivider8    - Divide by 8\n
 *          -bcmplpDivider16   - Divide by 16\n
 *          -bcmplpDivider66   - Divide by 66\n
 *          -bcmplpDivider82p5 - Divide by 82.5\n
 *          -bcmplpDivider528  - Divide by 528\n
 *          ** Not all dividers are supported on each phy.\n
 *             - Dividers supported by Europa family are:\n
 *                  20, 40, 80, 160, 400, 1000\n
 *             - Dividers supported by Millenio family are:\n
 *                  Single-ended ports -> 512, 1024, 2048, 4096\n
 *                  Differential ports -> 32, 64, 128, 256, 512, 1024, 2048, 4096 \n
 *             - Dividers supported by Aperta family are:\n
 *                  Single-ended ports -> 80, 120, 240, 520, 1000, 2040, 4080\n
 *                  Differential ports -> 32, 64, 128, 256, 512, 1024, 2048, 4096\n
 *             - Dividers supported by Barchetta family are:\n
 *                   1, 2, 4, 8 (It further divides the recovered clock by 20)
 *             - Dividers supported by Miura family are:
 *                  10G LRM Interface    -> 66, 82.5, 528
 *                  All other Interfaces -> 16, 64, 66, 82.5, 528
 *             - Dividers supported by Quadra28 family are:
 *                  LRM interface        -> 66
 *                  All other interfaces -> 16, 20, 64, 66
 *      rclk_out_pin_sel - Recovered Clock output pin selection\n
 *          -bcmplpRclkPin0 - rclk pin 0 \n
 *          -bcmplpRclkPin1 - rclk pin 1 \n
 *          -bcmplpRclkPin2 - rclk pin 2 \n
 *          ** Note: Aperta family supports Single Ended and Differential Outputs.\n
 *             - Single Ended Outputs can be configured using bcmplpRclkPin1 and bcmplpRclkPin2.\n
 *             - Differential Output can be configured using bcmplpRclkPin0.\n
 *          ** 10G copper PHYs support rclk pin 0 & 1 only.\n
 *      rclk_if_side - Indicates if the recovered clock lane is on line side  or sys side\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_synce_config_set(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_synce_cfg_t* synce_cfg);

/*!
 *
 * @brief This API is used to get SyncE Configuration from the PHY.
 *
 *  @param chip_name  String representing the chip family name
 *  @param phy_info   Represents PHY access\n
 *  @param synce_cfg  [in/out] Represents SyncE config parameters\n
 *      clkGenSquelchCfg - Clock Generation and Squelch Mode Configruation.\n
 *          -bcmplpClkGenSquelchDisable - Disable Clk Gen and Squelch.\n
 *          -bcmplpClkGenEnSquelchNone - Enable Clk Gen only, no squelch needed (Clock is always sent out)\n
 *          -bcmplpClkGenEnSquelchLOS - Enable Clk Gen and Squelch clock on Loss of Signal (LOS)\n
 *          -bcmplpClkGenEnSquelchLOL - Enable Clk Gen with Squelch clock on Loss of Lock (LOL)\n
 *          -bcmplpClkGenSquelchLOSOrLOL - Enable Clk Gen with Squelch clock on Loss of Signal (LOS) or Loss of Lock (LOL)\n
 *          -bcmplpClkGenSquelchForce - Enable Clk Gen with force Squelch\n
 *      recoveredClkLane - Recovered Clock Lane selection.\n
 *          -bcmplpRecoveredClkLane0 to bcmplpRecoveredClkLane15 - Select Lane 0 - 15 for recovered Clock Generation.\n
 *      squelchMonitorLanemap - Package Lanes that need to be monitored for Loss of Signal or Loss of Line.\n
 *          -Valid values are 0x1 to 0xF.\n
 *      divider - Divider selection to apply on Line/Lane rate before outputting clock.\n
 *          -bcmplpDivider20 - Divide by 20\n
 *          -bcmplpDivider40 - Divide by 40\n
 *          -bcmplpDivider80 - Divide by 80\n
 *          -bcmplpDivider160 - Divide by 160\n
 *          -bcmplpDivider400 - Divide by 400\n
 *          -bcmplpDivider1000 - Divide by 1000\n
 *          -bcmplpDivider64  - Divide by 64 \n
 *          -bcmplpDivider128  - Divide by 128\n
 *          -bcmplpDivider256  - Divide by 256\n
 *          -bcmplpDivider512  - Divide by 512\n
 *          -bcmplpDivider1024 - Divide by 1024\n
 *          -bcmplpDivider2048 - Divide by 2048\n
 *          -bcmplpDivider4096 - Divide by 4096\n
 *          -bcmplpDivider8192 - Divide by 8192\n
 *          -bcmplpDivider32   - Divide by 32\n
 *          -bcmplpDivider120  - Divide by 120\n
 *          -bcmplpDivider240  - Divide by 240\n
 *          -bcmplpDivider520  - Divide by 520\n
 *          -bcmplpDivider2040 - Divide by 2040\n
 *          -bcmplpDivider4080 - Divide by 4080\n
 *          -bcmplpDivider1    - Divide by 1\n
 *          -bcmplpDivider2    - Divide by 2\n
 *          -bcmplpDivider4    - Divide by 4\n
 *          -bcmplpDivider8    - Divide by 8\n
 *          -bcmplpDivider16,  - Divide by 16\n
 *          -bcmplpDivider66,  - Divide by 66\n
 *          -bcmplpDivider82p5,- Divide by 82.5\n
 *          -bcmplpDivider528, - Divide by 528\n
 *      Not all dividers are supported on each phy.\n
 *      - Dividers supported by Europa family are:\n
 *          20, 40, 80, 160, 400, 1000\n
 *      - Dividers supported by Millenio family are:\n
 *          Single-ended ports -> 512, 1024, 2048, 4096\n
 *          Differential ports -> 32, 64, 128, 256, 512, 1024, 2048, 4096\n
 *      - Dividers supported by Aperta family are:\n
 *          Single-ended ports -> 80, 120, 240, 520, 1000, 2040, 4080\n
 *          Differential ports -> 32, 64, 128, 256, 512, 1024, 2048, 4096\n
 *      - Dividers supported by Barchetta family are:\n
 *           1, 2, 4, 8 (It further divides the recovered clock by 20)
 *      - Dividers supported by Miura family are:
 *          10G LRM Interface    -> 66, 82.5, 528
 *          All other Interfaces -> 16, 64, 66, 82.5, 528
 *      - Dividers supported by Quadra28 family are:
 *          LRM interface        -> 66
 *          All other interfaces -> 16, 20, 64, 66
 *      rclk_out_pin_sel - Recovered Clock output pin selection\n
 *          -bcmplpRclkPin0 - rclk pin 0 \n
 *          -bcmplpRclkPin1 - rclk pin 1 \n
 *          -bcmplpRclkPin2 - rclk pin 2 \n
 *      rclk_if_side - Indicates if the recovered clock lane is on line side  or sys side\n
 *
 *  @return SUCCESS(0) for success. Refer to bcm_plp_error_codes for failure.
 */
int bcm_plp_synce_config_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_synce_cfg_t* synce_cfg);

/*! \brief AN Remote Ability get 
 *
 *  This API is used to get link partner AN ability  
 *
 *  @param chip_name      String representing the chip family name
 *  @param phy_info <pre>       Represents PHY access\n
 *  @param fec_ability          [OUT] Represent FEC ability\n
 *                              0   = Hardware default \n
 *                              1   = FEC Ability\n
 *                              2   = FEC requested
 *                              4   = FEC 91/RS FEC Ability/Capable \n
 *                              8   = FEC 91/RS FEC requested \n
 *                              0x10 = RS FEC 528
 *                              0x20 = RS FEC 544
 *                              0x40 = RS FEC 272
 *	                            0x8000 = NONE or NO FEC \n
 *  @param pause_ability        [OUT] Represent pause ability\n
 *                              0   = Hardware default \n
 *                              0x40  = AN_CAPABILITIES_SYMM_PAUSE \n
 *                              0x80  = AN_CAPABILITIES_ASYM_PAUSE </pre>
 *  @param an_config            This parameter is used to get master lane and CL72 enable/disable status\n 
 *  an_config.master_lane        - NA - 
 *  an_config.cl72_en            - NA -
 * an_config.tech_ability       [OUT]   Represents 32-bit tech ability\n
 *                              1 = AN_CAP_1G_KX\n
 *                              2 = AN_CAP_10G_KX4\n
 *                              4 = AN_CAP_10G_KR\n
 *                              8 = AN_CAP_40G_KR4\n
 *                              0x10 = AN_CAP_40G_CR4\n
 *                              0x20 = AN_CAP_100G_CR10\n
 *                              0x40 = AN_CAP_100G_CR4\n
 *                              0x80 = AN_CAP_100G_KR4\n
 *                              0x1000 = AN_CAP_25G_KRS1[IEEE]\n
 *                              0x2000 = AN_CAP_25G_CRS1[IEEE]\n
 *                              0x4000 = AN_CAP_25G_KR[IEEE]\n
 *                              0x8000 = AN_CAP_25G_CR[IEEE]\n
 *                              0x100 = AN_CAP_50G_KR2[Consortium]\n
 *                              0x200 = AN_CAP_50G_CR2[Consortium]\n
 *                              0x400 = AN_CAP_25G_KR1[Consortium]\n
 *                              0x800 = AN_CAP_25G_CR1[Consortium]\n
 *                              0x10000 = AN_CAP_50G_CR_KR\n
 *                              0x20000 = AN_CAP_100G_CR2_KR2\n
 *                              0x40000 = AN_CAP_200G_CR4_KR4\n
 *                              0x80000 = AN_CAP_50G_KP\n
 *                              0x100000 = AN_CAP_100G_KP2\n
 *                              0x200000 = AN_CAP_200G_KP4\n
 *                              0x400000 = AN_CAP_400G_CR8_KR8\n
 *                              0x800000 = AN_CAP_50G_CR1_KR1[Consortium] \n
 *                              0x1000000 =  AN_CAP_BAM_50G_CR1_KR1[Proprietary] \n
 *                              0x2000000 = AN_CAP_BAM_50G_CR2_KR2[Proprietary] \n
 *                              0x4000000 = AN_CAP_BAM_100G_CR2_KR2[Proprietary] \n
 *                              0x8000000 = AN_CAP_BAM_100G_CR4_KR4[Proprietary] \n
 *                              0x10000000 = AN_CAP_BAM_200G_CR4_KR4[Proprietary] \n
 *                              0x20000000 = AN_CAP_BAM_400G_CR8_KR8[Proprietary] \n
 *                              0x40000000 = CL37_10M \n  
 *                              0x80000000 = CL37_100M \n 
 *
 *  an_config.tech_ability_ext  [OUT]   Represents 32-bit tech ability extension\n
 *                              bcmplpAnCapBAM_20G_CR1 = 0x1 \n
 *                              bcmplpAnCapBAM_20G_KR1 = 0x2 \n
 *                              bcmplpAnCapBAM_20G_CR2 = 0x4 \n
 *                              bcmplpAnCapBAM_20G_KR2 = 0x8 \n
 *                              bcmplpAnCapBAM_25G_CR1 = 0x10 \n
 *                              bcmplpAnCapBAM_25G_KR1 = 0x20 \n
 *                              bcmplpAnCapBAM_40G_CR2 = 0x40 \n
 *                              bcmplpAnCapBAM_40G_KR2 = 0x80 \n
 *                              bcmplpAnCapBAM_50G_CR4 = 0x100 \n
 *                              bcmplpAnCapBAM_50G_KR4 = 0x200 \n
 *                              CL37_1000M_SGMII = 0x40000000 \n
 *                              CL37_1000M = 0x80000000 \n
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int
bcm_plp_autoneg_remote_ability_get(char* chip_name, bcm_plp_access_t phy_info, unsigned short *fec_ability, 
                               unsigned short *pause_ability, bcm_plp_an_config_t* an_config);

/*!
 * @brief      bcm_plp_pcs_status_get
 * @details    This API is used to get PCS status dump
 *
 * @param chip_name  String representing the chip family name
 * @param  phy_info  Represents PHY access\n
 * @param  pcs_status: PCS status dump
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_pcs_status_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pcs_status_t* pcs_status);

/*!
 * bcm_plp_pattern_enable_set
 *
 * @brief Set pattern state
 * 
 * @param chip_name   String representing the chip family name
 * @param phy_info    [in] Represents PHY access
 * @param pattern     [in] Pattern Configuration
 *
 * @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */          
int bcm_plp_pattern_enable_set(char* chip_name, bcm_plp_access_t phy_info, const bcm_plp_pattern_t *pattern);

/*!
 * bcm_plp_pattern_enable_get
 *
 * @brief Get pattern state
 *
 * @param chip_name   String representing the chip family name
 * @param phy_info    [in] Represents PHY access
 * @param pattern     [in/out] Pattern Configuration
 *
 * @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_pattern_enable_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pattern_t *pattern);

/*!
 * bcm_plp_fw_init_params_get
 *
 * @brief Get the firmware init params configured during bcm_init_fw_bcast
 *
 * @param chip_name       String representing the chip family name
 * @param phy_info        [in]  Represents phy access
 * @param fw_init_params  [out] Firmware init params, void pointer specific to chip fw_init_params
 *
 * @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_fw_init_params_get(char* chip_name, bcm_plp_access_t phy_info, void* const fw_init_params);

/*!
 * bcm_plp_srds_diag_access_enable
 *
 * @brief Enables serdes diagnostics access.
 * @details This API can be used to read/write Registers and RAM variables which are not available directly.
 * It also provides a way to insert breakpoints in the program for debug purposes.
 *
 * @param chip_name       String representing the chip family name
 * @param phy_info        [in] Represents PHY access
 * @param diag_access_cfg [in] Pointer to a bcm_plp_srds_diag_access_cfg_t structure to enable serdes diag  access
 *
 * @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_srds_diag_access_enable(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_srds_diag_access_cfg_t *diag_access_cfg);

/*!
 * bcm_plp_phy_pai_info_get
 *
 * @brief Provides chip/PAI specific information
 * @details This API is used by BRCM PAI package to access chip specific information.
 *
 * @param chip_name       [in] String representing the chip family name
 * @param phy_info        [in] Structure for phy access information
 * @param operation       [in] Indicates whether to convert info from PAI to EPDM or vice versa
 * @param pai_cfg         [in/out] Structure with chip information
 * @param epdm_data       [in/out] Pointer to chip specific data 
 *
 * @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_phy_pai_info_get(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_pai_phy_op_t operation, bcm_plp_pai_phy_config_t *pai_cfg, void* epdm_data);

/*!
 * bcm_plp_phy_stats
 *
 * @brief Get or Enable PHY statistics counters.
 * @details This API can be used to enable statistics and to get one or more PHY statistics from the PHY. Supported only on applicable PHYs
 *
 * @param chip_name       [in] String representing the chip family name
 * @param phy_info        [in] PHY access structure
 * @param op_type         [in] PHY MIB stats operation
 * @param stat_id         [in] Array of statistics identifiers defined in bcm_plp_mib_stat_type_t
 * @param stats_count     [in] Number of statistics counters to be read.
 * @param stats_p         [out] Pointer to a memory location to save statistics values.
 *     It is user’s responsibility to provide valid memory to return requested statistics counters.
 *
 * @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_phy_stats(char* chip_name, bcm_plp_access_t phy_info, bcm_plp_mib_stat_operation_t op_type, unsigned int *stat_id,
    unsigned int stats_count, plp_uint64_t *stats_p);
