ADD_CFLAGS ?=

IS_CLUSTER ?= NO
USE_ONLY_IM ?= NO
USE_ONLY_EM ?= NO

USE_FIRMWARE ?= NO
ALLOC_VECTORS ?= NO

RESET_ENTRY ?= NO
START_ENTRY ?= NO

DEF_FLAGS :=
ENTRY_POINT :=

ifeq ($(IS_CLUSTER),y)
DEF_FLAGS += -DIS_CLUSTER
NAME_PTR := cluster
ifeq ($(RESET_ENTRY),y)
DEF_FLAGS += -DRESET_ENTRY
ENTRY_POINT := --entry=_reset
else ifeq ($(START_ENTRY),y)
DEF_FLAGS += -DSTART_ENTRY
ENTRY_POINT := --entry=_start
ifeq ($(ALLOC_VECTORS),y)
DEF_FLAGS += -DALLOC_VECTORS
endif
endif
else
NAME_PTR := central
ifeq ($(USE_FIRMWARE),y)
DEF_FLAGS += -DUSE_FIRMWARE
ifeq ($(START_ENTRY),y)
DEF_FLAGS += -DSTART_ENTRY
ENTRY_POINT := --entry=_start
endif
else
ifeq ($(RESET_ENTRY),y)
DEF_FLAGS += -DRESET_ENTRY
ENTRY_POINT := --entry=_reset
else ifeq ($(START_ENTRY),y)
DEF_FLAGS += -DSTART_ENTRY
ENTRY_POINT := --entry=_start
ifeq ($(ALLOC_VECTORS),y)
DEF_FLAGS += -DALLOC_VECTORS
endif
endif
endif
endif

ifeq ($(USE_ONLY_IM),y)
DEF_FLAGS += -DUSE_ONLY_IM
else ifeq ($(USE_ONLY_EM),y)
DEF_FLAGS += -DUSE_ONLY_EM
endif

ARM_GCC := $(CROSS_COMPILE)gcc

ifndef ARM_CFLAGS
override ARM_CFLAGS :=-mcpu=cortex-a5 -mfpu=vfpv4-d16 -mfloat-abi=hard -marm
override ARM_CFLAGS += $(ENTRY_POINT) -std=gnu99 -O2 -nostartfiles -Wl,--wrap=exit -Wl,--wrap=main
override ARM_CFLAGS += -static -Wl,--omagic -Wl,--gc-sections -Wl,-Map,$(NAME_PTR)_arm_part.map
endif

override ARM_CFLAGS += $(ADD_CFLAGS)

ARM_DISASM := $(CROSS_COMPILE)objdump -D

ARM_LIB_PATH = $(BOARD_PATH)/lib
ARM_INC_PATH = $(BOARD_PATH)/include
ARM_LDS_PATH = $(BOARD_PATH)

SRC_FILES := simple.c

.PHONY: all
all: arm_part.elf

arm_part.elf: arm_skeleton.lds $(SRC_FILES) $(ARM_INC_PATH)/nm6408load_arm.h
	$(ARM_GCC) $(ARM_CFLAGS) -T$(<) -I $(ARM_INC_PATH) $(SRC_FILES) -o $(@) -L $(ARM_LIB_PATH) \
	-Wl,--whole-archive -lnm6408load_arm -larm_io -Wl,--no-whole-archive
	mv $(<) $(NAME_PTR)_arm_skeleton.lds
	mv $(@) $(NAME_PTR)_arm_part.elf

arm_skeleton.lds: $(ARM_LDS_PATH)/arm_template.x
	$(ARM_GCC) -E -P -o $(@) -x c-header $(<) $(DEF_FLAGS)

.PHONY: clean
clean:
	rm -f *.elf *.map *.dmp *.lds

