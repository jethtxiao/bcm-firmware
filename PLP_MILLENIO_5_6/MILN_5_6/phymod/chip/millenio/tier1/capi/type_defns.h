/****************************************************************************
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
****************************************************************************/

/**
 *        CHAL type define header fil e
 *
 * @file type_defns.h
 * @author $Id$
 * @date 12-8-2016
 * @brief This file includes type define header file
 */

#ifndef TYPEDEF_H
#define TYPEDEF_H

#ifdef __linux
#include <phymod/phymod.h>
#endif

#ifndef __linux
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed char int8_t;
typedef signed short int16_t;
typedef signed int int32_t;
#endif
typedef signed char int8_t;

/**
 * For Big Endian processor Enable this
 */
#ifdef __linux

#ifdef BE_HOST
#define IS_BIG_ENDIAN    (1)
#define IS_LITTLE_ENDIAN (0)
#else
#define IS_BIG_ENDIAN    (0)
#define IS_LITTLE_ENDIAN (1)
#endif

#if  IS_BIG_ENDIAN
#ifndef CAPI_IS_BIG_ENDIAN
#define CAPI_IS_BIG_ENDIAN
#endif /*CAPI_IS_BIG_ENDIAN*/
#endif

#endif

/*#define UINT16_MAX (65535U) */

typedef enum return_result_e {
    RR_ERROR = -255, /*!< Error Category                  */
    RR_ERROR_UNKNOWN, /*!< Unknown Error                   */
    RR_ERROR_NOT_INITIALIZED, /*!< Not Initialized Error           */
    RR_ERROR_INITIALIZATION, /*!< Initialization Error            */
    RR_ERROR_WRONG_INPUT_VALUE, /*!< Wrong Input Value Error         */
    RR_ERROR_SYSTEM_UNAVAILABLE, /*!< System Unavailable Error        */

    RR_ERROR_BOUNDS, /*!< Failed Bounds Check             */
    RR_ERROR_FEATURE_NOT_SUPPORTED, /*!< Not available or not supported> */
    RR_ERROR_GLOBAL_FAULT, /*!< Global fault, such as pll_lol> */
    RR_ERROR_DIAGNOSTIC, /*!< Diagnostic error> */
    RR_ERROR_MDIO,  /*!< MDIO driver read/write error */

    RR_ERROR_EEPROM_NOT_READY, /*!<EEPROM Not ready, or not installed>*/
    RR_ERROR_FW_VERSION_MISMATCH, /*!<Firmware Version Mismatch>*/
    RR_ERROR_CRC32_MISMATCH, /*!< CRC mismatch for SRAM image>*/
    RR_ERROR_CRC32_SPI_MISMATCH, /*!< CRC mismatch for SPI image>*/
    RR_ERROR_BH_CRC_MISMATCH, /*!< CRC mismatch for BH image>*/
    RR_ERROR_BH_UC_VERSION_MISMATCH,  /*!< BH UC Version Mismatch> */
    RR_ERROR_BH_UC_NOT_READY, /*!< BH UC Init not Done> */
    RR_ERROR_MGMT_UC_NOT_READY, /*!< Management UC not Ready> */
    RR_LAST_ERROR, /*!< Last Error                      */

    RR_WARNING = -127, /*!< Warning Category                */
    RR_WARNING_BUSY_TRY_LATER, /*!< Busy Try LaterWarning           */
    RR_WARNING_NOT_INITIALIZED, /*!< Not Initialized Warning         */
    RR_WARNING_INITIALIZATION, /*!< Initialization Warning          */
    RR_WARNING_WRONG_INPUT_VALUE, /*!< Wrong Input Value Warning       */
    RR_WARNING_SYSTEM_UNAVAILABLE, /*!< System Unavailable Warning      */
    RR_WARNING_BOUNDS, /*!< Out of Bounds                   */
    RR_LAST_WARNING, /*!< Last Warning                    */

    RR_SUCCESS = 0 /*!< Success                         */

} return_result_t; /*!< Retur R                         */

#ifdef FPGA_PLATFORM /*if testing run on C++ Debugger*/

#ifndef boolean
typedef unsigned char boolean;
#define FALSE 0
#define TRUE 1
#endif
#else
#ifndef __linux
typedef unsigned long uintptr_t;
typedef enum {
    FALSE = 0,
    TRUE = 1
} boolean;
#endif
#endif

#ifndef GTEST
#ifndef bool
#define bool boolean
#endif
#endif

#ifndef false
#define false FALSE
#endif

#ifndef true
#define true TRUE
#endif

#if !defined STDIO && !defined NULL
#define NULL ((void*)0)
#endif
typedef unsigned int ubaddr_t;

typedef enum {
    OFF = 0,
    ON
} onoff_t;

typedef enum {
    CH0 = 0,
    CH1 = 1,
    CH2 = 2,
    CH3
} chan_t;

typedef enum {
    TX = 0,
    RX
} txrx_t;

#if defined(_MSC_VER)
#define ALIGNED_(x) __declspec(align(x))
#define PACKED_
#else
#if defined(__GNUC__)
#define ALIGNED_(x) __attribute__ ((aligned(x)))
#define PACKED_     __attribute__ ((__packed__))
#else
#define ALIGNED_(x)
#define PACKED_
#endif
#endif

#define REGLEN 4

/** A compile time assertion check.
 *
 *  Validate at compile time that the exp is true without
 *  generating code. This can be used at any point in a source file
 *  where typedef is legal.
 *
 *  On success, compilation proceeds normally.
 *
 *  On failure, attempts to typedef an array type of negative size. 
 */
/* combine arguments (after expanding arguments)*/
#define GLUE(a,b) __GLUE(a,b)
#define __GLUE(a,b) a ## b
#define CVERIFY(expr, msg) typedef char GLUE (compiler_verify_, msg) [(expr) ? (+1) : (-1)]
#define COMPILER_VERIFY(exp) CVERIFY (exp, __LINE__)

#endif /*TYPEDEF_H*/
