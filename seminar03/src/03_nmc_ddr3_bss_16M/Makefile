BOARD ?= nm_card

CXX :=$(HOST_CROSS_COMPILE)g++
CC := $(HOST_CROSS_COMPILE)gcc

ifneq ($(HOST_CROSS_COMPILE), )
HOST_SYSROOT ?= $(shell $(CXX) -print-sysroot)
ifneq ($(HOST_SYSROOT), )
CXX += --sysroot=$(HOST_SYSROOT)
CC += --sysroot=$(HOST_SYSROOT)
endif
endif

ifndef ARM_CROSS_COMPILE
override ARM_CROSS_COMPILE := arm-nm6408-eabihf-
endif

USER_ARM_CFLAGS ?=

ifndef NMC_CROSS_COMPILE
override NMC_CROSS_COMPILE := nmc-
endif

USER_NMC_CFLAGS ?=

ifeq ($(BOARD),mc12705)
DEF_FLAG := -DMC12705
BOARD_PATH := $(shell echo ${MC12705})
LIB_NAME := mc12705load
else ifeq ($(BOARD),nm_card)
DEF_FLAG := -DNM_CARD
BOARD_PATH := $(shell echo ${NM_CARD})
LIB_NAME := nm_card_load
else ifeq ($(BOARD),nm_mezzo)
DEF_FLAG := -DNM_MEZZO
BOARD_PATH := $(shell echo ${NM_MEZZO})
LIB_NAME := nm_mezzo_load
else ifeq ($(BOARD),nm_quad)
DEF_FLAG := -DNM_QUAD
BOARD_PATH := $(shell echo ${NM_QUAD})
LIB_NAME := nm_quad_load
else ifeq ($(BOARD),NeuroMezzanine)
DEF_FLAG := -DNEURO_MEZZANINE
BOARD_PATH := $(shell echo ${NEURO_MEZZANINE})
LIB_NAME := neuro_mezzanine_load
else
$(error Unknown board!)
endif

ifneq ($(BOARD_PATH), )
LIB_PATH = $(BOARD_PATH)/lib
INC_PATH = $(BOARD_PATH)/include
else
LIB_PATH = ../../board-$(BOARD)/lib
INC_PATH = ../../board-$(BOARD)/include
endif

PROG = nmc_runner
PROG_SRC = nmc_runner.c

.PHONY: all clean

all: $(PROG)
	$(MAKE) CROSS_COMPILE=$(NMC_CROSS_COMPILE) NMC_CFLAGS=$(USER_NMC_CFLAGS) BOARD=$(BOARD) BOARD_PATH=$(BOARD_PATH) \
	USE_ONLY_EM=n NMC_INDEX=0 -C ./nmc
	$(MAKE) CROSS_COMPILE=$(NMC_CROSS_COMPILE) NMC_CFLAGS=$(USER_NMC_CFLAGS) BOARD=$(BOARD) BOARD_PATH=$(BOARD_PATH) \
	USE_ONLY_EM=n NMC_INDEX=1 -C ./nmc
	$(MAKE) CROSS_COMPILE=$(NMC_CROSS_COMPILE) NMC_CFLAGS=$(USER_NMC_CFLAGS) BOARD=$(BOARD) BOARD_PATH=$(BOARD_PATH) \
	USE_ONLY_EM=n NMC_INDEX=2 -C ./nmc
	$(MAKE) CROSS_COMPILE=$(NMC_CROSS_COMPILE) NMC_CFLAGS=$(USER_NMC_CFLAGS) BOARD=$(BOARD) BOARD_PATH=$(BOARD_PATH) \
	USE_ONLY_EM=n NMC_INDEX=3 -C ./nmc

$(PROG): $(PROG_SRC)
	$(CC) -pthread $^ $(DEF_FLAG) -I$(INC_PATH) -o$@ -Wl,-rpath=$(LIB_PATH) -L$(LIB_PATH) -l$(LIB_NAME) -lio_host -lstdc++

clean:
	rm -f $(PROG)
	$(MAKE) CROSS_COMPILE=$(NMC_CROSS_COMPILE) BOARD=$(BOARD) BOARD_PATH=$(BOARD_PATH) -C ./nmc clean

