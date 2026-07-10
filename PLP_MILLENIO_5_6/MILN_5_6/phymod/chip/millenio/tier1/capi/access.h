/**
 *
 * @file    access.h
 * @author  Firmware Team
 * @date    02/01/2018
 * @version 0.2
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief    This header file includes register access header 
 *
 */
#ifndef ACCESS_H
#define ACCESS_H

#include "type_defns.h"
#include "../millenio_reg_access.h"

#define __HSIP_ERR  &__hsip_err

#define PORTADDR                      0

#define writereg32(a, d, port)              plp_millenio_wr_reg_ex(a, d, port)
#define readreg32(a, port)           plp_millenio_rd_reg_ex(a, port, __HSIP_ERR)

#define writereg16(a, d, port)              plp_millenio_wr16_reg_ex(a, d, port)
#define readreg16(a, port)                  plp_millenio_rd16_reg_ex(a, port)

#define WriteReg32(a, d, port)              writereg32(a, d, port)
#define ReadReg32(a, port)                  readreg32(a, port)

#define readreg32field(REG,SHIFT,MASK, port)                            ( readreg32(REG, port) & (MASK))  >> (SHIFT)
#define writereg32field(REG,SHIFT,MASK,VALUE, port)                     (writereg32(REG, ( (readreg32(REG, port)  & (~(MASK))) | (((VALUE) << (SHIFT))&(MASK)) ) , port))


#define set_field32(reg_value, shift, mask, field_value, port)          (reg_value = ( ((reg_value)  & ~(mask)) | (((field_value) << (shift))&(mask)) ))
#define set_field_(bbaddr, REG, FIELD, reg_value, field_value, port)  (set_field32(reg_value, REG##_##FIELD##_SHIFT, REG##_##FIELD##_MASK, field_value, port))
#define set_field__(bbaddr, REG, FIELD, reg_value, field_value, port) (set_field32(reg_value, REG##_##FIELD##_SHIFT, REG##_##FIELD##_MASK, field_value, port))

#define wr_reg_(bbAddr, REG, value, port)                               (writereg32(((bbAddr)+(REG)),value, port))
#define update_reg__(bbAddr, REG, value, port)                           (wr_reg_(bbAddr, REG, value, port))

#define rd_reg_temp(phy, bbAddr, REG, port)                           (readreg32_temp(phy, (bbAddr)+(REG), port))
#define rd_reg_(bbAddr, REG, port)                                      (readreg32((bbAddr)+(REG), port))
#define wr_field__(bbAddr, REG, FIELD, value, port)                   (writereg32field(((bbAddr)+(REG)),REG##_##FIELD##_SHIFT,REG##_##FIELD##_MASK,value, port))
#define wr_field_(bbAddr, REG, FIELD, value, port)                      (writereg32field(((bbAddr)+(REG)),REG##_##FIELD##_SHIFT,REG##_##FIELD##_MASK,value, port))
#define rd_field__(bbAddr, REG, FIELD, port)                          (readreg32field(((bbAddr)+(REG)),REG##_##FIELD##_SHIFT,REG##_##FIELD##_MASK, port))
#define rd_field_(bbAddr, REG, FIELD, port)                             (readreg32field(((bbAddr)+(REG)),REG##_##FIELD##_SHIFT,REG##_##FIELD##_MASK, port))
#define wr_reg16_(bbAddr, REG, value, port)                            (writereg16(((bbAddr) + (REG)), value, port))
#define rd_reg16_(bbAddr, REG, port)                                   (readreg16((bbAddr) + (REG), port))


#define hsip_wr_reg_(phy_info_ptr, REG, value)  \
        do { \
            int __hsip_err; \
            __hsip_err = wr_reg_((phy_info_ptr)->base_addr, REG, value, (phy_info_ptr)); \
            if (__hsip_err != 0) \
                return RR_ERROR_MDIO; \
            (void) __hsip_err; \
        } while (0)

