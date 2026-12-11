# Copyright (C) 2026 JCV
# SPDX-License-Identifier: GPL-3.0-or-later
###############################################################################
# CDFJ example: 6507 code compiled with cc2600, ARM code compiled with gcc,
# assembled into a 32KB CDFJ cartridge with dasm.
#
#   make            builds build/game.bin
#   make clean
#
# Build order:
#   1. cc2600  game.c   -> build/game.a + build/game_cdfj_layout.h
#   2. gcc     arm/*.c  -> build/arm.bin  (uses the layout header)
#   3. dasm    game.a   -> build/game.bin (includes cdfj_driver.bin + arm.bin)
###############################################################################

PROJECT   = game
CC2600   ?= ../../target/release/cc2600
DASM     ?= dasm
HEADERS  ?= ../../headers
TOOLCHAIN?= arm-none-eabi

ARMCC     = $(TOOLCHAIN)-gcc
OBJCOPY   = $(TOOLCHAIN)-objcopy
SIZE      = $(TOOLCHAIN)-size

BUILD     = build
ARMDIR    = arm
LDSCRIPT  = $(ARMDIR)/custom/custom.boot.lds

CFLAGS    = -mcpu=arm7tdmi -mthumb -Os -Wall -ffunction-sections \
            -fno-tree-loop-distribute-patterns -I. -I$(ARMDIR) -I$(BUILD)
LDFLAGS   = -T $(LDSCRIPT) -nostartfiles -Wl,--gc-sections,--build-id=none,-Map=$(BUILD)/arm.map

ARM_SRC   = $(ARMDIR)/custom/custom.S $(ARMDIR)/main.c

all: $(BUILD)/$(PROJECT).bin

$(BUILD):
	mkdir -p $(BUILD)

# Step 1: 6507 code (also generates the display data layout for the ARM)
$(BUILD)/$(PROJECT).a $(BUILD)/$(PROJECT)_cdfj_layout.h: $(PROJECT).c shared.h | $(BUILD)
	$(CC2600) -I$(HEADERS) -S -o $(BUILD)/$(PROJECT).a $(PROJECT).c

# Step 2: ARM code
$(BUILD)/arm.elf: $(ARM_SRC) $(ARMDIR)/defines_cdfj.h shared.h $(BUILD)/$(PROJECT)_cdfj_layout.h
	$(ARMCC) $(CFLAGS) $(ARM_SRC) $(LDFLAGS) -o $@

$(BUILD)/arm.bin: $(BUILD)/arm.elf
	$(OBJCOPY) -O binary -S $< $@
	$(SIZE) $<

# Step 3: cartridge
$(BUILD)/$(PROJECT).bin: $(BUILD)/$(PROJECT).a $(BUILD)/arm.bin cdfj_driver.bin
	$(DASM) $(BUILD)/$(PROJECT).a -f3 -o$@ -l$(BUILD)/$(PROJECT).lst -s$(BUILD)/$(PROJECT).sym
	@ls -l $@

clean:
	rm -rf $(BUILD)

.PHONY: all clean
