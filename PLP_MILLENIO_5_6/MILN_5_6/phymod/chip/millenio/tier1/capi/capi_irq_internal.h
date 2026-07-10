/**
 * @file     capi_irq_internal.h
 * @author   FW Team
 * @date     10-23-2018
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief   port map file
 *
 * @section
 * 
 */

#ifndef CAPI_IRQ_INT_H
#define CAPI_IRQ_INT_H

#include "capi.h"
#include "capi_portmap_irq.h"

#ifdef __cplusplus
extern "C" {
#endif


    typedef struct dbg_pmd_irq_s {
        uint16_t cdr_unlock_irq; 
        uint16_t los_irq; 
    } dbg_pmd_irq_t;

    typedef struct dbg_fecdec_irq_s {
        uint16_t igbox_clsn_irq; 
        uint16_t am_unlock_irq; 
        uint16_t dgbox_clsn_irq; 
        uint16_t xdec_err_irq; 
    } dbg_fecdec_irq_t;

    typedef struct dbg_fecenc_irq_s {
        uint16_t dgbox_clsn_irq;
        uint16_t xenc_err_irq;
        uint16_t ofifo_clsn_irq;
    } dbg_fecenc_irq_t;

    typedef struct dbg_pcsrcv_irq_s {
        uint16_t lane_igbox_clsn_irq [4]; 
        uint16_t lane_lobl_irq [4]; 
        uint16_t lane_loaml_irq [4]; 
        uint16_t dskw_loa_irq; 
    } dbg_pcsrcv_irq_t;

    typedef struct dbg_pcstmt_irq_s {
        uint16_t ogbox_clsn_irq;
    } dbg_pcstmt_irq_t;

    typedef union dbg_fifo_irq_u {
        uint16_t nrptr_afifo_clsn_irq;
        uint16_t rptr_fifogbox_clsn_irq [2];
    } dbg_fifo_irq_t;

    typedef struct capi_port_irq_s {
        dbg_pmd_irq_t      pmd_irq; 
        dbg_fecdec_irq_t   fecdec_irq; 
        dbg_pcsrcv_irq_t   pcsrcv_irq; 
        capi_link_sts_t    link_sts_irq;
        dbg_fifo_irq_t     fifo_irq;
        dbg_fecenc_irq_t   fecenc_irq; 
        dbg_pcstmt_irq_t   pcstmt_irq; 
        capi_fault_sts_t   fault_sts_irq;
    } capi_port_irq_t; 


    /**
     * @brief      plp_millenio_igr_pmd_irq_get (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
     * @details    This API is used to get the physical lane IRQ status for LW lanes of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return physical lane irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_pmd_irq_get (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_pmd_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the physical lane IRQ status for LW lanes of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: a pointer to physical lane irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_pmd_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_pmd_irq_get (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
     * @details    This API is used to get the physical lane IRQ status for BH lanes of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return physical lane irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_pmd_irq_get (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_pmd_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the physical lane IRQ status for BH lanes of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return physical lane irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_pmd_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr);

    /* ============================================================================================================ */

    /**
     * @brief      dbg_igr_pmd_irq_get (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
     * @details    This API is used to get the physical lane IRQ status for LW lanes of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return physical lane irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t dbg_igr_pmd_irq_get (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr);


    /**
     * @brief      dbg_igr_pmd_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the physical lane IRQ status for LW lanes of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: a pointer to physical lane irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t dbg_igr_pmd_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pmd_irq_entry_t* irq_entry_ptr, dbg_pmd_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_rptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
     * @details    This API is used to get the fifo clsn IRQ status for RPTR dpath of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_rptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_rptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the fifo clsn IRQ status for RPTR dpath of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_rptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_nrptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
     * @details    This API is used to get the fifo clsn IRQ status for non-RPTR dpath of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_nrptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_nrptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the fifo clsn IRQ status for non-RPTR dpath of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_nrptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_fecdec_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr)
     * @details    This API is used to get the FEC decoder IRQ status for ingress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return fec decoder irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_fecdec_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_fecdec_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the FEC decoder IRQ status for ingress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: this pointer return fec decoder irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_fecdec_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_fecenc_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr)
     * @details    This API is used to get the FEC encoder IRQ status for ingress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return fec encoder irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_fecenc_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_fecenc_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the FEC encoder IRQ status for ingress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: this pointer return fec encoder irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_fecenc_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_pcsrcv_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr)
     * @details    This API is used to get the PCS receive IRQ status for ingress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return PCS receive irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_pcsrcv_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_pcsrcv_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the PCS receive IRQ status for ingress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: a pointer to PCS receive irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_pcsrcv_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_pcstmt_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr)
     * @details    This API is used to get the PCS transmit IRQ status for ingress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return PCS transmit irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_pcstmt_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_igr_pcstmt_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the PCS transmit IRQ status for ingress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: a pointer to PCS transmit irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_igr_pcstmt_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_capi_dbg_igr_port_status_irq_get (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr)
     * @details    This API is used to get the port IRQ status for ingress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  config_info_ptr: a pointer to config info for selected PORT
     * @param[out] irq_sts_ptr: a pointer to ingress path port irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_capi_dbg_igr_port_status_irq_get (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr);


    /**
     * @brief      capi_igr_port_status_irq_clear (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the port IRQ status for ingress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  config_info_ptr: a pointer to config info for selected PORT
     * @param[in]  irq_sts_ptr: a pointer to ingress path port irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t capi_igr_port_status_irq_clear (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_rptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
     * @details    This API is used to get the fifo clsn IRQ status for RPTR dpath of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_rptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_rptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the fifo clsn IRQ status for RPTR dpath of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_rptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_nrptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
     * @details    This API is used to get the fifo clsn IRQ status for non-RPTR dpath of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_nrptr_fifo_irq_get (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_nrptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the fifo clsn IRQ status for non-RPTR dpath of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: this pointer return fifo clsn irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_nrptr_fifo_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fifo_irq_entry_t* irq_entry_ptr, dbg_fifo_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_fecdec_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr)
     * @details    This API is used to get the FEC decoder IRQ status for egress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return fec decoder irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_fecdec_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_fecdec_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the FEC decoder IRQ status for egress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: this pointer return fec decoder irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_fecdec_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecdec_irq_entry_t* irq_entry_ptr, dbg_fecdec_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_fecenc_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr)
     * @details    This API is used to get the FEC encoder IRQ status for egress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return fec encoder irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_fecenc_irq_get (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_fecenc_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the FEC encoder IRQ status for egress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: this pointer return fec encoder irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_fecenc_irq_clear (capi_phy_info_t* phy_info_ptr, capi_fecenc_irq_entry_t* irq_entry_ptr, dbg_fecenc_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_pcsrcv_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr)
     * @details    This API is used to get the PCS receive IRQ status for egress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return PCS receive irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_pcsrcv_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_pcsrcv_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the PCS receive IRQ status for egress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: a pointer to PCS receive irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_pcsrcv_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcsrcv_irq_entry_t* irq_entry_ptr, dbg_pcsrcv_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_pcstmt_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr)
     * @details    This API is used to get the PCS transmit IRQ status for egress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[out] irq_sts_ptr: this pointer return PCS transmit irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_pcstmt_irq_get (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_egr_pcstmt_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the PCS transmit IRQ status for egress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  irq_entry_ptr: a pointer to port IRQ entry for selected PORT
     * @param[in]  irq_sts_ptr: a pointer to PCS transmit irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_egr_pcstmt_irq_clear (capi_phy_info_t* phy_info_ptr, capi_pcstmt_irq_entry_t* irq_entry_ptr, dbg_pcstmt_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_capi_dbg_egr_port_status_irq_get (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr)
     * @details    This API is used to get the port IRQ status for egress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  config_info_ptr: a pointer to config info for selected PORT
     * @param[out] irq_sts_ptr: a pointer to ingress path port irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_capi_dbg_egr_port_status_irq_get (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr);


    /**
     * @brief      capi_egr_port_status_irq_clear (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr)
     * @details    This API is used to clear the port IRQ status for egress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  config_info_ptr: a pointer to config info for selected PORT
     * @param[in]  irq_sts_ptr: a pointer to ingress path port irq status value for PORT
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t capi_egr_port_status_irq_clear (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_port_irq_t* irq_sts_ptr);


    /**
     * @brief      plp_millenio_capi_get_port_irq_dump_info (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_direction_t direction, bool flip)
     * @details    This API is used to dump the port IRQ status for ingress+egress path of selected PORT
     *
     * @ property  None
     * @ public    None
     * @ private   None
     * @ example   None
     *
     * @param[in]  phy_info_ptr: a pointer which carries detail information necessary to identify the Phy
     * @param[in]  config_info_ptr: a pointer to config info for selected PORT
     * @param[in]  flip: indication to flip EGR and IGR path
     * 
     * @return     returns the performance result of the called methode/function
     */
    return_result_t plp_millenio_capi_get_port_irq_dump_info (capi_phy_info_t* phy_info_ptr, capi_config_info_t* config_info_ptr, capi_direction_t direction, bool flip);

#ifdef __cplusplus
}
#endif

#endif