#define hsip_update_reg_(phy_info_ptr, REG, value) \
        do { \
            int __hsip_err; \
            __hsip_err = update_reg__((phy_info_ptr)->base_addr, REG, value, (phy_info_ptr)); \
            if (__hsip_err != 0) \
                return RR_ERROR_MDIO; \
            (void) __hsip_err; \
        } while (0)

#define hsip_rd_reg_(phy_info_ptr, REG) \
        rd_reg_((phy_info_ptr)->base_addr, REG, (phy_info_ptr))
#define hsip_rd_reg_signed_(phy_info_ptr, REG) \
        rd_reg_signed_((phy_info_ptr)->base_addr, REG, (phy_info_ptr))

#define hsip_wr_field_(phy_info_ptr, REG, FIELD, value) \
        do { \
            int __hsip_err; \
            __hsip_err = (writereg32field((((phy_info_ptr)->base_addr) + (REG)), REG##_##FIELD##_SHIFT, REG##_##FIELD##_MASK, value, (phy_info_ptr))); \
            if (__hsip_err != 0) \
                return RR_ERROR_MDIO; \
            (void) __hsip_err; \
        } while (0)

#define hsip_rd_field_(phy_info_ptr, REG, FIELD) \
        (readreg32field((((phy_info_ptr)->base_addr) + (REG)), REG##_##FIELD##_SHIFT, REG##_##FIELD##_MASK, (phy_info_ptr)))
#define hsip_set_field_(phy_info_ptr, REG, FIELD, REG_VALUE, FIELD_VALUE) \
        (set_field32(REG_VALUE, REG##_##FIELD##_SHIFT, REG##_##FIELD##_MASK, FIELD_VALUE, phy_info_ptr))

#define hsip_wr_reg16_(phy_info_ptr, REG, value)  \
        do { \
            int __hsip_err; \
            __hsip_err = wr_reg16_((phy_info_ptr)->base_addr, REG, value, (phy_info_ptr)); \
            if (__hsip_err != 0) \
                return RR_ERROR_MDIO; \
            (void) __hsip_err; \
        } while (0)

#define hsip_rd_reg16_(phy_info_ptr, REG) \
        rd_reg16_((phy_info_ptr)->base_addr, REG, (phy_info_ptr))

#define ERR_HSIP(expr)  \
    do  { \
        int __hsip_err; \
        *(__HSIP_ERR) = 0; \
        (expr); \
        if (*(__HSIP_ERR) != 0) \
            {   return  RR_ERROR_MDIO; }\
        (void)__hsip_err; \
    }   while(0)

#define ERR_HSIP_NO_CHK(expr)  \
    do  { \
        int __hsip_err; \
        (expr); \
        (void)__hsip_err; \
    }   while(0)

/**
 * @brief rd_fields(bbaddr,reg,fmask,port)
 *
 * @details Interface function read multi-feild value specified the mask from specified register   <BR>
 *              (each IP block's base address, register name inside of each IP block)
 * @public   
 * @private 
 * @param[in]  bbaddr device base address 
 * @param[in]  reg       register token which is a combination of IP block name + register name.   <BR>
 *                                This token shall be defined as the register offset address in the related header file.
 * @param[in]  fmask   bit field mask to indicate the operation field.    <BR>
 *                                Such as: 0x00000F0E indicate the operating field of field_val will be bit [11:8] and bit[3:1]
 * @param[in]  port      8bit parameter for general purpose
 * @return  specified multi-feild value
 */
#define rd_fields(bbaddr,reg,fmask,port)                             (readreg32((bbaddr)+(reg), port)&(fmask))
#define hsip_rd_fields(phy_info_ptr, reg, fmask)  \
        rd_fields(phy_info_ptr->base_addr, reg, fmask, phy_info_ptr) 

/**
 * @brief wr_fields(bbaddr,reg,fmask,fval,port)
 *
 * @details Interface function writes multi-field value into specified register    <BR>
 *              (each IP block's base address, register name inside of each IP block)
 * @public   
 * @private 
 * @param[in]  bbaddr device base address 
 * @param[in]  reg       register token which is a combination of IP block name + register name.   <BR>
 *                                This token shall be defined as the register offset address in the related header file.
 * @param[in]  fmask   bit field mask to indicate the operation field.    <BR>
 *                                Such as: 0x00000F0E indicate the operating field of field_val will be bit [11:8] and bit[3:1]
 * @param[in] fval       field value to be stored into register.                 <BR>
 *                               Please make sure the field value should be put at the correlated location as field_mask.  <BR>
 *                               Such as: field_value = 0x87654321 & field_mask = 0x00000F0E, then register bit 11~8 will be updated to 0x04,  <BR>
 *                               and bit 3~1 will be updated 0. Other bits of field_value will be discarded and be kept as original read-out field value.
 * @param[in]  port      8bit parameter for general purpose
 * @return  void
 */

#define wr_fields(bbaddr,reg,fmask,fval,port)                       (writereg32((bbaddr)+(reg),((readreg32((bbaddr)+(reg), port)&(~(fmask)))|((fval)&(fmask))), port))


#define get_field_(bbaddr,REG,FIELD,reg_value,port)                  (((reg_value) & REG##_##FIELD##_MASK) >> REG##_##FIELD##_SHIFT)
#define hsip_wr_fields(phy_info_ptr, reg, fmask, fval) \
        do { \
            int __hsip_err; \
            __hsip_err = wr_fields(phy_info_ptr->base_addr, reg, fmask, fval, phy_info_ptr); \
            if (__hsip_err != 0) \
                return RR_ERROR_MDIO; \
            (void) __hsip_err; \
        } while (0)

#define hsip_get_field_(phy_info_ptr, REG, FIELD, reg_value) \
        (((reg_value)&REG##_##FIELD##_MASK) >> REG##_##FIELD##_SHIFT)


/**
 * @brief rd_field(bbaddr, addr, msb, lsb)
 *
 * read specified field <msb, lsb> from specified register 
 *
 * @param  bbaddr: device information (chan_num, sys_or_line, inf_type)
 * @param  addr: register physical address
 * @param  msb: MSB of the field
 * @param  lsb: LSB of the field
 * @return the specified field stored value as unsigned integer value [(msb-lsb) �0]
 */
#define up_mask(msb) ((1 << ((msb) + 1)) - 1)
#define msbmask(msb) (1 << (msb)) 

#define rd_field(bbaddr, reg, msb, lsb, port)                                 \
	           ((rd_reg_(bbaddr, reg, port) & up_mask(msb)) >> (lsb))
#define hsip_rd_field(phy_info_ptr, reg, msb, lsb) \
        rd_field(phy_info_ptr->base_addr, reg, msb, lsb, phy_info_ptr)

/**
 * @brief rd_field_signed(bbaddr, addr, msb, lsb)
 *
 * read specified field <msb, lsb> from specified register as integer value 
 *
 * @param  bbaddr: device information (chan_num, sys_or_line, inf_type)
 * @param  addr: register physical address
 * @param  msb: MSB of the field
 * @param  lsb: LSB of the field
 * @return the specified field stored value as signed integer value [(msb-lsb) � 0]
 */
#define rd_field_signed(bbaddr, addr,msb,lsb, port) (((msb)==15) ? (((int16_t) (rd_field(bbaddr,addr,msb,0, port))) >> (lsb)) \
                    : ( (((msb)==7) ? (((int8_t) (rd_field(bbaddr,addr,msb,0, port))) >> (lsb)) \
                    : ((plp_millenio_signext(rd_field(bbaddr,addr,msb,0, port), msbmask(msb))) >> (lsb)))))


#define wr_field(bbaddr, addr, msb, lsb, val, port) \
    do {  \
         wr_reg_field(bbaddr+addr,  msb, lsb, val, port); \
    } while (0)

#define hsip_rd_field_signed(phy_info_ptr, addr, msb, lsb) \
        rd_field_signed((phy_info_ptr)->base_addr, addr, msb, lsb, (phy_info_ptr))
#define hsip_wr_field(phy_info_ptr, addr, msb, lsb, val) \
        wr_field(phy_info_ptr->base_addr, addr, msb, lsb, val, phy_info_ptr)


#endif 

