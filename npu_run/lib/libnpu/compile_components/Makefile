# Author: piaoqy@BMTI
# Date: 2023.07.11

# IMPORTANT NOTICE
#	When you are compile in Windows, we recommend(or must) you to use GitBash to avoid path slash problems(`/` and `\\`).

# Compile mode. `debug` or `release`.
COMPILE_MODE := release
# Strip symbol in linking. `yes` or `no`.
DO_STRIP_SYMBOL := yes

BCC_VERSION := 2.2.3
OPTIMIZE_LEVEL := O2
DO_FLOAT_STORE := yes


# TODO: Check target name
TARGET := npu_run
# TODO: Check BCC path, gcc-x.x.x.exe version
ifeq ($(BCC_VERSION), 2.1.2)
SPARC_ELF_INST_DIR := D:/piaoqy/Sparc/BCC_Compilers/bcc-2.1.2-gcc
GCC_VERSION := 7.5.0
endif
ifeq ($(BCC_VERSION), 2.2.3)
SPARC_ELF_INST_DIR := D:/piaoqy/Sparc/BCC_Compilers/bcc-2.2.3-gcc
GCC_VERSION := 10.2.0
endif

# Compiler
CPP     := $(SPARC_ELF_INST_DIR)/bin/sparc-gaisler-elf-g++.exe
CC      := $(SPARC_ELF_INST_DIR)/bin/sparc-gaisler-elf-gcc-$(GCC_VERSION).exe
LD      := $(SPARC_ELF_INST_DIR)/bin/sparc-gaisler-elf-ld.exe
OBJDUMP := $(SPARC_ELF_INST_DIR)/bin/sparc-gaisler-elf-objdump.exe
OBJCOPY := $(SPARC_ELF_INST_DIR)/bin/sparc-gaisler-elf-objcopy.exe
AR      := $(SPARC_ELF_INST_DIR)/bin/sparc-gaisler-elf-ar.exe
READELF := $(SPARC_ELF_INST_DIR)/bin/sparc-gaisler-elf-readelf.exe
SIZE    := $(SPARC_ELF_INST_DIR)/bin/sparc-gaisler-elf-size.exe

# Current dir
TOP_DIR := $(CURDIR)
# Build path
BUILD_PATH := $(TOP_DIR)/build/$(COMPILE_MODE)


# Dependencies
LIB_PATH := $(TOP_DIR)/lib
LIB_BM3883YARAB_PATH := $(LIB_PATH)/libbm3883yarab
LIB_NPU_PATH := $(LIB_PATH)/libnpu


# Source file paths
SRC_PATH := $(TOP_DIR)/src

SUB_DIRS := $(shell find $(SRC_PATH) -maxdepth 9 -type d)
# $(info "SUB_DIRS: $(SUB_DIRS)")

