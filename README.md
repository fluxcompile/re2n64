# RE2 N64 Decompilation

A matching decompilation of Resident Evil 2 for the Nintendo 64. The C in this repository compiles, with the original
compilers, to a ROM that is byte-for-byte identical to the retail cartridge.

## Status

**Fully matching.** Every function in the game's code is C that compiles to the original instructions:

| Part | Functions | Code bytes |
|---|---|---|
| Main program (block 0) | 1882 | 640,740 |
| Overlays (34 code blocks: title, menus, ending, enemies) | 1782 | 603,860 |
| Boot program (game code and libultra 2.0I) | 228 | 62,852 |
| **Total** | **3892** | **1,307,452** |

The rebuilt ROM matches the original's SHA1. Not counted: 16 boot functions that were hand-written assembly or come
from libgcc (`asm/boot/`). A few block 0 routines that were assembly in the original (PSX libgte's matrix code, half
of the GSM decoder) are kept as inline assembly in C files.

## Legal Notice

This project is for educational and research purposes only. You must obtain the Resident Evil 2 N64 ROM legally. This project does not distribute or link to copyrighted content.

## Supported ROM

Requires Resident Evil 2 (USA) (Rev 1) N64 ROM in .z64 format (big endian).

- **SHA1**: `62ec19bead748c12d38f6c5a7ab0831edbd3d44b`

This tool only works with the specific ROM version listed above. Other dumps (.v64, .n64, different regions) will not work.

## Assets

The ROM's data files (see NOTES.md, "Table 1") are listed and unpacked by id:

```bash
python tools/extract/rom_files.py list
python tools/extract/rom_files.py dump 0x07BC snd_proj.bin
```

## Building

Set up the toolchains in DECOMP.md ("Setup"): SN64 GCC 2.8.1 and 2.7.2 for the game code, KMC GCC 2.7.2
and binutils 2.6 for libultra, GNU MIPS binutils, and Python with PyYAML. Put the ROM at `re2.z64`; everything
else is built from the source and the ROM.

```bash
make verify      # build the ROM and check its SHA1
make check-all   # check every C function against the original
make link        # link each block from its C and compare it with the original
python tools/build/compress_blocks.py --check re2.z64  # check that recompressing gives the ROM's bytes
```

`python tools/decomp/progress.py` prints the per-block table.
