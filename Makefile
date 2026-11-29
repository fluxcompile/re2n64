# Resident Evil 2 (N64) decomp. Run from Linux.
#
#   make extract              decompress the Table0 blocks to build/blocks/ (the other targets run it)
#   make check                compare src/block0/*.c with the original block 0
#   make check BLOCK=10       compare src/block10/*.c with Table0 block 10
#   make check FILES=src/block0/em_sub.c
#   make check-all            every src/block<N>/
#   make update-symbols       check-all, and add the addresses it derives to the symbol files
#   make progress [SORT=1]    matched functions and bytes per block
#   make link                 link every block from its matching C, and compare
#   make rom / make verify    build the ROM from the source and re2.z64 (the data files are cut
#                             from it), check its SHA1

PYTHON  := python3
AS      := mips-linux-gnu-as
LD      := mips-linux-gnu-ld
OBJCOPY := mips-linux-gnu-objcopy

ROM_ORIG  := re2.z64
ROM       := build/residentevilii.z64
ELF       := build/residentevilii.elf
LD_SCRIPT := config/residentevilii.ld
EXPECTED_HASH := 62ec19bead748c12d38f6c5a7ab0831edbd3d44b

ASFLAGS := -march=vr4300 -mabi=32 -I include

BLOCK ?= 0
FILES ?=

# Table0 blocks with code (5, 7 and 8 are empty)
CODE_BLOCKS := 0 1 2 3 4 6 9 $(shell seq 10 37)

# a failed rule leaves no half-made target for the next make to take as up to date
.DELETE_ON_ERROR:

.PHONY: all extract check check-all update-symbols progress link rom verify clean

all: check

# ----------------------------------------------------------------------------
# Matching (tools/decomp/check_match.py: SN64 cc1, then a byte compare with the block)

build/blocks/block0.bin: $(ROM_ORIG)
	$(PYTHON) tools/extract/extract_blocks.py $(ROM_ORIG) --all

extract: build/blocks/block0.bin

check: build/blocks/block0.bin
	$(PYTHON) tools/decomp/check_match.py --block $(BLOCK) $(FILES)

check-all: build/blocks/block0.bin
	$(PYTHON) tools/decomp/check_match.py --all

update-symbols: build/blocks/block0.bin
	$(PYTHON) tools/decomp/check_match.py --all --update-symbols

progress: build/blocks/block0.bin
	$(PYTHON) tools/decomp/progress.py $(if $(SORT),--sort)

# every block linked from its C and compared with the original (tools/build/link_block.py)
link: build/blocks/block0.bin
	$(PYTHON) tools/build/link_block.py --all

# ----------------------------------------------------------------------------
# Code blocks: each linked from its C by tools/build/link_block.py, then compressed with zlib 1.0.4
# (tools/build/compress_blocks.py) and padded to an even size, as blocks are stored in the ROM.

zlib_name = $(if $(filter 0,$(1)),block0_zlib,block$(shell printf %02d $(1))_zlib)

