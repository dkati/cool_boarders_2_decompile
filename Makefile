# Cool Boarders 2 (US, SCUS-94358) decompilation build
# Requires (Linux / WSL): binutils-mips-linux-gnu, python3 + splat64

BASENAME  := scus_943.58
TARGET    := disc/SCUS_943.58
BUILD     := build
ELF       := $(BUILD)/$(BASENAME).elf
EXE       := $(BUILD)/SCUS_943.58

CROSS     ?= mips-linux-gnu-
AS        := $(CROSS)as
LD        := $(CROSS)ld
OBJCOPY   := $(CROSS)objcopy
PYTHON    ?= python3

AS_FLAGS  := -EL -march=r3000 -mtune=r3000 -mabi=32 -no-pad-sections -G0 -Iinclude -Iasm
LD_FLAGS  := -EL --no-check-sections -nostdlib --no-warn-rwx-segments \
             -T $(BASENAME).ld -T undefined_syms_auto.txt -T undefined_funcs_auto.txt \
             -Map $(BUILD)/$(BASENAME).map

S_FILES   := $(shell find asm -name '*.s' -not -path '*nonmatchings*')
O_FILES   := $(patsubst %.s,$(BUILD)/%.o,$(S_FILES))

.PHONY: all split check clean

all: check

split:
	$(PYTHON) -m splat split $(BASENAME).yaml

$(BUILD)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(AS_FLAGS) -o $@ $<

$(ELF): $(O_FILES) $(BASENAME).ld
	$(LD) $(LD_FLAGS) -o $@

$(EXE): $(ELF)
	$(OBJCOPY) -O binary $< $@

check: $(EXE)
	@sha1sum -c $(BASENAME).sha1

clean:
	rm -rf $(BUILD)