# S source files
S_SRC := $(foreach dir, $(SUB_DIRS), $(wildcard $(dir)/*.S))
# $(info "S_SRC: $(S_SRC)")
S_OBJ := $(patsubst %.S, %.o, $(S_SRC))
# # S source files without directory
# S_SRC_WITHOUT_DIR := $(notdir $(S_SRC))
# S object files without directory
S_OBJ_WITHOUT_DIR := $(notdir $(S_OBJ))

# C source files
C_SRC := $(foreach dir, $(SUB_DIRS), $(wildcard $(dir)/*.c))
# $(info "C_SRC: $(C_SRC)")
C_OBJ := $(patsubst %.c, %.o, $(C_SRC))
# # C source files without directory
# C_SRC_WITHOUT_DIR := $(notdir $(C_SRC))
# C object files without directory
C_OBJ_WITHOUT_DIR := $(notdir $(C_OBJ))

# All object files
OBJ_WITHOUT_DIR := $(S_OBJ_WITHOUT_DIR) $(C_OBJ_WITHOUT_DIR)
# $(info "OBJ_WITHOUT_DIR: $(OBJ_WITHOUT_DIR)")
OBJ_WITH_BUILD_DIR := $(addprefix $(BUILD_PATH)/, $(OBJ_WITHOUT_DIR))
# $(info "OBJ_WITH_BUILD_DIR: $(OBJ_WITH_BUILD_DIR)")


# Includes
INC_PATH := $(TOP_DIR)/include
LWIP_INC_PATH := $(LIB_BM3883YARAB_PATH)/include/lwip

INCS := -I$(SPARC_ELF_INST_DIR)/sparc-gaisler-elf/include
INCS += -I$(SPARC_ELF_INST_DIR)/lib/gcc/sparc-gaisler-elf/$(GCC_VERSION)/include
INCS += -I$(INC_PATH)
INCS += -I$(LIB_BM3883YARAB_PATH)/include
INCS += -I$(LWIP_INC_PATH)
INCS += -I$(LIB_NPU_PATH)/include


# CFLAGS
# 	Add INCS to CFLAGS
CFLAGS := $(INCS)
ifeq ($(OPTIMIZE_LEVEL), O0)
CFLAGS += -O0
endif
ifeq ($(OPTIMIZE_LEVEL), O1)
CFLAGS += -O1
endif
ifeq ($(OPTIMIZE_LEVEL), O2)
CFLAGS += -O2
endif
ifeq ($(COMPILE_MODE), debug)
CFLAGS += -g3 -ggdb -gdwarf-2 -fno-omit-frame-pointer
endif
ifeq ($(COMPILE_MODE), release)
CFLAGS += -pipe
endif
ifeq ($(DO_FLOAT_STORE), yes)
CFLAGS += -ffloat-store
endif
CFLAGS += -Wall -Wextra
# 	-Wa: Pass comma-separated <options> on to the assembler.
CFLAGS += -Wa,-Aleon
# 	-mcpu=leon3: Generate SPARC V8 code. Includes support for the casa instruction.
ifeq ($(BCC_VERSION), 2.1.2)
CFLAGS += -mcpu=leon3
endif
ifeq ($(BCC_VERSION), 2.2.3)
CFLAGS += -mcpu=leon5
endif
# # 	-qbsp: Board support package. If option -qbsp= is not given explicitly, then -qbsp=leon3 is implied.
# CFLAGS += -qbsp=leon5

# Libs
LIBS := -L$(LIB_NPU_PATH) -lnpu -L$(LIB_BM3883YARAB_PATH) -lbm3883yarab
LIBS += -L$(SPARC_ELF_INST_DIR)/sparc-gaisler-elf/lib -lm -lc
LIBS += -L$(LIB_BM3883YARAB_PATH) -lbm3883yarab
LIBS += -L$(SPARC_ELF_INST_DIR)/lib/gcc/sparc-gaisler-elf/$(GCC_VERSION) -lgcc


# LDFLAGS
# 	-s: Strip all symbols
LDFLAGS := -T ./bm_8core.ld
ifeq ($(DO_STRIP_SYMBOL), yes)
LDFLAGS += -s
endif


# Build
all: clean mkbuilddir $(TARGET) clean_temp

$(TARGET): $(OBJ_WITH_BUILD_DIR)
	$(LD) $^ $(LIBS) -o $(BUILD_PATH)/$@ $(LDFLAGS) 
	$(SIZE) $(BUILD_PATH)/$@

	$(OBJCOPY) -O binary $(BUILD_PATH)/$@ $(BUILD_PATH)/$@.bin
ifeq ($(DO_STRIP_SYMBOL), yes)
	$(READELF) -a -W $(BUILD_PATH)/$@ > $(BUILD_PATH)/$@.readelf
else
	$(READELF) -a $(BUILD_PATH)/$@ > $(BUILD_PATH)/$@.readelf
endif
	$(OBJDUMP) -D $(BUILD_PATH)/$@ > $(BUILD_PATH)/$@.asm
	$(OBJDUMP) -S -l $(BUILD_PATH)/$@ > $(BUILD_PATH)/$@_src.asm

$(OBJ_WITH_BUILD_DIR): $(S_OBJ) $(C_OBJ)

$(S_OBJ):%.o : %.S
	$(CC) -c $< -o $(BUILD_PATH)/$(notdir $@) $(CFLAGS)

$(C_OBJ):%.o : %.c
	$(CC) -c $< -o $(BUILD_PATH)/$(notdir $@) $(CFLAGS)


.PHONY: clean

clean:
	-rm -r $(BUILD_PATH)

mkbuilddir:
	-mkdir -p $(BUILD_PATH)

clean_temp:
	-rm $(OBJ_WITH_BUILD_DIR)
