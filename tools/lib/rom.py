"""
The ROM's layout: Table0, the table of code and data blocks, and reading the ROM file.
"""

import struct

TABLE0 = 0x12CE0
TABLE0_COUNT = 66


def read_rom(path):
    """The ROM as big-endian bytes (a .v64 byteswapped dump is swapped back)."""
    rom = bytearray(open(path, 'rb').read())
    if rom[:4] == b'\x37\x80\x40\x12':
        rom[0::2], rom[1::2] = rom[1::2], rom[0::2]
    return bytes(rom)


def table0_entry(rom, block):
    """(ROM start, stored size, RAM start, RAM end) of a Table0 block."""
    o = TABLE0 + block * 16
    return (int.from_bytes(rom[o + 1:o + 4], 'big'), *struct.unpack('>III', rom[o + 4:o + 16]))
