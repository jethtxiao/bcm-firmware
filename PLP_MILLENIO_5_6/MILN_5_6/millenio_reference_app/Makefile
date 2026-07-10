#
# $Id$
# $Copyright: (c) 2020 Broadcom.
# Broadcom Proprietary and Confidential. All rights reserved.$

# which compiler
CC = gcc
# Define EPDM_HOME based on your EPDM installation directory
EPDM_HOME =
# Use FTDI_HOME variable to provide path to D2XX driver library for FTDI devices if
# an FTDI device will be used for MDIO read/write operations.
FTDI_HOME =

ADD_FLAGS = -g -Wall -Werror -Wno-uninitialized -Wno-unused-function -L. -ldl -lrt -lpthread -Wl,-whole-archive ./../build/libphymodepil.a $(EPDM_HOME)/libepdm.a  -Wl,-no-whole-archive -lm -DPLP_MILLENIO_SUPPORT -DPLP_EPDM_MILLENIO 
ADD_FLAGS += -DSERDES_API_FLOATING_POINT
GIT_VERSION ?= $(shell v=$$(git rev-parse --short HEAD 2>/dev/null || echo unknown); \
	test -z "$$(git status --porcelain 2>/dev/null)" || v="$${v}-dirty"; echo "$$v")
ADD_FLAGS += -DAPP_GIT_VERSION=\"$(GIT_VERSION)\"
ifneq ($(FTDI_HOME), )
ADD_FLAGS += -DUSE_FTDI
ADD_FLAGS += -L. $(FTDI_HOME)/libftd2xx.a
ADD_FLAGS += -I$(FTDI_HOME)
endif

INCLUDE_C_FILE= millenio_common.c

EPDM_INCLUDE=$(EPDM_HOME)

BIN = ./bin

all: output

output:
	mkdir -p $(BIN)
	$(CC) millenio_reference_app_broadcast_init.c $(INCLUDE_C_FILE) -I $(EPDM_INCLUDE) -o $(BIN)/millenio_reference_app_broadcast_init $(ADD_FLAGS)
	$(CC) millenio_reference_app_eeprom_init.c $(INCLUDE_C_FILE) -I $(EPDM_INCLUDE) -o $(BIN)/millenio_reference_app_eeprom_init $(ADD_FLAGS)
	$(CC) millenio_reference_app_kp4_to_kr4_fec.c $(INCLUDE_C_FILE) -I $(EPDM_INCLUDE) -o $(BIN)/millenio_reference_app_kp4_to_kr4_fec $(ADD_FLAGS)
	$(CC) millenio_reference_app_81724_avs.c $(INCLUDE_C_FILE) -I $(EPDM_INCLUDE) -o $(BIN)/millenio_reference_app_81724_avs $(ADD_FLAGS)
	$(CC) millenio_reference_app_interrupts.c $(INCLUDE_C_FILE) -I $(EPDM_INCLUDE) -o $(BIN)/millenio_reference_app_interrupts $(ADD_FLAGS)
	$(CC) millenio_reference_app_40G_AN_Line_side.c $(INCLUDE_C_FILE) -I $(EPDM_INCLUDE) -o $(BIN)/millenio_reference_app_40G_AN_Line_side $(ADD_FLAGS)
	$(CC) millenio_reference_app_synce.c $(INCLUDE_C_FILE) -I $(EPDM_INCLUDE) -o $(BIN)/millenio_reference_app_synce $(ADD_FLAGS)
	$(CC) millenio_reference_app_81724_forward_loopback.c $(INCLUDE_C_FILE) -I $(EPDM_INCLUDE) -o $(BIN)/millenio_reference_app_81724_forward_loopback $(ADD_FLAGS)
	
clean:
	rm -f $(BIN)/*
