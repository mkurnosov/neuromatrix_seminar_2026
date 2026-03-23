BOARD_PATH ?= $(shell echo ${MC12705})
BOARD ?= mc12705

ifndef CROSS_COMPILE
override CROSS_COMPILE := nmc-
endif

ADD_CFLAGS ?=

USE_ONLY_IM ?= NO
USE_ONLY_EM ?= NO

RESET_ENTRY ?= NO
NMC_INDEX ?= NO

DEF_FLAGS :=

ifneq ($(USE_ONLY_EM), y)
ifeq ($(RESET_ENTRY), y)
DEF_FLAGS += -DRESET_ENTRY
ENTRY_POINT := --entry=reset
endif
endif

ifeq ($(USE_ONLY_IM), y)
DEF_FLAGS += -DUSE_ONLY_IM
else ifeq ($(USE_ONLY_EM),y)
DEF_FLAGS += -DUSE_ONLY_EM
endif

ENTRY_POINT ?= --entry=start
NAME_PTR :=nmc

ifneq ($(USE_ONLY_IM), y)
ifeq ($(NMC_INDEX), 0)
NAME_PTR := nmc0
DEF_FLAGS += -DNMC_INDEX=0
else ifeq ($(NMC_INDEX), 1)
NAME_PTR := nmc1
DEF_FLAGS += -DNMC_INDEX=1
else ifeq ($(NMC_INDEX), 2)
NAME_PTR := nmc2
DEF_FLAGS += -DNMC_INDEX=2
else ifeq ($(NMC_INDEX), 3)
NAME_PTR := nmc3
DEF_FLAGS += -DNMC_INDEX=3
endif
endif

NMC_GCC := $(CROSS_COMPILE)gcc

NMC_CFLAGS := -mgas -Xassembler -nmc4 $(ENTRY_POINT) -nostartfiles -Wl,--wrap=_exit -Wl,--wrap=__main
NMC_CFLAGS += -O2 -std=gnu99 -static -Wl,--omagic -Wl,--gc-sections -Wl,-Map,$(NAME_PTR)_part.map

ifneq ($(BOARD_PATH), )
NMC_LIB_PATH = $(BOARD_PATH)/lib
NMC_INC_PATH = $(BOARD_PATH)/include
NMC_LDS_PATH = $(BOARD_PATH)
else
NMC_LIB_PATH = ../../../board-$(BOARD)/lib
NMC_INC_PATH = ../../../board-$(BOARD)/include
NMC_LDS_PATH = ../../../board-$(BOARD)
endif

NMPP_HOME = /opt/nmc-devkit/share/nmpp
NMPP_CFLAGS = -mnmc4-float -D__NM6408__
NMPP_LIBS = -lnmpp-nm6408 -lnm6408int_nmc -lprintx-nmc4
NMPP_LIBDIRS = -L$(NMPP_HOME)/lib -L$(NMC_DEVKIT)/lib
NMPP_INCDIRS = -I$(NMPP_HOME)/include  -I$(NMPP_HOME)/test/include  -I$(NMC_DEVKIT)/include 

SRC_FILES := nmc_kernel.c

.PHONY: all
all: nmc_x_part.abs

nmc_x_part.abs: nmc_x_skeleton.lds $(SRC_FILES) $(NMC_INC_PATH)/nm6408load_nmc.h
	$(NMC_GCC) $(NMC_CFLAGS) $(NMPP_CFLAGS) $(NMPP_INCDIRS) -T$(<) -I $(NMC_INC_PATH) $(SRC_FILES) -o $(@) $(NMPP_LIBDIRS) -L $(NMC_LIB_PATH) $(NMPP_LIBS) -Wl,--whole-archive -lnm6408load_nmc -lnmc_io -Wl,--no-whole-archive
	mv $(<) $(NAME_PTR)_skeleton.lds
	mv $(@) $(NAME_PTR)_part.abs

nmc_x_skeleton.lds: nmc_template.x
	$(NMC_GCC) -E -P -o $(@) -x c-header $(<) $(DEF_FLAGS)

.PHONY: clean
clean:
	rm -f *.abs *.map *.dmp *.lds

