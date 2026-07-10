  /*
  *
  * $Id: millenio_cfg_seq_adaptor.c,  $
  *
  *
  *
  * $Copyright: (c) 2020 Broadcom.
  * Broadcom Proprietary and Confidential. All rights reserved.$
  *
  */

#include <phymod/phymod.h>
#include <phymod/phymod.h>
#include <phymod/phymod_dispatch.h>
#include "millenio_cfg_seq_adapter.h"
#include "millenio_common_adapter.h"
#include "millenio_common.h"

int _plp_millenio_epdm_to_capi_download_mode(plp_millenio_phymod_firmware_load_method_t load_method, capi_download_mode_t* download_mode)
{
    PHYMOD_DEBUG_INFO(("Firmware load_method = %d\n", load_method));
    switch (load_method)
    {
        case phymodFirmwareLoadMethodInternal: /**< Load FW internaly (MDIO)*/
            *download_mode = CAPI_DOWNLOAD_MODE_MDIO_SRAM;
        break;
        case phymodFirmwareLoadMethodProgEEPROM: /**< Load FW internaly (MDIO) EEPROM*/
            *download_mode = CAPI_DOWNLOAD_MODE_MDIO_EEPROM;
        break;
        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid firmware load method\n"));
    }
    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_power(const plp_millenio_phymod_phy_power_t *power, capi_phy_power_t* capi_power)
{
    PHYMOD_DEBUG_INFO(("power->tx = %d power->rx = %d \n", power->tx, power->rx));

    switch (power->tx) {
        case phymodPowerOff:
        capi_power->tx = CAPI_SWITCH_OFF;
        break;
        case phymodPowerOn:
        PHYMOD_DEBUG_INFO(("phymodPowerOn = CAPI_SWITCH_ON\n"));
        capi_power->tx = CAPI_SWITCH_ON;
        break;
        case phymodPowerOffOn:
        PHYMOD_DEBUG_INFO(("phymodPowerOffOn = CAPI_SWITCH_TOGGLE\n"));
        capi_power->tx = CAPI_SWITCH_TOGGLE;
        break;
        case phymodPowerNoChange:
        PHYMOD_DEBUG_INFO(("phymodPowerNoChange = CAPI_SWITCH_NONE\n"));
        capi_power->tx = CAPI_SWITCH_NONE;
        break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid power->tx\n"));
    }
    switch (power->rx) {
        case phymodPowerOff:
        capi_power->rx = CAPI_SWITCH_OFF;
        break;
        case phymodPowerOn:
        PHYMOD_DEBUG_INFO(("phymodPowerOn = CAPI_SWITCH_ON\n"));
        capi_power->rx = CAPI_SWITCH_ON;
        break;
        case phymodPowerOffOn:
        PHYMOD_DEBUG_INFO(("phymodPowerOffOn = CAPI_SWITCH_TOGGLE\n"));
        capi_power->rx = CAPI_SWITCH_TOGGLE;
        break;
        case phymodPowerNoChange:
        PHYMOD_DEBUG_INFO(("phymodPowerNoChange = CAPI_SWITCH_NONE\n"));
        capi_power->rx = CAPI_SWITCH_NONE;
        break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid power->rx\n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_capi_to_epdm_power(const capi_phy_power_t* capi_power, plp_millenio_phymod_phy_power_t *power)
{
    PHYMOD_DEBUG_INFO(("capi_power->tx = %d capi_power->rx = %d \n", capi_power->tx, capi_power->rx));

    switch (capi_power->tx) {
        case CAPI_SWITCH_OFF:
        PHYMOD_DEBUG_INFO(("CAPI_SWITCH_OFF = phymodPowerOff\n"));
        power->tx = phymodPowerOff;
        break;
        case CAPI_SWITCH_ON:
        PHYMOD_DEBUG_INFO(("CAPI_SWITCH_ON = phymodPowerOn\n"));
        power->tx = phymodPowerOn;
        break;
        case CAPI_SWITCH_TOGGLE:
        PHYMOD_DEBUG_INFO(("CAPI_SWITCH_TOGGLE = phymodPowerOffOn\n"));
        power->tx = phymodPowerOffOn;
        break;
        case CAPI_SWITCH_NONE:
        PHYMOD_DEBUG_INFO(("CAPI_SWITCH_NONE = phymodPowerNoChange\n"));
        power->tx = phymodPowerNoChange;
        break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid capi_power->tx\n"));
    }
    switch (capi_power->rx) {
        case CAPI_SWITCH_OFF:
        PHYMOD_DEBUG_INFO(("CAPI_SWITCH_OFF = phymodPowerOff\n"));
        power->rx = phymodPowerOff;
        break;
        case CAPI_SWITCH_ON:
        PHYMOD_DEBUG_INFO(("CAPI_SWITCH_ON = phymodPowerOn\n"));
        power->rx = phymodPowerOn;
        break;
        case CAPI_SWITCH_TOGGLE:
        PHYMOD_DEBUG_INFO(("CAPI_SWITCH_TOGGLE = phymodPowerOffOn\n"));
        power->rx = phymodPowerOffOn;
        break;
        case CAPI_SWITCH_NONE:
        PHYMOD_DEBUG_INFO(("CAPI_SWITCH_NONE = phymodPowerNoChange\n"));
        power->rx = phymodPowerNoChange;
        break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid capi_power->rx\n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_loopback(plp_millenio_phymod_loopback_mode_t loopback, capi_loopback_mode_t *capi_loopback_mode)
{
    PHYMOD_DEBUG_INFO(("loopback = %d\n", loopback));

    switch (loopback) {
        case phymodLoopbackGlobal:
        PHYMOD_DEBUG_INFO(("phymodLoopbackGlobal = CAPI_GLOBAL_LOOPBACK_MODE\n"));
        *capi_loopback_mode = CAPI_GLOBAL_LOOPBACK_MODE;
        break;
        case phymodLoopbackGlobalPMD:
        PHYMOD_DEBUG_INFO(("phymodLoopbackGlobalPMD = CAPI_GLOBAL_PMD_LOOPBACK_MODE\n"));
        *capi_loopback_mode = CAPI_GLOBAL_PMD_LOOPBACK_MODE;
        break;
        case phymodLoopbackGlobalPCS:
        PHYMOD_DEBUG_INFO(("phymodLoopbackGlobalPCS = CAPI_GLOBAL_PCS_LOOPBACK_MODE\n"));
        *capi_loopback_mode = CAPI_GLOBAL_PCS_LOOPBACK_MODE;
        break;
        case phymodLoopbackRemotePMD:
        PHYMOD_DEBUG_INFO(("phymodLoopbackRemotePMD = CAPI_REMOTE_PMD_LOOPBACK_MODE\n"));
        *capi_loopback_mode = CAPI_REMOTE_PMD_LOOPBACK_MODE;
        break;
        case phymodLoopbackRemotePCS:
        PHYMOD_DEBUG_INFO(("phymodLoopbackRemotePCS = CAPI_REMOTE_PCS_LOOPBACK_MODE\n"));
        *capi_loopback_mode = CAPI_REMOTE_PCS_LOOPBACK_MODE;
        break;
        case phymodLoopbackSysGlobal:
        PHYMOD_DEBUG_INFO(("phymodLoopbackSysGlobal = CAPI_SYSTEM_GLOBAL_LOOPBACK_MODE\n"));
        *capi_loopback_mode = CAPI_SYSTEM_GLOBAL_LOOPBACK_MODE;
        break;
        case phymodLoopbackSysGlobalPMD:
        PHYMOD_DEBUG_INFO(("phymodLoopbackSysGlobalPMD = CAPI_SYSTEM_GLOBAL_PMD_LOOPBACK_MODE\n"));
        *capi_loopback_mode = CAPI_SYSTEM_GLOBAL_PMD_LOOPBACK_MODE;
        break;
        case phymodLoopbackSysGlobalPCS:
        PHYMOD_DEBUG_INFO(("phymodLoopbackSysGlobalPCS = CAPI_SYSTEM_GLOBAL_PCS_LOOPBACK_MODE\n"));
        *capi_loopback_mode = CAPI_SYSTEM_GLOBAL_PCS_LOOPBACK_MODE;
        break;
        case phymodLoopbackSysRemotePMD:
        PHYMOD_DEBUG_INFO(("phymodLoopbackSysRemotePMD = CAPI_SYSTEM_REMOTE_PMD_LOOPBACK_MODE\n"));
        *capi_loopback_mode = CAPI_SYSTEM_REMOTE_PMD_LOOPBACK_MODE;
        break;
        case phymodLoopbackSysRemotePCS:
        PHYMOD_DEBUG_INFO(("phymodLoopbackSysRemotePCS = CAPI_SYSTEM_REMOTE_PCS_LOOPBACK_MODE\n"));
        *capi_loopback_mode = CAPI_SYSTEM_REMOTE_PCS_LOOPBACK_MODE;
        break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid loopback mode\n"));
    }
    return PHYMOD_E_NONE;
}

int _plp_millenio_capi_to_epdm_loopback(capi_loopback_mode_t capi_loopback_mode, plp_millenio_phymod_loopback_mode_t *loopback)
{
    PHYMOD_DEBUG_INFO(("capi_loopback_mode = %d\n", capi_loopback_mode));

    switch (capi_loopback_mode)
    {
        case CAPI_GLOBAL_LOOPBACK_MODE:
        PHYMOD_DEBUG_INFO(("CAPI_GLOBAL_LOOPBACK_MODE = phymodLoopbackGlobal\n"));
        *loopback = phymodLoopbackGlobal;
        break;
        case CAPI_GLOBAL_PMD_LOOPBACK_MODE:
        PHYMOD_DEBUG_INFO(("CAPI_GLOBAL_PMD_LOOPBACK_MODE = phymodLoopbackGlobalPMD\n"));
        *loopback = phymodLoopbackGlobalPMD;
        break;
        case CAPI_GLOBAL_PCS_LOOPBACK_MODE:
        PHYMOD_DEBUG_INFO(("CAPI_GLOBAL_PCS_LOOPBACK_MODE = phymodLoopbackGlobalPCS\n"));
        *loopback = phymodLoopbackGlobalPCS;
        break;
        case CAPI_REMOTE_PMD_LOOPBACK_MODE:
        PHYMOD_DEBUG_INFO(("CAPI_REMOTE_PMD_LOOPBACK_MODE = phymodLoopbackRemotePMD\n"));
        *loopback = phymodLoopbackRemotePMD;
        break;
        case CAPI_REMOTE_PCS_LOOPBACK_MODE:
        PHYMOD_DEBUG_INFO(("CAPI_REMOTE_PCS_LOOPBACK_MODE = phymodLoopbackRemotePCS\n"));
        *loopback = phymodLoopbackRemotePCS;
        break;
        case CAPI_SYSTEM_GLOBAL_LOOPBACK_MODE:
        PHYMOD_DEBUG_INFO(("CAPI_SYSTEM_GLOBAL_LOOPBACK_MODE = phymodLoopbackSysGlobal\n"));
        *loopback = phymodLoopbackSysGlobal;
        break;
        case CAPI_SYSTEM_GLOBAL_PMD_LOOPBACK_MODE:
        PHYMOD_DEBUG_INFO(("CAPI_SYSTEM_GLOBAL_PMD_LOOPBACK_MODE = phymodLoopbackSysGlobalPMD\n"));
        *loopback = phymodLoopbackSysGlobalPMD;
        break;
        case CAPI_SYSTEM_GLOBAL_PCS_LOOPBACK_MODE:
        PHYMOD_DEBUG_INFO(("CAPI_SYSTEM_GLOBAL_PCS_LOOPBACK_MODE = phymodLoopbackSysGlobalPCS\n"));
        *loopback = phymodLoopbackSysGlobalPCS;
        break;
        case CAPI_SYSTEM_REMOTE_PMD_LOOPBACK_MODE:
        PHYMOD_DEBUG_INFO(("CAPI_SYSTEM_REMOTE_PMD_LOOPBACK_MODE = phymodLoopbackSysRemotePMD\n"));
        *loopback = phymodLoopbackSysRemotePMD;
        break;
        case CAPI_SYSTEM_REMOTE_PCS_LOOPBACK_MODE:
        PHYMOD_DEBUG_INFO(("CAPI_SYSTEM_REMOTE_PCS_LOOPBACK_MODE = phymodLoopbackSysRemotePCS\n"));
        *loopback = phymodLoopbackSysRemotePCS;
        break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid loopback mode\n"));
    }
    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_tx_lane_control(const plp_millenio_phymod_phy_tx_lane_control_t *tx_control, capi_lane_ctrl_t *lane_ctrl)
{
    PHYMOD_DEBUG_INFO(("tx_control = %d \n", *tx_control));
    switch (*tx_control)
    {
        case phymodTxTrafficDisable:
            PHYMOD_DEBUG_INFO(("phymodTxTrafficDisable = LANE_TX_TRAFFIC_DISABLE\n"));
            *lane_ctrl = LANE_TX_TRAFFIC_DISABLE;
            break;
        case phymodTxTrafficEnable:
            PHYMOD_DEBUG_INFO(("phymodTxTrafficEnable = LANE_TX_TRAFFIC_ENABLE\n"));
            *lane_ctrl = LANE_TX_TRAFFIC_ENABLE;
            break;
        case phymodTxReset:
            PHYMOD_DEBUG_INFO(("phymodTxReset = LANE_RESET\n"));
            *lane_ctrl = LANE_RESET;
            break;
        case phymodTxSquelchOn:
            PHYMOD_DEBUG_INFO(("phymodTxSquelchOn = LANE_SQUELCH_ON\n"));
            *lane_ctrl = LANE_SQUELCH_ON;
            break;
         case phymodTxSquelchOff:
            PHYMOD_DEBUG_INFO(("phymodTxSquelchOff = LANE_SQUELCH_OFF\n"));
            *lane_ctrl = LANE_SQUELCH_OFF;
            break;
        case phymodTxElectricalIdleEnable:
            PHYMOD_DEBUG_INFO(("phymodTxElectricalIdleEnable = LANE_TX_ELECTRICAL_IDLE_ENABLE\n"));
            *lane_ctrl = LANE_TX_ELECTRICAL_IDLE_ENABLE;
            break;
        case phymodTxElectricalIdleDisable:
            PHYMOD_DEBUG_INFO(("phymodTxElectricalIdleDisable = LANE_TX_ELECTRICAL_IDLE_DISABLE\n"));
            *lane_ctrl = LANE_TX_ELECTRICAL_IDLE_DISABLE;
            break;
        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid tx_control\n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_rx_lane_control(const plp_millenio_phymod_phy_rx_lane_control_t *rx_control, capi_lane_ctrl_t *lane_ctrl)
{
    PHYMOD_DEBUG_INFO(("rx_control = %d\n", *rx_control));
    switch (*rx_control)
    {
        case phymodRxReset:
            PHYMOD_DEBUG_INFO(("phymodRxReset = LANE_RESET\n"));
            *lane_ctrl = LANE_RESET;
            break;
        case phymodRxSquelchOn:
            PHYMOD_DEBUG_INFO(("phymodRxSquelchOn = LANE_SQUELCH_ON\n"));
            *lane_ctrl = LANE_SQUELCH_ON;
            break;
         case phymodRxSquelchOff:
            PHYMOD_DEBUG_INFO(("phymodRxSquelchOff = LANE_SQUELCH_OFF\n"));
            *lane_ctrl = LANE_SQUELCH_OFF;
            break;
        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid rx_control\n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_fw_lane_config(phymod_firmware_lane_config_t fw_lane_config, capi_fw_lane_config_t *lane_config)
{
    lane_config->Lane_config_from_pcs = fw_lane_config.LaneConfigFromPCS;
    lane_config->auto_neg_on          = fw_lane_config.AnEnabled;
    lane_config->dfe_on               = fw_lane_config.DfeOn;
    lane_config->force_baud_rate_dfe  = fw_lane_config.ForceBrDfe;
    lane_config->low_power_dfe_on     = fw_lane_config.LpDfeOn;
    /* coverity[mixed_enums] */
    lane_config->media_type           = fw_lane_config.MediaType;
    lane_config->unreliable_los       = fw_lane_config.UnreliableLos;
    lane_config->scrambling_off       = fw_lane_config.ScramblingDisable;
    lane_config->cl72_auto_pol_en     = fw_lane_config.Cl72AutoPolEn;
    lane_config->cl72_rest_to         = fw_lane_config.Cl72RestTO;
    lane_config->bh_db_loss           = fw_lane_config.DbLoss;
    lane_config->lp_has_prec_en       = fw_lane_config.LinkPartnerPrecoderEn;
    lane_config->force_es             = fw_lane_config.ForceES;
    lane_config->force_ns             = fw_lane_config.ForceNS;
    lane_config->linktrn_restart_timeout_en = fw_lane_config.LinkTrainingReStartTimeOut;
    lane_config->opposite_cdr_first   = fw_lane_config.OppositeCdrFirst;
    lane_config->tx_prbs_or_squelch   = fw_lane_config.TxSquelchOrPrbs;
#ifdef PHYMOD_MILLENIOB_SUPPORT
    lane_config->an_6s_timer          = fw_lane_config.AnTimer;
#endif

    PHYMOD_DEBUG_INFO(("lane_config->Lane_config_from_pcs = %d \n", lane_config->Lane_config_from_pcs));
    PHYMOD_DEBUG_INFO(("lane_config->auto_neg_on = %d \n", lane_config->auto_neg_on));
    PHYMOD_DEBUG_INFO(("lane_config->dfe_on = %d \n", lane_config->dfe_on));
    PHYMOD_DEBUG_INFO(("lane_config->force_baud_rate_dfe = %d \n", lane_config->force_baud_rate_dfe));
    PHYMOD_DEBUG_INFO(("lane_config->low_power_dfe_on = %d \n", lane_config->low_power_dfe_on));
    PHYMOD_DEBUG_INFO(("lane_config->media_type = %d \n", lane_config->media_type));
    PHYMOD_DEBUG_INFO(("lane_config->unreliable_los = %d \n", lane_config->unreliable_los));
    PHYMOD_DEBUG_INFO(("lane_config->scrambling_off = %d \n", lane_config->scrambling_off));
    PHYMOD_DEBUG_INFO(("lane_config->cl72_auto_pol_en = %d \n", lane_config->cl72_auto_pol_en));
    PHYMOD_DEBUG_INFO(("lane_config->cl72_rest_to = %d \n", lane_config->cl72_rest_to));
    PHYMOD_DEBUG_INFO(("lane_config->bh_db_loss = %d \n", lane_config->bh_db_loss));
    PHYMOD_DEBUG_INFO(("lane_config->lp_has_prec_en = %d \n", lane_config->lp_has_prec_en));
    PHYMOD_DEBUG_INFO(("lane_config->force_es = %d \n", lane_config->force_es));
    PHYMOD_DEBUG_INFO(("lane_config->force_ns = %d \n", lane_config->force_ns));
    PHYMOD_DEBUG_INFO(("lane_config->linktrn_restart_timeout_en = %d \n", lane_config->linktrn_restart_timeout_en));
    PHYMOD_DEBUG_INFO(("lane_config->opposite_cdr_first = %d \n", lane_config->opposite_cdr_first));
    PHYMOD_DEBUG_INFO(("lane_config->tx_prbs_or_squelch = %d \n", lane_config->tx_prbs_or_squelch));
#ifdef PHYMOD_MILLENIOB_SUPPORT
    PHYMOD_DEBUG_INFO(("lane_config->an_6s_timer = %d \n", lane_config->an_6s_timer));
#endif
    if (fw_lane_config.LaneConfigFromPCS || fw_lane_config.Cl72AutoPolEn ||
        fw_lane_config.Cl72RestTO || (fw_lane_config.ForceES && fw_lane_config.ForceNS)) {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("LaneConfigFromPCS, Cl72AutoPolEn, Cl72RestTO parameters are not supported on BHK side\n \
        and both ForceES and ForceNS cannot not be true at the same time\n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_capi_to_epdm_fw_lane_config(const capi_fw_lane_config_t *lane_config, phymod_firmware_lane_config_t *fw_lane_config)
{
    fw_lane_config->LaneConfigFromPCS = lane_config->Lane_config_from_pcs;
    fw_lane_config->AnEnabled = lane_config->auto_neg_on;
    fw_lane_config->DfeOn = lane_config->dfe_on;
    fw_lane_config->ForceBrDfe = lane_config->force_baud_rate_dfe;
    fw_lane_config->LpDfeOn = lane_config->low_power_dfe_on;
    /* coverity[mixed_enums] */
    fw_lane_config->MediaType = lane_config->media_type;
    fw_lane_config->UnreliableLos = lane_config->unreliable_los;
    fw_lane_config->ScramblingDisable = lane_config->scrambling_off;
    fw_lane_config->Cl72AutoPolEn = lane_config->cl72_auto_pol_en;
    fw_lane_config->Cl72RestTO = lane_config->cl72_rest_to;
    fw_lane_config->DbLoss = lane_config->bh_db_loss;
    fw_lane_config->LinkPartnerPrecoderEn = lane_config->lp_has_prec_en;
    fw_lane_config->ForceES = lane_config->force_es;
    fw_lane_config->ForceNS = lane_config->force_ns;
    fw_lane_config->LinkTrainingReStartTimeOut = lane_config->linktrn_restart_timeout_en;
    fw_lane_config->OppositeCdrFirst = lane_config->opposite_cdr_first;
    fw_lane_config->TxSquelchOrPrbs = lane_config->tx_prbs_or_squelch;
#ifdef PHYMOD_MILLENIOB_SUPPORT
    fw_lane_config->AnTimer = lane_config->an_6s_timer;
#endif

    PHYMOD_DEBUG_INFO(("fw_lane_config->LaneConfigFromPCS = %d \n", fw_lane_config->LaneConfigFromPCS));
    PHYMOD_DEBUG_INFO(("fw_lane_config->AnEnabled = %d \n", fw_lane_config->AnEnabled));
    PHYMOD_DEBUG_INFO(("fw_lane_config->DfeOn = %d \n", fw_lane_config->DfeOn));
    PHYMOD_DEBUG_INFO(("fw_lane_config->ForceBrDfe = %d \n", fw_lane_config->ForceBrDfe));
    PHYMOD_DEBUG_INFO(("fw_lane_config->LpDfeOn = %d \n", fw_lane_config->LpDfeOn));
    PHYMOD_DEBUG_INFO(("fw_lane_config->MediaType = %d \n", fw_lane_config->MediaType));
    PHYMOD_DEBUG_INFO(("fw_lane_config->UnreliableLos = %d \n", fw_lane_config->UnreliableLos));
    PHYMOD_DEBUG_INFO(("fw_lane_config->ScramblingDisable = %d \n", fw_lane_config->ScramblingDisable));
    PHYMOD_DEBUG_INFO(("fw_lane_config->Cl72AutoPolEn = %d \n", fw_lane_config->Cl72AutoPolEn));
    PHYMOD_DEBUG_INFO(("fw_lane_config->Cl72RestTO = %d \n", fw_lane_config->Cl72RestTO));
    PHYMOD_DEBUG_INFO(("fw_lane_config->DbLoss = %d \n", fw_lane_config->DbLoss));
    PHYMOD_DEBUG_INFO(("fw_lane_config->LinkPartnerPrecoderEn = %d \n", fw_lane_config->LinkPartnerPrecoderEn));
    PHYMOD_DEBUG_INFO(("fw_lane_config->ForceES = %d \n", fw_lane_config->ForceES));
    PHYMOD_DEBUG_INFO(("fw_lane_config->ForceNS = %d \n", fw_lane_config->ForceNS));
    PHYMOD_DEBUG_INFO(("fw_lane_config->LinkTrainingReStartTimeOut = %d \n", fw_lane_config->LinkTrainingReStartTimeOut));
    PHYMOD_DEBUG_INFO(("fw_lane_config->OppositeCdrFirst = %d \n", fw_lane_config->OppositeCdrFirst));
    PHYMOD_DEBUG_INFO(("fw_lane_config->TxSquelchOrPrbs = %d \n", fw_lane_config->TxSquelchOrPrbs));
#ifdef PHYMOD_MILLENIOB_SUPPORT
    PHYMOD_DEBUG_INFO(("fw_lane_config->AnTimer = %d \n", fw_lane_config->AnTimer));
#endif

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_dsrds_fw_lane_config(phymod_dsrds_firmware_lane_config_t fw_lane_config, capi_fw_lane_config_t *lane_config)
{
    lane_config->dfe_on = fw_lane_config.DfeOn;
    lane_config->auto_neg_on = fw_lane_config.AnEnabled;
    lane_config->low_power_dfe_on = fw_lane_config.LpDfeOn;
    /* coverity[mixed_enums] */
    lane_config->media_type = fw_lane_config.MediaType;
    lane_config->autopeaking_en = fw_lane_config.AutoPeakingEnable;
    lane_config->opposite_cdr_first = fw_lane_config.OppositeCdrFirst;
    lane_config->linktrn_restart_timeout_en = fw_lane_config.LinkTrainingReStartTimeOut;
    lane_config->enable_pam_lnktrn_tx_amp_tune = fw_lane_config.LinkTrainingTxAmpTuning;
    lane_config->tx_prbs_or_squelch   = fw_lane_config.TxSquelchOrPrbs;
#ifdef PHYMOD_MILLENIOB_SUPPORT
    lane_config->an_6s_timer = fw_lane_config.AnTimer;
#endif

    PHYMOD_DEBUG_INFO(("lane_config->auto_neg_on = %d \n", lane_config->auto_neg_on));
    PHYMOD_DEBUG_INFO(("lane_config->dfe_on = %d \n", lane_config->dfe_on));
    PHYMOD_DEBUG_INFO(("lane_config->media_type = %d \n", lane_config->media_type));
    PHYMOD_DEBUG_INFO(("lane_config->low_power_dfe_on = %d\n", lane_config->low_power_dfe_on));
    PHYMOD_DEBUG_INFO(("lane_config->autopeaking_en = %d \n", lane_config->autopeaking_en));
    PHYMOD_DEBUG_INFO(("lane_config->OppositeCdrFirst = %d \n", lane_config->opposite_cdr_first));
    PHYMOD_DEBUG_INFO(("lane_config->linktrn_restart_timeout_en = %d \n", lane_config->linktrn_restart_timeout_en));
    PHYMOD_DEBUG_INFO(("enable_pam_lnktrn_tx_amp_tune = %d\n", lane_config->enable_pam_lnktrn_tx_amp_tune));
    PHYMOD_DEBUG_INFO(("lane_config->tx_prbs_or_squelch = %d \n", lane_config->tx_prbs_or_squelch));
#ifdef PHYMOD_MILLENIOB_SUPPORT
    PHYMOD_DEBUG_INFO(("lane_config->an_6s_timer = %d \n", lane_config->an_6s_timer));
#endif

    return PHYMOD_E_NONE;
}
int _plp_millenio_capi_to_epdm_dsrds_fw_lane_config(const capi_fw_lane_config_t *lane_config, phymod_dsrds_firmware_lane_config_t *fw_lane_config)
{
    fw_lane_config->DfeOn = lane_config->dfe_on;
    fw_lane_config->AnEnabled = lane_config->auto_neg_on;
    fw_lane_config->LpDfeOn = lane_config->low_power_dfe_on;
    /* coverity[mixed_enums] */
    fw_lane_config->MediaType = lane_config->media_type;
    fw_lane_config->AutoPeakingEnable = lane_config->autopeaking_en;
    fw_lane_config->OppositeCdrFirst = lane_config->opposite_cdr_first;
    fw_lane_config->LinkTrainingReStartTimeOut = lane_config->linktrn_restart_timeout_en;
    fw_lane_config->LinkTrainingTxAmpTuning = lane_config->enable_pam_lnktrn_tx_amp_tune;
    fw_lane_config->TxSquelchOrPrbs = lane_config->tx_prbs_or_squelch;
#ifdef PHYMOD_MILLENIOB_SUPPORT
    fw_lane_config->AnTimer = lane_config->an_6s_timer;
#endif

    PHYMOD_DEBUG_INFO(("fw_lane_config->AnEnabled = %d \n", fw_lane_config->AnEnabled));
    PHYMOD_DEBUG_INFO(("fw_lane_config->DfeOn = %d \n", fw_lane_config->DfeOn));
    PHYMOD_DEBUG_INFO(("fw_lane_config->LpDfeOn = %d\n", fw_lane_config->LpDfeOn));
    PHYMOD_DEBUG_INFO(("fw_lane_config->MediaType = %d \n", fw_lane_config->MediaType));
    PHYMOD_DEBUG_INFO(("fw_lane_config->AutoPeakingEnable = %d \n", fw_lane_config->AutoPeakingEnable));
    PHYMOD_DEBUG_INFO(("fw_lane_config->OppositeCdrFirst = %d \n", fw_lane_config->OppositeCdrFirst));
    PHYMOD_DEBUG_INFO(("fw_lane_config->LinkTrainingReStartTimeOut = %d \n", fw_lane_config->LinkTrainingReStartTimeOut));
    PHYMOD_DEBUG_INFO(("fw_lane_config->LinkTrainingTxAmpTuning = %d\n", fw_lane_config->LinkTrainingTxAmpTuning));
    PHYMOD_DEBUG_INFO(("fw_lane_config->TxSquelchOrPrbs = %d \n", fw_lane_config->TxSquelchOrPrbs));
#ifdef PHYMOD_MILLENIOB_SUPPORT
    PHYMOD_DEBUG_INFO(("fw_lane_config->AnTimer = %d \n", fw_lane_config->AnTimer));
#endif

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_phy_reset(plp_millenio_phymod_reset_direction_t reset, capi_switch_t *capi_switch)
{
    PHYMOD_DEBUG_INFO(("reset = %d\n", reset));

    switch (reset) {
        case phymodResetDirectionIn:
        PHYMOD_DEBUG_INFO(("phymodResetDirectionIn = CAPI_SWITCH_OFF\n"));
        *capi_switch = CAPI_SWITCH_OFF;
        break;

        case phymodResetDirectionOut:
        PHYMOD_DEBUG_INFO(("phymodResetDirectionOut = CAPI_SWITCH_ON\n"));
        *capi_switch = CAPI_SWITCH_ON;
        break;

        case phymodResetDirectionInOut:
        PHYMOD_DEBUG_INFO(("phymodResetDirectionInOut = CAPI_SWITCH_TOGGLE\n"));
        *capi_switch =  CAPI_SWITCH_TOGGLE;
        break;

        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid reset direction\n"));
    }

    return PHYMOD_E_NONE;
}
int _plp_millenio_capi_to_epdm_phy_reset(const capi_switch_t capi_switch, plp_millenio_phymod_reset_direction_t *reset)
{
    PHYMOD_DEBUG_INFO(("capi_switch = %d\n", capi_switch));

    switch (capi_switch) {
        case CAPI_SWITCH_OFF:
        *reset = phymodResetDirectionIn;
        PHYMOD_DEBUG_INFO(("CAPI_SWITCH_OFF = phymodResetDirectionIn\n"));
        break;

        case CAPI_SWITCH_ON:
        *reset = phymodResetDirectionOut;
        PHYMOD_DEBUG_INFO(("CAPI_SWITCH_ON = phymodResetDirectionOut\n"));
        break;

        case CAPI_SWITCH_TOGGLE:
        *reset = phymodResetDirectionInOut;
        PHYMOD_DEBUG_INFO(("CAPI_SWITCH_TOGGLE = phymodResetDirectionInOut\n"));
        break;

        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid reset direction\n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_get_training_type (const millenio_phy_access_t* phy, capi_lnktrn_type_t *training_type)
{
    capi_phy_info_t phy_info;
    capi_config_info_t chip_config;

    PHYMOD_MEMSET(&chip_config, 0, sizeof(capi_config_info_t));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));
    if (phy_info.core_ip == CORE_IP_LW) {
        chip_config.line_lane.lane_mask = phy->access.lane_mask;
    } else {
        chip_config.host_lane.lane_mask = phy->access.lane_mask;
    }
    PHYMOD_IF_ERR_RETURN(plp_millenio_capi_get_config(&phy_info, &chip_config));

    if (phy_info.core_ip == CORE_IP_LW) {
        if (chip_config.line_lane.modulation == CAPI_MODULATION_NRZ) {
            if (chip_config.line_lane.data_rate == CAPI_LANE_DATA_RATE_10P3125) {
                *training_type = LNKTRN_CL72;
            } else if (chip_config.line_lane.data_rate == CAPI_LANE_DATA_RATE_25P78125) {
                *training_type = LNKTRN_CL93;
            }
        } else {
            *training_type = LNKTRN_802_3CD;
        }
    } else {
        if (chip_config.host_lane.modulation == CAPI_MODULATION_NRZ) {
            if (chip_config.host_lane.data_rate == CAPI_LANE_DATA_RATE_10P3125) {
                *training_type = LNKTRN_CL72;
            } else if (chip_config.host_lane.data_rate == CAPI_LANE_DATA_RATE_25P78125) {
                *training_type = LNKTRN_CL93;
            }
        } else {
            *training_type = LNKTRN_802_3CD;
        }
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_training_info(const millenio_phy_access_t* phy, uint32_t cl72_en, capi_lnktrn_info_t *training_info)
{
    capi_phy_info_t phy_info;

    PHYMOD_DEBUG_INFO(("cl72_en = 0x%x\n", cl72_en));
    PHYMOD_IF_ERR_RETURN(_plp_millenio_epdm_to_capi_phy_info(phy, &phy_info));

    training_info->lnktrn_en = (cl72_en & 0xF);
    if (training_info->lnktrn_en != 0 && training_info->lnktrn_en != 1) {
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid link training enable value = %d\n", training_info->lnktrn_en));
    }

    PHYMOD_IF_ERR_RETURN(_plp_millenio_get_training_type(phy, &training_info->lnktrn_type));
    if (phy_info.core_ip == CORE_IP_LW) {
        if (training_info->lnktrn_en) {
            if (training_info->lnktrn_type == LNKTRN_802_3CD) {
                training_info->cfg.pam_802_3.lnktrn_frm_size = (cl72_en >> 4) & 0xF;
                PHYMOD_DEBUG_INFO(("Frame size = %d\n",training_info->cfg.pam_802_3.lnktrn_frm_size));
                training_info->cfg.pam_802_3.lnktrn_init_cond = (cl72_en >> 8) & 0xF;
                if (training_info->cfg.pam_802_3.lnktrn_init_cond >= LNKTRN_INIT_COND_MAX ||
                    training_info->cfg.pam_802_3.lnktrn_frm_size >= LNKTRN_FRM_SIZE_MAX) {
                    PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid link training type \n"));
                }
            } else {
                training_info->cfg.nrz_cl.lnktrn_cl_init = (cl72_en >> 8) & 0xF;
                training_info->cfg.nrz_cl.lnktrn_cl_preset = (cl72_en >> 12) & 0xF;
                if (training_info->cfg.nrz_cl.lnktrn_cl_init >= LNKTRN_CL_INIT_MAX ||
                    training_info->cfg.nrz_cl.lnktrn_cl_preset >= LNKTRN_CL_PRESET_MAX) {
                    PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid link training type\n"));
                }
            }
        }
        training_info->restart = (cl72_en >> 16) & 0xF;
        training_info->linktrn_timer.lt_timer_duration = (cl72_en >> 20) & 0xF;
        training_info->linktrn_timer.disable_lt_timeout = (cl72_en >> 24) & 0x1;
        if (training_info->restart > 1) {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid link training restart value\n"));
        }
    }

    return PHYMOD_E_NONE;
}
int _plp_millenio_capi_to_epdm_training_info(const millenio_phy_access_t* phy, const capi_lnktrn_info_t *training_info, uint32_t *cl72_en)
{
    switch(training_info->lnktrn_en){
        case CAPI_ENABLE:
            *cl72_en = training_info->lnktrn_en;
            if (training_info->lnktrn_type == LNKTRN_802_3CD) {
                *cl72_en |= ((training_info->cfg.pam_802_3.lnktrn_frm_size & 0xF) << 4);
                *cl72_en |= ((training_info->cfg.pam_802_3.lnktrn_init_cond & 0xF) << 8);
            } else {
                *cl72_en |= ((training_info->cfg.nrz_cl.lnktrn_cl_init & 0xF) << 8);
                *cl72_en |= ((training_info->cfg.nrz_cl.lnktrn_cl_preset & 0xF) << 12);
            }
            *cl72_en |= ((training_info->restart & 0xF) << 16);
            *cl72_en |= ((training_info->linktrn_timer.lt_timer_duration & 0xF) << 20);
            *cl72_en |= ((training_info->linktrn_timer.disable_lt_timeout & 0x1) << 24);
        break;
        case CAPI_DISABLE:
            *cl72_en = 0;
            break;
        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_FAIL, ("Invalid link training enable value = %d\n", training_info->lnktrn_en));
    }
    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_ref_clk(plp_millenio_phymod_ref_clk_t ref_clk, capi_ref_clk_frq_mode_t *ref_clk_freq)
{
    PHYMOD_DEBUG_INFO(("ref_clk = %d \n", ref_clk));

    switch (ref_clk) {
        case phymodRefClk156Mhz:
        PHYMOD_DEBUG_INFO(("phymodRefClk156Mhz = CAPI_REF_CLK_FRQ_156_25_MHZ_ETHERNET )\n"));
        *ref_clk_freq = CAPI_REF_CLK_FRQ_156_25_MHZ_ETHERNET;
        break;

        case phymodRefClk106Mhz:
        PHYMOD_DEBUG_INFO(("phymodRefClk106Mhz = CAPI_REF_CLK_FRQ_106_25_MHZ_FIBER )\n"));
        *ref_clk_freq = CAPI_REF_CLK_FRQ_106_25_MHZ_FIBER;
        break;

        case phymodRefClk312Mhz:
        PHYMOD_DEBUG_INFO(("phymodRefClk312Mhz = CAPI_REF_CLK_FRQ_312_5_MHZ_ETHERNET )\n"));
        *ref_clk_freq = CAPI_REF_CLK_FRQ_312_5_MHZ_ETHERNET;
        break;

        case phymodRefClk155Mhz:
        PHYMOD_DEBUG_INFO(("phymodRefClk155Mhz = CAPI_REF_CLK_FRQ_155_52_MHZ_WAN )\n"));
        *ref_clk_freq = CAPI_REF_CLK_FRQ_155_52_MHZ_WAN;
        break;

        case phymodRefClk212P5Mhz:
        PHYMOD_DEBUG_INFO(("phymodRefClk212P5Mhz = CAPI_REF_CLK_FRQ_212_5_MHZ_FIBER )\n"));
        *ref_clk_freq = CAPI_REF_CLK_FRQ_212_5_MHZ_FIBER;
        break;

        case phymodRefClk311P04Mhz:
        PHYMOD_DEBUG_INFO((" phymodRefClk311Mhz = CAPI_REF_CLK_FRQ_311_04_MHZ_WAN )\n"));
        *ref_clk_freq = CAPI_REF_CLK_FRQ_311_04_MHZ_WAN;
        break;

        case phymodRefClk425Mhz:
        PHYMOD_DEBUG_INFO(("phymodRefClk425Mhz = CAPI_REF_CLK_FRQ_425_MHZ_FIBER )\n"));
        *ref_clk_freq = CAPI_REF_CLK_FRQ_425_MHZ_FIBER;
        break;

        case phymodRefClk167P41Mhz:
        PHYMOD_DEBUG_INFO(("phymodRefClk167P41Mhz = CAPI_REF_CLK_FRQ_167_41_MHZ_OTU4_4 )\n"));
        *ref_clk_freq = CAPI_REF_CLK_FRQ_167_41_MHZ_OTU4_4;
        break;

        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid ref clk frequency\n"));
    }

    return PHYMOD_E_NONE;
}


int _plp_millenio_capi_to_epdm_ref_clk(capi_ref_clk_frq_mode_t ref_clk_freq, plp_millenio_phymod_ref_clk_t *ref_clk)
{
    PHYMOD_DEBUG_INFO(("ref_clk_freq = %d\n", ref_clk_freq));

    switch (ref_clk_freq) {
        case CAPI_REF_CLK_FRQ_106_25_MHZ_FIBER:
        PHYMOD_DEBUG_INFO(("CAPI_REF_CLK_FRQ_106_25_MHZ_FIBER = phymodRefClk106Mhz \n"));
        *ref_clk = phymodRefClk106Mhz;
        break;
        case CAPI_REF_CLK_FRQ_156_25_MHZ_ETHERNET:
        PHYMOD_DEBUG_INFO(("CAPI_REF_CLK_FRQ_156_25_MHZ_ETHERNET = phymodRefClk156Mhz \n"));
        *ref_clk = phymodRefClk156Mhz;
        break;

        case CAPI_REF_CLK_FRQ_312_5_MHZ_ETHERNET:
        PHYMOD_DEBUG_INFO(("CAPI_REF_CLK_FRQ_312_5_MHZ_ETHERNET = phymodRefClk312Mhz \n"));
        *ref_clk = phymodRefClk312Mhz;
        break;

        case CAPI_REF_CLK_FRQ_155_52_MHZ_WAN:
        PHYMOD_DEBUG_INFO(("CAPI_REF_CLK_FRQ_155_52_MHZ_WAN = phymodRefClk155Mhz \n"));
        *ref_clk = phymodRefClk155Mhz;
        break;

        case CAPI_REF_CLK_FRQ_212_5_MHZ_FIBER:
        PHYMOD_DEBUG_INFO(("CAPI_REF_CLK_FRQ_212_5_MHZ_FIBER = phymodRefClk212P5Mhz \n"));
        *ref_clk = phymodRefClk212P5Mhz;
        break;

        case CAPI_REF_CLK_FRQ_311_04_MHZ_WAN:
        PHYMOD_DEBUG_INFO(("CAPI_REF_CLK_FRQ_311_04_MHZ_WAN = phymodRefClk311Mhz \n"));
        *ref_clk = phymodRefClk311P04Mhz;
        break;

        case CAPI_REF_CLK_FRQ_425_MHZ_FIBER:
        PHYMOD_DEBUG_INFO(("CAPI_REF_CLK_FRQ_425_MHZ_FIBER = phymodRefClk425Mhz \n"));
        *ref_clk = phymodRefClk425Mhz;
        break;
        case CAPI_REF_CLK_FRQ_167_41_MHZ_OTU4_4:
        PHYMOD_DEBUG_INFO(("CAPI_REF_CLK_FRQ_167_41_MHZ_OTU4_4 = phymodRefClk167P41Mhz \n"));
        *ref_clk = phymodRefClk167P41Mhz;
        break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid ref clk frequency\n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_fec_type(millenio_fec_type_t fec_type, capi_fec_type_t *capi_fec_mode)
{
    PHYMOD_DEBUG_INFO(("fec_type = %d\n", fec_type));

    switch (fec_type) {
        case millenioNoFEC:
        *capi_fec_mode = CAPI_FEC_TYPE_NA;
        break;
        case millenioKP4FEC:
        *capi_fec_mode = CAPI_FEC_TYPE_RS544;
        break;
        case millenioPCSFEC:
        *capi_fec_mode = CAPI_FEC_TYPE_PCS;
        break;
        case millenioFCFEC:
        *capi_fec_mode = CAPI_FEC_TYPE_FC_FEC;
        break;
        case millenioKR4FEC:
        *capi_fec_mode = CAPI_FEC_TYPE_RS528;
        break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid fec type\n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_capi_to_epdm_fec_type(capi_fec_type_t capi_fec_mode, millenio_fec_type_t *fec_type)
{
    PHYMOD_DEBUG_INFO(("capi_fec_mode = %d\n",capi_fec_mode));

    switch (capi_fec_mode) {
        case CAPI_FEC_TYPE_NA:
        *fec_type = millenioNoFEC;
        break;
        case CAPI_FEC_TYPE_RS544:
        *fec_type = millenioKP4FEC;
        break;
        case CAPI_FEC_TYPE_PCS:
        *fec_type = millenioPCSFEC;
        break;
        case CAPI_FEC_TYPE_FC_FEC:
        *fec_type = millenioFCFEC;
        break;
        case CAPI_FEC_TYPE_RS528:
        *fec_type = millenioKR4FEC;
        break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid fec mode\n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_lane_data_rate(millenio_lane_data_rate_t lane_data_rate, capi_lane_data_rate_t *lane_rate)
{
    PHYMOD_DEBUG_INFO(("lane_data_rate = %d\n", lane_data_rate));

    switch (lane_data_rate) {
        case millenioLaneDataRateNone:
        *lane_rate = CAPI_LANE_DATA_RATE_NONE;
        break;
        case millenioLaneDataRate_1P25G:
        *lane_rate = CAPI_LANE_DATA_RATE_1P25;
        break;
        case millenioLaneDataRate_10P3125G:
        *lane_rate = CAPI_LANE_DATA_RATE_10P3125;
        break;
        case millenioLaneDataRate_20P625G:
        *lane_rate = CAPI_LANE_DATA_RATE_20P625;
        break;
        case millenioLaneDataRate_25P78125G:
        *lane_rate = CAPI_LANE_DATA_RATE_25P78125;
        break;
        case millenioLaneDataRate_26P5625G:
        *lane_rate = CAPI_LANE_DATA_RATE_26P5625;
        break;
        case millenioLaneDataRate_27P9525G:
        *lane_rate = CAPI_LANE_DATA_RATE_27P95;
        break;
        case millenioLaneDataRate_28P125G:
        *lane_rate = CAPI_LANE_DATA_RATE_28P125;
        break;
        case millenioLaneDataRate_51P5625G:
        *lane_rate = CAPI_LANE_DATA_RATE_51P5625;
        break;
        case millenioLaneDataRate_53P125G:
        *lane_rate = CAPI_LANE_DATA_RATE_53P125;
        break;
        case millenioLaneDataRate_54G:
        *lane_rate = CAPI_LANE_DATA_RATE_54;
        break;
        case millenioLaneDataRate_56P25G:
        *lane_rate = CAPI_LANE_DATA_RATE_56P25;
        break;
        case millenioLaneDataRate_57G:
        *lane_rate = CAPI_LANE_DATA_RATE_57;
        break;
        case millenioLaneDataRate_9P95328G:
        *lane_rate = CAPI_LANE_DATA_RATE_9P95328;
        break;
        case millenioLaneDataRate_10P52581G:
        *lane_rate = CAPI_LANE_DATA_RATE_10P52581;
        break;
        case millenioLaneDataRate_10P709G:
        *lane_rate = CAPI_LANE_DATA_RATE_10P709;
        break;
        case millenioLaneDataRate_10P755G:
        *lane_rate = CAPI_LANE_DATA_RATE_10P755;
        break;
        case millenioLaneDataRate_11P049G:
        *lane_rate = CAPI_LANE_DATA_RATE_11P049;
        break;
        case millenioLaneDataRate_11P0957G:
        *lane_rate = CAPI_LANE_DATA_RATE_11P0957;
        break;
        case millenioLaneDataRate_11P181G:
        *lane_rate = CAPI_LANE_DATA_RATE_11P181;
        break;
        case millenioLaneDataRate_14P025G:
        *lane_rate = CAPI_LANE_DATA_RATE_14P025;
        break;
        case millenioLaneDataRate_8P5G:
        *lane_rate = CAPI_LANE_DATA_RATE_8P5;
        break;
        case millenioLaneDataRate_28P05G:
        *lane_rate = CAPI_LANE_DATA_RATE_28P05;
        break;
        case millenioLaneDataRate_56P1G:
        *lane_rate = CAPI_LANE_DATA_RATE_56P1;
        break;
        case millenioLaneDataRate_28P0762G:
        *lane_rate = CAPI_LANE_DATA_RATE_28P0762;
        break;
        case millenioLaneDataRate_56P1523G:
        *lane_rate = CAPI_LANE_DATA_RATE_56P1523;
        break;
        case millenioLaneDataRate_25G:
        *lane_rate = CAPI_LANE_DATA_RATE_25;
        break;
        case millenioLaneDataRate_27P75G:
        *lane_rate = CAPI_LANE_DATA_RATE_27P75;
        break;
        case millenioLaneDataRate_27P8125G:
        *lane_rate = CAPI_LANE_DATA_RATE_27P8125;
        break;
        case millenioLaneDataRate_28G:
        *lane_rate = CAPI_LANE_DATA_RATE_28;
        break;
        case millenioLaneDataRate_50G:
        *lane_rate = CAPI_LANE_DATA_RATE_50;
        break;
        case millenioLaneDataRate_55P5G:
        *lane_rate = CAPI_LANE_DATA_RATE_55P5;
        break;
        case millenioLaneDataRate_55P625G:
        *lane_rate = CAPI_LANE_DATA_RATE_55P625;
        break;
        case millenioLaneDataRate_56G:
        *lane_rate = CAPI_LANE_DATA_RATE_56;
        break;
        case millenioLaneDataRate_55P9049G:
        *lane_rate = CAPI_LANE_DATA_RATE_55P905;
        break;
#ifdef PHYMOD_MILLENIOB_SUPPORT
        case millenioLaneDataRate_55P9025G:
        *lane_rate = CAPI_LANE_DATA_RATE_55P9025;
        break;
        case millenioLaneDataRate_27P95125G:
        *lane_rate = CAPI_LANE_DATA_RATE_27P95125;
        break;
        case millenioLaneDataRate_53P6585G:
        *lane_rate = CAPI_LANE_DATA_RATE_53P65846;
        break;
        case millenioLaneDataRate_55P90474G:
        *lane_rate = CAPI_LANE_DATA_RATE_55P90474;
        break;
        case millenioLaneDataRate_27P34375G:
        *lane_rate = CAPI_LANE_DATA_RATE_27P34375;
        break;
#endif
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid lane data rate\n"));
    }

    return PHYMOD_E_NONE;
}
int _plp_millenio_capi_to_epdm_lane_data_rate(capi_lane_data_rate_t lane_rate, millenio_lane_data_rate_t *lane_data_rate)
{
    PHYMOD_DEBUG_INFO(("lane_rate = %d\n", lane_rate));

    switch (lane_rate) {
        case CAPI_LANE_DATA_RATE_NONE:
        *lane_data_rate = millenioLaneDataRateNone;
        break;
        case CAPI_LANE_DATA_RATE_1P25:
        *lane_data_rate = millenioLaneDataRate_1P25G;
        break;
        case CAPI_LANE_DATA_RATE_10P3125:
        *lane_data_rate = millenioLaneDataRate_10P3125G;
        break;
        case CAPI_LANE_DATA_RATE_20P625:
        *lane_data_rate = millenioLaneDataRate_20P625G;
        break;
        case CAPI_LANE_DATA_RATE_25P78125:
        *lane_data_rate = millenioLaneDataRate_25P78125G;
        break;
        case CAPI_LANE_DATA_RATE_26P5625:
        *lane_data_rate = millenioLaneDataRate_26P5625G;
        break;
        case CAPI_LANE_DATA_RATE_27P95:
        *lane_data_rate = millenioLaneDataRate_27P9525G;
        break;
        case CAPI_LANE_DATA_RATE_28P125:
        *lane_data_rate = millenioLaneDataRate_28P125G;
        break;
        case CAPI_LANE_DATA_RATE_51P5625:
        *lane_data_rate = millenioLaneDataRate_51P5625G;
        break;
        case CAPI_LANE_DATA_RATE_53P125:
        *lane_data_rate = millenioLaneDataRate_53P125G;
        break;
        case CAPI_LANE_DATA_RATE_54:
        *lane_data_rate = millenioLaneDataRate_54G;
        break;
        case CAPI_LANE_DATA_RATE_56P25:
        *lane_data_rate = millenioLaneDataRate_56P25G;
        break;
        case CAPI_LANE_DATA_RATE_57:
        *lane_data_rate = millenioLaneDataRate_57G;
        break;
        case CAPI_LANE_DATA_RATE_9P95328:
        *lane_data_rate = millenioLaneDataRate_9P95328G;
        break;
        case CAPI_LANE_DATA_RATE_10P52581:
        *lane_data_rate = millenioLaneDataRate_10P52581G;
        break;
        case CAPI_LANE_DATA_RATE_10P709:
        *lane_data_rate = millenioLaneDataRate_10P709G;
        break;
        case CAPI_LANE_DATA_RATE_10P755:
        *lane_data_rate = millenioLaneDataRate_10P755G;
        break;
        case CAPI_LANE_DATA_RATE_11P049:
        *lane_data_rate = millenioLaneDataRate_11P049G;
        break;
        case CAPI_LANE_DATA_RATE_11P0957:
        *lane_data_rate = millenioLaneDataRate_11P0957G;
        break;
        case CAPI_LANE_DATA_RATE_11P181:
        *lane_data_rate = millenioLaneDataRate_11P181G;
        break;
        case CAPI_LANE_DATA_RATE_14P025:
        *lane_data_rate = millenioLaneDataRate_14P025G;
        break;
        case CAPI_LANE_DATA_RATE_8P5:
        *lane_data_rate = millenioLaneDataRate_8P5G;
        break;
        case CAPI_LANE_DATA_RATE_28P05:
        *lane_data_rate = millenioLaneDataRate_28P05G;
        break;
        case CAPI_LANE_DATA_RATE_56P1:
        *lane_data_rate = millenioLaneDataRate_56P1G;
        break;
        case CAPI_LANE_DATA_RATE_28P0762:
        *lane_data_rate = millenioLaneDataRate_28P0762G;
        break;
        case CAPI_LANE_DATA_RATE_56P1523:
        *lane_data_rate = millenioLaneDataRate_56P1523G;
        break;
        case CAPI_LANE_DATA_RATE_25:
        *lane_data_rate = millenioLaneDataRate_25G;
        break;
        case CAPI_LANE_DATA_RATE_27P75:
        *lane_data_rate = millenioLaneDataRate_27P75G;
        break;
        case CAPI_LANE_DATA_RATE_27P8125:
        *lane_data_rate = millenioLaneDataRate_27P8125G;
        break;
        case CAPI_LANE_DATA_RATE_28:
        *lane_data_rate = millenioLaneDataRate_28G;
        break;
        case CAPI_LANE_DATA_RATE_50:
        *lane_data_rate = millenioLaneDataRate_50G;
        break;
        case CAPI_LANE_DATA_RATE_55P5:
        *lane_data_rate = millenioLaneDataRate_55P5G;
        break;
        case CAPI_LANE_DATA_RATE_55P625:
        *lane_data_rate = millenioLaneDataRate_55P625G;
        break;
        case CAPI_LANE_DATA_RATE_56:
        *lane_data_rate = millenioLaneDataRate_56G;
        break;
        case CAPI_LANE_DATA_RATE_55P905:
        *lane_data_rate = millenioLaneDataRate_55P9049G;
        break;
#ifdef PHYMOD_MILLENIOB_SUPPORT
        case CAPI_LANE_DATA_RATE_55P9025:
        *lane_data_rate = millenioLaneDataRate_55P9025G;
        break;
        case CAPI_LANE_DATA_RATE_27P95125:
        *lane_data_rate = millenioLaneDataRate_27P95125G;
        break;
        case CAPI_LANE_DATA_RATE_53P65846:
        *lane_data_rate = millenioLaneDataRate_53P6585G;
        break;
        case CAPI_LANE_DATA_RATE_55P90474:
        *lane_data_rate = millenioLaneDataRate_55P90474G;
        break;
        case CAPI_LANE_DATA_RATE_27P34375:
        *lane_data_rate = millenioLaneDataRate_27P34375G;
        break;
#endif
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid lane data rate\n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_lane_modulation(millenio_modulation_t lane_modulation, capi_modulation_t *lane_mod)
{
    PHYMOD_DEBUG_INFO(("lane_modulation = %d\n", lane_modulation));

    switch (lane_modulation) {
        case millenioModulationNRZ:
        *lane_mod = CAPI_MODULATION_NRZ;
        break;
        case millenioModulationPAM4:
        *lane_mod = CAPI_MODULATION_PAM4;
        break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid lane modulation\n"));
    }

    return PHYMOD_E_NONE;
}
int _plp_millenio_capi_to_epdm_lane_modulation(capi_modulation_t lane_mod, millenio_modulation_t *lane_modulation)
{
    PHYMOD_DEBUG_INFO(("lane_mod = %d\n", lane_mod));

    switch (lane_mod) {
        case CAPI_MODULATION_NRZ:
        *lane_modulation = millenioModulationNRZ;
        break;
        case CAPI_MODULATION_PAM4:
        *lane_modulation = millenioModulationPAM4;
        break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid lane modulation\n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_capi_to_epdm_pcs_status(const capi_pcs_dump_status_t *capi_pcs_status, phymod_pcs_status_t* pcs_status)
{
    int i = 0;

    pcs_status->ieee_pcs_sts.ieee_baser_pcs_status_1 = capi_pcs_status->ieee_pcs_sts.ieee_baser_pcs_status_1;
    pcs_status->ieee_pcs_sts.ieee_baser_pcs_status_2 = capi_pcs_status->ieee_pcs_sts.ieee_baser_pcs_status_2;
    pcs_status->ieee_pcs_sts.ieee_ber_high_order_counter = capi_pcs_status->ieee_pcs_sts.ieee_ber_high_order_counter;
    pcs_status->ieee_pcs_sts.ieee_pcs_alignment_status_1 = capi_pcs_status->ieee_pcs_sts.ieee_pcs_alignment_status_1;
    pcs_status->ieee_pcs_sts.ieee_pcs_alignment_status_2 = capi_pcs_status->ieee_pcs_sts.ieee_pcs_alignment_status_2;
    pcs_status->ieee_pcs_sts.ieee_pcs_alignment_status_3 = capi_pcs_status->ieee_pcs_sts.ieee_pcs_alignment_status_3;
    pcs_status->ieee_pcs_sts.ieee_pcs_alignment_status_4 = capi_pcs_status->ieee_pcs_sts.ieee_pcs_alignment_status_4;
    PHYMOD_MEMCPY(&pcs_status->ieee_pcs_sts.ieee_bip_err_count_pcsln,
        capi_pcs_status->ieee_pcs_sts.ieee_bip_err_count_pcsln, PHYMOD_PCS_ENCODED_BIT_STREAMS * sizeof(unsigned short));
    PHYMOD_MEMCPY(&pcs_status->ieee_pcs_sts.ieee_pcs_lane_mapping,
        capi_pcs_status->ieee_pcs_sts.ieee_pcs_lane_mapping, PHYMOD_PCS_ENCODED_BIT_STREAMS * sizeof(unsigned short));
    pcs_status->pcs_sts.pcs_igbox_clsn_sticky = capi_pcs_status->pcs_sts.pcs_igbox_clsn_sticky; 
    for (i = 0; i < 4; i++) {
        pcs_status->pcs_sts.pcs_status_phylane[i].pcs_block_lock_stat = capi_pcs_status->pcs_sts.pcs_status_phylane[i].pcs_block_lock_stat;
        pcs_status->pcs_sts.pcs_status_phylane[i].pcs_block_lolock_sticky = capi_pcs_status->pcs_sts.pcs_status_phylane[i].pcs_block_lolock_sticky;
        pcs_status->pcs_sts.pcs_status_phylane[i].pcs_am_lock_stat = capi_pcs_status->pcs_sts.pcs_status_phylane[i].pcs_am_lock_stat;
        pcs_status->pcs_sts.pcs_status_phylane[i].pcs_am_lolock_sticky = capi_pcs_status->pcs_sts.pcs_status_phylane[i].pcs_am_lolock_sticky;
        pcs_status->pcs_sts.pcs_status_phylane[i].pcs_dskw_error_sticky = capi_pcs_status->pcs_sts.pcs_status_phylane[i].pcs_dskw_error_sticky;
        PHYMOD_MEMCPY(&pcs_status->pcs_sts.pcs_status_phylane[i].pcs_lane_mapping,
            capi_pcs_status->pcs_sts.pcs_status_phylane[i].pcs_lane_mapping, PHYMOD_PCS_LOGICAL_LANES * sizeof(unsigned char));
        PHYMOD_MEMCPY(&pcs_status->pcs_sts.pcs_status_phylane[i].pcs_bip_err_cnt,
            capi_pcs_status->pcs_sts.pcs_status_phylane[i].pcs_bip_err_cnt, PHYMOD_PCS_LOGICAL_LANES * sizeof(unsigned short));
        PHYMOD_MEMCPY(&pcs_status->pcs_sts.pcs_status_phylane[i].pcs_skew_stat,
            capi_pcs_status->pcs_sts.pcs_status_phylane[i].pcs_skew_stat, PHYMOD_PCS_LOGICAL_LANES * sizeof(unsigned char));
#ifdef PHYMOD_MILLENIOB_SUPPORT
        PHYMOD_MEMCPY(&pcs_status->pcs_sts.pcs_status_phylane[i].fcfec_corrected_block_cnt, capi_pcs_status->pcs_sts.pcs_status_phylane[i].fcfec_corrected_block_cnt, 2 * sizeof(unsigned int));
        PHYMOD_MEMCPY(&pcs_status->pcs_sts.pcs_status_phylane[i].fcfec_uncorrected_block_cnt, capi_pcs_status->pcs_sts.pcs_status_phylane[i].fcfec_uncorrected_block_cnt, 2 * sizeof(unsigned int));
#endif
    }
    pcs_status->pcs_sts.pcs_dskw_align_stat = capi_pcs_status->pcs_sts.pcs_dskw_align_stat;
    pcs_status->pcs_sts.pcs_dskw_align_loss_sticky = capi_pcs_status->pcs_sts.pcs_dskw_align_loss_sticky;
    pcs_status->pcs_sts.pcs_hiber_stat = capi_pcs_status->pcs_sts.pcs_hiber_stat;
    pcs_status->pcs_sts.pcs_hiber_sticky = capi_pcs_status->pcs_sts.pcs_hiber_sticky;
    pcs_status->pcs_sts.pcs_ber_cnt = capi_pcs_status->pcs_sts.pcs_ber_cnt;
    pcs_status->pcs_sts.pcs_link_stat = capi_pcs_status->pcs_sts.pcs_link_stat;
    pcs_status->pcs_sts.pcs_link_stat_sticky = capi_pcs_status->pcs_sts.pcs_link_stat_sticky;
    PHYMOD_MEMCPY(&pcs_status->pcs_sts.pcs_skew_stat_pcsln,
        capi_pcs_status->pcs_sts.pcs_skew_stat_pcsln, PHYMOD_PCS_ENCODED_BIT_STREAMS * sizeof(unsigned char));

    return PHYMOD_E_NONE;
}

int _plp_millenio_capi_to_epdm_fec_dump_status(const capi_fec_dump_status_t *capi_fec_status, phymod_fec_dump_status_t* fec_status)
{
    fec_status->ieee_fec_sts.ieee_rsfec_ctrl = capi_fec_status->ieee_fec_sts.ieee_rsfec_ctrl;
    fec_status->ieee_fec_sts.ieee_rsfec_stat = capi_fec_status->ieee_fec_sts.ieee_rsfec_stat;
    fec_status->ieee_fec_sts.ieee_fec_lane_mapping = capi_fec_status->ieee_fec_sts.ieee_fec_lane_mapping;
    fec_status->ieee_fec_sts.ieee_corr_cw_cnt = capi_fec_status->ieee_fec_sts.ieee_corr_cw_cnt;
    fec_status->ieee_fec_sts.ieee_uncorr_cw_cnt = capi_fec_status->ieee_fec_sts.ieee_uncorr_cw_cnt;
    PHYMOD_MEMCPY(&fec_status->ieee_fec_sts.ieee_symbols_corr_cnt_fln, capi_fec_status->ieee_fec_sts.ieee_symbols_corr_cnt_fln, 8 * sizeof(unsigned short));
    fec_status->ieee_fec_sts.ieee_fecpcs_alignment_status_1 = capi_fec_status->ieee_fec_sts.ieee_fecpcs_alignment_status_1;
    fec_status->ieee_fec_sts.ieee_fecpcs_alignment_status_3 = capi_fec_status->ieee_fec_sts.ieee_fecpcs_alignment_status_3;
    PHYMOD_MEMCPY(&fec_status->ieee_fec_sts.ieee_fecpcs_lane_mapping, capi_fec_status->ieee_fec_sts.ieee_fecpcs_lane_mapping, 8 * sizeof(unsigned short));
    fec_status->fec_sts.igbox_clsn_sticky = capi_fec_status->fec_sts.igbox_clsn_sticky;
    fec_status->fec_sts.am_lolock_sticky = capi_fec_status->fec_sts.am_lolock_sticky;
    fec_status->fec_sts.dgbox_clsn_sticky = capi_fec_status->fec_sts.dgbox_clsn_sticky;
    fec_status->fec_sts.hi_ser_sticky = capi_fec_status->fec_sts.hi_ser_sticky;
    fec_status->fec_sts.xdec_err_sticky = capi_fec_status->fec_sts.xdec_err_sticky;
    fec_status->fec_sts.fec_link_stat = capi_fec_status->fec_sts.fec_link_stat;
    fec_status->fec_sts.fec_link_stat_sticky = capi_fec_status->fec_sts.fec_link_stat_sticky;
    fec_status->fec_a_err_cnt.tot_frame_rev_cnt = capi_fec_status->fec_a_err_cnt.tot_frame_rev_cnt;
    fec_status->fec_a_err_cnt.tot_frame_corr_cnt = capi_fec_status->fec_a_err_cnt.tot_frame_corr_cnt;
    fec_status->fec_a_err_cnt.tot_frame_uncorr_cnt = capi_fec_status->fec_a_err_cnt.tot_frame_uncorr_cnt;
    fec_status->fec_a_err_cnt.tot_symbols_corr_cnt = capi_fec_status->fec_a_err_cnt.tot_symbols_corr_cnt;
    PHYMOD_MEMCPY(&fec_status->fec_a_err_cnt.tot_bits_corr_cnt, capi_fec_status->fec_a_err_cnt.tot_bits_corr_cnt, 2 * sizeof(unsigned long long));
    PHYMOD_MEMCPY(&fec_status->fec_a_err_cnt.tot_frames_err_cnt, capi_fec_status->fec_a_err_cnt.tot_frames_err_cnt, 16 * sizeof(unsigned long long));
    fec_status->fec_b_err_cnt.tot_frame_rev_cnt = capi_fec_status->fec_b_err_cnt.tot_frame_rev_cnt;
    fec_status->fec_b_err_cnt.tot_frame_corr_cnt = capi_fec_status->fec_b_err_cnt.tot_frame_corr_cnt;
    fec_status->fec_b_err_cnt.tot_frame_uncorr_cnt = capi_fec_status->fec_b_err_cnt.tot_frame_uncorr_cnt;
    fec_status->fec_b_err_cnt.tot_symbols_corr_cnt = capi_fec_status-> fec_b_err_cnt.tot_symbols_corr_cnt;
    PHYMOD_MEMCPY(&fec_status->fec_b_err_cnt.tot_bits_corr_cnt, capi_fec_status->fec_b_err_cnt.tot_bits_corr_cnt, 2 * sizeof(unsigned long long)); 
    PHYMOD_MEMCPY(&fec_status->fec_b_err_cnt.tot_frames_err_cnt, capi_fec_status->fec_b_err_cnt.tot_frames_err_cnt, 16 * sizeof(unsigned long long));
    fec_status->fec_ber.pre_fec_ber = capi_fec_status->fec_ber.pre_fec_ber;
    fec_status->fec_ber.post_fec_ber = capi_fec_status->fec_ber.post_fec_ber;
    fec_status->fec_ber.post_fec_ber_proj = capi_fec_status->fec_ber.post_fec_ber_proj;

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_tx_fir(const phymod_pam4_tx_t* tx, capi_tx_info_t* tx_info)
{
    tx_info->pre1 = tx->pre;
    tx_info->pre2 = tx->pre2;
    tx_info->main = tx->main;
    tx_info->post1 = tx->post;
    tx_info->post2 = tx->post2;
    tx_info->post3 = tx->post3;
    tx_info->amp = tx->amp;
    tx_info->drivermode = tx->drivermode;
   switch (tx->serdes_tx_tap_mode) {
       case phymodTxTapModeNRZ_LP_3TAP:   /* NRZ LP 3Taps */
           tx_info->enable_taps = CAPI_NRZ_LP_3TAP;
       break;
       case phymodTxTapModeNRZ_6TAP:      /* NRZ 6Taps */
           tx_info->enable_taps = CAPI_NRZ_6TAP;
       break;
       case phymodTxTapModePAM4_LP_3TAP:  /* PAM4 LP 3Taps */
           tx_info->enable_taps = CAPI_PAM4_LP_3TAP;
       break;
       case phymodTxTapModePAM4_6TAP:     /* PAM4 6Taps */
           tx_info->enable_taps = CAPI_PAM4_6TAP;
       break;
       default:
           PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid serdes tx tap mode\n"));
    }
    switch (tx->tx_precode) {
        case phymodIndepTxPrecodeDefault:
            tx_info->tx_precode = CAPI_LW_INDEP_TX_PRECODE_DEFAULT;
        break;
        case phymodIndepTxPrecodeOff:
            tx_info->tx_precode = CAPI_LW_INDEP_TX_PRECODE_OFF;
        break;
        case phymodIndepTxPrecodeOn:
            tx_info->tx_precode = CAPI_LW_INDEP_TX_PRECODE_ON;
        break;
        default:
           PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid tx precode\n"));
    }

    PHYMOD_DEBUG_INFO(("tx_info->pre2 = %d \n", tx_info->pre2));
    PHYMOD_DEBUG_INFO(("tx_info->pre1 = %d \n", tx_info->pre1));
    PHYMOD_DEBUG_INFO(("tx_info->main = %d \n", tx_info->main));
    PHYMOD_DEBUG_INFO(("tx_info->post1 = %d \n", tx_info->post1));
    PHYMOD_DEBUG_INFO(("tx_info->post2 = %d \n", tx_info->post2));
    PHYMOD_DEBUG_INFO(("tx_info->post3 = %d \n", tx_info->post3));
    PHYMOD_DEBUG_INFO(("tx_info->amp = %d \n", tx_info->amp));
    PHYMOD_DEBUG_INFO(("tx_info->drivermode = %d \n", tx_info->drivermode));
    PHYMOD_DEBUG_INFO(("tx_info->enable_taps= %d \n", tx_info->enable_taps));
    PHYMOD_DEBUG_INFO(("tx_info->tx_precode = %d \n", tx_info->tx_precode));

    return PHYMOD_E_NONE;
}

int _plp_millenio_capi_to_epdm_tx_fir(const capi_tx_info_t* tx_info, phymod_pam4_tx_t* tx)
{
    PHYMOD_DEBUG_INFO(("tx_info->pre2 = %d \n", tx_info->pre2));
    PHYMOD_DEBUG_INFO(("tx_info->pre1 = %d \n", tx_info->pre1));
    PHYMOD_DEBUG_INFO(("tx_info->main = %d \n", tx_info->main));
    PHYMOD_DEBUG_INFO(("tx_info->post1 = %d \n", tx_info->post1));
    PHYMOD_DEBUG_INFO(("tx_info->post2 = %d \n", tx_info->post2));
    PHYMOD_DEBUG_INFO(("tx_info->post3 = %d \n", tx_info->post3));
    PHYMOD_DEBUG_INFO(("tx_info->amp = %d \n", tx_info->amp));
    PHYMOD_DEBUG_INFO(("tx_info->drivermode = %d \n", tx_info->drivermode));
    PHYMOD_DEBUG_INFO(("tx_info->enable_taps= %d \n", tx_info->enable_taps));
    PHYMOD_DEBUG_INFO(("tx_info->tx_precode = %d \n", tx_info->tx_precode));

    tx->pre = tx_info->pre1;
    tx->pre2 = tx_info->pre2;
    tx->main = tx_info->main;
    tx->post = tx_info->post1;
    tx->post2 = tx_info->post2;
    tx->post3 = tx_info->post3;
    tx->amp = tx_info->amp;
    tx->drivermode = tx_info->drivermode;
    switch (tx_info->tx_precode) {
        case CAPI_LW_INDEP_TX_PRECODE_DEFAULT:
            tx->tx_precode = phymodIndepTxPrecodeDefault;
        break;
        case CAPI_LW_INDEP_TX_PRECODE_OFF:
            tx->tx_precode = phymodIndepTxPrecodeOff;
        break;
        case CAPI_LW_INDEP_TX_PRECODE_ON:
            tx->tx_precode = phymodIndepTxPrecodeOn;
        break;
        default:
           PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid tx precode\n"));
    }
    switch (tx_info->enable_taps) {
        case CAPI_NRZ_LP_3TAP:   /* NRZ LP 3Taps */
            tx->serdes_tx_tap_mode = phymodTxTapModeNRZ_LP_3TAP;
        break;
        case CAPI_NRZ_6TAP:      /* NRZ 6Taps */
            tx->serdes_tx_tap_mode = phymodTxTapModeNRZ_6TAP;
        break;
        case CAPI_PAM4_LP_3TAP:  /* PAM4 LP 3Taps */
            tx->serdes_tx_tap_mode = phymodTxTapModePAM4_LP_3TAP;
        break;
        case CAPI_PAM4_6TAP:     /* PAM4 6Taps */
            tx->serdes_tx_tap_mode = phymodTxTapModePAM4_6TAP;
        break;
        default:
           PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid serdes tx tap mode\n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_avs_config(phymod_avs_config_t avs_config, capi_avs_mode_config_info_t *capi_avs_config)
{
    /* coverity[mixed_enums] */
    capi_avs_config->avs = avs_config.enable;
    /* coverity[mixed_enums] */
    capi_avs_config->disable_type = avs_config.avs_disable_type;
    /* coverity[mixed_enums] */
    capi_avs_config->avs_ctrl = avs_config.avs_ctrl;
    /* coverity[mixed_enums] */
    capi_avs_config->package_share = avs_config.avs_pkg_share;
    /* coverity[mixed_enums] */
    capi_avs_config->board_dc_margin = avs_config.avs_dc_margin;
    PHYMOD_MEMCPY(capi_avs_config->i2c_slave_address, avs_config.i2c_slave_address, sizeof(avs_config.i2c_slave_address));
    /* coverity[mixed_enums] */
    capi_avs_config->external_ctrl_step = avs_config.external_ctrl_step;
    /* coverity[mixed_enums] */
    capi_avs_config->regulator_i2c_address = avs_config.regulator_i2c_address;
    capi_avs_config->regulator_legs = avs_config.regulator_legs;
#ifdef PHYMOD_MILLENIOB_SUPPORT
    capi_avs_config->internal_master_slave_package = avs_config.internal_master_slave_package;
#endif
    switch (avs_config.avs_regulator) {
        case phymodAvsRegulator4677:
            capi_avs_config->type_of_regulator = CAPI_REGULATOR_4677;
        break;
        case phymodAvsRegulatorTPS544:
            capi_avs_config->type_of_regulator = CAPI_REGULATOR_TPS544;
        break;
#ifdef PHYMOD_MILLENIOB_SUPPORT
        case phymodAvsRegulatorTPS546:
            capi_avs_config->type_of_regulator = CAPI_REGULATOR_TPS546;
        break;
#endif
        case phymodAvsRegulator4678:
            capi_avs_config->type_of_regulator = CAPI_REGULATOR_4678;
        break;
        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid avs regulator\n"));
    }

    PHYMOD_DEBUG_INFO(("avs_config.enable = %d\n", avs_config.enable));
    PHYMOD_DEBUG_INFO(("avs_config.avs_ctrl = %d\n", avs_config.avs_ctrl));
    PHYMOD_DEBUG_INFO(("avs_config.avs_disable_type = %d\n", avs_config.avs_disable_type));
    PHYMOD_DEBUG_INFO(("avs_config.avs_pkg_share = %d\n", avs_config.avs_pkg_share));
    PHYMOD_DEBUG_INFO(("avs_config.avs_dc_margin = %d\n", avs_config.avs_dc_margin));
    PHYMOD_DEBUG_INFO(("avs_config.avs_regulator = %d\n", avs_config.avs_regulator));
    PHYMOD_DEBUG_INFO(("avs_config.external_ctrl_step = %d\n", avs_config.external_ctrl_step));
    PHYMOD_DEBUG_INFO(("avs_config.i2c_slave_address[0] = %d\n", avs_config.i2c_slave_address[0]));
    PHYMOD_DEBUG_INFO(("avs_config.i2c_slave_address[1] = %d\n", avs_config.i2c_slave_address[1]));
    PHYMOD_DEBUG_INFO(("avs_config.i2c_slave_address[2] = %d\n", avs_config.i2c_slave_address[2]));
	PHYMOD_DEBUG_INFO(("avs_config.regulator_i2c_address = %d\n", avs_config.regulator_i2c_address));
	PHYMOD_DEBUG_INFO(("avs_config.regulator_legs = %d\n", avs_config.regulator_legs));
#ifdef PHYMOD_MILLENIOB_SUPPORT
    PHYMOD_DEBUG_INFO(("avs_config.internal_master_slave_package = %d\n", avs_config.internal_master_slave_package));
#endif

    return PHYMOD_E_NONE;
}

int _plp_millenio_capi_to_epdm_avs_config(capi_avs_mode_config_info_t capi_avs_config, phymod_avs_config_t* avs_config)
{
    /* coverity[mixed_enums] */
    avs_config->enable = capi_avs_config.avs;
    /* coverity[mixed_enums] */
    avs_config->avs_disable_type = capi_avs_config.disable_type;
    /* coverity[mixed_enums] */
    avs_config->avs_ctrl = capi_avs_config.avs_ctrl;
    /* coverity[mixed_enums] */
    avs_config->avs_pkg_share = capi_avs_config.package_share;
    /* coverity[mixed_enums] */
    avs_config->avs_dc_margin = capi_avs_config.board_dc_margin;
    PHYMOD_MEMCPY(avs_config->i2c_slave_address, capi_avs_config.i2c_slave_address, sizeof(capi_avs_config.i2c_slave_address));
    /* coverity[mixed_enums] */
    avs_config->external_ctrl_step = capi_avs_config.external_ctrl_step;
	/* coverity[mixed_enums] */
    avs_config->regulator_i2c_address = capi_avs_config.regulator_i2c_address;
    avs_config->regulator_legs = capi_avs_config.regulator_legs;
#ifdef PHYMOD_MILLENIOB_SUPPORT
    avs_config->internal_master_slave_package = capi_avs_config.internal_master_slave_package;

#endif
    switch (capi_avs_config.type_of_regulator) {
        case CAPI_REGULATOR_4677:
            avs_config->avs_regulator = phymodAvsRegulator4677;
        break;
        case CAPI_REGULATOR_TPS544:
            avs_config->avs_regulator = phymodAvsRegulatorTPS544;
        break;
#ifdef PHYMOD_MILLENIOB_SUPPORT
        case CAPI_REGULATOR_TPS546:
            avs_config->avs_regulator = phymodAvsRegulatorTPS546;
        break;
#endif
        case CAPI_REGULATOR_4678:
            avs_config->avs_regulator = phymodAvsRegulator4678;
        break;
        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid avs regulator\n"));
    }
    PHYMOD_DEBUG_INFO(("avs_config->enable = %d\n", avs_config->enable));
    PHYMOD_DEBUG_INFO(("avs_config->avs_ctrl = %d\n", avs_config->avs_ctrl));
    PHYMOD_DEBUG_INFO(("avs_config->avs_disable_type = %d\n", avs_config->avs_disable_type));
    PHYMOD_DEBUG_INFO(("avs_config->avs_pkg_share = %d\n", avs_config->avs_pkg_share));
    PHYMOD_DEBUG_INFO(("avs_config->avs_dc_margin = %d\n", avs_config->avs_dc_margin));
    PHYMOD_DEBUG_INFO(("avs_config->avs_regulator = %d\n", avs_config->avs_regulator));
    PHYMOD_DEBUG_INFO(("avs_config->external_ctrl_step = %d\n", avs_config->external_ctrl_step));
    PHYMOD_DEBUG_INFO(("avs_config->i2c_slave_address[0] = %d\n", avs_config->i2c_slave_address[0]));
    PHYMOD_DEBUG_INFO(("avs_config->i2c_slave_address[1] = %d\n", avs_config->i2c_slave_address[1]));
    PHYMOD_DEBUG_INFO(("avs_config->i2c_slave_address[2] = %d\n", avs_config->i2c_slave_address[2]));
    PHYMOD_DEBUG_INFO(("avs_config->regulator_i2c_address = %d\n", avs_config->regulator_i2c_address));
    PHYMOD_DEBUG_INFO(("avs_config->regulator_legs = %d\n", avs_config->regulator_legs));
#ifdef PHYMOD_MILLENIOB_SUPPORT
    PHYMOD_DEBUG_INFO(("avs_config->internal_master_slave_package = %d\n", avs_config->internal_master_slave_package));
#endif

    return PHYMOD_E_NONE;
}

int _plp_millenio_get_laneid_from_mask(unsigned int lane_mask)
{
    unsigned int lane = 0;

    switch (lane_mask) {
    case 0x1   : { lane = 0;    break; }
    case 0x2   : { lane = 1;    break; }
    case 0x4   : { lane = 2;    break; }
    case 0x8   : { lane = 3;    break; }
    case 0x10  : { lane = 4;    break; }
    case 0x20  : { lane = 5;    break; }
    case 0x40  : { lane = 6;    break; }
    case 0x80  : { lane = 7;    break; }
    case 0x100 : { lane = 8;    break; }
    case 0x200 : { lane = 9;    break; }
    case 0x400 : { lane = 10;   break; }
    case 0x800 : { lane = 11;   break; }
    case 0x1000: { lane = 12;   break; }
    case 0x2000: { lane = 13;   break; }
    case 0x4000: { lane = 14;   break; }
    case 0x8000: { lane = 15;   break; }
    default:
        lane = 0xDEAD;
    }
    return (lane);
}

int _plp_millenio_epdm_to_capi_synce_config(const phymod_synce_cfg_t* synce_cfg, capi_rclk_cfg_t* rclk_cfg, capi_squelch_rclk_cfg_t* rclk_squelch)
{
    switch (synce_cfg->clkGenSquelchCfg) {
        case phymodClkGenSquelchDisable:
            rclk_cfg->rclk_enable = 0;
            rclk_squelch->rclk_squelch = ENUM_SQUELCH;
        break;
        case phymodClkGenSquelchNone:
            rclk_cfg->rclk_enable = 1;
            rclk_squelch->rclk_squelch = ENUM_UNSQUELCH;
        break;
        case phymodClkGenSquelchForce:
            rclk_squelch->rclk_squelch = ENUM_SQUELCH;
        break;
        case phymodClkGenSquelchLOS:
        case phymodClkGenSquelchLOL:
        case phymodClkGenSquelchLOSOrLOL:
        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid synce clock gen squelch config\n"));
    }
    rclk_cfg->rclk_out_pin_sel = synce_cfg->rclk_out_pin_sel;
    rclk_squelch->rclk_out_pin_sel = synce_cfg->rclk_out_pin_sel;
    rclk_cfg->rclk_ln_mask = (0x1 << synce_cfg->recoveredClkLane);
    rclk_cfg->rclk_side = synce_cfg->rclk_if_side;
    if ((synce_cfg->rclk_out_pin_sel == phymodRclkPin0) || (synce_cfg->rclk_out_pin_sel == phymodRclkPin1)) {
        if ((synce_cfg->divider == phymodDivider64) || (synce_cfg->divider == phymodDivider128) ||
           (synce_cfg->divider == phymodDivider256) || (synce_cfg->divider == phymodDivider32)) {
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid rclk_out_pin_sel or divider \n"));
        }
    }
    switch (synce_cfg->divider) {
        case phymodDivider32:
            rclk_cfg->rclk_div_ratio = 0;
        break;
        case phymodDivider64:
            rclk_cfg->rclk_div_ratio = 1;
        break;
        case phymodDivider128:
            rclk_cfg->rclk_div_ratio = 2;
        break;
        case phymodDivider256:
            rclk_cfg->rclk_div_ratio = 3;
        break;
        case phymodDivider512:
            rclk_cfg->rclk_div_ratio = 4;
        break;
        case phymodDivider1024:
            rclk_cfg->rclk_div_ratio = 5;
        break;
        case phymodDivider2048:
            rclk_cfg->rclk_div_ratio = 6;
        break;
        case phymodDivider4096:
            rclk_cfg->rclk_div_ratio = 7;
        break;
        default:
            PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid rclk divider \n"));
    }

    PHYMOD_DEBUG_INFO(("rclk_cfg->rclk_enable = %d\n", rclk_cfg->rclk_enable));
    PHYMOD_DEBUG_INFO(("rclk_squelch->rclk_squelch = %d\n", rclk_squelch->rclk_squelch));
    PHYMOD_DEBUG_INFO(("rclk_cfg->rclk_out_pin_sel = %d\n", rclk_cfg->rclk_out_pin_sel));
    PHYMOD_DEBUG_INFO(("rclk_cfg->rclk_ln_mask = %d\n", rclk_cfg->rclk_ln_mask));
    PHYMOD_DEBUG_INFO(("rclk_cfg->rclk_side = %d\n", rclk_cfg->rclk_side));
    PHYMOD_DEBUG_INFO(("rclk_cfg->rclk_div_ratio = %d\n", rclk_cfg->rclk_div_ratio));
    return PHYMOD_E_NONE;
}
int _plp_millenio_capi_to_epdm_synce_config(capi_rclk_cfg_t* rclk_cfg, capi_squelch_rclk_cfg_t* rclk_squelch, phymod_synce_cfg_t* synce_cfg)
{
    synce_cfg->recoveredClkLane = _plp_millenio_get_laneid_from_mask(rclk_cfg->rclk_ln_mask);
    synce_cfg->rclk_out_pin_sel = rclk_cfg->rclk_out_pin_sel;
    synce_cfg->rclk_if_side = rclk_cfg->rclk_side ? phymodPortLocSys : phymodPortLocLine;
    switch (rclk_cfg->rclk_div_ratio) {
        case 0:
        synce_cfg->divider = phymodDivider32;
    break;
        case 1:
        synce_cfg->divider = phymodDivider64;
    break;
        case 2:
        synce_cfg->divider = phymodDivider128;
    break;
        case 3:
        synce_cfg->divider = phymodDivider256;
    break;
        case 4:
        synce_cfg->divider = phymodDivider512;
    break;
        case 5:
        synce_cfg->divider = phymodDivider1024;
    break;
        case 6:
        synce_cfg->divider = phymodDivider2048;
    break;
        case 7:
        synce_cfg->divider = phymodDivider4096;
    break;
    default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid rclk divider \n"));
    }
    if (rclk_cfg->rclk_enable && rclk_squelch->rclk_squelch) {
        synce_cfg->clkGenSquelchCfg = phymodClkGenSquelchForce;
    } else if(rclk_cfg->rclk_enable && (rclk_squelch->rclk_squelch == 0)) {
        synce_cfg->clkGenSquelchCfg = phymodClkGenSquelchNone;
    } else if (rclk_cfg->rclk_enable == 0) {
        synce_cfg->clkGenSquelchCfg = phymodClkGenSquelchDisable;
    }

    PHYMOD_DEBUG_INFO(("rclk_cfg->rclk_enable = %d\n", rclk_cfg->rclk_enable));
    PHYMOD_DEBUG_INFO(("rclk_squelch->rclk_squelch = %d\n", rclk_squelch->rclk_squelch));
    PHYMOD_DEBUG_INFO(("rclk_cfg->rclk_side = %d\n", rclk_cfg->rclk_side));
    PHYMOD_DEBUG_INFO(("rclk_cfg->rclk_div_ratio = %d\n", rclk_cfg->rclk_div_ratio));
    PHYMOD_DEBUG_INFO(("synce_cfg->recoveredClkLane = %d\n", synce_cfg->recoveredClkLane));
    PHYMOD_DEBUG_INFO(("synce_cfg->rclk_out_pin_sel = %d\n", synce_cfg->rclk_out_pin_sel));
    PHYMOD_DEBUG_INFO(("synce_cfg->rclk_if_side = %d\n", synce_cfg->rclk_if_side));
    PHYMOD_DEBUG_INFO(("synce_cfg->divider = %d\n", synce_cfg->divider));
    PHYMOD_DEBUG_INFO(("synce_cfg->clkGenSquelchCfg = %d\n", synce_cfg->clkGenSquelchCfg));

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_media_type(millenio_firmware_media_type_t media_type, plp_millenio_phymod_firmware_media_type_t *phymod_media_type)
{
    switch (media_type) {
        case millenioFirmwareMediaTypePcbTraceBackPlane:
        case millenioFirmwareMediaTypePcbTrace10G:
        case millenioFirmwareMediaTypePcbTraceC2M:
        case millenioFirmwareMediaTypePcbTraceC2C:
        *phymod_media_type = phymodFirmwareMediaTypePcbTraceBackPlane;
    break;
        case millenioFirmwareMediaTypeCopperCable:
        *phymod_media_type = phymodFirmwareMediaTypeCopperCable;
    break;
        case millenioFirmwareMediaTypeOptics:
        *phymod_media_type = phymodFirmwareMediaTypeOptics;
    break;
    default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid media type = %d\n", media_type));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_epdm_to_capi_port_speed(uint32_t data_rate, capi_function_mode_t *func_mode)
{
    switch(data_rate) {
        case MILLENIO_SPD_400G:
            *func_mode = CAPI_MODE_400G;
            break;
        case MILLENIO_SPD_200G:
            *func_mode = CAPI_MODE_200G;
            break;
        case MILLENIO_SPD_100G:
            *func_mode = CAPI_MODE_100G;
            break;
        case MILLENIO_SPD_50G:
            *func_mode = CAPI_MODE_50G;
            break;
        case MILLENIO_SPD_40G:
            *func_mode = CAPI_MODE_40G;
            break;
        case MILLENIO_SPD_25G:
            *func_mode = CAPI_MODE_25G;
            break;
        case MILLENIO_SPD_10G:
            *func_mode = CAPI_MODE_10G;
            break;
        case MILLENIO_SPD_1G:
            *func_mode = CAPI_MODE_1G;
            break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid data rate \n"));
    }

    return PHYMOD_E_NONE;
}

int _plp_millenio_capi_to_epdm_port_speed(capi_function_mode_t func_mode, uint32_t *data_rate)
{
    switch(func_mode) {
        case CAPI_MODE_400G:
            *data_rate = MILLENIO_SPD_400G;
            break;
        case CAPI_MODE_200G:
            *data_rate = MILLENIO_SPD_200G;
            break;
        case CAPI_MODE_100G:
            *data_rate = MILLENIO_SPD_100G;
            break;
        case CAPI_MODE_50G:
            *data_rate = MILLENIO_SPD_50G;
            break;
        case CAPI_MODE_40G:
            *data_rate = MILLENIO_SPD_40G;
            break;
        case CAPI_MODE_25G:
            *data_rate = MILLENIO_SPD_25G;
            break;
        case CAPI_MODE_10G:
            *data_rate = MILLENIO_SPD_10G;
            break;
        case CAPI_MODE_1G:
            *data_rate = MILLENIO_SPD_1G;
            break;
        default:
        PHYMOD_RETURN_WITH_ERR(PHYMOD_E_PARAM, ("Invalid function mode\n"));
    }

    return PHYMOD_E_NONE;
}


int _plp_millenio_get_master_lane_die(uint32_t lanemask, uint16_t master_lane)
{
    int lane = 0, count = 0;
    for (lane = 0; lane < 16; lane++) {
        if (lanemask & (0x1 << lane)) {
            if (count == master_lane) {
                break;
            }
            count++;
        }
    }
    /*  To avoid zero divide value error */
    return (lane ? (lane / 8): 0);
}
