/*
 *
 * $Id: millenio_diag_seq_adapter.c Exp $
 *
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 */


#include "phymod/phymod.h"
#include <phymod/phymod_diagnostics.h>
#ifdef PHYMOD_MILLENIO_SUPPORT
#include "millenio_diag_seq_adapter.h"

/**
 * @brief      _plp_millenio_epdm_to_capi_prbs_type(millenio_prbs_type_t* ptype_ptr, capi_prbs_info_t* prbs_info_ptr)
 * @details     This function is used to transfer EPDM PRBS type to capi PRBS type
 *
 * @param[in]   ptype_ptr: a pointer contain millenio epdm PRBS type
 * @param[out]  prbs_info_ptr: this pointer retrieve millenio capi PRBS info
 *
 * @return    returns the performance result of the called methode/function
 */
int  _plp_millenio_epdm_to_capi_prbs_type(millenio_prbs_type_t* ptype_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    PHYMOD_DEBUG_INFO(("prbs type = %d\n", *ptype_ptr));
    switch (*ptype_ptr) {
    case millenioPrbsLineWrapper:
        PHYMOD_DEBUG_INFO(("millenioPrbsLineWrapper = CAPI_PRBS_LINE_WRAPPER\n"));
        prbs_info_ptr->ptype = CAPI_PRBS_LINE_WRAPPER;
        break;

    case millenioPrbsBlackhawk:
        PHYMOD_DEBUG_INFO(("millenioPrbsBlackhawk = CAPI_PRBS_BLACKHAWK\n"));
        prbs_info_ptr->ptype = CAPI_PRBS_BLACKHAWK;
        break;

    case millenioPrbsIngressFEC:
        PHYMOD_DEBUG_INFO(("millenioPrbsIngressFEC = CAPI_PRBS_FEC_INGRESS\n"));
        prbs_info_ptr->ptype = CAPI_PRBS_FEC_INGRESS;
        /* prbs_info_ptr->direction = DIR_INGRESS;  ?? */
        break;

    case millenioPrbsEgressFEC:
        PHYMOD_DEBUG_INFO(("millenioPrbsEgressFEC = CAPI_PRBS_FEC_EGRESS\n"));
        prbs_info_ptr->ptype = CAPI_PRBS_FEC_EGRESS;
        /* prbs_info_ptr->direction = DIR_EGRESS;    ?? */
        break;

    case millenioPrbsLineFEC:
        PHYMOD_DEBUG_INFO(("millenioPrbsLineFEC = CAPI_PRBS_KP4_LINE\n"));
        prbs_info_ptr->ptype = CAPI_PRBS_KP4_LINE;
        break;

    case millenioPrbsClientFEC:
        PHYMOD_DEBUG_INFO(("millenioPrbsClientFEC = CAPI_PRBS_KP4_CLIENT\n"));
        prbs_info_ptr->ptype = CAPI_PRBS_KP4_CLIENT;
        break;

    default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid prbs type \n"));
    }
    return PHYMOD_E_NONE;
}
/**
 * @brief      _plp_millenio_capi_to_epdm_prbs_type(capi_prbs_info_t* prbs_info_ptr, millenio_prbs_type_t* ptype_ptr)
 * @details     This function is used to transfer EPDM PRBS type to capi PRBS type
 *
 * @param[in]   ptype_ptr: a pointer contain millenio PRBS type
 * @param[out]  prbs_info_ptr: this pointer retrieve millenio capi PRBS info
 *
 * @return    returns the performance result of the called methode/function
 */
int _plp_millenio_capi_to_epdm_prbs_type(capi_prbs_info_t* prbs_info_ptr, millenio_prbs_type_t* ptype_ptr)
{
    PHYMOD_DEBUG_INFO(("prbs type = %d\n", *ptype_ptr));
    switch (prbs_info_ptr->ptype) {
    case CAPI_PRBS_LINE_WRAPPER:
        PHYMOD_DEBUG_INFO(("CAPI_PRBS_LINE_WRAPPER = millenioPrbsLineWrapper\n"));
        *ptype_ptr = millenioPrbsLineWrapper;
        break;

    case CAPI_PRBS_BLACKHAWK:
        PHYMOD_DEBUG_INFO(("CAPI_PRBS_BLACKHAWK = millenioPrbsBlackhawk\n"));
        *ptype_ptr = millenioPrbsBlackhawk;
        break;

    case CAPI_PRBS_FEC_INGRESS:
        PHYMOD_DEBUG_INFO(("CAPI_PRBS_FEC_INGRESS = millenioPrbsIngressFEC\n"));
        *ptype_ptr = millenioPrbsIngressFEC;
        break;

    case CAPI_PRBS_FEC_EGRESS:
        PHYMOD_DEBUG_INFO(("CAPI_PRBS_FEC_EGRESS = millenioPrbsEgressFEC\n"));
        *ptype_ptr = millenioPrbsEgressFEC;
        break;

    case CAPI_PRBS_KP4_CLIENT:
        PHYMOD_DEBUG_INFO(("CAPI_PRBS_KP4_CLIENT = millenioPrbsClientFEC\n"));
        *ptype_ptr = millenioPrbsClientFEC;
        break;

    case CAPI_PRBS_KP4_LINE:
        PHYMOD_DEBUG_INFO(("CAPI_PRBS_KP4_LINE = millenioPrbsLineFEC\n"));
        *ptype_ptr = millenioPrbsClientFEC;
        break;

    default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid prbs type \n"));
    }
    return PHYMOD_E_NONE;
}

/**
 * @brief       _plp_millenio_epdm_to_capi_direction(millenio_prbs_direction_sel_t* prbs_dir_ptr)
 * @details     This function is used to get the configuration information
 *
 * @param[in]   prbs_dir_ptr: a pointer
 *
 * @return    returns capi direction
 */
