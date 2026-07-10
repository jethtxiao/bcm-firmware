/**
 *
 * @file    common_util.c
 * @author  Firmware Team
 * @date     04/04/2018
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   This file includes all the common utilities
 *
 * @section
 * 
 */
#ifndef EXCLUDE_STD_HEADERS
#include <stdlib.h>
#else
typedef unsigned int size_t;
#endif
#include "common_util.h"


/**
 * @brief      plp_millenio_util_memset(void *src_ptr, int content, size_t count)
 * @details    This utility function is created to initialize the memory of address src_ptr
 *             with the content value for the length of count
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  src_ptr: pointer to the source address
 * @param[in]  content: the override value
 * @param[in]  count:   the number of the bytes to be overriden
 * 
 * @return     returns the initial address of the srouce
 */
void* plp_millenio_util_memset(void *src_ptr, int content, size_t count)
{
    char *xsrc_ptr = src_ptr;

    while (count--)
        *xsrc_ptr++ = content;

    return(src_ptr);
}

/**
 * @brief      plp_millenio_util_memcpy(void *dest_ptr, void *src_ptr, size_t count)
 * @details    This utility function is created to initialize the memory of address src_ptr
 *             with the content value for the length of count
 *
 * @ property  None
 * @ public    None
 * @ private   None
 * @ example   None
 *
 * @param[in]  dest_ptr: pointer to the destination address
 * @param[in]  src_ptr: pointer to the source address
 * @param[in]  count:   the number of the bytes to be overriden
 * 
 * @return     returns void
 */
void plp_millenio_util_memcpy(void *dest_ptr, void *src_ptr, size_t count)
{
   unsigned int i=0;
   char* xdest_ptr = (char *)dest_ptr;
   char* xsrc_ptr = (char *)src_ptr;
 
   while (i++<count)
       *xdest_ptr++ = *xsrc_ptr++;
}
