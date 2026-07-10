/***********************************************************************************
 *                                                                                 *
 * Copyright: (c) 2020 Broadcom.                                                   *
 * Broadcom Proprietary and Confidential. All rights reserved.                     *
 *                                                                                 *
 ***********************************************************************************/

/**************************************************************************************
 **************************************************************************************
 *  File Name     :  blackhawk_millenio_field_access.c                                        *
 *  Created On    :  29/04/2013                                                       *
 *  Created By    :  Kiran Divakar                                                    *
 *  Description   :  APIs to access Serdes IP Registers and Reg fields                *
 *  Revision      :   *
 *                                                                                    *
 **************************************************************************************
 **************************************************************************************/

/** @file blackhawk_millenio_field_access.c
 * Registers and field access
 */

#include "blackhawk_millenio_field_access.h"
#include "blackhawk_millenio_functions.h"
#include "blackhawk_millenio_internal.h"
#include "blackhawk_millenio_internal_error.h"

/* Function prototype for local function plp_millenio_blackhawk_millenio_INTERNAL_print_err_msg_dependency().
 *   Print errors for calls to API Dedendency functions which return error codes other then ERR_CODE_NONE.
 *   Always returns known API Serdes Access violation error code ERR_CODE_SRDS_REG_ACCESS_FAIL.
 */
err_code_t plp_millenio_blackhawk_millenio_INTERNAL_print_err_msg_dependency(err_code_t dep_err_code, const char *filename, const char *func_name,
                                                    const char *dep_func_name, uint16_t addr, uint16_t valu16);
/* If SERDES_EVAL is defined, then is_ate_log_enabled() is queried to *\
\* know whether to log ATE.  blackhawk_millenio_access.h provides that function.  */

err_code_t _plp_millenio_blackhawk_millenio_pmd_rdt_field(srds_access_t *sa__, uint16_t addr, uint8_t shift_left, uint8_t shift_right, uint16_t *val_p) {

  EFUN(plp_millenio_blackhawk_millenio_pmd_rdt_reg(sa__, addr,val_p));
  *val_p <<= shift_left;                   /* Move the MSB to the left most      [shift_left  = (15-msb)]     */
  *val_p >>= shift_right;                  /* Right shift entire field to bit 0  [shift_right = (15-msb+lsb)] */

  return(ERR_CODE_NONE);
}

err_code_t _plp_millenio_blackhawk_millenio_pmd_rdt_field_signed(srds_access_t *sa__, uint16_t addr, uint8_t shift_left, uint8_t shift_right, int16_t *val_p) {

  EFUN(plp_millenio_blackhawk_millenio_pmd_rdt_reg(sa__, addr,(uint16_t *)val_p));
  *val_p <<= shift_left;                   /* Move the sign bit to the left most [shift_left  = (15-msb)]     */
  *val_p >>= shift_right;                  /* Right shift entire field to bit 0  [shift_right = (15-msb+lsb)] */

  return(ERR_CODE_NONE);
}

/*-------------------------------*/
/* Byte Write and Read Functions */
/*-------------------------------*/

err_code_t _plp_millenio_blackhawk_millenio_pmd_mwr_reg_byte(srds_access_t *sa__, uint16_t addr, uint16_t mask, uint8_t lsb, uint8_t val) {


  EFUN(plp_millenio_blackhawk_millenio_pmd_mwr_reg(sa__, addr, mask, lsb, (uint16_t) val));

  return(ERR_CODE_NONE);
}

  err_code_t _plp_millenio_blackhawk_millenio_pmd_rdt_field_byte(srds_access_t *sa__, uint16_t addr, uint8_t shift_left, uint8_t shift_right, uint8_t *val8_p) {

  uint16_t val = 0;

  EFUN(plp_millenio_blackhawk_millenio_pmd_rdt_reg(sa__, addr,&val));

  val <<= shift_left;                   /* Move the MSB to the left most      [shift_left  = (15-msb)]     */
  val >>= shift_right;                  /* Right shift entire field to bit 0  [shift_right = (15-msb+lsb)] */

  *val8_p = (uint8_t) val;

  return(ERR_CODE_NONE);
}

  err_code_t _plp_millenio_blackhawk_millenio_pmd_rdt_field_signed_byte(srds_access_t *sa__, uint16_t addr, uint8_t shift_left, uint8_t shift_right, int8_t *val8_p) {

  int16_t val = 0;

  EFUN(plp_millenio_blackhawk_millenio_pmd_rdt_reg(sa__, addr,(uint16_t *) &val));

  val <<= shift_left;                   /* Move the sign bit to the left most [shift_left  = (15-msb)]     */
  val >>= shift_right;                  /* Right shift entire field to bit 0  [shift_right = (15-msb+lsb)] */

  *val8_p = (int8_t) val;
  return(ERR_CODE_NONE);
}


