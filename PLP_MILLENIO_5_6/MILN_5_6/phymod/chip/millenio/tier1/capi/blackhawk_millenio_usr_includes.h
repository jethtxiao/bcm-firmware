/***********************************************************************************
 *                                                                                 *
 * Copyright: (c) 2020 Broadcom.                                                   *
 * Broadcom Proprietary and Confidential. All rights reserved.                     *
 *                                                                                 *
 ***********************************************************************************/

/**************************************************************************************
 *  File Name     :  blackhawk_millenio_usr_includes.h                                        *
 *  Created On    :  05/07/2014                                                       *
 *  Created By    :  Kiran Divakar                                                    *
 *  Description   :  Header file which includes all required std libraries and macros *
 *  Revision      :   *
 *                                                                                    *
 **************************************************************************************
 **************************************************************************************/

/** @file blackhawk_millenio_usr_includes.h
 * Header file which includes all required std libraries and macros
 */

/* The user is expected to replace the macro definitions with their required implementation */

#ifndef BLACKHAWK_MILLENIO_API_USR_INCLUDES_H
#define BLACKHAWK_MILLENIO_API_USR_INCLUDES_H

/* Standard libraries that can be replaced by your custom libraries */
#ifdef _MSC_VER
/* Enclose all standard headers in a pragma to remove warings for MS compiler */
#pragma warning( push, 0 )
#endif
#ifndef EXCLUDE_STD_HEADERS
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#else
#ifndef BLACKHAWK_MILLENIO_API_ORIGINAL
/* Redefine these two, was in <stdint.h>, needed in blackhawk_prbs */
typedef unsigned long uintptr_t;
#define UINT16_MAX (65535U)
#endif
#endif

#ifdef _MSC_VER
#pragma warning( pop )
#endif

#if defined _MSC_VER
#define API_FUNCTION_NAME __FUNCTION__
#else
#define API_FUNCTION_NAME __func__
#endif

/* Redefine macros according your compiler requirements */
#  define USR_PRINTF(paren_arg_list)    ((void)usr_logger_write paren_arg_list)
#define USR_VPRINTF(paren_arg_list)   ((void)usr_logger_verbose_write paren_arg_list)
#define USR_CSVPRINTF(paren_arg_list) ((void)usr_logger_csv_write paren_arg_list)

#define USR_MEMSET(mem, val, num)     memset(mem, val, num)
#define USR_STRLEN(string)            strlen(string)
#define USR_STRNCAT(str1, str2, num)  strncat(str1, str2, num)
#define USR_STRCPY(str1, str2)        strcpy(str1, str2)
#define USR_STRCMP(str1, str2)        strcmp(str1, str2)
#define USR_STRNCMP(str1, str2, num)  strncmp(str1, str2, num)

/* Provide an snprintf function through an USR_SNPRINTF macro. */
#if defined(_MSC_VER)
/** Until Visual C++ 2013 (Visual C++ 12.0),  Microsoft Visual C does not provide the snprintf() function as in c99 standard.
 *  Instead, it provides _snprintf().
 *  Both old and new versions of Visual C++ support _snprintf
 */
#define USR_SNPRINTF _snprintf
#else
#define USR_SNPRINTF snprintf
#endif

#ifndef NO_VARIADIC_MACROS
#define USR_SPRINTF(...)   (void)sprintf (__VA_ARGS__)
#endif
#define USR_UINTPTR                   uintptr_t

#ifdef SERDES_API_FLOATING_POINT
#define USR_DOUBLE                    double
#else
#define USR_DOUBLE       int
#define double           USR_DOUBLE
#define float            USR_DOUBLE
#endif

/* Syncronization macro Definitions */
#ifndef NO_VARIADIC_MACROS
#define USR_CREATE_LOCK 
#define USR_ACQUIRE_LOCK 
#define USR_RELEASE_LOCK 
#define USR_DESTROY_LOCK
#endif

/* Implementation specific macros below */
#ifdef SRDS_API_ALL_FUNCTIONS_HAVE_ACCESS_STRUCT
# ifndef NO_VARIADIC_MACROS
#define usr_logger_write(...) plp_millenio_logger_write(sa__, -1,__VA_ARGS__)
# endif
#define USR_DELAY_MS(stuff) plp_millenio_blackhawk_millenio_delay_ms(sa__,stuff)
#define USR_DELAY_US(stuff) plp_millenio_blackhawk_millenio_delay_us(sa__,stuff)
#define USR_DELAY_NS(stuff) plp_millenio_blackhawk_millenio_delay_ns(sa__,stuff)
#else
# ifndef NO_VARIADIC_MACROS
#define usr_logger_write(...)         plp_millenio_logger_write(0,__VA_ARGS__)
#define usr_logger_verbose_write(...) plp_millenio_logger_write(1,__VA_ARGS__)
#define usr_logger_csv_write(...)     csv_write(__VA_ARGS__)
# endif
#define USR_DELAY_MS(stuff) plp_millenio_blackhawk_millenio_delay_ms(stuff)
#define USR_DELAY_US(stuff) plp_millenio_blackhawk_millenio_delay_us(stuff)
#define USR_DELAY_NS(stuff) plp_millenio_blackhawk_millenio_delay_ns(stuff)
#endif

#endif