capi_direction_t _plp_millenio_epdm_to_capi_direction(millenio_phy_access_t* phy, millenio_prbs_direction_sel_t* prbs_dir_ptr)
{
    capi_direction_t dir;
    PHYMOD_DEBUG_INFO(("*prbs_dir_ptr %d\n", *prbs_dir_ptr));
    switch (*prbs_dir_ptr) {
    case millenioPrbsDirectionSelTXRX:
        PHYMOD_DEBUG_INFO(("millenioPrbsDirectionSel = DIR_BOTH\n"));
        dir = DIR_BOTH;
        break;
    case millenioPrbsDirectionSelRX:
        if (phy->phy_mode_reverse) {
            if (phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725){
                dir = DIR_INGRESS;
                PHYMOD_DEBUG_INFO(("millenioPrbsDirectionSel = DIR_INGRESS\n"));
            } else {
                dir = DIR_EGRESS;
                PHYMOD_DEBUG_INFO(("millenioPrbsDirectionSel = DIR_EGRESS\n"));
            }
        } else {
            if (phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725){
                PHYMOD_DEBUG_INFO(("millenioPrbsDirectionSel = DIR_EGRESS\n"));
                dir = DIR_EGRESS;
            } else {
                dir = DIR_INGRESS;
                PHYMOD_DEBUG_INFO(("millenioPrbsDirectionSel = DIR_INGRESS\n"));
            }
        }
        break;
    case millenioPrbsDirectionSelTX:
        if (phy->phy_mode_reverse) {
            if (phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725){
                PHYMOD_DEBUG_INFO(("millenioPrbsDirectionSel = DIR_EGRESS\n"));
                dir = DIR_EGRESS;
            } else {
                PHYMOD_DEBUG_INFO(("millenioPrbsDirectionSel = DIR_INGRESS\n"));
                dir = DIR_INGRESS;
            }
        } else {
            if (phy->chip_id == MILLENIO_CHIP_81724 || phy->chip_id == MILLENIO_CHIP_81725){
                PHYMOD_DEBUG_INFO(("millenioPrbsDirectionSel = DIR_INGRESS\n"));
                dir = DIR_INGRESS;
            } else {
                PHYMOD_DEBUG_INFO(("millenioPrbsDirectionSel = DIR_EGRESS\n"));
                dir = DIR_EGRESS;
            }
        }
        break;
    default:
        PHYMOD_DEBUG_INFO(("millenioPrbsDirectionSel = DIR_BOTH\n"));
        dir = DIR_BOTH;
        break;
    }
    return dir;
}

/**
 * @brief       _plp_millenio_epdm_to_capi_prbs_poly(const plp_millenio_phymod_prbs_poly_t* prbs_poly_ptr, capi_prbs_info_t* prbs_info_ptr)
 * @details     This function is used to transfer EPDM PRBS polynomial definiton to cAPI PRBS polynomial definition
 *
 * @ property   None
 * @ public     None
 * @ private    None
 * @ example    None
 *
 * @param[in]     prbs_poly_ptr: a pointer contains the EPDM PRBS Poly
 * @param[in/out] capi_prbs_info_t: this pointer indicate the CAPI PRBS info
 *
 * @return    returns the performance result of the called methode/function
 */
