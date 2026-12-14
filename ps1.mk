# The PS1 files of Cool Boarders 2 (US, SCUS-94358) again, byte for byte: make -f ps1.mk in Linux or WSL, or
# `make ps1` in Windows. Only for work on the decompilation: the PC game (Makefile) is built without it.
# Requires (Linux / WSL): binutils-mips-linux-gnu, python3 + splat64
# C needs third_party/gcc-2.7.2-psx (decompals/old-gcc) and third_party/maspsx

BASENAME  := scus_943.58
BUILD     := build
ELF       := $(BUILD)/$(BASENAME).elf
EXE       := $(BUILD)/SCUS_943.58

# Code overlays, all loaded at 0x8005AB68 (see tools/gen_overlay_configs.py)
OVERLAYS  := init mode_sel main_sel bdedit bp comb ending free hp omt sbc1 sbc2 tm vs

CROSS     ?= mips-linux-gnu-
AS        := $(CROSS)as
LD        := $(CROSS)ld
OBJCOPY   := $(CROSS)objcopy
PYTHON    ?= $(firstword $(wildcard $(HOME)/.venvs/cb2/bin/python) python3)

AS_FLAGS  := -EL -march=r3000 -mtune=r3000 -mabi=32 -no-pad-sections -G0 -Iinclude -Iasm

# PsyQ 3.7 era C toolchain: cpp -> cc1 (GCC 2.7.2) -> maspsx (ASPSX emulation) -> as
GCC_DIR   := third_party/gcc-2.7.2-psx
# Modern host cpp: the 1997 32-bit cpp can't stat files on /mnt/c (EOVERFLOW)
CPP       := cpp
CC1       := $(GCC_DIR)/cc1
MASPSX    := $(PYTHON) third_party/maspsx/maspsx.py --aspsx-version=2.56 --expand-div
CPP_FLAGS := -nostdinc -undef -Iinclude -Isrc -Dmips -D__GNUC__=2 -D__OPTIMIZE__ \
             -D_LANGUAGE_C -DLANGUAGE_C -DPSX
CC1_FLAGS := -quiet -O2 -G0 -mcpu=3000 -mgas -msoft-float -fno-builtin
LD_COMMON := -EL --no-check-sections -nostdlib --no-warn-rwx-segments

MAIN_S    := $(shell find asm -maxdepth 2 -name '*.s' -not -path 'asm/ovl/*' -not -path 'asm/nonmatchings/*' 2>/dev/null)
MAIN_C    := $(wildcard src/*.c)
MAIN_O    := $(patsubst %.s,$(BUILD)/%.o,$(MAIN_S)) $(patsubst %.c,$(BUILD)/%.o,$(MAIN_C))

OVL_BINS  := $(foreach o,$(OVERLAYS),$(BUILD)/ovl/$(shell echo $(o) | tr a-z A-Z).BIN)

.PHONY: all split split-main split-ovl check clean

all: check

split: split-main split-ovl

# splat looks for functions only in src/game.c itself, so its parts are put in for that moment
split-main:
	$(PYTHON) tools/game_parts.py join
	$(PYTHON) -m splat split $(BASENAME).yaml; r=$$?; $(PYTHON) tools/game_parts.py restore; exit $$r

split-ovl:
	$(PYTHON) tools/use_shared.py --off
	@for o in $(OVERLAYS); do $(PYTHON) -m splat split ovl/$$o.yaml || exit 1; done
	$(PYTHON) tools/use_shared.py

$(BUILD)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(AS_FLAGS) -o $@ $<

$(BUILD)/%.o: %.c $(wildcard include/*.h) $(wildcard src/ovl/*.h) $(wildcard src/game/*.c)
	@mkdir -p $(dir $@)
	$(CPP) $(CPP_FLAGS) $< | $(CC1) $(CC1_FLAGS) | $(MASPSX) | $(AS) $(AS_FLAGS) -o $@

# overlay C files also #include the shared functions (src/ovl/shared/*.c)
$(BUILD)/src/ovl/%.o: src/ovl/%.c $(wildcard include/*.h) $(wildcard src/ovl/*.h) $(wildcard src/ovl/shared/*.c) $(wildcard src/ovl/shared/*.inc)
	@mkdir -p $(dir $@)
	$(CPP) $(CPP_FLAGS) $< | $(CC1) $(CC1_FLAGS) | $(MASPSX) | $(AS) $(AS_FLAGS) -o $@

# Raw byte blobs extracted by splat (assets/*.bin) -> linkable objects
$(BUILD)/assets/%.o: assets/%.bin
	@mkdir -p $(dir $@)
	$(LD) -EL -r -b binary -o $@ $<

# ---- main executable ----
$(ELF): $(MAIN_O) $(BASENAME).ld
	$(LD) $(LD_COMMON) -T $(BASENAME).ld -T undefined_syms_auto.txt -T undefined_funcs_auto.txt \
		-Map $(BUILD)/$(BASENAME).map -o $@

$(EXE): $(ELF)
	$(OBJCOPY) -O binary $< $@

# ---- overlays ----
define OVERLAY_RULES
$(1)_S   := $$(shell find asm/ovl/$(1) -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null)
$(1)_B   := $$(wildcard assets/$(1)_*.bin)
$(1)_C   := $$(wildcard src/ovl/$(1).c)
$(1)_O   := $$(patsubst %.s,$(BUILD)/%.o,$$($(1)_S)) $$(patsubst %.bin,$(BUILD)/%.o,$$($(1)_B)) \
            $$(patsubst %.c,$(BUILD)/%.o,$$($(1)_C))
$(1)_UP  := $$(shell echo $(1) | tr a-z A-Z)

$(BUILD)/ovl/$(1).elf: $$($(1)_O) ovl/$(1).ld
	@mkdir -p $(BUILD)/ovl
	$(LD) $(LD_COMMON) -T ovl/$(1).ld -T ovl/$(1).undefined_syms_auto.txt \
		-T ovl/$(1).undefined_funcs_auto.txt -Map $(BUILD)/ovl/$(1).map -o $$@

$(BUILD)/ovl/$$($(1)_UP).BIN: $(BUILD)/ovl/$(1).elf
	$(OBJCOPY) -O binary $$< $$@
endef
$(foreach o,$(OVERLAYS),$(eval $(call OVERLAY_RULES,$(o))))

check: $(EXE) $(OVL_BINS)
	@sha1sum -c $(BASENAME).sha1 ovl/overlays.sha1

clean:
	rm -rf $(EXE) $(ELF) $(BUILD)/$(BASENAME).map $(BUILD)/ovl $(BUILD)/asm $(BUILD)/src $(BUILD)/assets