define CODE_BLOCK
# the block linked from its C; tools/build/link_block.py also checks it against the original
# and its compressed bytes against the ROM
build/blocks-built/block$(1).bin: $(if $(filter 0,$(1)),,build/blocks-built/block0.bin) $$(wildcard src/block$(1)/*.c src/block$(1)/*/*.c include/*/*.h config/symbol_addrs*.txt config/block$(1).yaml) tools/build/link_block.py build/blocks/block0.bin
	$$(PYTHON) tools/build/link_block.py $(1)

build/block$(1)/block$(1)_c_zlib.bin: build/blocks-placed/block$(1).bin
	@mkdir -p $$(dir $$@)
	$$(PYTHON) tools/build/compress_blocks.py $$< $$@
	@if [ $$$$(($$$$(stat -c %s $$@) % 2)) = 1 ]; then head -c 1 /dev/zero >> $$@; fi

build/assets/$(call zlib_name,$(1)).o: build/block$(1)/block$(1)_c_zlib.bin
	@mkdir -p $$(dir $$@)
	$$(LD) -r -b binary -o $$@ $$<
endef

$(foreach b,$(CODE_BLOCKS),$(eval $(call CODE_BLOCK,$(b))))

# ----------------------------------------------------------------------------
# ROM: the objects the linker script names: every code block built from its C (build/blocks-built/),
# compressed, blocks 38-65 from their slot-1 links (below), the boot program from src/boot/,
# lib/ultralib/ and asm/boot/, and the game data cut from the ROM (assets/). The undefined_*_auto_rom
# files give the addresses the boot program uses outside itself.

ROM_OBJS := $(sort $(shell grep -o 'build/[^ ()]*\.o' $(LD_SCRIPT)))
ROM_UNDEF := config/undefined_syms_auto_rom.txt config/undefined_funcs_auto_rom.txt

# The blocks as they load (tools/build/place_blocks.py): each overlay region starts where the one
# before it ends. A matching build is the original map, the built blocks as they are; with
# LINK_NONMATCHING set, the regions follow the blocks' sizes and every block is linked again.
PLACED := build/blocks-placed/.stamp

$(PLACED): $(foreach b,$(CODE_BLOCKS),build/blocks-built/block$(b).bin) tools/build/place_blocks.py
	$(PYTHON) tools/build/place_blocks.py
	@touch $@

build/blocks-placed/%.bin: $(PLACED)
	@test -f $@

# Blocks 38-65 are enemy blocks 10-37 again for the second enemy slot, stored as the bytes
# that differ. tools/build/link_block.py links each enemy block a second time there and writes its
# patch beside it (build/blocks-built/block<N+28>.bin, checked against the ROM's); they go
# in back to back, as the ROM stores them.
build/blocks-built/blocks38_65.bin: $(PLACED)
	$(PYTHON) tools/build/link_block.py --out build/blocks-placed --pack-slot1 $@

build/assets/blocks38_65.o: build/blocks-built/blocks38_65.bin
	@mkdir -p $(dir $@)
	$(LD) -r -b binary -o $@ $<

# the ROM's data files, cut from the ROM by its config's bin segments when one is missing
assets/%.bin: | $(ROM_ORIG)
	$(PYTHON) tools/extract/extract_blocks.py $(ROM_ORIG) --assets

build/assets/%.o: assets/%.bin
	@mkdir -p $(dir $@)
	$(LD) -r -b binary -o $@ $<

build/asm/%.o: asm/%.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

# The boot program (config/residentevilii.ld's .boot): libultra 2.0I libgultra_rom from the vendored
# ultralib source (lib/ultralib/), built as ultralib builds it (makefiles/gcc.mk) with KMC GCC 2.7.2
# and binutils 2.6 (decompals/mips-gcc-2.7.2, decompals/mips-binutils-2.6), and the game's own boot
# code (src/boot/) with SN64 GCC 2.8.1 (tools/build/boot_cc.py). Each ultralib file is compiled
# from its own directory, as ultralib does: the asserts keep __FILE__ ("pirawread.c").
KMC_GCC_DIR      ?= $(HOME)/toolchains/gcc-2.7.2
KMC_BINUTILS_DIR ?= $(HOME)/toolchains/binutils-2.6
UL_DIR    := lib/ultralib
UL_ENV    := COMPILER_PATH=$(KMC_GCC_DIR):$(KMC_BINUTILS_DIR) VR4300MUL=ON
UL_CPP    := -D_MIPS_SZLONG=32 -D__USE_ISOC99 -DF3DEX_GBI -DBUILD_VERSION=VERSION_I \
             -DBUILD_VERSION_STRING=\"2.0I\" -D_FINALROM
UL_INC     = -I . -I $(CURDIR)/$(UL_DIR)/include -I $(CURDIR)/$(UL_DIR)/include/compiler/gcc \
             -I $(CURDIR)/$(UL_DIR)/include/PR
UL_CFLAGS := -w -nostdinc -c -G 0 -mgp32 -mfp32 -D_LANGUAGE_C -funsigned-char -mips3 -O3
UL_ASFLAGS := -w -nostdinc -c -G 0 -mgp32 -mfp32 -DMIPSEB -D_LANGUAGE_ASSEMBLY -D_MIPS_SIM=1 -D_ULTRA64 \
             -mips3 -P
# modern ld wants the o32 flag (ultralib's tools/set_o32abi_bit.py); .mdebug isn't linked
UL_FINISH  = printf '\020' | dd of=$@ bs=1 seek=38 count=1 conv=notrunc status=none && \
             $(OBJCOPY) --remove-section .mdebug $@

build/$(UL_DIR)/%.o: $(UL_DIR)/%.c
	@mkdir -p $(dir $@)
	cd $(<D) && $(UL_ENV) $(KMC_GCC_DIR)/gcc $(UL_CFLAGS) $(UL_CPP) $(<F) $(UL_INC) -o $(CURDIR)/$@
	$(UL_FINISH)

build/$(UL_DIR)/%.o: $(UL_DIR)/%.s
	@mkdir -p $(dir $@)
	cd $(<D) && $(UL_ENV) $(KMC_GCC_DIR)/gcc -x assembler-with-cpp $(UL_ASFLAGS) $(UL_CPP) $(<F) $(UL_INC) -o $(CURDIR)/$@
	$(UL_FINISH)

build/src/boot/%.o: src/boot/%.c $(wildcard src/boot/*.h src/boot/*/*.h) tools/build/boot_cc.py tools/decomp/check_match.py
	$(PYTHON) tools/build/boot_cc.py $< $@

# The boot program's Table0 (the ROM's block table): its words are symbols, set from the built
# blocks (tools/build/table0.py) and the block positions in this link.
TABLE0 := build/symbols/table0.ld
$(TABLE0): tools/build/table0.py $(PLACED) $(foreach b,$(CODE_BLOCKS),build/block$(b)/block$(b)_c_zlib.bin) build/blocks-built/blocks38_65.bin
	$(PYTHON) tools/build/table0.py
$(ELF): $(ROM_OBJS) $(LD_SCRIPT) $(ROM_UNDEF) $(TABLE0)
	$(LD) -T $(LD_SCRIPT) $(addprefix -T ,$(ROM_UNDEF)) -T $(TABLE0) -o $@ -Map build/residentevilii.map

# 64 MB, with the boot checksum (tools/build/rom_finish.py)
$(ROM): $(ELF) tools/build/rom_finish.py
	$(OBJCOPY) -O binary $< $@
	$(PYTHON) tools/build/rom_finish.py $@

rom: $(ROM)

verify: $(ROM)
	@if [ "$$(sha1sum $(ROM) | cut -d' ' -f1)" = "$(EXPECTED_HASH)" ]; then \
		echo "OK: $(ROM) matches $(EXPECTED_HASH)"; \
	else \
		echo "MISMATCH: $(ROM) is $$(sha1sum $(ROM) | cut -d' ' -f1), expected $(EXPECTED_HASH)"; \
		exit 1; \
	fi

# keeps build/zlib: the zlib 1.0.4 source would otherwise be downloaded again
clean:
	find build -mindepth 1 -maxdepth 1 ! -name zlib -exec rm -rf {} +