int _plp_millenio_epdm_to_capi_prbs_poly(const plp_millenio_phymod_prbs_poly_t* prbs_poly_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    capi_prbs_poly_t* poly_ptr = &prbs_info_ptr->op.pcfg.poly;
    PHYMOD_DEBUG_INFO(("prbs poly = %d\n", *prbs_poly_ptr));
    PHYMOD_DEBUG_INFO(("prbs_info_ptr->ptype = %d\n", prbs_info_ptr->ptype));
    PHYMOD_DEBUG_INFO(("prbs_info_ptr->direction = %d\n", prbs_info_ptr->direction));

    if (prbs_info_ptr->ptype == CAPI_PRBS_LINE_WRAPPER) {
        if (prbs_info_ptr->direction == DIR_EGRESS) {
            switch (*prbs_poly_ptr) {
            case phymodPrbsPoly7:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly7 = CAPI_LW_PRBS_GEN_POLY_7\n"));
                poly_ptr->lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_7;
                break;

            case phymodPrbsPoly9:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly9 = CAPI_LW_PRBS_GEN_POLY_9\n"));
                poly_ptr->lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_9;
                break;

            case phymodPrbsPoly10:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly10 = CAPI_LW_PRBS_GEN_POLY_10\n"));
                poly_ptr->lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_10;
                break;

            case phymodPrbsPoly11:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly11 = CAPI_LW_PRBS_GEN_POLY_11\n"));
                poly_ptr->lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_11;
                break;

            case phymodPrbsPoly13:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly13 = CAPI_LW_PRBS_GEN_POLY_13\n"));
                poly_ptr->lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_13;
                break;

            case phymodPrbsPoly15:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly15 = CAPI_LW_PRBS_GEN_POLY_15\n"));
                poly_ptr->lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_15;
                break;

            case phymodPrbsPoly20:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly20 = CAPI_LW_PRBS_GEN_POLY_20\n"));
                poly_ptr->lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_20;
                break;

            case phymodPrbsPoly23:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly23 = CAPI_LW_PRBS_GEN_POLY_23\n"));
                poly_ptr->lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_23;
                break;

            case phymodPrbsPoly31:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly31 = CAPI_LW_PRBS_GEN_POLY_31\n"));
                poly_ptr->lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_31;
                break;

            case phymodPrbsPoly58:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly58 = CAPI_LW_PRBS_GEN_POLY_58\n"));
                poly_ptr->lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_58;
                break;

            case phymodPrbsPoly49:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly49 = CAPI_LW_PRBS_GEN_POLY_49\n"));
                poly_ptr->lw_pgen_poly = CAPI_LW_PRBS_GEN_POLY_49;
                break;

            default:
                PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid prbs poly type\n"));
            }
        }

        if (prbs_info_ptr->direction == DIR_INGRESS) {
            switch (*prbs_poly_ptr) {
            case phymodPrbsPoly7:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly7 = CAPI_LW_PRBS_MON_POLY_7\n"));
                poly_ptr->lw_pmon_poly = CAPI_LW_PRBS_MON_POLY_7;
                break;

            case phymodPrbsPoly9:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly9 = CAPI_LW_PRBS_MON_POLY_9\n"));
                poly_ptr->lw_pmon_poly = CAPI_LW_PRBS_MON_POLY_9;
                break;

            case phymodPrbsPoly10:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly10 = CAPI_LW_PRBS_MON_POLY_10\n"));
                poly_ptr->lw_pmon_poly = CAPI_LW_PRBS_MON_POLY_10;
                break;

            case phymodPrbsPoly11:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly11 = CAPI_LW_PRBS_MON_POLY_11\n"));
                poly_ptr->lw_pmon_poly = CAPI_LW_PRBS_MON_POLY_11;
                break;

            case phymodPrbsPoly13:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly13 = CAPI_LW_PRBS_MON_POLY_13\n"));
                poly_ptr->lw_pmon_poly = CAPI_LW_PRBS_MON_POLY_13;
                break;

            case phymodPrbsPoly15:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly15 = CAPI_LW_PRBS_MON_POLY_15\n"));
                poly_ptr->lw_pmon_poly = CAPI_LW_PRBS_MON_POLY_15;
                break;

            case phymodPrbsPoly20:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly20 = CAPI_LW_PRBS_MON_POLY_20\n"));
                poly_ptr->lw_pmon_poly = CAPI_LW_PRBS_MON_POLY_20;
                break;

            case phymodPrbsPoly23:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly23 = CAPI_LW_PRBS_MON_POLY_23\n"));
                poly_ptr->lw_pmon_poly = CAPI_LW_PRBS_MON_POLY_23;
                break;

            case phymodPrbsPoly31:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly31 = CAPI_LW_PRBS_MON_POLY_31\n"));
                poly_ptr->lw_pmon_poly = CAPI_LW_PRBS_MON_POLY_31;
                break;

            case phymodPrbsPoly58:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly58 = CAPI_LW_PRBS_MON_POLY_58\n"));
                poly_ptr->lw_pmon_poly = CAPI_LW_PRBS_MON_POLY_58;
                break;

            case phymodPrbsPoly49:
                PHYMOD_DEBUG_INFO(("phymodPrbsPoly49 = CAPI_LW_PRBS_MON_POLY_49\n"));
                poly_ptr->lw_pmon_poly = CAPI_LW_PRBS_MON_POLY_49;
                break;

            default:
                PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid prbs poly type\n"));
            }
        }
    }
    else if (prbs_info_ptr->ptype == CAPI_PRBS_BLACKHAWK) {
        switch (*prbs_poly_ptr) {
        case phymodPrbsPoly7:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly7 = CAPI_BH_PRBS_POLY_7\n"));
            poly_ptr->bh_poly = CAPI_BH_PRBS_POLY_7;
            break;

        case phymodPrbsPoly9:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly9 = CAPI_BH_PRBS_POLY_9\n"));
            poly_ptr->bh_poly = CAPI_BH_PRBS_POLY_9;
            break;

        case phymodPrbsPoly10:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly10 = CAPI_BH_PRBS_POLY_10\n"));
            poly_ptr->bh_poly = CAPI_BH_PRBS_POLY_10;
            break;

        case phymodPrbsPoly11:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly11 = CAPI_BH_PRBS_POLY_11\n"));
            poly_ptr->bh_poly = CAPI_BH_PRBS_POLY_11;
            break;

        case phymodPrbsPoly13:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly13 = CAPI_BH_PRBS_POLY_13\n"));
            poly_ptr->bh_poly = CAPI_BH_PRBS_POLY_13;
            break;

        case phymodPrbsPoly15:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly15 = CAPI_BH_PRBS_POLY_15\n"));
            poly_ptr->bh_poly = CAPI_BH_PRBS_POLY_15;
            break;

        case phymodPrbsPoly20:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly20 = CAPI_BH_PRBS_POLY_20\n"));
            poly_ptr->bh_poly = CAPI_BH_PRBS_POLY_20;
            break;

        case phymodPrbsPoly23:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly23 = CAPI_BH_PRBS_POLY_23\n"));
            poly_ptr->bh_poly = CAPI_BH_PRBS_POLY_23;
            break;

        case phymodPrbsPoly31:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly31 = CAPI_BH_PRBS_POLY_31\n"));
            poly_ptr->bh_poly = CAPI_BH_PRBS_POLY_31;
            break;

        case phymodPrbsPoly58:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly58 = CAPI_BH_PRBS_POLY_58\n"));
            poly_ptr->bh_poly = CAPI_BH_PRBS_POLY_58;
            break;

        case phymodPrbsPoly49:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly49 = CAPI_BH_PRBS_POLY_49\n"));
            poly_ptr->bh_poly = CAPI_BH_PRBS_POLY_49;
            break;

        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid prbs poly type \n"));
        }
    }
    else if ((prbs_info_ptr->ptype == CAPI_PRBS_FEC_INGRESS) ||
            (prbs_info_ptr->ptype == CAPI_PRBS_FEC_EGRESS) ||
            (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ||
            (prbs_info_ptr->ptype == CAPI_PRBS_KP4_LINE))  {
        PHYMOD_DEBUG_INFO(("CAPI_FEC prbs_info_ptr->ptype = %d poly:%d\n", prbs_info_ptr->ptype, *prbs_poly_ptr));
        switch (*prbs_poly_ptr) {
        case phymodPrbsPoly31:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly31 = CAPI_FEC_PRBS_GEN_POLY_31\n"));
            poly_ptr->fec_pgen_poly = CAPI_FEC_PRBS_GEN_POLY_31;
            break;

        case phymodPrbsPoly58:
            PHYMOD_DEBUG_INFO(("phymodPrbsPoly58 = CAPI_FEC_PRBS_GEN_POLY_58\n"));
            poly_ptr->fec_pgen_poly = CAPI_FEC_PRBS_GEN_POLY_58;
            break;
        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid prbs poly type \n"));
        }
    }
    return PHYMOD_E_NONE;
}

/**
 * @brief       _plp_millenio_epdm_to_capi_prbs_invert(capi_phy_info_t* phy_info_ptr, const uint32_t* invert_ptr, capi_prbs_info_t* prbs_inf_ptr)
 * @details     This function is used to transfer EPDM PRBS invert configuration to capi PRBS invert configuration
 *
 * @param[in]   invert_ptr: this pointer contail the EPDM PRBS invert information
 * @param[out]  prbs_info_ptr: this pointer contain the capi PRBS information
 *
 * @return    returns the performance result of the called methode/function
 */
int _plp_millenio_epdm_to_capi_prbs_invert(capi_phy_info_t* phy_info_ptr, const uint32_t* invert_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    PHYMOD_DEBUG_INFO(("*invert_ptr = %d\n", *invert_ptr));
    PHYMOD_DEBUG_INFO(("direction = %d\n", prbs_info_ptr->direction));
    PHYMOD_DEBUG_INFO(("invert = %d\n", *invert_ptr));
    switch (prbs_info_ptr->direction) {
        case DIR_BOTH:
            PHYMOD_DEBUG_INFO(("DIR_BOTH\n"));
            prbs_info_ptr->op.pcfg.rx_invert = *invert_ptr;
            prbs_info_ptr->op.pcfg.tx_invert = *invert_ptr;
            break;

        case DIR_INGRESS:
            PHYMOD_DEBUG_INFO(("DIR_INGRESS\n"));
            if (phy_info_ptr->core_ip == CORE_IP_LW){
                prbs_info_ptr->op.pcfg.rx_invert = *invert_ptr;
            } else {
                prbs_info_ptr->op.pcfg.tx_invert = *invert_ptr;
            }
            break;

        case DIR_EGRESS:
            PHYMOD_DEBUG_INFO(("DIR_EGRESS\n"));
            if (phy_info_ptr->core_ip == CORE_IP_LW){
                prbs_info_ptr->op.pcfg.tx_invert = *invert_ptr;
            } else {
                prbs_info_ptr->op.pcfg.rx_invert = *invert_ptr;
            }
            break;

        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid prbs direction \n"));
    }

    return PHYMOD_E_NONE;
}

/**
 * @brief       _plp_millenio_capi_to_epdm_prbs_poly(capi_prbs_info_t* prbs_info_ptr, plp_millenio_phymod_prbs_poly_t* prbs_poly_ptr)
 * @details     This function is used to transfer EPDM PRBS polynomial definiton to cAPI PRBS polynomial definition
 *
 * @param[in]   prbs_info_ptr: this pointer indicate the CAPI PRBS info
 * @param[out]  prbs_poly_ptr: a pointer contains the EPDM PRBS Poly
 *
 * @return    returns the performance result of the called methode/function
 */
int _plp_millenio_capi_to_epdm_prbs_poly(capi_prbs_info_t* prbs_info_ptr, plp_millenio_phymod_prbs_poly_t* prbs_poly_ptr)
{
    capi_prbs_poly_t* poly_ptr = &prbs_info_ptr->op.pcfg.poly;
    PHYMOD_DEBUG_INFO(("ptype = %d\n", prbs_info_ptr->ptype));
    PHYMOD_DEBUG_INFO(("direction = %d\n", prbs_info_ptr->direction));

    if (prbs_info_ptr->ptype == CAPI_PRBS_LINE_WRAPPER) {
        if (prbs_info_ptr->direction == DIR_EGRESS) {
            PHYMOD_DEBUG_INFO(("lw_pgen_poly = %d\n", poly_ptr->lw_pgen_poly));
            switch (poly_ptr->lw_pgen_poly) {
            case CAPI_LW_PRBS_GEN_POLY_7:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_GEN_POLY_7 = phymodPrbsPoly7\n"));
                *prbs_poly_ptr = phymodPrbsPoly7;
                break;

            case CAPI_LW_PRBS_GEN_POLY_9:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_GEN_POLY_9 = phymodPrbsPoly9\n"));
                *prbs_poly_ptr = phymodPrbsPoly9;
                break;

            case CAPI_LW_PRBS_GEN_POLY_10:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_GEN_POLY_10 = phymodPrbsPoly10\n"));
                *prbs_poly_ptr = phymodPrbsPoly10;
                break;

            case CAPI_LW_PRBS_GEN_POLY_11:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_GEN_POLY_11 = phymodPrbsPoly11\n"));
                *prbs_poly_ptr = phymodPrbsPoly11;
                break;

            case CAPI_LW_PRBS_GEN_POLY_13:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_GEN_POLY_13 = phymodPrbsPoly13\n"));
                *prbs_poly_ptr = phymodPrbsPoly13;
                break;

            case CAPI_LW_PRBS_GEN_POLY_15:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_GEN_POLY_15 = phymodPrbsPoly15\n"));
                *prbs_poly_ptr = phymodPrbsPoly15;
                break;

            case CAPI_LW_PRBS_GEN_POLY_20:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_GEN_POLY_20 = phymodPrbsPoly20\n"));
                *prbs_poly_ptr = phymodPrbsPoly20;
                break;

            case CAPI_LW_PRBS_GEN_POLY_23:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_GEN_POLY_23 = phymodPrbsPoly23\n"));
                *prbs_poly_ptr = phymodPrbsPoly23;
                break;

            case CAPI_LW_PRBS_GEN_POLY_31:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_GEN_POLY_31 = phymodPrbsPoly31\n"));
                *prbs_poly_ptr = phymodPrbsPoly31;
                break;

            case CAPI_LW_PRBS_GEN_POLY_58:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_GEN_POLY_58 = phymodPrbsPoly58\n"));
                *prbs_poly_ptr = phymodPrbsPoly58;
                break;

            case CAPI_LW_PRBS_GEN_POLY_49:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_GEN_POLY_49 = phymodPrbsPoly49\n"));
                *prbs_poly_ptr = phymodPrbsPoly49;
                break;

            default:
                PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid prbs poly type \n"));
            }
        }
        if (prbs_info_ptr->direction == DIR_INGRESS) {
            PHYMOD_DEBUG_INFO(("lw_pmon_poly = %d\n", poly_ptr->lw_pmon_poly));
            switch (poly_ptr->lw_pmon_poly) {
            case CAPI_LW_PRBS_MON_POLY_7:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_MON_POLY_7 = phymodPrbsPoly7\n"));
                *prbs_poly_ptr = phymodPrbsPoly7;
                break;

            case CAPI_LW_PRBS_MON_POLY_9:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_MON_POLY_9 = phymodPrbsPoly9\n"));
                *prbs_poly_ptr = phymodPrbsPoly9;
                break;

            case CAPI_LW_PRBS_MON_POLY_10:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_MON_POLY_10 = phymodPrbsPoly10\n"));
                *prbs_poly_ptr = phymodPrbsPoly10;
                break;

            case CAPI_LW_PRBS_MON_POLY_11:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_MON_POLY_11 = phymodPrbsPoly11\n"));
                *prbs_poly_ptr = phymodPrbsPoly11;
                break;

            case CAPI_LW_PRBS_MON_POLY_13:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_MON_POLY_13 = phymodPrbsPoly13\n"));
                *prbs_poly_ptr = phymodPrbsPoly13;
                break;

            case CAPI_LW_PRBS_MON_POLY_15:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_MON_POLY_15 = phymodPrbsPoly15\n"));
                *prbs_poly_ptr = phymodPrbsPoly15;
                break;

            case CAPI_LW_PRBS_MON_POLY_20:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_MON_POLY_20 = phymodPrbsPoly20\n"));
                *prbs_poly_ptr = phymodPrbsPoly20;
                break;

            case CAPI_LW_PRBS_MON_POLY_23:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_MON_POLY_23 = phymodPrbsPoly23\n"));
                *prbs_poly_ptr = phymodPrbsPoly23;
                break;

            case CAPI_LW_PRBS_MON_POLY_31:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_MON_POLY_31 = phymodPrbsPoly31\n"));
                *prbs_poly_ptr = phymodPrbsPoly31;
                break;

            case CAPI_LW_PRBS_MON_POLY_58:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_MON_POLY_58 = phymodPrbsPoly58\n"));
                *prbs_poly_ptr = phymodPrbsPoly58;
                break;

            case CAPI_LW_PRBS_MON_POLY_49:
                PHYMOD_DEBUG_INFO(("CAPI_LW_PRBS_MON_POLY_49 = phymodPrbsPoly49\n"));
                *prbs_poly_ptr = phymodPrbsPoly49;
                break;

            default:
                PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid prbs poly type \n"));
            }
        }
    } else if (prbs_info_ptr->ptype == CAPI_PRBS_BLACKHAWK) {
        PHYMOD_DEBUG_INFO(("bh_poly = %d\n", poly_ptr->bh_poly));
        switch (poly_ptr->bh_poly) {
        case CAPI_BH_PRBS_POLY_7:
            PHYMOD_DEBUG_INFO(("CAPI_BH_PRBS_POLY_7 = phymodPrbsPoly7\n"));
            *prbs_poly_ptr = phymodPrbsPoly7;
            break;

        case CAPI_BH_PRBS_POLY_9:
            PHYMOD_DEBUG_INFO(("CAPI_BH_PRBS_POLY_9 = phymodPrbsPoly9\n"));
            *prbs_poly_ptr = phymodPrbsPoly9;
            break;

        case CAPI_BH_PRBS_POLY_10:
            PHYMOD_DEBUG_INFO(("CAPI_BH_PRBS_POLY_10 = phymodPrbsPoly10\n"));
            *prbs_poly_ptr = phymodPrbsPoly10;
            break;

        case CAPI_BH_PRBS_POLY_11:
            PHYMOD_DEBUG_INFO(("CAPI_BH_PRBS_POLY_11 = phymodPrbsPoly11\n"));
            *prbs_poly_ptr = phymodPrbsPoly11;
            break;

        case CAPI_BH_PRBS_POLY_13:
            PHYMOD_DEBUG_INFO(("CAPI_BH_PRBS_POLY_13 = phymodPrbsPoly13\n"));
            *prbs_poly_ptr = phymodPrbsPoly13;
            break;

        case CAPI_BH_PRBS_POLY_15:
            PHYMOD_DEBUG_INFO(("CAPI_BH_PRBS_POLY_15 = phymodPrbsPoly15\n"));
            *prbs_poly_ptr = phymodPrbsPoly15;
            break;

        case CAPI_BH_PRBS_POLY_20:
            PHYMOD_DEBUG_INFO(("CAPI_BH_PRBS_POLY_20 = phymodPrbsPoly20\n"));
            *prbs_poly_ptr = phymodPrbsPoly20;
            break;

        case CAPI_BH_PRBS_POLY_23:
            PHYMOD_DEBUG_INFO(("CAPI_BH_PRBS_POLY_23 = phymodPrbsPoly23\n"));
            *prbs_poly_ptr = phymodPrbsPoly23;
            break;

        case CAPI_BH_PRBS_POLY_31:
            PHYMOD_DEBUG_INFO(("CAPI_BH_PRBS_POLY_31 = phymodPrbsPoly31\n"));
            *prbs_poly_ptr = phymodPrbsPoly31;
            break;

        case CAPI_BH_PRBS_POLY_58:
            PHYMOD_DEBUG_INFO(("CAPI_BH_PRBS_POLY_58 = phymodPrbsPoly58\n"));
            *prbs_poly_ptr = phymodPrbsPoly58;
            break;

        case CAPI_BH_PRBS_POLY_49:
            PHYMOD_DEBUG_INFO(("CAPI_BH_PRBS_POLY_49 = phymodPrbsPoly49\n"));
            *prbs_poly_ptr = phymodPrbsPoly49;
            break;

        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid prbs poly type \n"));
        }
    } else if ((prbs_info_ptr->ptype == CAPI_PRBS_FEC_INGRESS) ||
            (prbs_info_ptr->ptype == CAPI_PRBS_FEC_EGRESS) ||
            (prbs_info_ptr->ptype == CAPI_PRBS_KP4_CLIENT) ||
            (prbs_info_ptr->ptype == CAPI_PRBS_KP4_LINE))  {
         PHYMOD_DEBUG_INFO(("CAPI_FEC prbs_info_ptr->ptype = %d poly:%d\n", prbs_info_ptr->ptype, poly_ptr->fec_pgen_poly));
          switch (poly_ptr->fec_pgen_poly) {
                case  CAPI_FEC_PRBS_GEN_POLY_58:
                    PHYMOD_DEBUG_INFO(("phymodPrbsPoly31 = CAPI_FEC_PRBS_GEN_POLY_58\n"));
                   *prbs_poly_ptr = phymodPrbsPoly58;
                    break;

                case CAPI_FEC_PRBS_GEN_POLY_31:
                    PHYMOD_DEBUG_INFO(("phymodPrbsPoly58 = CAPI_FEC_PRBS_GEN_POLY_31\n"));
                    *prbs_poly_ptr = phymodPrbsPoly31;
                    break;
                default:
                    PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid prbs poly type \n"));
        }
    }

    return PHYMOD_E_NONE;
}

/**
 * @brief       _plp_millenio_capi_to_epdm_prbs_invert(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr, uint32_t* invert_ptr)
 * @details     This function is used to transfer capi PRBS invert configuration to EPDM PRBS invert configuration
 *
 * @param[in]   prbs_info_ptr: this pointer contain the capi PRBS information
 * @param[out]  invert_ptr: this pointer contail the EPDM PRBS invert information
 *
 * @return    returns the performance result of the called methode/function
 */
int _plp_millenio_capi_to_epdm_prbs_invert(capi_phy_info_t* phy_info_ptr, capi_prbs_info_t* prbs_info_ptr, uint32_t* invert_ptr)
{
    PHYMOD_DEBUG_INFO(("ptype = %d\n", prbs_info_ptr->ptype));
    PHYMOD_DEBUG_INFO(("direction = %d\n", prbs_info_ptr->direction));
    switch (prbs_info_ptr->direction) {
        case DIR_BOTH:
            PHYMOD_DEBUG_INFO(("DIR_BOTH\n"));
            *invert_ptr = prbs_info_ptr->op.pcfg.tx_invert;
            PHYMOD_DEBUG_INFO(("invert = %d\n", *invert_ptr));
            break;

        case DIR_INGRESS:
            PHYMOD_DEBUG_INFO(("DIR_INGRESS\n"));
            if (phy_info_ptr->core_ip == CORE_IP_LW)
                *invert_ptr = prbs_info_ptr->op.pcfg.rx_invert;
            else
                *invert_ptr = prbs_info_ptr->op.pcfg.tx_invert;
            break;

        case DIR_EGRESS:
            PHYMOD_DEBUG_INFO(("DIR_EGRESS\n"));
            if (phy_info_ptr->core_ip == CORE_IP_LW){
                *invert_ptr = prbs_info_ptr->op.pcfg.tx_invert;
            }
            else {
                *invert_ptr = prbs_info_ptr->op.pcfg.rx_invert;
            }
            break;

        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid prbs direction \n"));
    }
    return PHYMOD_E_NONE;
}

/**
 * @brief       _plp_millenio_epdm_to_capi_prbs_enable(uint32_t* prbs_enable_ptr, capi_prbs_info_t* prbs_inf0_ptr)
 * @details     This function is used to transfer EPDM PRBS enable configuration to capi PRBS enable configuration
 *
 * @param[in]   prbs_enable_ptr: this pointer contain EPDM PRBS enable inforation
 * @param[out]  prbs_info_ptr: this pointer contain capi PRBS enable information
 *
 * @return    returns the performance result of the called methode/function
 */
int _plp_millenio_epdm_to_capi_prbs_enable(uint32_t* prbs_enable_ptr, capi_prbs_info_t* prbs_info_ptr)
{
    PHYMOD_DEBUG_INFO(("ptype = %d\n", prbs_info_ptr->ptype));
    PHYMOD_DEBUG_INFO(("*prbs_enable_ptr = %d\n", *prbs_enable_ptr));
    prbs_info_ptr->op.pen.enable = (capi_enable_t) * prbs_enable_ptr;

    return PHYMOD_E_NONE;
}


/**
 * @brief      _plp_millenio_capi_to_epdm_prbs_enable(capi_prbs_info_t* prbs_inf_ptr, uint32_t* en_ptr,)
 * @details     This function is used to transfer capi PRBS enable configuration to EPDM PRBS enable configuration
 *
 * @param[in]   prbs_inf_ptr: this pointer contain capi PRBS enable information
 * @param[out]   en_ptr: this pointer contain EPDM PRBS enable inforation
 *
 * @return    returns the performance result of the called methode/function
 */
int _plp_millenio_capi_to_epdm_prbs_enable(capi_prbs_info_t* prbs_inf_ptr, uint32_t* en_ptr)
{
    PHYMOD_DEBUG_INFO(("ptype = %d\n", prbs_inf_ptr->ptype));
    PHYMOD_DEBUG_INFO(("direction = %d\n", prbs_inf_ptr->direction));
    PHYMOD_DEBUG_INFO(("op.pen.enable = %d\n", prbs_inf_ptr->op.pen.enable));
    *en_ptr = (uint32_t) prbs_inf_ptr->op.pen.enable;
    /* en_ptr->enable = prbs_inf_ptr->op.pen.enable; */
    /* en_ptr->interval = prbs_inf_ptr->op.pen.interval; */
    /* en_ptr->count = prbs_inf_ptr->op.pen.count; */

    return PHYMOD_E_NONE;
}


/**
 * @brief      _plp_millenio_capi_to_epdm_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_status_t* capi_prbs_status_ptr, millenio_prbs_status_t* epdm_prbs_status_ptr)
 * @details     This function is used to transfer capi PRBS status to EPDM PRBS status
 *
 * @param[in]   capi_prbs_status_ptr: a pointer contain the capi PRBS status
 * @param[out]  epdm_prbs_status_ptr: this pointer .....
 *
 * @return    returns the performance result of the called methode/function
 */
int _plp_millenio_capi_to_epdm_prbs_status(capi_phy_info_t* phy_info_ptr, capi_prbs_status_t* capi_prbs_status_ptr, millenio_prbs_status_t* epdm_prbs_status_ptr)
{
    PHYMOD_DEBUG_INFO(("ptype = %d\n", capi_prbs_status_ptr->prbs_type));
    PHYMOD_DEBUG_INFO(("lock = %d\n", capi_prbs_status_ptr->lock));
    PHYMOD_DEBUG_INFO(("lock_loss = %d\n", capi_prbs_status_ptr->lock_loss));
    PHYMOD_DEBUG_INFO(("s_err = %llu\n", capi_prbs_status_ptr->err.s_err));
    epdm_prbs_status_ptr->prbs_lock = capi_prbs_status_ptr->lock;
    epdm_prbs_status_ptr->prbs_lock_loss = capi_prbs_status_ptr->lock_loss;
    if (phy_info_ptr->core_ip == CORE_IP_LW) {
        epdm_prbs_status_ptr->err.ml_err.msb_err = capi_prbs_status_ptr->err.ml_err.msb_err;
        epdm_prbs_status_ptr->err.ml_err.lsb_err = capi_prbs_status_ptr->err.ml_err.lsb_err;
    } else {
        epdm_prbs_status_ptr->err.s_err = capi_prbs_status_ptr->err.s_err;
    }

    return PHYMOD_E_NONE;
}


/**
 * @brief _plp_millenio_capi_to_epdm_phy_diagnostics(capi_diag_info_t* diag_info_ptr, phymod_phy_pam4_diagnostics_t* phy_diag_ptr)
 * @details     This function is used to converts FW diag info to EPDM diag info
 *
 * @param[in]   diag_info_ptr: a pointer to capi diag info
 * @param[out]  phy_diag_ptr: a pointer to the epdm core diagnostic
 *
 * @return      returns the performance result of the called methode/function
 */
int _plp_millenio_capi_to_epdm_phy_diagnostics(capi_diag_info_t* diag_info_ptr, phymod_phy_pam4_diagnostics_t* phy_diag_ptr)
{
    uint16_t idxt;
    PHYMOD_MEMSET((void *)phy_diag_ptr, 0, sizeof(phymod_phy_pam4_diagnostics_t));
    phy_diag_ptr->signal_detect = diag_info_ptr->signal_detect;
    phy_diag_ptr->vga_bias_reduced = diag_info_ptr->vga_bias_reduced;
    phy_diag_ptr->postc_metric = diag_info_ptr->postc_metric;
    if (diag_info_ptr->osr_mode == 1) {
        phy_diag_ptr->osr_mode = phymodOversampleMode1;
    } if (diag_info_ptr->osr_mode == 2) {
        phy_diag_ptr->osr_mode = phymodOversampleMode2;
    } if (diag_info_ptr->osr_mode == 4) {
        phy_diag_ptr->osr_mode = phymodOversampleMode4;
    } if (diag_info_ptr->osr_mode == 8) {
        phy_diag_ptr->osr_mode = phymodOversampleMode8;
    }
    phy_diag_ptr->pmd_mode = diag_info_ptr->pmd_mode;
    phy_diag_ptr->rx_lock = diag_info_ptr->rx_lock;
    phy_diag_ptr->rx_ppm = diag_info_ptr->rx_ppm;
    phy_diag_ptr->tx_ppm = diag_info_ptr->tx_ppm;
    phy_diag_ptr->clk90_offset = diag_info_ptr->clk90_offset;
    phy_diag_ptr->clkp1_offset = diag_info_ptr->clkp1_offset;
    phy_diag_ptr->p1_lvl = diag_info_ptr->p1_lvl;
    phy_diag_ptr->m1_lvl = diag_info_ptr->m1_lvl;
    phy_diag_ptr->dfe1_dcd = diag_info_ptr->dfe1_dcd;
    phy_diag_ptr->dfe2_dcd = diag_info_ptr->dfe2_dcd;
    phy_diag_ptr->slicer_target = diag_info_ptr->slicer_target;
    PHYMOD_MEMCPY(&phy_diag_ptr->slicer_offset, &diag_info_ptr->slicer_offset, sizeof(plp_millenio_phymod_diag_slicer_offset_t));
    PHYMOD_MEMCPY(&phy_diag_ptr->eyescan, &diag_info_ptr->eyescan, sizeof(plp_millenio_phymod_diag_eyescan_t));
    phy_diag_ptr->state_machine_status = diag_info_ptr->state_machine_status;
    phy_diag_ptr->link_time = diag_info_ptr->link_time;
    phy_diag_ptr->pf_main = diag_info_ptr->pf_main;
    phy_diag_ptr->pf_hiz = diag_info_ptr->pf_hiz;
    phy_diag_ptr->pf_bst = diag_info_ptr->pf_bst;
    phy_diag_ptr->pf_low = diag_info_ptr->pf_low;
    phy_diag_ptr->pf2_ctrl = diag_info_ptr->pf2_ctrl;
    phy_diag_ptr->vga = diag_info_ptr->vga;
    phy_diag_ptr->dc_offset = diag_info_ptr->dc_offset;
    phy_diag_ptr->p1_lvl_ctrl = diag_info_ptr->p1_lvl_ctrl;
    phy_diag_ptr->dfe1 = diag_info_ptr->dfe1;
    phy_diag_ptr->dfe2 = diag_info_ptr->dfe2;
    phy_diag_ptr->dfe3 = diag_info_ptr->dfe3;
    phy_diag_ptr->dfe4 = diag_info_ptr->dfe4;
    phy_diag_ptr->dfe5 = diag_info_ptr->dfe5;
    phy_diag_ptr->dfe6 = diag_info_ptr->dfe6;
    phy_diag_ptr->txfir_pre = diag_info_ptr->txfir_pre;
    phy_diag_ptr->txfir_main = diag_info_ptr->txfir_main;
    phy_diag_ptr->txfir_post1 = diag_info_ptr->txfir_post1;
    phy_diag_ptr->txfir_post2 = diag_info_ptr->txfir_post2;
    phy_diag_ptr->txfir_post3 = diag_info_ptr->txfir_post3;
    phy_diag_ptr->tx_amp_ctrl = diag_info_ptr->tx_amp_ctrl;
    phy_diag_ptr->br_pd_en = diag_info_ptr->br_pd_en;
    phy_diag_ptr->state_mfg_diag_inst = diag_info_ptr->state_mfg_diag_inst;           /**< Specfic device block */
    phy_diag_ptr->state_mfg_diag_op_type = diag_info_ptr->state_mfg_diag_op_type;     /**< Operation type */
    phy_diag_ptr->state_mfg_diag_op_cmd = diag_info_ptr->state_mfg_diag_op_cmd;       /**< Operation type */
    phy_diag_ptr->state_mfg_diag_arg = diag_info_ptr->state_mfg_diag_arg;             /**< Argument pointer */
    phy_diag_ptr->txfir_pre2 = diag_info_ptr->txfir_pre2;
    phy_diag_ptr->pf3_ctrl = diag_info_ptr->pf3_ctrl;
    phy_diag_ptr->ffe_enable = diag_info_ptr->ffe_enable;
    phy_diag_ptr->ffe1 = diag_info_ptr->ffe1;
    phy_diag_ptr->ffe2 = diag_info_ptr->ffe2;
    phy_diag_ptr->lane_reset_state = diag_info_ptr->lane_reset_state;
    phy_diag_ptr->tx_reset_state = diag_info_ptr->tx_reset_state;
    phy_diag_ptr->uc_stop_state = diag_info_ptr->uc_stop_state;
    phy_diag_ptr->ucv_lane_status = diag_info_ptr->ucv_lane_status;
    phy_diag_ptr->tx_pll_select = diag_info_ptr->tx_pll_select;
    phy_diag_ptr->rx_pll_select = diag_info_ptr->rx_pll_select;

    phy_diag_ptr->rx_ppm_real = diag_info_ptr->rx_ppm_real;
    phy_diag_ptr->tx_ppm_real = diag_info_ptr->tx_ppm_real;
    phy_diag_ptr->modulation  = diag_info_ptr->modulation;
    PHYMOD_MEMCPY((void *)phy_diag_ptr->dc_offset_array, diag_info_ptr->dc_offset_array, sizeof(int8_t)*48);
    PHYMOD_MEMCPY((void *)phy_diag_ptr->dc_offset_real, diag_info_ptr->dc_offset_real, sizeof(plp_float_t)*48);
    phy_diag_ptr->snr         = diag_info_ptr->snr;
    phy_diag_ptr->slice_historgram = diag_info_ptr->slice_historgram;
    PHYMOD_MEMCPY((void *)phy_diag_ptr->ffe_real, diag_info_ptr->ffe_real, sizeof(plp_float_t)*24);
    PHYMOD_MEMCPY((void *)phy_diag_ptr->tr_skew, diag_info_ptr->tr_skew, sizeof(uint8_t)*8);
    phy_diag_ptr->peaking_filter = diag_info_ptr->peaking_filter;
    PHYMOD_MEMCPY((void *)phy_diag_ptr->capture_mem_adc, diag_info_ptr->capture_mem_adc, sizeof(int8_t)*576);
    PHYMOD_MEMCPY((void *)phy_diag_ptr->capture_mem_eq, diag_info_ptr->capture_mem_eq, sizeof(int8_t)*576);
    PHYMOD_MEMCPY((void *)phy_diag_ptr->dpga_array, diag_info_ptr->dpga_array, sizeof(int8_t)*48);
    PHYMOD_MEMCPY((void *)phy_diag_ptr->dpga_real, diag_info_ptr->dpga_real, sizeof(plp_float_t)*48);
    phy_diag_ptr->tr_phase = diag_info_ptr->tr_phase;
    phy_diag_ptr->eye_size = diag_info_ptr->rx_eye_size;
    PHYMOD_DEBUG_INFO(("\tsignal_detect \t     %d\r\n", phy_diag_ptr->signal_detect));
    PHYMOD_DEBUG_INFO(("\tcdr rx_lock \t     %d\r\n", phy_diag_ptr->rx_lock));

    /*pmd_mode*/
    /*diag_info.pmd_mode = func_mode_2_modulation[rd_field_(plp_millenio_lw_bbaddr,COMMON_LANE_MODE_REG, FUNCTION_MODE, phy_info_ptr->phy_id)];*/
    /*osr_mode*/
    PHYMOD_DEBUG_INFO(("\tosr_mode \t     %d\r\n", phy_diag_ptr->osr_mode));
    /*vga*/
    PHYMOD_DEBUG_INFO(("\tvga \t     %d\r\n", phy_diag_ptr->vga));
#ifdef SERDES_API_FLOATING_POINT
    /*rx ppm & rx_ppm_real*/
    PHYMOD_DEBUG_INFO(("\trx_ppm       %d  rx_ppm_real    %f \r\n", phy_diag_ptr->rx_ppm, phy_diag_ptr->rx_ppm_real));
    /*tx ppm & tx_ppm_real*/
    PHYMOD_DEBUG_INFO(("\ttx_ppm       %d  tx_ppm_real    %f \r\n", phy_diag_ptr->tx_ppm, phy_diag_ptr->tx_ppm_real));
#else
    /*rx ppm & rx_ppm_real*/
    PHYMOD_DEBUG_INFO(("\trx_ppm       %d  rx_ppm_real    %d \r\n", phy_diag_ptr->rx_ppm, phy_diag_ptr->rx_ppm_real));
    /*tx ppm & tx_ppm_real*/
    PHYMOD_DEBUG_INFO(("\ttx_ppm       %d  tx_ppm_real    %d \r\n", phy_diag_ptr->tx_ppm, phy_diag_ptr->tx_ppm_real));
#endif
    /*txfir_pre2*/
    /*txfir_pre*/
    /*txfir_main*/
    /*txfir_post1*/
    /*txfir_post2*/
    /*txfir_post3*/
    PHYMOD_DEBUG_INFO(("\ttxfir_pre2       %d  \r\n", phy_diag_ptr->txfir_pre2));
    PHYMOD_DEBUG_INFO(("\ttxfir_pre       %d \r\n",  phy_diag_ptr->txfir_pre));
    PHYMOD_DEBUG_INFO(("\ttxfir_main       %d \r\n", phy_diag_ptr->txfir_main));
    PHYMOD_DEBUG_INFO(("\ttxfir_post1       %d \r\n", phy_diag_ptr->txfir_post1));
    PHYMOD_DEBUG_INFO(("\ttxfir_post2       %d \r\n", phy_diag_ptr->txfir_post2));
    PHYMOD_DEBUG_INFO(("\ttxfir_post3       %d \r\n", phy_diag_ptr->txfir_post3));

    /*dfe1*/
    /*dfe2*/
    PHYMOD_DEBUG_INFO(("\tdfe1       %d \r\n", phy_diag_ptr->dfe1));
    PHYMOD_DEBUG_INFO(("\tdfe2       %d \r\n", phy_diag_ptr->dfe2));
    /* modulation;              */
    PHYMOD_DEBUG_INFO(("\tmodulation        %s \r\n", phy_diag_ptr->modulation?"PAM4":"NRZ"));
    /* dc_offset_array[48];      */
    for(idxt=0; idxt<6; idxt++) {
        PHYMOD_DEBUG_INFO(("\tdc_offset up %d    %d    %d    %d    %d    %d    %d    %d \r\n",
        phy_diag_ptr->dc_offset_array[idxt*8], phy_diag_ptr->dc_offset_array[idxt*8+1], phy_diag_ptr->dc_offset_array[idxt*8+2], phy_diag_ptr->dc_offset_array[idxt*8+3],
        phy_diag_ptr->dc_offset_array[idxt*8+4], phy_diag_ptr->dc_offset_array[idxt*8+5], phy_diag_ptr->dc_offset_array[idxt*8+6], phy_diag_ptr->dc_offset_array[idxt*8+7]));
    }
    for(idxt=0; idxt<6; idxt++) {
#ifdef SERDES_API_FLOATING_POINT
        PHYMOD_DEBUG_INFO(("\tdc_offset real up-- %f    %f    %f    %f    %f    %f    %f    %f \r\n",
        phy_diag_ptr->dc_offset_real[idxt*8], phy_diag_ptr->dc_offset_real[idxt*8+1], phy_diag_ptr->dc_offset_real[idxt*8+2], phy_diag_ptr->dc_offset_real[idxt*8+3],
        phy_diag_ptr->dc_offset_real[idxt*8+4], phy_diag_ptr->dc_offset_real[idxt*8+5], phy_diag_ptr->dc_offset_real[idxt*8+6], phy_diag_ptr->dc_offset_real[idxt*8+7]));
#else
        PHYMOD_DEBUG_INFO(("\tdc_offset real up-- %d    %d    %d    %d    %d    %d    %d    %d \r\n",
        phy_diag_ptr->dc_offset_real[idxt*8], phy_diag_ptr->dc_offset_real[idxt*8+1], phy_diag_ptr->dc_offset_real[idxt*8+2], phy_diag_ptr->dc_offset_real[idxt*8+3],
        phy_diag_ptr->dc_offset_real[idxt*8+4], phy_diag_ptr->dc_offset_real[idxt*8+5], phy_diag_ptr->dc_offset_real[idxt*8+6], phy_diag_ptr->dc_offset_real[idxt*8+7]));
#endif
    }

#ifdef SERDES_API_FLOATING_POINT
    /* snr;                      */
    PHYMOD_DEBUG_INFO(("\tsnr        %f \r\n", phy_diag_ptr->snr));
    /* slice_historgram;      */
    PHYMOD_DEBUG_INFO(("\tslice_histogram        %f \r\n", phy_diag_ptr->slice_historgram));
#else
    /* snr;                      */
    PHYMOD_DEBUG_INFO(("\tsnr        %d \r\n", phy_diag_ptr->snr));
    /* slice_historgram;      */
    PHYMOD_DEBUG_INFO(("\tslice_histogram        %d \r\n", phy_diag_ptr->slice_historgram));
#endif

     /* ffe_real[24];          */
    for(idxt=0; idxt<4; idxt++) {
#ifdef SERDES_API_FLOATING_POINT
        PHYMOD_DEBUG_INFO(("\tffe value %f    %f    %f    %f    %f    %f \r\n",
        phy_diag_ptr->ffe_real[idxt*6], phy_diag_ptr->ffe_real[idxt*6+1], phy_diag_ptr->ffe_real[idxt*6+2],
        phy_diag_ptr->ffe_real[idxt*6+3], phy_diag_ptr->ffe_real[idxt*6+4], phy_diag_ptr->ffe_real[idxt*6+5]));
#else
        PHYMOD_DEBUG_INFO(("\tffe value %d    %d    %d    %d    %d    %d \r\n",
        phy_diag_ptr->ffe_real[idxt*6], phy_diag_ptr->ffe_real[idxt*6+1], phy_diag_ptr->ffe_real[idxt*6+2],
        phy_diag_ptr->ffe_real[idxt*6+3], phy_diag_ptr->ffe_real[idxt*6+4], phy_diag_ptr->ffe_real[idxt*6+5]));
#endif

    }
    /* tr_skew[8];              */
    PHYMOD_DEBUG_INFO(("\ttr_skew  %d    %d    %d    %d    %d    %d    %d    %d \r\n",
    phy_diag_ptr->tr_skew[0], phy_diag_ptr->tr_skew[1], phy_diag_ptr->tr_skew[2], phy_diag_ptr->tr_skew[3],
    phy_diag_ptr->tr_skew[4], phy_diag_ptr->tr_skew[5], phy_diag_ptr->tr_skew[6], phy_diag_ptr->tr_skew[7]));

    /* peaking_filter;          */
    PHYMOD_DEBUG_INFO(("\tpeaking filter        %d \r\n", phy_diag_ptr->peaking_filter));

    /* capture_mem_adc[576];    read src_sel=1  */
    for (idxt=0; idxt<144; idxt++) {
        PHYMOD_DEBUG_INFO(("\tcapture_mem_adc  %d    %d    %d   %d  \r\n",
        phy_diag_ptr->capture_mem_adc[idxt*4], phy_diag_ptr->capture_mem_adc[idxt*4+1], phy_diag_ptr->capture_mem_adc[idxt*4+2], phy_diag_ptr->capture_mem_adc[idxt*4+3]));
    }
    /* capture_mem_adc[576];    read src_sel=1  */
    for (idxt=0; idxt<144; idxt++) {
        PHYMOD_DEBUG_INFO(("\tcapture_mem_eq  %d    %d    %d   %d  \r\n",
        phy_diag_ptr->capture_mem_eq[idxt*4], phy_diag_ptr->capture_mem_eq[idxt*4+1], phy_diag_ptr->capture_mem_eq[idxt*4+2], phy_diag_ptr->capture_mem_eq[idxt*4+3]));
    }

    /* tr_phase;              */
    PHYMOD_DEBUG_INFO(("\ttr phase     %d \r\n", phy_diag_ptr->tr_phase));

    /* linktime  */
    PHYMOD_DEBUG_INFO(("\tlinktime (ms)   %d \r\n", phy_diag_ptr->link_time));

    PHYMOD_DEBUG_INFO(("\teye_size   %d \r\n", phy_diag_ptr->eye_size));
    return PHYMOD_E_NONE;
}


#endif /* PHYMOD_MILLENIO_SUPPORT*/
