/**
 *
 * @file     millenio2_regs_public.h
 * @author   FW Team
 * @date     11-19-2018
 * @version  1.0
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief    brief description of the block source file, sequences/flow/etc.
 *
 * @section  description
 *
 */

#ifndef MILLENIO2_REGS_PUBLIC_H
#define MILLENIO2_REGS_PUBLIC_H

#define MGT 0x40000000
#define SPIF 0x21000000
#define BLACKHAWK_COM 0x50000000
#define BLACKHAWK_PLL_0 0x50000000
#define BLACKHAWK_PLL_1 0x50040000

#define BLACKHAWL_LANE_REGS_CH0 0x50000000
#define BLACKHAWL_LANE_REGS_CH1 0x50100000
#define BLACKHAWL_LANE_REGS_CH2 0x50200000
#define BLACKHAWL_LANE_REGS_CH3 0x50300000
#define SYS_CLK_CNTL_REGS_CH0 0x50000000
#define SYS_CLK_CNTL_REGS_CH1 0x50100000
#define SYS_CLK_CNTL_REGS_CH2 0x50200000
#define SYS_CLK_CNTL_REGS_CH3 0x50300000
#define CORE_WRAPPER_CHAN_0_REGS 0x52000000
#define CORE_WRAPPER_CHAN_1_REGS 0x52000400
#define CORE_WRAPPER_CHAN_2_REGS 0x52000800
#define CORE_WRAPPER_CHAN_3_REGS 0x52000C00
#define CORE_WRAPPER_CHAN_4_REGS 0x52010000
#define CORE_WRAPPER_CHAN_5_REGS 0x52010400
#define CORE_WRAPPER_CHAN_6_REGS 0x52010800
#define CORE_WRAPPER_CHAN_7_REGS 0x52010C00
#define AM_LOCK_DESKEW_QUAD0_LINE_DEC_REGS          0x52001F00 
#define AM_LOCK_DESKEW_QUAD0_HOST_DEC_REGS          0x52005400 
#define KP4_KR4_FEC_DEC_QUAD0_LINE_DEC3_REGS          0x52002000
#define KP4_KR4_FEC_DEC_QUAD0_LINE_DEC2_REGS          0x52002200
#define KP4_KR4_FEC_DEC_QUAD0_LINE_DEC1_REGS          0x52002400
#define KP4_KR4_FEC_DEC_QUAD0_LINE_DEC0_REGS          0x52002600
#define KP4_KR4_FEC_DEC_QUAD0_HOST_DEC3_REGS          0x52004800
#define KP4_KR4_FEC_DEC_QUAD0_HOST_DEC2_REGS          0x52004A00
#define KP4_KR4_FEC_DEC_QUAD0_HOST_DEC1_REGS          0x52004C00
#define KP4_KR4_FEC_DEC_QUAD0_HOST_DEC0_REGS          0x52004E00
#define KP4_KR4_FEC_DEC_QUAD1_LINE_DEC3_REGS          0x52012000
#define KP4_KR4_FEC_DEC_QUAD1_LINE_DEC2_REGS          0x52012200
#define KP4_KR4_FEC_DEC_QUAD1_LINE_DEC1_REGS          0x52012400
#define KP4_KR4_FEC_DEC_QUAD1_LINE_DEC0_REGS          0x52012600
#define KP4_KR4_FEC_DEC_QUAD1_HOST_DEC3_REGS          0x52014800
#define KP4_KR4_FEC_DEC_QUAD1_HOST_DEC2_REGS          0x52014A00
#define KP4_KR4_FEC_DEC_QUAD1_HOST_DEC1_REGS          0x52014C00
#define KP4_KR4_FEC_DEC_QUAD1_HOST_DEC0_REGS          0x52014E00
#define FEC_DEC_TOP_QUAD0_LINE_REGS          0x52002C00 
#define FEC_DEC_TOP_QUAD0_HOST_REGS          0x52005000 
#define FEC_DEC_TOP_QUAD1_LINE_REGS          0x52012C00 
#define FEC_DEC_TOP_QUAD1_HOST_REGS          0x52015000 

#define FEC_ENC_TOP_QUAD0_LINE_REGS          0x52003E00
#define FEC_ENC_TOP_QUAD0_HOST_REGS          0x52005C00
#define FEC_ENC_TOP_QUAD1_LINE_REGS          0x52013E00
#define FEC_ENC_TOP_QUAD1_HOST_REGS          0x52015C00
#define PCS_RCV_QUAD0_LINE_REGS              0x52001800
#define PCS_RCV_QUAD0_HOST_0_REGS            0x52003800
#define PCS_RCV_QUAD0_HOST_1_REGS            0x52004000
#define PCS_RCV_QUAD1_LINE_REGS              0x52011800
#define PCS_TRMT_QUAD0_LINE_REGS             0x52001E00
#define PCS_TRMT_QUAD0_HOST_0_REGS           0x52004700
#define PCS_TRMT_QUAD0_HOST_1_REGS           0x52004600
#define PCS_TRMT_QUAD1_LINE_REGS             0x52011E00
#define PCS_PREMUX_QUAD0_0_REGS              0x52006C00
#define PCS_PREMUX_QUAD0_1_REGS              0x52006E00
#define PCS_PREMUX_QUAD1_0_REGS              0x52016C00
#define PCS_PREMUX_QUAD1_1_REGS              0x52016E00

#define QUAD_SLV01_REGS                      0x52000000 /* 1 COPY PER QUAD SLICE CH0 , CH4  */
#define PENCFG_REGS                          0x5200C200
#define OCTAL_TOP_REGS                       0x5200C000 /* 2 physical copies */



#define QUAD_SLV01_TOP_0_REGS 0x52000000
#define QUAD_SLV01_LOW_0_REGS 0x52000000
#define QUAD_SLV01_HIGH_0_REGS 0x52000000
#define QUAD_SLV01_TOP_1_REGS 0x52010000

#define TOP_PAM_AMBA_CH0 0x58000000
#define TOP_PAM_AMBA_CH1 0x58004000
#define TOP_PAM_AMBA_CH2 0x58008000
#define TOP_PAM_AMBA_CH3 0x5800C000
#define COM_COM_CTRL                                                0x00001090       
#define GPIO_INT_MASK_L                                             0x0000c410       
#define COM_GPIN_OVR_STAT_EN6                                       0x00001118       
#define COM_GPIN_OVR_STAT_EN7                                       0x0000111c
#define COM_GPIN_INTEN6                                             0x00001158
#define COM_GPIN_INTEN7                                             0x0000115c
#define COM_GPIN_OVR_STAT6                                          0x00001138       
#define COM_GPIN_OVR_STAT7                                          0x0000113c
#define COM_GPIN_STAT6                                              0x000010f8       
#define COM_GPIN_STAT7                                              0x000010fc       
#define COM_ECC_SRAM_STAT_PRTA                                      0x00001240       
#define COM_ECC_SRAM_STAT_PRTB                                      0x0000125c       
#define COM_REMAP                                                   0x00001080       
#define COM_STATUS                                                  0x0000108c       
#define GPIO_INT_IC_L                                               0x0000c41c       
#define GPIO_INT_MIS_L                                              0x0000c418       
#define GPIO_DIR_L                                                  0x0000c400       
#define GPIO_INT_EVT_L                                              0x0000c40c       
#define GPIO_INT_RIS_L                                              0x0000c414       
#define I2CS_I2C_ADDR                                               0x00005280       
#define PCR_RST_CTR                                                 0x00000000       
/****************************************************************************
* spif_amba 
***************************************************************************/
#define SPIF_CTRL                                                   0x0000008c       
#define SPIF_RFIFO_DEPTH                                            0x00000084       
#define SPIF_WRFIFO                                                 0x00000000       
#define SPIF_RLEN                                                   0x00000088       
#define SPIF_STAT                                                   0x00000090       
/****************************************************************************
* blackhawk_millenio_com_amba 
***************************************************************************/
#define CHIP_TOP_AN_SEL_MDIO_REG                                    0x0003c1b0       
#define CHIP_TOP_CHIP_OPT_CONFIG                                    0x0003c014       
#define CHIP_TOP_GP_REG_1                                           0x0003c044       
#define CHIP_TOP_GP_REG_2                                           0x0003c048       
#define CHIP_TOP_GP_REG_3                                           0x0003c04c       
#define CHIP_TOP_GP_REG_4                                           0x0003c050       
#define CHIP_TOP_GP_REG_5                                           0x0003c054       
#define CHIP_TOP_GP_REG_7                                           0x0003c05c       
#define CHIP_TOP_PMD_STATUS_REGISTER                                0x0003c010       
#define MICRO_A_RMI_MILLENIO_AHB_CONTROL0                           0x00034808       
#define MICRO_A_RMI_MILLENIO_AHB_RDADDR_LSW                         0x00034820       
#define MICRO_A_RMI_MILLENIO_AHB_RDADDR_MSW                         0x00034824       
#define MICRO_A_RMI_MILLENIO_AHB_RDDATA_LSW                         0x00034828       
#define MICRO_A_RMI_MILLENIO_AHB_RDDATA_MSW                         0x0003482c       
#define MICRO_A_RMI_MILLENIO_AHB_STATUS0                            0x0003480c       
#define MICRO_A_RMI_MILLENIO_AHB_WRADDR_LSW                         0x00034810       
#define MICRO_A_RMI_MILLENIO_AHB_WRADDR_MSW                         0x00034814       
#define MICRO_A_RMI_MILLENIO_AHB_WRDATA_LSW                         0x00034818       
#define MICRO_A_RMI_MILLENIO_AHB_WRDATA_MSW                         0x0003481c       
#define MICRO_A_RMI_MILLENIO_CLOCK_CONTROL0                         0x00034800       
#define MICRO_A_RMI_MILLENIO_RESET_CONTROL0                         0x00034804       
#define MICRO_B_RMI_MILLENIO_RMI_RAM_CR_CRCCONTROL0                 0x0003485c       
#define MICRO_B_RMI_MILLENIO_RMI_RAM_CR_CRCSTATUS0                  0x00034860       
#define MICRO_C_RMI_MILLENIO_RAM_CONTROL0                           0x0003489c       
#define MICRO_C_RMI_MILLENIO_RAM_CONTROL1                           0x000348a0       
#define MICRO_C_RMI_MILLENIO_RAM_CONTROL2                           0x000348b8       
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0                  0x000348a4       
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0                   0x000348a8       
#define PATT_GEN_COM_PATT_GEN_SEQ_0                                 0x00034480       
#define PATT_GEN_COM_PATT_GEN_SEQ_1                                 0x00034484       
#define PATT_GEN_COM_PATT_GEN_SEQ_10                                0x000344a8       
#define PATT_GEN_COM_PATT_GEN_SEQ_11                                0x000344ac       
#define PATT_GEN_COM_PATT_GEN_SEQ_12                                0x000344b0       
#define PATT_GEN_COM_PATT_GEN_SEQ_13                                0x000344b4       
#define PATT_GEN_COM_PATT_GEN_SEQ_14                                0x000344b8       
#define PATT_GEN_COM_PATT_GEN_SEQ_2                                 0x00034488       
#define PATT_GEN_COM_PATT_GEN_SEQ_3                                 0x0003448c       
#define PATT_GEN_COM_PATT_GEN_SEQ_4                                 0x00034490       
#define PATT_GEN_COM_PATT_GEN_SEQ_5                                 0x00034494       
#define PATT_GEN_COM_PATT_GEN_SEQ_6                                 0x00034498       
#define PATT_GEN_COM_PATT_GEN_SEQ_7                                 0x0003449c       
#define PATT_GEN_COM_PATT_GEN_SEQ_8                                 0x000344a0       
#define PATT_GEN_COM_PATT_GEN_SEQ_9                                 0x000344a4       
#define PLL_CAL_COM_MILLENIO_CTL_STATUS_0                           0x00034520       
/****************************************************************************
* blackhawk_millenio_lane_amba 
***************************************************************************/
#define AMS_RX_MILLENIO_RX_CONTROL_6                                0x00034318       
#define TLB_RX_MILLENIO_DIG_LPBK_CONFIG                             0x00034588       
#define TLB_RX_MILLENIO_PRBS_CHK_CONFIG                             0x00034584       
#define TLB_RX_MILLENIO_PRBS_CHK_ERR_CNT_LSB_STATUS                 0x000345ac       
#define TLB_RX_MILLENIO_PRBS_CHK_ERR_CNT_MSB_STATUS                 0x000345a8       
#define TLB_RX_MILLENIO_PRBS_CHK_LOCK_STATUS                        0x000345a4       
#define TLB_RX_MILLENIO_TLB_RX_MISC_CONFIG                          0x0003458c       
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG                             0x000345c0       
#define TLB_TX_MILLENIO_PRBS_GEN_CONFIG                             0x000345c4       
#define TLB_TX_MILLENIO_RMT_LPBK_CONFIG                             0x000345c8       
#define TLB_TX_MILLENIO_TLB_TX_MISC_CONFIG                          0x000345cc       
#define TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0                        0x000345d4       
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL0                          0x000344cc       
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL1                          0x000344d0       
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL2                          0x000344d4       
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL3                          0x000344d8       
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL4                          0x000344dc       
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL5                          0x000344e0       
#define TX_PI_MILLENIO_TX_PI_CONTROL_0                              0x00034280       
#define TX_PI_MILLENIO_TX_PI_CONTROL_1                              0x00034284       
/****************************************************************************
* top_pam_amba 
***************************************************************************/
#define ADC_CAL_ADC_CAL_CTRL_REG                                    0x00001400
#define ADC_CAL_ADC_CAL_STAT_REG                                    0x00001410       
#define ADC_CAL_ADC_NEG_EXCEED_STAT_0_REG                           0x00001450       
#define ADC_CAL_ADC_NEG_EXCEED_STAT_1_REG                           0x00001454       
#define ADC_CAL_ADC_NEG_EXCEED_STAT_2_REG                           0x00001458       
#define ADC_CAL_ADC_POS_EXCEED_STAT_0_REG                           0x00001444       
#define ADC_CAL_ADC_POS_EXCEED_STAT_1_REG                           0x00001448       
#define ADC_CAL_ADC_POS_EXCEED_STAT_2_REG                           0x0000144c       
#define ADC_CAL_ADC_STAT_0_REG                                      0x00001414
#define AMS_TX_PAM_TX_CONTROL_2                                     0x00003408       
#define ANA_PLL_ANA_PLL_CTRL_13                                     0x00002c34       
#define ANA_PLL_ANA_PLL_CTRL_17                                     0x00002c44       
#define ANA_PLL_ANA_PLL_CTRL_18                                     0x00002c48       
#define ANA_PLL_ANA_PLL_CTRL_3                                      0x00002c0c       
#define ANA_PLL_ANA_PLL_CTRL_4                                      0x00002c10       
#define ANA_PLL_ANA_PLL_CTRL_5                                      0x00002c14       
#define ANA_PLL_ANA_PLL_CTRL_9                                      0x00002c24       
#define ANA_RX_ANA_RX_CTRL_10                                       0x00002828       
#define ANA_RX_ANA_RX_CTRL_1                                        0x00002804       
#define ANA_RX_ANA_RX_CTRL_3                                        0x0000280c       
#define ANA_RX_ANA_RX_CTRL_4                                        0x00002810       
#define ANA_RX_ANA_RX_CTRL_MISC_0                                   0x00002840       
#define ANA_RX_ANA_RX_CTRL_MISC_1                                   0x00002844       
#define CAPMEM_CM_CFG                                               0x00001384       
#define CAPMEM_CM_CTRL                                              0x00001380       
#define CAPMEM_CM_DATA                                              0x00001340       
#define CDR_MD_CDR_PMD_CONTROL1_REG                                 0x00000c00       
#define CDR_MD_CDR_PMD_CONTROL2_REG                                 0x00000c04       
#define CDR_MD_CDR_PMD_INTEG_CONTROL2_REG                           0x00000c18       
#define CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG                          0x00000c28       
#define CDR_MD_CDR_PMD_PH_DET_CONTROL2_REG                          0x00000c2c       
#define CDR_MD_CDR_PMD_PH_DET_DBG1_REG                              0x00000c5c       
#define CDR_MD_CDR_PMD_PI_CONTROL1_REG                              0x00000c48       
#define CDR_MD_CDR_PMD_PI_STAT1_REG                                 0x00000cf0       
#define CDR_MD_CDR_PMD_PI_STAT2_REG                                 0x00000cf4       
#define CDR_MD_CDR_PMD_PI_STAT3_REG                                 0x00000cf8       
#define CDR_MD_CDR_PMD_PI_STAT4_REG                                 0x00000cfc       
#define CDR_MD_CDR_PMD_PI_STAT5_REG                                 0x00000d00       
#define CDR_MD_CDR_PMD_SKEW_CONTROL14_REG                           0x00000d38       
#define CDR_MD_CDR_PMD_SKEW_STAT1_REG                               0x00000d40       
#define CDR_MD_CDR_PMD_SKEW_STAT2_REG                               0x00000d44       
#define CDR_MD_CDR_PMD_SKEW_STAT3_REG                               0x00000d48       
#define CDR_MD_CDR_PMD_SKEW_STAT4_REG                               0x00000d4c       
#define CDR_MD_CDR_PMD_STAT11_REG                                   0x00000ca8       
#define CDR_MD_CDR_PMD_STAT12_REG                                   0x00000cac       
#define CDR_MD_CDR_PMD_STAT13_REG                                   0x00000cb0       
#define CDR_MD_CDR_PMD_STAT14_REG                                   0x00000cb4       
#define CDR_MD_CDR_PMD_STAT15_REG                                   0x00000cb8       
#define CDR_MD_CDR_PMD_STAT16_REG                                   0x00000cbc       
#define CDR_MD_CDR_PMD_STAT17_REG                                   0x00000cc0       
#define CDR_MD_CDR_PMD_STAT18_REG                                   0x00000cc4       
#define CDR_MD_CDR_PMD_STAT19_REG                                   0x00000cc8       
#define CDR_MD_CDR_PMD_STAT1_REG                                    0x00000c80       
#define CDR_MD_CDR_PMD_STAT20_REG                                   0x00000ccc       
#define CDR_MD_CDR_PMD_STAT21_REG                                   0x00000cd0       
#define CDR_MD_CDR_PMD_STAT22_REG                                   0x00000cd4       
#define CDR_MD_CDR_PMD_STAT23_REG                                   0x00000cd8       
#define CDR_MD_CDR_PMD_STAT24_REG                                   0x00000cdc       
#define CDR_MD_CDR_PMD_STAT25_REG                                   0x00000ce0       
#define CDR_MD_CDR_PMD_STAT26_REG                                   0x00000ce4       
#define CDR_MD_CDR_PMD_STAT27_REG                                   0x00000ce8       
#define CDR_MD_CDR_PMD_STAT28_REG                                   0x00000cec       
#define CDR_MD_CDR_PMD_STAT2_REG                                    0x00000c84       
#define CDR_MD_CDR_PMD_STAT5_REG                                    0x00000c90   
#define CL73_USERB0_CL73_USTAT1S                                    0x00020df0       
#define CL73_USERB1_CL73_SOFTAN_0                                   0x00021170       
#define CL73_USERB1_CL73_SOFTAN_2                                   0x00021178       
#define CL73_USERB2_CL73_MISC_1                                     0x00021184       
#define CL73_USERB2_CL73_MISC_3                                     0x0002118c       
#define CL73_USERB2_CL73_MISC_4                                     0x00021190       
#define CL73_USERB2_CL73_MISC_5                                     0x00021194       
#define CL73_USERB2_CL73_MISC_6                                     0x00021198
#define CL73_USERB2_CL73_MISC_7                                     0x0002119c
#define COMMON_PAM4_GLB_RESET_CONTROL                               0x0000200c       
#define COMMON_PAM4_GP_REG_0                                        0x00002180       
#define COMMON_PAM4_GP_REG_10                                       0x000021a8       
#define COMMON_PAM4_GP_REG_11                                       0x000021ac       
#define COMMON_PAM4_GP_REG_12                                       0x000021b0       
#define COMMON_PAM4_GP_REG_13                                       0x000021b4       
#define COMMON_PAM4_GP_REG_14                                       0x000021b8       
#define COMMON_PAM4_GP_REG_15                                       0x000021bc       
#define COMMON_PAM4_GP_REG_16                                       0x000021c0       
#define COMMON_PAM4_GP_REG_17                                       0x000021c4       
#define COMMON_PAM4_GP_REG_18                                       0x000021c8       
#define COMMON_PAM4_GP_REG_19                                       0x000021cc       
#define COMMON_PAM4_GP_REG_1                                        0x00002184       
#define COMMON_PAM4_GP_REG_2                                        0x00002188       
#define COMMON_PAM4_GP_REG_3                                        0x0000218c       
#define COMMON_PAM4_GP_REG_4                                        0x00002190       
#define COMMON_PAM4_GP_REG_5                                        0x00002194       
#define COMMON_PAM4_GP_REG_6                                        0x00002198       
#define COMMON_PAM4_GP_REG_7                                        0x0000219c       
#define COMMON_PAM4_GP_REG_8                                        0x000021a0       
#define COMMON_PAM4_GP_REG_9                                        0x000021a4       
#define EQ_POST_EQ_POST_SWAP_CTL_CSR                                0x0000080c       
#define EQ_POST_NDFE_CSR_0                                          0x00000840       
#define EQ_POST_NDFE_LUT_0                                          0x00000874       
#define EQ_POST_NDFE_LUT_1                                          0x00000878       
#define EQ_POST_NDFE_LUT_2                                          0x0000087c       
#define EQ_EQ_CTRL_0                                                0x00000400       
#define EQ_EQ_CTRL_1                                                0x00000404       
#define EQ_EQ_MSE_CTRL_0                                            0x0000044c       
#define EQ_EQ_MSE_CTRL_1                                            0x00000450       
#define EQ_LMS_CTRL_0                                               0x00000420       
#define EQ_LMS_CTRL_2                                               0x00000428       
#define EQ_SLICE_SLICE_ESLICER_MSBTHRES_0                           0x000006d4       
#define EQ_SLICE_SLICE_ESLICER_MSBTHRES_1                           0x000006d8       
#define EQ_SLICE_SLICE_ESLICER_MSBTHRES_2                           0x000006dc       
#define EQ_SLICE_SLICE_ESLICER_MSBTHRES_3                           0x000006e0       
#define EQ_SLICE_SLICE_ESLICER_MSBTHRES_4                           0x000006e4       
#define EQ_SLICE_SLICE_LMS_CTRL_0                                   0x00000640       
#define EQ_SLICE_SLICE_LMS_STAT_0                                   0x0000065c       
#define EQ_SLICE_SLICE_LMS_STAT_13                                  0x00000628       
#define EQ_SLICE_SLICE_LMS_STAT_8                                   0x000006f4       
#define EQ_SLICE_SLICE_LMS_STAT_9                                   0x000006f8       
#define EQ_SLICE_SLICE_MSE_STAT_0                                   0x00000604       
#define EQ_SLICE_SLICE_MSE_STAT_1                                   0x00000608       
#define EQ_SLICE_SLICE_SLICER_SYM0_VAL                              0x0000069c       
#define EQ_SLICE_SLICE_SLICER_SYM1_VAL                              0x000006a0       
#define EQ_SLICE_SLICE_SLICER_SYM2_VAL                              0x000006a4       
#define EQ_SLICE_SLICE_SLICER_SYM3_VAL                              0x000006a8       
#define EQ_SLICE_SLICE_SLICER_SYM4_VAL                              0x000006ac       
#define EQ_SLICE_SLICE_SLICER_SYM5_VAL                              0x000006b0       
#define EQ_SLICE_SLICE_SLICER_SYM6_VAL                              0x000006b4       
#define EQ_SLICE_SLICE_SLICER_THRES_0                               0x00000680       
#define EQ_SLICE_SLICE_SLICER_THRES_1                               0x00000684       
#define EQ_SLICE_SLICE_SLICER_THRES_2                               0x00000688       
#define EQ_SLICE_SLICE_SLICER_THRES_3                               0x0000068c       
#define EQ_SLICE_SLICE_SLICER_THRES_4                               0x00000690       
#define EQ_SLICE_SLICE_SLICER_THRES_5                               0x00000694   
#define IEEE0_AN_BLK_AN_CONTROL_REGISTER                            0x00020000       
#define IEEE3_AN_BLK_BACKPLANE_ETHERNET_STATUS_REGISTER             0x000200c0       
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_CONTROL_REGISTER_150  0x00000258        
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151  0x0000025c         
#define LINKTRN_USER_RX_PAM_LINKTRNUR_STATUS0_REGISTER              0x0000360c       
#define NGEN_NGEN_CTRL                                              0x00001b00       
#define NGEN_NGEN_ERR_THRES_HI_LSB                                  0x00001bc4       
#define NGEN_NGEN_ERR_THRES_HI_MSB                                  0x00001bcc       
#define NGEN_NGEN_ERR_THRES_LO_LSB                                  0x00001bc0       
#define NGEN_NGEN_ERR_THRES_LO_MSB                                  0x00001bc8       
#define NGEN_NGEN_FRAME_LEN                                         0x00001b04       
#define NGEN_NGEN_MAX_ERROR_LSB                                     0x00001bd0       
#define NGEN_NGEN_MAX_ERROR_MSB                                     0x00001bd4       
#define NGEN_NGEN_MAX_FRAME_HI                                      0x00001b10       
#define NGEN_NGEN_MAX_FRAME_LO                                      0x00001b08       
#define NGEN_NGEN_MAX_FRAME_MD                                      0x00001b0c       
#define NGEN_NGEN_PRBS_GF2_SEED_HI                                  0x00001b1c       
#define NGEN_NGEN_PRBS_GF2_SEED_LO                                  0x00001b14       
#define NGEN_NGEN_PRBS_GF2_SEED_MD                                  0x00001b18       
#define NGEN_NGEN_START_CYC_LSB                                     0x00001bd8       
#define NGEN_NGEN_START_CYC_MSB                                     0x00001bdc       
#define NGEN_NGEN_STAT                                              0x00001b20       
#define NGEN_NGEN_TOT_BIT0S_INJ_HI                                  0x00001b2c       
#define NGEN_NGEN_TOT_BIT0S_INJ_LO                                  0x00001b24       
#define NGEN_NGEN_TOT_BIT0S_INJ_MD                                  0x00001b28       
#define NGEN_NGEN_TOT_BIT1S_INJ_HI                                  0x00001b38       
#define NGEN_NGEN_TOT_BIT1S_INJ_LO                                  0x00001b30       
#define NGEN_NGEN_TOT_BIT1S_INJ_MD                                  0x00001b34       
#define NGEN_NGEN_TOT_FRAMES_INJ_HI                                 0x00001b44       
#define NGEN_NGEN_TOT_FRAMES_INJ_LO                                 0x00001b3c       
#define NGEN_NGEN_TOT_FRAMES_INJ_MD                                 0x00001b40       
#define PFEC_PFEC_CONF_CTRL_1_REG                                   0x00001c04       
#define PFEC_PFEC_CONF_CTRL_2_REG                                   0x00001c08       
#define PFEC_PFEC_CONF_CTRL_3_REG                                   0x00001c0c       
#define PFEC_PFEC_CONF_CTRL_4_REG                                   0x00001c10       
#define PFEC_PFEC_CONF_CTRL_5_REG                                   0x00001c14       
#define PFEC_PFEC_GBOX_CTRL_REG                                     0x00001c24       
#define PFEC_PFEC_GBOX_STAT_REG                                     0x00001c28       
#define PFEC_PFEC_STAT_REG                                          0x00001c20       
#define PFEC_PFEC_TOP_CTRL_REG                                      0x00001c00       
#define PFEC_TOT_BITS_CORR_HI_REG                                   0x00001d88       
#define PFEC_TOT_BITS_CORR_LO_REG                                   0x00001d80       
#define PFEC_TOT_BITS_CORR_MD_REG                                   0x00001d84       
#define PFEC_TOT_BITS_EVN_HI_REG                                    0x00001da0       
#define PFEC_TOT_BITS_EVN_LO_REG                                    0x00001d98       
#define PFEC_TOT_BITS_EVN_MD_REG                                    0x00001d9c       
#define PFEC_TOT_BITS_ODD_HI_REG                                    0x00001dac       
#define PFEC_TOT_BITS_ODD_LO_REG                                    0x00001da4       
#define PFEC_TOT_BITS_ODD_MD_REG                                    0x00001da8       
#define PFEC_TOT_BITS_UNCORR_HI_REG                                 0x00001d94       
#define PFEC_TOT_BITS_UNCORR_LO_REG                                 0x00001d8c       
#define PFEC_TOT_BITS_UNCORR_MD_REG                                 0x00001d90       
#define PFEC_TOT_FRAMES_0ERR_HI_REG                                 0x00001c78       
#define PFEC_TOT_FRAMES_0ERR_LO_REG                                 0x00001c70       
#define PFEC_TOT_FRAMES_0ERR_MD_REG                                 0x00001c74       
#define PFEC_TOT_FRAMES_10ERR_HI_REG                                0x00001cf8       
#define PFEC_TOT_FRAMES_10ERR_LO_REG                                0x00001cf0       
#define PFEC_TOT_FRAMES_10ERR_MD_REG                                0x00001cf4       
#define PFEC_TOT_FRAMES_11ERR_HI_REG                                0x00001d08       
#define PFEC_TOT_FRAMES_11ERR_LO_REG                                0x00001d00       
#define PFEC_TOT_FRAMES_11ERR_MD_REG                                0x00001d04       
#define PFEC_TOT_FRAMES_12ERR_HI_REG                                0x00001d14       
#define PFEC_TOT_FRAMES_12ERR_LO_REG                                0x00001d0c       
#define PFEC_TOT_FRAMES_12ERR_MD_REG                                0x00001d10       
#define PFEC_TOT_FRAMES_13ERR_HI_REG                                0x00001d20       
#define PFEC_TOT_FRAMES_13ERR_LO_REG                                0x00001d18       
#define PFEC_TOT_FRAMES_13ERR_MD_REG                                0x00001d1c       
#define PFEC_TOT_FRAMES_14ERR_HI_REG                                0x00001d2c       
#define PFEC_TOT_FRAMES_14ERR_LO_REG                                0x00001d24       
#define PFEC_TOT_FRAMES_14ERR_MD_REG                                0x00001d28       
#define PFEC_TOT_FRAMES_15ERR_HI_REG                                0x00001d38       
#define PFEC_TOT_FRAMES_15ERR_LO_REG                                0x00001d30       
#define PFEC_TOT_FRAMES_15ERR_MD_REG                                0x00001d34       
#define PFEC_TOT_FRAMES_16TO19ERR_HI_REG                            0x00001d48       
#define PFEC_TOT_FRAMES_16TO19ERR_LO_REG                            0x00001d40       
#define PFEC_TOT_FRAMES_16TO19ERR_MD_REG                            0x00001d44       
#define PFEC_TOT_FRAMES_1ERR_HI_REG                                 0x00001c88       
#define PFEC_TOT_FRAMES_1ERR_LO_REG                                 0x00001c80       
#define PFEC_TOT_FRAMES_1ERR_MD_REG                                 0x00001c84       
#define PFEC_TOT_FRAMES_20TO23ERR_HI_REG                            0x00001d54       
#define PFEC_TOT_FRAMES_20TO23ERR_LO_REG                            0x00001d4c       
#define PFEC_TOT_FRAMES_20TO23ERR_MD_REG                            0x00001d50       
#define PFEC_TOT_FRAMES_24TO27ERR_HI_REG                            0x00001d60       
#define PFEC_TOT_FRAMES_24TO27ERR_LO_REG                            0x00001d58       
#define PFEC_TOT_FRAMES_24TO27ERR_MD_REG                            0x00001d5c       
#define PFEC_TOT_FRAMES_28TO31ERR_HI_REG                            0x00001d6c       
#define PFEC_TOT_FRAMES_28TO31ERR_LO_REG                            0x00001d64       
#define PFEC_TOT_FRAMES_28TO31ERR_MD_REG                            0x00001d68       
#define PFEC_TOT_FRAMES_2ERR_HI_REG                                 0x00001c94       
#define PFEC_TOT_FRAMES_2ERR_LO_REG                                 0x00001c8c       
#define PFEC_TOT_FRAMES_2ERR_MD_REG                                 0x00001c90       
#define PFEC_TOT_FRAMES_3ERR_HI_REG                                 0x00001ca0       
#define PFEC_TOT_FRAMES_3ERR_LO_REG                                 0x00001c98       
#define PFEC_TOT_FRAMES_3ERR_MD_REG                                 0x00001c9c       
#define PFEC_TOT_FRAMES_4ERR_HI_REG                                 0x00001cac       
#define PFEC_TOT_FRAMES_4ERR_LO_REG                                 0x00001ca4       
#define PFEC_TOT_FRAMES_4ERR_MD_REG                                 0x00001ca8       
#define PFEC_TOT_FRAMES_5ERR_HI_REG                                 0x00001cb8       
#define PFEC_TOT_FRAMES_5ERR_LO_REG                                 0x00001cb0       
#define PFEC_TOT_FRAMES_5ERR_MD_REG                                 0x00001cb4       
#define PFEC_TOT_FRAMES_6ERR_HI_REG                                 0x00001cc8       
#define PFEC_TOT_FRAMES_6ERR_LO_REG                                 0x00001cc0       
#define PFEC_TOT_FRAMES_6ERR_MD_REG                                 0x00001cc4       
#define PFEC_TOT_FRAMES_7ERR_HI_REG                                 0x00001cd4       
#define PFEC_TOT_FRAMES_7ERR_LO_REG                                 0x00001ccc       
#define PFEC_TOT_FRAMES_7ERR_MD_REG                                 0x00001cd0       
#define PFEC_TOT_FRAMES_8ERR_HI_REG                                 0x00001ce0       
#define PFEC_TOT_FRAMES_8ERR_LO_REG                                 0x00001cd8       
#define PFEC_TOT_FRAMES_8ERR_MD_REG                                 0x00001cdc       
#define PFEC_TOT_FRAMES_9ERR_HI_REG                                 0x00001cec       
#define PFEC_TOT_FRAMES_9ERR_LO_REG                                 0x00001ce4       
#define PFEC_TOT_FRAMES_9ERR_MD_REG                                 0x00001ce8       
#define PFEC_TOT_FRAMES_CORR_HI_REG                                 0x00001c54       
#define PFEC_TOT_FRAMES_CORR_LO_REG                                 0x00001c4c       
#define PFEC_TOT_FRAMES_CORR_MD_REG                                 0x00001c50       
#define PFEC_TOT_FRAMES_EGT32ERR_HI_REG                             0x00001d78       
#define PFEC_TOT_FRAMES_EGT32ERR_LO_REG                             0x00001d70       
#define PFEC_TOT_FRAMES_EGT32ERR_MD_REG                             0x00001d74       
#define PFEC_TOT_FRAMES_RCV_HI_REG                                  0x00001c48       
#define PFEC_TOT_FRAMES_RCV_LO_REG                                  0x00001c40       
#define PFEC_TOT_FRAMES_RCV_MD_REG                                  0x00001c44       
#define PFEC_TOT_FRAMES_UNCORR_HI_REG                               0x00001c60       
#define PFEC_TOT_FRAMES_UNCORR_LO_REG                               0x00001c58       
#define PFEC_TOT_FRAMES_UNCORR_MD_REG                               0x00001c5c       
#define PFEC_TOT_SYMBOLS_CORR_HI_REG                                0x00001c6c       
#define PFEC_TOT_SYMBOLS_CORR_LO_REG                                0x00001c64       
#define PFEC_TOT_SYMBOLS_CORR_MD_REG                                0x00001c68
#define RX_ADC_POSTPROCESS_10                                       0x000010e8       
#define RX_ADC_POSTPROCESS_19                                       0x0000110c       
#define RX_ADC_POSTPROCESS_7                                        0x000010dc       
#define RX_ADC_POSTPROCESS_8                                        0x000010e0       
#define RX_ADC_POSTPROCESS_9                                        0x000010e4       
#define RX_ADC_POSTPROCESS_STAT_17                                  0x00001180       
#define RX_ADC_POSTPROCESS_STAT_1                                   0x00001140       
#define RX_ADC_POSTPROCESS_STAT_33                                  0x000011c0       
#define RX_ADC_POSTPROCESS_STAT_41                                  0x000011e0       
#define RX_CLIP_DET_CTRL_0                                          0x00001320       
#define RX_CLIP_DET_CTRL_1                                          0x00001324       
#define RX_CLIP_DET_STAT_0                                          0x00001328       
#define RX_CLIP_DET_STAT_1                                          0x0000132c       
#define RX_CLIP_DET_STAT_2                                          0x00001330       
#define RX_LOS_CTRL_0                                               0x00001080       
#define RX_PGAC_CTRL_0                                              0x00001200       
#define RX_PGAC_CTRL_5                                              0x00001214       
#define RX_PGAC_STAT_0                                              0x00001220       
#define RX_PAM_RX_PMON_CHK_CSR0                                     0x000012d0       
#define RX_PAM_RX_PMON_CHK_CSR1                                     0x000012d4       
#define RX_PAM_RX_PMON_CHK_CSR2                                     0x000012d8       
#define RX_PAM_RX_PMON_CHK_CSR3                                     0x000012dc       
#define RX_PAM_RX_PMON_CHK_CSR4                                     0x000012e0       
#define RX_PAM_RX_PMON_CHK_CSR5                                     0x000012e4       
#define RX_PAM_RX_PMON_CHK_CSR6                                     0x000012e8       
#define RX_PAM_RX_PMON_CHK_CSR7                                     0x000012ec       
#define RX_PAM_RX__PMON_CSR0                                        0x000012c0       
#define RX_PAM_RX__PMON_CSR1                                        0x000012c4       
#define RX_PAM_RX__PMON_CSR2                                        0x000012c8       
#define RX_PAM_RX__PMON_CSR3                                        0x000012cc       
#define RX_RX_CLOCK_CONTROL_2                                       0x00001004       
#define RX_RX_CLOCK_CONTROL                                         0x00001000       
#define RX_RX_CONFIG_REGISTER                                       0x00001038       
#define RX_RX_GENERAL_PURPOSE_1                                     0x00001024       
#define RX_RX_GENERAL_PURPOSE_2                                     0x00001028       
#define RX_RX_GENERAL_PURPOSE_3                                     0x0000102c       
#define RX_RX_GENERAL_PURPOSE_4                                     0x00001030       
#define RX_RX_GENERAL_PURPOSE_5                                     0x00001034       
#define RX_RX_RESET_CONTROL_1                                       0x00001018       
#define RX_RX_RESET_CONTROL_2                                       0x0000101c       
#define TLB_TX_PAM_PATT_GEN_CONFIG                                  0x000035c0       
#define TLB_TX_PAM_PRBS_GEN_CONFIG                                  0x000035c4       
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG                               0x000035cc       
#define TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0                             0x000035d4       
#define TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL  0x00003448       
#define TX_FED_PAM_TXFIR_MISC_CONTROL0                              0x000034c4       
#define TX_FED_PAM_TXFIR_MISC_STATUS0                               0x000034c8       
#define TX_FED_PAM_TXFIR_TAP_CONTROL0                               0x000034cc       
#define TX_FED_PAM_TXFIR_TAP_CONTROL10                              0x000034f4       
#define TX_FED_PAM_TXFIR_TAP_CONTROL11                              0x000034f8       
#define TX_FED_PAM_TXFIR_TAP_CONTROL1                               0x000034d0       
#define TX_FED_PAM_TXFIR_TAP_CONTROL2                               0x000034d4       
#define TX_FED_PAM_TXFIR_TAP_CONTROL3                               0x000034d8       
#define TX_FED_PAM_TXFIR_TAP_CONTROL4                               0x000034dc       
#define TX_FED_PAM_TXFIR_TAP_CONTROL5                               0x000034e0       
#define TX_FED_PAM_TXFIR_TAP_CONTROL6                               0x000034e4       
#define TX_FED_PAM_TXFIR_TAP_CONTROL7                               0x000034e8       
#define TX_FED_PAM_TXFIR_TAP_CONTROL8                               0x000034ec       
#define TX_FED_PAM_TXFIR_TAP_CONTROL9                               0x000034f0       
#define TX_PI_PAM_TX_PI_CONTROL_0                                   0x00003680       
#define TX_PI_PAM_TX_PI_CONTROL_1                                   0x00003684       
#define TX_PI_PAM_TX_PI_CONTROL_5                                   0x00003694       
#define TX_PI_PAM_TX_PI_STATUS_2                                    0x000036a8       
#define TX_BH_CTRL_10                                               0x000018a4       
#define TX_BH_CTRL_11                                               0x000018a8       
#define TX_BH_CTRL_12                                               0x000018ac       
#define TX_BH_CTRL_13                                               0x000018b0       
#define TX_BH_CTRL_14                                               0x000018b4       
#define TX_BH_CTRL_15                                               0x000018b8       
#define TX_BH_CTRL_16                                               0x000018bc       
#define TX_BH_CTRL_17                                               0x000018c0       
#define TX_BH_CTRL_18                                               0x000018c4       
#define TX_BH_CTRL_19                                               0x000018c8       
#define TX_BH_CTRL_1                                                0x00001880       
#define TX_BH_CTRL_20                                               0x000018cc       
#define TX_BH_CTRL_21                                               0x000018d0       
#define TX_BH_CTRL_22                                               0x000018d4       
#define TX_BH_CTRL_2                                                0x00001884       
#define TX_BH_CTRL_3                                                0x00001888       
#define TX_BH_CTRL_4                                                0x0000188c       
#define TX_BH_CTRL_5                                                0x00001890       
#define TX_BH_CTRL_6                                                0x00001894       
#define TX_BH_CTRL_7                                                0x00001898       
#define TX_BH_CTRL_8                                                0x0000189c       
#define TX_BH_CTRL_9                                                0x000018a0       
#define TX_BH_STAT_1                                                0x000018d8       
#define TX_FIR_CONFIG1                                              0x00001828       
#define TX_FIR_CONFIG2                                              0x0000182c       
#define TX_GLPBK_FIFO_CTRL                                          0x00001820       
#define TX_TX_CLOCK_CONTROL                                         0x00001800       
#define TX_TX_CONFIG_CONTROL                                        0x0000180c       
#define TX_TX_RESET_CONTROL                                         0x00001808       
#define TXCOM_CKRST_CTRL_PAM_TXCOM_LANE_CLK_RESET_N_POWERDOWN_CONTROL  0x00003484        
#define TXCOM_CKRST_CTRL_PAM_TXCOM_UC_ACK_LANE_CONTROL              0x00003494       
/****************************************************************************
* core_wrapper_chan_amba 
***************************************************************************/
#define CORE_WRAPPER_RX_PMON_CL94_CSR_1                             0x00000098
#define CORE_WRAPPER_RX_RX_PMON_CHK_CSR7                            0x000000ec
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER                  0x00000000       
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER                  0x00000004       
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0                              0x00000040       
#define CORE_WRAPPER_TX_PGEN_CL94_CSR1                              0x00000044       
#define CORE_WRAPPER_TX_PGEN_CL94_CSR2                              0x00000048       
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER                  0x00000050       
#define AM_LOCK_DESKEW_AM_DEBUG0_REG                                0x00000040       
/****************************************************************************
* kp4_kr4_fec_dec_amba 
***************************************************************************/
#define KP4_KR4_FEC_DEC_IEEE_FEC_CORRECTED_CW_COUNTER_HI_SP         0x0000002c       
#define KP4_KR4_FEC_DEC_IEEE_FEC_CORRECTED_CW_COUNTER_LO_SP         0x00000028       
#define KP4_KR4_FEC_DEC_IEEE_FEC_LANE_MAPPING                       0x00000020       
#define KP4_KR4_FEC_DEC_IEEE_FEC_SYMBOL_ERROR_COUNTER_HI_FLN0_SP    0x00000134       
#define KP4_KR4_FEC_DEC_IEEE_FEC_SYMBOL_ERROR_COUNTER_HI_FLN1_SP    0x0000013c       
#define KP4_KR4_FEC_DEC_IEEE_FEC_SYMBOL_ERROR_COUNTER_LO_FLN0_SP    0x00000130       
#define KP4_KR4_FEC_DEC_IEEE_FEC_SYMBOL_ERROR_COUNTER_LO_FLN1_SP    0x00000138       
#define KP4_KR4_FEC_DEC_IEEE_FEC_UNCORRECTED_CW_COUNTER_HI_SP       0x00000034       
#define KP4_KR4_FEC_DEC_IEEE_FEC_UNCORRECTED_CW_COUNTER_LO_SP       0x00000030       
#define KP4_KR4_FEC_DEC_IEEE_KP4_DEC_CTRL                           0x00000018       
#define KP4_KR4_FEC_DEC_IEEE_KP4_STAT_CTRL                          0x0000001c       
#define KP4_KR4_FEC_DEC_KP4_DEC_BURST_CAL_CTRL                      0x00000180       
#define KP4_KR4_FEC_DEC_KP4_DEC_BURST_CAL_STAT                      0x000001c0       
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL                                0x00000004       
#define KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1                      0x00000140       
#define KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_2                      0x00000144       
#define KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_0_RT                      0x00000148       
#define KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_1_RT                      0x0000014c       
#define KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_2_RT                      0x00000150       
#define KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_3_RT                      0x00000154       
#define KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_A_4_RT                      0x00000158       
#define KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_0_RT                      0x0000015c       
#define KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_1_RT                      0x00000160       
#define KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_2_RT                      0x00000164       
#define KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_3_RT                      0x00000168       
#define KP4_KR4_FEC_DEC_MD_ERR_INJ_MASK_B_4_RT                      0x0000016c       
#define KP4_KR4_FEC_DEC_MD_TOT_BIT0S_CORR_HI_RT                     0x0000006c       
#define KP4_KR4_FEC_DEC_MD_TOT_BIT0S_CORR_LO_RT                     0x00000064       
#define KP4_KR4_FEC_DEC_MD_TOT_BIT0S_CORR_MD_RT                     0x00000068       
#define KP4_KR4_FEC_DEC_MD_TOT_BIT1S_CORR_HI_RT                     0x00000060       
#define KP4_KR4_FEC_DEC_MD_TOT_BIT1S_CORR_LO_RT                     0x00000058       
#define KP4_KR4_FEC_DEC_MD_TOT_BIT1S_CORR_MD_RT                     0x0000005c       
#define KP4_KR4_FEC_DEC_MD_TOT_FRAMES_0ERR_HI_RT                    0x00000078       
#define KP4_KR4_FEC_DEC_MD_TOT_FRAMES_0ERR_LO_RT                    0x00000070       
#define KP4_KR4_FEC_DEC_MD_TOT_FRAMES_0ERR_MD_RT                    0x00000074       
#define KP4_KR4_FEC_DEC_MD_TOT_FRAMES_RCV_HI_RT                     0x00000048       
#define KP4_KR4_FEC_DEC_MD_TOT_FRAMES_RCV_LO_RT                     0x00000040       
#define KP4_KR4_FEC_DEC_MD_TOT_FRAMES_RCV_MD_RT                     0x00000044       
#define KP4_KR4_FEC_DEC_MD_TOT_FRAMES_UNCORR_HI_RT                  0x00000054       
#define KP4_KR4_FEC_DEC_MD_TOT_FRAMES_UNCORR_LO_RT                  0x0000004c       
#define KP4_KR4_FEC_DEC_MD_TOT_FRAMES_UNCORR_MD_RT                  0x00000050       
/****************************************************************************
* fec_dec_top_amba 
***************************************************************************/
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG                         0x00000120       
#define FEC_DEC_TOP_CFG_OVR_ENABLE_REG                              0x000000c0       
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG                      0x0000011c       
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG                        0x00000118       
#define FEC_DEC_TOP_FECDEC_CFG_REG                                  0x00000138       
#define FEC_DEC_TOP_FHDLR_STATUS_3_REG                              0x00000210       
#define FEC_DEC_TOP_IEEE_200G_PCS_ALIGNMENT_STATUS_1_REG            0x00000140       
#define FEC_DEC_TOP_IEEE_200G_PCS_ALIGNMENT_STATUS_3_REG            0x00000144       
#define FEC_DEC_TOP_IEEE_200G_PCS_FEC_CONTROL_REG                   0x00000168       
#define FEC_DEC_TOP_IEEE_200G_PCS_FEC_STATUS_REG                    0x0000016c       
#define FEC_DEC_TOP_IEEE_200G_PCS_LANE_0_MAPPING_REG                0x00000148       
#define FEC_DEC_TOP_IEEE_200G_PCS_LANE_1_MAPPING_REG                0x0000014c       
#define FEC_DEC_TOP_IEEE_200G_PCS_LANE_2_MAPPING_REG                0x00000150       
#define FEC_DEC_TOP_IEEE_200G_PCS_LANE_3_MAPPING_REG                0x00000154       
#define FEC_DEC_TOP_IEEE_200G_PCS_LANE_4_MAPPING_REG                0x00000158       
#define FEC_DEC_TOP_IEEE_200G_PCS_LANE_5_MAPPING_REG                0x0000015c       
#define FEC_DEC_TOP_IEEE_200G_PCS_LANE_6_MAPPING_REG                0x00000160       
#define FEC_DEC_TOP_IEEE_200G_PCS_LANE_7_MAPPING_REG                0x00000164       
#define FEC_DEC_TOP_IGBOX_0_STATUS_REG                              0x00000004       
#define FEC_DEC_TOP_IGBOX_1_STATUS_REG                              0x00000014       
#define FEC_DEC_TOP_IGBOX_2_STATUS_REG                              0x00000024       
#define FEC_DEC_TOP_IGBOX_2LN_0_STATUS_REG                          0x000000a8       
#define FEC_DEC_TOP_IGBOX_2LN_1_STATUS_REG                          0x000000ac       
#define FEC_DEC_TOP_IGBOX_2LN_2_STATUS_REG                          0x000000b0       
#define FEC_DEC_TOP_IGBOX_2LN_3_STATUS_REG                          0x000000b4       
#define FEC_DEC_TOP_IGBOX_3_STATUS_REG                              0x00000034       
#define FEC_DEC_TOP_IGBOX_4_STATUS_REG                              0x00000044       
#define FEC_DEC_TOP_IGBOX_4LN_1_STATUS_REG                          0x000000a4       
#define FEC_DEC_TOP_IGBOX_4LN_STATUS_REG                            0x000000a0       
#define FEC_DEC_TOP_IGBOX_8LN_STATUS_REG                            0x0000009c       
#define FEC_DEC_TOP_KP4_RX_PRBS_MODE_REG                            0x0000027c       
#define FEC_DEC_TOP_PMON_CHK_CSR0_A_CH0_REG                         0x00000290       
#define FEC_DEC_TOP_PMON_CHK_CSR0_A_CH1_REG                         0x000002d0       
#define FEC_DEC_TOP_PMON_CHK_CSR0_B_CH0_REG                         0x00000310       
#define FEC_DEC_TOP_PMON_CHK_CSR0_B_CH1_REG                         0x00000350       
#define FEC_DEC_TOP_PMON_CHK_CSR1_A_CH0_REG                         0x00000294       
#define FEC_DEC_TOP_PMON_CHK_CSR1_A_CH1_REG                         0x000002d4       
#define FEC_DEC_TOP_PMON_CHK_CSR1_B_CH0_REG                         0x00000314       
#define FEC_DEC_TOP_PMON_CHK_CSR1_B_CH1_REG                         0x00000354       
#define FEC_DEC_TOP_PMON_CHK_CSR2_A_CH0_REG                         0x00000298       
#define FEC_DEC_TOP_PMON_CHK_CSR2_A_CH1_REG                         0x000002d8       
#define FEC_DEC_TOP_PMON_CHK_CSR2_B_CH0_REG                         0x00000318       
#define FEC_DEC_TOP_PMON_CHK_CSR2_B_CH1_REG                         0x00000358       
#define FEC_DEC_TOP_PMON_CHK_CSR3_A_CH0_REG                         0x0000029c       
#define FEC_DEC_TOP_PMON_CHK_CSR3_A_CH1_REG                         0x000002dc       
#define FEC_DEC_TOP_PMON_CHK_CSR3_B_CH0_REG                         0x0000031c       
#define FEC_DEC_TOP_PMON_CHK_CSR3_B_CH1_REG                         0x0000035c       
#define FEC_DEC_TOP_PMON_CHK_CSR4_A_CH0_REG                         0x000002a0       
#define FEC_DEC_TOP_PMON_CHK_CSR4_A_CH1_REG                         0x000002e0       
#define FEC_DEC_TOP_PMON_CHK_CSR4_B_CH0_REG                         0x00000320       
#define FEC_DEC_TOP_PMON_CHK_CSR4_B_CH1_REG                         0x00000360       
#define FEC_DEC_TOP_PMON_CHK_CSR5_A_CH0_REG                         0x000002a4       
#define FEC_DEC_TOP_PMON_CHK_CSR5_A_CH1_REG                         0x000002e4       
#define FEC_DEC_TOP_PMON_CHK_CSR5_B_CH0_REG                         0x00000324       
#define FEC_DEC_TOP_PMON_CHK_CSR5_B_CH1_REG                         0x00000364       
#define FEC_DEC_TOP_PMON_CHK_CSR6_A_CH0_REG                         0x000002a8       
#define FEC_DEC_TOP_PMON_CHK_CSR6_A_CH1_REG                         0x000002e8       
#define FEC_DEC_TOP_PMON_CHK_CSR6_B_CH0_REG                         0x00000328       
#define FEC_DEC_TOP_PMON_CHK_CSR6_B_CH1_REG                         0x00000368       
#define FEC_DEC_TOP_PMON_CHK_CSR7_A_CH0_REG                         0x000002ac       
#define FEC_DEC_TOP_PMON_CHK_CSR7_A_CH1_REG                         0x000002ec       
#define FEC_DEC_TOP_PMON_CHK_CSR7_B_CH0_REG                         0x0000032c       
#define FEC_DEC_TOP_PMON_CHK_CSR7_B_CH1_REG                         0x0000036c       
#define FEC_DEC_TOP_PMON_CSR0_A_CH0_REG                             0x00000280       
#define FEC_DEC_TOP_PMON_CSR0_A_CH1_REG                             0x000002c0       
#define FEC_DEC_TOP_PMON_CSR0_B_CH0_REG                             0x00000300       
#define FEC_DEC_TOP_PMON_CSR0_B_CH1_REG                             0x00000340       
#define FEC_DEC_TOP_PMON_CSR1_A_CH0_REG                             0x00000284       
#define FEC_DEC_TOP_PMON_CSR1_A_CH1_REG                             0x000002c4       
#define FEC_DEC_TOP_PMON_CSR1_B_CH0_REG                             0x00000304       
#define FEC_DEC_TOP_PMON_CSR1_B_CH1_REG                             0x00000344       
#define FEC_DEC_TOP_PMON_CSR2_A_CH0_REG                             0x00000288       
#define FEC_DEC_TOP_PMON_CSR2_A_CH1_REG                             0x000002c8       
#define FEC_DEC_TOP_PMON_CSR2_B_CH0_REG                             0x00000308       
#define FEC_DEC_TOP_PMON_CSR2_B_CH1_REG                             0x00000348       
#define FEC_DEC_TOP_PMON_CSR3_A_CH0_REG                             0x0000028c       
#define FEC_DEC_TOP_PMON_CSR3_A_CH1_REG                             0x000002cc       
#define FEC_DEC_TOP_PMON_CSR3_B_CH0_REG                             0x0000030c       
#define FEC_DEC_TOP_PMON_CSR3_B_CH1_REG                             0x0000034c       
/****************************************************************************
* fec_enc_top_amba 
***************************************************************************/
#define FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_MODE                 0x00000050       
#define FEC_ENC_TOP_KP4_ENC_CFG_OVR_GLOBAL_FEC_STAT                 0x0000005c       
#define FEC_ENC_TOP_KP4_ENC_OVR_CFG_CTRL                            0x00000008       
#define FEC_ENC_TOP_KP4_TX_PRBS_CTRL_A_CH0_REG                      0x000001e0       
#define FEC_ENC_TOP_KP4_TX_PRBS_CTRL_A_CH1_REG                      0x000001e4       
#define FEC_ENC_TOP_KP4_TX_PRBS_CTRL_B_CH0_REG                      0x000001e8       
#define FEC_ENC_TOP_KP4_TX_PRBS_CTRL_B_CH1_REG                      0x000001ec       
#define FEC_ENC_TOP_KP4_TX_PRBS_MODE_REG                            0x000001dc       
#define FEC_ENC_TOP_KP4_TX_PRBS_STAT_A_REG                          0x000001f0       
#define FEC_ENC_TOP_KP4_TX_PRBS_STAT_B_REG                          0x000001f4       
#define FEC_ENC_TOP_KP4_SW_RESET_GBOX_PFIFO                         0x0000003c
/****************************************************************************
* pcs_rcv_amba 
***************************************************************************/
#define PCS_RCV_PCS_RCV_AM_LOCK_LANEID_STAT0_REGISTER               0x00000310       
#define PCS_RCV_PCS_RCV_AM_LOCK_LIVE_STAT0_REGISTER                 0x00000300       
#define PCS_RCV_PCS_RCV_AM_LOCK_LIVE_STAT1_REGISTER                 0x00000304       
#define PCS_RCV_PCS_RCV_BLOCK_LOCK_LIVE_STAT0_REGISTER              0x000002d8       
#define PCS_RCV_PCS_RCV_BLOCK_LOCK_LIVE_STAT1_REGISTER              0x000002dc       
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER                     0x000002f4       
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER               0x00000338       
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER               0x00000368       
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER               0x0000036c       
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER               0x00000370       
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER               0x00000374       
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER               0x00000378       
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER               0x0000037c       
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER                     0x000002a8       
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER                     0x000002ac       
#define PCS_RCV_PCS_RCV_PCSL0_AM_BIP_ERR_CNT_STAT_REGISTER          0x00000380       
#define PCS_RCV_PCS_RCV_PCSL10_AM_BIP_ERR_CNT_STAT_REGISTER         0x000003c0       
#define PCS_RCV_PCS_RCV_PCSL11_AM_BIP_ERR_CNT_STAT_REGISTER         0x000003c4       
#define PCS_RCV_PCS_RCV_PCSL12_AM_BIP_ERR_CNT_STAT_REGISTER         0x000003c8       
#define PCS_RCV_PCS_RCV_PCSL13_AM_BIP_ERR_CNT_STAT_REGISTER         0x000003cc       
#define PCS_RCV_PCS_RCV_PCSL14_AM_BIP_ERR_CNT_STAT_REGISTER         0x000003d0       
#define PCS_RCV_PCS_RCV_PCSL15_AM_BIP_ERR_CNT_STAT_REGISTER         0x000003d4       
#define PCS_RCV_PCS_RCV_PCSL16_AM_BIP_ERR_CNT_STAT_REGISTER         0x000003d8       
#define PCS_RCV_PCS_RCV_PCSL17_AM_BIP_ERR_CNT_STAT_REGISTER         0x000003dc       
#define PCS_RCV_PCS_RCV_PCSL18_AM_BIP_ERR_CNT_STAT_REGISTER         0x000003e0       
#define PCS_RCV_PCS_RCV_PCSL19_AM_BIP_ERR_CNT_STAT_REGISTER         0x000003e4       
#define PCS_RCV_PCS_RCV_PCSL1_AM_BIP_ERR_CNT_STAT_REGISTER          0x00000384       
#define PCS_RCV_PCS_RCV_PCSL2_AM_BIP_ERR_CNT_STAT_REGISTER          0x00000388       
#define PCS_RCV_PCS_RCV_PCSL3_AM_BIP_ERR_CNT_STAT_REGISTER          0x0000038c       
#define PCS_RCV_PCS_RCV_PCSL4_AM_BIP_ERR_CNT_STAT_REGISTER          0x00000390       
#define PCS_RCV_PCS_RCV_PCSL5_AM_BIP_ERR_CNT_STAT_REGISTER          0x00000394       
#define PCS_RCV_PCS_RCV_PCSL6_AM_BIP_ERR_CNT_STAT_REGISTER          0x00000398       
#define PCS_RCV_PCS_RCV_PCSL7_AM_BIP_ERR_CNT_STAT_REGISTER          0x0000039c       
#define PCS_RCV_PCS_RCV_PCSL8_AM_BIP_ERR_CNT_STAT_REGISTER          0x000003a0       
#define PCS_RCV_PCS_RCV_PCSL9_AM_BIP_ERR_CNT_STAT_REGISTER          0x000003a4       
/****************************************************************************
* pcs_premux_amba 
***************************************************************************/
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER                     0x00000180       
#define PCS_PREMUX_BNDL0_HI_BER_ERR_THRESH_OVRD_VAL_CNFG_REGISTER   0x00000198       
#define PCS_PREMUX_BNDL0_HI_BER_LSB_CNTR_REGISTER                   0x000001a0       
#define PCS_PREMUX_BNDL0_HI_BER_MSB_CNTR_REGISTER                   0x000001a4       
#define PCS_PREMUX_BNDL0_HI_BER_WIN_SZ_OVRD_VAL_LSB_CNFG_REGISTER   0x00000190       
#define PCS_PREMUX_BNDL0_HI_BER_WIN_SZ_OVRD_VAL_MSB_CNFG_REGISTER   0x00000194       
#define PCS_PREMUX_BNDL0_LF_THRESH_CNFG_REGISTER                    0x0000019c       
#define PCS_PREMUX_BNDL0_TX_FIFO_CNFG1_REGISTER                     0x00000080       
#define PCS_PREMUX_BNDL0_TX_FIFO_CNFG2_REGISTER                     0x00000084       
#define PCS_PREMUX_BNDL1_DEFT_GEN_CNFG_REGISTER                     0x00000184       
#define PCS_PREMUX_BNDL1_HI_BER_ERR_THRESH_OVRD_VAL_CNFG_REGISTER   0x000001b0       
#define PCS_PREMUX_BNDL1_HI_BER_LSB_CNTR_REGISTER                   0x000001b8       
#define PCS_PREMUX_BNDL1_HI_BER_MSB_CNTR_REGISTER                   0x000001bc       
#define PCS_PREMUX_BNDL1_HI_BER_WIN_SZ_OVRD_VAL_LSB_CNFG_REGISTER   0x000001a8       
#define PCS_PREMUX_BNDL1_HI_BER_WIN_SZ_OVRD_VAL_MSB_CNFG_REGISTER   0x000001ac       
#define PCS_PREMUX_BNDL1_LF_THRESH_CNFG_REGISTER                    0x000001b4       
#define PCS_PREMUX_BNDL1_TX_FIFO_CNFG1_REGISTER                     0x0000008c       
#define PCS_PREMUX_BNDL1_TX_FIFO_CNFG2_REGISTER                     0x00000090       
#define PCS_PREMUX_BNDL2_DEFT_GEN_CNFG_REGISTER                     0x00000188       
#define PCS_PREMUX_BNDL2_HI_BER_ERR_THRESH_OVRD_VAL_CNFG_REGISTER   0x000001c8       
#define PCS_PREMUX_BNDL2_HI_BER_LSB_CNTR_REGISTER                   0x000001d0       
#define PCS_PREMUX_BNDL2_HI_BER_MSB_CNTR_REGISTER                   0x000001d4       
#define PCS_PREMUX_BNDL2_HI_BER_WIN_SZ_OVRD_VAL_LSB_CNFG_REGISTER   0x000001c0       
#define PCS_PREMUX_BNDL2_HI_BER_WIN_SZ_OVRD_VAL_MSB_CNFG_REGISTER   0x000001c4       
#define PCS_PREMUX_BNDL2_LF_THRESH_CNFG_REGISTER                    0x000001cc       
#define PCS_PREMUX_BNDL2_TX_FIFO_CNFG1_REGISTER                     0x00000098       
#define PCS_PREMUX_BNDL3_DEFT_GEN_CNFG_REGISTER                     0x0000018c       
#define PCS_PREMUX_BNDL3_HI_BER_ERR_THRESH_OVRD_VAL_CNFG_REGISTER   0x000001e0       
#define PCS_PREMUX_BNDL3_HI_BER_LSB_CNTR_REGISTER                   0x000001e8       
#define PCS_PREMUX_BNDL3_HI_BER_MSB_CNTR_REGISTER                   0x000001ec       
#define PCS_PREMUX_BNDL3_HI_BER_WIN_SZ_OVRD_VAL_LSB_CNFG_REGISTER   0x000001d8       
#define PCS_PREMUX_BNDL3_HI_BER_WIN_SZ_OVRD_VAL_MSB_CNFG_REGISTER   0x000001dc       
#define PCS_PREMUX_BNDL3_LF_THRESH_CNFG_REGISTER                    0x000001e4       
#define PCS_PREMUX_BNDL3_TX_FIFO_CNFG1_REGISTER                     0x000000a4       
#define PCS_PREMUX_BNDL3_TX_FIFO_CNFG2_REGISTER                     0x000000a8       
#define PCS_PREMUX_FAULT_LIVE_STAT_REGISTER                         0x00000074       
#define PCS_PREMUX_FAULT_STKY_CLEAR_CNFG_REGISTER                   0x00000070       
#define PCS_PREMUX_FAULT_STKY_STAT_REGISTER                         0x00000078       
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER                          0x00000100       
#define PCS_PREMUX_PATT_CHK0_ERR_CNT0_STAT_REGISTER                 0x00000114       
#define PCS_PREMUX_PATT_CHK0_ERR_CNT1_STAT_REGISTER                 0x00000118       
#define PCS_PREMUX_PATT_CHK0_ERR_CNT2_STAT_REGISTER                 0x0000011c       
#define PCS_PREMUX_PATT_CHK0_WORD0_CNFG_REGISTER                    0x00000104       
#define PCS_PREMUX_PATT_CHK0_WORD1_CNFG_REGISTER                    0x00000108       
#define PCS_PREMUX_PATT_CHK0_WORD2_CNFG_REGISTER                    0x0000010c       
#define PCS_PREMUX_PATT_CHK0_WORD3_CNFG_REGISTER                    0x00000110       
#define PCS_PREMUX_PATT_CHK1_CNFG_REGISTER                          0x00000120       
#define PCS_PREMUX_PATT_CHK1_ERR_CNT0_STAT_REGISTER                 0x00000134       
#define PCS_PREMUX_PATT_CHK1_ERR_CNT1_STAT_REGISTER                 0x00000138       
#define PCS_PREMUX_PATT_CHK1_ERR_CNT2_STAT_REGISTER                 0x0000013c       
#define PCS_PREMUX_PATT_CHK1_WORD0_CNFG_REGISTER                    0x00000124       
#define PCS_PREMUX_PATT_CHK1_WORD1_CNFG_REGISTER                    0x00000128       
#define PCS_PREMUX_PATT_CHK1_WORD2_CNFG_REGISTER                    0x0000012c       
#define PCS_PREMUX_PATT_CHK1_WORD3_CNFG_REGISTER                    0x00000130       
#define PCS_PREMUX_PATT_CHK2_CNFG_REGISTER                          0x00000140       
#define PCS_PREMUX_PATT_CHK2_ERR_CNT0_STAT_REGISTER                 0x00000154       
#define PCS_PREMUX_PATT_CHK2_ERR_CNT1_STAT_REGISTER                 0x00000158       
#define PCS_PREMUX_PATT_CHK2_ERR_CNT2_STAT_REGISTER                 0x0000015c       
#define PCS_PREMUX_PATT_CHK2_WORD0_CNFG_REGISTER                    0x00000144       
#define PCS_PREMUX_PATT_CHK2_WORD1_CNFG_REGISTER                    0x00000148       
#define PCS_PREMUX_PATT_CHK2_WORD2_CNFG_REGISTER                    0x0000014c       
#define PCS_PREMUX_PATT_CHK2_WORD3_CNFG_REGISTER                    0x00000150       
#define PCS_PREMUX_PATT_CHK3_CNFG_REGISTER                          0x00000160       
#define PCS_PREMUX_PATT_CHK3_ERR_CNT0_STAT_REGISTER                 0x00000174       
#define PCS_PREMUX_PATT_CHK3_ERR_CNT1_STAT_REGISTER                 0x00000178       
#define PCS_PREMUX_PATT_CHK3_ERR_CNT2_STAT_REGISTER                 0x0000017c       
#define PCS_PREMUX_PATT_CHK3_WORD0_CNFG_REGISTER                    0x00000164       
#define PCS_PREMUX_PATT_CHK3_WORD1_CNFG_REGISTER                    0x00000168       
#define PCS_PREMUX_PATT_CHK3_WORD2_CNFG_REGISTER                    0x0000016c       
#define PCS_PREMUX_PATT_CHK3_WORD3_CNFG_REGISTER                    0x00000170       
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER              0x00000010       
#define PCS_PREMUX_PREMUX_BNDL0_EN_CNFG_REGISTER                    0x00000000       
#define PCS_PREMUX_PREMUX_BNDL1_BLOCK_EN_CNFG_REGISTER              0x00000014       
#define PCS_PREMUX_PREMUX_BNDL1_EN_CNFG_REGISTER                    0x00000004       
#define PCS_PREMUX_PREMUX_BNDL2_BLOCK_EN_CNFG_REGISTER              0x00000018       
#define PCS_PREMUX_PREMUX_BNDL2_EN_CNFG_REGISTER                    0x00000008       
#define PCS_PREMUX_PREMUX_BNDL3_BLOCK_EN_CNFG_REGISTER              0x0000001c       
#define PCS_PREMUX_PREMUX_BNDL3_EN_CNFG_REGISTER                    0x0000000c       
/****************************************************************************
* quad_slv01_amba 
***************************************************************************/
#define QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT           0x00007f78       
#define QUAD_SLV01_BHIP13_LOCAL_MICRO_IRQ_STS_REG_IRQ_INT           0x00007f70       
#define QUAD_SLV01_BHIP02_LOCAL_MICRO_IRQ_EN_REG_IRQ_INT            0x00007d78       
#define QUAD_SLV01_BNDL_FAULT1_CLEAR_CNFG_REGISTER_MUX_SWITCH_EGR_0  0x00007254      
#define QUAD_SLV01_BNDL_FAULT1_LH_STAT_REGISTER_MUX_SWITCH_EGR_0    0x0000724c       
#define QUAD_SLV01_BNDL_FAULT_LIVE_STAT_REGISTER_MUX_SWITCH_EGR_0   0x00007248       
#define QUAD_SLV01_CL0_PCSRCV_DESK_ALIGN_LOSS_IRQ_STS_REG_IRQ_MICRO  0x00008280      
#define QUAD_SLV01_CL0_PCSRCV_DSKW0_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO  0x00008084       
#define QUAD_SLV01_CL0_PCSRCV_DSKW0_BUFF_CLSN_IRQ_STS_REG_IRQ_INT   0x00007e84       
#define QUAD_SLV01_CL0_PCSRCV_DSKW1_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO  0x00008088       
#define QUAD_SLV01_CL0_PCSRCV_LANE0_IRQ_STS_REG_IRQ_INT             0x00007e8c       
#define QUAD_SLV01_CL0_PCSRCV_LANE0_IRQ_STS_REG_IRQ_MICRO           0x0000828c       
#define QUAD_SLV01_CL0_PCSRCV_LANE1_IRQ_STS_REG_IRQ_INT             0x00007e90       
#define QUAD_SLV01_CL0_PCSRCV_LANE1_IRQ_STS_REG_IRQ_MICRO           0x00008290       
#define QUAD_SLV01_CL0_PCSRCV_LANE2_IRQ_STS_REG_IRQ_INT             0x00007e94       
#define QUAD_SLV01_CL0_PCSRCV_LANE2_IRQ_STS_REG_IRQ_MICRO           0x00008294       
#define QUAD_SLV01_CL0_PCSRCV_LANE3_IRQ_STS_REG_IRQ_INT             0x00007e98       
#define QUAD_SLV01_CL0_PCSRCV_LANE3_IRQ_STS_REG_IRQ_MICRO           0x00008298       
#define QUAD_SLV01_CL0_PCSTMT_GBOX_CLSN_IRQ_STS_REG_IRQ_INT         0x00007eec
#define QUAD_SLV01_CL1_PCSRCV_DESK_ALIGN_LOSS_IRQ_STS_REG_IRQ_MICRO  0x000082a8      
#define QUAD_SLV01_CL1_PCSRCV_DSKW0_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO  0x000080ac       
#define QUAD_SLV01_CL1_PCSRCV_DSKW0_BUFF_CLSN_IRQ_STS_REG_IRQ_INT   0x00007eac       
#define QUAD_SLV01_CL1_PCSRCV_DSKW1_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO  0x000080b0       
#define QUAD_SLV01_CL1_PCSRCV_LANE0_IRQ_STS_REG_IRQ_INT             0x00007eb4       
#define QUAD_SLV01_CL1_PCSRCV_LANE0_IRQ_STS_REG_IRQ_MICRO           0x000082b4       
#define QUAD_SLV01_CL1_PCSRCV_LANE1_IRQ_STS_REG_IRQ_INT             0x00007eb8       
#define QUAD_SLV01_CL1_PCSRCV_LANE1_IRQ_STS_REG_IRQ_MICRO           0x000082b8       
#define QUAD_SLV01_CL1_PCSRCV_LANE2_IRQ_STS_REG_IRQ_INT             0x00007ebc       
#define QUAD_SLV01_CL1_PCSRCV_LANE2_IRQ_STS_REG_IRQ_MICRO           0x000082bc       
#define QUAD_SLV01_CL1_PCSRCV_LANE3_IRQ_STS_REG_IRQ_INT             0x00007ec0       
#define QUAD_SLV01_CL1_PCSRCV_LANE3_IRQ_STS_REG_IRQ_MICRO           0x000082c0       
#define QUAD_SLV01_CL1_PCSTMT_GBOX_CLSN_IRQ_STS_REG_IRQ_INT         0x00007ef0
#define QUAD_SLV01_CL_FEC_DEC_AM_LOCK_UNLOCK_IRQ_STS_REG_IRQ_INT    0x00007ed0       
#define QUAD_SLV01_CL_FEC_DEC_DGBOX_IRQ_STS_REG_IRQ_INT             0x00007ed4       
#define QUAD_SLV01_CL_FEC_DEC_IGBOX_IRQ_STS_REG_IRQ_INT             0x00007ed8       
#define QUAD_SLV01_CL_FEC_ENC_GBOX_IRQ_STS_REG_IRQ_INT              0x00007efc       
#define QUAD_SLV01_CL_FEC_ENC_PFIFO_IRQ_STS_REG_IRQ_INT             0x00007f08       
#define QUAD_SLV01_CL_LOSS_CDR_IRQ_EN_REG_IRQ_INT                   0x00007ce4       
#define QUAD_SLV01_CL_LOSS_CDR_IRQ_STS_REG_IRQ_INT                  0x00007ee4       
#define QUAD_SLV01_CL_XDEC_ERR_IRQ_STS_REG_IRQ_INT                  0x00007edc       
#define QUAD_SLV01_DATA_SEL_CNFG_REGISTER_MUX_SWITCH_EGR_0          0x00007214       
#define QUAD_SLV01_EGR_QMUX_CNFG_REGISTER_PCS_MISC_EGR              0x00007340       
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT                        0x00007c00
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_MICRO                      0x00008000       
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT                       0x00007e00       
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_MICRO                     0x00008200       
#define QUAD_SLV01_LI_FEC_DEC_AM_LOCK_UNLOCK_IRQ_STS_REG_IRQ_INT    0x00007f3c       
#define QUAD_SLV01_LI_FEC_DEC_GBOX_IRQ_STS_REG_IRQ_INT              0x00007f48       
#define QUAD_SLV01_LI_FEC_ENC_GBOX_IRQ_STS_REG_IRQ_INT              0x00007e60
#define QUAD_SLV01_LI_FEC_ENC_PFIFO_IRQ_STS_REG_IRQ_INT             0x00007e64
#define QUAD_SLV01_LI_LOSS_CDR_IRQ_EN_REG_IRQ_INT                   0x00007d54       
#define QUAD_SLV01_LI_LOSS_CDR_IRQ_STS_REG_IRQ_INT                  0x00007f54       
#define QUAD_SLV01_LI_PCSRCV_DESK_ALIGN_LOSS_IRQ_STS_REG_IRQ_INT    0x00007f14       
#define QUAD_SLV01_LI_PCSRCV_DESK_ALIGN_LOSS_IRQ_STS_REG_IRQ_MICRO  0x00008314       
#define QUAD_SLV01_LI_PCSRCV_DSKW0_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO   0x00008118       
#define QUAD_SLV01_LI_PCSRCV_DSKW1_BUFF_CLSN_IRQ_EN_REG_IRQ_MICRO   0x0000811c       
#define QUAD_SLV01_LI_PCSRCV_LANE0_IRQ_STS_REG_IRQ_INT              0x00007f28       
#define QUAD_SLV01_LI_PCSRCV_LANE0_IRQ_STS_REG_IRQ_MICRO            0x00008328       
#define QUAD_SLV01_LI_PCSRCV_LANE1_IRQ_STS_REG_IRQ_INT              0x00007f2c       
#define QUAD_SLV01_LI_PCSRCV_LANE1_IRQ_STS_REG_IRQ_MICRO            0x0000832c       
#define QUAD_SLV01_LI_PCSRCV_LANE2_IRQ_STS_REG_IRQ_INT              0x00007f30       
#define QUAD_SLV01_LI_PCSRCV_LANE2_IRQ_STS_REG_IRQ_MICRO            0x00008330       
#define QUAD_SLV01_LI_PCSRCV_LANE3_IRQ_STS_REG_IRQ_INT              0x00007f34       
#define QUAD_SLV01_LI_PCSRCV_LANE3_IRQ_STS_REG_IRQ_MICRO            0x00008334       
#define QUAD_SLV01_LI_PCSTMT_GBOX_CLSN_IRQ_STS_REG_IRQ_INT          0x00007e68
#define QUAD_SLV01_LI_XDEC_ERR_IRQ_STS_REG_IRQ_INT                  0x00007f4c       
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN             0x00005640       
#define QUAD_SLV01_LOS_PGEN1_CSR0_REGISTER_CLTX_PATTGEN             0x00005644       
#define QUAD_SLV01_LOS_PGEN2_CSR0_REGISTER_CLTX_PATTGEN             0x00005648       
#define QUAD_SLV01_LOS_PGEN3_CSR0_REGISTER_CLTX_PATTGEN             0x0000564c       
#define QUAD_SLV01_LOS_PGEN4_CSR0_REGISTER_CLTX_PATTGEN             0x00005650       
#define QUAD_SLV01_LOS_PGEN5_CSR0_REGISTER_CLTX_PATTGEN             0x00005654       
#define QUAD_SLV01_LOS_PGEN6_CSR0_REGISTER_CLTX_PATTGEN             0x00005658       
#define QUAD_SLV01_LOS_PGEN7_CSR0_REGISTER_CLTX_PATTGEN             0x0000565c       
#define QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR          0x00007180       
#define QUAD_SLV01_PATT_GEN0_WORD0_CNFG_REGISTER_PCS_POSTMUX_EGR    0x00007184       
#define QUAD_SLV01_PATT_GEN0_WORD1_CNFG_REGISTER_PCS_POSTMUX_EGR    0x00007188       
#define QUAD_SLV01_PATT_GEN0_WORD2_CNFG_REGISTER_PCS_POSTMUX_EGR    0x0000718c       
#define QUAD_SLV01_PATT_GEN0_WORD3_CNFG_REGISTER_PCS_POSTMUX_EGR    0x00007190       
#define QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR          0x00007194       
#define QUAD_SLV01_PATT_GEN1_WORD0_CNFG_REGISTER_PCS_POSTMUX_EGR    0x00007198       
#define QUAD_SLV01_PATT_GEN1_WORD1_CNFG_REGISTER_PCS_POSTMUX_EGR    0x0000719c       
#define QUAD_SLV01_PATT_GEN1_WORD2_CNFG_REGISTER_PCS_POSTMUX_EGR    0x000071a0       
#define QUAD_SLV01_PATT_GEN1_WORD3_CNFG_REGISTER_PCS_POSTMUX_EGR    0x000071a4       
#define QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR          0x000071a8       
#define QUAD_SLV01_PATT_GEN2_WORD0_CNFG_REGISTER_PCS_POSTMUX_EGR    0x000071ac       
#define QUAD_SLV01_PATT_GEN2_WORD1_CNFG_REGISTER_PCS_POSTMUX_EGR    0x000071b0       
#define QUAD_SLV01_PATT_GEN2_WORD2_CNFG_REGISTER_PCS_POSTMUX_EGR    0x000071b4       
#define QUAD_SLV01_PATT_GEN2_WORD3_CNFG_REGISTER_PCS_POSTMUX_EGR    0x000071b8       
#define QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR          0x000071bc       
#define QUAD_SLV01_PATT_GEN3_WORD0_CNFG_REGISTER_PCS_POSTMUX_EGR    0x000071c0       
#define QUAD_SLV01_PATT_GEN3_WORD1_CNFG_REGISTER_PCS_POSTMUX_EGR    0x000071c4       
#define QUAD_SLV01_PATT_GEN3_WORD2_CNFG_REGISTER_PCS_POSTMUX_EGR    0x000071c8       
#define QUAD_SLV01_PATT_GEN3_WORD3_CNFG_REGISTER_PCS_POSTMUX_EGR    0x000071cc       
#define QUAD_SLV01_PCS_FEC_CLKRST_CLRCV_CTL11_REGISTER              0x00006164       
#define QUAD_SLV01_PCS_FEC_CLKRST_CLRCV_CTL12_REGISTER              0x00006168       
#define QUAD_SLV01_CLRCV_CTL1_REGISTER                              0x00006004       
#define QUAD_SLV01_CLRCV_CTL2_REGISTER                              0x00006008       
#define QUAD_SLV01_CLRCV_CTL3_REGISTER                              0x0000600c       
#define QUAD_SLV01_CLRCV_CTL4_REGISTER                              0x00006010       
#define QUAD_SLV01_CLRCV_CTL5_REGISTER                              0x00006014       
#define QUAD_SLV01_CLRCV_CTL6_REGISTER                              0x00006100       
#define QUAD_SLV01_CLRCV_CTL7_REGISTER                              0x00006104       
#define QUAD_SLV01_CLRCV_CTL8_REGISTER                              0x00006108       
#define QUAD_SLV01_CLRCV_CTL9_REGISTER                              0x0000610c       
#define QUAD_SLV01_CLTMT_CTL0_REGISTER                              0x00006030       
#define QUAD_SLV01_CLTMT_CTL1_REGISTER                              0x00006034       
#define QUAD_SLV01_CLTMT_CTL2_REGISTER                              0x00006038       
#define QUAD_SLV01_CLTMT_CTL3_REGISTER                              0x0000603c       
#define QUAD_SLV01_CLTMT_CTL4_REGISTER                              0x00006040       
#define QUAD_SLV01_CLTMT_CTL6_REGISTER                              0x00006048       
#define QUAD_SLV01_CLTMT_CTL_11_REGISTER                            0x00006054       
#define QUAD_SLV01_CLTMT_CTL_12_REGISTER                            0x00006058       
#define QUAD_SLV01_CLTMT_CTL_16_REGISTER                            0x0000607c       
#define QUAD_SLV01_LIRCV_CTL1_REGISTER                              0x00006084       
#define QUAD_SLV01_LIRCV_CTL2_REGISTER                              0x00006088       
#define QUAD_SLV01_LIRCV_CTL3_REGISTER                              0x0000608c       
#define QUAD_SLV01_LIRCV_CTL4_REGISTER                              0x00006090       
#define QUAD_SLV01_LIRCV_CTL5_REGISTER                              0x00006094       
#define QUAD_SLV01_LIRCV_CTL_6_REGISTER                             0x00006140       
#define QUAD_SLV01_LIRCV_CTL_7_REGISTER                             0x00006144       
#define QUAD_SLV01_LITMT_CTL0_REGISTER                              0x000060b0       
#define QUAD_SLV01_LITMT_CTL1_REGISTER                              0x000060b4       
#define QUAD_SLV01_LITMT_CTL2_REGISTER                              0x000060b8       
#define QUAD_SLV01_LITMT_CTL3_REGISTER                              0x000060bc       
#define QUAD_SLV01_LITMT_CTL4_REGISTER                              0x000060c0       
#define QUAD_SLV01_LITMT_CTL5_REGISTER                              0x000060c4       
#define QUAD_SLV01_LITMT_CTL6_REGISTER                              0x000060c8       
#define QUAD_SLV01_LITMT_CTL7_REGISTER                              0x000060cc       
#define QUAD_SLV01_LITMT_CTL8_REGISTER                              0x000060d0       
#define QUAD_SLV01_LITMT_CTL9_REGISTER                              0x000060d4       
#define QUAD_SLV01_LITMT_STS0_REGISTER                              0x000060d8       
#define QUAD_SLV01_LITMT_STS1_REGISTER                              0x000060dc       
#define QUAD_SLV01_PCSDMUX_AFIFO_CTRL_OVRD_CNFG_REGISTER_PCS_DMUX_ING  0x00007870        
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG0_REGISTER_PCS_DMUX_ING  0x000078c0         
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING  0x000078c4         
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING  0x000078c8         
#define QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING  0x000078b8      
#define QUAD_SLV01_PCSDMUX_BANK0_USER_AM_WDATA_CNFG_REGISTER_PCS_DMUX_ING  0x00007890        
#define QUAD_SLV01_PCSDMUX_BANK1_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING  0x000078bc      
#define QUAD_SLV01_PCSDMUX_BANK1_USER_AM_WDATA_CNFG_REGISTER_PCS_DMUX_ING  0x00007898        
#define QUAD_SLV01_PCSDMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_PCS_DMUX_ING  0x000079e0         
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING  0x00007850        
#define QUAD_SLV01_PCSDMUX_BNDL0_HI_BER_LSB_CNTR_REGISTER_PCS_DMUX_ING  0x00007a00       
#define QUAD_SLV01_PCSDMUX_BNDL0_HI_BER_MSB_CNTR_REGISTER_PCS_DMUX_ING  0x00007a04       
#define QUAD_SLV01_PCSDMUX_BNDL0_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING  0x000078a0         
#define QUAD_SLV01_PCSDMUX_BNDL1_DEFT_GEN_CNFG_REGISTER_PCS_DMUX_ING  0x000079e4         
#define QUAD_SLV01_PCSDMUX_BNDL1_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING  0x00007854        
#define QUAD_SLV01_PCSDMUX_BNDL1_HI_BER_LSB_CNTR_REGISTER_PCS_DMUX_ING  0x00007a18       
#define QUAD_SLV01_PCSDMUX_BNDL1_HI_BER_MSB_CNTR_REGISTER_PCS_DMUX_ING  0x00007a1c       
#define QUAD_SLV01_PCSDMUX_BNDL1_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING  0x000078a4         
#define QUAD_SLV01_PCSDMUX_BNDL2_DEFT_GEN_CNFG_REGISTER_PCS_DMUX_ING  0x000079e8         
#define QUAD_SLV01_PCSDMUX_BNDL2_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING  0x00007858        
#define QUAD_SLV01_PCSDMUX_BNDL2_HI_BER_LSB_CNTR_REGISTER_PCS_DMUX_ING  0x00007a30       
#define QUAD_SLV01_PCSDMUX_BNDL2_HI_BER_MSB_CNTR_REGISTER_PCS_DMUX_ING  0x00007a34       
#define QUAD_SLV01_PCSDMUX_BNDL2_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING  0x000078a8         
#define QUAD_SLV01_PCSDMUX_BNDL3_DEFT_GEN_CNFG_REGISTER_PCS_DMUX_ING  0x000079ec         
#define QUAD_SLV01_PCSDMUX_BNDL3_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING  0x0000785c        
#define QUAD_SLV01_PCSDMUX_BNDL3_HI_BER_LSB_CNTR_REGISTER_PCS_DMUX_ING  0x00007a48       
#define QUAD_SLV01_PCSDMUX_BNDL3_HI_BER_MSB_CNTR_REGISTER_PCS_DMUX_ING  0x00007a4c       
#define QUAD_SLV01_PCSDMUX_BNDL3_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING  0x000078ac         
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING  0x00007800       
#define QUAD_SLV01_FAULT_LIVE_STAT_REGISTER_PCS_DMUX_ING            0x00007a64       
#define QUAD_SLV01_PCSDMUX_FAULT_STKY_CLEAR_CNFG_REGISTER_PCS_DMUX_ING  0x00007a6c       
#define QUAD_SLV01_FAULT_STKY_STAT_REGISTER_PCS_DMUX_ING            0x00007a68       
#define QUAD_SLV01_PCSDMUX_MUXMERGE_CNFG_REGISTER_PCS_DMUX_ING      0x00007a70       
#define QUAD_SLV01_PCSDMUX_MUXMERGE_STAT_REGISTER_PCS_DMUX_ING      0x00007a74       
#define QUAD_SLV01_PCSDMUX_PATTCHK0_ERRCNT_WORD0_STAT_REGISTER_PCS_DMUX_ING  0x00007990      
#define QUAD_SLV01_PCSDMUX_PATTCHK0_ERRCNT_WORD1_STAT_REGISTER_PCS_DMUX_ING  0x00007994      
#define QUAD_SLV01_PCSDMUX_PATTCHK0_ERRCNT_WORD2_STAT_REGISTER_PCS_DMUX_ING  0x00007998      
#define QUAD_SLV01_PCSDMUX_PATTCHK0_WORD0_CNFG_REGISTER_PCS_DMUX_ING  0x00007940         
#define QUAD_SLV01_PCSDMUX_PATTCHK0_WORD1_CNFG_REGISTER_PCS_DMUX_ING  0x00007944         
#define QUAD_SLV01_PCSDMUX_PATTCHK0_WORD2_CNFG_REGISTER_PCS_DMUX_ING  0x00007948         
#define QUAD_SLV01_PCSDMUX_PATTCHK0_WORD3_CNFG_REGISTER_PCS_DMUX_ING  0x0000794c         
#define QUAD_SLV01_PCSDMUX_PATTCHK1_ERRCNT_WORD0_STAT_REGISTER_PCS_DMUX_ING  0x0000799c      
#define QUAD_SLV01_PCSDMUX_PATTCHK1_ERRCNT_WORD1_STAT_REGISTER_PCS_DMUX_ING  0x000079a0      
#define QUAD_SLV01_PCSDMUX_PATTCHK1_ERRCNT_WORD2_STAT_REGISTER_PCS_DMUX_ING  0x000079a4      
#define QUAD_SLV01_PCSDMUX_PATTCHK1_WORD0_CNFG_REGISTER_PCS_DMUX_ING  0x00007950         
#define QUAD_SLV01_PCSDMUX_PATTCHK1_WORD1_CNFG_REGISTER_PCS_DMUX_ING  0x00007954         
#define QUAD_SLV01_PCSDMUX_PATTCHK1_WORD2_CNFG_REGISTER_PCS_DMUX_ING  0x00007958         
#define QUAD_SLV01_PCSDMUX_PATTCHK1_WORD3_CNFG_REGISTER_PCS_DMUX_ING  0x0000795c         
#define QUAD_SLV01_PCSDMUX_PATTCHK2_ERRCNT_WORD0_STAT_REGISTER_PCS_DMUX_ING  0x000079a8      
#define QUAD_SLV01_PCSDMUX_PATTCHK2_ERRCNT_WORD1_STAT_REGISTER_PCS_DMUX_ING  0x000079ac      
#define QUAD_SLV01_PCSDMUX_PATTCHK2_ERRCNT_WORD2_STAT_REGISTER_PCS_DMUX_ING  0x000079b0      
#define QUAD_SLV01_PCSDMUX_PATTCHK2_WORD0_CNFG_REGISTER_PCS_DMUX_ING  0x00007960         
#define QUAD_SLV01_PCSDMUX_PATTCHK2_WORD1_CNFG_REGISTER_PCS_DMUX_ING  0x00007964         
#define QUAD_SLV01_PCSDMUX_PATTCHK2_WORD2_CNFG_REGISTER_PCS_DMUX_ING  0x00007968         
#define QUAD_SLV01_PCSDMUX_PATTCHK2_WORD3_CNFG_REGISTER_PCS_DMUX_ING  0x0000796c         
#define QUAD_SLV01_PCSDMUX_PATTCHK3_ERRCNT_WORD0_STAT_REGISTER_PCS_DMUX_ING  0x000079b4      
#define QUAD_SLV01_PCSDMUX_PATTCHK3_ERRCNT_WORD1_STAT_REGISTER_PCS_DMUX_ING  0x000079b8      
#define QUAD_SLV01_PCSDMUX_PATTCHK3_ERRCNT_WORD2_STAT_REGISTER_PCS_DMUX_ING  0x000079bc      
#define QUAD_SLV01_PCSDMUX_PATTCHK3_WORD0_CNFG_REGISTER_PCS_DMUX_ING  0x00007970         
#define QUAD_SLV01_PCSDMUX_PATTCHK3_WORD1_CNFG_REGISTER_PCS_DMUX_ING  0x00007974         
#define QUAD_SLV01_PCSDMUX_PATTCHK3_WORD2_CNFG_REGISTER_PCS_DMUX_ING  0x00007978         
#define QUAD_SLV01_PCSDMUX_PATTCHK3_WORD3_CNFG_REGISTER_PCS_DMUX_ING  0x0000797c         
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING      0x00007980       
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING       0x00007984       
#define QUAD_SLV01_PCSDMUX_PATTGEN0_WORD0_CNFG_REGISTER_PCS_DMUX_ING  0x00007900         
#define QUAD_SLV01_PCSDMUX_PATTGEN0_WORD1_CNFG_REGISTER_PCS_DMUX_ING  0x00007904         
#define QUAD_SLV01_PCSDMUX_PATTGEN0_WORD2_CNFG_REGISTER_PCS_DMUX_ING  0x00007908         
#define QUAD_SLV01_PCSDMUX_PATTGEN0_WORD3_CNFG_REGISTER_PCS_DMUX_ING  0x0000790c         
#define QUAD_SLV01_PCSDMUX_PATTGEN1_WORD0_CNFG_REGISTER_PCS_DMUX_ING  0x00007910         
#define QUAD_SLV01_PCSDMUX_PATTGEN1_WORD1_CNFG_REGISTER_PCS_DMUX_ING  0x00007914         
#define QUAD_SLV01_PCSDMUX_PATTGEN1_WORD2_CNFG_REGISTER_PCS_DMUX_ING  0x00007918         
#define QUAD_SLV01_PCSDMUX_PATTGEN1_WORD3_CNFG_REGISTER_PCS_DMUX_ING  0x0000791c         
#define QUAD_SLV01_PCSDMUX_PATTGEN2_WORD0_CNFG_REGISTER_PCS_DMUX_ING  0x00007920         
#define QUAD_SLV01_PCSDMUX_PATTGEN2_WORD1_CNFG_REGISTER_PCS_DMUX_ING  0x00007924         
#define QUAD_SLV01_PCSDMUX_PATTGEN2_WORD2_CNFG_REGISTER_PCS_DMUX_ING  0x00007928         
#define QUAD_SLV01_PCSDMUX_PATTGEN2_WORD3_CNFG_REGISTER_PCS_DMUX_ING  0x0000792c         
#define QUAD_SLV01_PCSDMUX_PATTGEN3_WORD0_CNFG_REGISTER_PCS_DMUX_ING  0x00007930         
#define QUAD_SLV01_PCSDMUX_PATTGEN3_WORD1_CNFG_REGISTER_PCS_DMUX_ING  0x00007934         
#define QUAD_SLV01_PCSDMUX_PATTGEN3_WORD2_CNFG_REGISTER_PCS_DMUX_ING  0x00007938         
#define QUAD_SLV01_PCSDMUX_PATTGEN3_WORD3_CNFG_REGISTER_PCS_DMUX_ING  0x0000793c         
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING       0x000078fc       
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING  0x00007988         
#define QUAD_SLV01_PCSDMUX_PCSTRMT_DATA_SEL_CTRL0_TYPE_REGISTER_PCS_DMUX_ING  0x00007afc         
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING       0x00007880       
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING  0x000078b0       
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR  0x00007010      
#define QUAD_SLV01_POSTMUX_BNDL0_EN_CNFG_REGISTER_PCS_POSTMUX_EGR   0x00007000       
#define QUAD_SLV01_POSTMUX_BNDL1_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR  0x00007014      
#define QUAD_SLV01_POSTMUX_BNDL1_EN_CNFG_REGISTER_PCS_POSTMUX_EGR   0x00007004       
#define QUAD_SLV01_POSTMUX_BNDL2_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR  0x00007018      
#define QUAD_SLV01_POSTMUX_BNDL2_EN_CNFG_REGISTER_PCS_POSTMUX_EGR   0x00007008       
#define QUAD_SLV01_POSTMUX_BNDL3_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR  0x0000701c      
#define QUAD_SLV01_POSTMUX_BNDL3_EN_CNFG_REGISTER_PCS_POSTMUX_EGR   0x0000700c       
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR        0x00007300       
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG2_REGISTER_PCS_MISC_EGR        0x00007304       
#define QUAD_SLV01_RD_CTRL_BNDL1_CNFG1_REGISTER_PCS_MISC_EGR        0x00007308       
#define QUAD_SLV01_RD_CTRL_BNDL1_CNFG2_REGISTER_PCS_MISC_EGR        0x0000730c       
#define QUAD_SLV01_RD_CTRL_BNDL2_CNFG1_REGISTER_PCS_MISC_EGR        0x00007310       
#define QUAD_SLV01_RD_CTRL_BNDL2_CNFG2_REGISTER_PCS_MISC_EGR        0x00007314       
#define QUAD_SLV01_RD_CTRL_BNDL3_CNFG1_REGISTER_PCS_MISC_EGR        0x00007318       
#define QUAD_SLV01_RD_CTRL_BNDL3_CNFG2_REGISTER_PCS_MISC_EGR        0x0000731c       
#define QUAD_SLV01_RD_CTRL_RD_EN_SEL_CNFG1_REGISTER_PCS_MISC_EGR    0x00007320       
#define QUAD_SLV01_RD_CTRL_RD_EN_SEL_CNFG2_REGISTER_PCS_MISC_EGR    0x00007324       
#define QUAD_SLV01_RPTR_EGR_IRQ_STS_REG_IRQ_INT                     0x00007ee8       
#define QUAD_SLV01_RPTR_INGRS0_IRQ_STS_REG_IRQ_INT                  0x00007f58
#define QUAD_SLV01_RPTR_INGRS1_IRQ_STS_REG_IRQ_INT                  0x00007f5c
#define QUAD_SLV01_RPTR_INGRS2_IRQ_STS_REG_IRQ_INT                  0x00007f60
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN            0x00005680       
#define QUAD_SLV01_SSPRQ_GEN1_CSR0_REGISTER_CLTX_PATTGEN            0x00005684       
#define QUAD_SLV01_SSPRQ_GEN2_CSR0_REGISTER_CLTX_PATTGEN            0x00005688       
#define QUAD_SLV01_SSPRQ_GEN3_CSR0_REGISTER_CLTX_PATTGEN            0x0000568c       
#define QUAD_SLV01_SSPRQ_GEN4_CSR0_REGISTER_CLTX_PATTGEN            0x00005690       
#define QUAD_SLV01_SSPRQ_GEN5_CSR0_REGISTER_CLTX_PATTGEN            0x00005694       
#define QUAD_SLV01_SSPRQ_GEN6_CSR0_REGISTER_CLTX_PATTGEN            0x00005698       
#define QUAD_SLV01_SSPRQ_GEN7_CSR0_REGISTER_CLTX_PATTGEN            0x0000569c       
/****************************************************************************
* octal_slv2_amba 
***************************************************************************/
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL0_REGISTER                 0x00000618       
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER                 0x0000061c       
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER                 0x00000620       
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL3_REGISTER                 0x00000624       
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER                 0x00000628       
#define CLK_RST_TOP_DATA_RST_EGR_CTRL_REGISTER                      0x00000608       
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL0_REGISTER                 0x0000062c       
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER                 0x00000630       
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER                 0x00000634       
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER                 0x0000065c       
#define CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER                     0x00000614       
#define CLK_RST_TOP_DATA_RST_IGR_CTRL3_REGISTER                     0x00000664       
#define CLK_RST_TOP_DATA_RST_IGR_CTRL_REGISTER                      0x00000610       
#define CLK_RST_TX_PFIFO_RST_CTRL_REGISTER                          0x00000604       
#define GP0_FW_AVS_MODE_CNFG_REGISTER                               0x00000708       
#define GP0_FW_CHIP_GP_CNFG_REG                                     0x00000700       
#define GP0_FW_GP_REGS0_26_REG                                      0x00000768       
#define GP0_FW_GP_REGS0_27_REG                                      0x0000076c       
#define GP0_FW_GP_REGS0_28_REG                                      0x00000770       
#define GP0_FW_GP_REGS0_29_REG                                      0x00000774       
#define GP0_FW_GP_REGS0_33_REG                                      0x00000784       
#define GP0_FW_GP_REGS0_34_REG                                      0x00000788       
#define GP0_FW_GP_REGS0_37_REG                                      0x00000794       
#define GP0_FW_GP_REGS0_38_REG                                      0x00000798       
#define GP0_FW_GP_REGS0_39_REG                                      0x0000079c       
#define GP0_FW_GP_REGS0_41_REG                                      0x000007a4       
#define GP0_FW_GP_REGS0_42_REG                                      0x000007a8       
#define GP0_FW_GP_REGS0_43_REG                                      0x000007ac  
#define GP0_FW_GP_REGS0_44_REG                                      0x000007b0       
#define GP0_FW_GP_REGS0_45_REG                                      0x000007b4       
#define GP0_FW_GP_REGS0_46_REG                                      0x000007b8       
#define GP0_FW_GP_REGS0_47_REG                                      0x000007bc       
#define GP0_FW_GP_REGS0_48_REG                                      0x000007c0       
#define GP0_FW_GP_REGS0_49_REG                                      0x000007c4           
#define GP0_FW_GP_REGS0_4_REG                                       0x00000710       
#define GP0_FW_GP_REGS0_5_REG                                       0x00000714       
#define GP0_FW_GP_REGS0_63_REG                                      0x000007fc       
#define GP0_FW_GP_REGS0_8_REG                                       0x00000720       
#define GP0_FW_GP_REGS0_9_REG                                       0x00000724       
#define GP1_GP_REGS1_1_REG                                          0x00000804       
#define GP1_GP_REGS1_25_REG                                         0x00000864       
#define GP1_GP_REGS1_26_REG                                         0x00000868       
#define GP1_GP_REGS1_29_REG                                         0x00000874       
#define GP1_GP_REGS1_31_REG                                         0x0000087c       
#define GP1_GP_REGS1_32_REG                                         0x00000880       
#define GP1_GP_REGS1_33_REG                                         0x00000884       
#define GP1_GP_REGS1_51_REG                                         0x000008cc       
#define GP1_GP_REGS1_54_REG                                         0x000008d8       
#define GP1_GP_REGS1_57_REG                                         0x000008e4       
#define GP1_GP_REGS1_58_REG                                         0x000008e8       
#define GP1_GP_REGS1_59_REG                                         0x000008ec       
#define GP1_GP_REGS1_5_REG                                          0x00000814       
#define GP1_GP_REGS1_60_REG                                         0x000008f0       
#define GP1_GP_REGS1_61_REG                                         0x000008f4       
#define GP1_GP_REGS1_62_REG                                         0x000008f8       
#define GP3_FW_BH2OC_COMM_LN0_REG                                   0x00000ca0       
#define GP3_FW_BH_CMD_LANE_MASK_CNFG_REG                            0x00000c08       
#define GP3_FW_CHIP_TEMP_STAT_REG                                   0x00000c00       
#define GP3_FW_CHIP_VOLT_STAT_REG                                   0x00000c04       
#define GP3_FW_GLB_CMD_STAT_REG                                     0x00000c14       
#define GP3_FW_GP_REGS3_104_REG                                     0x00000da0
#define GP3_FW_GP_REGS3_105_REG                                     0x00000da4
#define GP3_FW_GP_REGS3_106_REG                                     0x00000da8
#define GP3_FW_GP_REGS3_107_REG                                     0x00000dac
#define GP3_FW_GP_REGS3_108_REG                                     0x00000db0
#define GP3_FW_GP_REGS3_109_REG                                     0x00000db4
#define GP3_FW_GP_REGS3_110_REG                                     0x00000db8
#define GP3_FW_GP_REGS3_111_REG                                     0x00000dbc
#define GP3_FW_GP_REGS3_112_REG                                     0x00000dc0
#define GP3_FW_GP_REGS3_113_REG                                     0x00000dc4       
#define GP3_FW_GP_REGS3_114_REG                                     0x00000dc8       
#define GP3_FW_GP_REGS3_115_REG                                     0x00000dcc       
#define GP3_FW_GP_REGS3_116_REG                                     0x00000dd0       
#define GP3_FW_GP_REGS3_117_REG                                     0x00000dd4       
#define GP3_FW_CHIP_RVTMON_AVS_STATUS                               0x00000c1c  /* GP3_FW_GP_REGS3_7_REG */
#define GP3_FW_LW2OC_COMM_LN0_REG                                   0x00000c40       
#define GP3_FW_LW_CMD_LANE_MASK_CNFG_REG                            0x00000c0c       
#define GP3_FW_OC2LW_COMM_LN0_REG                                   0x00000c20       
#define GP3_FW_USER_CMD_CNFG_REG                                    0x00000c10       
#define MISC_OCTAL_CORE_BH_RECVCLK_EN0_REG                          0x00000454       
#define MISC_OCTAL_CORE_BH_RECVCLK_EN1_REG                          0x00000504       
#define MISC_OCTAL_CORE_BH_RECVCLK_EN2_REG                          0x00000514       
#define MISC_OCTAL_CORE_CLK_DIV_RST0_REG                            0x00000460       
#define MISC_OCTAL_CORE_CLK_DIV_RST1_REG                            0x00000510       
#define MISC_OCTAL_CORE_CLK_DIV_RST2_REG                            0x00000520       
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG                          0x0000045c       
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG                          0x0000050c       
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG                          0x0000051c       
#define MISC_OCTAL_CORE_LW_RECVCLK_EN0_REG                          0x00000458       
#define MISC_OCTAL_CORE_LW_RECVCLK_EN1_REG                          0x00000508       
#define MISC_OCTAL_CORE_LW_RECVCLK_EN2_REG                          0x00000518       
#define MISC_OCTAL_CORE_MISC_REG                                    0x00000440       
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG                         0x00000418       
#define MISC_OCTAL_CORE_QSLICE_TOP_MUX_CFG_REG                      0x000004fc       
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER                        0x00000174       
#define OTP_CHIP_ID_REG_LSB                                         0x00000b20       
#define OTP_CHIP_ID_REG_MSB                                         0x00000b24       
#define OTP_DIE_ID_REG_LSB                                          0x00000ba4       
#define OTP_DIE_ID_REG_MSB                                          0x00000ba8       
#define OTP_OTP_ANA_REGULATOR_1_REG                                 0x00000b50       
#define OTP_PKG_ID_REG_LSB                                          0x00000b2c       
#define OTP_PKG_ID_REG_MSB                                          0x00000b30       
#define OTP_REV_ID_REG                                              0x00000b28       
/****************************************************************************
* port_enabler_cfg_amba 
***************************************************************************/
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER                           0x00000020       
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER                           0x00000024       
#define PENCFG_MUX_PORT_EN_STAT1_REGISTER                           0x00000060       
#define PENCFG_MUX_PORT_EN_STAT2_REGISTER                           0x00000064       
#define PENCFG_PORT_EN_CNFG0_REGISTER                               0x00000000       
#define PENCFG_PORT_EN_CNFG10_REGISTER                              0x00000094       
#define PENCFG_PORT_EN_CNFG11_REGISTER                              0x00000098       
#define PENCFG_PORT_EN_CNFG1_REGISTER                               0x00000004       
#define PENCFG_PORT_EN_CNFG2_REGISTER                               0x00000008       
#define PENCFG_PORT_EN_CNFG3_REGISTER                               0x0000000c       
#define PENCFG_PORT_EN_CNFG4_REGISTER                               0x00000010       
#define PENCFG_PORT_EN_CNFG5_REGISTER                               0x00000080       
#define PENCFG_PORT_EN_CNFG6_REGISTER                               0x00000084       
#define PENCFG_PORT_EN_CNFG7_REGISTER                               0x00000088       
#define PENCFG_PORT_EN_CNFG8_REGISTER                               0x0000008c       
#define PENCFG_PORT_EN_CNFG9_REGISTER                               0x00000090       
#define PENCFG_PORT_FEC_PATH_CNFG_REGISTER                          0x000000bc       
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER                         0x00000030       
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER                         0x00000034       
#define PENCFG_PORT_FEC_TYPE_CNFG3_REGISTER                         0x000000b0       
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER                         0x000000b4       
/****************************************************************************
* com_mgt :: COM_COM_CTRL 
***************************************************************************/
#define COM_COM_CTRL_BOOT_EN_OVRVAL_MASK                                                           0x00000010   /*!< BOOT_EN_OVRVAL */ 
#define COM_COM_CTRL_BOOT_EN_OVRVAL_SHIFT                                                          4  
#define COM_COM_CTRL_BOOT_EN_OVREN_MASK                                                            0x00000008   /*!< BOOT_EN_OVREN */ 
#define COM_COM_CTRL_BOOT_EN_OVREN_SHIFT                                                           3  
#define COM_COM_CTRL_BOOT_EN_OUT_MASK                                                              0x00000002   /*!< BOOT_EN_OUT */ 
#define COM_COM_CTRL_BOOT_EN_OUT_SHIFT                                                             1  
/****************************************************************************
* com_mgt :: COM_REMAP 
***************************************************************************/
#define COM_REMAP_RESERVED0_MASK                                                                   0xfffffffe   /*!< RESERVED0 */ 
#define COM_REMAP_RESERVED0_SHIFT                                                                  1  
#define COM_REMAP_REMAP_EN_MASK                                                                    0x00000001   /*!< REMAP_EN */ 
#define COM_REMAP_REMAP_EN_SHIFT                                                                   0  
/****************************************************************************
* com_mgt :: COM_STATUS 
***************************************************************************/
#define COM_STATUS_RESERVED0_MASK                                                                  0xfffffffc   /*!< RESERVED0 */ 
#define COM_STATUS_RESERVED0_SHIFT                                                                 2  
#define COM_STATUS_BOOT_EN_IN_MASK                                                                 0x00000002   /*!< BOOT_EN_IN */ 
#define COM_STATUS_BOOT_EN_IN_SHIFT                                                                1  
#define COM_STATUS_BURN_IN_MASK                                                                    0x00000001   /*!< BURN_IN */ 
#define COM_STATUS_BURN_IN_SHIFT                                                                   0  
/****************************************************************************
* com_mgt :: PCR_RST_CTR 
***************************************************************************/
#define PCR_RST_CTR_QSFP_SRST_EN_MASK                                                              0x00000020   /*!< QSFP_SRST_EN */ 
#define PCR_RST_CTR_QSFP_SRST_EN_SHIFT                                                             5  
#define PCR_RST_CTR_SPIF_SRST_EN_MASK                                                              0x00000010   /*!< SPIF_SRST_EN */ 
#define PCR_RST_CTR_SPIF_SRST_EN_SHIFT                                                             4  
#define PCR_RST_CTR_M0P0_SRST_EN_MASK                                                              0x00000001   /*!< M0P0_SRST_EN */ 
#define PCR_RST_CTR_M0P0_SRST_EN_SHIFT                                                             0  
/****************************************************************************
* spif_amba :: SPIF_CTRL 
***************************************************************************/
#define SPIF_CTRL_SPIFEN_MASK                                                                      0x00000001   /*!< SPIFEN */ 
#define SPIF_CTRL_SPIFEN_SHIFT                                                                     0  
/****************************************************************************
* blackhawk_millenio_com_amba :: CHIP_TOP_CHIP_OPT_CONFIG 
***************************************************************************/
#define CHIP_TOP_CHIP_OPT_CONFIG_MAN_LPMODE_EN_MASK                                                0x00001000   /*!< MAN_LPMODE_EN */ 
#define CHIP_TOP_CHIP_OPT_CONFIG_MAN_LPMODE_EN_SHIFT                                               12  
#define CHIP_TOP_CHIP_OPT_CONFIG_LPMODE_POLARITY_MASK                                              0x00000400   /*!< LPMODE_POLARITY */ 
#define CHIP_TOP_CHIP_OPT_CONFIG_LPMODE_POLARITY_SHIFT                                             10  
#define CHIP_TOP_CHIP_OPT_CONFIG_MAN_LPMODE_MASK                                                   0x00000010   /*!< MAN_LPMODE */ 
#define CHIP_TOP_CHIP_OPT_CONFIG_MAN_LPMODE_SHIFT                                                  4  
/****************************************************************************
* blackhawk_millenio_com_amba :: CHIP_TOP_PMD_STATUS_REGISTER 
***************************************************************************/
#define CHIP_TOP_PMD_STATUS_REGISTER_OPTLPMODE_MASK                                                0x00000400   /*!< OPTLPMODE */ 
#define CHIP_TOP_PMD_STATUS_REGISTER_OPTLPMODE_SHIFT                                               10  
/****************************************************************************
* blackhawk_millenio_com_amba :: MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0 
***************************************************************************/
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_RESERVED0_MASK                                  0x0000f800   /*!< RESERVED0 */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_RESERVED0_SHIFT                                 11  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_MBOX_MSGOUT_INTR_EN_MASK              0x00000400   /*!< MICRO_RMI_MBOX_MSGOUT_INTR_EN */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_MBOX_MSGOUT_INTR_EN_SHIFT             10  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_M0P_SYSTEMRESETREQ_INTR_EN_MASK       0x00000200   /*!< MICRO_RMI_M0P_SYSTEMRESETREQ_INTR_EN */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_M0P_SYSTEMRESETREQ_INTR_EN_SHIFT      9  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_M0P_LOCKUP_INTR_EN_MASK               0x00000100   /*!< MICRO_RMI_M0P_LOCKUP_INTR_EN */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_M0P_LOCKUP_INTR_EN_SHIFT              8  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_RESERVED1_MASK                                  0x00000080   /*!< RESERVED1 */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_RESERVED1_SHIFT                                 7  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_DR_ECC_MULTIROW_ERR_INTR_EN_MASK      0x00000040   /*!< MICRO_RMI_DR_ECC_MULTIROW_ERR_INTR_EN */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_DR_ECC_MULTIROW_ERR_INTR_EN_SHIFT     6  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_DR_ECC_UNCORR_ERR_INTR_EN_MASK        0x00000020   /*!< MICRO_RMI_DR_ECC_UNCORR_ERR_INTR_EN */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_DR_ECC_UNCORR_ERR_INTR_EN_SHIFT       5  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_DR_ECC_CORR_ERR_INTR_EN_MASK          0x00000010   /*!< MICRO_RMI_DR_ECC_CORR_ERR_INTR_EN */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_DR_ECC_CORR_ERR_INTR_EN_SHIFT         4  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_RESERVED2_MASK                                  0x00000008   /*!< RESERVED2 */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_RESERVED2_SHIFT                                 3  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_CR_ECC_MULTIROW_ERR_INTR_EN_MASK      0x00000004   /*!< MICRO_RMI_CR_ECC_MULTIROW_ERR_INTR_EN */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_CR_ECC_MULTIROW_ERR_INTR_EN_SHIFT     2  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_CR_ECC_UNCORR_ERR_INTR_EN_MASK        0x00000002   /*!< MICRO_RMI_CR_ECC_UNCORR_ERR_INTR_EN */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_CR_ECC_UNCORR_ERR_INTR_EN_SHIFT       1  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_CR_ECC_CORR_ERR_INTR_EN_MASK          0x00000001   /*!< MICRO_RMI_CR_ECC_CORR_ERR_INTR_EN */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_CONTROL0_MICRO_RMI_CR_ECC_CORR_ERR_INTR_EN_SHIFT         0  
/****************************************************************************
* blackhawk_millenio_com_amba :: MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0 
***************************************************************************/
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_RESERVED0_MASK                                   0x0000f800   /*!< RESERVED0 */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_RESERVED0_SHIFT                                  11  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_MBOX_MSGOUT_STATUS_OR_MASK             0x00000400   /*!< MICRO_RMI_MBOX_MSGOUT_STATUS_OR */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_MBOX_MSGOUT_STATUS_OR_SHIFT            10  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_M0P_SYSTEMRESETREQ_STATUS_OR_MASK      0x00000200   /*!< MICRO_RMI_M0P_SYSTEMRESETREQ_STATUS_OR */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_M0P_SYSTEMRESETREQ_STATUS_OR_SHIFT     9  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_M0P_LOCKUP_STATUS_OR_MASK              0x00000100   /*!< MICRO_RMI_M0P_LOCKUP_STATUS_OR */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_M0P_LOCKUP_STATUS_OR_SHIFT             8  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_RESERVED1_MASK                                   0x00000080   /*!< RESERVED1 */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_RESERVED1_SHIFT                                  7  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_DR_ECC_MULTIROW_ERR_STATUS_MASK        0x00000040   /*!< MICRO_RMI_DR_ECC_MULTIROW_ERR_STATUS */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_DR_ECC_MULTIROW_ERR_STATUS_SHIFT       6  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_DR_ECC_UNCORR_ERR_STATUS_MASK          0x00000020   /*!< MICRO_RMI_DR_ECC_UNCORR_ERR_STATUS */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_DR_ECC_UNCORR_ERR_STATUS_SHIFT         5  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_DR_ECC_CORR_ERR_STATUS_MASK            0x00000010   /*!< MICRO_RMI_DR_ECC_CORR_ERR_STATUS */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_DR_ECC_CORR_ERR_STATUS_SHIFT           4  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_RESERVED2_MASK                                   0x00000008   /*!< RESERVED2 */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_RESERVED2_SHIFT                                  3  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_CR_ECC_MULTIROW_ERR_STATUS_MASK        0x00000004   /*!< MICRO_RMI_CR_ECC_MULTIROW_ERR_STATUS */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_CR_ECC_MULTIROW_ERR_STATUS_SHIFT       2  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_CR_ECC_UNCORR_ERR_STATUS_MASK          0x00000002   /*!< MICRO_RMI_CR_ECC_UNCORR_ERR_STATUS */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_CR_ECC_UNCORR_ERR_STATUS_SHIFT         1  
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_CR_ECC_CORR_ERR_STATUS_MASK            0x00000001   /*!< MICRO_RMI_CR_ECC_CORR_ERR_STATUS */ 
#define MICRO_C_RMI_MILLENIO_RMI_EXT_INTR_STATUS0_MICRO_RMI_CR_ECC_CORR_ERR_STATUS_SHIFT           0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: AMS_RX_MILLENIO_RX_CONTROL_6 
***************************************************************************/
#define AMS_RX_MILLENIO_RX_CONTROL_6_AMS_RX_RXCLK32_EN_MASK                                        0x00000100   /*!< AMS_RX_RXCLK32_EN */ 
#define AMS_RX_MILLENIO_RX_CONTROL_6_AMS_RX_RXCLK32_EN_SHIFT                                       8  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TLB_RX_MILLENIO_PRBS_CHK_CONFIG 
***************************************************************************/
#define TLB_RX_MILLENIO_PRBS_CHK_CONFIG_PRBS_CHK_MODE_SEL_MSB_MASK                                 0x00001000   /*!< PRBS_CHK_MODE_SEL_MSB */ 
#define TLB_RX_MILLENIO_PRBS_CHK_CONFIG_PRBS_CHK_MODE_SEL_MSB_SHIFT                                12  
#define TLB_RX_MILLENIO_PRBS_CHK_CONFIG_PRBS_CHK_MODE_SEL_MASK                                     0x0000000e   /*!< PRBS_CHK_MODE_SEL */ 
#define TLB_RX_MILLENIO_PRBS_CHK_CONFIG_PRBS_CHK_MODE_SEL_SHIFT                                    1  
#define TLB_RX_MILLENIO_PRBS_CHK_CONFIG_PRBS_CHK_EN_MASK                                           0x00000001   /*!< PRBS_CHK_EN */ 
#define TLB_RX_MILLENIO_PRBS_CHK_CONFIG_PRBS_CHK_EN_SHIFT                                          0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TLB_RX_MILLENIO_TLB_RX_MISC_CONFIG 
***************************************************************************/
#define TLB_RX_MILLENIO_TLB_RX_MISC_CONFIG_RX_PMD_DP_INVERT_MASK                                   0x00000001   /*!< RX_PMD_DP_INVERT */ 
#define TLB_RX_MILLENIO_TLB_RX_MISC_CONFIG_RX_PMD_DP_INVERT_SHIFT                                  0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TLB_TX_MILLENIO_PATT_GEN_CONFIG 
***************************************************************************/
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG_RESERVED0_MASK                                             0x0000003e   /*!< RESERVED0 */ 
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG_RESERVED0_SHIFT                                            1  
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG_PATT_GEN_START_POS_MASK                                    0x0000f000   /*!< PATT_GEN_START_POS */ 
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG_PATT_GEN_START_POS_SHIFT                                   12  
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG_PATT_GEN_STOP_POS_MASK                                     0x00000f00   /*!< PATT_GEN_STOP_POS */ 
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG_PATT_GEN_STOP_POS_SHIFT                                    8  
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG_PAM4_TX_JP03B_PATT_EN_MASK                                 0x00000080   /*!< PAM4_TX_JP03B_PATT_EN */ 
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG_PAM4_TX_JP03B_PATT_EN_SHIFT                                7  
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG_PAM4_TX_LINEARITY_PATT_EN_MASK                             0x00000040   /*!< PAM4_TX_LINEARITY_PATT_EN */ 
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG_PAM4_TX_LINEARITY_PATT_EN_SHIFT                            6  
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG_PATT_GEN_EN_MASK                                           0x00000001   /*!< PATT_GEN_EN */ 
#define TLB_TX_MILLENIO_PATT_GEN_CONFIG_PATT_GEN_EN_SHIFT                                          0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TLB_TX_MILLENIO_PRBS_GEN_CONFIG 
***************************************************************************/
#define TLB_TX_MILLENIO_PRBS_GEN_CONFIG_PRBS_GEN_MODE_SEL_MSB_MASK                                 0x00001000   /*!< PRBS_GEN_MODE_SEL_MSB */ 
#define TLB_TX_MILLENIO_PRBS_GEN_CONFIG_PRBS_GEN_MODE_SEL_MSB_SHIFT                                12  
#define TLB_TX_MILLENIO_PRBS_GEN_CONFIG_PRBS_GEN_MODE_SEL_MASK                                     0x0000000e   /*!< PRBS_GEN_MODE_SEL */ 
#define TLB_TX_MILLENIO_PRBS_GEN_CONFIG_PRBS_GEN_MODE_SEL_SHIFT                                    1  
#define TLB_TX_MILLENIO_PRBS_GEN_CONFIG_PRBS_GEN_EN_MASK                                           0x00000001   /*!< PRBS_GEN_EN */ 
#define TLB_TX_MILLENIO_PRBS_GEN_CONFIG_PRBS_GEN_EN_SHIFT                                          0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TLB_TX_MILLENIO_TLB_TX_MISC_CONFIG 
***************************************************************************/
#define TLB_TX_MILLENIO_TLB_TX_MISC_CONFIG_TX_PMD_DP_INVERT_MASK                                   0x00000001   /*!< TX_PMD_DP_INVERT */ 
#define TLB_TX_MILLENIO_TLB_TX_MISC_CONFIG_TX_PMD_DP_INVERT_SHIFT                                  0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0 
***************************************************************************/
#define TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0_RESERVED0_MASK                                        0x0000fff0   /*!< RESERVED0 */ 
#define TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0_RESERVED0_SHIFT                                       4  
#define TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0_PAM4_TX_SYMBOL_BIT_SWAP_MASK                          0x00000008   /*!< PAM4_TX_SYMBOL_BIT_SWAP */ 
#define TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0_PAM4_TX_SYMBOL_BIT_SWAP_SHIFT                         3  
#define TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0_TX_SCRAMBLER_EN_MASK                                  0x00000004   /*!< TX_SCRAMBLER_EN */ 
#define TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0_TX_SCRAMBLER_EN_SHIFT                                 2  
#define TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0_PAM4_PRECODER_EN_MASK                                 0x00000002   /*!< PAM4_PRECODER_EN */ 
#define TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0_PAM4_PRECODER_EN_SHIFT                                1  
#define TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0_PAM4_GRAY_ENC_EN_MASK                                 0x00000001   /*!< PAM4_GRAY_ENC_EN */ 
#define TLB_TX_MILLENIO_TLB_TX_PAM4_CONFIG_0_PAM4_GRAY_ENC_EN_SHIFT                                0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TX_FED_MILLENIO_TXFIR_TAP_CONTROL0 
***************************************************************************/
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL0_TXFIR_TAP_LOAD_MASK                                     0x00000800   /*!< TXFIR_TAP_LOAD */ 
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL0_TXFIR_TAP_LOAD_SHIFT                                    11  
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL0_TXFIR_TAP0_COEFF_MASK                                   0x000001ff   /*!< TXFIR_TAP0_COEFF */ 
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL0_TXFIR_TAP0_COEFF_SHIFT                                  0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TX_FED_MILLENIO_TXFIR_TAP_CONTROL1 
***************************************************************************/
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL1_RESERVED0_MASK                                          0x0000fe00   /*!< RESERVED0 */ 
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL1_RESERVED0_SHIFT                                         9  
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL1_TXFIR_TAP1_COEFF_MASK                                   0x000001ff   /*!< TXFIR_TAP1_COEFF */ 
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL1_TXFIR_TAP1_COEFF_SHIFT                                  0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TX_FED_MILLENIO_TXFIR_TAP_CONTROL2 
***************************************************************************/
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL2_RESERVED0_MASK                                          0x0000fe00   /*!< RESERVED0 */ 
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL2_RESERVED0_SHIFT                                         9  
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL2_TXFIR_TAP2_COEFF_MASK                                   0x000001ff   /*!< TXFIR_TAP2_COEFF */ 
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL2_TXFIR_TAP2_COEFF_SHIFT                                  0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TX_FED_MILLENIO_TXFIR_TAP_CONTROL3 
***************************************************************************/
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL3_RESERVED0_MASK                                          0x0000fe00   /*!< RESERVED0 */ 
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL3_RESERVED0_SHIFT                                         9  
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL3_TXFIR_TAP3_COEFF_MASK                                   0x000001ff   /*!< TXFIR_TAP3_COEFF */ 
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL3_TXFIR_TAP3_COEFF_SHIFT                                  0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TX_FED_MILLENIO_TXFIR_TAP_CONTROL4 
***************************************************************************/
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL4_RESERVED0_MASK                                          0x0000fe00   /*!< RESERVED0 */ 
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL4_RESERVED0_SHIFT                                         9  
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL4_TXFIR_TAP4_COEFF_MASK                                   0x000001ff   /*!< TXFIR_TAP4_COEFF */ 
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL4_TXFIR_TAP4_COEFF_SHIFT                                  0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TX_FED_MILLENIO_TXFIR_TAP_CONTROL5 
***************************************************************************/
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL5_RESERVED0_MASK                                          0x0000fe00   /*!< RESERVED0 */ 
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL5_RESERVED0_SHIFT                                         9  
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL5_TXFIR_TAP5_COEFF_MASK                                   0x000001ff   /*!< TXFIR_TAP5_COEFF */ 
#define TX_FED_MILLENIO_TXFIR_TAP_CONTROL5_TXFIR_TAP5_COEFF_SHIFT                                  0  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TX_PI_MILLENIO_TX_PI_CONTROL_0 
***************************************************************************/
#define TX_PI_MILLENIO_TX_PI_CONTROL_0_TX_PI_EN_MASK                                               0x00000001   /*!< TX_PI_EN */ 
#define TX_PI_MILLENIO_TX_PI_CONTROL_0_TX_PI_EN_SHIFT                                              0  
#define TX_PI_MILLENIO_TX_PI_CONTROL_0_TX_PI_FREQ_OVERRIDE_EN_MASK                                 0x00000008   /*!< TX_PI_FREQ_OVERRIDE_EN */ 
#define TX_PI_MILLENIO_TX_PI_CONTROL_0_TX_PI_FREQ_OVERRIDE_EN_SHIFT                                3  
/****************************************************************************
* blackhawk_millenio_lane_amba :: TX_PI_MILLENIO_TX_PI_CONTROL_1 
***************************************************************************/
#define TX_PI_MILLENIO_TX_PI_CONTROL_1_TX_PI_FREQ_OVERRIDE_VAL_MASK                                0x00007fff   /*!< TX_PI_FREQ_OVERRIDE_VAL */ 
#define TX_PI_MILLENIO_TX_PI_CONTROL_1_TX_PI_FREQ_OVERRIDE_VAL_SHIFT                               0  
/****************************************************************************
* top_pam_amba :: ADC_CAL_ADC_CAL_CTRL_REG 
***************************************************************************/
#define ADC_CAL_ADC_CAL_CTRL_REG_ADC_CAL_START_MASK                                                0x00008000   /*!< ADC_CAL_START */ 
#define ADC_CAL_ADC_CAL_CTRL_REG_ADC_CAL_START_SHIFT                                               15  
#define ADC_CAL_ADC_CAL_CTRL_REG_PLL_LOCK_DET_OVRD_MASK                                            0x00004000   /*!< PLL_LOCK_DET_OVRD */ 
#define ADC_CAL_ADC_CAL_CTRL_REG_PLL_LOCK_DET_OVRD_SHIFT                                           14  
#define ADC_CAL_ADC_CAL_CTRL_REG_POL_INV_MASK                                                      0x00002000   /*!< POL_INV */ 
#define ADC_CAL_ADC_CAL_CTRL_REG_POL_INV_SHIFT                                                     13  
#define ADC_CAL_ADC_CAL_CTRL_REG_SINGLE_CAL_MASK                                                   0x00001000   /*!< SINGLE_CAL */ 
#define ADC_CAL_ADC_CAL_CTRL_REG_SINGLE_CAL_SHIFT                                                  12  
#define ADC_CAL_ADC_CAL_CTRL_REG_SUB_ADC_NUM_MASK                                                  0x00000fc0   /*!< SUB_ADC_NUM */ 
#define ADC_CAL_ADC_CAL_CTRL_REG_SUB_ADC_NUM_SHIFT                                                 6  
#define ADC_CAL_ADC_CAL_CTRL_REG_AVG_MODE_MASK                                                     0x00000030   /*!< AVG_MODE */ 
#define ADC_CAL_ADC_CAL_CTRL_REG_AVG_MODE_SHIFT                                                    4  
#define ADC_CAL_ADC_CAL_CTRL_REG_LATCH_SUB_ADCS_MASK                                               0x00000008   /*!< LATCH_SUB_ADCS */ 
#define ADC_CAL_ADC_CAL_CTRL_REG_LATCH_SUB_ADCS_SHIFT                                              3  
#define ADC_CAL_ADC_CAL_CTRL_REG_CLR_SUB_ADCS_MASK                                                 0x00000004   /*!< CLR_SUB_ADCS */ 
#define ADC_CAL_ADC_CAL_CTRL_REG_CLR_SUB_ADCS_SHIFT                                                2  
#define ADC_CAL_ADC_CAL_CTRL_REG_LATCH_VCODES_MASK                                                 0x00000002   /*!< LATCH_VCODES */ 
#define ADC_CAL_ADC_CAL_CTRL_REG_LATCH_VCODES_SHIFT                                                1  
#define ADC_CAL_ADC_CAL_CTRL_REG_CLR_VCODES_MASK                                                   0x00000001   /*!< CLR_VCODES */ 
#define ADC_CAL_ADC_CAL_CTRL_REG_CLR_VCODES_SHIFT                                                  0  
/****************************************************************************
* top_pam_amba :: ADC_CAL_ADC_CAL_STAT_REG 
***************************************************************************/
#define ADC_CAL_ADC_CAL_STAT_REG_ADC_CAL_DONE_STATUS_MASK                                          0x00008000   /*!< ADC_CAL_DONE_STATUS */ 
#define ADC_CAL_ADC_CAL_STAT_REG_ADC_CAL_DONE_STATUS_SHIFT                                         15  
#define ADC_CAL_ADC_CAL_STAT_REG_RESERVED0_MASK                                                    0x00007fff   /*!< RESERVED0 */ 
#define ADC_CAL_ADC_CAL_STAT_REG_RESERVED0_SHIFT                                                   0  
/****************************************************************************
* top_pam_amba :: AMS_TX_PAM_TX_CONTROL_2 
***************************************************************************/
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_ELEC_IDLE_AUX_MASK                                          0x00008000   /*!< AMS_TX_ELEC_IDLE_AUX */ 
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_ELEC_IDLE_AUX_SHIFT                                         15  
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_SPARE_46_40_MASK                                            0x00007f00   /*!< AMS_TX_SPARE_46_40 */ 
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_SPARE_46_40_SHIFT                                           8  
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_DRIVER_RES_CAL_MASK                                         0x000000c0   /*!< AMS_TX_DRIVER_RES_CAL */ 
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_DRIVER_RES_CAL_SHIFT                                        6  
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_TEST_DATA_MASK                                              0x00000030   /*!< AMS_TX_TEST_DATA */ 
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_TEST_DATA_SHIFT                                             4  
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_SLEW_RATE_MASK                                              0x00000008   /*!< AMS_TX_SLEW_RATE */ 
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_SLEW_RATE_SHIFT                                             3  
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_SPARE_34_MASK                                               0x00000004   /*!< AMS_TX_SPARE_34 */ 
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_SPARE_34_SHIFT                                              2  
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_HPF_CTRL_MASK                                               0x00000003   /*!< AMS_TX_HPF_CTRL */ 
#define AMS_TX_PAM_TX_CONTROL_2_AMS_TX_HPF_CTRL_SHIFT                                              0  
/****************************************************************************
* top_pam_amba :: ANA_PLL_ANA_PLL_CTRL_13 
***************************************************************************/
#define ANA_PLL_ANA_PLL_CTRL_13_BG_RES_MASK                                                        0x0000000f   /*!< BG_RES */ 
#define ANA_PLL_ANA_PLL_CTRL_13_BG_RES_SHIFT                                                       0  
#define ANA_PLL_ANA_PLL_CTRL_13_BG_RESCAL_OVRD_VAL_MASK                                            0x000000f0   /*!< BG_RESCAL_OVRD_VAL */ 
#define ANA_PLL_ANA_PLL_CTRL_13_BG_RESCAL_OVRD_VAL_SHIFT                                           4  
#define ANA_PLL_ANA_PLL_CTRL_13_BG_TEST_MASK                                                       0x00000300   /*!< BG_TEST */ 
#define ANA_PLL_ANA_PLL_CTRL_13_BG_TEST_SHIFT                                                      8  
#define ANA_PLL_ANA_PLL_CTRL_13_TEST_CH_DIV_MASK                                                   0x00001c00   /*!< TEST_CH_DIV */ 
#define ANA_PLL_ANA_PLL_CTRL_13_TEST_CH_DIV_SHIFT                                                  10  
#define ANA_PLL_ANA_PLL_CTRL_13_BG_VDDR_MASK                                                       0x00002000   /*!< BG_VDDR */ 
#define ANA_PLL_ANA_PLL_CTRL_13_BG_VDDR_SHIFT                                                      13  
#define ANA_PLL_ANA_PLL_CTRL_13_RESERVED0_MASK                                                     0x0000c000   /*!< RESERVED0 */ 
#define ANA_PLL_ANA_PLL_CTRL_13_RESERVED0_SHIFT                                                    14  
/****************************************************************************
* top_pam_amba :: ANA_PLL_ANA_PLL_CTRL_17 
***************************************************************************/
#define ANA_PLL_ANA_PLL_CTRL_17_RESERVED0_MASK                                                     0x0000f800   /*!< RESERVED0 */ 
#define ANA_PLL_ANA_PLL_CTRL_17_RESERVED0_SHIFT                                                    11  
#define ANA_PLL_ANA_PLL_CTRL_17_TEST_CH_SEL_MASK                                                   0x00000400   /*!< TEST_CH_SEL */ 
#define ANA_PLL_ANA_PLL_CTRL_17_TEST_CH_SEL_SHIFT                                                  10  
#define ANA_PLL_ANA_PLL_CTRL_17_PFD_OFFSET_CTRL_MASK                                               0x00000300   /*!< PFD_OFFSET_CTRL */ 
#define ANA_PLL_ANA_PLL_CTRL_17_PFD_OFFSET_CTRL_SHIFT                                              8  
#define ANA_PLL_ANA_PLL_CTRL_17_PFD_REF_OFFSET_MASK                                                0x00000080   /*!< PFD_REF_OFFSET */ 
#define ANA_PLL_ANA_PLL_CTRL_17_PFD_REF_OFFSET_SHIFT                                               7  
#define ANA_PLL_ANA_PLL_CTRL_17_PFD_FB_OFFSET_MASK                                                 0x00000040   /*!< PFD_FB_OFFSET */ 
#define ANA_PLL_ANA_PLL_CTRL_17_PFD_FB_OFFSET_SHIFT                                                6  
#define ANA_PLL_ANA_PLL_CTRL_17_BG_REFLADDER1_MASK                                                 0x00000038   /*!< BG_REFLADDER1 */ 
#define ANA_PLL_ANA_PLL_CTRL_17_BG_REFLADDER1_SHIFT                                                3  
#define ANA_PLL_ANA_PLL_CTRL_17_BG_REFLADDER0_MASK                                                 0x00000007   /*!< BG_REFLADDER0 */ 
#define ANA_PLL_ANA_PLL_CTRL_17_BG_REFLADDER0_SHIFT                                                0  
/****************************************************************************
* top_pam_amba :: ANA_PLL_ANA_PLL_CTRL_3 
***************************************************************************/
#define ANA_PLL_ANA_PLL_CTRL_3_RESERVED0_MASK                                                      0x0000f000   /*!< RESERVED0 */ 
#define ANA_PLL_ANA_PLL_CTRL_3_RESERVED0_SHIFT                                                     12  
#define ANA_PLL_ANA_PLL_CTRL_3_SDM_NDIV_FRAC_11_0_MASK                                             0x00000fff   /*!< SDM_NDIV_FRAC_11_0 */ 
#define ANA_PLL_ANA_PLL_CTRL_3_SDM_NDIV_FRAC_11_0_SHIFT                                            0  
/****************************************************************************
* top_pam_amba :: ANA_PLL_ANA_PLL_CTRL_4 
***************************************************************************/
#define ANA_PLL_ANA_PLL_CTRL_4_SDM_NDIV_INT_MASK                                                   0x0000ffc0   /*!< SDM_NDIV_INT */ 
#define ANA_PLL_ANA_PLL_CTRL_4_SDM_NDIV_INT_SHIFT                                                  6  
#define ANA_PLL_ANA_PLL_CTRL_4_SDM_NDIV_FRAC_17_12_MASK                                            0x0000003f   /*!< SDM_NDIV_FRAC_17_12 */ 
#define ANA_PLL_ANA_PLL_CTRL_4_SDM_NDIV_FRAC_17_12_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: ANA_PLL_ANA_PLL_CTRL_5 
***************************************************************************/
#define ANA_PLL_ANA_PLL_CTRL_5_ANA_PLL_RSVD_76_76_MASK                                             0x00000040   /*!< ANA_PLL_RSVD_76_76 */ 
#define ANA_PLL_ANA_PLL_CTRL_5_ANA_PLL_RSVD_76_76_SHIFT                                            6  
#define ANA_PLL_ANA_PLL_CTRL_9_TEST_SEL_MASK                                                       0x00001c00   /*!< TEST_SEL */ 
#define ANA_PLL_ANA_PLL_CTRL_9_TEST_SEL_SHIFT                                                      10  
/****************************************************************************
* top_pam_amba :: ANA_RX_ANA_RX_CTRL_1 
***************************************************************************/
#define ANA_RX_ANA_RX_CTRL_1_ENB_CLK32T_MASK                                                       0x00000400   /*!< ENB_CLK32T */ 
#define ANA_RX_ANA_RX_CTRL_1_ENB_CLK32T_SHIFT                                                      10  
#define ANA_RX_ANA_RX_CTRL_1_CTRL_32T_48T_TEST_MASK                                                0x00000800   /*!< CTRL_32T_48T_TEST */ 
#define ANA_RX_ANA_RX_CTRL_1_CTRL_32T_48T_TEST_SHIFT                                               11  
#define ANA_RX_ANA_RX_CTRL_3_EN_RX_TEST_CLK_MASK                                                   0x00000200   /*!< EN_RX_TEST_CLK */ 
#define ANA_RX_ANA_RX_CTRL_3_EN_RX_TEST_CLK_SHIFT                                                  9  
#define ANA_RX_ANA_RX_CTRL_4_ANA_RX_RSVD_75_71_MASK                                                0x00007c00   /*!< ANA_RX_RSVD_75_71 */ 
#define ANA_RX_ANA_RX_CTRL_4_ANA_RX_RSVD_75_71_SHIFT                                               10  
/****************************************************************************
* top_pam_amba :: ANA_RX_ANA_RX_CTRL_MISC_0 
***************************************************************************/
#define ANA_RX_ANA_RX_CTRL_MISC_0_RESERVED0_MASK                                                   0x00008000   /*!< RESERVED0 */ 
#define ANA_RX_ANA_RX_CTRL_MISC_0_RESERVED0_SHIFT                                                  15  
#define ANA_RX_ANA_RX_CTRL_MISC_0_RX_PGAC_GN_OVRD_VAL_MASK                                         0x00007f00   /*!< RX_PGAC_GN_OVRD_VAL */ 
#define ANA_RX_ANA_RX_CTRL_MISC_0_RX_PGAC_GN_OVRD_VAL_SHIFT                                        8  
#define ANA_RX_ANA_RX_CTRL_MISC_0_RESERVED1_MASK                                                   0x000000c0   /*!< RESERVED1 */ 
#define ANA_RX_ANA_RX_CTRL_MISC_0_RESERVED1_SHIFT                                                  6  
#define ANA_RX_ANA_RX_CTRL_MISC_0_RX_ADCDIV_RSTB_MASK                                              0x00000020   /*!< RX_ADCDIV_RSTB */ 
#define ANA_RX_ANA_RX_CTRL_MISC_0_RX_ADCDIV_RSTB_SHIFT                                             5  
#define ANA_RX_ANA_RX_CTRL_MISC_0_RX_PGAC_PEAKNC_MASK                                              0x0000001f   /*!< RX_PGAC_PEAKNC */ 
#define ANA_RX_ANA_RX_CTRL_MISC_0_RX_PGAC_PEAKNC_SHIFT                                             0  
/****************************************************************************
* top_pam_amba :: ANA_RX_ANA_RX_CTRL_MISC_1 
***************************************************************************/
#define ANA_RX_ANA_RX_CTRL_MISC_1_RESERVED0_MASK                                                   0x0000ff00   /*!< RESERVED0 */ 
#define ANA_RX_ANA_RX_CTRL_MISC_1_RESERVED0_SHIFT                                                  8  
#define ANA_RX_ANA_RX_CTRL_MISC_1_RX_PGAC_PEAK2NC_MASK                                             0x000000e0   /*!< RX_PGAC_PEAK2NC */ 
#define ANA_RX_ANA_RX_CTRL_MISC_1_RX_PGAC_PEAK2NC_SHIFT                                            5  
#define ANA_RX_ANA_RX_CTRL_MISC_1_RX_PGAC_GBST_MASK                                                0x0000001f   /*!< RX_PGAC_GBST */ 
#define ANA_RX_ANA_RX_CTRL_MISC_1_RX_PGAC_GBST_SHIFT                                               0  
/****************************************************************************
* top_pam_amba :: CAPMEM_CM_CFG 
***************************************************************************/
#define CAPMEM_CM_CFG_RESERVED0_MASK                                                               0xffffc000   /*!< RESERVED0 */ 
#define CAPMEM_CM_CFG_RESERVED0_SHIFT                                                              14  
#define CAPMEM_CM_CFG_SRC_SEL_MASK                                                                 0x00002000   /*!< SRC_SEL */ 
#define CAPMEM_CM_CFG_SRC_SEL_SHIFT                                                                13  
#define CAPMEM_CM_CFG_FRM_MODE_MASK                                                                0x00001000   /*!< FRM_MODE */ 
#define CAPMEM_CM_CFG_FRM_MODE_SHIFT                                                               12  
#define CAPMEM_CM_CFG_SAMP_LEN_MASK                                                                0x00000fff   /*!< SAMP_LEN */ 
#define CAPMEM_CM_CFG_SAMP_LEN_SHIFT                                                               0  
/****************************************************************************
* top_pam_amba :: CAPMEM_CM_CTRL 
***************************************************************************/
#define CAPMEM_CM_CTRL_RESERVED0_MASK                                                              0xfffffffc   /*!< RESERVED0 */ 
#define CAPMEM_CM_CTRL_RESERVED0_SHIFT                                                             2  
#define CAPMEM_CM_CTRL_FRM_CAP_EN_MASK                                                             0x00000002   /*!< FRM_CAP_EN */ 
#define CAPMEM_CM_CTRL_FRM_CAP_EN_SHIFT                                                            1  
#define CAPMEM_CM_CTRL_CAP_EN_MASK                                                                 0x00000001   /*!< CAP_EN */ 
#define CAPMEM_CM_CTRL_CAP_EN_SHIFT                                                                0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_CONTROL1_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_CONTROL1_REG_PD_DEBUG_MASK                                                  0x00001000   /*!< PD_DEBUG */ 
#define CDR_MD_CDR_PMD_CONTROL1_REG_PD_DEBUG_SHIFT                                                 12  
#define CDR_MD_CDR_PMD_CONTROL1_REG_EN_ONLY2STP_MASK                                               0x00000020   /*!< EN_ONLY2STP */ 
#define CDR_MD_CDR_PMD_CONTROL1_REG_EN_ONLY2STP_SHIFT                                              5  
#define CDR_MD_CDR_PMD_CONTROL1_REG_DEBUG_LATCH_MASK                                               0x00000004   /*!< DEBUG_LATCH */ 
#define CDR_MD_CDR_PMD_CONTROL1_REG_DEBUG_LATCH_SHIFT                                              2  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_INTEG_CONTROL2_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_INTEG_CONTROL2_REG_RESERVED0_MASK                                           0x0000fc00   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_INTEG_CONTROL2_REG_RESERVED0_SHIFT                                          10  
#define CDR_MD_CDR_PMD_INTEG_CONTROL2_REG_KP_QUATER_STEP_MASK                                      0x00000200   /*!< KP_QUATER_STEP */ 
#define CDR_MD_CDR_PMD_INTEG_CONTROL2_REG_KP_QUATER_STEP_SHIFT                                     9  
#define CDR_MD_CDR_PMD_INTEG_CONTROL2_REG_KP_HALF_STEP_MASK                                        0x00000100   /*!< KP_HALF_STEP */ 
#define CDR_MD_CDR_PMD_INTEG_CONTROL2_REG_KP_HALF_STEP_SHIFT                                       8  
#define CDR_MD_CDR_PMD_INTEG_CONTROL2_REG_BW_INTEG_MASK                                            0x000000f0   /*!< BW_INTEG */ 
#define CDR_MD_CDR_PMD_INTEG_CONTROL2_REG_BW_INTEG_SHIFT                                           4  
#define CDR_MD_CDR_PMD_INTEG_CONTROL2_REG_BW_PROP_MASK                                             0x0000000f   /*!< BW_PROP */ 
#define CDR_MD_CDR_PMD_INTEG_CONTROL2_REG_BW_PROP_SHIFT                                            0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG_RESERVED0_MASK                                          0x00008000   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG_RESERVED0_SHIFT                                         15  
#define CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG_PRECODE_EN_MASK                                         0x00004000   /*!< PRECODE_EN */ 
#define CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG_PRECODE_EN_SHIFT                                        14  
#define CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG_CHG_DECISION_SGN_MASK                                   0x00002000   /*!< CHG_DECISION_SGN */ 
#define CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG_CHG_DECISION_SGN_SHIFT                                  13  
#define CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG_BIAS_REG_MASK                                           0x00001fe0   /*!< BIAS_REG */ 
#define CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG_BIAS_REG_SHIFT                                          5  
#define CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG_MAINTAP_MASK                                            0x0000001f   /*!< MAINTAP */ 
#define CDR_MD_CDR_PMD_PH_DET_CONTROL1_REG_MAINTAP_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_PH_DET_CONTROL2_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_PH_DET_CONTROL2_REG_SLC_THRES1_MASK                                         0x0000fe00   /*!< SLC_THRES1 */ 
#define CDR_MD_CDR_PMD_PH_DET_CONTROL2_REG_SLC_THRES1_SHIFT                                        9  
#define CDR_MD_CDR_PMD_PH_DET_CONTROL2_REG_SLC_THRES0_MASK                                         0x000001fc   /*!< SLC_THRES0 */ 
#define CDR_MD_CDR_PMD_PH_DET_CONTROL2_REG_SLC_THRES0_SHIFT                                        2  
#define CDR_MD_CDR_PMD_PH_DET_CONTROL2_REG_PH_DET_MODE_MASK                                        0x00000003   /*!< PH_DET_MODE */ 
#define CDR_MD_CDR_PMD_PH_DET_CONTROL2_REG_PH_DET_MODE_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_PH_DET_DBG1_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_PH_DET_DBG1_REG_CAP_A2D_START_MASK                                          0x00008000   /*!< CAP_A2D_START */ 
#define CDR_MD_CDR_PMD_PH_DET_DBG1_REG_CAP_A2D_START_SHIFT                                         15  
#define CDR_MD_CDR_PMD_PH_DET_DBG1_REG_RESERVED0_MASK                                              0x00006000   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_PH_DET_DBG1_REG_RESERVED0_SHIFT                                             13  
#define CDR_MD_CDR_PMD_PH_DET_DBG1_REG_CHN_SEL_MASK                                                0x00001c00   /*!< CHN_SEL */ 
#define CDR_MD_CDR_PMD_PH_DET_DBG1_REG_CHN_SEL_SHIFT                                               10  
#define CDR_MD_CDR_PMD_PH_DET_DBG1_REG_CAP_A2D_LEN_MASK                                            0x000003ff   /*!< CAP_A2D_LEN */ 
#define CDR_MD_CDR_PMD_PH_DET_DBG1_REG_CAP_A2D_LEN_SHIFT                                           0  
#define CDR_MD_CDR_PMD_PI_CONTROL1_REG_PI_LATCH_STAT_MASK                                          0x00000400   /*!< PI_LATCH_STAT */ 
#define CDR_MD_CDR_PMD_PI_CONTROL1_REG_PI_LATCH_STAT_SHIFT                                         10  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_PI_STAT1_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_PI_STAT1_REG_RESERVED0_MASK                                                 0x0000fffc   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_PI_STAT1_REG_RESERVED0_SHIFT                                                2  
#define CDR_MD_CDR_PMD_PI_STAT1_REG_PI_VAL_STAT_65_64_MASK                                         0x00000003   /*!< PI_VAL_STAT_65_64 */ 
#define CDR_MD_CDR_PMD_PI_STAT1_REG_PI_VAL_STAT_65_64_SHIFT                                        0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_PI_STAT2_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_PI_STAT2_REG_PI_VAL_STAT_63_48_MASK                                         0x0000ffff   /*!< PI_VAL_STAT_63_48 */ 
#define CDR_MD_CDR_PMD_PI_STAT2_REG_PI_VAL_STAT_63_48_SHIFT                                        0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_PI_STAT3_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_PI_STAT3_REG_PI_VAL_STAT_47_32_MASK                                         0x0000ffff   /*!< PI_VAL_STAT_47_32 */ 
#define CDR_MD_CDR_PMD_PI_STAT3_REG_PI_VAL_STAT_47_32_SHIFT                                        0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_PI_STAT4_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_PI_STAT4_REG_PI_VAL_STAT_31_16_MASK                                         0x0000ffff   /*!< PI_VAL_STAT_31_16 */ 
#define CDR_MD_CDR_PMD_PI_STAT4_REG_PI_VAL_STAT_31_16_SHIFT                                        0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_PI_STAT5_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_PI_STAT5_REG_PI_VAL_STAT_15_0_MASK                                          0x0000ffff   /*!< PI_VAL_STAT_15_0 */ 
#define CDR_MD_CDR_PMD_PI_STAT5_REG_PI_VAL_STAT_15_0_SHIFT                                         0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_SKEW_CONTROL14_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_SKEW_CONTROL14_REG_RESERVED0_MASK                                           0x0000fffc   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_SKEW_CONTROL14_REG_RESERVED0_SHIFT                                          2  
#define CDR_MD_CDR_PMD_SKEW_CONTROL14_REG_PH_ADJ_LOOP_REF0_EN_MASK                                 0x00000002   /*!< PH_ADJ_LOOP_REF0_EN */ 
#define CDR_MD_CDR_PMD_SKEW_CONTROL14_REG_PH_ADJ_LOOP_REF0_EN_SHIFT                                1  
#define CDR_MD_CDR_PMD_SKEW_CONTROL14_REG_PH_ADJ_UPDAT_STAT_MASK                                   0x00000001   /*!< PH_ADJ_UPDAT_STAT */ 
#define CDR_MD_CDR_PMD_SKEW_CONTROL14_REG_PH_ADJ_UPDAT_STAT_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_SKEW_STAT1_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_SKEW_STAT1_REG_RESERVED0_MASK                                               0x0000c000   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT1_REG_RESERVED0_SHIFT                                              14  
#define CDR_MD_CDR_PMD_SKEW_STAT1_REG_PH_ADJ_CH1_A3_MASK                                           0x00003f00   /*!< PH_ADJ_CH1_A3 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT1_REG_PH_ADJ_CH1_A3_SHIFT                                          8  
#define CDR_MD_CDR_PMD_SKEW_STAT1_REG_RESERVED1_MASK                                               0x000000c0   /*!< RESERVED1 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT1_REG_RESERVED1_SHIFT                                              6  
#define CDR_MD_CDR_PMD_SKEW_STAT1_REG_PH_ADJ_CH0_A3_MASK                                           0x0000003f   /*!< PH_ADJ_CH0_A3 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT1_REG_PH_ADJ_CH0_A3_SHIFT                                          0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_SKEW_STAT2_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_SKEW_STAT2_REG_RESERVED0_MASK                                               0x0000c000   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT2_REG_RESERVED0_SHIFT                                              14  
#define CDR_MD_CDR_PMD_SKEW_STAT2_REG_PH_ADJ_CH1_A2_MASK                                           0x00003f00   /*!< PH_ADJ_CH1_A2 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT2_REG_PH_ADJ_CH1_A2_SHIFT                                          8  
#define CDR_MD_CDR_PMD_SKEW_STAT2_REG_RESERVED1_MASK                                               0x000000c0   /*!< RESERVED1 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT2_REG_RESERVED1_SHIFT                                              6  
#define CDR_MD_CDR_PMD_SKEW_STAT2_REG_PH_ADJ_CH0_A2_MASK                                           0x0000003f   /*!< PH_ADJ_CH0_A2 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT2_REG_PH_ADJ_CH0_A2_SHIFT                                          0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_SKEW_STAT3_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_SKEW_STAT3_REG_RESERVED0_MASK                                               0x0000c000   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT3_REG_RESERVED0_SHIFT                                              14  
#define CDR_MD_CDR_PMD_SKEW_STAT3_REG_PH_ADJ_CH1_A1_MASK                                           0x00003f00   /*!< PH_ADJ_CH1_A1 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT3_REG_PH_ADJ_CH1_A1_SHIFT                                          8  
#define CDR_MD_CDR_PMD_SKEW_STAT3_REG_RESERVED1_MASK                                               0x000000c0   /*!< RESERVED1 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT3_REG_RESERVED1_SHIFT                                              6  
#define CDR_MD_CDR_PMD_SKEW_STAT3_REG_PH_ADJ_CH0_A1_MASK                                           0x0000003f   /*!< PH_ADJ_CH0_A1 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT3_REG_PH_ADJ_CH0_A1_SHIFT                                          0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_SKEW_STAT4_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_SKEW_STAT4_REG_RESERVED0_MASK                                               0x0000c000   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT4_REG_RESERVED0_SHIFT                                              14  
#define CDR_MD_CDR_PMD_SKEW_STAT4_REG_PH_ADJ_CH1_A0_MASK                                           0x00003f00   /*!< PH_ADJ_CH1_A0 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT4_REG_PH_ADJ_CH1_A0_SHIFT                                          8  
#define CDR_MD_CDR_PMD_SKEW_STAT4_REG_RESERVED1_MASK                                               0x000000c0   /*!< RESERVED1 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT4_REG_RESERVED1_SHIFT                                              6  
#define CDR_MD_CDR_PMD_SKEW_STAT4_REG_PH_ADJ_CH0_A0_MASK                                           0x0000003f   /*!< PH_ADJ_CH0_A0 */ 
#define CDR_MD_CDR_PMD_SKEW_STAT4_REG_PH_ADJ_CH0_A0_SHIFT                                          0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT11_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT11_REG_RESERVED0_MASK                                                   0x0000fffe   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_STAT11_REG_RESERVED0_SHIFT                                                  1  
#define CDR_MD_CDR_PMD_STAT11_REG_CAP_A2D_DONE_MASK                                                0x00000001   /*!< CAP_A2D_DONE */ 
#define CDR_MD_CDR_PMD_STAT11_REG_CAP_A2D_DONE_SHIFT                                               0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT13_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT13_REG_RESERVED0_MASK                                                   0x0000ffc0   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_STAT13_REG_RESERVED0_SHIFT                                                  6  
#define CDR_MD_CDR_PMD_STAT13_REG_CAP_A2D_ACC0_MSB_MASK                                            0x0000003f   /*!< CAP_A2D_ACC0_MSB */ 
#define CDR_MD_CDR_PMD_STAT13_REG_CAP_A2D_ACC0_MSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT14_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT14_REG_CAP_A2D_ACC0_LSB_MASK                                            0x0000ffff   /*!< CAP_A2D_ACC0_LSB */ 
#define CDR_MD_CDR_PMD_STAT14_REG_CAP_A2D_ACC0_LSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT15_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT15_REG_RESERVED0_MASK                                                   0x0000ffc0   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_STAT15_REG_RESERVED0_SHIFT                                                  6  
#define CDR_MD_CDR_PMD_STAT15_REG_CAP_A2D_ACC1_MSB_MASK                                            0x0000003f   /*!< CAP_A2D_ACC1_MSB */ 
#define CDR_MD_CDR_PMD_STAT15_REG_CAP_A2D_ACC1_MSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT16_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT16_REG_CAP_A2D_ACC1_LSB_MASK                                            0x0000ffff   /*!< CAP_A2D_ACC1_LSB */ 
#define CDR_MD_CDR_PMD_STAT16_REG_CAP_A2D_ACC1_LSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT17_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT17_REG_RESERVED0_MASK                                                   0x0000ffc0   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_STAT17_REG_RESERVED0_SHIFT                                                  6  
#define CDR_MD_CDR_PMD_STAT17_REG_CAP_A2D_ACC2_MSB_MASK                                            0x0000003f   /*!< CAP_A2D_ACC2_MSB */ 
#define CDR_MD_CDR_PMD_STAT17_REG_CAP_A2D_ACC2_MSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT18_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT18_REG_CAP_A2D_ACC2_LSB_MASK                                            0x0000ffff   /*!< CAP_A2D_ACC2_LSB */ 
#define CDR_MD_CDR_PMD_STAT18_REG_CAP_A2D_ACC2_LSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT19_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT19_REG_RESERVED0_MASK                                                   0x0000ffc0   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_STAT19_REG_RESERVED0_SHIFT                                                  6  
#define CDR_MD_CDR_PMD_STAT19_REG_CAP_A2D_ACC3_MSB_MASK                                            0x0000003f   /*!< CAP_A2D_ACC3_MSB */ 
#define CDR_MD_CDR_PMD_STAT19_REG_CAP_A2D_ACC3_MSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT1_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT1_REG_DBG_INTEG_VAL_31_16_MASK                                          0x0000ffff   /*!< DBG_INTEG_VAL_31_16 */ 
#define CDR_MD_CDR_PMD_STAT1_REG_DBG_INTEG_VAL_31_16_SHIFT                                         0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT20_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT20_REG_CAP_A2D_ACC3_LSB_MASK                                            0x0000ffff   /*!< CAP_A2D_ACC3_LSB */ 
#define CDR_MD_CDR_PMD_STAT20_REG_CAP_A2D_ACC3_LSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT21_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT21_REG_RESERVED0_MASK                                                   0x0000ffc0   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_STAT21_REG_RESERVED0_SHIFT                                                  6  
#define CDR_MD_CDR_PMD_STAT21_REG_CAP_A2D_ACC4_MSB_MASK                                            0x0000003f   /*!< CAP_A2D_ACC4_MSB */ 
#define CDR_MD_CDR_PMD_STAT21_REG_CAP_A2D_ACC4_MSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT22_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT22_REG_CAP_A2D_ACC4_LSB_MASK                                            0x0000ffff   /*!< CAP_A2D_ACC4_LSB */ 
#define CDR_MD_CDR_PMD_STAT22_REG_CAP_A2D_ACC4_LSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT23_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT23_REG_RESERVED0_MASK                                                   0x0000ffc0   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_STAT23_REG_RESERVED0_SHIFT                                                  6  
#define CDR_MD_CDR_PMD_STAT23_REG_CAP_A2D_ACC5_MSB_MASK                                            0x0000003f   /*!< CAP_A2D_ACC5_MSB */ 
#define CDR_MD_CDR_PMD_STAT23_REG_CAP_A2D_ACC5_MSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT24_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT24_REG_CAP_A2D_ACC5_LSB_MASK                                            0x0000ffff   /*!< CAP_A2D_ACC5_LSB */ 
#define CDR_MD_CDR_PMD_STAT24_REG_CAP_A2D_ACC5_LSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT25_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT25_REG_RESERVED0_MASK                                                   0x0000ffc0   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_STAT25_REG_RESERVED0_SHIFT                                                  6  
#define CDR_MD_CDR_PMD_STAT25_REG_CAP_A2D_ACC6_MSB_MASK                                            0x0000003f   /*!< CAP_A2D_ACC6_MSB */ 
#define CDR_MD_CDR_PMD_STAT25_REG_CAP_A2D_ACC6_MSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT26_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT26_REG_CAP_A2D_ACC6_LSB_MASK                                            0x0000ffff   /*!< CAP_A2D_ACC6_LSB */ 
#define CDR_MD_CDR_PMD_STAT26_REG_CAP_A2D_ACC6_LSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT27_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT27_REG_RESERVED0_MASK                                                   0x0000ffc0   /*!< RESERVED0 */ 
#define CDR_MD_CDR_PMD_STAT27_REG_RESERVED0_SHIFT                                                  6  
#define CDR_MD_CDR_PMD_STAT27_REG_CAP_A2D_ACC7_MSB_MASK                                            0x0000003f   /*!< CAP_A2D_ACC7_MSB */ 
#define CDR_MD_CDR_PMD_STAT27_REG_CAP_A2D_ACC7_MSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT28_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT28_REG_CAP_A2D_ACC7_LSB_MASK                                            0x0000ffff   /*!< CAP_A2D_ACC7_LSB */ 
#define CDR_MD_CDR_PMD_STAT28_REG_CAP_A2D_ACC7_LSB_SHIFT                                           0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT2_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT2_REG_DBG_INTEG_VAL_15_0_MASK                                           0x0000ffff   /*!< DBG_INTEG_VAL_15_0 */ 
#define CDR_MD_CDR_PMD_STAT2_REG_DBG_INTEG_VAL_15_0_SHIFT                                          0  
/****************************************************************************
* top_pam_amba :: CDR_MD_CDR_PMD_STAT5_REG 
***************************************************************************/
#define CDR_MD_CDR_PMD_STAT5_REG_DBG_TOTAL_PH_ERR_VAL_LSB_MASK                                     0x0000ffff   /*!< DBG_TOTAL_PH_ERR_VAL_LSB */ 
#define CDR_MD_CDR_PMD_STAT5_REG_DBG_TOTAL_PH_ERR_VAL_LSB_SHIFT                                    0   
/****************************************************************************
* top_pam_amba :: CL73_USERB1_CL73_SOFTAN_0 
***************************************************************************/
#define CL73_USERB1_CL73_SOFTAN_0_SOFTAN_FEC_RSFEC_ENABLE_MASK                                     0x00000008   /*!< SOFTAN_FEC_RSFEC_ENABLE */ 
#define CL73_USERB1_CL73_SOFTAN_0_SOFTAN_FEC_RSFEC_ENABLE_SHIFT                                    3  
#define CL73_USERB1_CL73_SOFTAN_0_SOFTAN_FEC_BASER_ENABLE_MASK                                     0x00000004   /*!< SOFTAN_FEC_BASER_ENABLE */ 
#define CL73_USERB1_CL73_SOFTAN_0_SOFTAN_FEC_BASER_ENABLE_SHIFT                                    2  
/****************************************************************************
* top_pam_amba :: COMMON_PAM4_GLB_RESET_CONTROL 
***************************************************************************/
#define COMMON_PAM4_GLB_RESET_CONTROL_RESERVED0_MASK                                               0x0000ff80   /*!< RESERVED0 */ 
#define COMMON_PAM4_GLB_RESET_CONTROL_RESERVED0_SHIFT                                              7  
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP_TXD_RSTB_TX_ANA_MASK                                     0x00000040   /*!< TOP_TXD_RSTB_TX_ANA */ 
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP_TXD_RSTB_TX_ANA_SHIFT                                    6  
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP_TXD_RSTB_TX_DATAPATH_MASK                                0x00000020   /*!< TOP_TXD_RSTB_TX_DATAPATH */ 
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP_TXD_RSTB_TX_DATAPATH_SHIFT                               5  
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP_TXD_RSTB_TX_GLOBAL_MASK                                  0x00000010   /*!< TOP_TXD_RSTB_TX_GLOBAL */ 
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP_TXD_RSTB_TX_GLOBAL_SHIFT                                 4  
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP_RXD_RSTB_RX_ANA_MASK                                     0x00000008   /*!< TOP_RXD_RSTB_RX_ANA */ 
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP_RXD_RSTB_RX_ANA_SHIFT                                    3  
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP_RXD_RSTB_RX_DATAPATH_MASK                                0x00000004   /*!< TOP_RXD_RSTB_RX_DATAPATH */ 
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP_RXD_RSTB_RX_DATAPATH_SHIFT                               2  
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP_RXD_RSTB_RX_GLOBAL_MASK                                  0x00000002   /*!< TOP_RXD_RSTB_RX_GLOBAL */ 
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP_RXD_RSTB_RX_GLOBAL_SHIFT                                 1  
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP__RSTB_ALL_GLOBAL_MASK                                    0x00000001   /*!< TOP__RSTB_ALL_GLOBAL */ 
#define COMMON_PAM4_GLB_RESET_CONTROL_TOP__RSTB_ALL_GLOBAL_SHIFT                                   0  
/****************************************************************************
* top_pam_amba :: EQ_POST_EQ_POST_SWAP_CTL_CSR 
***************************************************************************/
#define EQ_POST_EQ_POST_SWAP_CTL_CSR_RESERVED0_MASK                                                0x0000ffe0   /*!< RESERVED0 */ 
#define EQ_POST_EQ_POST_SWAP_CTL_CSR_RESERVED0_SHIFT                                               5  
#define EQ_POST_EQ_POST_SWAP_CTL_CSR_MD_EQ_POST_SWAP_96BIT_SWAP_MASK                               0x00000010   /*!< MD_EQ_POST_SWAP_96BIT_SWAP */ 
#define EQ_POST_EQ_POST_SWAP_CTL_CSR_MD_EQ_POST_SWAP_96BIT_SWAP_SHIFT                              4  
#define EQ_POST_EQ_POST_SWAP_CTL_CSR_RESERVED1_MASK                                                0x00000008   /*!< RESERVED1 */ 
#define EQ_POST_EQ_POST_SWAP_CTL_CSR_RESERVED1_SHIFT                                               3  
#define EQ_POST_EQ_POST_SWAP_CTL_CSR_MD_EQ_POST_SWAP_2BIT_SWAP_MASK                                0x00000004   /*!< MD_EQ_POST_SWAP_2BIT_SWAP */ 
#define EQ_POST_EQ_POST_SWAP_CTL_CSR_MD_EQ_POST_SWAP_2BIT_SWAP_SHIFT                               2  
#define EQ_POST_EQ_POST_SWAP_CTL_CSR_MD_EQ_POST_SWAP_INVERT_MASK                                   0x00000002   /*!< MD_EQ_POST_SWAP_INVERT */ 
#define EQ_POST_EQ_POST_SWAP_CTL_CSR_MD_EQ_POST_SWAP_INVERT_SHIFT                                  1  
#define EQ_POST_EQ_POST_SWAP_CTL_CSR_MD_EQ_POST_SWAP_DEGRAY_MASK                                   0x00000001   /*!< MD_EQ_POST_SWAP_DEGRAY */ 
#define EQ_POST_EQ_POST_SWAP_CTL_CSR_MD_EQ_POST_SWAP_DEGRAY_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: EQ_POST_NDFE_CSR_0 
***************************************************************************/
#define EQ_POST_NDFE_CSR_0_RESERVED0_MASK                                                          0x0000ffc0   /*!< RESERVED0 */ 
#define EQ_POST_NDFE_CSR_0_RESERVED0_SHIFT                                                         6  
#define EQ_POST_NDFE_CSR_0_NDFE_ADAPT_DIS_MASK                                                     0x00000020   /*!< NDFE_ADAPT_DIS */ 
#define EQ_POST_NDFE_CSR_0_NDFE_ADAPT_DIS_SHIFT                                                    5  
#define EQ_POST_NDFE_CSR_0_NDFE_STAT_UPDT_MASK                                                     0x00000010   /*!< NDFE_STAT_UPDT */ 
#define EQ_POST_NDFE_CSR_0_NDFE_STAT_UPDT_SHIFT                                                    4  
#define EQ_POST_NDFE_CSR_0_NDFE_CFG_WSTB_MASK                                                      0x00000008   /*!< NDFE_CFG_WSTB */ 
#define EQ_POST_NDFE_CSR_0_NDFE_CFG_WSTB_SHIFT                                                     3  
#define EQ_POST_NDFE_CSR_0_NDFE_ENABLE_MASK                                                        0x00000004   /*!< NDFE_ENABLE */ 
#define EQ_POST_NDFE_CSR_0_NDFE_ENABLE_SHIFT                                                       2  
#define EQ_POST_NDFE_CSR_0_NDFE_SW_RSTN_MASK                                                       0x00000002   /*!< NDFE_SW_RSTN */ 
#define EQ_POST_NDFE_CSR_0_NDFE_SW_RSTN_SHIFT                                                      1  
#define EQ_POST_NDFE_CSR_0_NDFE_CLK_DIS_MASK                                                       0x00000001   /*!< NDFE_CLK_DIS */ 
#define EQ_POST_NDFE_CSR_0_NDFE_CLK_DIS_SHIFT                                                      0  
/****************************************************************************
* top_pam_amba :: EQ_POST_NDFE_LUT_0 
***************************************************************************/
#define EQ_POST_NDFE_LUT_0_RESERVED0_MASK                                                          0x0000f000   /*!< RESERVED0 */ 
#define EQ_POST_NDFE_LUT_0_RESERVED0_SHIFT                                                         12  
#define EQ_POST_NDFE_LUT_0_NDFE_LUT_RDAT_LO_MASK                                                   0x00000c00   /*!< NDFE_LUT_RDAT_LO */ 
#define EQ_POST_NDFE_LUT_0_NDFE_LUT_RDAT_LO_SHIFT                                                  10  
#define EQ_POST_NDFE_LUT_0_NDFE_LUT_WDAT_LO_MASK                                                   0x00000300   /*!< NDFE_LUT_WDAT_LO */ 
#define EQ_POST_NDFE_LUT_0_NDFE_LUT_WDAT_LO_SHIFT                                                  8  
#define EQ_POST_NDFE_LUT_0_RESERVED1_MASK                                                          0x000000e0   /*!< RESERVED1 */ 
#define EQ_POST_NDFE_LUT_0_RESERVED1_SHIFT                                                         5  
#define EQ_POST_NDFE_LUT_0_NDFE_LUT_WSTB_MASK                                                      0x00000010   /*!< NDFE_LUT_WSTB */ 
#define EQ_POST_NDFE_LUT_0_NDFE_LUT_WSTB_SHIFT                                                     4  
#define EQ_POST_NDFE_LUT_0_NDFE_LUT_RESET_MASK                                                     0x00000008   /*!< NDFE_LUT_RESET */ 
#define EQ_POST_NDFE_LUT_0_NDFE_LUT_RESET_SHIFT                                                    3  
#define EQ_POST_NDFE_LUT_0_NDFE_LUT_ADDR_MASK                                                      0x00000007   /*!< NDFE_LUT_ADDR */ 
#define EQ_POST_NDFE_LUT_0_NDFE_LUT_ADDR_SHIFT                                                     0  
/****************************************************************************
* top_pam_amba :: EQ_EQ_CTRL_0 
***************************************************************************/
#define EQ_EQ_CTRL_0_EQ_BYPASS_MASK                                                                0x00008000   /*!< EQ_BYPASS */ 
#define EQ_EQ_CTRL_0_EQ_BYPASS_SHIFT                                                               15  
#define EQ_EQ_CTRL_0_BYPASS_DPC_MASK                                                               0x00004000   /*!< BYPASS_DPC */ 
#define EQ_EQ_CTRL_0_BYPASS_DPC_SHIFT                                                              14  
#define EQ_EQ_CTRL_0_ESLICING_MODE_MASK                                                            0x00002000   /*!< ESLICING_MODE */ 
#define EQ_EQ_CTRL_0_ESLICING_MODE_SHIFT                                                           13  
#define EQ_EQ_CTRL_0_PAM4_MODE_MASK                                                                0x00001000   /*!< PAM4_MODE */ 
#define EQ_EQ_CTRL_0_PAM4_MODE_SHIFT                                                               12  
#define EQ_EQ_CTRL_0_DBG_ENABLE_DGC_MASK                                                           0x00000800   /*!< DBG_ENABLE_DGC */ 
#define EQ_EQ_CTRL_0_DBG_ENABLE_DGC_SHIFT                                                          11  
#define EQ_EQ_CTRL_0_SINGLE_LMS_MASK                                                               0x00000400   /*!< SINGLE_LMS */ 
#define EQ_EQ_CTRL_0_SINGLE_LMS_SHIFT                                                              10  
#define EQ_EQ_CTRL_0_EXTENDED_PAM2_MODE_MASK                                                       0x00000200   /*!< EXTENDED_PAM2_MODE */ 
#define EQ_EQ_CTRL_0_EXTENDED_PAM2_MODE_SHIFT                                                      9  
#define EQ_EQ_CTRL_0_EQ_FFE_TAP_SEL_MASK                                                           0x000001c0   /*!< EQ_FFE_TAP_SEL */ 
#define EQ_EQ_CTRL_0_EQ_FFE_TAP_SEL_SHIFT                                                          6  
#define EQ_EQ_CTRL_0_DC_WANDER_ENABLE_MASK                                                         0x00000020   /*!< DC_WANDER_ENABLE */ 
#define EQ_EQ_CTRL_0_DC_WANDER_ENABLE_SHIFT                                                        5  
#define EQ_EQ_CTRL_0_DC_WANDER_FREEZE_MASK                                                         0x00000010   /*!< DC_WANDER_FREEZE */ 
#define EQ_EQ_CTRL_0_DC_WANDER_FREEZE_SHIFT                                                        4  
#define EQ_EQ_CTRL_0_DC_WANDER_MU_MASK                                                             0x0000000e   /*!< DC_WANDER_MU */ 
#define EQ_EQ_CTRL_0_DC_WANDER_MU_SHIFT                                                            1  
#define EQ_EQ_CTRL_0_RESERVED0_MASK                                                                0x00000001   /*!< RESERVED0 */ 
#define EQ_EQ_CTRL_0_RESERVED0_SHIFT                                                               0  
#define EQ_EQ_MSE_CTRL_0_MSE_STROBE_MASK                                                           0x00000010   /*!< MSE_STROBE */ 
#define EQ_EQ_MSE_CTRL_0_MSE_STROBE_SHIFT                                                          4  
#define EQ_EQ_MSE_CTRL_1_MSE_LV_MASK                                                               0x00000007   /*!< MSE_LV */ 
#define EQ_EQ_MSE_CTRL_1_MSE_LV_SHIFT                                                              0  
/****************************************************************************
* top_pam_amba :: EQ_LMS_CTRL_0 
***************************************************************************/
#define EQ_LMS_CTRL_0_CAPTURE_MEMORY_EN_MASK                                                       0x00000010   /*!< CAPTURE_MEMORY_EN */ 
#define EQ_LMS_CTRL_0_CAPTURE_MEMORY_EN_SHIFT                                                      4  
#define EQ_LMS_CTRL_0_LMS_MAIN_FFE_MU_MASK                                                         0x0000000f   /*!< LMS_MAIN_FFE_MU */ 
#define EQ_LMS_CTRL_0_LMS_MAIN_FFE_MU_SHIFT                                                        0  
/****************************************************************************
* top_pam_amba :: EQ_LMS_CTRL_2 
***************************************************************************/
#define EQ_LMS_CTRL_2_RESERVED0_MASK                                                               0x0000fff8   /*!< RESERVED0 */ 
#define EQ_LMS_CTRL_2_RESERVED0_SHIFT                                                              3  
#define EQ_LMS_CTRL_2_SLICER_THRES_UPDATE_EN_MASK                                                  0x00000004   /*!< SLICER_THRES_UPDATE_EN */ 
#define EQ_LMS_CTRL_2_SLICER_THRES_UPDATE_EN_SHIFT                                                 2  
#define EQ_LMS_CTRL_2_SLICER_THRES_UPDATE_P_MASK                                                   0x00000002   /*!< SLICER_THRES_UPDATE_P */ 
#define EQ_LMS_CTRL_2_SLICER_THRES_UPDATE_P_SHIFT                                                  1  
#define EQ_LMS_CTRL_2_LMS_STROBE_MASK                                                              0x00000001   /*!< LMS_STROBE */ 
#define EQ_LMS_CTRL_2_LMS_STROBE_SHIFT                                                             0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_LMS_CTRL_0 
***************************************************************************/
#define EQ_SLICE_SLICE_LMS_CTRL_0_RESERVED0_MASK                                                   0x00008000   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_LMS_CTRL_0_RESERVED0_SHIFT                                                  15  
#define EQ_SLICE_SLICE_LMS_CTRL_0_LMS_RD_SELECT_MASK                                               0x00004000   /*!< LMS_RD_SELECT */ 
#define EQ_SLICE_SLICE_LMS_CTRL_0_LMS_RD_SELECT_SHIFT                                              14  
#define EQ_SLICE_SLICE_LMS_CTRL_0_RESERVED1_MASK                                                   0x00003000   /*!< RESERVED1 */ 
#define EQ_SLICE_SLICE_LMS_CTRL_0_RESERVED1_SHIFT                                                  12  
#define EQ_SLICE_SLICE_LMS_CTRL_0_LMS_COEF_UPDATE_DIS_MASK                                         0x00000800   /*!< LMS_COEF_UPDATE_DIS */ 
#define EQ_SLICE_SLICE_LMS_CTRL_0_LMS_COEF_UPDATE_DIS_SHIFT                                        11  
#define EQ_SLICE_SLICE_LMS_CTRL_0_LMS_WR_P_MASK                                                    0x00000400   /*!< LMS_WR_P */ 
#define EQ_SLICE_SLICE_LMS_CTRL_0_LMS_WR_P_SHIFT                                                   10  
#define EQ_SLICE_SLICE_LMS_CTRL_0_LMS_LD_P_MASK                                                    0x00000200   /*!< LMS_LD_P */ 
#define EQ_SLICE_SLICE_LMS_CTRL_0_LMS_LD_P_SHIFT                                                   9  
#define EQ_SLICE_SLICE_LMS_CTRL_0_RESERVED2_MASK                                                   0x00000100   /*!< RESERVED2 */ 
#define EQ_SLICE_SLICE_LMS_CTRL_0_RESERVED2_SHIFT                                                  8  
#define EQ_SLICE_SLICE_LMS_CTRL_0_LMS_SNAPSHOT_SEL_MASK                                            0x00000080   /*!< LMS_SNAPSHOT_SEL */ 
#define EQ_SLICE_SLICE_LMS_CTRL_0_LMS_SNAPSHOT_SEL_SHIFT                                           7  
#define EQ_SLICE_SLICE_LMS_CTRL_0_MD_MSE_MODE_MASK                                                 0x00000060   /*!< MD_MSE_MODE */ 
#define EQ_SLICE_SLICE_LMS_CTRL_0_MD_MSE_MODE_SHIFT                                                5  
#define EQ_SLICE_SLICE_LMS_CTRL_0_LMS_ADDR_MASK                                                    0x0000001f   /*!< LMS_ADDR */ 
#define EQ_SLICE_SLICE_LMS_CTRL_0_LMS_ADDR_SHIFT                                                   0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_LMS_STAT_0 
***************************************************************************/
#define EQ_SLICE_SLICE_LMS_STAT_0_LMS_MFFE_RD_DATA_L_MASK                                          0x0000ffff   /*!< LMS_MFFE_RD_DATA_L */ 
#define EQ_SLICE_SLICE_LMS_STAT_0_LMS_MFFE_RD_DATA_L_SHIFT                                         0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_LMS_STAT_8 
***************************************************************************/
#define EQ_SLICE_SLICE_LMS_STAT_8_LMS_MFFE_RD_DATA_H_MASK                                          0x0000ffff   /*!< LMS_MFFE_RD_DATA_H */ 
#define EQ_SLICE_SLICE_LMS_STAT_8_LMS_MFFE_RD_DATA_H_SHIFT                                         0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_SYM0_VAL 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_SYM0_VAL_SLICER_SYM0_VAL_4B_MASK                                     0x0000f000   /*!< SLICER_SYM0_VAL_4B */ 
#define EQ_SLICE_SLICE_SLICER_SYM0_VAL_SLICER_SYM0_VAL_4B_SHIFT                                    12  
#define EQ_SLICE_SLICE_SLICER_SYM0_VAL_RESERVED0_MASK                                              0x00000c00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_SYM0_VAL_RESERVED0_SHIFT                                             10  
#define EQ_SLICE_SLICE_SLICER_SYM0_VAL_SLICER_SYM0_VAL_MASK                                        0x000003ff   /*!< SLICER_SYM0_VAL */ 
#define EQ_SLICE_SLICE_SLICER_SYM0_VAL_SLICER_SYM0_VAL_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_SYM1_VAL 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_SYM1_VAL_SLICER_SYM1_VAL_4B_MASK                                     0x0000f000   /*!< SLICER_SYM1_VAL_4B */ 
#define EQ_SLICE_SLICE_SLICER_SYM1_VAL_SLICER_SYM1_VAL_4B_SHIFT                                    12  
#define EQ_SLICE_SLICE_SLICER_SYM1_VAL_RESERVED0_MASK                                              0x00000c00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_SYM1_VAL_RESERVED0_SHIFT                                             10  
#define EQ_SLICE_SLICE_SLICER_SYM1_VAL_SLICER_SYM1_VAL_MASK                                        0x000003ff   /*!< SLICER_SYM1_VAL */ 
#define EQ_SLICE_SLICE_SLICER_SYM1_VAL_SLICER_SYM1_VAL_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_SYM2_VAL 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_SYM2_VAL_SLICER_SYM2_VAL_4B_MASK                                     0x0000f000   /*!< SLICER_SYM2_VAL_4B */ 
#define EQ_SLICE_SLICE_SLICER_SYM2_VAL_SLICER_SYM2_VAL_4B_SHIFT                                    12  
#define EQ_SLICE_SLICE_SLICER_SYM2_VAL_RESERVED0_MASK                                              0x00000c00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_SYM2_VAL_RESERVED0_SHIFT                                             10  
#define EQ_SLICE_SLICE_SLICER_SYM2_VAL_SLICER_SYM2_VAL_MASK                                        0x000003ff   /*!< SLICER_SYM2_VAL */ 
#define EQ_SLICE_SLICE_SLICER_SYM2_VAL_SLICER_SYM2_VAL_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_SYM3_VAL 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_SYM3_VAL_SLICER_SYM3_VAL_4B_MASK                                     0x0000f000   /*!< SLICER_SYM3_VAL_4B */ 
#define EQ_SLICE_SLICE_SLICER_SYM3_VAL_SLICER_SYM3_VAL_4B_SHIFT                                    12  
#define EQ_SLICE_SLICE_SLICER_SYM3_VAL_RESERVED0_MASK                                              0x00000c00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_SYM3_VAL_RESERVED0_SHIFT                                             10  
#define EQ_SLICE_SLICE_SLICER_SYM3_VAL_SLICER_SYM3_VAL_MASK                                        0x000003ff   /*!< SLICER_SYM3_VAL */ 
#define EQ_SLICE_SLICE_SLICER_SYM3_VAL_SLICER_SYM3_VAL_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_SYM4_VAL 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_SYM4_VAL_SLICER_SYM4_VAL_4B_MASK                                     0x0000f000   /*!< SLICER_SYM4_VAL_4B */ 
#define EQ_SLICE_SLICE_SLICER_SYM4_VAL_SLICER_SYM4_VAL_4B_SHIFT                                    12  
#define EQ_SLICE_SLICE_SLICER_SYM4_VAL_RESERVED0_MASK                                              0x00000c00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_SYM4_VAL_RESERVED0_SHIFT                                             10  
#define EQ_SLICE_SLICE_SLICER_SYM4_VAL_SLICER_SYM4_VAL_MASK                                        0x000003ff   /*!< SLICER_SYM4_VAL */ 
#define EQ_SLICE_SLICE_SLICER_SYM4_VAL_SLICER_SYM4_VAL_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_SYM5_VAL 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_SYM5_VAL_SLICER_SYM5_VAL_4B_MASK                                     0x0000f000   /*!< SLICER_SYM5_VAL_4B */ 
#define EQ_SLICE_SLICE_SLICER_SYM5_VAL_SLICER_SYM5_VAL_4B_SHIFT                                    12  
#define EQ_SLICE_SLICE_SLICER_SYM5_VAL_RESERVED0_MASK                                              0x00000c00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_SYM5_VAL_RESERVED0_SHIFT                                             10  
#define EQ_SLICE_SLICE_SLICER_SYM5_VAL_SLICER_SYM5_VAL_MASK                                        0x000003ff   /*!< SLICER_SYM5_VAL */ 
#define EQ_SLICE_SLICE_SLICER_SYM5_VAL_SLICER_SYM5_VAL_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_SYM6_VAL 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_SYM6_VAL_SLICER_SYM6_VAL_4B_MASK                                     0x0000f000   /*!< SLICER_SYM6_VAL_4B */ 
#define EQ_SLICE_SLICE_SLICER_SYM6_VAL_SLICER_SYM6_VAL_4B_SHIFT                                    12  
#define EQ_SLICE_SLICE_SLICER_SYM6_VAL_RESERVED0_MASK                                              0x00000c00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_SYM6_VAL_RESERVED0_SHIFT                                             10  
#define EQ_SLICE_SLICE_SLICER_SYM6_VAL_SLICER_SYM6_VAL_MASK                                        0x000003ff   /*!< SLICER_SYM6_VAL */ 
#define EQ_SLICE_SLICE_SLICER_SYM6_VAL_SLICER_SYM6_VAL_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_THRES_0 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_THRES_0_RESERVED0_MASK                                               0x0000fc00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_THRES_0_RESERVED0_SHIFT                                              10  
#define EQ_SLICE_SLICE_SLICER_THRES_0_SLICER_THRES_0_MASK                                          0x000003ff   /*!< SLICER_THRES_0 */ 
#define EQ_SLICE_SLICE_SLICER_THRES_0_SLICER_THRES_0_SHIFT                                         0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_THRES_1 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_THRES_1_RESERVED0_MASK                                               0x0000fc00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_THRES_1_RESERVED0_SHIFT                                              10  
#define EQ_SLICE_SLICE_SLICER_THRES_1_SLICER_THRES_1_MASK                                          0x000003ff   /*!< SLICER_THRES_1 */ 
#define EQ_SLICE_SLICE_SLICER_THRES_1_SLICER_THRES_1_SHIFT                                         0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_THRES_2 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_THRES_2_RESERVED0_MASK                                               0x0000fc00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_THRES_2_RESERVED0_SHIFT                                              10  
#define EQ_SLICE_SLICE_SLICER_THRES_2_SLICER_THRES_2_MASK                                          0x000003ff   /*!< SLICER_THRES_2 */ 
#define EQ_SLICE_SLICE_SLICER_THRES_2_SLICER_THRES_2_SHIFT                                         0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_THRES_3 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_THRES_3_RESERVED0_MASK                                               0x0000fc00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_THRES_3_RESERVED0_SHIFT                                              10  
#define EQ_SLICE_SLICE_SLICER_THRES_3_SLICER_THRES_3_MASK                                          0x000003ff   /*!< SLICER_THRES_3 */ 
#define EQ_SLICE_SLICE_SLICER_THRES_3_SLICER_THRES_3_SHIFT                                         0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_THRES_4 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_THRES_4_RESERVED0_MASK                                               0x0000fc00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_THRES_4_RESERVED0_SHIFT                                              10  
#define EQ_SLICE_SLICE_SLICER_THRES_4_SLICER_THRES_4_MASK                                          0x000003ff   /*!< SLICER_THRES_4 */ 
#define EQ_SLICE_SLICE_SLICER_THRES_4_SLICER_THRES_4_SHIFT                                         0  
/****************************************************************************
* top_pam_amba :: EQ_SLICE_SLICE_SLICER_THRES_5 
***************************************************************************/
#define EQ_SLICE_SLICE_SLICER_THRES_5_RESERVED0_MASK                                               0x0000fc00   /*!< RESERVED0 */ 
#define EQ_SLICE_SLICE_SLICER_THRES_5_RESERVED0_SHIFT                                              10  
#define EQ_SLICE_SLICE_SLICER_THRES_5_SLICER_THRES_5_MASK                                          0x000003ff   /*!< SLICER_THRES_5 */ 
#define EQ_SLICE_SLICE_SLICER_THRES_5_SLICER_THRES_5_SHIFT                                         0  
/****************************************************************************
* top_pam_amba :: IEEE0_AN_BLK_AN_CONTROL_REGISTER 
***************************************************************************/
#define IEEE0_AN_BLK_AN_CONTROL_REGISTER_RESTART_AUTO_NEGOTIATION_MASK                             0x00000200   /*!< RESTART_AUTO_NEGOTIATION */ 
#define IEEE0_AN_BLK_AN_CONTROL_REGISTER_RESTART_AUTO_NEGOTIATION_SHIFT                            9  
/****************************************************************************
* top_pam_amba :: LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_CONTROL_REGISTER_150 
***************************************************************************/
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_CONTROL_REGISTER_150_RESERVED0_MASK               0x0000fffc   /*!< RESERVED0 */ 
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_CONTROL_REGISTER_150_RESERVED0_SHIFT              2  
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_CONTROL_REGISTER_150_LINKTRN_IEEE_TRAINING_ENABLE_MASK 0x00000002   /*!< LINKTRN_IEEE_TRAINING_ENABLE */ 
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_CONTROL_REGISTER_150_LINKTRN_IEEE_TRAINING_ENABLE_SHIFT 1  
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_CONTROL_REGISTER_150_LINKTRN_IEEE_RESTART_TRAINING_MASK 0x00000001   /*!< LINKTRN_IEEE_RESTART_TRAINING */ 
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_CONTROL_REGISTER_150_LINKTRN_IEEE_RESTART_TRAINING_SHIFT 0  
/****************************************************************************
* top_pam_amba :: LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151 
***************************************************************************/
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151_RESERVED0_MASK                0x0000fff0   /*!< RESERVED0 */ 
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151_RESERVED0_SHIFT               4  
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151_LINKTRN_IEEE_TRAINING_FAILURE_MASK 0x00000008   /*!< LINKTRN_IEEE_TRAINING_FAILURE */ 
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151_LINKTRN_IEEE_TRAINING_FAILURE_SHIFT 3  
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151_LINKTRN_IEEE_TRAINING_STATUS_MASK 0x00000004   /*!< LINKTRN_IEEE_TRAINING_STATUS */ 
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151_LINKTRN_IEEE_TRAINING_STATUS_SHIFT 2  
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151_LINKTRN_IEEE_FRAME_LOCK_MASK  0x00000002   /*!< LINKTRN_IEEE_FRAME_LOCK */ 
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151_LINKTRN_IEEE_FRAME_LOCK_SHIFT 1  
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151_LINKTRN_IEEE_RECEIVER_STATUS_MASK 0x00000001   /*!< LINKTRN_IEEE_RECEIVER_STATUS */ 
#define LINKTRN_IEEE_TX_PAM_LINKTRNIT_BASE_R_PMD_STATUS_REGISTER_151_LINKTRN_IEEE_RECEIVER_STATUS_SHIFT 0  
/****************************************************************************
* top_pam_amba :: LINKTRN_USER_RX_PAM_LINKTRNUR_STATUS0_REGISTER 
***************************************************************************/
#define LINKTRN_USER_RX_PAM_LINKTRNUR_STATUS0_REGISTER_LINKTRN_REMOTE_RX_READY_MASK                0x00000002   /*!< LINKTRN_REMOTE_RX_READY */ 
#define LINKTRN_USER_RX_PAM_LINKTRNUR_STATUS0_REGISTER_LINKTRN_REMOTE_RX_READY_SHIFT               1  
/****************************************************************************
* top_pam_amba :: NGEN_NGEN_CTRL 
***************************************************************************/
#define NGEN_NGEN_CTRL_MD_ERR_INJ_EN_MASK                                                          0x00008000   /*!< MD_ERR_INJ_EN */ 
#define NGEN_NGEN_CTRL_MD_ERR_INJ_EN_SHIFT                                                         15  
#define NGEN_NGEN_CTRL_MD_STAT_LATCH_ALL_MASK                                                      0x00004000   /*!< MD_STAT_LATCH_ALL */ 
#define NGEN_NGEN_CTRL_MD_STAT_LATCH_ALL_SHIFT                                                     14  
#define NGEN_NGEN_CTRL_MD_STAT_CLR_ALL_MASK                                                        0x00002000   /*!< MD_STAT_CLR_ALL */ 
#define NGEN_NGEN_CTRL_MD_STAT_CLR_ALL_SHIFT                                                       13  
#define NGEN_NGEN_CTRL_MD_CNTR_CLR_ALL_MASK                                                        0x00001000   /*!< MD_CNTR_CLR_ALL */ 
#define NGEN_NGEN_CTRL_MD_CNTR_CLR_ALL_SHIFT                                                       12  
#define NGEN_NGEN_CTRL_MD_ERR_INJ_MODE_MASK                                                        0x0000000c   /*!< MD_ERR_INJ_MODE */ 
#define NGEN_NGEN_CTRL_MD_ERR_INJ_MODE_SHIFT                                                       2  
#define NGEN_NGEN_CTRL_MD_DET_NOISE_MASK                                                           0x00000002   /*!< MD_DET_NOISE */ 
#define NGEN_NGEN_CTRL_MD_DET_NOISE_SHIFT                                                          1  
#define NGEN_NGEN_CTRL_MD_BYPASS_NGEN_MASK                                                         0x00000001   /*!< MD_BYPASS_NGEN */ 
#define NGEN_NGEN_CTRL_MD_BYPASS_NGEN_SHIFT                                                        0  
/****************************************************************************
* top_pam_amba :: NGEN_NGEN_FRAME_LEN 
***************************************************************************/
#define NGEN_NGEN_FRAME_LEN_MD_ERR_INJ_FRAME_LEN_MASK                                              0x0000ffff   /*!< MD_ERR_INJ_FRAME_LEN */ 
#define NGEN_NGEN_FRAME_LEN_MD_ERR_INJ_FRAME_LEN_SHIFT                                             0  
/****************************************************************************
* top_pam_amba :: NGEN_NGEN_MAX_FRAME_HI 
***************************************************************************/
#define NGEN_NGEN_MAX_FRAME_HI_MD_ERR_INJ_MAX_FRAME_HI_MASK                                        0x0000ffff   /*!< MD_ERR_INJ_MAX_FRAME_HI */ 
#define NGEN_NGEN_MAX_FRAME_HI_MD_ERR_INJ_MAX_FRAME_HI_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: NGEN_NGEN_MAX_FRAME_LO 
***************************************************************************/
#define NGEN_NGEN_MAX_FRAME_LO_MD_ERR_INJ_MAX_FRAME_LO_MASK                                        0x0000ffff   /*!< MD_ERR_INJ_MAX_FRAME_LO */ 
#define NGEN_NGEN_MAX_FRAME_LO_MD_ERR_INJ_MAX_FRAME_LO_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: NGEN_NGEN_MAX_FRAME_MD 
***************************************************************************/
#define NGEN_NGEN_MAX_FRAME_MD_MD_ERR_INJ_MAX_FRAME_MD_MASK                                        0x0000ffff   /*!< MD_ERR_INJ_MAX_FRAME_MD */ 
#define NGEN_NGEN_MAX_FRAME_MD_MD_ERR_INJ_MAX_FRAME_MD_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: PFEC_PFEC_CONF_CTRL_1_REG 
***************************************************************************/
#define PFEC_PFEC_CONF_CTRL_1_REG_RESERVED0_MASK                                                   0x0000ffc0   /*!< RESERVED0 */ 
#define PFEC_PFEC_CONF_CTRL_1_REG_RESERVED0_SHIFT                                                  6  
#define PFEC_PFEC_CONF_CTRL_1_REG_MD_PFEC_TMAX_MASK                                                0x0000003f   /*!< MD_PFEC_TMAX */ 
#define PFEC_PFEC_CONF_CTRL_1_REG_MD_PFEC_TMAX_SHIFT                                               0  
/****************************************************************************
* top_pam_amba :: PFEC_PFEC_CONF_CTRL_2_REG 
***************************************************************************/
#define PFEC_PFEC_CONF_CTRL_2_REG_MD_PFEC_FRAME_LEN_MASK                                           0x0000ffff   /*!< MD_PFEC_FRAME_LEN */ 
#define PFEC_PFEC_CONF_CTRL_2_REG_MD_PFEC_FRAME_LEN_SHIFT                                          0  
/****************************************************************************
* top_pam_amba :: PFEC_PFEC_CONF_CTRL_3_REG 
***************************************************************************/
#define PFEC_PFEC_CONF_CTRL_3_REG_MD_PFEC_MAX_FRAME_LO_MASK                                        0x0000ffff   /*!< MD_PFEC_MAX_FRAME_LO */ 
#define PFEC_PFEC_CONF_CTRL_3_REG_MD_PFEC_MAX_FRAME_LO_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: PFEC_PFEC_CONF_CTRL_4_REG 
***************************************************************************/
#define PFEC_PFEC_CONF_CTRL_4_REG_MD_PFEC_MAX_FRAME_MD_MASK                                        0x0000ffff   /*!< MD_PFEC_MAX_FRAME_MD */ 
#define PFEC_PFEC_CONF_CTRL_4_REG_MD_PFEC_MAX_FRAME_MD_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: PFEC_PFEC_CONF_CTRL_5_REG 
***************************************************************************/
#define PFEC_PFEC_CONF_CTRL_5_REG_MD_PFEC_MAX_FRAME_HI_MASK                                        0x0000ffff   /*!< MD_PFEC_MAX_FRAME_HI */ 
#define PFEC_PFEC_CONF_CTRL_5_REG_MD_PFEC_MAX_FRAME_HI_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: PFEC_PFEC_GBOX_CTRL_REG 
***************************************************************************/
#define PFEC_PFEC_GBOX_CTRL_REG_MD_GBOX_STAT_LATCH_STROBE_MASK                                     0x00008000   /*!< MD_GBOX_STAT_LATCH_STROBE */ 
#define PFEC_PFEC_GBOX_CTRL_REG_MD_GBOX_STAT_LATCH_STROBE_SHIFT                                    15  
#define PFEC_PFEC_GBOX_CTRL_REG_MD_GBOX_STAT_CLR_STROBE_MASK                                       0x00004000   /*!< MD_GBOX_STAT_CLR_STROBE */ 
#define PFEC_PFEC_GBOX_CTRL_REG_MD_GBOX_STAT_CLR_STROBE_SHIFT                                      14  
#define PFEC_PFEC_GBOX_CTRL_REG_MD_GBOX_WPTR_INIT_MASK                                             0x00003c00   /*!< MD_GBOX_WPTR_INIT */ 
#define PFEC_PFEC_GBOX_CTRL_REG_MD_GBOX_WPTR_INIT_SHIFT                                            10  
#define PFEC_PFEC_GBOX_CTRL_REG_RESERVED0_MASK                                                     0x00000380   /*!< RESERVED0 */ 
#define PFEC_PFEC_GBOX_CTRL_REG_RESERVED0_SHIFT                                                    7  
#define PFEC_PFEC_GBOX_CTRL_REG_MD_RST_GBOX_COLLISION_MASK                                         0x00000040   /*!< MD_RST_GBOX_COLLISION */ 
#define PFEC_PFEC_GBOX_CTRL_REG_MD_RST_GBOX_COLLISION_SHIFT                                        6  
#define PFEC_PFEC_GBOX_CTRL_REG_MD_RST_GBOX_DATA_MASK                                              0x00000020   /*!< MD_RST_GBOX_DATA */ 
#define PFEC_PFEC_GBOX_CTRL_REG_MD_RST_GBOX_DATA_SHIFT                                             5  
#define PFEC_PFEC_GBOX_CTRL_REG_MD_RST_GBOX_RDAT_MASK                                              0x00000010   /*!< MD_RST_GBOX_RDAT */ 
#define PFEC_PFEC_GBOX_CTRL_REG_MD_RST_GBOX_RDAT_SHIFT                                             4  
#define PFEC_PFEC_GBOX_CTRL_REG_MD_RST_GBOX_WPTR_MASK                                              0x00000008   /*!< MD_RST_GBOX_WPTR */ 
#define PFEC_PFEC_GBOX_CTRL_REG_MD_RST_GBOX_WPTR_SHIFT                                             3  
#define PFEC_PFEC_GBOX_CTRL_REG_MD_RST_GBOX_RPTR_MASK                                              0x00000004   /*!< MD_RST_GBOX_RPTR */ 
#define PFEC_PFEC_GBOX_CTRL_REG_MD_RST_GBOX_RPTR_SHIFT                                             2  
#define PFEC_PFEC_GBOX_CTRL_REG_MD_AUTO_RST_GBOX_MASK                                              0x00000002   /*!< MD_AUTO_RST_GBOX */ 
#define PFEC_PFEC_GBOX_CTRL_REG_MD_AUTO_RST_GBOX_SHIFT                                             1  
#define PFEC_PFEC_GBOX_CTRL_REG_MD_RST_GBOX_MASK                                                   0x00000001   /*!< MD_RST_GBOX */ 
#define PFEC_PFEC_GBOX_CTRL_REG_MD_RST_GBOX_SHIFT                                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_PFEC_GBOX_STAT_REG 
***************************************************************************/
#define PFEC_PFEC_GBOX_STAT_REG_STAT_PTR_WP_SYNC_MASK                                              0x0000f000   /*!< STAT_PTR_WP_SYNC */ 
#define PFEC_PFEC_GBOX_STAT_REG_STAT_PTR_WP_SYNC_SHIFT                                             12  
#define PFEC_PFEC_GBOX_STAT_REG_STAT_PTR_RP_L_MASK                                                 0x00000f00   /*!< STAT_PTR_RP_L */ 
#define PFEC_PFEC_GBOX_STAT_REG_STAT_PTR_RP_L_SHIFT                                                8  
#define PFEC_PFEC_GBOX_STAT_REG_STAT_PTR_RP_H_MASK                                                 0x000000f0   /*!< STAT_PTR_RP_H */ 
#define PFEC_PFEC_GBOX_STAT_REG_STAT_PTR_RP_H_SHIFT                                                4  
#define PFEC_PFEC_GBOX_STAT_REG_STAT_INT_FULL_MASK                                                 0x00000008   /*!< STAT_INT_FULL */ 
#define PFEC_PFEC_GBOX_STAT_REG_STAT_INT_FULL_SHIFT                                                3  
#define PFEC_PFEC_GBOX_STAT_REG_STAT_INT_EMPTY_MASK                                                0x00000004   /*!< STAT_INT_EMPTY */ 
#define PFEC_PFEC_GBOX_STAT_REG_STAT_INT_EMPTY_SHIFT                                               2  
#define PFEC_PFEC_GBOX_STAT_REG_GBOX96TO80_FULL_MASK                                               0x00000002   /*!< GBOX96TO80_FULL */ 
#define PFEC_PFEC_GBOX_STAT_REG_GBOX96TO80_FULL_SHIFT                                              1  
#define PFEC_PFEC_GBOX_STAT_REG_GBOX96TO80_EMPTY_MASK                                              0x00000001   /*!< GBOX96TO80_EMPTY */ 
#define PFEC_PFEC_GBOX_STAT_REG_GBOX96TO80_EMPTY_SHIFT                                             0  
/****************************************************************************
* top_pam_amba :: PFEC_PFEC_STAT_REG 
***************************************************************************/
#define PFEC_PFEC_STAT_REG_RESERVED0_MASK                                                          0x0000fffe   /*!< RESERVED0 */ 
#define PFEC_PFEC_STAT_REG_RESERVED0_SHIFT                                                         1  
#define PFEC_PFEC_STAT_REG_MD_PFEC_DONE_MASK                                                       0x00000001   /*!< MD_PFEC_DONE */ 
#define PFEC_PFEC_STAT_REG_MD_PFEC_DONE_SHIFT                                                      0  
/****************************************************************************
* top_pam_amba :: PFEC_PFEC_TOP_CTRL_REG 
***************************************************************************/
#define PFEC_PFEC_TOP_CTRL_REG_MD_LATCH_ALL_MASK                                                   0x00008000   /*!< MD_LATCH_ALL */ 
#define PFEC_PFEC_TOP_CTRL_REG_MD_LATCH_ALL_SHIFT                                                  15  
#define PFEC_PFEC_TOP_CTRL_REG_MD_CLR_ALL_MASK                                                     0x00004000   /*!< MD_CLR_ALL */ 
#define PFEC_PFEC_TOP_CTRL_REG_MD_CLR_ALL_SHIFT                                                    14  
#define PFEC_PFEC_TOP_CTRL_REG_DEC_CLR_ALL_MASK                                                    0x00002000   /*!< DEC_CLR_ALL */ 
#define PFEC_PFEC_TOP_CTRL_REG_DEC_CLR_ALL_SHIFT                                                   13  
#define PFEC_PFEC_TOP_CTRL_REG_RESERVED0_MASK                                                      0x00001fe0   /*!< RESERVED0 */ 
#define PFEC_PFEC_TOP_CTRL_REG_RESERVED0_SHIFT                                                     5  
#define PFEC_PFEC_TOP_CTRL_REG_MD_NRZ_ODD_MASK                                                     0x00000010   /*!< MD_NRZ_ODD */ 
#define PFEC_PFEC_TOP_CTRL_REG_MD_NRZ_ODD_SHIFT                                                    4  
#define PFEC_PFEC_TOP_CTRL_REG_MD_NRZ_MODE_MASK                                                    0x00000008   /*!< MD_NRZ_MODE */ 
#define PFEC_PFEC_TOP_CTRL_REG_MD_NRZ_MODE_SHIFT                                                   3  
#define PFEC_PFEC_TOP_CTRL_REG_MD_ERR_COUNT_SAT_EN_MASK                                            0x00000004   /*!< MD_ERR_COUNT_SAT_EN */ 
#define PFEC_PFEC_TOP_CTRL_REG_MD_ERR_COUNT_SAT_EN_SHIFT                                           2  
#define PFEC_PFEC_TOP_CTRL_REG_MD_LOCK_OVRD_MASK                                                   0x00000002   /*!< MD_LOCK_OVRD */ 
#define PFEC_PFEC_TOP_CTRL_REG_MD_LOCK_OVRD_SHIFT                                                  1  
#define PFEC_PFEC_TOP_CTRL_REG_MD_PFEC_START_MASK                                                  0x00000001   /*!< MD_PFEC_START */ 
#define PFEC_PFEC_TOP_CTRL_REG_MD_PFEC_START_SHIFT                                                 0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_BITS_CORR_HI_REG 
***************************************************************************/
#define PFEC_TOT_BITS_CORR_HI_REG_MD_TOT_BITS_CORR_HI_MASK                                         0x0000ffff   /*!< MD_TOT_BITS_CORR_HI */ 
#define PFEC_TOT_BITS_CORR_HI_REG_MD_TOT_BITS_CORR_HI_SHIFT                                        0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_BITS_CORR_LO_REG 
***************************************************************************/
#define PFEC_TOT_BITS_CORR_LO_REG_MD_TOT_BITS_CORR_LO_MASK                                         0x0000ffff   /*!< MD_TOT_BITS_CORR_LO */ 
#define PFEC_TOT_BITS_CORR_LO_REG_MD_TOT_BITS_CORR_LO_SHIFT                                        0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_BITS_CORR_MD_REG 
***************************************************************************/
#define PFEC_TOT_BITS_CORR_MD_REG_MD_TOT_BITS_CORR_MD_MASK                                         0x0000ffff   /*!< MD_TOT_BITS_CORR_MD */ 
#define PFEC_TOT_BITS_CORR_MD_REG_MD_TOT_BITS_CORR_MD_SHIFT                                        0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_BITS_EVN_HI_REG 
***************************************************************************/
#define PFEC_TOT_BITS_EVN_HI_REG_MD_TOT_BITS_EVN_HI_MASK                                           0x0000ffff   /*!< MD_TOT_BITS_EVN_HI */ 
#define PFEC_TOT_BITS_EVN_HI_REG_MD_TOT_BITS_EVN_HI_SHIFT                                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_BITS_EVN_LO_REG 
***************************************************************************/
#define PFEC_TOT_BITS_EVN_LO_REG_MD_TOT_BITS_EVN_LO_MASK                                           0x0000ffff   /*!< MD_TOT_BITS_EVN_LO */ 
#define PFEC_TOT_BITS_EVN_LO_REG_MD_TOT_BITS_EVN_LO_SHIFT                                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_BITS_EVN_MD_REG 
***************************************************************************/
#define PFEC_TOT_BITS_EVN_MD_REG_MD_TOT_BITS_EVN_MD_MASK                                           0x0000ffff   /*!< MD_TOT_BITS_EVN_MD */ 
#define PFEC_TOT_BITS_EVN_MD_REG_MD_TOT_BITS_EVN_MD_SHIFT                                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_BITS_ODD_HI_REG 
***************************************************************************/
#define PFEC_TOT_BITS_ODD_HI_REG_MD_TOT_BITS_ODD_HI_MASK                                           0x0000ffff   /*!< MD_TOT_BITS_ODD_HI */ 
#define PFEC_TOT_BITS_ODD_HI_REG_MD_TOT_BITS_ODD_HI_SHIFT                                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_BITS_ODD_LO_REG 
***************************************************************************/
#define PFEC_TOT_BITS_ODD_LO_REG_MD_TOT_BITS_ODD_LO_MASK                                           0x0000ffff   /*!< MD_TOT_BITS_ODD_LO */ 
#define PFEC_TOT_BITS_ODD_LO_REG_MD_TOT_BITS_ODD_LO_SHIFT                                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_BITS_ODD_MD_REG 
***************************************************************************/
#define PFEC_TOT_BITS_ODD_MD_REG_MD_TOT_BITS_ODD_MD_MASK                                           0x0000ffff   /*!< MD_TOT_BITS_ODD_MD */ 
#define PFEC_TOT_BITS_ODD_MD_REG_MD_TOT_BITS_ODD_MD_SHIFT                                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_BITS_UNCORR_HI_REG 
***************************************************************************/
#define PFEC_TOT_BITS_UNCORR_HI_REG_MD_TOT_BITS_UNCORR_HI_MASK                                     0x0000ffff   /*!< MD_TOT_BITS_UNCORR_HI */ 
#define PFEC_TOT_BITS_UNCORR_HI_REG_MD_TOT_BITS_UNCORR_HI_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_BITS_UNCORR_LO_REG 
***************************************************************************/
#define PFEC_TOT_BITS_UNCORR_LO_REG_MD_TOT_BITS_UNCORR_LO_MASK                                     0x0000ffff   /*!< MD_TOT_BITS_UNCORR_LO */ 
#define PFEC_TOT_BITS_UNCORR_LO_REG_MD_TOT_BITS_UNCORR_LO_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_BITS_UNCORR_MD_REG 
***************************************************************************/
#define PFEC_TOT_BITS_UNCORR_MD_REG_MD_TOT_BITS_UNCORR_MD_MASK                                     0x0000ffff   /*!< MD_TOT_BITS_UNCORR_MD */ 
#define PFEC_TOT_BITS_UNCORR_MD_REG_MD_TOT_BITS_UNCORR_MD_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_0ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_0ERR_HI_REG_MD_TOT_FRAMES_0ERR_HI_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_0ERR_HI */ 
#define PFEC_TOT_FRAMES_0ERR_HI_REG_MD_TOT_FRAMES_0ERR_HI_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_0ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_0ERR_LO_REG_MD_TOT_FRAMES_0ERR_LO_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_0ERR_LO */ 
#define PFEC_TOT_FRAMES_0ERR_LO_REG_MD_TOT_FRAMES_0ERR_LO_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_0ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_0ERR_MD_REG_MD_TOT_FRAMES_0ERR_MD_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_0ERR_MD */ 
#define PFEC_TOT_FRAMES_0ERR_MD_REG_MD_TOT_FRAMES_0ERR_MD_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_10ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_10ERR_HI_REG_MD_TOT_FRAMES_10ERR_HI_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_10ERR_HI */ 
#define PFEC_TOT_FRAMES_10ERR_HI_REG_MD_TOT_FRAMES_10ERR_HI_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_10ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_10ERR_LO_REG_MD_TOT_FRAMES_10ERR_LO_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_10ERR_LO */ 
#define PFEC_TOT_FRAMES_10ERR_LO_REG_MD_TOT_FRAMES_10ERR_LO_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_10ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_10ERR_MD_REG_MD_TOT_FRAMES_10ERR_MD_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_10ERR_MD */ 
#define PFEC_TOT_FRAMES_10ERR_MD_REG_MD_TOT_FRAMES_10ERR_MD_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_11ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_11ERR_HI_REG_MD_TOT_FRAMES_11ERR_HI_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_11ERR_HI */ 
#define PFEC_TOT_FRAMES_11ERR_HI_REG_MD_TOT_FRAMES_11ERR_HI_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_11ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_11ERR_LO_REG_MD_TOT_FRAMES_11ERR_LO_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_11ERR_LO */ 
#define PFEC_TOT_FRAMES_11ERR_LO_REG_MD_TOT_FRAMES_11ERR_LO_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_11ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_11ERR_MD_REG_MD_TOT_FRAMES_11ERR_MD_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_11ERR_MD */ 
#define PFEC_TOT_FRAMES_11ERR_MD_REG_MD_TOT_FRAMES_11ERR_MD_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_12ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_12ERR_HI_REG_MD_TOT_FRAMES_12ERR_HI_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_12ERR_HI */ 
#define PFEC_TOT_FRAMES_12ERR_HI_REG_MD_TOT_FRAMES_12ERR_HI_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_12ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_12ERR_LO_REG_MD_TOT_FRAMES_12ERR_LO_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_12ERR_LO */ 
#define PFEC_TOT_FRAMES_12ERR_LO_REG_MD_TOT_FRAMES_12ERR_LO_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_12ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_12ERR_MD_REG_MD_TOT_FRAMES_12ERR_MD_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_12ERR_MD */ 
#define PFEC_TOT_FRAMES_12ERR_MD_REG_MD_TOT_FRAMES_12ERR_MD_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_13ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_13ERR_HI_REG_MD_TOT_FRAMES_13ERR_HI_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_13ERR_HI */ 
#define PFEC_TOT_FRAMES_13ERR_HI_REG_MD_TOT_FRAMES_13ERR_HI_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_13ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_13ERR_LO_REG_MD_TOT_FRAMES_13ERR_LO_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_13ERR_LO */ 
#define PFEC_TOT_FRAMES_13ERR_LO_REG_MD_TOT_FRAMES_13ERR_LO_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_13ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_13ERR_MD_REG_MD_TOT_FRAMES_13ERR_MD_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_13ERR_MD */ 
#define PFEC_TOT_FRAMES_13ERR_MD_REG_MD_TOT_FRAMES_13ERR_MD_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_14ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_14ERR_HI_REG_MD_TOT_FRAMES_14ERR_HI_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_14ERR_HI */ 
#define PFEC_TOT_FRAMES_14ERR_HI_REG_MD_TOT_FRAMES_14ERR_HI_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_14ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_14ERR_LO_REG_MD_TOT_FRAMES_14ERR_LO_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_14ERR_LO */ 
#define PFEC_TOT_FRAMES_14ERR_LO_REG_MD_TOT_FRAMES_14ERR_LO_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_14ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_14ERR_MD_REG_MD_TOT_FRAMES_14ERR_MD_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_14ERR_MD */ 
#define PFEC_TOT_FRAMES_14ERR_MD_REG_MD_TOT_FRAMES_14ERR_MD_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_15ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_15ERR_HI_REG_MD_TOT_FRAMES_15ERR_HI_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_15ERR_HI */ 
#define PFEC_TOT_FRAMES_15ERR_HI_REG_MD_TOT_FRAMES_15ERR_HI_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_15ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_15ERR_LO_REG_MD_TOT_FRAMES_15ERR_LO_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_15ERR_LO */ 
#define PFEC_TOT_FRAMES_15ERR_LO_REG_MD_TOT_FRAMES_15ERR_LO_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_15ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_15ERR_MD_REG_MD_TOT_FRAMES_15ERR_MD_MASK                                   0x0000ffff   /*!< MD_TOT_FRAMES_15ERR_MD */ 
#define PFEC_TOT_FRAMES_15ERR_MD_REG_MD_TOT_FRAMES_15ERR_MD_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_16TO19ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_16TO19ERR_HI_REG_MD_TOT_FRAMES_16TO19ERR_HI_MASK                           0x0000ffff   /*!< MD_TOT_FRAMES_16TO19ERR_HI */ 
#define PFEC_TOT_FRAMES_16TO19ERR_HI_REG_MD_TOT_FRAMES_16TO19ERR_HI_SHIFT                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_16TO19ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_16TO19ERR_LO_REG_MD_TOT_FRAMES_16TO19ERR_LO_MASK                           0x0000ffff   /*!< MD_TOT_FRAMES_16TO19ERR_LO */ 
#define PFEC_TOT_FRAMES_16TO19ERR_LO_REG_MD_TOT_FRAMES_16TO19ERR_LO_SHIFT                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_16TO19ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_16TO19ERR_MD_REG_MD_TOT_FRAMES_16TO19ERR_MD_MASK                           0x0000ffff   /*!< MD_TOT_FRAMES_16TO19ERR_MD */ 
#define PFEC_TOT_FRAMES_16TO19ERR_MD_REG_MD_TOT_FRAMES_16TO19ERR_MD_SHIFT                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_1ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_1ERR_HI_REG_MD_TOT_FRAMES_1ERR_HI_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_1ERR_HI */ 
#define PFEC_TOT_FRAMES_1ERR_HI_REG_MD_TOT_FRAMES_1ERR_HI_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_1ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_1ERR_LO_REG_MD_TOT_FRAMES_1ERR_LO_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_1ERR_LO */ 
#define PFEC_TOT_FRAMES_1ERR_LO_REG_MD_TOT_FRAMES_1ERR_LO_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_1ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_1ERR_MD_REG_MD_TOT_FRAMES_1ERR_MD_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_1ERR_MD */ 
#define PFEC_TOT_FRAMES_1ERR_MD_REG_MD_TOT_FRAMES_1ERR_MD_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_20TO23ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_20TO23ERR_HI_REG_MD_TOT_FRAMES_20TO23ERR_HI_MASK                           0x0000ffff   /*!< MD_TOT_FRAMES_20TO23ERR_HI */ 
#define PFEC_TOT_FRAMES_20TO23ERR_HI_REG_MD_TOT_FRAMES_20TO23ERR_HI_SHIFT                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_20TO23ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_20TO23ERR_LO_REG_MD_TOT_FRAMES_20TO23ERR_LO_MASK                           0x0000ffff   /*!< MD_TOT_FRAMES_20TO23ERR_LO */ 
#define PFEC_TOT_FRAMES_20TO23ERR_LO_REG_MD_TOT_FRAMES_20TO23ERR_LO_SHIFT                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_20TO23ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_20TO23ERR_MD_REG_MD_TOT_FRAMES_20TO23ERR_MD_MASK                           0x0000ffff   /*!< MD_TOT_FRAMES_20TO23ERR_MD */ 
#define PFEC_TOT_FRAMES_20TO23ERR_MD_REG_MD_TOT_FRAMES_20TO23ERR_MD_SHIFT                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_24TO27ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_24TO27ERR_HI_REG_MD_TOT_FRAMES_24TO27ERR_HI_MASK                           0x0000ffff   /*!< MD_TOT_FRAMES_24TO27ERR_HI */ 
#define PFEC_TOT_FRAMES_24TO27ERR_HI_REG_MD_TOT_FRAMES_24TO27ERR_HI_SHIFT                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_24TO27ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_24TO27ERR_LO_REG_MD_TOT_FRAMES_24TO27ERR_LO_MASK                           0x0000ffff   /*!< MD_TOT_FRAMES_24TO27ERR_LO */ 
#define PFEC_TOT_FRAMES_24TO27ERR_LO_REG_MD_TOT_FRAMES_24TO27ERR_LO_SHIFT                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_24TO27ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_24TO27ERR_MD_REG_MD_TOT_FRAMES_24TO27ERR_MD_MASK                           0x0000ffff   /*!< MD_TOT_FRAMES_24TO27ERR_MD */ 
#define PFEC_TOT_FRAMES_24TO27ERR_MD_REG_MD_TOT_FRAMES_24TO27ERR_MD_SHIFT                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_28TO31ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_28TO31ERR_HI_REG_MD_TOT_FRAMES_28TO31ERR_HI_MASK                           0x0000ffff   /*!< MD_TOT_FRAMES_28TO31ERR_HI */ 
#define PFEC_TOT_FRAMES_28TO31ERR_HI_REG_MD_TOT_FRAMES_28TO31ERR_HI_SHIFT                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_28TO31ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_28TO31ERR_LO_REG_MD_TOT_FRAMES_28TO31ERR_LO_MASK                           0x0000ffff   /*!< MD_TOT_FRAMES_28TO31ERR_LO */ 
#define PFEC_TOT_FRAMES_28TO31ERR_LO_REG_MD_TOT_FRAMES_28TO31ERR_LO_SHIFT                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_28TO31ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_28TO31ERR_MD_REG_MD_TOT_FRAMES_28TO31ERR_MD_MASK                           0x0000ffff   /*!< MD_TOT_FRAMES_28TO31ERR_MD */ 
#define PFEC_TOT_FRAMES_28TO31ERR_MD_REG_MD_TOT_FRAMES_28TO31ERR_MD_SHIFT                          0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_2ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_2ERR_HI_REG_MD_TOT_FRAMES_2ERR_HI_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_2ERR_HI */ 
#define PFEC_TOT_FRAMES_2ERR_HI_REG_MD_TOT_FRAMES_2ERR_HI_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_2ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_2ERR_LO_REG_MD_TOT_FRAMES_2ERR_LO_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_2ERR_LO */ 
#define PFEC_TOT_FRAMES_2ERR_LO_REG_MD_TOT_FRAMES_2ERR_LO_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_2ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_2ERR_MD_REG_MD_TOT_FRAMES_2ERR_MD_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_2ERR_MD */ 
#define PFEC_TOT_FRAMES_2ERR_MD_REG_MD_TOT_FRAMES_2ERR_MD_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_3ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_3ERR_HI_REG_MD_TOT_FRAMES_3ERR_HI_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_3ERR_HI */ 
#define PFEC_TOT_FRAMES_3ERR_HI_REG_MD_TOT_FRAMES_3ERR_HI_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_3ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_3ERR_LO_REG_MD_TOT_FRAMES_3ERR_LO_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_3ERR_LO */ 
#define PFEC_TOT_FRAMES_3ERR_LO_REG_MD_TOT_FRAMES_3ERR_LO_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_3ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_3ERR_MD_REG_MD_TOT_FRAMES_3ERR_MD_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_3ERR_MD */ 
#define PFEC_TOT_FRAMES_3ERR_MD_REG_MD_TOT_FRAMES_3ERR_MD_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_4ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_4ERR_HI_REG_MD_TOT_FRAMES_4ERR_HI_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_4ERR_HI */ 
#define PFEC_TOT_FRAMES_4ERR_HI_REG_MD_TOT_FRAMES_4ERR_HI_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_4ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_4ERR_LO_REG_MD_TOT_FRAMES_4ERR_LO_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_4ERR_LO */ 
#define PFEC_TOT_FRAMES_4ERR_LO_REG_MD_TOT_FRAMES_4ERR_LO_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_4ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_4ERR_MD_REG_MD_TOT_FRAMES_4ERR_MD_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_4ERR_MD */ 
#define PFEC_TOT_FRAMES_4ERR_MD_REG_MD_TOT_FRAMES_4ERR_MD_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_5ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_5ERR_HI_REG_MD_TOT_FRAMES_5ERR_HI_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_5ERR_HI */ 
#define PFEC_TOT_FRAMES_5ERR_HI_REG_MD_TOT_FRAMES_5ERR_HI_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_5ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_5ERR_LO_REG_MD_TOT_FRAMES_5ERR_LO_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_5ERR_LO */ 
#define PFEC_TOT_FRAMES_5ERR_LO_REG_MD_TOT_FRAMES_5ERR_LO_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_5ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_5ERR_MD_REG_MD_TOT_FRAMES_5ERR_MD_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_5ERR_MD */ 
#define PFEC_TOT_FRAMES_5ERR_MD_REG_MD_TOT_FRAMES_5ERR_MD_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_6ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_6ERR_HI_REG_MD_TOT_FRAMES_6ERR_HI_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_6ERR_HI */ 
#define PFEC_TOT_FRAMES_6ERR_HI_REG_MD_TOT_FRAMES_6ERR_HI_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_6ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_6ERR_LO_REG_MD_TOT_FRAMES_6ERR_LO_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_6ERR_LO */ 
#define PFEC_TOT_FRAMES_6ERR_LO_REG_MD_TOT_FRAMES_6ERR_LO_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_6ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_6ERR_MD_REG_MD_TOT_FRAMES_6ERR_MD_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_6ERR_MD */ 
#define PFEC_TOT_FRAMES_6ERR_MD_REG_MD_TOT_FRAMES_6ERR_MD_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_7ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_7ERR_HI_REG_MD_TOT_FRAMES_7ERR_HI_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_7ERR_HI */ 
#define PFEC_TOT_FRAMES_7ERR_HI_REG_MD_TOT_FRAMES_7ERR_HI_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_7ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_7ERR_LO_REG_MD_TOT_FRAMES_7ERR_LO_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_7ERR_LO */ 
#define PFEC_TOT_FRAMES_7ERR_LO_REG_MD_TOT_FRAMES_7ERR_LO_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_7ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_7ERR_MD_REG_MD_TOT_FRAMES_7ERR_MD_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_7ERR_MD */ 
#define PFEC_TOT_FRAMES_7ERR_MD_REG_MD_TOT_FRAMES_7ERR_MD_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_8ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_8ERR_HI_REG_MD_TOT_FRAMES_8ERR_HI_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_8ERR_HI */ 
#define PFEC_TOT_FRAMES_8ERR_HI_REG_MD_TOT_FRAMES_8ERR_HI_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_8ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_8ERR_LO_REG_MD_TOT_FRAMES_8ERR_LO_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_8ERR_LO */ 
#define PFEC_TOT_FRAMES_8ERR_LO_REG_MD_TOT_FRAMES_8ERR_LO_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_8ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_8ERR_MD_REG_MD_TOT_FRAMES_8ERR_MD_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_8ERR_MD */ 
#define PFEC_TOT_FRAMES_8ERR_MD_REG_MD_TOT_FRAMES_8ERR_MD_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_9ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_9ERR_HI_REG_MD_TOT_FRAMES_9ERR_HI_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_9ERR_HI */ 
#define PFEC_TOT_FRAMES_9ERR_HI_REG_MD_TOT_FRAMES_9ERR_HI_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_9ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_9ERR_LO_REG_MD_TOT_FRAMES_9ERR_LO_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_9ERR_LO */ 
#define PFEC_TOT_FRAMES_9ERR_LO_REG_MD_TOT_FRAMES_9ERR_LO_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_9ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_9ERR_MD_REG_MD_TOT_FRAMES_9ERR_MD_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_9ERR_MD */ 
#define PFEC_TOT_FRAMES_9ERR_MD_REG_MD_TOT_FRAMES_9ERR_MD_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_CORR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_CORR_HI_REG_MD_TOT_FRAMES_CORR_HI_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_CORR_HI */ 
#define PFEC_TOT_FRAMES_CORR_HI_REG_MD_TOT_FRAMES_CORR_HI_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_CORR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_CORR_LO_REG_MD_TOT_FRAMES_CORR_LO_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_CORR_LO */ 
#define PFEC_TOT_FRAMES_CORR_LO_REG_MD_TOT_FRAMES_CORR_LO_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_CORR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_CORR_MD_REG_MD_TOT_FRAMES_CORR_MD_MASK                                     0x0000ffff   /*!< MD_TOT_FRAMES_CORR_MD */ 
#define PFEC_TOT_FRAMES_CORR_MD_REG_MD_TOT_FRAMES_CORR_MD_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_EGT32ERR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_EGT32ERR_HI_REG_MD_TOT_FRAMES_EGT32ERR_HI_MASK                             0x0000ffff   /*!< MD_TOT_FRAMES_EGT32ERR_HI */ 
#define PFEC_TOT_FRAMES_EGT32ERR_HI_REG_MD_TOT_FRAMES_EGT32ERR_HI_SHIFT                            0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_EGT32ERR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_EGT32ERR_LO_REG_MD_TOT_FRAMES_EGT32ERR_LO_MASK                             0x0000ffff   /*!< MD_TOT_FRAMES_EGT32ERR_LO */ 
#define PFEC_TOT_FRAMES_EGT32ERR_LO_REG_MD_TOT_FRAMES_EGT32ERR_LO_SHIFT                            0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_EGT32ERR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_EGT32ERR_MD_REG_MD_TOT_FRAMES_EGT32ERR_MD_MASK                             0x0000ffff   /*!< MD_TOT_FRAMES_EGT32ERR_MD */ 
#define PFEC_TOT_FRAMES_EGT32ERR_MD_REG_MD_TOT_FRAMES_EGT32ERR_MD_SHIFT                            0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_RCV_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_RCV_HI_REG_MD_TOT_FRAMES_RCV_HI_MASK                                       0x0000ffff   /*!< MD_TOT_FRAMES_RCV_HI */ 
#define PFEC_TOT_FRAMES_RCV_HI_REG_MD_TOT_FRAMES_RCV_HI_SHIFT                                      0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_RCV_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_RCV_LO_REG_MD_TOT_FRAMES_RCV_LO_MASK                                       0x0000ffff   /*!< MD_TOT_FRAMES_RCV_LO */ 
#define PFEC_TOT_FRAMES_RCV_LO_REG_MD_TOT_FRAMES_RCV_LO_SHIFT                                      0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_RCV_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_RCV_MD_REG_MD_TOT_FRAMES_RCV_MD_MASK                                       0x0000ffff   /*!< MD_TOT_FRAMES_RCV_MD */ 
#define PFEC_TOT_FRAMES_RCV_MD_REG_MD_TOT_FRAMES_RCV_MD_SHIFT                                      0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_UNCORR_HI_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_UNCORR_HI_REG_MD_TOT_FRAMES_UNCORR_HI_MASK                                 0x0000ffff   /*!< MD_TOT_FRAMES_UNCORR_HI */ 
#define PFEC_TOT_FRAMES_UNCORR_HI_REG_MD_TOT_FRAMES_UNCORR_HI_SHIFT                                0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_UNCORR_LO_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_UNCORR_LO_REG_MD_TOT_FRAMES_UNCORR_LO_MASK                                 0x0000ffff   /*!< MD_TOT_FRAMES_UNCORR_LO */ 
#define PFEC_TOT_FRAMES_UNCORR_LO_REG_MD_TOT_FRAMES_UNCORR_LO_SHIFT                                0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_FRAMES_UNCORR_MD_REG 
***************************************************************************/
#define PFEC_TOT_FRAMES_UNCORR_MD_REG_MD_TOT_FRAMES_UNCORR_MD_MASK                                 0x0000ffff   /*!< MD_TOT_FRAMES_UNCORR_MD */ 
#define PFEC_TOT_FRAMES_UNCORR_MD_REG_MD_TOT_FRAMES_UNCORR_MD_SHIFT                                0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_SYMBOLS_CORR_HI_REG 
***************************************************************************/
#define PFEC_TOT_SYMBOLS_CORR_HI_REG_MD_TOT_SYMBOLS_CORR_HI_MASK                                   0x0000ffff   /*!< MD_TOT_SYMBOLS_CORR_HI */ 
#define PFEC_TOT_SYMBOLS_CORR_HI_REG_MD_TOT_SYMBOLS_CORR_HI_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_SYMBOLS_CORR_LO_REG 
***************************************************************************/
#define PFEC_TOT_SYMBOLS_CORR_LO_REG_MD_TOT_SYMBOLS_CORR_LO_MASK                                   0x0000ffff   /*!< MD_TOT_SYMBOLS_CORR_LO */ 
#define PFEC_TOT_SYMBOLS_CORR_LO_REG_MD_TOT_SYMBOLS_CORR_LO_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: PFEC_TOT_SYMBOLS_CORR_MD_REG 
***************************************************************************/
#define PFEC_TOT_SYMBOLS_CORR_MD_REG_MD_TOT_SYMBOLS_CORR_MD_MASK                                   0x0000ffff   /*!< MD_TOT_SYMBOLS_CORR_MD */ 
#define PFEC_TOT_SYMBOLS_CORR_MD_REG_MD_TOT_SYMBOLS_CORR_MD_SHIFT                                  0  
/****************************************************************************
* top_pam_amba :: RX_ADC_POSTPROCESS_10 
***************************************************************************/
#define RX_ADC_POSTPROCESS_10_RESERVED0_MASK                                                       0x0000f800   /*!< RESERVED0 */ 
#define RX_ADC_POSTPROCESS_10_RESERVED0_SHIFT                                                      11  
#define RX_ADC_POSTPROCESS_10_ADCPP_DPGAF_FREEZE_MASK                                              0x00000400   /*!< ADCPP_DPGAF_FREEZE */ 
#define RX_ADC_POSTPROCESS_10_ADCPP_DPGAF_FREEZE_SHIFT                                             10  
#define RX_ADC_POSTPROCESS_10_ADCPP_DPGAF_UPDATE_TOG_MASK                                          0x00000200   /*!< ADCPP_DPGAF_UPDATE_TOG */ 
#define RX_ADC_POSTPROCESS_10_ADCPP_DPGAF_UPDATE_TOG_SHIFT                                         9  
#define RX_ADC_POSTPROCESS_10_RESERVED1_MASK                                                       0x000001e0   /*!< RESERVED1 */ 
#define RX_ADC_POSTPROCESS_10_RESERVED1_SHIFT                                                      5  
#define RX_ADC_POSTPROCESS_10_ADCPP_DPGAF_MANUAL_VAL_MASK                                          0x0000001f   /*!< ADCPP_DPGAF_MANUAL_VAL */ 
#define RX_ADC_POSTPROCESS_10_ADCPP_DPGAF_MANUAL_VAL_SHIFT                                         0  
/****************************************************************************
* top_pam_amba :: RX_ADC_POSTPROCESS_19 
***************************************************************************/
#define RX_ADC_POSTPROCESS_19_ADCPP_POL_INV_MASK                                                   0x00000010   /*!< ADCPP_POL_INV */ 
#define RX_ADC_POSTPROCESS_19_ADCPP_POL_INV_SHIFT                                                  4  
/****************************************************************************
* top_pam_amba :: RX_ADC_POSTPROCESS_7 
***************************************************************************/
#define RX_ADC_POSTPROCESS_7_ADCPP_ZEROMID_ADJ_MASK                                                0x0000000f   /*!< ADCPP_ZEROMID_ADJ */ 
#define RX_ADC_POSTPROCESS_7_ADCPP_ZEROMID_ADJ_SHIFT                                               0  
/****************************************************************************
* top_pam_amba :: RX_ADC_POSTPROCESS_9 
***************************************************************************/
#define RX_ADC_POSTPROCESS_9_RESERVED0_MASK                                                        0x0000f800   /*!< RESERVED0 */ 
#define RX_ADC_POSTPROCESS_9_RESERVED0_SHIFT                                                       11  
#define RX_ADC_POSTPROCESS_9_DC_FREEZE_MASK                                                        0x00000400   /*!< DC_FREEZE */ 
#define RX_ADC_POSTPROCESS_9_DC_FREEZE_SHIFT                                                       10  
#define RX_ADC_POSTPROCESS_9_DC_UPDATE_TOG_MASK                                                    0x00000200   /*!< DC_UPDATE_TOG */ 
#define RX_ADC_POSTPROCESS_9_DC_UPDATE_TOG_SHIFT                                                   9  
#define RX_ADC_POSTPROCESS_9_RESERVED1_MASK                                                        0x000001c0   /*!< RESERVED1 */ 
#define RX_ADC_POSTPROCESS_9_RESERVED1_SHIFT                                                       6  
#define RX_ADC_POSTPROCESS_9_DC_MANUAL_VAL_MASK                                                    0x0000003f   /*!< DC_MANUAL_VAL */ 
#define RX_ADC_POSTPROCESS_9_DC_MANUAL_VAL_SHIFT                                                   0  
/****************************************************************************
* top_pam_amba :: RX_CLIP_DET_CTRL_0 
***************************************************************************/
#define RX_CLIP_DET_CTRL_0_RESERVED0_MASK                                                          0x00008000   /*!< RESERVED0 */ 
#define RX_CLIP_DET_CTRL_0_RESERVED0_SHIFT                                                         15  
#define RX_CLIP_DET_CTRL_0_ADC_CLP_EXP_TIMER_MASK                                                  0x00007c00   /*!< ADC_CLP_EXP_TIMER */ 
#define RX_CLIP_DET_CTRL_0_ADC_CLP_EXP_TIMER_SHIFT                                                 10  
#define RX_CLIP_DET_CTRL_0_ADC_CLP_SAMPLE_SEL_MASK                                                 0x00000380   /*!< ADC_CLP_SAMPLE_SEL */ 
#define RX_CLIP_DET_CTRL_0_ADC_CLP_SAMPLE_SEL_SHIFT                                                7  
#define RX_CLIP_DET_CTRL_0_ADC_CLP_SAMPLE_RRBIN_MASK                                               0x00000040   /*!< ADC_CLP_SAMPLE_RRBIN */ 
#define RX_CLIP_DET_CTRL_0_ADC_CLP_SAMPLE_RRBIN_SHIFT                                              6  
#define RX_CLIP_DET_CTRL_0_ADC_CLP_CNT_CLR_MASK                                                    0x00000020   /*!< ADC_CLP_CNT_CLR */ 
#define RX_CLIP_DET_CTRL_0_ADC_CLP_CNT_CLR_SHIFT                                                   5  
#define RX_CLIP_DET_CTRL_0_ADC_CLP_CNT_EN_MASK                                                     0x00000010   /*!< ADC_CLP_CNT_EN */ 
#define RX_CLIP_DET_CTRL_0_ADC_CLP_CNT_EN_SHIFT                                                    4  
#define RX_CLIP_DET_CTRL_0_ADC_CLP_NEG_EN_MASK                                                     0x00000008   /*!< ADC_CLP_NEG_EN */ 
#define RX_CLIP_DET_CTRL_0_ADC_CLP_NEG_EN_SHIFT                                                    3  
#define RX_CLIP_DET_CTRL_0_ADC_CLP_POS_EN_MASK                                                     0x00000004   /*!< ADC_CLP_POS_EN */ 
#define RX_CLIP_DET_CTRL_0_ADC_CLP_POS_EN_SHIFT                                                    2  
#define RX_CLIP_DET_CTRL_0_UP_CLP_STAT_RD_TOG_MASK                                                 0x00000002   /*!< UP_CLP_STAT_RD_TOG */ 
#define RX_CLIP_DET_CTRL_0_UP_CLP_STAT_RD_TOG_SHIFT                                                1  
#define RX_CLIP_DET_CTRL_0_UP_CLP_CTRL_WR_TOG_MASK                                                 0x00000001   /*!< UP_CLP_CTRL_WR_TOG */ 
#define RX_CLIP_DET_CTRL_0_UP_CLP_CTRL_WR_TOG_SHIFT                                                0  
/****************************************************************************
* top_pam_amba :: RX_CLIP_DET_CTRL_1 
***************************************************************************/
#define RX_CLIP_DET_CTRL_1_RESERVED0_MASK                                                          0x00008000   /*!< RESERVED0 */ 
#define RX_CLIP_DET_CTRL_1_RESERVED0_SHIFT                                                         15  
#define RX_CLIP_DET_CTRL_1_ADC_CLP_NEG_THR_MASK                                                    0x00007f00   /*!< ADC_CLP_NEG_THR */ 
#define RX_CLIP_DET_CTRL_1_ADC_CLP_NEG_THR_SHIFT                                                   8  
#define RX_CLIP_DET_CTRL_1_RESERVED1_MASK                                                          0x00000080   /*!< RESERVED1 */ 
#define RX_CLIP_DET_CTRL_1_RESERVED1_SHIFT                                                         7  
#define RX_CLIP_DET_CTRL_1_ADC_CLP_POS_THR_MASK                                                    0x0000007f   /*!< ADC_CLP_POS_THR */ 
#define RX_CLIP_DET_CTRL_1_ADC_CLP_POS_THR_SHIFT                                                   0  
/****************************************************************************
* top_pam_amba :: RX_CLIP_DET_STAT_2 
***************************************************************************/
#define RX_CLIP_DET_STAT_2_RESERVED0_MASK                                                          0x0000fffe   /*!< RESERVED0 */ 
#define RX_CLIP_DET_STAT_2_RESERVED0_SHIFT                                                         1  
#define RX_CLIP_DET_STAT_2_ADC_CLP_TIMER_MAXED_MASK                                                0x00000001   /*!< ADC_CLP_TIMER_MAXED */ 
#define RX_CLIP_DET_STAT_2_ADC_CLP_TIMER_MAXED_SHIFT                                               0  
/****************************************************************************
* top_pam_amba :: RX_LOS_CTRL_0 
***************************************************************************/
#define RX_LOS_CTRL_0_RESERVED0_MASK                                                               0x0000c000   /*!< RESERVED0 */ 
#define RX_LOS_CTRL_0_RESERVED0_SHIFT                                                              14  
#define RX_LOS_CTRL_0_LOS_MIN_TH_LOW_CTL_MASK                                                      0x00003f00   /*!< LOS_MIN_TH_LOW_CTL */ 
#define RX_LOS_CTRL_0_LOS_MIN_TH_LOW_CTL_SHIFT                                                     8  
#define RX_LOS_CTRL_0_LOS_CTRL_WR_TOG_MASK                                                         0x00000080   /*!< LOS_CTRL_WR_TOG */ 
#define RX_LOS_CTRL_0_LOS_CTRL_WR_TOG_SHIFT                                                        7  
#define RX_LOS_CTRL_0_RESERVED1_MASK                                                               0x0000007c   /*!< RESERVED1 */ 
#define RX_LOS_CTRL_0_RESERVED1_SHIFT                                                              2  
#define RX_LOS_CTRL_0_LOS_BYPASS_VAL_MASK                                                          0x00000002   /*!< LOS_BYPASS_VAL */ 
#define RX_LOS_CTRL_0_LOS_BYPASS_VAL_SHIFT                                                         1  
#define RX_LOS_CTRL_0_LOS_BYPASS_MASK                                                              0x00000001   /*!< LOS_BYPASS */ 
#define RX_LOS_CTRL_0_LOS_BYPASS_SHIFT                                                             0  
/****************************************************************************
* top_pam_amba :: RX_PGAC_CTRL_0 
***************************************************************************/
#define RX_PGAC_CTRL_0_RESERVED0_MASK                                                              0x00008000   /*!< RESERVED0 */ 
#define RX_PGAC_CTRL_0_RESERVED0_SHIFT                                                             15  
#define RX_PGAC_CTRL_0_PGAC_FC_MODE_MASK                                                           0x00004000   /*!< PGAC_FC_MODE */ 
#define RX_PGAC_CTRL_0_PGAC_FC_MODE_SHIFT                                                          14  
#define RX_PGAC_CTRL_0_PGAC_FREEZE_CTL_MASK                                                        0x00002000   /*!< PGAC_FREEZE_CTL */ 
#define RX_PGAC_CTRL_0_PGAC_FREEZE_CTL_SHIFT                                                       13  
#define RX_PGAC_CTRL_0_PGAC_CLK_OUT_INV_MASK                                                       0x00001000   /*!< PGAC_CLK_OUT_INV */ 
#define RX_PGAC_CTRL_0_PGAC_CLK_OUT_INV_SHIFT                                                      12  
#define RX_PGAC_CTRL_0_RESERVED1_MASK                                                              0x00000800   /*!< RESERVED1 */ 
#define RX_PGAC_CTRL_0_RESERVED1_SHIFT                                                             11  
#define RX_PGAC_CTRL_0_PGAC_MANUAL_EN_MASK                                                         0x00000400   /*!< PGAC_MANUAL_EN */ 
#define RX_PGAC_CTRL_0_PGAC_MANUAL_EN_SHIFT                                                        10  
#define RX_PGAC_CTRL_0_RESERVED2_MASK                                                              0x00000200   /*!< RESERVED2 */ 
#define RX_PGAC_CTRL_0_RESERVED2_SHIFT                                                             9  
#define RX_PGAC_CTRL_0_PGAC_STAT_UPDATE_TOG_MASK                                                   0x00000100   /*!< PGAC_STAT_UPDATE_TOG */ 
#define RX_PGAC_CTRL_0_PGAC_STAT_UPDATE_TOG_SHIFT                                                  8  
#define RX_PGAC_CTRL_0_RESERVED3_MASK                                                              0x00000080   /*!< RESERVED3 */ 
#define RX_PGAC_CTRL_0_RESERVED3_SHIFT                                                             7  
#define RX_PGAC_CTRL_0_PGAC_MANUAL_VAL_MASK                                                        0x0000007f   /*!< PGAC_MANUAL_VAL */ 
#define RX_PGAC_CTRL_0_PGAC_MANUAL_VAL_SHIFT                                                       0  
/****************************************************************************
* top_pam_amba :: RX_PGAC_CTRL_5 
***************************************************************************/
#define RX_PGAC_CTRL_5_RESERVED0_MASK                                                              0x0000e000   /*!< RESERVED0 */ 
#define RX_PGAC_CTRL_5_RESERVED0_SHIFT                                                             13  
#define RX_PGAC_CTRL_5_PGAC_STEPS_MASK                                                             0x00001fc0   /*!< PGAC_STEPS */ 
#define RX_PGAC_CTRL_5_PGAC_STEPS_SHIFT                                                            6  
#define RX_PGAC_CTRL_5_PGAC_CTRL_WR_TOG_MASK                                                       0x00000020   /*!< PGAC_CTRL_WR_TOG */ 
#define RX_PGAC_CTRL_5_PGAC_CTRL_WR_TOG_SHIFT                                                      5  
#define RX_PGAC_CTRL_5_PGAC_AVG_STAT_UPDATE_TOG_MASK                                               0x00000010   /*!< PGAC_AVG_STAT_UPDATE_TOG */ 
#define RX_PGAC_CTRL_5_PGAC_AVG_STAT_UPDATE_TOG_SHIFT                                              4  
#define RX_PGAC_CTRL_5_PGAC_MU_LT_AVG_MASK                                                         0x0000000c   /*!< PGAC_MU_LT_AVG */ 
#define RX_PGAC_CTRL_5_PGAC_MU_LT_AVG_SHIFT                                                        2  
#define RX_PGAC_CTRL_5_PGAC_MU_ST_AVG_MASK                                                         0x00000003   /*!< PGAC_MU_ST_AVG */ 
#define RX_PGAC_CTRL_5_PGAC_MU_ST_AVG_SHIFT                                                        0  
/****************************************************************************
* top_pam_amba :: RX_PGAC_STAT_0 
***************************************************************************/
#define RX_PGAC_STAT_0_RESERVED0_MASK                                                              0x0000fc00   /*!< RESERVED0 */ 
#define RX_PGAC_STAT_0_RESERVED0_SHIFT                                                             10  
#define RX_PGAC_STAT_0_PGAC_UNDERFLOW_MASK                                                         0x00000200   /*!< PGAC_UNDERFLOW */ 
#define RX_PGAC_STAT_0_PGAC_UNDERFLOW_SHIFT                                                        9  
#define RX_PGAC_STAT_0_PGAC_OVERFLOW_MASK                                                          0x00000100   /*!< PGAC_OVERFLOW */ 
#define RX_PGAC_STAT_0_PGAC_OVERFLOW_SHIFT                                                         8  
#define RX_PGAC_STAT_0_RESERVED1_MASK                                                              0x00000080   /*!< RESERVED1 */ 
#define RX_PGAC_STAT_0_RESERVED1_SHIFT                                                             7  
#define RX_PGAC_STAT_0_PGAC_GAIN_MASK                                                              0x0000007f   /*!< PGAC_GAIN */ 
#define RX_PGAC_STAT_0_PGAC_GAIN_SHIFT                                                             0  
/****************************************************************************
* top_pam_amba :: RX_RX_CLOCK_CONTROL_2 
***************************************************************************/
#define RX_RX_CLOCK_CONTROL_2_RXG_COMMON_CLK_SYNC_EN_MASK                                          0x00008000   /*!< RXG_COMMON_CLK_SYNC_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_COMMON_CLK_SYNC_EN_SHIFT                                         15  
#define RX_RX_CLOCK_CONTROL_2_RXG_PI_GLPBK_CLK_EN_MASK                                             0x00004000   /*!< RXG_PI_GLPBK_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_PI_GLPBK_CLK_EN_SHIFT                                            14  
#define RX_RX_CLOCK_CONTROL_2_RXG_AN_CLK_EN_MASK                                                   0x00002000   /*!< RXG_AN_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_AN_CLK_EN_SHIFT                                                  13  
#define RX_RX_CLOCK_CONTROL_2_RXG_CDR1G_CLK_EN_MASK                                                0x00001000   /*!< RXG_CDR1G_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_CDR1G_CLK_EN_SHIFT                                               12  
#define RX_RX_CLOCK_CONTROL_2_RXG_CLK_EN_SPARE_MASK                                                0x00000800   /*!< RXG_CLK_EN_SPARE */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_CLK_EN_SPARE_SHIFT                                               11  
#define RX_RX_CLOCK_CONTROL_2_RXG_PI_NLCMPN_CLK_EN_MASK                                            0x00000400   /*!< RXG_PI_NLCMPN_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_PI_NLCMPN_CLK_EN_SHIFT                                           10  
#define RX_RX_CLOCK_CONTROL_2_RXG_PFEC_CLK_EN_MASK                                                 0x00000200   /*!< RXG_PFEC_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_PFEC_CLK_EN_SHIFT                                                9  
#define RX_RX_CLOCK_CONTROL_2_RXG_CLIPDET_CLK_EN_MASK                                              0x00000100   /*!< RXG_CLIPDET_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_CLIPDET_CLK_EN_SHIFT                                             8  
#define RX_RX_CLOCK_CONTROL_2_RXG_ADC_ERR_CLK_EN_MASK                                              0x00000080   /*!< RXG_ADC_ERR_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_ADC_ERR_CLK_EN_SHIFT                                             7  
#define RX_RX_CLOCK_CONTROL_2_RXG_CM_CLK_EN_MASK                                                   0x00000040   /*!< RXG_CM_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_CM_CLK_EN_SHIFT                                                  6  
#define RX_RX_CLOCK_CONTROL_2_RXG_LINKTRN_CLK_EN_MASK                                              0x00000020   /*!< RXG_LINKTRN_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_LINKTRN_CLK_EN_SHIFT                                             5  
#define RX_RX_CLOCK_CONTROL_2_RXG_LINKTRN_REG_CLK_EN_MASK                                          0x00000010   /*!< RXG_LINKTRN_REG_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_LINKTRN_REG_CLK_EN_SHIFT                                         4  
#define RX_RX_CLOCK_CONTROL_2_RXG_LINKTRN_REG_COMCLK_EN_MASK                                       0x00000008   /*!< RXG_LINKTRN_REG_COMCLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_LINKTRN_REG_COMCLK_EN_SHIFT                                      3  
#define RX_RX_CLOCK_CONTROL_2_RXG_LPBK_CLK_EN_MASK                                                 0x00000004   /*!< RXG_LPBK_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_LPBK_CLK_EN_SHIFT                                                2  
#define RX_RX_CLOCK_CONTROL_2_RXG_SS_CLK_EN_MASK                                                   0x00000002   /*!< RXG_SS_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_SS_CLK_EN_SHIFT                                                  1  
#define RX_RX_CLOCK_CONTROL_2_RXG_ADC_CAL_CLK_EN_MASK                                              0x00000001   /*!< RXG_ADC_CAL_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_2_RXG_ADC_CAL_CLK_EN_SHIFT                                             0  
/****************************************************************************
* top_pam_amba :: RX_RX_CLOCK_CONTROL 
***************************************************************************/
#define RX_RX_CLOCK_CONTROL_RXG_R20_CLK_EN_MASK                                                    0x00008000   /*!< RXG_R20_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_R20_CLK_EN_SHIFT                                                   15  
#define RX_RX_CLOCK_CONTROL_RXG_ADCPP_DATA_CONV_CLK_EN_MASK                                        0x00004000   /*!< RXG_ADCPP_DATA_CONV_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_ADCPP_DATA_CONV_CLK_EN_SHIFT                                       14  
#define RX_RX_CLOCK_CONTROL_RXG_ADCPP_NO_OSR_CLK_EN_MASK                                           0x00002000   /*!< RXG_ADCPP_NO_OSR_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_ADCPP_NO_OSR_CLK_EN_SHIFT                                          13  
#define RX_RX_CLOCK_CONTROL_RXG_ADCPP_CLK_EN_MASK                                                  0x00001000   /*!< RXG_ADCPP_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_ADCPP_CLK_EN_SHIFT                                                 12  
#define RX_RX_CLOCK_CONTROL_RXG_DPGA_CLK_EN_MASK                                                   0x00000800   /*!< RXG_DPGA_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_DPGA_CLK_EN_SHIFT                                                  11  
#define RX_RX_CLOCK_CONTROL_RXG_DCOFFSET_CLK_EN_MASK                                               0x00000400   /*!< RXG_DCOFFSET_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_DCOFFSET_CLK_EN_SHIFT                                              10  
#define RX_RX_CLOCK_CONTROL_RXG_CPGA_CLK_EN_MASK                                                   0x00000200   /*!< RXG_CPGA_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_CPGA_CLK_EN_SHIFT                                                  9  
#define RX_RX_CLOCK_CONTROL_RXG_PI_CLK_EN_MASK                                                     0x00000100   /*!< RXG_PI_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_PI_CLK_EN_SHIFT                                                    8  
#define RX_RX_CLOCK_CONTROL_RXG_LOS_CLK_EN_MASK                                                    0x00000080   /*!< RXG_LOS_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_LOS_CLK_EN_SHIFT                                                   7  
#define RX_RX_CLOCK_CONTROL_RXG_CDR_CLK_EN_MASK                                                    0x00000040   /*!< RXG_CDR_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_CDR_CLK_EN_SHIFT                                                   6  
#define RX_RX_CLOCK_CONTROL_RXG_TRC_CLK_EN_MASK                                                    0x00000020   /*!< RXG_TRC_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_TRC_CLK_EN_SHIFT                                                   5  
#define RX_RX_CLOCK_CONTROL_RXG_TRF_CLK_EN_MASK                                                    0x00000010   /*!< RXG_TRF_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_TRF_CLK_EN_SHIFT                                                   4  
#define RX_RX_CLOCK_CONTROL_RXG_MLMS_CLK_EN_MASK                                                   0x00000008   /*!< RXG_MLMS_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_MLMS_CLK_EN_SHIFT                                                  3  
#define RX_RX_CLOCK_CONTROL_RXG_MFFE_CLK_EN_MASK                                                   0x00000004   /*!< RXG_MFFE_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_MFFE_CLK_EN_SHIFT                                                  2  
#define RX_RX_CLOCK_CONTROL_RXG_R192_CLK_EN_MASK                                                   0x00000002   /*!< RXG_R192_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_R192_CLK_EN_SHIFT                                                  1  
#define RX_RX_CLOCK_CONTROL_RXG_RX_CLK_EN_MASK                                                     0x00000001   /*!< RXG_RX_CLK_EN */ 
#define RX_RX_CLOCK_CONTROL_RXG_RX_CLK_EN_SHIFT                                                    0  
/****************************************************************************
* top_pam_amba :: RX_RX_CONFIG_REGISTER 
***************************************************************************/
#define RX_RX_CONFIG_REGISTER_RESERVED0_MASK                                                       0x0000fff0   /*!< RESERVED0 */ 
#define RX_RX_CONFIG_REGISTER_RESERVED0_SHIFT                                                      4  
#define RX_RX_CONFIG_REGISTER_OSR_MODE_MASK                                                        0x0000000c   /*!< OSR_MODE */ 
#define RX_RX_CONFIG_REGISTER_OSR_MODE_SHIFT                                                       2  
#define RX_RX_CONFIG_REGISTER_OSR_MUX_SEL_MASK                                                     0x00000003   /*!< OSR_MUX_SEL */ 
#define RX_RX_CONFIG_REGISTER_OSR_MUX_SEL_SHIFT                                                    0  
/****************************************************************************
* top_pam_amba :: RX_RX_RESET_CONTROL_2 
***************************************************************************/
#define RX_RX_RESET_CONTROL_2_RXG_PFEC_RST_MASK                                                    0x00000080   /*!< RXG_PFEC_RST */ 
#define RX_RX_RESET_CONTROL_2_RXG_PFEC_RST_SHIFT                                                   7  
#define RX_RX_RESET_CONTROL_2_RXG_CLIPDET_RST_MASK                                                 0x00000040   /*!< RXG_CLIPDET_RST */ 
#define RX_RX_RESET_CONTROL_2_RXG_CLIPDET_RST_SHIFT                                                6  
#define RX_RX_RESET_CONTROL_2_RXG_CM_RST_MASK                                                      0x00000004   /*!< RXG_CM_RST */ 
#define RX_RX_RESET_CONTROL_2_RXG_CM_RST_SHIFT                                                     2  
/****************************************************************************
* top_pam_amba :: TLB_TX_PAM_PATT_GEN_CONFIG 
***************************************************************************/
#define TLB_TX_PAM_PATT_GEN_CONFIG_RESERVED0_MASK                                                  0x0000003e   /*!< RESERVED0 */ 
#define TLB_TX_PAM_PATT_GEN_CONFIG_RESERVED0_SHIFT                                                 1  
#define TLB_TX_PAM_PATT_GEN_CONFIG_PATT_GEN_START_POS_MASK                                         0x0000f000   /*!< PATT_GEN_START_POS */ 
#define TLB_TX_PAM_PATT_GEN_CONFIG_PATT_GEN_START_POS_SHIFT                                        12  
#define TLB_TX_PAM_PATT_GEN_CONFIG_PATT_GEN_STOP_POS_MASK                                          0x00000f00   /*!< PATT_GEN_STOP_POS */ 
#define TLB_TX_PAM_PATT_GEN_CONFIG_PATT_GEN_STOP_POS_SHIFT                                         8  
#define TLB_TX_PAM_PATT_GEN_CONFIG_PAM4_TX_JP03B_PATT_EN_MASK                                      0x00000080   /*!< PAM4_TX_JP03B_PATT_EN */ 
#define TLB_TX_PAM_PATT_GEN_CONFIG_PAM4_TX_JP03B_PATT_EN_SHIFT                                     7  
#define TLB_TX_PAM_PATT_GEN_CONFIG_PAM4_TX_LINEARITY_PATT_EN_MASK                                  0x00000040   /*!< PAM4_TX_LINEARITY_PATT_EN */ 
#define TLB_TX_PAM_PATT_GEN_CONFIG_PAM4_TX_LINEARITY_PATT_EN_SHIFT                                 6  
#define TLB_TX_PAM_PATT_GEN_CONFIG_PATT_GEN_EN_MASK                                                0x00000001   /*!< PATT_GEN_EN */ 
#define TLB_TX_PAM_PATT_GEN_CONFIG_PATT_GEN_EN_SHIFT                                               0  
/****************************************************************************
* top_pam_amba :: TLB_TX_PAM_PRBS_GEN_CONFIG 
***************************************************************************/
#define TLB_TX_PAM_PRBS_GEN_CONFIG_RESERVED0_MASK                                                  0x00006000   /*!< RESERVED0 */ 
#define TLB_TX_PAM_PRBS_GEN_CONFIG_RESERVED0_SHIFT                                                 13  
#define TLB_TX_PAM_PRBS_GEN_CONFIG_RESERVED1_MASK                                                  0x00000fc0   /*!< RESERVED1 */ 
#define TLB_TX_PAM_PRBS_GEN_CONFIG_RESERVED1_SHIFT                                                 6  
#define TLB_TX_PAM_PRBS_GEN_CONFIG_PRBS_GEN_PAUSE_STROBE_MASK                                      0x00008000   /*!< PRBS_GEN_PAUSE_STROBE */ 
#define TLB_TX_PAM_PRBS_GEN_CONFIG_PRBS_GEN_PAUSE_STROBE_SHIFT                                     15  
#define TLB_TX_PAM_PRBS_GEN_CONFIG_PRBS_GEN_MODE_SEL_MSB_MASK                                      0x00001000   /*!< PRBS_GEN_MODE_SEL_MSB */ 
#define TLB_TX_PAM_PRBS_GEN_CONFIG_PRBS_GEN_MODE_SEL_MSB_SHIFT                                     12  
#define TLB_TX_PAM_PRBS_GEN_CONFIG_PRBS_GEN_ERR_INS_MASK                                           0x00000020   /*!< PRBS_GEN_ERR_INS */ 
#define TLB_TX_PAM_PRBS_GEN_CONFIG_PRBS_GEN_ERR_INS_SHIFT                                          5  
#define TLB_TX_PAM_PRBS_GEN_CONFIG_PRBS_GEN_INV_MASK                                               0x00000010   /*!< PRBS_GEN_INV */ 
#define TLB_TX_PAM_PRBS_GEN_CONFIG_PRBS_GEN_INV_SHIFT                                              4  
#define TLB_TX_PAM_PRBS_GEN_CONFIG_PRBS_GEN_MODE_SEL_MASK                                          0x0000000e   /*!< PRBS_GEN_MODE_SEL */ 
#define TLB_TX_PAM_PRBS_GEN_CONFIG_PRBS_GEN_MODE_SEL_SHIFT                                         1  
#define TLB_TX_PAM_PRBS_GEN_CONFIG_PRBS_GEN_EN_MASK                                                0x00000001   /*!< PRBS_GEN_EN */ 
#define TLB_TX_PAM_PRBS_GEN_CONFIG_PRBS_GEN_EN_SHIFT                                               0  
/****************************************************************************
* top_pam_amba :: TLB_TX_PAM_TLB_TX_MISC_CONFIG 
***************************************************************************/
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG_RESERVED0_MASK                                               0x0000ffe0   /*!< RESERVED0 */ 
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG_RESERVED0_SHIFT                                              5  
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG_TX_TRN_ACTIVE_AUTO_MODE_EN_MASK                              0x00000010   /*!< TX_TRN_ACTIVE_AUTO_MODE_EN */ 
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG_TX_TRN_ACTIVE_AUTO_MODE_EN_SHIFT                             4  
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG_TLB_TX_DIFF_ENC_EN_MASK                                      0x00000008   /*!< TLB_TX_DIFF_ENC_EN */ 
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG_TLB_TX_DIFF_ENC_EN_SHIFT                                     3  
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG_TX_MUX_SEL_ORDER_MASK                                        0x00000004   /*!< TX_MUX_SEL_ORDER */ 
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG_TX_MUX_SEL_ORDER_SHIFT                                       2  
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG_TX_PCS_NATIVE_ANA_FRMT_EN_MASK                               0x00000002   /*!< TX_PCS_NATIVE_ANA_FRMT_EN */ 
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG_TX_PCS_NATIVE_ANA_FRMT_EN_SHIFT                              1  
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG_TX_PMD_DP_INVERT_MASK                                        0x00000001   /*!< TX_PMD_DP_INVERT */ 
#define TLB_TX_PAM_TLB_TX_MISC_CONFIG_TX_PMD_DP_INVERT_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0 
***************************************************************************/
#define TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0_RESERVED0_MASK                                             0x0000fff0   /*!< RESERVED0 */ 
#define TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0_RESERVED0_SHIFT                                            4  
#define TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0_PAM4_TX_SYMBOL_BIT_SWAP_MASK                               0x00000008   /*!< PAM4_TX_SYMBOL_BIT_SWAP */ 
#define TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0_PAM4_TX_SYMBOL_BIT_SWAP_SHIFT                              3  
#define TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0_TX_SCRAMBLER_EN_MASK                                       0x00000004   /*!< TX_SCRAMBLER_EN */ 
#define TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0_TX_SCRAMBLER_EN_SHIFT                                      2  
#define TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0_PAM4_PRECODER_EN_MASK                                      0x00000002   /*!< PAM4_PRECODER_EN */ 
#define TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0_PAM4_PRECODER_EN_SHIFT                                     1  
#define TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0_PAM4_GRAY_ENC_EN_MASK                                      0x00000001   /*!< PAM4_GRAY_ENC_EN */ 
#define TLB_TX_PAM_TLB_TX_PAM4_CONFIG_0_PAM4_GRAY_ENC_EN_SHIFT                                     0  
/****************************************************************************
* top_pam_amba :: TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL 
***************************************************************************/
#define TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL_RESERVED0_MASK                  0x0000fff0   /*!< RESERVED0 */ 
#define TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL_RESERVED0_SHIFT                 4  
#define TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL_AFE_TX_RESET_FRC_VAL_MASK       0x00000008   /*!< AFE_TX_RESET_FRC_VAL */ 
#define TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL_AFE_TX_RESET_FRC_VAL_SHIFT      3  
#define TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL_AFE_TX_RESET_FRC_MASK           0x00000004   /*!< AFE_TX_RESET_FRC */ 
#define TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL_AFE_TX_RESET_FRC_SHIFT          2  
#define TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL_AFE_TX_PWRDN_FRC_VAL_MASK       0x00000002   /*!< AFE_TX_PWRDN_FRC_VAL */ 
#define TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL_AFE_TX_PWRDN_FRC_VAL_SHIFT      1  
#define TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL_AFE_TX_PWRDN_FRC_MASK           0x00000001   /*!< AFE_TX_PWRDN_FRC */ 
#define TX_CKRST_CTRL_PAM_TX_LANE_AFE_RESET_PWRDWN_CONTROL_CONTROL_AFE_TX_PWRDN_FRC_SHIFT          0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_MISC_CONTROL0 
***************************************************************************/
#define TX_FED_PAM_TXFIR_MISC_CONTROL0_RESERVED0_MASK                                              0x0000fff0   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_MISC_CONTROL0_RESERVED0_SHIFT                                             4  
#define TX_FED_PAM_TXFIR_MISC_CONTROL0_TX_DISABLE_OUTPUT_SEL_MASK                                  0x0000000c   /*!< TX_DISABLE_OUTPUT_SEL */ 
#define TX_FED_PAM_TXFIR_MISC_CONTROL0_TX_DISABLE_OUTPUT_SEL_SHIFT                                 2  
#define TX_FED_PAM_TXFIR_MISC_CONTROL0_RESERVED1_MASK                                              0x00000002   /*!< RESERVED1 */ 
#define TX_FED_PAM_TXFIR_MISC_CONTROL0_RESERVED1_SHIFT                                             1  
#define TX_FED_PAM_TXFIR_MISC_CONTROL0_SDK_TX_DISABLE_MASK                                         0x00000001   /*!< SDK_TX_DISABLE */ 
#define TX_FED_PAM_TXFIR_MISC_CONTROL0_SDK_TX_DISABLE_SHIFT                                        0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_MISC_STATUS0 
***************************************************************************/
#define TX_FED_PAM_TXFIR_MISC_STATUS0_RESERVED0_MASK                                               0x0000fffc   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_MISC_STATUS0_RESERVED0_SHIFT                                              2  
#define TX_FED_PAM_TXFIR_MISC_STATUS0_TX_ELEC_IDLE_STATUS_MASK                                     0x00000002   /*!< TX_ELEC_IDLE_STATUS */ 
#define TX_FED_PAM_TXFIR_MISC_STATUS0_TX_ELEC_IDLE_STATUS_SHIFT                                    1  
#define TX_FED_PAM_TXFIR_MISC_STATUS0_TX_DISABLE_STATUS_MASK                                       0x00000001   /*!< TX_DISABLE_STATUS */ 
#define TX_FED_PAM_TXFIR_MISC_STATUS0_TX_DISABLE_STATUS_SHIFT                                      0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_TAP_CONTROL0 
***************************************************************************/
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_TXFIR_TEST_DATA_EN_MASK                                      0x00008000   /*!< TXFIR_TEST_DATA_EN */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_TXFIR_TEST_DATA_EN_SHIFT                                     15  
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_RESERVED0_MASK                                               0x00004000   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_RESERVED0_SHIFT                                              14  
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_TXFIR_TAP_EN_MASK                                            0x00003000   /*!< TXFIR_TAP_EN */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_TXFIR_TAP_EN_SHIFT                                           12  
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_TXFIR_TAP_LOAD_MASK                                          0x00000800   /*!< TXFIR_TAP_LOAD */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_TXFIR_TAP_LOAD_SHIFT                                         11  
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_TXFIR_NRZ_TAP_RANGE_SEL_MASK                                 0x00000400   /*!< TXFIR_NRZ_TAP_RANGE_SEL */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_TXFIR_NRZ_TAP_RANGE_SEL_SHIFT                                10  
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_RESERVED1_MASK                                               0x00000200   /*!< RESERVED1 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_RESERVED1_SHIFT                                              9  
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_TXFIR_TAP0_COEFF_MASK                                        0x000001ff   /*!< TXFIR_TAP0_COEFF */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL0_TXFIR_TAP0_COEFF_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_TAP_CONTROL10 
***************************************************************************/
#define TX_FED_PAM_TXFIR_TAP_CONTROL10_RESERVED0_MASK                                              0x0000ff80   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL10_RESERVED0_SHIFT                                             7  
#define TX_FED_PAM_TXFIR_TAP_CONTROL10_TXFIR_TAP10_COEFF_MASK                                      0x0000007f   /*!< TXFIR_TAP10_COEFF */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL10_TXFIR_TAP10_COEFF_SHIFT                                     0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_TAP_CONTROL11 
***************************************************************************/
#define TX_FED_PAM_TXFIR_TAP_CONTROL11_RESERVED0_MASK                                              0x0000ff80   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL11_RESERVED0_SHIFT                                             7  
#define TX_FED_PAM_TXFIR_TAP_CONTROL11_TXFIR_TAP11_COEFF_MASK                                      0x0000007f   /*!< TXFIR_TAP11_COEFF */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL11_TXFIR_TAP11_COEFF_SHIFT                                     0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_TAP_CONTROL1 
***************************************************************************/
#define TX_FED_PAM_TXFIR_TAP_CONTROL1_RESERVED0_MASK                                               0x0000fe00   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL1_RESERVED0_SHIFT                                              9  
#define TX_FED_PAM_TXFIR_TAP_CONTROL1_TXFIR_TAP1_COEFF_MASK                                        0x000001ff   /*!< TXFIR_TAP1_COEFF */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL1_TXFIR_TAP1_COEFF_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_TAP_CONTROL2 
***************************************************************************/
#define TX_FED_PAM_TXFIR_TAP_CONTROL2_RESERVED0_MASK                                               0x0000fe00   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL2_RESERVED0_SHIFT                                              9  
#define TX_FED_PAM_TXFIR_TAP_CONTROL2_TXFIR_TAP2_COEFF_MASK                                        0x000001ff   /*!< TXFIR_TAP2_COEFF */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL2_TXFIR_TAP2_COEFF_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_TAP_CONTROL3 
***************************************************************************/
#define TX_FED_PAM_TXFIR_TAP_CONTROL3_RESERVED0_MASK                                               0x0000fe00   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL3_RESERVED0_SHIFT                                              9  
#define TX_FED_PAM_TXFIR_TAP_CONTROL3_TXFIR_TAP3_COEFF_MASK                                        0x000001ff   /*!< TXFIR_TAP3_COEFF */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL3_TXFIR_TAP3_COEFF_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_TAP_CONTROL4 
***************************************************************************/
#define TX_FED_PAM_TXFIR_TAP_CONTROL4_RESERVED0_MASK                                               0x0000fe00   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL4_RESERVED0_SHIFT                                              9  
#define TX_FED_PAM_TXFIR_TAP_CONTROL4_TXFIR_TAP4_COEFF_MASK                                        0x000001ff   /*!< TXFIR_TAP4_COEFF */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL4_TXFIR_TAP4_COEFF_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_TAP_CONTROL5 
***************************************************************************/
#define TX_FED_PAM_TXFIR_TAP_CONTROL5_RESERVED0_MASK                                               0x0000fe00   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL5_RESERVED0_SHIFT                                              9  
#define TX_FED_PAM_TXFIR_TAP_CONTROL5_TXFIR_TAP5_COEFF_MASK                                        0x000001ff   /*!< TXFIR_TAP5_COEFF */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL5_TXFIR_TAP5_COEFF_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_TAP_CONTROL6 
***************************************************************************/
#define TX_FED_PAM_TXFIR_TAP_CONTROL6_TXFIR_LEVEL_SHIFT_MODE_EN_MASK                               0x00008000   /*!< TXFIR_LEVEL_SHIFT_MODE_EN */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL6_TXFIR_LEVEL_SHIFT_MODE_EN_SHIFT                              15  
#define TX_FED_PAM_TXFIR_TAP_CONTROL6_TXFIR_DC_ADJUST_MASK                                         0x00007f00   /*!< TXFIR_DC_ADJUST */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL6_TXFIR_DC_ADJUST_SHIFT                                        8  
#define TX_FED_PAM_TXFIR_TAP_CONTROL6_RESERVED0_MASK                                               0x00000080   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL6_RESERVED0_SHIFT                                              7  
#define TX_FED_PAM_TXFIR_TAP_CONTROL6_TXFIR_TAP6_COEFF_MASK                                        0x0000007f   /*!< TXFIR_TAP6_COEFF */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL6_TXFIR_TAP6_COEFF_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_TAP_CONTROL7 
***************************************************************************/
#define TX_FED_PAM_TXFIR_TAP_CONTROL7_RESERVED0_MASK                                               0x0000ff80   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL7_RESERVED0_SHIFT                                              7  
#define TX_FED_PAM_TXFIR_TAP_CONTROL7_TXFIR_TAP7_COEFF_MASK                                        0x0000007f   /*!< TXFIR_TAP7_COEFF */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL7_TXFIR_TAP7_COEFF_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_TAP_CONTROL8 
***************************************************************************/
#define TX_FED_PAM_TXFIR_TAP_CONTROL8_RESERVED0_MASK                                               0x0000ff80   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL8_RESERVED0_SHIFT                                              7  
#define TX_FED_PAM_TXFIR_TAP_CONTROL8_TXFIR_TAP8_COEFF_MASK                                        0x0000007f   /*!< TXFIR_TAP8_COEFF */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL8_TXFIR_TAP8_COEFF_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: TX_FED_PAM_TXFIR_TAP_CONTROL9 
***************************************************************************/
#define TX_FED_PAM_TXFIR_TAP_CONTROL9_RESERVED0_MASK                                               0x0000ff80   /*!< RESERVED0 */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL9_RESERVED0_SHIFT                                              7  
#define TX_FED_PAM_TXFIR_TAP_CONTROL9_TXFIR_TAP9_COEFF_MASK                                        0x0000007f   /*!< TXFIR_TAP9_COEFF */ 
#define TX_FED_PAM_TXFIR_TAP_CONTROL9_TXFIR_TAP9_COEFF_SHIFT                                       0  
/****************************************************************************
* top_pam_amba :: TX_PI_PAM_TX_PI_CONTROL_0 
***************************************************************************/
#define TX_PI_PAM_TX_PI_CONTROL_0_TX_PI_EN_MASK                                                    0x00000001   /*!< TX_PI_EN */ 
#define TX_PI_PAM_TX_PI_CONTROL_0_TX_PI_EN_SHIFT                                                   0  
#define TX_PI_PAM_TX_PI_CONTROL_0_TX_PI_FREQ_OVERRIDE_EN_MASK                                      0x00000008   /*!< TX_PI_FREQ_OVERRIDE_EN */ 
#define TX_PI_PAM_TX_PI_CONTROL_0_TX_PI_FREQ_OVERRIDE_EN_SHIFT                                     3  
/****************************************************************************
* top_pam_amba :: TX_PI_PAM_TX_PI_CONTROL_1 
***************************************************************************/
#define TX_PI_PAM_TX_PI_CONTROL_1_RESERVED0_MASK                                                   0x00008000   /*!< RESERVED0 */ 
#define TX_PI_PAM_TX_PI_CONTROL_1_RESERVED0_SHIFT                                                  15  
#define TX_PI_PAM_TX_PI_CONTROL_1_TX_PI_FREQ_OVERRIDE_VAL_MASK                                     0x00007fff   /*!< TX_PI_FREQ_OVERRIDE_VAL */ 
#define TX_PI_PAM_TX_PI_CONTROL_1_TX_PI_FREQ_OVERRIDE_VAL_SHIFT                                    0  
/****************************************************************************
* top_pam_amba :: TX_PI_PAM_TX_PI_CONTROL_5 
***************************************************************************/
#define TX_PI_PAM_TX_PI_CONTROL_5_RESERVED0_MASK                                                   0x00000001   /*!< RESERVED0 */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_RESERVED0_SHIFT                                                  0  
#define TX_PI_PAM_TX_PI_CONTROL_5_RESERVED1_MASK                                                   0x0000f000   /*!< RESERVED1 */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_RESERVED1_SHIFT                                                  12  
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_HS_FIFO_PHSERR_INVERT_MASK                                 0x00000002   /*!< TX_PI_HS_FIFO_PHSERR_INVERT */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_HS_FIFO_PHSERR_INVERT_SHIFT                                1  
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_REPEATER_MODE_EN_MASK                                      0x00000004   /*!< TX_PI_REPEATER_MODE_EN */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_REPEATER_MODE_EN_SHIFT                                     2  
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_EXT_PD_SEL_MASK                                            0x00000008   /*!< TX_PI_EXT_PD_SEL */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_EXT_PD_SEL_SHIFT                                           3  
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_HS_FIFO_PHSERR_SEL_MASK                                    0x00000010   /*!< TX_PI_HS_FIFO_PHSERR_SEL */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_HS_FIFO_PHSERR_SEL_SHIFT                                   4  
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_EXT_PHASE_STEP_CNT_INVERT_MASK                             0x00000020   /*!< TX_PI_EXT_PHASE_STEP_CNT_INVERT */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_EXT_PHASE_STEP_CNT_INVERT_SHIFT                            5  
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_EXT_PHASE_STEP_CNT_SEL_MASK                                0x00000040   /*!< TX_PI_EXT_PHASE_STEP_CNT_SEL */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_EXT_PHASE_STEP_CNT_SEL_SHIFT                               6  
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_EXT_PHASE_STEP_CNT_FULL_BYPASS_MASK                        0x00000080   /*!< TX_PI_EXT_PHASE_STEP_CNT_FULL_BYPASS */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_EXT_PHASE_STEP_CNT_FULL_BYPASS_SHIFT                       7  
#define TX_PI_PAM_TX_PI_CONTROL_5_AFE_TX_FIFO_RESETB_MASK                                          0x00000100   /*!< AFE_TX_FIFO_RESETB */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_AFE_TX_FIFO_RESETB_SHIFT                                         8  
#define TX_PI_PAM_TX_PI_CONTROL_5_AFE_TX_FIFO_RESETB_FRC_MASK                                      0x00000200   /*!< AFE_TX_FIFO_RESETB_FRC */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_AFE_TX_FIFO_RESETB_FRC_SHIFT                                     9  
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_PD_BYPASS_FLT_MASK                                         0x00000400   /*!< TX_PI_PD_BYPASS_FLT */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_PD_BYPASS_FLT_SHIFT                                        10  
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_PD_BYPASS_VCO_MASK                                         0x00000800   /*!< TX_PI_PD_BYPASS_VCO */ 
#define TX_PI_PAM_TX_PI_CONTROL_5_TX_PI_PD_BYPASS_VCO_SHIFT                                        11  
/****************************************************************************
* top_pam_amba :: TX_FIR_CONFIG1 
***************************************************************************/
#define TX_FIR_CONFIG1_DAC_NL_MTAP_MASK                                                            0x0000c000   /*!< DAC_NL_MTAP */ 
#define TX_FIR_CONFIG1_DAC_NL_MTAP_SHIFT                                                           14  
#define TX_FIR_CONFIG1_LUT_DAC_NL_00_MASK                                                          0x00003f80   /*!< LUT_DAC_NL_00 */ 
#define TX_FIR_CONFIG1_LUT_DAC_NL_00_SHIFT                                                         7  
#define TX_FIR_CONFIG1_LUT_DAC_NL_01_MASK                                                          0x0000007f   /*!< LUT_DAC_NL_01 */ 
#define TX_FIR_CONFIG1_LUT_DAC_NL_01_SHIFT                                                         0  
/****************************************************************************
* top_pam_amba :: TX_FIR_CONFIG2 
***************************************************************************/
#define TX_FIR_CONFIG2_RESERVED0_MASK                                                              0x0000c000   /*!< RESERVED0 */ 
#define TX_FIR_CONFIG2_RESERVED0_SHIFT                                                             14  
#define TX_FIR_CONFIG2_LUT_DAC_NL_10_MASK                                                          0x00003f80   /*!< LUT_DAC_NL_10 */ 
#define TX_FIR_CONFIG2_LUT_DAC_NL_10_SHIFT                                                         7  
#define TX_FIR_CONFIG2_LUT_DAC_NL_11_MASK                                                          0x0000007f   /*!< LUT_DAC_NL_11 */ 
#define TX_FIR_CONFIG2_LUT_DAC_NL_11_SHIFT                                                         0  
/****************************************************************************
* top_pam_amba :: TX_GLPBK_FIFO_CTRL 
***************************************************************************/
#define TX_GLPBK_FIFO_CTRL_RESERVED0_MASK                                                          0x00008000   /*!< RESERVED0 */ 
#define TX_GLPBK_FIFO_CTRL_RESERVED0_SHIFT                                                         15  
#define TX_GLPBK_FIFO_CTRL_GLPBK_RPTR_INIT_MASK                                                    0x00007800   /*!< GLPBK_RPTR_INIT */ 
#define TX_GLPBK_FIFO_CTRL_GLPBK_RPTR_INIT_SHIFT                                                   11  
#define TX_GLPBK_FIFO_CTRL_GLPBK_STAT_CLR_STROBE_MASK                                              0x00000400   /*!< GLPBK_STAT_CLR_STROBE */ 
#define TX_GLPBK_FIFO_CTRL_GLPBK_STAT_CLR_STROBE_SHIFT                                             10  
#define TX_GLPBK_FIFO_CTRL_GLPBK_STAT_LATCH_STROBE_MASK                                            0x00000200   /*!< GLPBK_STAT_LATCH_STROBE */ 
#define TX_GLPBK_FIFO_CTRL_GLPBK_STAT_LATCH_STROBE_SHIFT                                           9  
#define TX_GLPBK_FIFO_CTRL_GLPBK_RST_COLLISION_MASK                                                0x00000100   /*!< GLPBK_RST_COLLISION */ 
#define TX_GLPBK_FIFO_CTRL_GLPBK_RST_COLLISION_SHIFT                                               8  
#define TX_GLPBK_FIFO_CTRL_GLPBK_RST_RPTR_MASK                                                     0x00000080   /*!< GLPBK_RST_RPTR */ 
#define TX_GLPBK_FIFO_CTRL_GLPBK_RST_RPTR_SHIFT                                                    7  
#define TX_GLPBK_FIFO_CTRL_GLPBK_RST_WPTR_MASK                                                     0x00000040   /*!< GLPBK_RST_WPTR */ 
#define TX_GLPBK_FIFO_CTRL_GLPBK_RST_WPTR_SHIFT                                                    6  
#define TX_GLPBK_FIFO_CTRL_GLPBK_RST_RDAT_MASK                                                     0x00000020   /*!< GLPBK_RST_RDAT */ 
#define TX_GLPBK_FIFO_CTRL_GLPBK_RST_RDAT_SHIFT                                                    5  
#define TX_GLPBK_FIFO_CTRL_GLPBK_RST_GBOXDATA_MASK                                                 0x00000010   /*!< GLPBK_RST_GBOXDATA */ 
#define TX_GLPBK_FIFO_CTRL_GLPBK_RST_GBOXDATA_SHIFT                                                4  
#define TX_GLPBK_FIFO_CTRL_GLPBK_AUTO_RST_GBOX_MASK                                                0x00000008   /*!< GLPBK_AUTO_RST_GBOX */ 
#define TX_GLPBK_FIFO_CTRL_GLPBK_AUTO_RST_GBOX_SHIFT                                               3  
#define TX_GLPBK_FIFO_CTRL_GLPBK_RST_GBOX_MASK                                                     0x00000004   /*!< GLPBK_RST_GBOX */ 
#define TX_GLPBK_FIFO_CTRL_GLPBK_RST_GBOX_SHIFT                                                    2  
#define TX_GLPBK_FIFO_CTRL_GLPBK_LSB_FIRST_MASK                                                    0x00000002   /*!< GLPBK_LSB_FIRST */ 
#define TX_GLPBK_FIFO_CTRL_GLPBK_LSB_FIRST_SHIFT                                                   1  
#define TX_GLPBK_FIFO_CTRL_GLPBK_EN_MASK                                                           0x00000001   /*!< GLPBK_EN */ 
#define TX_GLPBK_FIFO_CTRL_GLPBK_EN_SHIFT                                                          0  
/****************************************************************************
* top_pam_amba :: TX_TX_CLOCK_CONTROL 
***************************************************************************/
#define TX_TX_CLOCK_CONTROL_RESERVED0_MASK                                                         0x0000c000   /*!< RESERVED0 */ 
#define TX_TX_CLOCK_CONTROL_RESERVED0_SHIFT                                                        14  
#define TX_TX_CLOCK_CONTROL_TXG_PI_GLPBK_CLK_EN_MASK                                               0x00002000   /*!< TXG_PI_GLPBK_CLK_EN */ 
#define TX_TX_CLOCK_CONTROL_TXG_PI_GLPBK_CLK_EN_SHIFT                                              13  
#define TX_TX_CLOCK_CONTROL_TXG_DATA_SMPL_CLK_EN_MASK                                              0x00001000   /*!< TXG_DATA_SMPL_CLK_EN */ 
#define TX_TX_CLOCK_CONTROL_TXG_DATA_SMPL_CLK_EN_SHIFT                                             12  
#define TX_TX_CLOCK_CONTROL_TXG_NGEN_CLK_EN_MASK                                                   0x00000800   /*!< TXG_NGEN_CLK_EN */ 
#define TX_TX_CLOCK_CONTROL_TXG_NGEN_CLK_EN_SHIFT                                                  11  
#define TX_TX_CLOCK_CONTROL_TXG_PHSDET_CLK_SEL_MASK                                                0x00000400   /*!< TXG_PHSDET_CLK_SEL */ 
#define TX_TX_CLOCK_CONTROL_TXG_PHSDET_CLK_SEL_SHIFT                                               10  
#define TX_TX_CLOCK_CONTROL_TXG_PHSDET_CLK_EN_MASK                                                 0x00000200   /*!< TXG_PHSDET_CLK_EN */ 
#define TX_TX_CLOCK_CONTROL_TXG_PHSDET_CLK_EN_SHIFT                                                9  
#define TX_TX_CLOCK_CONTROL_TXG_JF_CLK_EN_MASK                                                     0x00000100   /*!< TXG_JF_CLK_EN */ 
#define TX_TX_CLOCK_CONTROL_TXG_JF_CLK_EN_SHIFT                                                    8  
#define TX_TX_CLOCK_CONTROL_TXG_LNCLK_ADJ_CLK_EN_MASK                                              0x00000080   /*!< TXG_LNCLK_ADJ_CLK_EN */ 
#define TX_TX_CLOCK_CONTROL_TXG_LNCLK_ADJ_CLK_EN_SHIFT                                             7  
#define TX_TX_CLOCK_CONTROL_TXG_PM_CLK_EN_MASK                                                     0x00000040   /*!< TXG_PM_CLK_EN */ 
#define TX_TX_CLOCK_CONTROL_TXG_PM_CLK_EN_SHIFT                                                    6  
#define TX_TX_CLOCK_CONTROL_TXG_AN_CLK_EN_MASK                                                     0x00000020   /*!< TXG_AN_CLK_EN */ 
#define TX_TX_CLOCK_CONTROL_TXG_AN_CLK_EN_SHIFT                                                    5  
#define TX_TX_CLOCK_CONTROL_TXG_RLPBK_CLK_EN_MASK                                                  0x00000010   /*!< TXG_RLPBK_CLK_EN */ 
#define TX_TX_CLOCK_CONTROL_TXG_RLPBK_CLK_EN_SHIFT                                                 4  
#define TX_TX_CLOCK_CONTROL_TXG_GLPBK_CLK_EN_MASK                                                  0x00000008   /*!< TXG_GLPBK_CLK_EN */ 
#define TX_TX_CLOCK_CONTROL_TXG_GLPBK_CLK_EN_SHIFT                                                 3  
#define TX_TX_CLOCK_CONTROL_RESERVED1_MASK                                                         0x00000006   /*!< RESERVED1 */ 
#define TX_TX_CLOCK_CONTROL_RESERVED1_SHIFT                                                        1  
#define TX_TX_CLOCK_CONTROL_TXG_T20_CLK_EN_MASK                                                    0x00000001   /*!< TXG_T20_CLK_EN */ 
#define TX_TX_CLOCK_CONTROL_TXG_T20_CLK_EN_SHIFT                                                   0  
/****************************************************************************
* top_pam_amba :: TX_TX_CONFIG_CONTROL 
***************************************************************************/
#define TX_TX_CONFIG_CONTROL_TX_AN_DATA_SEL_MASK                                                   0x00008000   /*!< TX_AN_DATA_SEL */ 
#define TX_TX_CONFIG_CONTROL_TX_AN_DATA_SEL_SHIFT                                                  15  
#define TX_TX_CONFIG_CONTROL_TX_PLL_LOCK_OVRD_VAL_MASK                                             0x00004000   /*!< TX_PLL_LOCK_OVRD_VAL */ 
#define TX_TX_CONFIG_CONTROL_TX_PLL_LOCK_OVRD_VAL_SHIFT                                            14  
#define TX_TX_CONFIG_CONTROL_TX_PLL_LOCK_OVRD_MASK                                                 0x00002000   /*!< TX_PLL_LOCK_OVRD */ 
#define TX_TX_CONFIG_CONTROL_TX_PLL_LOCK_OVRD_SHIFT                                                13  
#define TX_TX_CONFIG_CONTROL_TX_PWRDN_MASK                                                         0x00001000   /*!< TX_PWRDN */ 
#define TX_TX_CONFIG_CONTROL_TX_PWRDN_SHIFT                                                        12  
#define TX_TX_CONFIG_CONTROL_IDDQ_MASK                                                             0x00000800   /*!< IDDQ */ 
#define TX_TX_CONFIG_CONTROL_IDDQ_SHIFT                                                            11  
#define TX_TX_CONFIG_CONTROL_RST_SEQ_DIS_MASK                                                      0x00000400   /*!< RST_SEQ_DIS */ 
#define TX_TX_CONFIG_CONTROL_RST_SEQ_DIS_SHIFT                                                     10  
#define TX_TX_CONFIG_CONTROL_TX_PAM4_MODE_MASK                                                     0x00000380   /*!< TX_PAM4_MODE */ 
#define TX_TX_CONFIG_CONTROL_TX_PAM4_MODE_SHIFT                                                    7  
#define TX_TX_CONFIG_CONTROL_TX_OSR_MODE_MASK                                                      0x00000078   /*!< TX_OSR_MODE */ 
#define TX_TX_CONFIG_CONTROL_TX_OSR_MODE_SHIFT                                                     3  
#define TX_TX_CONFIG_CONTROL_TX_MODE_MASK                                                          0x00000006   /*!< TX_MODE */ 
#define TX_TX_CONFIG_CONTROL_TX_MODE_SHIFT                                                         1  
#define TX_TX_CONFIG_CONTROL_TX_DISABLE_MASK                                                       0x00000001   /*!< TX_DISABLE */ 
#define TX_TX_CONFIG_CONTROL_TX_DISABLE_SHIFT                                                      0  
/****************************************************************************
* top_pam_amba :: TX_TX_RESET_CONTROL 
***************************************************************************/
#define TX_TX_RESET_CONTROL_RESERVED0_MASK                                                         0x0000e000   /*!< RESERVED0 */ 
#define TX_TX_RESET_CONTROL_RESERVED0_SHIFT                                                        13  
#define TX_TX_RESET_CONTROL_TXG_PI_GLPBK_RST_MASK                                                  0x00001000   /*!< TXG_PI_GLPBK_RST */ 
#define TX_TX_RESET_CONTROL_TXG_PI_GLPBK_RST_SHIFT                                                 12  
#define TX_TX_RESET_CONTROL_TXG_PHSDET_RST_MASK                                                    0x00000800   /*!< TXG_PHSDET_RST */ 
#define TX_TX_RESET_CONTROL_TXG_PHSDET_RST_SHIFT                                                   11  
#define TX_TX_RESET_CONTROL_TXG_JF_RST_MASK                                                        0x00000400   /*!< TXG_JF_RST */ 
#define TX_TX_RESET_CONTROL_TXG_JF_RST_SHIFT                                                       10  
#define TX_TX_RESET_CONTROL_TXG_BH_INT_PLL_CTRL_RSTB_MASK                                          0x00000200   /*!< TXG_BH_INT_PLL_CTRL_RSTB */ 
#define TX_TX_RESET_CONTROL_TXG_BH_INT_PLL_CTRL_RSTB_SHIFT                                         9  
#define TX_TX_RESET_CONTROL_TXG_AN_RST_MASK                                                        0x00000100   /*!< TXG_AN_RST */ 
#define TX_TX_RESET_CONTROL_TXG_AN_RST_SHIFT                                                       8  
#define TX_TX_RESET_CONTROL_TXG_BHCOM_RST_MASK                                                     0x00000080   /*!< TXG_BHCOM_RST */ 
#define TX_TX_RESET_CONTROL_TXG_BHCOM_RST_SHIFT                                                    7  
#define TX_TX_RESET_CONTROL_TXG_LNCLK_ADJ_RST_MASK                                                 0x00000040   /*!< TXG_LNCLK_ADJ_RST */ 
#define TX_TX_RESET_CONTROL_TXG_LNCLK_ADJ_RST_SHIFT                                                6  
#define TX_TX_RESET_CONTROL_TXG_PM_RST_MASK                                                        0x00000020   /*!< TXG_PM_RST */ 
#define TX_TX_RESET_CONTROL_TXG_PM_RST_SHIFT                                                       5  
#define TX_TX_RESET_CONTROL_TXG_NGEN_RST_MASK                                                      0x00000010   /*!< TXG_NGEN_RST */ 
#define TX_TX_RESET_CONTROL_TXG_NGEN_RST_SHIFT                                                     4  
#define TX_TX_RESET_CONTROL_TXG_RLPBK_RST_MASK                                                     0x00000008   /*!< TXG_RLPBK_RST */ 
#define TX_TX_RESET_CONTROL_TXG_RLPBK_RST_SHIFT                                                    3  
#define TX_TX_RESET_CONTROL_TXG_GLPBK_RST_MASK                                                     0x00000004   /*!< TXG_GLPBK_RST */ 
#define TX_TX_RESET_CONTROL_TXG_GLPBK_RST_SHIFT                                                    2  
#define TX_TX_RESET_CONTROL_TXG_DATA_SMPL_RST_MASK                                                 0x00000002   /*!< TXG_DATA_SMPL_RST */ 
#define TX_TX_RESET_CONTROL_TXG_DATA_SMPL_RST_SHIFT                                                1  
#define TX_TX_RESET_CONTROL_RESERVED1_MASK                                                         0x00000001   /*!< RESERVED1 */ 
#define TX_TX_RESET_CONTROL_RESERVED1_SHIFT                                                        0  
/****************************************************************************
* top_pam_amba :: TXCOM_CKRST_CTRL_PAM_TXCOM_LANE_CLK_RESET_N_POWERDOWN_CONTROL 
***************************************************************************/
#define TXCOM_CKRST_CTRL_PAM_TXCOM_LANE_CLK_RESET_N_POWERDOWN_CONTROL_RESERVED0_MASK               0x0000fffe   /*!< RESERVED0 */ 
#define TXCOM_CKRST_CTRL_PAM_TXCOM_LANE_CLK_RESET_N_POWERDOWN_CONTROL_RESERVED0_SHIFT              1  
#define TXCOM_CKRST_CTRL_PAM_TXCOM_LANE_CLK_RESET_N_POWERDOWN_CONTROL_TX_LN_DP_S_RSTB_MASK         0x00000001   /*!< TX_LN_DP_S_RSTB */ 
#define TXCOM_CKRST_CTRL_PAM_TXCOM_LANE_CLK_RESET_N_POWERDOWN_CONTROL_TX_LN_DP_S_RSTB_SHIFT        0  
/****************************************************************************
* top_pam_amba :: TXCOM_CKRST_CTRL_PAM_TXCOM_UC_ACK_LANE_CONTROL 
***************************************************************************/
#define TXCOM_CKRST_CTRL_PAM_TXCOM_UC_ACK_LANE_CONTROL_RESERVED0_MASK                              0x0000fffc   /*!< RESERVED0 */ 
#define TXCOM_CKRST_CTRL_PAM_TXCOM_UC_ACK_LANE_CONTROL_RESERVED0_SHIFT                             2  
#define TXCOM_CKRST_CTRL_PAM_TXCOM_UC_ACK_LANE_CONTROL_TX_UC_ACK_LANE_DP_RESET_MASK                0x00000002   /*!< TX_UC_ACK_LANE_DP_RESET */ 
#define TXCOM_CKRST_CTRL_PAM_TXCOM_UC_ACK_LANE_CONTROL_TX_UC_ACK_LANE_DP_RESET_SHIFT               1  
#define TXCOM_CKRST_CTRL_PAM_TXCOM_UC_ACK_LANE_CONTROL_TX_UC_ACK_LANE_CFG_DONE_MASK                0x00000001   /*!< TX_UC_ACK_LANE_CFG_DONE */ 
#define TXCOM_CKRST_CTRL_PAM_TXCOM_UC_ACK_LANE_CONTROL_TX_UC_ACK_LANE_CFG_DONE_SHIFT               0  
/****************************************************************************
* core_wrapper_chan_amba :: CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER 
***************************************************************************/
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_RESERVED0_MASK                                  0x0000c000   /*!< RESERVED0 */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_RESERVED0_SHIFT                                 14  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_TX_SSRPQ_GEN_SW_RSTB_MASK                    0x00002000   /*!< MD_TX_SSRPQ_GEN_SW_RSTB */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_TX_SSRPQ_GEN_SW_RSTB_SHIFT                   13  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_TX_PCID_GEN_SW_RSTB_MASK                     0x00001000   /*!< MD_TX_PCID_GEN_SW_RSTB */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_TX_PCID_GEN_SW_RSTB_SHIFT                    12  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_TX_PGEN_CL94_SW_RSTB_MASK                    0x00000800   /*!< MD_TX_PGEN_CL94_SW_RSTB */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_TX_PGEN_CL94_SW_RSTB_SHIFT                   11  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_RESERVED1_MASK                                  0x000007c0   /*!< RESERVED1 */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_RESERVED1_SHIFT                                 6  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_TX_KP4_SW_RSTB_MASK                          0x00000020   /*!< MD_TX_KP4_SW_RSTB */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_TX_KP4_SW_RSTB_SHIFT                         5  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_FEC_GLOOP_WR_SW_RSTB_MASK                    0x00000010   /*!< MD_FEC_GLOOP_WR_SW_RSTB */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_FEC_GLOOP_WR_SW_RSTB_SHIFT                   4  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_CTRL_GEN_SW_RSTB_MASK                        0x00000008   /*!< MD_CTRL_GEN_SW_RSTB */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_CTRL_GEN_SW_RSTB_SHIFT                       3  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_SCRAMBLER_SW_RSTB_MASK                       0x00000004   /*!< MD_SCRAMBLER_SW_RSTB */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_SCRAMBLER_SW_RSTB_SHIFT                      2  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_TX_JWRAPPER_SW_RSTB_MASK                     0x00000002   /*!< MD_TX_JWRAPPER_SW_RSTB */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_TX_JWRAPPER_SW_RSTB_SHIFT                    1  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_CORE_TX_SW_RSTB_MASK                         0x00000001   /*!< MD_CORE_TX_SW_RSTB */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_0_REGISTER_MD_CORE_TX_SW_RSTB_SHIFT                        0  
/****************************************************************************
* core_wrapper_chan_amba :: CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER 
***************************************************************************/
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER_MISC_SCRAM_BYPASS_MASK                          0x00008000   /*!< MISC_SCRAM_BYPASS */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER_MISC_SCRAM_BYPASS_SHIFT                         15  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER_RESERVED0_MASK                                  0x00007fe0   /*!< RESERVED0 */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER_RESERVED0_SHIFT                                 5  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER_MISC_SCRAM_DIN_SEL_OVRD_MASK                    0x00000010   /*!< MISC_SCRAM_DIN_SEL_OVRD */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER_MISC_SCRAM_DIN_SEL_OVRD_SHIFT                   4  
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER_MISC_SCRAM_DIN_SEL_OVAL_MASK                    0x0000000f   /*!< MISC_SCRAM_DIN_SEL_OVAL */ 
#define CORE_WRAPPER_TX_CORE_TX_CONTROL_1_REGISTER_MISC_SCRAM_DIN_SEL_OVAL_SHIFT                   0  
/****************************************************************************
* core_wrapper_chan_amba :: CORE_WRAPPER_TX_PGEN_CL94_CSR0 
***************************************************************************/
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_DATAPATH_SELECT_MASK                              0x00008000   /*!< PGEN_CL94_DATAPATH_SELECT */ 
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_DATAPATH_SELECT_SHIFT                             15  
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_RESERVED0_MASK                                              0x00007fc0   /*!< RESERVED0 */ 
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_RESERVED0_SHIFT                                             6  
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_ACTIVE_MASK                                       0x00000020   /*!< PGEN_CL94_ACTIVE */ 
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_ACTIVE_SHIFT                                      5  
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_TFRM_DISAB_MASK                                   0x00000010   /*!< PGEN_CL94_TFRM_DISAB */ 
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_TFRM_DISAB_SHIFT                                  4  
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_PINV_DISAB_MASK                                   0x00000008   /*!< PGEN_CL94_PINV_DISAB */ 
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_PINV_DISAB_SHIFT                                  3  
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_ENABLE_MASK                                       0x00000004   /*!< PGEN_CL94_ENABLE */ 
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_ENABLE_SHIFT                                      2  
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_SW_RSTN_MASK                                      0x00000002   /*!< PGEN_CL94_SW_RSTN */ 
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_SW_RSTN_SHIFT                                     1  
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_CLK_DISAB_MASK                                    0x00000001   /*!< PGEN_CL94_CLK_DISAB */ 
#define CORE_WRAPPER_TX_PGEN_CL94_CSR0_PGEN_CL94_CLK_DISAB_SHIFT                                   0  
/****************************************************************************
* core_wrapper_chan_amba :: CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER 
***************************************************************************/
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_DATAPATH_SELECT_MASK               0x00008000   /*!< TX_SSPRQ_GEN_DATAPATH_SELECT */ 
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_DATAPATH_SELECT_SHIFT              15  
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_RESERVED0_MASK                                  0x00007fc0   /*!< RESERVED0 */ 
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_RESERVED0_SHIFT                                 6  
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_ACTIVE_MASK                        0x00000020   /*!< TX_SSPRQ_GEN_ACTIVE */ 
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_ACTIVE_SHIFT                       5  
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_NOSWAP_MASK                        0x00000010   /*!< TX_SSPRQ_GEN_NOSWAP */ 
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_NOSWAP_SHIFT                       4  
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_NOGRAY_MASK                        0x00000008   /*!< TX_SSPRQ_GEN_NOGRAY */ 
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_NOGRAY_SHIFT                       3  
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_ENABLE_MASK                        0x00000004   /*!< TX_SSPRQ_GEN_ENABLE */ 
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_ENABLE_SHIFT                       2  
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_SW_RSTN_MASK                       0x00000002   /*!< TX_SSPRQ_GEN_SW_RSTN */ 
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_SW_RSTN_SHIFT                      1  
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_CLK_ENA_MASK                       0x00000001   /*!< TX_SSPRQ_GEN_CLK_ENA */ 
#define CORE_WRAPPER_TX_TX_SSPRQ_GEN_CSR0_REGISTER_TX_SSPRQ_GEN_CLK_ENA_SHIFT                      0  
/****************************************************************************
* kp4_kr4_fec_dec_amba :: KP4_KR4_FEC_DEC_KP4_DEC_CTRL 
***************************************************************************/
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_RESERVED0_MASK                                                0x0000f800   /*!< RESERVED0 */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_RESERVED0_SHIFT                                               11  
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_ADD_UNCORR_IN_SYMB_ERR_MASK                                0x00000400   /*!< MD_ADD_UNCORR_IN_SYMB_ERR */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_ADD_UNCORR_IN_SYMB_ERR_SHIFT                               10  
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_FORCE_HI_SER_ENABLE_MASK                                   0x00000200   /*!< MD_FORCE_HI_SER_ENABLE */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_FORCE_HI_SER_ENABLE_SHIFT                                  9  
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_BYPASS_DEC_MASK                                            0x00000100   /*!< MD_BYPASS_DEC */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_BYPASS_DEC_SHIFT                                           8  
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_DEC_SHORT_LATENCY_MASK                                     0x00000080   /*!< MD_DEC_SHORT_LATENCY */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_DEC_SHORT_LATENCY_SHIFT                                    7  
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_BIT_ERR_CORRECTED_MASK                                     0x00000040   /*!< MD_BIT_ERR_CORRECTED */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_BIT_ERR_CORRECTED_SHIFT                                    6  
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_STAT_LATCH_ALL_MASK                                        0x00000020   /*!< MD_STAT_LATCH_ALL */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_STAT_LATCH_ALL_SHIFT                                       5  
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_STAT_CLR_ALL_MASK                                          0x00000010   /*!< MD_STAT_CLR_ALL */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_STAT_CLR_ALL_SHIFT                                         4  
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_DEC_CLR_ALL_MASK                                           0x00000008   /*!< MD_DEC_CLR_ALL */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_DEC_CLR_ALL_SHIFT                                          3  
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_ERR_COUNT_SAT_EN_MASK                                      0x00000004   /*!< MD_ERR_COUNT_SAT_EN */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_ERR_COUNT_SAT_EN_SHIFT                                     2  
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_ERR_STAT_EN_MASK                                           0x00000002   /*!< MD_ERR_STAT_EN */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_ERR_STAT_EN_SHIFT                                          1  
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_DEC_SYMBOL_SWAP_MASK                                       0x00000001   /*!< MD_DEC_SYMBOL_SWAP */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_CTRL_MD_DEC_SYMBOL_SWAP_SHIFT                                      0  
/****************************************************************************
* kp4_kr4_fec_dec_amba :: KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1 
***************************************************************************/
#define KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_MASK_A_ID_MASK                           0x0000fe00   /*!< MD_ERR_INJ_MASK_A_ID */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_MASK_A_ID_SHIFT                          9  
#define KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_MASK_B_ID_MASK                           0x000001fc   /*!< MD_ERR_INJ_MASK_B_ID */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_MASK_B_ID_SHIFT                          2  
#define KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_ZERO_DATA_MASK                           0x00000002   /*!< MD_ERR_INJ_ZERO_DATA */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_ZERO_DATA_SHIFT                          1  
#define KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_EN_MASK                                  0x00000001   /*!< MD_ERR_INJ_EN */ 
#define KP4_KR4_FEC_DEC_KP4_DEC_ERR_INJ_CTRL_1_MD_ERR_INJ_EN_SHIFT                                 0  
/****************************************************************************
* fec_dec_top_amba :: FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG 
***************************************************************************/
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_RESERVED0_MASK                                         0x0000ff00   /*!< RESERVED0 */ 
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_RESERVED0_SHIFT                                        8  
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN3_RS544_FEC_EN_MASK                             0x00000080   /*!< MODE_LN3_RS544_FEC_EN */ 
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN3_RS544_FEC_EN_SHIFT                            7  
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN2_RS544_FEC_EN_MASK                             0x00000040   /*!< MODE_LN2_RS544_FEC_EN */ 
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN2_RS544_FEC_EN_SHIFT                            6  
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN1_RS544_FEC_EN_MASK                             0x00000020   /*!< MODE_LN1_RS544_FEC_EN */ 
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN1_RS544_FEC_EN_SHIFT                            5  
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN0_RS544_FEC_EN_MASK                             0x00000010   /*!< MODE_LN0_RS544_FEC_EN */ 
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN0_RS544_FEC_EN_SHIFT                            4  
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN3_RS528_FEC_EN_MASK                             0x00000008   /*!< MODE_LN3_RS528_FEC_EN */ 
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN3_RS528_FEC_EN_SHIFT                            3  
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN2_RS528_FEC_EN_MASK                             0x00000004   /*!< MODE_LN2_RS528_FEC_EN */ 
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN2_RS528_FEC_EN_SHIFT                            2  
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN1_RS528_FEC_EN_MASK                             0x00000002   /*!< MODE_LN1_RS528_FEC_EN */ 
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN1_RS528_FEC_EN_SHIFT                            1  
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN0_RS528_FEC_EN_MASK                             0x00000001   /*!< MODE_LN0_RS528_FEC_EN */ 
#define FEC_DEC_TOP_CFG_FEC_MODE_STATUS_REG_MODE_LN0_RS528_FEC_EN_SHIFT                            0  
#define FEC_DEC_TOP_CFG_OVR_ENABLE_REG_OVR_EN_CFG_DEC_FWD_MASK                                     0x00000800   /*!< OVR_EN_CFG_DEC_FWD */ 
#define FEC_DEC_TOP_CFG_OVR_ENABLE_REG_OVR_EN_CFG_DEC_FWD_SHIFT                                    11  
/****************************************************************************
* fec_dec_top_amba :: FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG 
***************************************************************************/
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_DEC_FWD_3_MASK                                  0x00008000   /*!< CFG_DEC_FWD_3 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_DEC_FWD_3_SHIFT                                 15  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_DEC_FWD_2_MASK                                  0x00004000   /*!< CFG_DEC_FWD_2 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_DEC_FWD_2_SHIFT                                 14  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_DEC_FWD_1_MASK                                  0x00002000   /*!< CFG_DEC_FWD_1 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_DEC_FWD_1_SHIFT                                 13  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_DEC_FWD_0_MASK                                  0x00001000   /*!< CFG_DEC_FWD_0 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_DEC_FWD_0_SHIFT                                 12  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_BERLINETTA_MODE_3_MASK                          0x00000800   /*!< CFG_BERLINETTA_MODE_3 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_BERLINETTA_MODE_3_SHIFT                         11  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_BERLINETTA_MODE_2_MASK                          0x00000400   /*!< CFG_BERLINETTA_MODE_2 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_BERLINETTA_MODE_2_SHIFT                         10  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_BERLINETTA_MODE_1_MASK                          0x00000200   /*!< CFG_BERLINETTA_MODE_1 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_BERLINETTA_MODE_1_SHIFT                         9  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_BERLINETTA_MODE_0_MASK                          0x00000100   /*!< CFG_BERLINETTA_MODE_0 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_CFG_BERLINETTA_MODE_0_SHIFT                         8  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_RESERVED0_MASK                                      0x000000e0   /*!< RESERVED0 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_RESERVED0_SHIFT                                     5  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_200G_8LN_0_MASK                                0x00000010   /*!< MODE_200G_8LN_0 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_200G_8LN_0_SHIFT                               4  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_100G_4LN_4_M3D_MASK                            0x00000008   /*!< MODE_100G_4LN_4_M3D */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_100G_4LN_4_M3D_SHIFT                           3  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_50G_2LN_6_M4D_MASK                             0x00000004   /*!< MODE_50G_2LN_6_M4D */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_50G_2LN_6_M4D_SHIFT                            2  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_50G_2LN_4_M4D_MASK                             0x00000002   /*!< MODE_50G_2LN_4_M4D */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_50G_2LN_4_M4D_SHIFT                            1  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_50G_2LN_2_M4D_MASK                             0x00000001   /*!< MODE_50G_2LN_2_M4D */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_1_REG_MODE_50G_2LN_2_M4D_SHIFT                            0  
/****************************************************************************
* fec_dec_top_amba :: FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG 
***************************************************************************/
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_RESERVED0_MASK                                        0x0000c000   /*!< RESERVED0 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_RESERVED0_SHIFT                                       14  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_200G_4LN_0_MASK                                  0x00002000   /*!< MODE_200G_4LN_0 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_200G_4LN_0_SHIFT                                 13  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_100G_4LN_0_MASK                                  0x00001000   /*!< MODE_100G_4LN_0 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_100G_4LN_0_SHIFT                                 12  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_100G_2LN_2_MASK                                  0x00000800   /*!< MODE_100G_2LN_2 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_100G_2LN_2_SHIFT                                 11  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_100G_2LN_0_MASK                                  0x00000400   /*!< MODE_100G_2LN_0 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_100G_2LN_0_SHIFT                                 10  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_2LN_2_MASK                                   0x00000200   /*!< MODE_50G_2LN_2 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_2LN_2_SHIFT                                  9  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_2LN_0_MASK                                   0x00000100   /*!< MODE_50G_2LN_0 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_2LN_0_SHIFT                                  8  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_1LN_3_MASK                                   0x00000080   /*!< MODE_50G_1LN_3 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_1LN_3_SHIFT                                  7  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_1LN_2_MASK                                   0x00000040   /*!< MODE_50G_1LN_2 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_1LN_2_SHIFT                                  6  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_1LN_1_MASK                                   0x00000020   /*!< MODE_50G_1LN_1 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_1LN_1_SHIFT                                  5  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_1LN_0_MASK                                   0x00000010   /*!< MODE_50G_1LN_0 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_50G_1LN_0_SHIFT                                  4  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_25G_1LN_3_MASK                                   0x00000008   /*!< MODE_25G_1LN_3 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_25G_1LN_3_SHIFT                                  3  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_25G_1LN_2_MASK                                   0x00000004   /*!< MODE_25G_1LN_2 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_25G_1LN_2_SHIFT                                  2  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_25G_1LN_1_MASK                                   0x00000002   /*!< MODE_25G_1LN_1 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_25G_1LN_1_SHIFT                                  1  
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_25G_1LN_0_MASK                                   0x00000001   /*!< MODE_25G_1LN_0 */ 
#define FEC_DEC_TOP_CFG_PORT_MODE_STATUS_REG_MODE_25G_1LN_0_SHIFT                                  0  
#define FEC_ENC_TOP_KP4_ENC_OVR_CFG_CTRL_OVR_EN_CFG_DEC_FWD_MASK                                   0x00000100   /*!< OVR_EN_CFG_DEC_FWD */ 
#define FEC_ENC_TOP_KP4_ENC_OVR_CFG_CTRL_OVR_EN_CFG_DEC_FWD_SHIFT                                  8  
/****************************************************************************
* pcs_rcv_amba :: PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER 
***************************************************************************/
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER_DSKW0_ALIGN_LIVE_STAT_MASK                         0x00000001   /*!< DSKW0_ALIGN_LIVE_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER_DSKW0_ALIGN_LIVE_STAT_SHIFT                        0  
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER_DSKW1_ALIGN_LIVE_STAT_MASK                         0x00000002   /*!< DSKW1_ALIGN_LIVE_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER_DSKW1_ALIGN_LIVE_STAT_SHIFT                        1  
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER_RESERVED0_MASK                                     0x0000000c   /*!< RESERVED0 */ 
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER_RESERVED0_SHIFT                                    2  
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER_DSKW0_LOSS_ALIGN_LIVE_STAT_MASK                    0x00000010   /*!< DSKW0_LOSS_ALIGN_LIVE_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER_DSKW0_LOSS_ALIGN_LIVE_STAT_SHIFT                   4  
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER_DSKW1_LOSS_ALIGN_LIVE_STAT_MASK                    0x00000020   /*!< DSKW1_LOSS_ALIGN_LIVE_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER_DSKW1_LOSS_ALIGN_LIVE_STAT_SHIFT                   5  
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER_RESERVED1_MASK                                     0x0000ffc0   /*!< RESERVED1 */ 
#define PCS_RCV_PCS_RCV_DSKW_LIVE_STAT_REGISTER_RESERVED1_SHIFT                                    6  
/****************************************************************************
* pcs_rcv_amba :: PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER 
***************************************************************************/
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_SKEW0_STAT_MASK                              0x0000001f   /*!< SKEW0_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_SKEW0_STAT_SHIFT                             0  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_SKEW1_STAT_MASK                              0x000003e0   /*!< SKEW1_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_SKEW1_STAT_SHIFT                             5  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_SKEW2_STAT_MASK                              0x00007c00   /*!< SKEW2_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_SKEW2_STAT_SHIFT                             10  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_RESERVED0_MASK                               0x00008000   /*!< RESERVED0 */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT0_TYPE_REGISTER_RESERVED0_SHIFT                              15  
/****************************************************************************
* pcs_rcv_amba :: PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER 
***************************************************************************/
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_SKEW3_STAT_MASK                              0x0000001f   /*!< SKEW3_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_SKEW3_STAT_SHIFT                             0  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_SKEW4_STAT_MASK                              0x000003e0   /*!< SKEW4_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_SKEW4_STAT_SHIFT                             5  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_SKEW5_STAT_MASK                              0x00007c00   /*!< SKEW5_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_SKEW5_STAT_SHIFT                             10  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_RESERVED0_MASK                               0x00008000   /*!< RESERVED0 */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT1_TYPE_REGISTER_RESERVED0_SHIFT                              15  
/****************************************************************************
* pcs_rcv_amba :: PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER 
***************************************************************************/
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_SKEW6_STAT_MASK                              0x0000001f   /*!< SKEW6_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_SKEW6_STAT_SHIFT                             0  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_SKEW7_STAT_MASK                              0x000003e0   /*!< SKEW7_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_SKEW7_STAT_SHIFT                             5  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_SKEW8_STAT_MASK                              0x00007c00   /*!< SKEW8_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_SKEW8_STAT_SHIFT                             10  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_RESERVED0_MASK                               0x00008000   /*!< RESERVED0 */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT2_TYPE_REGISTER_RESERVED0_SHIFT                              15  
/****************************************************************************
* pcs_rcv_amba :: PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER 
***************************************************************************/
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_SKEW9_STAT_MASK                              0x0000001f   /*!< SKEW9_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_SKEW9_STAT_SHIFT                             0  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_SKEW10_STAT_MASK                             0x000003e0   /*!< SKEW10_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_SKEW10_STAT_SHIFT                            5  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_SKEW11_STAT_MASK                             0x00007c00   /*!< SKEW11_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_SKEW11_STAT_SHIFT                            10  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_RESERVED0_MASK                               0x00008000   /*!< RESERVED0 */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT3_TYPE_REGISTER_RESERVED0_SHIFT                              15  
/****************************************************************************
* pcs_rcv_amba :: PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER 
***************************************************************************/
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_SKEW12_STAT_MASK                             0x0000001f   /*!< SKEW12_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_SKEW12_STAT_SHIFT                            0  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_SKEW13_STAT_MASK                             0x000003e0   /*!< SKEW13_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_SKEW13_STAT_SHIFT                            5  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_SKEW14_STAT_MASK                             0x00007c00   /*!< SKEW14_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_SKEW14_STAT_SHIFT                            10  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_RESERVED0_MASK                               0x00008000   /*!< RESERVED0 */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT4_TYPE_REGISTER_RESERVED0_SHIFT                              15  
/****************************************************************************
* pcs_rcv_amba :: PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER 
***************************************************************************/
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_SKEW15_STAT_MASK                             0x0000001f   /*!< SKEW15_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_SKEW15_STAT_SHIFT                            0  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_SKEW16_STAT_MASK                             0x000003e0   /*!< SKEW16_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_SKEW16_STAT_SHIFT                            5  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_SKEW17_STAT_MASK                             0x00007c00   /*!< SKEW17_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_SKEW17_STAT_SHIFT                            10  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_RESERVED0_MASK                               0x00008000   /*!< RESERVED0 */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT5_TYPE_REGISTER_RESERVED0_SHIFT                              15  
/****************************************************************************
* pcs_rcv_amba :: PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER 
***************************************************************************/
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER_SKEW18_STAT_MASK                             0x0000001f   /*!< SKEW18_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER_SKEW18_STAT_SHIFT                            0  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER_SKEW19_STAT_MASK                             0x000003e0   /*!< SKEW19_STAT */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER_SKEW19_STAT_SHIFT                            5  
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER_RESERVED0_MASK                               0x0000fc00   /*!< RESERVED0 */ 
#define PCS_RCV_PCS_RCV_DSKW_SKEW_STAT6_TYPE_REGISTER_RESERVED0_SHIFT                              10  
/****************************************************************************
* pcs_rcv_amba :: PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER 
***************************************************************************/
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_FAST_BLOCK_LOCK_EN_MASK                            0x00000001   /*!< FAST_BLOCK_LOCK_EN */ 
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_FAST_BLOCK_LOCK_EN_SHIFT                           0  
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_BLOCK_LOCK_LOW_LATENCY_EN_MASK                     0x00000002   /*!< BLOCK_LOCK_LOW_LATENCY_EN */ 
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_BLOCK_LOCK_LOW_LATENCY_EN_SHIFT                    1  
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_DIS_BIP_AMLOCK_MASK                                0x00000004   /*!< DIS_BIP_AMLOCK */ 
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_DIS_BIP_AMLOCK_SHIFT                               2  
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_BIP_CNT_CLEAR_MASK                                 0x00000008   /*!< BIP_CNT_CLEAR */ 
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_BIP_CNT_CLEAR_SHIFT                                3  
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_DESKEW_DEPTH_MASK                                  0x000001f0   /*!< DESKEW_DEPTH */ 
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_DESKEW_DEPTH_SHIFT                                 4  
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_DESKEW_DEPTH_50G_MASK                              0x00007e00   /*!< DESKEW_DEPTH_50G */ 
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_DESKEW_DEPTH_50G_SHIFT                             9  
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_RESERVED0_MASK                                     0x00008000   /*!< RESERVED0 */ 
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG0_REGISTER_RESERVED0_SHIFT                                    15  
/****************************************************************************
* pcs_rcv_amba :: PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER 
***************************************************************************/
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER_DESKEW_DEPTH_40G_MASK                              0x0000003f   /*!< DESKEW_DEPTH_40G */ 
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER_DESKEW_DEPTH_40G_SHIFT                             0  
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER_RESERVED0_MASK                                     0x000000c0   /*!< RESERVED0 */ 
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER_RESERVED0_SHIFT                                    6  
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER_GRP1_DIS_BIP_AMLOCK_MASK                           0x00000100   /*!< GRP1_DIS_BIP_AMLOCK */ 
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER_GRP1_DIS_BIP_AMLOCK_SHIFT                          8  
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER_GRP1_BIP_CNT_CLEAR_MASK                            0x00000200   /*!< GRP1_BIP_CNT_CLEAR */ 
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER_GRP1_BIP_CNT_CLEAR_SHIFT                           9  
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER_RESERVED1_MASK                                     0x0000fc00   /*!< RESERVED1 */ 
#define PCS_RCV_PCS_RCV_LANE_MON_CNFG1_REGISTER_RESERVED1_SHIFT                                    10  
/****************************************************************************
* pcs_premux_amba :: PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER 
***************************************************************************/
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_SOFT_RST_EN_CNFG_MASK                 0x00000001   /*!< BNDL0_HI_BER_SOFT_RST_EN_CNFG */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_SOFT_RST_EN_CNFG_SHIFT                0  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_EN_OVRD_EN_CNFG_MASK                  0x00000002   /*!< BNDL0_HI_BER_EN_OVRD_EN_CNFG */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_EN_OVRD_EN_CNFG_SHIFT                 1  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_EN_OVRD_VAL_CNFG_MASK                 0x00000004   /*!< BNDL0_HI_BER_EN_OVRD_VAL_CNFG */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_EN_OVRD_VAL_CNFG_SHIFT                2  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_WIN_SZ_OVRD_EN_CNFG_MASK              0x00000008   /*!< BNDL0_HI_BER_WIN_SZ_OVRD_EN_CNFG */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_WIN_SZ_OVRD_EN_CNFG_SHIFT             3  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_ERR_THRESH_OVRD_EN_CNFG_MASK          0x00000010   /*!< BNDL0_HI_BER_ERR_THRESH_OVRD_EN_CNFG */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_ERR_THRESH_OVRD_EN_CNFG_SHIFT         4  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_ERR_CNTR_CLR_CNFG_MASK                0x00000020   /*!< BNDL0_HI_BER_ERR_CNTR_CLR_CNFG */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_HI_BER_ERR_CNTR_CLR_CNFG_SHIFT               5  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_RESERVED0_MASK                                     0x000000c0   /*!< RESERVED0 */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_RESERVED0_SHIFT                                    6  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_LF_SOFT_RST_EN_CNFG_MASK                     0x00000100   /*!< BNDL0_LF_SOFT_RST_EN_CNFG */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_LF_SOFT_RST_EN_CNFG_SHIFT                    8  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_LF_EN_OVRD_EN_CNFG_MASK                      0x00000200   /*!< BNDL0_LF_EN_OVRD_EN_CNFG */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_LF_EN_OVRD_EN_CNFG_SHIFT                     9  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_LF_EN_OVRD_VAL_CNFG_MASK                     0x00000400   /*!< BNDL0_LF_EN_OVRD_VAL_CNFG */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_LF_EN_OVRD_VAL_CNFG_SHIFT                    10  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_LF_COL_CNT_OVRD_EN_CNFG_MASK                 0x00000800   /*!< BNDL0_LF_COL_CNT_OVRD_EN_CNFG */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_LF_COL_CNT_OVRD_EN_CNFG_SHIFT                11  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_LF_SEQ_CNT_OVRD_EN_CNFG_MASK                 0x00001000   /*!< BNDL0_LF_SEQ_CNT_OVRD_EN_CNFG */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_LF_SEQ_CNT_OVRD_EN_CNFG_SHIFT                12  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_LF_GEN_HI_BER_MASK_EN_CNFG_MASK              0x00002000   /*!< BNDL0_LF_GEN_HI_BER_MASK_EN_CNFG */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_BNDL0_LF_GEN_HI_BER_MASK_EN_CNFG_SHIFT             13  
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_RESERVED1_MASK                                     0x0000c000   /*!< RESERVED1 */ 
#define PCS_PREMUX_BNDL0_DEFT_GEN_CNFG_REGISTER_RESERVED1_SHIFT                                    14  
/****************************************************************************
* pcs_premux_amba :: PCS_PREMUX_PATT_CHK0_CNFG_REGISTER 
***************************************************************************/
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_EN_CNFG_MASK                                  0x00000001   /*!< PATT_CHK0_EN_CNFG */ 
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_EN_CNFG_SHIFT                                 0  
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SH_MASK_CNFG_MASK                             0x00000002   /*!< PATT_CHK0_SH_MASK_CNFG */ 
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SH_MASK_CNFG_SHIFT                            1  
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SH_VAL_CNFG_MASK                              0x0000000c   /*!< PATT_CHK0_SH_VAL_CNFG */ 
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SH_VAL_CNFG_SHIFT                             2  
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SATURATION_EN_CNFG_MASK                       0x00000010   /*!< PATT_CHK0_SATURATION_EN_CNFG */ 
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_SATURATION_EN_CNFG_SHIFT                      4  
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_CLEAR_CNFG_MASK                      0x00000020   /*!< PATT_CHK0_ERR_CNTR_CLEAR_CNFG */ 
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_CLEAR_CNFG_SHIFT                     5  
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_STAT_LATCH_CNFG_MASK                 0x00000040   /*!< PATT_CHK0_ERR_CNTR_STAT_LATCH_CNFG */ 
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_STAT_LATCH_CNFG_SHIFT                6  
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_STAT_CLEAR_CNFG_MASK                 0x00000080   /*!< PATT_CHK0_ERR_CNTR_STAT_CLEAR_CNFG */ 
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_ERR_CNTR_STAT_CLEAR_CNFG_SHIFT                7  
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_BLK_ERR_CNT_EN_CNFG_MASK                      0x00000100   /*!< PATT_CHK0_BLK_ERR_CNT_EN_CNFG */ 
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_PATT_CHK0_BLK_ERR_CNT_EN_CNFG_SHIFT                     8  
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_RESERVED0_MASK                                          0x0000fe00   /*!< RESERVED0 */ 
#define PCS_PREMUX_PATT_CHK0_CNFG_REGISTER_RESERVED0_SHIFT                                         9  
/****************************************************************************
* pcs_premux_amba :: PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER 
***************************************************************************/
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_AM_DROP_EN_OVRD_EN_CNFG_MASK          0x00000001   /*!< BNDL0_AM_DROP_EN_OVRD_EN_CNFG */ 
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_AM_DROP_EN_OVRD_EN_CNFG_SHIFT         0  
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_AM_DROP_EN_OVRD_VAL_CNFG_MASK         0x00000002   /*!< BNDL0_AM_DROP_EN_OVRD_VAL_CNFG */ 
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_AM_DROP_EN_OVRD_VAL_CNFG_SHIFT        1  
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_DSCR_EN_OVRD_EN_CNFG_MASK             0x00000004   /*!< BNDL0_DSCR_EN_OVRD_EN_CNFG */ 
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_DSCR_EN_OVRD_EN_CNFG_SHIFT            2  
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_DSCR_EN_OVRD_VAL_CNFG_MASK            0x00000008   /*!< BNDL0_DSCR_EN_OVRD_VAL_CNFG */ 
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_DSCR_EN_OVRD_VAL_CNFG_SHIFT           3  
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_AM_RATE_COMP_EN_OVRD_EN_CNFG_MASK     0x00000010   /*!< BNDL0_AM_RATE_COMP_EN_OVRD_EN_CNFG */ 
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_AM_RATE_COMP_EN_OVRD_EN_CNFG_SHIFT    4  
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_AM_RATE_COMP_EN_OVRD_VAL_CNFG_MASK    0x00000060   /*!< BNDL0_AM_RATE_COMP_EN_OVRD_VAL_CNFG */ 
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_BNDL0_AM_RATE_COMP_EN_OVRD_VAL_CNFG_SHIFT   5  
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_RESERVED0_MASK                              0x0000ff80   /*!< RESERVED0 */ 
#define PCS_PREMUX_PREMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_RESERVED0_SHIFT                             7  
/****************************************************************************
* pcs_premux_amba :: PCS_PREMUX_PREMUX_BNDL0_EN_CNFG_REGISTER 
***************************************************************************/
#define PCS_PREMUX_PREMUX_BNDL0_EN_CNFG_REGISTER_BNDL0_EN_OVRD_EN_CNFG_MASK                        0x00000001   /*!< BNDL0_EN_OVRD_EN_CNFG */ 
#define PCS_PREMUX_PREMUX_BNDL0_EN_CNFG_REGISTER_BNDL0_EN_OVRD_EN_CNFG_SHIFT                       0  
#define PCS_PREMUX_PREMUX_BNDL0_EN_CNFG_REGISTER_BNDL0_EN_OVRD_VAL_CNFG_MASK                       0x00000002   /*!< BNDL0_EN_OVRD_VAL_CNFG */ 
#define PCS_PREMUX_PREMUX_BNDL0_EN_CNFG_REGISTER_BNDL0_EN_OVRD_VAL_CNFG_SHIFT                      1  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT 
***************************************************************************/
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_L1_BHIP02_LOCAL_MICRO_IRQ_EN_MASK                     0x00008000   /*!< L1_BHIP02_LOCAL_MICRO_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_L1_BHIP02_LOCAL_MICRO_IRQ_EN_SHIFT                    15  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_RESERVED0_MASK                                        0x00004000   /*!< RESERVED0 */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_RESERVED0_SHIFT                                       14  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_LI_PMD_RPTR_INGR_IRQ_EN_MASK                          0x00002000   /*!< LI_PMD_RPTR_INGR_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_LI_PMD_RPTR_INGR_IRQ_EN_SHIFT                         13  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_LINE_FEC_DEC_IRQ_EN_MASK                              0x00001000   /*!< LINE_FEC_DEC_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_LINE_FEC_DEC_IRQ_EN_SHIFT                             12  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_LINE_PCSRCV_IRQ_EN_MASK                               0x00000800   /*!< LINE_PCSRCV_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_LINE_PCSRCV_IRQ_EN_SHIFT                              11  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_INGRESS_PCS_DMUX_IRQ_EN_MASK                          0x00000400   /*!< INGRESS_PCS_DMUX_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_INGRESS_PCS_DMUX_IRQ_EN_SHIFT                         10  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_MUX_SWITCH_IRQ_EN_MASK                                0x00000200   /*!< MUX_SWITCH_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_MUX_SWITCH_IRQ_EN_SHIFT                               9  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_CLIENT_FEC_ENC_IRQ_EN_MASK                            0x00000100   /*!< CLIENT_FEC_ENC_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_CLIENT_FEC_ENC_IRQ_EN_SHIFT                           8  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_L1_BHIP13_LOCAL_MICRO_IRQ_EN_MASK                     0x00000080   /*!< L1_BHIP13_LOCAL_MICRO_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_L1_BHIP13_LOCAL_MICRO_IRQ_EN_SHIFT                    7  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_CL_PCS_TX_IRQ_EN_MASK                                 0x00000040   /*!< CL_PCS_TX_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_CL_PCS_TX_IRQ_EN_SHIFT                                6  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_CL_PMD_RPTR_EGRS_IRQ_EN_MASK                          0x00000020   /*!< CL_PMD_RPTR_EGRS_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_CL_PMD_RPTR_EGRS_IRQ_EN_SHIFT                         5  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_CL_FEC_DEC_IRQ_EN_MASK                                0x00000010   /*!< CL_FEC_DEC_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_CL_FEC_DEC_IRQ_EN_SHIFT                               4  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_CL_PCSRCV_IRQ_EN_MASK                                 0x00000008   /*!< CL_PCSRCV_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_CL_PCSRCV_IRQ_EN_SHIFT                                3  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_EGRESS_PCS_MUX_IRQ_EN_MASK                            0x00000004   /*!< EGRESS_PCS_MUX_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_EGRESS_PCS_MUX_IRQ_EN_SHIFT                           2  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_LI_PCS_TX_IRQ_EN_MASK                                 0x00000002   /*!< LI_PCS_TX_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_LI_PCS_TX_IRQ_EN_SHIFT                                1  
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_LI_FEC_ENC_IRQ_EN_MASK                                0x00000001   /*!< LI_FEC_ENC_IRQ_EN */ 
#define QUAD_SLV01_GLOBAL_IRQ_EN_REG_IRQ_INT_LI_FEC_ENC_IRQ_EN_SHIFT                               0  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT 
***************************************************************************/
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_L1_BHIP02_LOCAL_MICRO_IRQ_STS_MASK                   0x00008000   /*!< L1_BHIP02_LOCAL_MICRO_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_L1_BHIP02_LOCAL_MICRO_IRQ_STS_SHIFT                  15  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_RESERVED0_MASK                                       0x00004000   /*!< RESERVED0 */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_RESERVED0_SHIFT                                      14  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_LI_PMD_RPTR_INGR_IRQ_STS_MASK                        0x00002000   /*!< LI_PMD_RPTR_INGR_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_LI_PMD_RPTR_INGR_IRQ_STS_SHIFT                       13  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_LINE_FEC_DEC_IRQ_STS_MASK                            0x00001000   /*!< LINE_FEC_DEC_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_LINE_FEC_DEC_IRQ_STS_SHIFT                           12  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_LINE_PCSRCV_IRQ_STS_MASK                             0x00000800   /*!< LINE_PCSRCV_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_LINE_PCSRCV_IRQ_STS_SHIFT                            11  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_INGRESS_PCS_DMUX_IRQ_STS_MASK                        0x00000400   /*!< INGRESS_PCS_DMUX_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_INGRESS_PCS_DMUX_IRQ_STS_SHIFT                       10  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_MUX_SWITCH_IRQ_STS_MASK                              0x00000200   /*!< MUX_SWITCH_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_MUX_SWITCH_IRQ_STS_SHIFT                             9  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_CLIENT_FEC_ENC_IRQ_STS_MASK                          0x00000100   /*!< CLIENT_FEC_ENC_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_CLIENT_FEC_ENC_IRQ_STS_SHIFT                         8  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_L1_BHIP13_LOCAL_MICRO_IRQ_STS_MASK                   0x00000080   /*!< L1_BHIP13_LOCAL_MICRO_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_L1_BHIP13_LOCAL_MICRO_IRQ_STS_SHIFT                  7  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_CL_PCS_TX_IRQ_STS_MASK                               0x00000040   /*!< CL_PCS_TX_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_CL_PCS_TX_IRQ_STS_SHIFT                              6  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_CL_PMD_RPTR_EGRS_IRQ_STS_MASK                        0x00000020   /*!< CL_PMD_RPTR_EGRS_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_CL_PMD_RPTR_EGRS_IRQ_STS_SHIFT                       5  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_CL_FEC_DEC_IRQ_STS_MASK                              0x00000010   /*!< CL_FEC_DEC_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_CL_FEC_DEC_IRQ_STS_SHIFT                             4  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_CL_PCSRCV_IRQ_STS_MASK                               0x00000008   /*!< CL_PCSRCV_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_CL_PCSRCV_IRQ_STS_SHIFT                              3  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_EGRESS_PCS_MUX_IRQ_STS_MASK                          0x00000004   /*!< EGRESS_PCS_MUX_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_EGRESS_PCS_MUX_IRQ_STS_SHIFT                         2  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_LI_PCS_TX_IRQ_STS_MASK                               0x00000002   /*!< LI_PCS_TX_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_LI_PCS_TX_IRQ_STS_SHIFT                              1  
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_LI_FEC_ENC_IRQ_STS_MASK                              0x00000001   /*!< LI_FEC_ENC_IRQ_STS */ 
#define QUAD_SLV01_GLOBAL_IRQ_STS_REG_IRQ_INT_LI_FEC_ENC_IRQ_STS_SHIFT                             0  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN 
***************************************************************************/
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_DPSEL_MASK                   0x00008000   /*!< CLTX_PATTGEN0_DPSEL */ 
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_DPSEL_SHIFT                  15  
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_HSPEED_MASK                  0x00004000   /*!< CLTX_PATTGEN0_HSPEED */ 
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_HSPEED_SHIFT                 14  
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_RESERVED0_MASK                             0x00003800   /*!< RESERVED0 */ 
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_RESERVED0_SHIFT                            11  
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_MODE_MASK                    0x00000700   /*!< CLTX_PATTGEN0_MODE */ 
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_CLTX_PATTGEN0_MODE_SHIFT                   8  
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_RESERVED1_MASK                             0x000000c0   /*!< RESERVED1 */ 
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_RESERVED1_SHIFT                            6  
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_LOS_PGEN0_ACTIVE_MASK                      0x00000020   /*!< LOS_PGEN0_ACTIVE */ 
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_LOS_PGEN0_ACTIVE_SHIFT                     5  
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_RESERVED2_MASK                             0x00000010   /*!< RESERVED2 */ 
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_RESERVED2_SHIFT                            4  
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_LOS_PGEN0_MODE_MASK                        0x00000008   /*!< LOS_PGEN0_MODE */ 
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_LOS_PGEN0_MODE_SHIFT                       3  
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_LOS_PGEN0_ENABLE_MASK                      0x00000004   /*!< LOS_PGEN0_ENABLE */ 
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_LOS_PGEN0_ENABLE_SHIFT                     2  
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_LOS_PGEN0_SW_RSTN_MASK                     0x00000002   /*!< LOS_PGEN0_SW_RSTN */ 
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_LOS_PGEN0_SW_RSTN_SHIFT                    1  
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_LOS_PGEN0_CLK_ENA_MASK                     0x00000001   /*!< LOS_PGEN0_CLK_ENA */ 
#define QUAD_SLV01_LOS_PGEN0_CSR0_REGISTER_CLTX_PATTGEN_LOS_PGEN0_CLK_ENA_SHIFT                    0  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR 
***************************************************************************/
#define QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_EN_CNFG_MASK                  0x00000001   /*!< PATT_GEN0_EN_CNFG */ 
#define QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_EN_CNFG_SHIFT                 0  
#define QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_MSB_FLIP_EN_CNFG_MASK         0x00000002   /*!< PATT_GEN0_MSB_FLIP_EN_CNFG */ 
#define QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_MSB_FLIP_EN_CNFG_SHIFT        1  
#define QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_SH_VAL_CNFG_MASK              0x0000000c   /*!< PATT_GEN0_SH_VAL_CNFG */ 
#define QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN0_SH_VAL_CNFG_SHIFT             2  
#define QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_RESERVED0_MASK                          0x0000fff0   /*!< RESERVED0 */ 
#define QUAD_SLV01_PATT_GEN0_CNFG_REGISTER_PCS_POSTMUX_EGR_RESERVED0_SHIFT                         4  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR 
***************************************************************************/
#define QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN1_EN_CNFG_MASK                  0x00000001   /*!< PATT_GEN1_EN_CNFG */ 
#define QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN1_EN_CNFG_SHIFT                 0  
#define QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN1_MSB_FLIP_EN_CNFG_MASK         0x00000002   /*!< PATT_GEN1_MSB_FLIP_EN_CNFG */ 
#define QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN1_MSB_FLIP_EN_CNFG_SHIFT        1  
#define QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN1_SH_VAL_CNFG_MASK              0x0000000c   /*!< PATT_GEN1_SH_VAL_CNFG */ 
#define QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN1_SH_VAL_CNFG_SHIFT             2  
#define QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_RESERVED0_MASK                          0x0000fff0   /*!< RESERVED0 */ 
#define QUAD_SLV01_PATT_GEN1_CNFG_REGISTER_PCS_POSTMUX_EGR_RESERVED0_SHIFT                         4  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR 
***************************************************************************/
#define QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN2_EN_CNFG_MASK                  0x00000001   /*!< PATT_GEN2_EN_CNFG */ 
#define QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN2_EN_CNFG_SHIFT                 0  
#define QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN2_MSB_FLIP_EN_CNFG_MASK         0x00000002   /*!< PATT_GEN2_MSB_FLIP_EN_CNFG */ 
#define QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN2_MSB_FLIP_EN_CNFG_SHIFT        1  
#define QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN2_SH_VAL_CNFG_MASK              0x0000000c   /*!< PATT_GEN2_SH_VAL_CNFG */ 
#define QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN2_SH_VAL_CNFG_SHIFT             2  
#define QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_RESERVED0_MASK                          0x0000fff0   /*!< RESERVED0 */ 
#define QUAD_SLV01_PATT_GEN2_CNFG_REGISTER_PCS_POSTMUX_EGR_RESERVED0_SHIFT                         4  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR 
***************************************************************************/
#define QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN3_EN_CNFG_MASK                  0x00000001   /*!< PATT_GEN3_EN_CNFG */ 
#define QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN3_EN_CNFG_SHIFT                 0  
#define QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN3_MSB_FLIP_EN_CNFG_MASK         0x00000002   /*!< PATT_GEN3_MSB_FLIP_EN_CNFG */ 
#define QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN3_MSB_FLIP_EN_CNFG_SHIFT        1  
#define QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN3_SH_VAL_CNFG_MASK              0x0000000c   /*!< PATT_GEN3_SH_VAL_CNFG */ 
#define QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_PATT_GEN3_SH_VAL_CNFG_SHIFT             2  
#define QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_RESERVED0_MASK                          0x0000fff0   /*!< RESERVED0 */ 
#define QUAD_SLV01_PATT_GEN3_CNFG_REGISTER_PCS_POSTMUX_EGR_RESERVED0_SHIFT                         4  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_CLTMT_CTL_12_REGISTER 
***************************************************************************/
#define QUAD_SLV01_CLTMT_CTL_12_REGISTER_CLTMT_FECPFIFO_RST_LN_MASK                                0x000000ff   /*!< CLTMT_FECPFIFO_RST_LN */ 
#define QUAD_SLV01_CLTMT_CTL_12_REGISTER_CLTMT_FECPFIFO_RST_LN_SHIFT                               0  
#define QUAD_SLV01_CLTMT_CTL_12_REGISTER_RESERVED0_MASK                                            0x0000ff00   /*!< RESERVED0 */ 
#define QUAD_SLV01_CLTMT_CTL_12_REGISTER_RESERVED0_SHIFT                                           8  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_LITMT_STS1_REGISTER 
***************************************************************************/
#define QUAD_SLV01_LITMT_STS1_REGISTER_RESERVED0_MASK                                              0x00000007   /*!< RESERVED0 */ 
#define QUAD_SLV01_LITMT_STS1_REGISTER_RESERVED0_SHIFT                                             0  
#define QUAD_SLV01_LITMT_STS1_REGISTER_LN0_LITMT_CLK66_MUXED_CLKEN_STAT_MASK                       0x00000008   /*!< LN0_LITMT_CLK66_MUXED_CLKEN_STAT */ 
#define QUAD_SLV01_LITMT_STS1_REGISTER_LN0_LITMT_CLK66_MUXED_CLKEN_STAT_SHIFT                      3  
#define QUAD_SLV01_LITMT_STS1_REGISTER_RESERVED1_MASK                                              0x00000010   /*!< RESERVED1 */ 
#define QUAD_SLV01_LITMT_STS1_REGISTER_RESERVED1_SHIFT                                             4  
#define QUAD_SLV01_LITMT_STS1_REGISTER_LN0_LITMT_CLK66_MUXED_PCS_CLKEN_STAT_MASK                   0x00000020   /*!< LN0_LITMT_CLK66_MUXED_PCS_CLKEN_STAT */ 
#define QUAD_SLV01_LITMT_STS1_REGISTER_LN0_LITMT_CLK66_MUXED_PCS_CLKEN_STAT_SHIFT                  5  
#define QUAD_SLV01_LITMT_STS1_REGISTER_RESERVED2_MASK                                              0x00000040   /*!< RESERVED2 */ 
#define QUAD_SLV01_LITMT_STS1_REGISTER_RESERVED2_SHIFT                                             6  
#define QUAD_SLV01_LITMT_STS1_REGISTER_LN0_LITMT_CLK66_MUXED_FEC_CLKEN_STAT_MASK                   0x00000080   /*!< LN0_LITMT_CLK66_MUXED_FEC_CLKEN_STAT */ 
#define QUAD_SLV01_LITMT_STS1_REGISTER_LN0_LITMT_CLK66_MUXED_FEC_CLKEN_STAT_SHIFT                  7  
#define QUAD_SLV01_LITMT_STS1_REGISTER_RESERVED3_MASK                                              0x00000300   /*!< RESERVED3 */ 
#define QUAD_SLV01_LITMT_STS1_REGISTER_RESERVED3_SHIFT                                             8  
#define QUAD_SLV01_LITMT_STS1_REGISTER_LITMT_AMFIFO_RDCTRL_CLK_EN_STAT_MASK                        0x00003c00   /*!< LITMT_AMFIFO_RDCTRL_CLK_EN_STAT */ 
#define QUAD_SLV01_LITMT_STS1_REGISTER_LITMT_AMFIFO_RDCTRL_CLK_EN_STAT_SHIFT                       10  
#define QUAD_SLV01_LITMT_STS1_REGISTER_RESERVED4_MASK                                              0x0000c000   /*!< RESERVED4 */ 
#define QUAD_SLV01_LITMT_STS1_REGISTER_RESERVED4_SHIFT                                             14  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG0_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_EN_OVRD_CNFG_MASK 0x00000010   /*!< BNDL0_RDENGEN_EN_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG0_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_EN_OVRD_CNFG_SHIFT 4  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING 
***************************************************************************/
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_AM_CYCLE_OVAL_CNFG_MASK 0x00000007   /*!< BNDL0_RDENGEN_AM_CYCLE_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_AM_CYCLE_OVAL_CNFG_SHIFT 0  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_AM_CYCLE_OVRD_CNFG_MASK 0x00000008   /*!< BNDL0_RDENGEN_AM_CYCLE_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_AM_CYCLE_OVRD_CNFG_SHIFT 3  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL1_RDENGEN_AM_CYCLE_OVAL_CNFG_MASK 0x00000070   /*!< BNDL1_RDENGEN_AM_CYCLE_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL1_RDENGEN_AM_CYCLE_OVAL_CNFG_SHIFT 4  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL1_RDENGEN_AM_CYCLE_OVRD_CNFG_MASK 0x00000080   /*!< BNDL1_RDENGEN_AM_CYCLE_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL1_RDENGEN_AM_CYCLE_OVRD_CNFG_SHIFT 7  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL2_RDENGEN_AM_CYCLE_OVAL_CNFG_MASK 0x00000700   /*!< BNDL2_RDENGEN_AM_CYCLE_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL2_RDENGEN_AM_CYCLE_OVAL_CNFG_SHIFT 8  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL2_RDENGEN_AM_CYCLE_OVRD_CNFG_MASK 0x00000800   /*!< BNDL2_RDENGEN_AM_CYCLE_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL2_RDENGEN_AM_CYCLE_OVRD_CNFG_SHIFT 11  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL3_RDENGEN_AM_CYCLE_OVAL_CNFG_MASK 0x00007000   /*!< BNDL3_RDENGEN_AM_CYCLE_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL3_RDENGEN_AM_CYCLE_OVAL_CNFG_SHIFT 12  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL3_RDENGEN_AM_CYCLE_OVRD_CNFG_MASK 0x00008000   /*!< BNDL3_RDENGEN_AM_CYCLE_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG1_REGISTER_PCS_DMUX_ING_BNDL3_RDENGEN_AM_CYCLE_OVRD_CNFG_SHIFT 15  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING 
***************************************************************************/
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_RDSEL_OVAL_CNFG_MASK 0x00000003   /*!< BNDL0_RDENGEN_RDSEL_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_RDSEL_OVAL_CNFG_SHIFT 0  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL1_RDENGEN_RDSEL_OVAL_CNFG_MASK 0x0000000c   /*!< BNDL1_RDENGEN_RDSEL_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL1_RDENGEN_RDSEL_OVAL_CNFG_SHIFT 2  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL2_RDENGEN_RDSEL_OVAL_CNFG_MASK 0x00000030   /*!< BNDL2_RDENGEN_RDSEL_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL2_RDENGEN_RDSEL_OVAL_CNFG_SHIFT 4  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL3_RDENGEN_RDSEL_OVAL_CNFG_MASK 0x000000c0   /*!< BNDL3_RDENGEN_RDSEL_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL3_RDENGEN_RDSEL_OVAL_CNFG_SHIFT 6  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_RDSEL_OVRD_CNFG_MASK 0x00000100   /*!< BNDL0_RDENGEN_RDSEL_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL0_RDENGEN_RDSEL_OVRD_CNFG_SHIFT 8  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL1_RDENGEN_RDSEL_OVRD_CNFG_MASK 0x00000200   /*!< BNDL1_RDENGEN_RDSEL_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL1_RDENGEN_RDSEL_OVRD_CNFG_SHIFT 9  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL2_RDENGEN_RDSEL_OVRD_CNFG_MASK 0x00000400   /*!< BNDL2_RDENGEN_RDSEL_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL2_RDENGEN_RDSEL_OVRD_CNFG_SHIFT 10  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL3_RDENGEN_RDSEL_OVRD_CNFG_MASK 0x00000800   /*!< BNDL3_RDENGEN_RDSEL_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_BNDL3_RDENGEN_RDSEL_OVRD_CNFG_SHIFT 11  
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_RESERVED0_MASK                0x0000f000   /*!< RESERVED0 */ 
#define QUAD_SLV01_PCSDMUX_AFIFO_RDENGEN_CNFG2_REGISTER_PCS_DMUX_ING_RESERVED0_SHIFT               12  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING 
***************************************************************************/
#define QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING_BANK0_USER_AM_WPTR_START_MASK 0x0000001f   /*!< BANK0_USER_AM_WPTR_START */ 
#define QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING_BANK0_USER_AM_WPTR_START_SHIFT 0  
#define QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING_RESERVED0_MASK             0x000000e0   /*!< RESERVED0 */ 
#define QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING_RESERVED0_SHIFT            5  
#define QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING_BANK0_USER_AM_RPTR_START_MASK 0x00001f00   /*!< BANK0_USER_AM_RPTR_START */ 
#define QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING_BANK0_USER_AM_RPTR_START_SHIFT 8  
#define QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING_RESERVED1_MASK             0x0000e000   /*!< RESERVED1 */ 
#define QUAD_SLV01_PCSDMUX_BANK0_USER_AM_PTR_CNFG_REGISTER_PCS_DMUX_ING_RESERVED1_SHIFT            13  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING 
***************************************************************************/
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AM_DROP_EN_OVAL_CNFG_MASK 0x00000001   /*!< BNDL0_AM_DROP_EN_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AM_DROP_EN_OVAL_CNFG_SHIFT 0  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_DESCRAM_EN_OVAL_CNFG_MASK 0x00000002   /*!< BNDL0_DESCRAM_EN_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_DESCRAM_EN_OVAL_CNFG_SHIFT 1  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMGAPPER_EN_OVAL_CNFG_MASK 0x0000000c   /*!< BNDL0_AMGAPPER_EN_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMGAPPER_EN_OVAL_CNFG_SHIFT 2  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_SCRAM_EN_OVAL_CNFG_MASK 0x00000010   /*!< BNDL0_SCRAM_EN_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_SCRAM_EN_OVAL_CNFG_SHIFT 4  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMINSRT_EN_OVAL_CNFG_MASK 0x00000020   /*!< BNDL0_AMINSRT_EN_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMINSRT_EN_OVAL_CNFG_SHIFT 5  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_PROC_EN_OVAL_CNFG_MASK 0x00000040   /*!< BNDL0_PROC_EN_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_PROC_EN_OVAL_CNFG_SHIFT 6  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_RESERVED0_MASK               0x00000080   /*!< RESERVED0 */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_RESERVED0_SHIFT              7  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AM_DROP_EN_OVRD_CNFG_MASK 0x00000100   /*!< BNDL0_AM_DROP_EN_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AM_DROP_EN_OVRD_CNFG_SHIFT 8  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_DESCRAM_EN_OVRD_CNFG_MASK 0x00000200   /*!< BNDL0_DESCRAM_EN_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_DESCRAM_EN_OVRD_CNFG_SHIFT 9  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMGAPPER_EN_OVRD_CNFG_MASK 0x00000400   /*!< BNDL0_AMGAPPER_EN_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMGAPPER_EN_OVRD_CNFG_SHIFT 10  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_RESERVED1_MASK               0x00000800   /*!< RESERVED1 */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_RESERVED1_SHIFT              11  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_SCRAM_EN_OVRD_CNFG_MASK 0x00001000   /*!< BNDL0_SCRAM_EN_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_SCRAM_EN_OVRD_CNFG_SHIFT 12  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMINSRT_EN_OVRD_CNFG_MASK 0x00002000   /*!< BNDL0_AMINSRT_EN_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_AMINSRT_EN_OVRD_CNFG_SHIFT 13  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_PROC_EN_OVRD_CNFG_MASK 0x00004000   /*!< BNDL0_PROC_EN_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_PROC_EN_OVRD_CNFG_SHIFT 14  
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_RESERVED2_MASK               0x00008000   /*!< RESERVED2 */ 
#define QUAD_SLV01_PCSDMUX_BNDL0_DPEN_OVRD_CNFG_REGISTER_PCS_DMUX_ING_RESERVED2_SHIFT              15  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING 
***************************************************************************/
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_BUSWIDTH_SEL_OVAL_CNFG_MASK 0x00000003   /*!< BNDL0_BUSWIDTH_SEL_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_BUSWIDTH_SEL_OVAL_CNFG_SHIFT 0  
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL1_BUSWIDTH_SEL_OVAL_CNFG_MASK 0x0000000c   /*!< BNDL1_BUSWIDTH_SEL_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL1_BUSWIDTH_SEL_OVAL_CNFG_SHIFT 2  
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL2_BUSWIDTH_SEL_OVAL_CNFG_MASK 0x00000030   /*!< BNDL2_BUSWIDTH_SEL_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL2_BUSWIDTH_SEL_OVAL_CNFG_SHIFT 4  
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL3_BUSWIDTH_SEL_OVAL_CNFG_MASK 0x000000c0   /*!< BNDL3_BUSWIDTH_SEL_OVAL_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL3_BUSWIDTH_SEL_OVAL_CNFG_SHIFT 6  
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_BUSWIDTH_SEL_OVRD_CNFG_MASK 0x00000100   /*!< BNDL0_BUSWIDTH_SEL_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_BUSWIDTH_SEL_OVRD_CNFG_SHIFT 8  
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL1_BUSWIDTH_SEL_OVRD_CNFG_MASK 0x00000200   /*!< BNDL1_BUSWIDTH_SEL_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL1_BUSWIDTH_SEL_OVRD_CNFG_SHIFT 9  
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL2_BUSWIDTH_SEL_OVRD_CNFG_MASK 0x00000400   /*!< BNDL2_BUSWIDTH_SEL_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL2_BUSWIDTH_SEL_OVRD_CNFG_SHIFT 10  
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL3_BUSWIDTH_SEL_OVRD_CNFG_MASK 0x00000800   /*!< BNDL3_BUSWIDTH_SEL_OVRD_CNFG */ 
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_BNDL3_BUSWIDTH_SEL_OVRD_CNFG_SHIFT 11  
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_RESERVED0_MASK      0x0000f000   /*!< RESERVED0 */ 
#define QUAD_SLV01_PCSDMUX_BUS_DPATH_WIDTH_SEL_OVRD_CNFG_REGISTER_PCS_DMUX_ING_RESERVED0_SHIFT     12  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING 
***************************************************************************/
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_PATTCHK0_BLK_ERR_CNT_EN_CNFG_MASK   0x00000001   /*!< PATTCHK0_BLK_ERR_CNT_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_PATTCHK0_BLK_ERR_CNT_EN_CNFG_SHIFT  0  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_PATTCHK1_BLK_ERR_CNT_EN_CNFG_MASK   0x00000002   /*!< PATTCHK1_BLK_ERR_CNT_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_PATTCHK1_BLK_ERR_CNT_EN_CNFG_SHIFT  1  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_PATTCHK2_BLK_ERR_CNT_EN_CNFG_MASK   0x00000004   /*!< PATTCHK2_BLK_ERR_CNT_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_PATTCHK2_BLK_ERR_CNT_EN_CNFG_SHIFT  2  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_PATTCHK3_BLK_ERR_CNT_EN_CNFG_MASK   0x00000008   /*!< PATTCHK3_BLK_ERR_CNT_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_PATTCHK3_BLK_ERR_CNT_EN_CNFG_SHIFT  3  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_RESERVED0_MASK                      0x0000fff0   /*!< RESERVED0 */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG2_REGISTER_PCS_DMUX_ING_RESERVED0_SHIFT                     4  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING 
***************************************************************************/
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_SHHDR_CNFG_MASK             0x00000003   /*!< PATTCHK0_SHHDR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_SHHDR_CNFG_SHIFT            0  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_ERRCNT_CLEAR_CNFG_MASK      0x00000004   /*!< PATTCHK0_ERRCNT_CLEAR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_ERRCNT_CLEAR_CNFG_SHIFT     2  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_EN_CNFG_MASK                0x00000008   /*!< PATTCHK0_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_EN_CNFG_SHIFT               3  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_SHHDR_CNFG_MASK             0x00000030   /*!< PATTCHK1_SHHDR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_SHHDR_CNFG_SHIFT            4  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_ERRCNT_CLEAR_CNFG_MASK      0x00000040   /*!< PATTCHK1_ERRCNT_CLEAR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_ERRCNT_CLEAR_CNFG_SHIFT     6  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_EN_CNFG_MASK                0x00000080   /*!< PATTCHK1_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_EN_CNFG_SHIFT               7  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_SHHDR_CNFG_MASK             0x00000300   /*!< PATTCHK2_SHHDR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_SHHDR_CNFG_SHIFT            8  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_ERRCNT_CLEAR_CNFG_MASK      0x00000400   /*!< PATTCHK2_ERRCNT_CLEAR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_ERRCNT_CLEAR_CNFG_SHIFT     10  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_EN_CNFG_MASK                0x00000800   /*!< PATTCHK2_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_EN_CNFG_SHIFT               11  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_SHHDR_CNFG_MASK             0x00003000   /*!< PATTCHK3_SHHDR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_SHHDR_CNFG_SHIFT            12  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_ERRCNT_CLEAR_CNFG_MASK      0x00004000   /*!< PATTCHK3_ERRCNT_CLEAR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_ERRCNT_CLEAR_CNFG_SHIFT     14  
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_EN_CNFG_MASK                0x00008000   /*!< PATTCHK3_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTCHK_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_EN_CNFG_SHIFT               15  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING 
***************************************************************************/
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_SHHDR_CNFG_MASK             0x00000003   /*!< PATTGEN0_SHHDR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_SHHDR_CNFG_SHIFT            0  
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_ERRINS_CNFG_MASK            0x00000004   /*!< PATTGEN0_ERRINS_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_ERRINS_CNFG_SHIFT           2  
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_EN_CNFG_MASK                0x00000008   /*!< PATTGEN0_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN0_EN_CNFG_SHIFT               3  
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN1_SHHDR_CNFG_MASK             0x00000030   /*!< PATTGEN1_SHHDR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN1_SHHDR_CNFG_SHIFT            4  
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN1_ERRINS_CNFG_MASK            0x00000040   /*!< PATTGEN1_ERRINS_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN1_ERRINS_CNFG_SHIFT           6  
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN1_EN_CNFG_MASK                0x00000080   /*!< PATTGEN1_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN1_EN_CNFG_SHIFT               7  
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN2_SHHDR_CNFG_MASK             0x00000300   /*!< PATTGEN2_SHHDR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN2_SHHDR_CNFG_SHIFT            8  
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN2_ERRINS_CNFG_MASK            0x00000400   /*!< PATTGEN2_ERRINS_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN2_ERRINS_CNFG_SHIFT           10  
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN2_EN_CNFG_MASK                0x00000800   /*!< PATTGEN2_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN2_EN_CNFG_SHIFT               11  
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN3_SHHDR_CNFG_MASK             0x00003000   /*!< PATTGEN3_SHHDR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN3_SHHDR_CNFG_SHIFT            12  
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN3_ERRINS_CNFG_MASK            0x00004000   /*!< PATTGEN3_ERRINS_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN3_ERRINS_CNFG_SHIFT           14  
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN3_EN_CNFG_MASK                0x00008000   /*!< PATTGEN3_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGEN_CNFG_REGISTER_PCS_DMUX_ING_PATTGEN3_EN_CNFG_SHIFT               15  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING 
***************************************************************************/
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_MASK_SHDR_ERR_CNFG_MASK 0x00000001   /*!< PATTCHK0_MASK_SHDR_ERR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_MASK_SHDR_ERR_CNFG_SHIFT 0  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_MASK_SHDR_ERR_CNFG_MASK 0x00000002   /*!< PATTCHK1_MASK_SHDR_ERR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_MASK_SHDR_ERR_CNFG_SHIFT 1  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_MASK_SHDR_ERR_CNFG_MASK 0x00000004   /*!< PATTCHK2_MASK_SHDR_ERR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_MASK_SHDR_ERR_CNFG_SHIFT 2  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_MASK_SHDR_ERR_CNFG_MASK 0x00000008   /*!< PATTCHK3_MASK_SHDR_ERR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_MASK_SHDR_ERR_CNFG_SHIFT 3  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_STAT_ERRCNT_SATUR_CNFG_MASK 0x00000010   /*!< PATTCHK0_STAT_ERRCNT_SATUR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_STAT_ERRCNT_SATUR_CNFG_SHIFT 4  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_STAT_ERRCNT_SATUR_CNFG_MASK 0x00000020   /*!< PATTCHK1_STAT_ERRCNT_SATUR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_STAT_ERRCNT_SATUR_CNFG_SHIFT 5  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_STAT_ERRCNT_SATUR_CNFG_MASK 0x00000040   /*!< PATTCHK2_STAT_ERRCNT_SATUR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_STAT_ERRCNT_SATUR_CNFG_SHIFT 6  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_STAT_ERRCNT_SATUR_CNFG_MASK 0x00000080   /*!< PATTCHK3_STAT_ERRCNT_SATUR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_STAT_ERRCNT_SATUR_CNFG_SHIFT 7  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_STAT_ERRCNT_LATCH_CNFG_MASK 0x00000100   /*!< PATTCHK0_STAT_ERRCNT_LATCH_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_STAT_ERRCNT_LATCH_CNFG_SHIFT 8  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_STAT_ERRCNT_LATCH_CNFG_MASK 0x00000200   /*!< PATTCHK1_STAT_ERRCNT_LATCH_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_STAT_ERRCNT_LATCH_CNFG_SHIFT 9  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_STAT_ERRCNT_LATCH_CNFG_MASK 0x00000400   /*!< PATTCHK2_STAT_ERRCNT_LATCH_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_STAT_ERRCNT_LATCH_CNFG_SHIFT 10  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_STAT_ERRCNT_LATCH_CNFG_MASK 0x00000800   /*!< PATTCHK3_STAT_ERRCNT_LATCH_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_STAT_ERRCNT_LATCH_CNFG_SHIFT 11  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_STAT_ERRCNT_CLEAR_CNFG_MASK 0x00001000   /*!< PATTCHK0_STAT_ERRCNT_CLEAR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK0_STAT_ERRCNT_CLEAR_CNFG_SHIFT 12  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_STAT_ERRCNT_CLEAR_CNFG_MASK 0x00002000   /*!< PATTCHK1_STAT_ERRCNT_CLEAR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK1_STAT_ERRCNT_CLEAR_CNFG_SHIFT 13  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_STAT_ERRCNT_CLEAR_CNFG_MASK 0x00004000   /*!< PATTCHK2_STAT_ERRCNT_CLEAR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK2_STAT_ERRCNT_CLEAR_CNFG_SHIFT 14  
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_STAT_ERRCNT_CLEAR_CNFG_MASK 0x00008000   /*!< PATTCHK3_STAT_ERRCNT_CLEAR_CNFG */ 
#define QUAD_SLV01_PCSDMUX_PATTGENCHK_GLB_CNFG_REGISTER_PCS_DMUX_ING_PATTCHK3_STAT_ERRCNT_CLEAR_CNFG_SHIFT 15  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING 
***************************************************************************/
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BANK0_USER_AM_WPTR_CLEAR_MASK        0x00000001   /*!< BANK0_USER_AM_WPTR_CLEAR */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BANK0_USER_AM_WPTR_CLEAR_SHIFT       0  
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BANK0_USER_AM_RPTR_CLEAR_MASK        0x00000002   /*!< BANK0_USER_AM_RPTR_CLEAR */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BANK0_USER_AM_RPTR_CLEAR_SHIFT       1  
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_RESERVED0_MASK                       0x0000000c   /*!< RESERVED0 */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_RESERVED0_SHIFT                      2  
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BANK1_USER_AM_WPTR_CLEAR_MASK        0x00000010   /*!< BANK1_USER_AM_WPTR_CLEAR */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BANK1_USER_AM_WPTR_CLEAR_SHIFT       4  
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BANK1_USER_AM_RPTR_CLEAR_MASK        0x00000020   /*!< BANK1_USER_AM_RPTR_CLEAR */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BANK1_USER_AM_RPTR_CLEAR_SHIFT       5  
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_RESERVED1_MASK                       0x000000c0   /*!< RESERVED1 */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_RESERVED1_SHIFT                      6  
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_USER_AM_PTR_CAPTURE_CMD_MASK         0x00000100   /*!< USER_AM_PTR_CAPTURE_CMD */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_USER_AM_PTR_CAPTURE_CMD_SHIFT        8  
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_RESERVED2_MASK                       0x00000e00   /*!< RESERVED2 */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_RESERVED2_SHIFT                      9  
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_USER_AM_EN_CNFG_MASK           0x00001000   /*!< BNDL0_USER_AM_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_USER_AM_EN_CNFG_SHIFT          12  
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BNDL1_USER_AM_EN_CNFG_MASK           0x00002000   /*!< BNDL1_USER_AM_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BNDL1_USER_AM_EN_CNFG_SHIFT          13  
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BNDL2_USER_AM_EN_CNFG_MASK           0x00004000   /*!< BNDL2_USER_AM_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BNDL2_USER_AM_EN_CNFG_SHIFT          14  
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BNDL3_USER_AM_EN_CNFG_MASK           0x00008000   /*!< BNDL3_USER_AM_EN_CNFG */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_CNFG_REGISTER_PCS_DMUX_ING_BNDL3_USER_AM_EN_CNFG_SHIFT          15  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING 
***************************************************************************/
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_USER_AM_INTERVAL_EN_MASK 0x00000001   /*!< BNDL0_USER_AM_INTERVAL_EN */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_USER_AM_INTERVAL_EN_SHIFT 0  
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL1_USER_AM_INTERVAL_EN_MASK 0x00000002   /*!< BNDL1_USER_AM_INTERVAL_EN */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL1_USER_AM_INTERVAL_EN_SHIFT 1  
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL2_USER_AM_INTERVAL_EN_MASK 0x00000004   /*!< BNDL2_USER_AM_INTERVAL_EN */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL2_USER_AM_INTERVAL_EN_SHIFT 2  
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL3_USER_AM_INTERVAL_EN_MASK 0x00000008   /*!< BNDL3_USER_AM_INTERVAL_EN */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL3_USER_AM_INTERVAL_EN_SHIFT 3  
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_RESERVED0_MASK              0x000000f0   /*!< RESERVED0 */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_RESERVED0_SHIFT             4  
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_USER_AM_INTERVAL_MSB_MASK 0x00000300   /*!< BNDL0_USER_AM_INTERVAL_MSB */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL0_USER_AM_INTERVAL_MSB_SHIFT 8  
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL1_USER_AM_INTERVAL_MSB_MASK 0x00000c00   /*!< BNDL1_USER_AM_INTERVAL_MSB */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL1_USER_AM_INTERVAL_MSB_SHIFT 10  
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL2_USER_AM_INTERVAL_MSB_MASK 0x00003000   /*!< BNDL2_USER_AM_INTERVAL_MSB */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL2_USER_AM_INTERVAL_MSB_SHIFT 12  
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL3_USER_AM_INTERVAL_MSB_MASK 0x0000c000   /*!< BNDL3_USER_AM_INTERVAL_MSB */ 
#define QUAD_SLV01_PCSDMUX_USER_AM_INTERVAL_CNFG_REGISTER_PCS_DMUX_ING_BNDL3_USER_AM_INTERVAL_MSB_SHIFT 14  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR 
***************************************************************************/
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_PCS_RS_EN_OVRD_EN_CNFG_MASK 0x00000001   /*!< BNDL0_PCS_RS_EN_OVRD_EN_CNFG */ 
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_PCS_RS_EN_OVRD_EN_CNFG_SHIFT 0  
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_PCS_RS_EN_OVRD_VAL_CNFG_MASK 0x00000002   /*!< BNDL0_PCS_RS_EN_OVRD_VAL_CNFG */ 
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_PCS_RS_EN_OVRD_VAL_CNFG_SHIFT 1  
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_SCRM_EN_OVRD_EN_CNFG_MASK 0x00000004   /*!< BNDL0_SCRM_EN_OVRD_EN_CNFG */ 
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_SCRM_EN_OVRD_EN_CNFG_SHIFT 2  
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_SCRM_EN_OVRD_VAL_CNFG_MASK 0x00000008   /*!< BNDL0_SCRM_EN_OVRD_VAL_CNFG */ 
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_SCRM_EN_OVRD_VAL_CNFG_SHIFT 3  
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_AM_INS_EN_OVRD_EN_CNFG_MASK 0x00000010   /*!< BNDL0_AM_INS_EN_OVRD_EN_CNFG */ 
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_AM_INS_EN_OVRD_EN_CNFG_SHIFT 4  
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_AM_INS_EN_OVRD_VAL_CNFG_MASK 0x00000020   /*!< BNDL0_AM_INS_EN_OVRD_VAL_CNFG */ 
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_BNDL0_AM_INS_EN_OVRD_VAL_CNFG_SHIFT 5  
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_RESERVED0_MASK             0x0000ffc0   /*!< RESERVED0 */ 
#define QUAD_SLV01_POSTMUX_BNDL0_BLOCK_EN_CNFG_REGISTER_PCS_POSTMUX_EGR_RESERVED0_SHIFT            6  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR 
***************************************************************************/
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_EN_OVRD_EN_CNFG_MASK    0x00000001   /*!< RD_CTRL_BNDL0_EN_OVRD_EN_CNFG */ 
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_EN_OVRD_EN_CNFG_SHIFT   0  
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_EN_OVRD_VAL_CNFG_MASK   0x00000002   /*!< RD_CTRL_BNDL0_EN_OVRD_VAL_CNFG */ 
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_EN_OVRD_VAL_CNFG_SHIFT  1  
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RESERVED0_MASK                        0x0000000c   /*!< RESERVED0 */ 
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RESERVED0_SHIFT                       2  
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_CYCLE_OVRD_EN_CNFG_MASK 0x00000010   /*!< RD_CTRL_BNDL0_AM_CYCLE_OVRD_EN_CNFG */ 
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_CYCLE_OVRD_EN_CNFG_SHIFT 4  
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_CYCLE_OVRD_VAL_CNFG_MASK 0x000000e0   /*!< RD_CTRL_BNDL0_AM_CYCLE_OVRD_VAL_CNFG */ 
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_CYCLE_OVRD_VAL_CNFG_SHIFT 5  
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_INTERVAL_OVRD_EN_CNFG_MASK 0x00000100   /*!< RD_CTRL_BNDL0_AM_INTERVAL_OVRD_EN_CNFG */ 
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_INTERVAL_OVRD_EN_CNFG_SHIFT 8  
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_INTERVAL_OVRD_VAL_MSB_CNFG_MASK 0x00000600   /*!< RD_CTRL_BNDL0_AM_INTERVAL_OVRD_VAL_MSB_CNFG */ 
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RD_CTRL_BNDL0_AM_INTERVAL_OVRD_VAL_MSB_CNFG_SHIFT 9  
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RESERVED1_MASK                        0x0000f800   /*!< RESERVED1 */ 
#define QUAD_SLV01_RD_CTRL_BNDL0_CNFG1_REGISTER_PCS_MISC_EGR_RESERVED1_SHIFT                       11  
/****************************************************************************
* quad_slv01_amba :: QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN 
***************************************************************************/
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_RESERVED0_MASK                            0x0000ffc0   /*!< RESERVED0 */ 
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_RESERVED0_SHIFT                           6  
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_ACTIVE_MASK                    0x00000020   /*!< SSPRQ_GEN0_ACTIVE */ 
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_ACTIVE_SHIFT                   5  
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_NOSWAP_MASK                    0x00000010   /*!< SSPRQ_GEN0_NOSWAP */ 
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_NOSWAP_SHIFT                   4  
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_NOGRAY_MASK                    0x00000008   /*!< SSPRQ_GEN0_NOGRAY */ 
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_NOGRAY_SHIFT                   3  
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_ENABLE_MASK                    0x00000004   /*!< SSPRQ_GEN0_ENABLE */ 
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_ENABLE_SHIFT                   2  
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_SW_RSTN_MASK                   0x00000002   /*!< SSPRQ_GEN0_SW_RSTN */ 
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_SW_RSTN_SHIFT                  1  
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_CLK_ENA_MASK                   0x00000001   /*!< SSPRQ_GEN0_CLK_ENA */ 
#define QUAD_SLV01_SSPRQ_GEN0_CSR0_REGISTER_CLTX_PATTGEN_SSPRQ_GEN0_CLK_ENA_SHIFT                  0  
/****************************************************************************
* octal_slv2_amba :: CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER 
***************************************************************************/
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER_EGR_PRE_MUX_DRSTB_LN_MASK                      0x0000ff00   /*!< EGR_PRE_MUX_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER_EGR_PRE_MUX_DRSTB_LN_SHIFT                     8  
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER_EGR_POSTMUX_DRSTB_LN_MASK                      0x000000ff   /*!< EGR_POSTMUX_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL1_REGISTER_EGR_POSTMUX_DRSTB_LN_SHIFT                     0  
/****************************************************************************
* octal_slv2_amba :: CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER 
***************************************************************************/
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER_EGR_FEC_ENC_DRSTB_LN_MASK                      0x0000ff00   /*!< EGR_FEC_ENC_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER_EGR_FEC_ENC_DRSTB_LN_SHIFT                     8  
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER_EGR_PCS_TRMT_DRSTB_LN_MASK                     0x000000ff   /*!< EGR_PCS_TRMT_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL2_REGISTER_EGR_PCS_TRMT_DRSTB_LN_SHIFT                    0  
/****************************************************************************
* octal_slv2_amba :: CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER 
***************************************************************************/
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER_EGR_PRE_MUX_DRSTB_LN815_MASK                   0x0000ff00   /*!< EGR_PRE_MUX_DRSTB_LN815 */ 
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER_EGR_PRE_MUX_DRSTB_LN815_SHIFT                  8  
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER_RESERVED0_MASK                                 0x000000ff   /*!< RESERVED0 */ 
#define CLK_RST_TOP_DATA_RST_EGR_BLK_CTRL4_REGISTER_RESERVED0_SHIFT                                0  
/****************************************************************************
* octal_slv2_amba :: CLK_RST_TOP_DATA_RST_EGR_CTRL_REGISTER 
***************************************************************************/
#define CLK_RST_TOP_DATA_RST_EGR_CTRL_REGISTER_EGR_CLRCV_DRSTB_LN_MASK                             0x0000ff00   /*!< EGR_CLRCV_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_EGR_CTRL_REGISTER_EGR_CLRCV_DRSTB_LN_SHIFT                            8  
#define CLK_RST_TOP_DATA_RST_EGR_CTRL_REGISTER_EGR_LITMT_DRSTB_LN_MASK                             0x000000ff   /*!< EGR_LITMT_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_EGR_CTRL_REGISTER_EGR_LITMT_DRSTB_LN_SHIFT                            0  
/****************************************************************************
* octal_slv2_amba :: CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL0_REGISTER 
***************************************************************************/
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL0_REGISTER_IGR_FEC_DEC_DRSTB_LN_MASK                      0x0000ff00   /*!< IGR_FEC_DEC_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL0_REGISTER_IGR_FEC_DEC_DRSTB_LN_SHIFT                     8  
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL0_REGISTER_IGR_PCS_RCV_DRSTB_LN_MASK                      0x000000ff   /*!< IGR_PCS_RCV_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL0_REGISTER_IGR_PCS_RCV_DRSTB_LN_SHIFT                     0  
/****************************************************************************
* octal_slv2_amba :: CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER 
***************************************************************************/
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER_IGR_FEC_ENC_DRSTB_LN_MASK                      0x0000ff00   /*!< IGR_FEC_ENC_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER_IGR_FEC_ENC_DRSTB_LN_SHIFT                     8  
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER_IGR_CLPCSDMUX_DRSTB_LN_MASK                    0x000000ff   /*!< IGR_CLPCSDMUX_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL1_REGISTER_IGR_CLPCSDMUX_DRSTB_LN_SHIFT                   0  
/****************************************************************************
* octal_slv2_amba :: CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER 
***************************************************************************/
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER_IGR_FEC_ENC_DRSTB_LN815_MASK                   0x0000ff00   /*!< IGR_FEC_ENC_DRSTB_LN815 */ 
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER_IGR_FEC_ENC_DRSTB_LN815_SHIFT                  8  
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER_IGR_CLPCSDMUX_DRSTB_LN815_MASK                 0x000000ff   /*!< IGR_CLPCSDMUX_DRSTB_LN815 */ 
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL2_REGISTER_IGR_CLPCSDMUX_DRSTB_LN815_SHIFT                0  
/****************************************************************************
* octal_slv2_amba :: CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER 
***************************************************************************/
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER_IGR_PCS_TRMT_DRSTB_LN815_MASK                  0x0000ff00   /*!< IGR_PCS_TRMT_DRSTB_LN815 */ 
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER_IGR_PCS_TRMT_DRSTB_LN815_SHIFT                 8  
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER_IGR_PCS_TRMT_DRSTB_LN_MASK                     0x000000ff   /*!< IGR_PCS_TRMT_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_IGR_BLK_CTRL3_REGISTER_IGR_PCS_TRMT_DRSTB_LN_SHIFT                    0  
/****************************************************************************
* octal_slv2_amba :: CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER 
***************************************************************************/
#define CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER_IGR_CLTMT_DRSTB_LN815_MASK                         0x0000ff00   /*!< IGR_CLTMT_DRSTB_LN815 */ 
#define CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER_IGR_CLTMT_DRSTB_LN815_SHIFT                        8  
#define CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER_IGR_LIPCSDMUX_DRSTB_LN_MASK                        0x000000ff   /*!< IGR_LIPCSDMUX_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_IGR_CTRL2_REGISTER_IGR_LIPCSDMUX_DRSTB_LN_SHIFT                       0  
/****************************************************************************
* octal_slv2_amba :: CLK_RST_TOP_DATA_RST_IGR_CTRL_REGISTER 
***************************************************************************/
#define CLK_RST_TOP_DATA_RST_IGR_CTRL_REGISTER_IGR_CLTMT_DRSTB_LN_MASK                             0x0000ff00   /*!< IGR_CLTMT_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_IGR_CTRL_REGISTER_IGR_CLTMT_DRSTB_LN_SHIFT                            8  
#define CLK_RST_TOP_DATA_RST_IGR_CTRL_REGISTER_IGR_LIRCV_DRSTB_LN_MASK                             0x000000ff   /*!< IGR_LIRCV_DRSTB_LN */ 
#define CLK_RST_TOP_DATA_RST_IGR_CTRL_REGISTER_IGR_LIRCV_DRSTB_LN_SHIFT                            0  
/****************************************************************************
* octal_slv2_amba :: GP0_FW_CHIP_GP_CNFG_REG 
***************************************************************************/
#define GP0_FW_CHIP_GP_CNFG_REG_RESERVED0_MASK                                                     0x0000fffe   /*!< RESERVED0 */ 
#define GP0_FW_CHIP_GP_CNFG_REG_RESERVED0_SHIFT                                                    1  
#define GP0_FW_CHIP_GP_CNFG_REG_CHIP_SOFT_RESET_MASK                                               0x00000001   /*!< CHIP_SOFT_RESET */ 
#define GP0_FW_CHIP_GP_CNFG_REG_CHIP_SOFT_RESET_SHIFT                                              0  
/****************************************************************************
* octal_slv2_amba :: GP0_FW_GP_REGS0_63_REG 
***************************************************************************/
#define GP0_FW_GP_REGS0_63_REG_REG63_MASK                                                          0x0000fffe   /*!< REG63 */ 
#define GP0_FW_GP_REGS0_63_REG_REG63_SHIFT                                                         1  
#define GP0_FW_GP_REGS0_63_REG_BOOTEN_IN_SEL_MASK                                                  0x00000001   /*!< BOOTEN_IN_SEL */ 
#define GP0_FW_GP_REGS0_63_REG_BOOTEN_IN_SEL_SHIFT                                                 0  
/****************************************************************************
* octal_slv2_amba :: MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG 
***************************************************************************/
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG_Q0_RECVCLK_DIV_MASK                                     0x00000007   /*!< Q0_RECVCLK_DIV */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG_Q0_RECVCLK_DIV_SHIFT                                    0  
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG_Q0_SQLCH_RECVCLK_MASK                                   0x00000008   /*!< Q0_SQLCH_RECVCLK */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG_Q0_SQLCH_RECVCLK_SHIFT                                  3  
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG_Q1_RECVCLK_DIV_MASK                                     0x00000070   /*!< Q1_RECVCLK_DIV */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG_Q1_RECVCLK_DIV_SHIFT                                    4  
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG_Q1_SQLCH_RECVCLK_MASK                                   0x00000080   /*!< Q1_SQLCH_RECVCLK */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG_Q1_SQLCH_RECVCLK_SHIFT                                  7  
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG_RESERVED0_MASK                                          0x0000ff00   /*!< RESERVED0 */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH0_REG_RESERVED0_SHIFT                                         8  
/****************************************************************************
* octal_slv2_amba :: MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG 
***************************************************************************/
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG_Q0_RECVCLK_DIV1_MASK                                    0x00000007   /*!< Q0_RECVCLK_DIV1 */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG_Q0_RECVCLK_DIV1_SHIFT                                   0  
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG_Q0_SQLCH_RECVCLK1_MASK                                  0x00000008   /*!< Q0_SQLCH_RECVCLK1 */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG_Q0_SQLCH_RECVCLK1_SHIFT                                 3  
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG_Q1_RECVCLK_DIV1_MASK                                    0x00000070   /*!< Q1_RECVCLK_DIV1 */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG_Q1_RECVCLK_DIV1_SHIFT                                   4  
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG_Q1_SQLCH_RECVCLK1_MASK                                  0x00000080   /*!< Q1_SQLCH_RECVCLK1 */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG_Q1_SQLCH_RECVCLK1_SHIFT                                 7  
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG_RESERVED0_MASK                                          0x0000ff00   /*!< RESERVED0 */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH1_REG_RESERVED0_SHIFT                                         8  
/****************************************************************************
* octal_slv2_amba :: MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG 
***************************************************************************/
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG_Q0_RECVCLK_DIV2_MASK                                    0x00000007   /*!< Q0_RECVCLK_DIV2 */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG_Q0_RECVCLK_DIV2_SHIFT                                   0  
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG_Q0_SQLCH_RECVCLK2_MASK                                  0x00000008   /*!< Q0_SQLCH_RECVCLK2 */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG_Q0_SQLCH_RECVCLK2_SHIFT                                 3  
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG_Q1_RECVCLK_DIV2_MASK                                    0x00000070   /*!< Q1_RECVCLK_DIV2 */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG_Q1_RECVCLK_DIV2_SHIFT                                   4  
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG_Q1_SQLCH_RECVCLK2_MASK                                  0x00000080   /*!< Q1_SQLCH_RECVCLK2 */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG_Q1_SQLCH_RECVCLK2_SHIFT                                 7  
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG_RESERVED0_MASK                                          0x0000ff00   /*!< RESERVED0 */ 
#define MISC_OCTAL_CORE_CLK_DIV_SQLCH2_REG_RESERVED0_SHIFT                                         8  
/****************************************************************************
* octal_slv2_amba :: MISC_OCTAL_CORE_MISC_REG
***************************************************************************/
#define MISC_OCTAL_CORE_MISC_REG_RESERVED0_MASK                                                    0x0000ffe0   /*!< RESERVED0 */ 
#define MISC_OCTAL_CORE_MISC_REG_RESERVED0_SHIFT                                                   5  
#define MISC_OCTAL_CORE_MISC_REG_OC_BHIP3_PMD_CURRENT_SIDE_CL_LNB_MASK                             0x00000010   /*!< OC_BHIP3_PMD_CURRENT_SIDE_CL_LNB */ 
#define MISC_OCTAL_CORE_MISC_REG_OC_BHIP3_PMD_CURRENT_SIDE_CL_LNB_SHIFT                            4  
#define MISC_OCTAL_CORE_MISC_REG_OC_BHIP2_PMD_CURRENT_SIDE_CL_LNB_MASK                             0x00000008   /*!< OC_BHIP2_PMD_CURRENT_SIDE_CL_LNB */ 
#define MISC_OCTAL_CORE_MISC_REG_OC_BHIP2_PMD_CURRENT_SIDE_CL_LNB_SHIFT                            3  
#define MISC_OCTAL_CORE_MISC_REG_OC_BHIP1_PMD_CURRENT_SIDE_CL_LNB_MASK                             0x00000004   /*!< OC_BHIP1_PMD_CURRENT_SIDE_CL_LNB */ 
#define MISC_OCTAL_CORE_MISC_REG_OC_BHIP1_PMD_CURRENT_SIDE_CL_LNB_SHIFT                            2  
#define MISC_OCTAL_CORE_MISC_REG_OC_BHIP0_PMD_CURRENT_SIDE_CL_LNB_MASK                             0x00000002   /*!< OC_BHIP0_PMD_CURRENT_SIDE_CL_LNB */ 
#define MISC_OCTAL_CORE_MISC_REG_OC_BHIP0_PMD_CURRENT_SIDE_CL_LNB_SHIFT                            1  
#define MISC_OCTAL_CORE_MISC_REG_REG_RDATA_2_SEL_MASK                                              0x00000001   /*!< REG_RDATA_2_SEL */ 
#define MISC_OCTAL_CORE_MISC_REG_REG_RDATA_2_SEL_SHIFT                                             0  
/****************************************************************************
* octal_slv2_amba :: MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG 
***************************************************************************/
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_RESERVED0_MASK                                         0x0000ff00   /*!< RESERVED0 */ 
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_RESERVED0_SHIFT                                        8  
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_UARTTX3_OEB_MASK                                       0x00000080   /*!< UARTTX3_OEB */ 
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_UARTTX3_OEB_SHIFT                                      7  
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_UARTTX2_OEB_MASK                                       0x00000040   /*!< UARTTX2_OEB */ 
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_UARTTX2_OEB_SHIFT                                      6  
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_UARTTX0_OEB_MASK                                       0x00000020   /*!< UARTTX0_OEB */ 
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_UARTTX0_OEB_SHIFT                                      5  
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_SDAAS_OEB_MASK                                         0x00000010   /*!< SDAAS_OEB */ 
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_SDAAS_OEB_SHIFT                                        4  
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_SCLAM_OEB_MASK                                         0x00000008   /*!< SCLAM_OEB */ 
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_SCLAM_OEB_SHIFT                                        3  
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_SDAAM_OEB_MASK                                         0x00000004   /*!< SDAAM_OEB */ 
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_SDAAM_OEB_SHIFT                                        2  
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_RCLK0_OEB_MASK                                         0x00000002   /*!< RCLK0_OEB */ 
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_RCLK0_OEB_SHIFT                                        1  
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_RCLK1_OEB_MASK                                         0x00000001   /*!< RCLK1_OEB */ 
#define MISC_OCTAL_CORE_OC_CHIP_TOP_OEB_REG_RCLK1_OEB_SHIFT                                        0  
/****************************************************************************
* octal_slv2_amba :: MISC_OCTAL_CORE_QSLICE_TOP_MUX_CFG_REG 
***************************************************************************/
#define MISC_OCTAL_CORE_QSLICE_TOP_MUX_CFG_REG_PCSFEC_QMUX_SEL_OVRD_MASK                           0x0000000f   /*!< PCSFEC_QMUX_SEL_OVRD */ 
#define MISC_OCTAL_CORE_QSLICE_TOP_MUX_CFG_REG_PCSFEC_QMUX_SEL_OVRD_SHIFT                          0  
#define MISC_OCTAL_CORE_QSLICE_TOP_MUX_CFG_REG_PCSFEC_QMUX_SEL_OVAL_MASK                           0x000000f0   /*!< PCSFEC_QMUX_SEL_OVAL */ 
#define MISC_OCTAL_CORE_QSLICE_TOP_MUX_CFG_REG_PCSFEC_QMUX_SEL_OVAL_SHIFT                          4  
#define MISC_OCTAL_CORE_QSLICE_TOP_MUX_CFG_REG_RESERVED0_MASK                                      0x0000ff00   /*!< RESERVED0 */ 
#define MISC_OCTAL_CORE_QSLICE_TOP_MUX_CFG_REG_RESERVED0_SHIFT                                     8  
/****************************************************************************
* octal_slv2_amba :: MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER 
***************************************************************************/
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_0_M5CR_LIVE_STAT_MASK                     0x00000001   /*!< HBUNDLE_4LN_0_M5CR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_0_M5CR_LIVE_STAT_SHIFT                    0  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_4_M5CR_LIVE_STAT_MASK                     0x00000002   /*!< HBUNDLE_4LN_4_M5CR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_4_M5CR_LIVE_STAT_SHIFT                    1  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_8_M5CR_LIVE_STAT_MASK                     0x00000004   /*!< HBUNDLE_4LN_8_M5CR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_8_M5CR_LIVE_STAT_SHIFT                    2  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_12_M5CR_LIVE_STAT_MASK                    0x00000008   /*!< HBUNDLE_4LN_12_M5CR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_12_M5CR_LIVE_STAT_SHIFT                   3  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_0_M3DR_LIVE_STAT_MASK                     0x00000010   /*!< HBUNDLE_4LN_0_M3DR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_0_M3DR_LIVE_STAT_SHIFT                    4  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_4_M3DR_LIVE_STAT_MASK                     0x00000020   /*!< HBUNDLE_4LN_4_M3DR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_4_M3DR_LIVE_STAT_SHIFT                    5  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_8_M3DR_LIVE_STAT_MASK                     0x00000040   /*!< HBUNDLE_4LN_8_M3DR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_8_M3DR_LIVE_STAT_SHIFT                    6  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_12_M3DR_LIVE_STAT_MASK                    0x00000080   /*!< HBUNDLE_4LN_12_M3DR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_4LN_12_M3DR_LIVE_STAT_SHIFT                   7  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_0_M4DR_LIVE_STAT_MASK                     0x00000100   /*!< HBUNDLE_2LN_0_M4DR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_0_M4DR_LIVE_STAT_SHIFT                    8  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_2_M4DR_LIVE_STAT_MASK                     0x00000200   /*!< HBUNDLE_2LN_2_M4DR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_2_M4DR_LIVE_STAT_SHIFT                    9  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_4_M4DR_LIVE_STAT_MASK                     0x00000400   /*!< HBUNDLE_2LN_4_M4DR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_4_M4DR_LIVE_STAT_SHIFT                    10  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_6_M4DR_LIVE_STAT_MASK                     0x00000800   /*!< HBUNDLE_2LN_6_M4DR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_6_M4DR_LIVE_STAT_SHIFT                    11  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_8_M4DR_LIVE_STAT_MASK                     0x00001000   /*!< HBUNDLE_2LN_8_M4DR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_8_M4DR_LIVE_STAT_SHIFT                    12  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_10_M4DR_LIVE_STAT_MASK                    0x00002000   /*!< HBUNDLE_2LN_10_M4DR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_10_M4DR_LIVE_STAT_SHIFT                   13  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_12_M4DR_LIVE_STAT_MASK                    0x00004000   /*!< HBUNDLE_2LN_12_M4DR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_12_M4DR_LIVE_STAT_SHIFT                   14  
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_14_M4DR_LIVE_STAT_MASK                    0x00008000   /*!< HBUNDLE_2LN_14_M4DR_LIVE_STAT */ 
#define MODE_CNFG_HMODE_BNDL_STAT_7_REGISTER_HBUNDLE_2LN_14_M4DR_LIVE_STAT_SHIFT                   15  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_MUX_PORT_EN_CNFG1_REGISTER 
***************************************************************************/
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GC2_H3_H7_L67_MASK                      0x00008000   /*!< MUX_PORT_50GE1_50GC2_H3_H7_L67 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GC2_H3_H7_L67_SHIFT                     15  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GC2_H2_H6_L45_MASK                      0x00004000   /*!< MUX_PORT_50GE1_50GC2_H2_H6_L45 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GC2_H2_H6_L45_SHIFT                     14  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GC2_H1_H5_L23_MASK                      0x00002000   /*!< MUX_PORT_50GE1_50GC2_H1_H5_L23 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GC2_H1_H5_L23_SHIFT                     13  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GC2_H0_H4_L01_MASK                      0x00001000   /*!< MUX_PORT_50GE1_50GC2_H0_H4_L01 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GC2_H0_H4_L01_SHIFT                     12  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GC2_50GC2_H23_H67_L23_MASK                    0x00000800   /*!< MUX_PORT_50GC2_50GC2_H23_H67_L23 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GC2_50GC2_H23_H67_L23_SHIFT                   11  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GC2_50GC2_H01_H45_L01_MASK                    0x00000400   /*!< MUX_PORT_50GC2_50GC2_H01_H45_L01 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GC2_50GC2_H01_H45_L01_SHIFT                   10  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GE1_H3_H7_L3_MASK                       0x00000200   /*!< MUX_PORT_50GE1_50GE1_H3_H7_L3 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GE1_H3_H7_L3_SHIFT                      9  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GE1_H2_H6_L2_MASK                       0x00000100   /*!< MUX_PORT_50GE1_50GE1_H2_H6_L2 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GE1_H2_H6_L2_SHIFT                      8  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GE1_H1_H5_L1_MASK                       0x00000080   /*!< MUX_PORT_50GE1_50GE1_H1_H5_L1 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GE1_H1_H5_L1_SHIFT                      7  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GE1_H0_H4_L0_MASK                       0x00000040   /*!< MUX_PORT_50GE1_50GE1_H0_H4_L0 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_50GE1_50GE1_H0_H4_L0_SHIFT                      6  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_100GE2_100GE4_H23_H67_L47_MASK                  0x00000020   /*!< MUX_PORT_100GE2_100GE4_H23_H67_L47 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_100GE2_100GE4_H23_H67_L47_SHIFT                 5  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_100GE2_100GE4_H01_H45_L03_MASK                  0x00000010   /*!< MUX_PORT_100GE2_100GE4_H01_H45_L03 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_100GE2_100GE4_H01_H45_L03_SHIFT                 4  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_100GE4_100GE4_H03_H47_L03_MASK                  0x00000008   /*!< MUX_PORT_100GE4_100GE4_H03_H47_L03 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_100GE4_100GE4_H03_H47_L03_SHIFT                 3  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_100GE2_100GE2_H23_H67_L23_MASK                  0x00000004   /*!< MUX_PORT_100GE2_100GE2_H23_H67_L23 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_100GE2_100GE2_H23_H67_L23_SHIFT                 2  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_100GE2_100GE2_H01_H45_L01_MASK                  0x00000002   /*!< MUX_PORT_100GE2_100GE2_H01_H45_L01 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_100GE2_100GE2_H01_H45_L01_SHIFT                 1  
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_200GE4_200GE4_H03_H47_L03_MASK                  0x00000001   /*!< MUX_PORT_200GE4_200GE4_H03_H47_L03 */ 
#define PENCFG_MUX_PORT_EN_CNFG1_REGISTER_MUX_PORT_200GE4_200GE4_H03_H47_L03_SHIFT                 0  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_MUX_PORT_EN_CNFG2_REGISTER 
***************************************************************************/
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_RESERVED0_MASK                                           0x0000f000   /*!< RESERVED0 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_RESERVED0_SHIFT                                          12  
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_10GE1_10GE1_H3_H7_L3_MASK                       0x00000800   /*!< MUX_PORT_10GE1_10GE1_H3_H7_L3 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_10GE1_10GE1_H3_H7_L3_SHIFT                      11  
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_10GE1_10GE1_H2_H6_L2_MASK                       0x00000400   /*!< MUX_PORT_10GE1_10GE1_H2_H6_L2 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_10GE1_10GE1_H2_H6_L2_SHIFT                      10  
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_10GE1_10GE1_H1_H5_L1_MASK                       0x00000200   /*!< MUX_PORT_10GE1_10GE1_H1_H5_L1 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_10GE1_10GE1_H1_H5_L1_SHIFT                      9  
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_10GE1_10GE1_H0_H4_L0_MASK                       0x00000100   /*!< MUX_PORT_10GE1_10GE1_H0_H4_L0 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_10GE1_10GE1_H0_H4_L0_SHIFT                      8  
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_25GE1_25GE1_H3_H7_L3_MASK                       0x00000080   /*!< MUX_PORT_25GE1_25GE1_H3_H7_L3 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_25GE1_25GE1_H3_H7_L3_SHIFT                      7  
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_25GE1_25GE1_H2_H6_L2_MASK                       0x00000040   /*!< MUX_PORT_25GE1_25GE1_H2_H6_L2 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_25GE1_25GE1_H2_H6_L2_SHIFT                      6  
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_25GE1_25GE1_H1_H5_L1_MASK                       0x00000020   /*!< MUX_PORT_25GE1_25GE1_H1_H5_L1 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_25GE1_25GE1_H1_H5_L1_SHIFT                      5  
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_25GE1_25GE1_H0_H4_L0_MASK                       0x00000010   /*!< MUX_PORT_25GE1_25GE1_H0_H4_L0 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_25GE1_25GE1_H0_H4_L0_SHIFT                      4  
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_RESERVED1_MASK                                           0x00000008   /*!< RESERVED1 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_RESERVED1_SHIFT                                          3  
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_40GE2_40GE4_H23_H67_L47_MASK                    0x00000004   /*!< MUX_PORT_40GE2_40GE4_H23_H67_L47 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_40GE2_40GE4_H23_H67_L47_SHIFT                   2  
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_40GE2_40GE4_H01_H45_L03_MASK                    0x00000002   /*!< MUX_PORT_40GE2_40GE4_H01_H45_L03 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_40GE2_40GE4_H01_H45_L03_SHIFT                   1  
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_40GE4_40GE4_H03_H47_L03_MASK                    0x00000001   /*!< MUX_PORT_40GE4_40GE4_H03_H47_L03 */ 
#define PENCFG_MUX_PORT_EN_CNFG2_REGISTER_MUX_PORT_40GE4_40GE4_H03_H47_L03_SHIFT                   0  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_EN_CNFG0_REGISTER 
***************************************************************************/
#define PENCFG_PORT_EN_CNFG0_REGISTER_PORT_CONFIG_UPDATE_P_MASK                                    0x00000001   /*!< PORT_CONFIG_UPDATE_P */ 
#define PENCFG_PORT_EN_CNFG0_REGISTER_PORT_CONFIG_UPDATE_P_SHIFT                                   0  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_EN_CNFG10_REGISTER 
***************************************************************************/
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H01_L0_MASK                            0x00000001   /*!< PORT_BMX_50GE2_50GE1_H01_L0 */ 
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H01_L0_SHIFT                           0  
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H23_L1_MASK                            0x00000002   /*!< PORT_BMX_50GE2_50GE1_H23_L1 */ 
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H23_L1_SHIFT                           1  
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H45_L2_MASK                            0x00000004   /*!< PORT_BMX_50GE2_50GE1_H45_L2 */ 
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H45_L2_SHIFT                           2  
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H67_L3_MASK                            0x00000008   /*!< PORT_BMX_50GE2_50GE1_H67_L3 */ 
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H67_L3_SHIFT                           3  
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H89_L4_MASK                            0x00000010   /*!< PORT_BMX_50GE2_50GE1_H89_L4 */ 
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H89_L4_SHIFT                           4  
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H1011_L5_MASK                          0x00000020   /*!< PORT_BMX_50GE2_50GE1_H1011_L5 */ 
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H1011_L5_SHIFT                         5  
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H1213_L6_MASK                          0x00000040   /*!< PORT_BMX_50GE2_50GE1_H1213_L6 */ 
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H1213_L6_SHIFT                         6  
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H1415_L7_MASK                          0x00000080   /*!< PORT_BMX_50GE2_50GE1_H1415_L7 */ 
#define PENCFG_PORT_EN_CNFG10_REGISTER_PORT_BMX_50GE2_50GE1_H1415_L7_SHIFT                         7  
#define PENCFG_PORT_EN_CNFG10_REGISTER_RESERVED0_MASK                                              0x0000ff00   /*!< RESERVED0 */ 
#define PENCFG_PORT_EN_CNFG10_REGISTER_RESERVED0_SHIFT                                             8  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_EN_CNFG11_REGISTER 
***************************************************************************/
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_10GE1_10GE1_H11_L7_MASK                                0x00008000   /*!< PORT_10GE1_10GE1_H11_L7 */ 
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_10GE1_10GE1_H11_L7_SHIFT                               15  
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_10GE1_10GE1_H10_L6_MASK                                0x00004000   /*!< PORT_10GE1_10GE1_H10_L6 */ 
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_10GE1_10GE1_H10_L6_SHIFT                               14  
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_10GE1_10GE1_H9_L5_MASK                                 0x00002000   /*!< PORT_10GE1_10GE1_H9_L5 */ 
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_10GE1_10GE1_H9_L5_SHIFT                                13  
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_10GE1_10GE1_H8_L4_MASK                                 0x00001000   /*!< PORT_10GE1_10GE1_H8_L4 */ 
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_10GE1_10GE1_H8_L4_SHIFT                                12  
#define PENCFG_PORT_EN_CNFG11_REGISTER_RESERVED0_MASK                                              0x00000f00   /*!< RESERVED0 */ 
#define PENCFG_PORT_EN_CNFG11_REGISTER_RESERVED0_SHIFT                                             8  
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_25GE1_25GE1_H11_L7_MASK                                0x00000080   /*!< PORT_25GE1_25GE1_H11_L7 */ 
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_25GE1_25GE1_H11_L7_SHIFT                               7  
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_25GE1_25GE1_H10_L6_MASK                                0x00000040   /*!< PORT_25GE1_25GE1_H10_L6 */ 
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_25GE1_25GE1_H10_L6_SHIFT                               6  
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_25GE1_25GE1_H9_L5_MASK                                 0x00000020   /*!< PORT_25GE1_25GE1_H9_L5 */ 
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_25GE1_25GE1_H9_L5_SHIFT                                5  
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_25GE1_25GE1_H8_L4_MASK                                 0x00000010   /*!< PORT_25GE1_25GE1_H8_L4 */ 
#define PENCFG_PORT_EN_CNFG11_REGISTER_PORT_25GE1_25GE1_H8_L4_SHIFT                                4  
#define PENCFG_PORT_EN_CNFG11_REGISTER_RESERVED1_MASK                                              0x0000000f   /*!< RESERVED1 */ 
#define PENCFG_PORT_EN_CNFG11_REGISTER_RESERVED1_SHIFT                                             0  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_EN_CNFG1_REGISTER 
***************************************************************************/
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_400GE8_400GE8_H07_L07_MASK                              0x00000001   /*!< PORT_400GE8_400GE8_H07_L07 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_400GE8_400GE8_H07_L07_SHIFT                             0  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_200GE8_200GE8_H07_L07_MASK                              0x00000002   /*!< PORT_200GE8_200GE8_H07_L07 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_200GE8_200GE8_H07_L07_SHIFT                             1  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_200GE8_200GE4_H07_L03_MASK                              0x00000004   /*!< PORT_200GE8_200GE4_H07_L03 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_200GE8_200GE4_H07_L03_SHIFT                             2  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_200GE4_200GE4_H03_L03_MASK                              0x00000008   /*!< PORT_200GE4_200GE4_H03_L03 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_200GE4_200GE4_H03_L03_SHIFT                             3  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_200GE4_200GE4_H47_L47_MASK                              0x00000010   /*!< PORT_200GE4_200GE4_H47_L47 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_200GE4_200GE4_H47_L47_SHIFT                             4  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE2_H01_L01_MASK                              0x00000020   /*!< PORT_100GE2_100GE2_H01_L01 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE2_H01_L01_SHIFT                             5  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE2_H23_L23_MASK                              0x00000040   /*!< PORT_100GE2_100GE2_H23_L23 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE2_H23_L23_SHIFT                             6  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE2_H45_L45_MASK                              0x00000080   /*!< PORT_100GE2_100GE2_H45_L45 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE2_H45_L45_SHIFT                             7  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE2_H67_L67_MASK                              0x00000100   /*!< PORT_100GE2_100GE2_H67_L67 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE2_H67_L67_SHIFT                             8  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE4_100GE4_H03_L03_MASK                              0x00000200   /*!< PORT_100GE4_100GE4_H03_L03 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE4_100GE4_H03_L03_SHIFT                             9  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE4_100GE4_H47_L47_MASK                              0x00000400   /*!< PORT_100GE4_100GE4_H47_L47 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE4_100GE4_H47_L47_SHIFT                             10  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE4_H01_L03_MASK                              0x00000800   /*!< PORT_100GE2_100GE4_H01_L03 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE4_H01_L03_SHIFT                             11  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE4_H23_L47_MASK                              0x00001000   /*!< PORT_100GE2_100GE4_H23_L47 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE4_H23_L47_SHIFT                             12  
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE4_H45_L47_MASK                              0x00002000   /*!< PORT_100GE2_100GE4_H45_L47 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_PORT_100GE2_100GE4_H45_L47_SHIFT                             13  
#define PENCFG_PORT_EN_CNFG1_REGISTER_RESERVED0_MASK                                               0x0000c000   /*!< RESERVED0 */ 
#define PENCFG_PORT_EN_CNFG1_REGISTER_RESERVED0_SHIFT                                              14  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_EN_CNFG2_REGISTER 
***************************************************************************/
#define PENCFG_PORT_EN_CNFG2_REGISTER_RESERVED0_MASK                                               0x0000f000   /*!< RESERVED0 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_RESERVED0_SHIFT                                              12  
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GC2_50GC2_H67_L67_MASK                                0x00000800   /*!< PORT_50GC2_50GC2_H67_L67 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GC2_50GC2_H67_L67_SHIFT                               11  
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GC2_50GC2_H45_L45_MASK                                0x00000400   /*!< PORT_50GC2_50GC2_H45_L45 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GC2_50GC2_H45_L45_SHIFT                               10  
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GC2_50GC2_H23_L23_MASK                                0x00000200   /*!< PORT_50GC2_50GC2_H23_L23 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GC2_50GC2_H23_L23_SHIFT                               9  
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GC2_50GC2_H01_L01_MASK                                0x00000100   /*!< PORT_50GC2_50GC2_H01_L01 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GC2_50GC2_H01_L01_SHIFT                               8  
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H7_L7_MASK                                  0x00000080   /*!< PORT_50GE1_50GE1_H7_L7 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H7_L7_SHIFT                                 7  
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H6_L6_MASK                                  0x00000040   /*!< PORT_50GE1_50GE1_H6_L6 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H6_L6_SHIFT                                 6  
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H5_L5_MASK                                  0x00000020   /*!< PORT_50GE1_50GE1_H5_L5 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H5_L5_SHIFT                                 5  
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H4_L4_MASK                                  0x00000010   /*!< PORT_50GE1_50GE1_H4_L4 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H4_L4_SHIFT                                 4  
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H3_L3_MASK                                  0x00000008   /*!< PORT_50GE1_50GE1_H3_L3 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H3_L3_SHIFT                                 3  
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H2_L2_MASK                                  0x00000004   /*!< PORT_50GE1_50GE1_H2_L2 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H2_L2_SHIFT                                 2  
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H1_L1_MASK                                  0x00000002   /*!< PORT_50GE1_50GE1_H1_L1 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H1_L1_SHIFT                                 1  
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H0_L0_MASK                                  0x00000001   /*!< PORT_50GE1_50GE1_H0_L0 */ 
#define PENCFG_PORT_EN_CNFG2_REGISTER_PORT_50GE1_50GE1_H0_L0_SHIFT                                 0  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_EN_CNFG3_REGISTER 
***************************************************************************/
#define PENCFG_PORT_EN_CNFG3_REGISTER_RESERVED0_MASK                                               0x0000e000   /*!< RESERVED0 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_RESERVED0_SHIFT                                              13  
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_40GE2_40GE4_H23_L47_MASK                                0x00001000   /*!< PORT_40GE2_40GE4_H23_L47 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_40GE2_40GE4_H23_L47_SHIFT                               12  
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_40GE2_40GE4_H45_L47_MASK                                0x00000800   /*!< PORT_40GE2_40GE4_H45_L47 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_40GE2_40GE4_H45_L47_SHIFT                               11  
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_40GE2_40GE4_H01_L03_MASK                                0x00000400   /*!< PORT_40GE2_40GE4_H01_L03 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_40GE2_40GE4_H01_L03_SHIFT                               10  
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_40GE4_40GE4_H47_L47_MASK                                0x00000200   /*!< PORT_40GE4_40GE4_H47_L47 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_40GE4_40GE4_H47_L47_SHIFT                               9  
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_40GE4_40GE4_H03_L03_MASK                                0x00000100   /*!< PORT_40GE4_40GE4_H03_L03 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_40GE4_40GE4_H03_L03_SHIFT                               8  
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H3_L67_MASK                                 0x00000080   /*!< PORT_50GE1_50GC2_H3_L67 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H3_L67_SHIFT                                7  
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H2_L45_MASK                                 0x00000040   /*!< PORT_50GE1_50GC2_H2_L45 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H2_L45_SHIFT                                6  
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H1_L23_MASK                                 0x00000020   /*!< PORT_50GE1_50GC2_H1_L23 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H1_L23_SHIFT                                5  
#define PENCFG_PORT_EN_CNFG3_REGISTER_RESERVED1_MASK                                               0x00000010   /*!< RESERVED1 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_RESERVED1_SHIFT                                              4  
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H6_L67_MASK                                 0x00000008   /*!< PORT_50GE1_50GC2_H6_L67 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H6_L67_SHIFT                                3  
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H4_L45_MASK                                 0x00000004   /*!< PORT_50GE1_50GC2_H4_L45 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H4_L45_SHIFT                                2  
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H2_L23_MASK                                 0x00000002   /*!< PORT_50GE1_50GC2_H2_L23 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H2_L23_SHIFT                                1  
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H0_L01_MASK                                 0x00000001   /*!< PORT_50GE1_50GC2_H0_L01 */ 
#define PENCFG_PORT_EN_CNFG3_REGISTER_PORT_50GE1_50GC2_H0_L01_SHIFT                                0  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_EN_CNFG4_REGISTER 
***************************************************************************/
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H7_L7_MASK                                  0x00008000   /*!< PORT_10GE1_10GE1_H7_L7 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H7_L7_SHIFT                                 15  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H6_L6_MASK                                  0x00004000   /*!< PORT_10GE1_10GE1_H6_L6 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H6_L6_SHIFT                                 14  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H5_L5_MASK                                  0x00002000   /*!< PORT_10GE1_10GE1_H5_L5 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H5_L5_SHIFT                                 13  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H4_L4_MASK                                  0x00001000   /*!< PORT_10GE1_10GE1_H4_L4 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H4_L4_SHIFT                                 12  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H3_L3_MASK                                  0x00000800   /*!< PORT_10GE1_10GE1_H3_L3 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H3_L3_SHIFT                                 11  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H2_L2_MASK                                  0x00000400   /*!< PORT_10GE1_10GE1_H2_L2 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H2_L2_SHIFT                                 10  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H1_L1_MASK                                  0x00000200   /*!< PORT_10GE1_10GE1_H1_L1 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H1_L1_SHIFT                                 9  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H0_L0_MASK                                  0x00000100   /*!< PORT_10GE1_10GE1_H0_L0 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_10GE1_10GE1_H0_L0_SHIFT                                 8  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H7_L7_MASK                                  0x00000080   /*!< PORT_25GE1_25GE1_H7_L7 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H7_L7_SHIFT                                 7  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H6_L6_MASK                                  0x00000040   /*!< PORT_25GE1_25GE1_H6_L6 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H6_L6_SHIFT                                 6  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H5_L5_MASK                                  0x00000020   /*!< PORT_25GE1_25GE1_H5_L5 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H5_L5_SHIFT                                 5  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H4_L4_MASK                                  0x00000010   /*!< PORT_25GE1_25GE1_H4_L4 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H4_L4_SHIFT                                 4  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H3_L3_MASK                                  0x00000008   /*!< PORT_25GE1_25GE1_H3_L3 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H3_L3_SHIFT                                 3  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H2_L2_MASK                                  0x00000004   /*!< PORT_25GE1_25GE1_H2_L2 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H2_L2_SHIFT                                 2  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H1_L1_MASK                                  0x00000002   /*!< PORT_25GE1_25GE1_H1_L1 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H1_L1_SHIFT                                 1  
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H0_L0_MASK                                  0x00000001   /*!< PORT_25GE1_25GE1_H0_L0 */ 
#define PENCFG_PORT_EN_CNFG4_REGISTER_PORT_25GE1_25GE1_H0_L0_SHIFT                                 0  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_EN_CNFG5_REGISTER 
***************************************************************************/
#define PENCFG_PORT_EN_CNFG5_REGISTER_RESERVED0_MASK                                               0x0000f800   /*!< RESERVED0 */ 
#define PENCFG_PORT_EN_CNFG5_REGISTER_RESERVED0_SHIFT                                              11  
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_100GE2_100GE4_H45_L47_MASK                          0x00000400   /*!< PORT_BMX_100GE2_100GE4_H45_L47 */ 
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_100GE2_100GE4_H45_L47_SHIFT                         10  
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_100GE2_100GE4_H23_L47_MASK                          0x00000200   /*!< PORT_BMX_100GE2_100GE4_H23_L47 */ 
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_100GE2_100GE4_H23_L47_SHIFT                         9  
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_100GE2_100GE4_H01_L03_MASK                          0x00000100   /*!< PORT_BMX_100GE2_100GE4_H01_L03 */ 
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_100GE2_100GE4_H01_L03_SHIFT                         8  
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H3_L67_MASK                             0x00000080   /*!< PORT_BMX_50GE1_50GE2_H3_L67 */ 
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H3_L67_SHIFT                            7  
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H2_L45_MASK                             0x00000040   /*!< PORT_BMX_50GE1_50GE2_H2_L45 */ 
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H2_L45_SHIFT                            6  
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H1_L23_MASK                             0x00000020   /*!< PORT_BMX_50GE1_50GE2_H1_L23 */ 
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H1_L23_SHIFT                            5  
#define PENCFG_PORT_EN_CNFG5_REGISTER_RESERVED1_MASK                                               0x00000010   /*!< RESERVED1 */ 
#define PENCFG_PORT_EN_CNFG5_REGISTER_RESERVED1_SHIFT                                              4  
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H6_L67_MASK                             0x00000008   /*!< PORT_BMX_50GE1_50GE2_H6_L67 */ 
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H6_L67_SHIFT                            3  
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H4_L45_MASK                             0x00000004   /*!< PORT_BMX_50GE1_50GE2_H4_L45 */ 
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H4_L45_SHIFT                            2  
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H2_L23_MASK                             0x00000002   /*!< PORT_BMX_50GE1_50GE2_H2_L23 */ 
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H2_L23_SHIFT                            1  
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H0_L01_MASK                             0x00000001   /*!< PORT_BMX_50GE1_50GE2_H0_L01 */ 
#define PENCFG_PORT_EN_CNFG5_REGISTER_PORT_BMX_50GE1_50GE2_H0_L01_SHIFT                            0  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_EN_CNFG6_REGISTER 
***************************************************************************/
#define PENCFG_PORT_EN_CNFG6_REGISTER_RESERVED0_MASK                                               0x0000e000   /*!< RESERVED0 */ 
#define PENCFG_PORT_EN_CNFG6_REGISTER_RESERVED0_SHIFT                                              13  
#define PENCFG_PORT_EN_CNFG6_REGISTER_PORT_400GE16_400GE8_H015_L07_MASK                            0x00001000   /*!< PORT_400GE16_400GE8_H015_L07 */ 
#define PENCFG_PORT_EN_CNFG6_REGISTER_PORT_400GE16_400GE8_H015_L07_SHIFT                           12  
#define PENCFG_PORT_EN_CNFG6_REGISTER_PORT_200GE4_200GE4_H811_L47_MASK                             0x00000800   /*!< PORT_200GE4_200GE4_H811_L47 */ 
#define PENCFG_PORT_EN_CNFG6_REGISTER_PORT_200GE4_200GE4_H811_L47_SHIFT                            11  
#define PENCFG_PORT_EN_CNFG6_REGISTER_RESERVED1_MASK                                               0x00000400   /*!< RESERVED1 */ 
#define PENCFG_PORT_EN_CNFG6_REGISTER_RESERVED1_SHIFT                                              10  
#define PENCFG_PORT_EN_CNFG6_REGISTER_PORT_200GE8_200GE4_H815_L47_MASK                             0x00000200   /*!< PORT_200GE8_200GE4_H815_L47 */ 
#define PENCFG_PORT_EN_CNFG6_REGISTER_PORT_200GE8_200GE4_H815_L47_SHIFT                            9  
#define PENCFG_PORT_EN_CNFG6_REGISTER_RESERVED2_MASK                                               0x00000100   /*!< RESERVED2 */ 
#define PENCFG_PORT_EN_CNFG6_REGISTER_RESERVED2_SHIFT                                              8  
#define PENCFG_PORT_EN_CNFG6_REGISTER_PORT_100GE2_100GE2_H1011_L67_MASK                            0x00000080   /*!< PORT_100GE2_100GE2_H1011_L67 */ 
#define PENCFG_PORT_EN_CNFG6_REGISTER_PORT_100GE2_100GE2_H1011_L67_SHIFT                           7  
#define PENCFG_PORT_EN_CNFG6_REGISTER_PORT_100GE2_100GE2_H89_L45_MASK                              0x00000040   /*!< PORT_100GE2_100GE2_H89_L45 */ 
#define PENCFG_PORT_EN_CNFG6_REGISTER_PORT_100GE2_100GE2_H89_L45_SHIFT                             6  
#define PENCFG_PORT_EN_CNFG6_REGISTER_RESERVED3_MASK                                               0x0000003c   /*!< RESERVED3 */ 
#define PENCFG_PORT_EN_CNFG6_REGISTER_RESERVED3_SHIFT                                              2  
#define PENCFG_PORT_EN_CNFG6_REGISTER_PORT_100GE4_100GE4_H811_L47_MASK                             0x00000002   /*!< PORT_100GE4_100GE4_H811_L47 */ 
#define PENCFG_PORT_EN_CNFG6_REGISTER_PORT_100GE4_100GE4_H811_L47_SHIFT                            1  
#define PENCFG_PORT_EN_CNFG6_REGISTER_RESERVED4_MASK                                               0x00000001   /*!< RESERVED4 */ 
#define PENCFG_PORT_EN_CNFG6_REGISTER_RESERVED4_SHIFT                                              0  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_EN_CNFG7_REGISTER 
***************************************************************************/
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_100GE4_100GE2_H03_L01_MASK                              0x00000001   /*!< PORT_100GE4_100GE2_H03_L01 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_100GE4_100GE2_H03_L01_SHIFT                             0  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_100GE4_100GE2_H47_L23_MASK                              0x00000002   /*!< PORT_100GE4_100GE2_H47_L23 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_100GE4_100GE2_H47_L23_SHIFT                             1  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_100GE4_100GE2_H811_L45_MASK                             0x00000004   /*!< PORT_100GE4_100GE2_H811_L45 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_100GE4_100GE2_H811_L45_SHIFT                            2  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_100GE4_100GE2_H1215_L67_MASK                            0x00000008   /*!< PORT_100GE4_100GE2_H1215_L67 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_100GE4_100GE2_H1215_L67_SHIFT                           3  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_BMX_100GE4_100GE2_H03_L01_MASK                          0x00000010   /*!< PORT_BMX_100GE4_100GE2_H03_L01 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_BMX_100GE4_100GE2_H03_L01_SHIFT                         4  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_BMX_100GE4_100GE2_H47_L23_MASK                          0x00000020   /*!< PORT_BMX_100GE4_100GE2_H47_L23 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_BMX_100GE4_100GE2_H47_L23_SHIFT                         5  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_BMX_100GE4_100GE2_H811_L45_MASK                         0x00000040   /*!< PORT_BMX_100GE4_100GE2_H811_L45 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_BMX_100GE4_100GE2_H811_L45_SHIFT                        6  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_BMX_100GE4_100GE2_H1215_L67_MASK                        0x00000080   /*!< PORT_BMX_100GE4_100GE2_H1215_L67 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_BMX_100GE4_100GE2_H1215_L67_SHIFT                       7  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_100GE4_100GE2_H47_L45_MASK                              0x00000100   /*!< PORT_100GE4_100GE2_H47_L45 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_100GE4_100GE2_H47_L45_SHIFT                             8  
#define PENCFG_PORT_EN_CNFG7_REGISTER_RESERVED0_MASK                                               0x00000600   /*!< RESERVED0 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_RESERVED0_SHIFT                                              9  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_40GE4_40GE4_H811_L47_MASK                               0x00000800   /*!< PORT_40GE4_40GE4_H811_L47 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_40GE4_40GE4_H811_L47_SHIFT                              11  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_40GE4_40GE2_H03_L01_MASK                                0x00001000   /*!< PORT_40GE4_40GE2_H03_L01 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_40GE4_40GE2_H03_L01_SHIFT                               12  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_40GE4_40GE2_H47_L23_MASK                                0x00002000   /*!< PORT_40GE4_40GE2_H47_L23 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_40GE4_40GE2_H47_L23_SHIFT                               13  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_40GE4_40GE2_H811_L45_MASK                               0x00004000   /*!< PORT_40GE4_40GE2_H811_L45 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_40GE4_40GE2_H811_L45_SHIFT                              14  
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_40GE4_40GE2_H1215_L67_MASK                              0x00008000   /*!< PORT_40GE4_40GE2_H1215_L67 */ 
#define PENCFG_PORT_EN_CNFG7_REGISTER_PORT_40GE4_40GE2_H1215_L67_SHIFT                             15  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_EN_CNFG8_REGISTER 
***************************************************************************/
#define PENCFG_PORT_EN_CNFG8_REGISTER_RESERVED0_MASK                                               0x0000000f   /*!< RESERVED0 */ 
#define PENCFG_PORT_EN_CNFG8_REGISTER_RESERVED0_SHIFT                                              0  
#define PENCFG_PORT_EN_CNFG8_REGISTER_PORT_50GE1_50GE1_H8_L4_MASK                                  0x00000010   /*!< PORT_50GE1_50GE1_H8_L4 */ 
#define PENCFG_PORT_EN_CNFG8_REGISTER_PORT_50GE1_50GE1_H8_L4_SHIFT                                 4  
#define PENCFG_PORT_EN_CNFG8_REGISTER_PORT_50GE1_50GE1_H9_L5_MASK                                  0x00000020   /*!< PORT_50GE1_50GE1_H9_L5 */ 
#define PENCFG_PORT_EN_CNFG8_REGISTER_PORT_50GE1_50GE1_H9_L5_SHIFT                                 5  
#define PENCFG_PORT_EN_CNFG8_REGISTER_PORT_50GE1_50GE1_H10_L6_MASK                                 0x00000040   /*!< PORT_50GE1_50GE1_H10_L6 */ 
#define PENCFG_PORT_EN_CNFG8_REGISTER_PORT_50GE1_50GE1_H10_L6_SHIFT                                6  
#define PENCFG_PORT_EN_CNFG8_REGISTER_PORT_50GE1_50GE1_H11_L7_MASK                                 0x00000080   /*!< PORT_50GE1_50GE1_H11_L7 */ 
#define PENCFG_PORT_EN_CNFG8_REGISTER_PORT_50GE1_50GE1_H11_L7_SHIFT                                7  
#define PENCFG_PORT_EN_CNFG8_REGISTER_RESERVED1_MASK                                               0x00003f00   /*!< RESERVED1 */ 
#define PENCFG_PORT_EN_CNFG8_REGISTER_RESERVED1_SHIFT                                              8  
#define PENCFG_PORT_EN_CNFG8_REGISTER_PORT_50GC2_50GC2_H89_L45_MASK                                0x00004000   /*!< PORT_50GC2_50GC2_H89_L45 */ 
#define PENCFG_PORT_EN_CNFG8_REGISTER_PORT_50GC2_50GC2_H89_L45_SHIFT                               14  
#define PENCFG_PORT_EN_CNFG8_REGISTER_PORT_50GC2_50GC2_H1011_L67_MASK                              0x00008000   /*!< PORT_50GC2_50GC2_H1011_L67 */ 
#define PENCFG_PORT_EN_CNFG8_REGISTER_PORT_50GC2_50GC2_H1011_L67_SHIFT                             15  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_EN_CNFG9_REGISTER 
***************************************************************************/
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H01_L0_MASK                                 0x00000001   /*!< PORT_50GC2_50GE1_H01_L0 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H01_L0_SHIFT                                0  
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H23_L1_MASK                                 0x00000002   /*!< PORT_50GC2_50GE1_H23_L1 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H23_L1_SHIFT                                1  
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H45_L2_MASK                                 0x00000004   /*!< PORT_50GC2_50GE1_H45_L2 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H45_L2_SHIFT                                2  
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H67_L3_MASK                                 0x00000008   /*!< PORT_50GC2_50GE1_H67_L3 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H67_L3_SHIFT                                3  
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H89_L4_MASK                                 0x00000010   /*!< PORT_50GC2_50GE1_H89_L4 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H89_L4_SHIFT                                4  
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H1011_L5_MASK                               0x00000020   /*!< PORT_50GC2_50GE1_H1011_L5 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H1011_L5_SHIFT                              5  
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H1213_L6_MASK                               0x00000040   /*!< PORT_50GC2_50GE1_H1213_L6 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H1213_L6_SHIFT                              6  
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H1415_L7_MASK                               0x00000080   /*!< PORT_50GC2_50GE1_H1415_L7 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H1415_L7_SHIFT                              7  
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H23_L2_MASK                                 0x00000100   /*!< PORT_50GC2_50GE1_H23_L2 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H23_L2_SHIFT                                8  
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H45_L4_MASK                                 0x00000200   /*!< PORT_50GC2_50GE1_H45_L4 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H45_L4_SHIFT                                9  
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H67_L5_MASK                                 0x00000400   /*!< PORT_50GC2_50GE1_H67_L5 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H67_L5_SHIFT                                10  
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H67_L6_MASK                                 0x00000800   /*!< PORT_50GC2_50GE1_H67_L6 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_PORT_50GC2_50GE1_H67_L6_SHIFT                                11  
#define PENCFG_PORT_EN_CNFG9_REGISTER_RESERVED0_MASK                                               0x0000f000   /*!< RESERVED0 */ 
#define PENCFG_PORT_EN_CNFG9_REGISTER_RESERVED0_SHIFT                                              12  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER 
***************************************************************************/
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER_MUX_M3B_FEC_100GE4_LN03_MASK                           0x00000003   /*!< MUX_M3B_FEC_100GE4_LN03 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER_MUX_M3B_FEC_100GE4_LN03_SHIFT                          0  
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER_M3C_RGX_LIFEC_100GE4_LN03_MASK                         0x0000000c   /*!< M3C_RGX_LIFEC_100GE4_LN03 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER_M3C_RGX_LIFEC_100GE4_LN03_SHIFT                        2  
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER_M3C_RGX_LIFEC_100GE4_LN47_MASK                         0x00000030   /*!< M3C_RGX_LIFEC_100GE4_LN47 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER_M3C_RGX_LIFEC_100GE4_LN47_SHIFT                        4  
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER_MUX_M4B_FEC_50GC2_LN01_MASK                            0x000000c0   /*!< MUX_M4B_FEC_50GC2_LN01 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER_MUX_M4B_FEC_50GC2_LN01_SHIFT                           6  
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER_MUX_M4B_FEC_50GC2_LN23_MASK                            0x00000300   /*!< MUX_M4B_FEC_50GC2_LN23 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER_MUX_M4B_FEC_50GC2_LN23_SHIFT                           8  
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER_RESERVED0_MASK                                         0x0000fc00   /*!< RESERVED0 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG1_REGISTER_RESERVED0_SHIFT                                        10  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER 
***************************************************************************/
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_M4C_RGX_LIFEC_50GC2_LN01_MASK                          0x00000003   /*!< M4C_RGX_LIFEC_50GC2_LN01 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_M4C_RGX_LIFEC_50GC2_LN01_SHIFT                         0  
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_M4C_RGX_LIFEC_50GC2_LN23_MASK                          0x0000000c   /*!< M4C_RGX_LIFEC_50GC2_LN23 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_M4C_RGX_LIFEC_50GC2_LN23_SHIFT                         2  
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_M4C_RGX_LIFEC_50GC2_LN45_MASK                          0x00000030   /*!< M4C_RGX_LIFEC_50GC2_LN45 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_M4C_RGX_LIFEC_50GC2_LN45_SHIFT                         4  
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_M4C_RGX_LIFEC_50GC2_LN67_MASK                          0x000000c0   /*!< M4C_RGX_LIFEC_50GC2_LN67 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_M4C_RGX_LIFEC_50GC2_LN67_SHIFT                         6  
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_MUX_M6_FEC_25GE_LN0_MASK                               0x00000300   /*!< MUX_M6_FEC_25GE_LN0 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_MUX_M6_FEC_25GE_LN0_SHIFT                              8  
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_MUX_M6_FEC_25GE_LN1_MASK                               0x00000c00   /*!< MUX_M6_FEC_25GE_LN1 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_MUX_M6_FEC_25GE_LN1_SHIFT                              10  
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_MUX_M6_FEC_25GE_LN2_MASK                               0x00003000   /*!< MUX_M6_FEC_25GE_LN2 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_MUX_M6_FEC_25GE_LN2_SHIFT                              12  
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_MUX_M6_FEC_25GE_LN3_MASK                               0x0000c000   /*!< MUX_M6_FEC_25GE_LN3 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG2_REGISTER_MUX_M6_FEC_25GE_LN3_SHIFT                              14  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_FEC_TYPE_CNFG3_REGISTER 
***************************************************************************/
#define PENCFG_PORT_FEC_TYPE_CNFG3_REGISTER_M3D_FGX_CLFEC_100GE4_LN03_MASK                         0x00000003   /*!< M3D_FGX_CLFEC_100GE4_LN03 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG3_REGISTER_M3D_FGX_CLFEC_100GE4_LN03_SHIFT                        0  
#define PENCFG_PORT_FEC_TYPE_CNFG3_REGISTER_M3D_FGX_CLFEC_100GE4_LN47_MASK                         0x0000000c   /*!< M3D_FGX_CLFEC_100GE4_LN47 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG3_REGISTER_M3D_FGX_CLFEC_100GE4_LN47_SHIFT                        2  
#define PENCFG_PORT_FEC_TYPE_CNFG3_REGISTER_M3D_FGX_CLFEC_100GE4_LN811_MASK                        0x00000030   /*!< M3D_FGX_CLFEC_100GE4_LN811 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG3_REGISTER_M3D_FGX_CLFEC_100GE4_LN811_SHIFT                       4  
#define PENCFG_PORT_FEC_TYPE_CNFG3_REGISTER_M3D_FGX_CLFEC_100GE4_LN1215_MASK                       0x000000c0   /*!< M3D_FGX_CLFEC_100GE4_LN1215 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG3_REGISTER_M3D_FGX_CLFEC_100GE4_LN1215_SHIFT                      6  
#define PENCFG_PORT_FEC_TYPE_CNFG3_REGISTER_RESERVED0_MASK                                         0x0000ff00   /*!< RESERVED0 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG3_REGISTER_RESERVED0_SHIFT                                        8  
/****************************************************************************
* port_enabler_cfg_amba :: PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER 
***************************************************************************/
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN01_MASK                          0x00000003   /*!< M4D_FGX_CLFEC_50GC2_LN01 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN01_SHIFT                         0  
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN23_MASK                          0x0000000c   /*!< M4D_FGX_CLFEC_50GC2_LN23 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN23_SHIFT                         2  
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN45_MASK                          0x00000030   /*!< M4D_FGX_CLFEC_50GC2_LN45 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN45_SHIFT                         4  
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN67_MASK                          0x000000c0   /*!< M4D_FGX_CLFEC_50GC2_LN67 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN67_SHIFT                         6  
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN89_MASK                          0x00000300   /*!< M4D_FGX_CLFEC_50GC2_LN89 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN89_SHIFT                         8  
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN1011_MASK                        0x00000c00   /*!< M4D_FGX_CLFEC_50GC2_LN1011 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN1011_SHIFT                       10  
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN1213_MASK                        0x00003000   /*!< M4D_FGX_CLFEC_50GC2_LN1213 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN1213_SHIFT                       12  
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN1415_MASK                        0x0000c000   /*!< M4D_FGX_CLFEC_50GC2_LN1415 */ 
#define PENCFG_PORT_FEC_TYPE_CNFG4_REGISTER_M4D_FGX_CLFEC_50GC2_LN1415_SHIFT                       14  

#endif /* MILLENIO2_REGS_PUBLIC_H */
