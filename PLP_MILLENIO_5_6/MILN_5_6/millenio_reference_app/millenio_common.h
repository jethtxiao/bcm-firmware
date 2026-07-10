#include <stdio.h>
#if defined(USE_FTDI)
#include "ftd2xx.h"
#endif

int device_init_open();
int device_open();
int device_close();
int mdio_read(void *user_acc, unsigned int mdio_addr, unsigned int reg_addr, unsigned int *data);
int mdio_write(void *user_acc, unsigned int mdio_addr, unsigned int reg_addr, unsigned int data);

#define PHY_ID 0
