#!/usr/bin/env python3
"""
Compile one of the boot program's game C files (src/boot/) to an object for the ROM link.

The boot program's own code (the loader and its zlib 1.0 inflate) was built with the game's
compiler, SN64 GCC 2.8.1, as block 0 is, but with plain char unsigned (SN64's default: no
-fsigned-char). The output goes through the same asn64 rules (check_match.fix_asm) and modern gas
as block 0's C. Section alignments are left at gas's 16: the boot link (config/residentevilii.ld,
SUBALIGN(16)) puts every section on 16, as the original's link did.

Usage: python3 tools/build/boot_cc.py src/boot/zlib/inflate.c build/src/boot/zlib/inflate.o
"""

import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'decomp'))
import check_match as cm

ROOT = cm.ROOT
BOOT_CFLAGS = ['-quiet', *os.environ.get(
    'SN64_BOOT_CFLAGS', '-O2 -G0 -mips3 -mgp32 -mfp32 -mcpu=r4300 -fno-exceptions').split()]
# the C library headers (string.h, stdlib.h) are the SDK's, from the vendored ultralib
INCLUDES = ['include', 'lib/ultralib/include/compiler/gcc', 'lib/ultralib/include']
# zlib was configured for a 16K window, as zconf.h suggests for small memory (inflateInit's 14)
# libultra's commons (src/boot/bss/) use ultralib's headers as its 2.0I ROM build sees them
DEFINES = {'zlib': ['-DMAX_WBITS=14'], 'bss': ['-D_FINALROM', '-DBUILD_VERSION=VERSION_I']}


def main():
    src, obj = Path(sys.argv[1]), Path(sys.argv[2])
    obj.parent.mkdir(parents=True, exist_ok=True)
    i, s = obj.with_suffix('.i'), obj.with_suffix('.s')
    cm.linux(cm.CPP, *cm.CPP_FLAGS, *DEFINES.get(src.parent.name, []), '-I' + cm.linux_path(src.parent),
             *('-I' + cm.linux_path(ROOT / d) for d in INCLUDES), src, i)
    cm.linux(cm.SN64_CC1, *BOOT_CFLAGS, i, '-o', s)
    cm.fix_asm(s)
    cm.linux(cm.AS, *cm.AS_FLAGS, s, '-o', obj)


if __name__ == '__main__':
    main()
