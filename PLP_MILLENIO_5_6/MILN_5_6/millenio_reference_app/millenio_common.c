/*
 * This sample program is only a reference to the user to tell how to call bcm_pm_if APIs.
 * This sample program may not work at different environments.
 */
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include "millenio_common.h"
#include "epdm.h"
#include <string.h>
#if defined(USE_FTDI)
FT_HANDLE ftHandle[2];
#endif

int device_init_open()
{
#if defined(USE_FTDI)
    DWORD NumDevs = 0, k = 0;
    int ftStatus = 0; 
    FT_DEVICE_LIST_INFO_NODE *devInfo;
    ftStatus = FT_CreateDeviceInfoList(&NumDevs);

    if (ftStatus == FT_OK) {
        if (NumDevs > 0) {
            devInfo = (FT_DEVICE_LIST_INFO_NODE*)malloc(sizeof(FT_DEVICE_LIST_INFO_NODE) * NumDevs);
            ftStatus = FT_GetDeviceInfoList(devInfo, &NumDevs);
            if (ftStatus == FT_OK) {
                for (k = 0; k < 1; k ++) {
                    printf("Device %2d : Flags = %08x, Type = %08x, ID = %08x, LocId = %08x\n",
                            k, devInfo[k].Flags, devInfo[k].Type, devInfo[k].ID, devInfo[k].LocId);
                    printf("SerialNumber = %s\n           Description = %s\n",
                            devInfo[k].SerialNumber, devInfo[k].Description);
                    ftStatus = FT_Open(k, &ftHandle[0]);
                    if (ftStatus != 0) {
                        printf("Error in opening device\n");
                        goto _device_open_error;
                    }
                    break;
                }
            } else {
                printf("Error in opening device\n");
                goto _device_open_error;
            }
        } else {
            printf("Error in opening device\n");
            goto _device_open_error;
        }
    } else {
        printf("Error in opening device\n");
        goto _device_open_error;
    }

_device_open_error:
    if (devInfo != NULL)
    free(devInfo);
    return ftStatus;
#else
    /* Implement application specific 'device_init_open' mechanism */
    return BCM_PM_IF_UNAVAIL;
#endif
}

int device_close(void)
{
#if defined(USE_FTDI)
    if (ftHandle[0] != NULL) FT_Close(ftHandle[0]);
    return 0;
#else
    /* Implement application specific 'device_close' mechanism */
    return BCM_PM_IF_UNAVAIL;
#endif
}

int mdio_read(void *user_acc, unsigned int mdio_addr, unsigned int reg_addr, unsigned int *data)
{
#if defined(USE_FTDI)
    int ftStatus = 0;
    DWORD BytesRW = 0;
    unsigned char port_addr = (unsigned char) mdio_addr;
    unsigned char sbuf[6] = {0}, rbuf[2] = {0};
    unsigned char dev_addr = (reg_addr >> 16) & 0x1f;

    if (!user_acc)
        return -1;  

    sbuf[0] = port_addr >> 1;
    sbuf[1] = ((port_addr & 1)  << 7) | ((dev_addr & 0x1F) << 2) | 2;
    sbuf[2] = (reg_addr >> 8);
    sbuf[3] = (reg_addr & 0xFF);
    sbuf[4] = sbuf[0] | 0x30;
    sbuf[5] = sbuf[1];

    ftStatus = FT_Write(ftHandle[0], sbuf, sizeof(sbuf), &BytesRW);
    if (ftStatus == FT_OK) {
        ftStatus = FT_Read(ftHandle[0], rbuf, sizeof(rbuf), &BytesRW);
        if (ftStatus == FT_OK) {
            *data   = rbuf[0];
            *data <<= 8;
            *data  |= rbuf[1];
        }
    }

#ifdef BCM_PLP_MDIO_TRACE_READ_ENABLE
    printf( "MDIO_TRACE: READ Register Address: [0x%x] Data:[0x%x] MDIO Address: [0x%x] \n", reg_addr, *data, mdio_addr);
#endif

    return ftStatus;
#else
    /* Implement application specific 'read' mechanism */
    return BCM_PM_IF_UNAVAIL;
#endif
}

int mdio_write(void *user_acc, unsigned int mdio_addr, unsigned int reg_addr, unsigned int data)
{
#if defined(USE_FTDI)
    int ftStatus = 0;
    DWORD BytesRW = 0;
    unsigned char sbuf[8] = {0};
    unsigned char dev_addr = (reg_addr >> 16) & 0x1f;
    unsigned char port_addr = (unsigned char) mdio_addr;

    if (!user_acc)
        return -1;

#ifdef BCM_PLP_MDIO_TRACE_READ_ENABLE
    printf( "MDIO_TRACE: WRITE Register Address: [0x%x] Data:[0x%x] MDIO Address: [0x%x] \n", reg_addr, *data, mdio_addr);
#endif

    if (reg_addr & 0x80000000) { /* mdio_cl45_address frame identification */
        sbuf[0] = port_addr >> 1;
        sbuf[1] = ((port_addr & 1)  << 7) | ((dev_addr & 0x1F) << 2) | 2;
        sbuf[2] = (reg_addr >> 8);
        sbuf[3] = (reg_addr & 0xFF);
        ftStatus = FT_Write(ftHandle[0], sbuf, 4, &BytesRW);
    } else if (data & 0x40000000) { /* mdio_cl45_write frame identification */
        sbuf[0] = (port_addr >> 1) | 0x10;
        sbuf[1] = ((port_addr & 1)  << 7) | ((dev_addr & 0x1F) << 2) | 2;
        sbuf[2] = (data >> 8);
        sbuf[3] = (data & 0xFF);
        ftStatus = FT_Write(ftHandle[0], sbuf, 4, &BytesRW);
    } else {
        sbuf[0] = port_addr >> 1;
        sbuf[1] = ((port_addr & 1)  << 7) | ((dev_addr & 0x1F) << 2) | 2;
        sbuf[2] = (reg_addr >> 8);
        sbuf[3] = (reg_addr & 0xFF);
        sbuf[4] = sbuf[0] | 0x10;
        sbuf[5] = sbuf[1];
        sbuf[6] = (data >> 8);
        sbuf[7] = (data & 0xFF);
        ftStatus = FT_Write(ftHandle[0], sbuf, sizeof(sbuf), &BytesRW);
    }

    return ftStatus;
#else
    /* Implement application specific 'write' mechanism */
    return BCM_PM_IF_UNAVAIL;
#endif
}
