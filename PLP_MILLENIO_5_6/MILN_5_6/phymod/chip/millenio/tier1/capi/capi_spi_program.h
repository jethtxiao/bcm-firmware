/**
 *
 * @file    capi_spi_program.h
 * @author  Firmware Team
 * @date     12/11/2017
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
#ifndef CAPI_SPI_PROGRAM_H
#define CAPI_SPI_PROGRAM_H

#ifdef __cplusplus
extern "C" {
#endif

#define  SPIF_INDIRECT_BASE     0x21000000
/*#define SPIF_RLEN SPIF_INDIRECT_BASE+0x88*/

#define SPI_BLOCK_SIZE           64
#define IMAGE_DOWNLOAD_BASE      0x00000000

#define SPIF_WFIFO_BASE SPIF_INDIRECT_BASE+0x00
#define SPIF_RFIFO_BASE SPIF_INDIRECT_BASE+0x00

#define CHIP_TOP_SPI_PROGRAM_COMMAND_REG     0x2ffc0
#define CHIP_TOP_SPI_PROGRAM_BUFFER_1_LOCATION_REG  0x2ffc4
#define CHIP_TOP_SPI_PROGRAM_BUFFER_2_LOCATION_REG  0x2ffc8
#define CHIP_TOP_SPI_PROGRAM_BLOCK_SIZE_REG         0x2ffcc
   
#define CHIP_TOP_SPI_PROGRAM_BUFFER_1_STATUS_REG   0x2ffd0
#define CHIP_TOP_SPI_PROGRAM_BUFFER_2_STATUS_REG   0x2ffd4
#define CHIP_TOP_SPI_BLOCK_SIZE  0x200
#define CHIP_TOP_SPI_BUFFER1_LOCATION 0x2f800
#define CHIP_TOP_SPI_BUFFER2_LOCATION 0x2fA00

#define WREN 6
#define WRDI 4
#define RDSR 5
#define WRSR 1
#define READ 3
#define CHIP_ERASE   0xC7
#define RDID         0x9F
#define RDID_LEN     0x3
#define MX25R2035F   0xC22812 /* MXIC 256KB flash: tested*/
#define MX25U4033E   0xC22533 /* MXIC 512KB flash: tested*/
#define SST25WF040   0x621613 /* Microchip SST25WF040 */

return_result_t plp_millenio_spi_eeprom_ready(capi_phy_info_t* phy_info_ptr);
return_result_t _plp_millenio_capi_fw_upgrade(capi_phy_info_t* phy_info_ptr,
    const uint32_t* wholeimage_spi_ptr, uint32_t whole_size);
return_result_t plp_millenio_read_flash_device_id(capi_phy_info_t* phy_info_ptr_in, uint8_t* dev_id_ptr);
return_result_t plp_millenio_spi_flash_rdsr_poll(capi_phy_info_t* phy_info_ptr, uint32_t max_count, uint32_t expect_value);
return_result_t plp_millenio_spi_flash_erase(capi_phy_info_t* phy_info_ptr);
#ifdef __cplusplus
}
#endif

#endif
