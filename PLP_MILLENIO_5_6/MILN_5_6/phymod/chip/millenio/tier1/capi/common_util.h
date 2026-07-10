/**
 *
 * @file    common_util.h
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
#ifndef COMMON_UTIL_H
#define COMMON_UTIL_H

#ifdef __cplusplus
extern "C" {
#endif


#define Read_Perlane_Reg(idx, name) ReadReg32(TOP_PAM_AMBA_CH0 + (0x4000 * idx) + name)
#define Write_Perlane_Reg(idx, name, val) WriteReg32(TOP_PAM_AMBA_CH0 + (0x4000 * idx) + name, val)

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
void* plp_millenio_util_memset(void *src_ptr, int content, size_t count);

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
void plp_millenio_util_memcpy(void *dest_ptr, void *src_ptr, size_t count);


#ifdef __cplusplus
}
#endif

#endif /**< COMMON_UTIL_H */