/*-------------------------------*/
/* EVAL specific functions  */
/*-------------------------------*/

uint16_t _plp_millenio_blackhawk_millenio_pmd_rde_reg(srds_access_t *sa__, uint16_t addr, err_code_t *err_code_p)
{
  uint16_t data = 0;

  EPFUN(plp_millenio_blackhawk_millenio_pmd_rdt_reg(sa__, addr, &data));

    return data;
}

uint16_t _plp_millenio_blackhawk_millenio_pmd_rde_field(srds_access_t *sa__, uint16_t addr, uint8_t shift_left, uint8_t shift_right, err_code_t *err_code_p)
{
  uint16_t data;

#ifdef BLACKHAWK_MILLENIO_API_ORIGINAL
  EPSTM(data = _plp_millenio_blackhawk_millenio_pmd_rde_reg(sa__, addr, err_code_p));
#else
  if (ERR_CODE_NONE != plp_millenio_blackhawk_millenio_pmd_rdt_reg(sa__, addr, &data))
      return 0;
#endif

  data <<= shift_left;                 /* Move the sign bit to the left most [shift_left  = (15-msb)] */
  data >>= shift_right;                /* Right shift entire field to bit 0  [shift_right = (15-msb+lsb)] */

  return data;
}

int16_t _plp_millenio_blackhawk_millenio_pmd_rde_field_signed(srds_access_t *sa__, uint16_t addr, uint8_t shift_left, uint8_t shift_right, err_code_t *err_code_p)
{
  int16_t  data = 0;

#ifdef BLACKHAWK_MILLENIO_API_ORIGINAL
  EPSTM(data = (int16_t) _plp_millenio_blackhawk_millenio_pmd_rde_reg(sa__, addr, err_code_p)); /* convert it to signed */
#else
  data = (int16_t) _plp_millenio_blackhawk_millenio_pmd_rde_reg(sa__, addr, err_code_p);
#endif

  data <<= shift_left;             /* Move the sign bit to the left most    [shift_left  = (15-msb)] */
  data >>= shift_right;            /* Move to the right with sign extension [shift_right = (15-msb+lsb)] */

  return data;
}

uint8_t _plp_millenio_blackhawk_millenio_pmd_rde_field_byte(srds_access_t *sa__, uint16_t addr, uint8_t shift_left, uint8_t shift_right, err_code_t *err_code_p) {
    return ((uint8_t) _plp_millenio_blackhawk_millenio_pmd_rde_field(sa__, addr, shift_left, shift_right, err_code_p));
}

int8_t _plp_millenio_blackhawk_millenio_pmd_rde_field_signed_byte(srds_access_t *sa__, uint16_t addr, uint8_t shift_left, uint8_t shift_right, err_code_t *err_code_p) {
    return ((int8_t) _plp_millenio_blackhawk_millenio_pmd_rde_field_signed(sa__, addr, shift_left, shift_right, err_code_p));
}

/*------------------------------------------------------------------------------------------------*/
/* New "Serdes ACCess" (_acc_) 'base' API dependency wrapper functions.                           */
/* These trap unknown error codes from Dependency functions, and return a known API error code.   */
/* Implemented to correct recursive error handling where global API error values are not allowed. */
/*------------------------------------------------------------------------------------------------*/

err_code_t plp_millenio_blackhawk_millenio_acc_rdt_reg(srds_access_t *sa__, uint16_t addr, uint16_t *valu16_p)
{
    err_code_t dep_err_code;

    if (ERR_CODE_NONE != (dep_err_code = plp_millenio_blackhawk_millenio_pmd_rdt_reg(sa__, addr, valu16_p))) {
        return plp_millenio_blackhawk_millenio_INTERNAL_print_err_msg_dependency(dep_err_code, __FILE__, API_FUNCTION_NAME, "_pmd_rdt_reg", addr, *valu16_p);
    }
    return (ERR_CODE_NONE);
}

/*
 * plp_millenio_blackhawk_millenio_INTERNAL_print_err_msg_dependency() -
 *   Print errors for calls to API Dedendency functions which return error codes other then ERR_CODE_NONE.
 *   Always returns known API Serdes Access violation error code ERR_CODE_SRDS_REG_ACCESS_FAIL.
 */
err_code_t plp_millenio_blackhawk_millenio_INTERNAL_print_err_msg_dependency(err_code_t dep_err_code, const char *filename, const char *func_name,
                                                    const char *dep_func_name, uint16_t addr, uint16_t valu16)
{
    USR_PRINTF(("ERROR:%s->%s(): API Dependency .. %s() returned error code %d {Address:0x%04X, Data:0x%04X}\n",
                filename, func_name, dep_func_name, dep_err_code, addr, valu16));
    return (ERR_CODE_SRDS_REG_ACCESS_FAIL);
}


