#!/usr/bin/env python3
"""
Finish a linked ROM: make it 64 MB and write the boot checksum into its header.

The ROM ends in zero padding up to 64 MB. If the blocks before it grew or shrank, the padding is
cut or extended to keep that size (only zero bytes are cut). The header's two checksum words
(0x10, 0x14) are the CIC-6102 boot code's checksum of the first 1 MB after it (0x1000-0x101000),
which the console checks before it starts the game; a ROM whose code changed needs them again.

Usage:
    python tools/build/rom_finish.py ROM
"""

import struct
import sys
from pathlib import Path

ROM_SIZE = 0x4000000
CHECKSUM_START, CHECKSUM_LENGTH = 0x1000, 0x100000
SEED_6102 = 0xF8CA4DDC
MASK = 0xFFFFFFFF


def checksum(rom):
    """The two header words the CIC-6102 boot code computes."""
    t1 = t2 = t3 = t4 = t5 = t6 = SEED_6102
    for d in struct.unpack_from('>%dI' % (CHECKSUM_LENGTH // 4), rom, CHECKSUM_START):
        if (t6 + d) & MASK < t6:
            t4 = (t4 + 1) & MASK
        t6 = (t6 + d) & MASK
        t3 ^= d
        r = ((d << (d & 0x1F)) | (d >> (32 - (d & 0x1F)))) & MASK if d & 0x1F else d
        t5 = (t5 + r) & MASK
        t2 = t2 ^ r if t2 > d else t2 ^ t6 ^ d
        t1 = (t1 + (t5 ^ d)) & MASK
    return t6 ^ t4 ^ t3, t5 ^ t2 ^ t1


def main():
    path = Path(sys.argv[1])
    rom = bytearray(path.read_bytes())
    if len(rom) > ROM_SIZE:
        if any(rom[ROM_SIZE:]):
            sys.exit('%s: 0x%X bytes over 64 MB, more than its zero padding' % (path, len(rom) - ROM_SIZE))
        del rom[ROM_SIZE:]
    rom += bytes(ROM_SIZE - len(rom))
    struct.pack_into('>II', rom, 0x10, *checksum(rom))
    path.write_bytes(rom)


if __name__ == '__main__':
    main()
