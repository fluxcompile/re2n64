#!/usr/bin/env python3
"""
Unpack the ROM's code blocks into build/blocks/, for the checking and linking tools, or cut its data
into assets/ for the ROM link.

Usage:
    python tools/extract/extract_blocks.py re2.n64 --all         every block
    python tools/extract/extract_blocks.py re2.n64 out.bin 10    one block to a file
    python tools/extract/extract_blocks.py re2.n64 --assets      assets/<name>.bin for each bin segment
                                                                 of config/residentevilii.yaml (as splat
                                                                 would write them)
"""

import hashlib
import os
import sys
import zlib
from pathlib import Path

import yaml

sys.path[:0] = [str(d) for d in Path(__file__).resolve().parents[1].iterdir() if d.is_dir()]  # the other tools/ groups

from check_match import BLOCKS, CONFIG, ROOT
from rom import TABLE0_COUNT, read_rom, table0_entry

BLOCK0_SHA1 = 'b697dada9b0f937706bd0a5c6a64e11434c4934b'


def extract(rom, block):
    """The decompressed block, or None for a block that isn't zlib (or is empty)."""
    start, size, vram, vram_end = table0_entry(rom, block)
    if not size or rom[start:start + 2] != b'\x68\xde':
        return None
    data = zlib.decompressobj().decompress(rom[start:start + size])
    if len(data) != vram_end - vram:
        sys.exit('block %d is 0x%X bytes, expected 0x%X' % (block, len(data), vram_end - vram))
    return data


def save(rom, block, data, path):
    sha1 = hashlib.sha1(data).hexdigest()
    if block == 0 and sha1 != BLOCK0_SHA1:
        print('warning: block 0 sha1 %s does not match %s' % (sha1, BLOCK0_SHA1))
    Path(path).write_bytes(data)
    start, size, vram, _ = table0_entry(rom, block)
    print('block %d: ROM 0x%X (0x%X bytes) -> 0x%X bytes at 0x%08X' % (block, start, size, len(data), vram))


def extract_assets(rom):
    """Write each bin segment of the ROM's splat config: from its start to the next segment's."""
    segments = yaml.safe_load((CONFIG / 'residentevilii.yaml').read_text())['segments']
    starts = [s['start'] if isinstance(s, dict) else s[0] for s in segments]
    out = ROOT / 'assets'
    out.mkdir(exist_ok=True)
    for seg, start, end in zip(segments, starts, starts[1:]):
        if isinstance(seg, dict) and seg['type'] == 'bin':
            path = out / (seg['name'] + '.bin')
            tmp = path.with_name(path.name + '.%d' % os.getpid())  # make -j may run this more than once
            tmp.write_bytes(rom[start:end])
            tmp.replace(path)
            print('%s: ROM 0x%X-0x%X' % (path.relative_to(ROOT), start, end))


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    rom = read_rom(sys.argv[1])
    if sys.argv[2] == '--assets':
        extract_assets(rom)
        return
    if sys.argv[2] == '--all':
        BLOCKS.mkdir(parents=True, exist_ok=True)
        for block in range(TABLE0_COUNT):
            data = extract(rom, block)
            if data is not None:
                save(rom, block, data, BLOCKS / ('block%d.bin' % block))
        return
    block = int(sys.argv[3]) if len(sys.argv) > 3 else 0
    data = extract(rom, block)
    if data is None:
        sys.exit('block %d is not a zlib block' % block)
    save(rom, block, data, sys.argv[2])


if __name__ == '__main__':
    main()
