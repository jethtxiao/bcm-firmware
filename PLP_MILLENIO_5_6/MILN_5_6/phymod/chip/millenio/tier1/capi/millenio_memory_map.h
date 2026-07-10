/****************************************************************************
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
****************************************************************************/

/**
  *        Estoque Memory Map Header File 
  * @file   estoque_memory_map.h
  * @author Wendy
  * @date 09-10-2017
  * @brief
  */

#ifndef MILLENIO_MEMORY_MAP_H
#define MILLENIO_MEMORY_MAP_H

/* PLANNED: This file is copied from Estoque for compiling the code
 * !!! THIS NEEDS TO BE FIXED FOR MILLENIO !!!
 */

#define FM_BH_PROFILE_START_ADDRESS 0x0002BC00
#define FM_BH_PROFILE_MAX_SIZE 0x800
#define FM_BH_PROFILE_UUID  0xfa6010d7

#define FM_CW_PROFILE_START_ADDRESS 0x0002C410
#define FM_CW_PROFILE_MAX_SIZE 0xA00
#define FM_CW_PROFILE_UUID  0x36f626e8

#define FM_LW_PROFILE_START_ADDRESS 0x0002E710
#define FM_LW_PROFILE_MAX_SIZE 0x1100
#define FM_LW_PROFILE_UUID  0x82d8e461

#ifdef PLANNED
#define NUM_OF_TRACE_POINT_PER_LANE 8
#define TRACE_BUFFER_BASE_INGRESS   0x2FB00  /* 4 lane * 2 direction  * 2 words *NUM_OF_TRACE_POINT_PER_LANE */
#define TRACE_BUFFER_BASE_EGRESS   (0x2FB00 + (4 *  NUM_OF_TRACE_POINT_PER_LANE * 8))
#endif
#define NUM_OF_TRACE_POINT_PER_GENERAL 16
#define TRACE_BUFFER_BASE_GENERAL   0x2FA00

#define TRACE_BUFFER_GLOBAL         0x2F900
#define GLOBAL_TRACE_BUFFER_SIZE    64

#define TRACE_BUFFER_LANE         0x2FB00
#define LANE_TRACE_BUFFER_SIZE    32

#define CHIP_TOP_SPI_PROGRAM_COMMAND_REG     0x2ffc0
#define CHIP_TOP_SPI_PROGRAM_BUFFER_1_LOCATION_REG  0x2ffc4
#define CHIP_TOP_SPI_PROGRAM_BUFFER_2_LOCATION_REG  0x2ffc8
#define CHIP_TOP_SPI_PROGRAM_BLOCK_SIZE_REG         0x2ffcc
   
#define CHIP_TOP_SPI_PROGRAM_BUFFER_1_STATUS_REG   0x2ffd0
#define CHIP_TOP_SPI_PROGRAM_BUFFER_2_STATUS_REG   0x2ffd4
#define CHIP_TOP_SPI_DEBUG   0x2ffa0    /* until 0x2ffbc */
#define AVS_DEBUG_TINE       0x2ffd8
/*  DATA_RAM_BSS_lw 0x0002E710  FIXED 0x1100   ; DATA Ram*/
#define AVS_DEBUG_REG_1        0x2ff90
#define AVS_DEBUG_REG_2        0x2ff94
#define AVS_DEBUG_REG_3        0x2ff98

#define AVS_DEBUG_VCONV_REG       0x2ff8C
#ifdef CHIP_81118
/* Firmware BSS region start address and size, should match DATA_RAM in loader script (estoque_m0_spi.scat) */
#define FM_BSS_REGION_START_ADDRESS 0x2A000
/* size is from data sram region to firware profile, now is from 0x2A000 to firmware profile */
#define FM_BSS_REGION_MAX_SIZE 0x3600
#endif

#endif
