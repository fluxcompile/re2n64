#!/usr/bin/env python3
"""
Place the overlays where the blocks before them end, as the original memory map does, and write
the blocks to load into build/blocks-placed/ (with build/blocks-placed/memmap.json, their
addresses, for tools/build/table0.py).

The overlays load in a chain of regions, each starting where the one before ends:

    block 0 and its .bss    0x80018A80, fixed
    block 2 (title)         where block 0's .bss ends
    blocks 10-37 (enemies)  where block 2 ends
    slot 1, block 6         where the largest enemy block ends
    blocks 1, 3, 4, 9       where the largest slot-1 enemy block (or block 6) ends

A matching build is the original map, so the blocks link_block.py built are copied as they are.
A changed one (LINK_NONMATCHING) takes the region starts from the built blocks' sizes and links
every block again: an overlay at its region's start, and every name outside a block where its
block now is (an overlay's own names from that overlay's link, moved with it; other addresses
in a region with the region).

Usage:
    python tools/build/place_blocks.py
"""

import json
import struct
import subprocess
import sys
from pathlib import Path

sys.path[:0] = [str(d) for d in Path(__file__).resolve().parents[1].iterdir() if d.is_dir()]  # the other tools/ groups

import link_block
from check_match import CONFIG, ROOT, block_image
from link_block import ENEMY_BLOCKS, NONMATCHING, SLOT1_BLOCKS, SLOT1_VRAM, slot1_patch

BUILT = ROOT / 'build' / 'blocks-built'
PLACED = ROOT / 'build' / 'blocks-placed'
REGIONS = [('title', [2]), ('enemy', list(ENEMY_BLOCKS)), ('slot1', [6]), ('last', [1, 3, 4, 9])]
EMPTY = {5: 'title', 7: 'last', 8: 'last'}  # Table0 entries with no block


def code_blocks():
    return sorted(int(p.stem[5:]) for p in CONFIG.glob('block*.yaml') if p.stem[5:].isdigit())


def elf_path(block, at=None):
    return ROOT / 'build' / ('block%d' % block) / ('link' if at is None else 'link_%08X' % at) / 'block.elf'


def spans(path):
    """{section: (address, size)} of a linked 32-bit big-endian ELF."""
    data = path.read_bytes()
    shoff, = struct.unpack_from('>I', data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('>HHH', data, 0x2E)
    heads = [struct.unpack_from('>IIIIIIIIII', data, shoff + i * shentsize) for i in range(shnum)]
    strtab = heads[shstrndx][4]
    name = lambda off: data[strtab + off:data.index(b'\0', strtab + off)].decode()
    return {name(h[0]): (h[3], h[5]) for h in heads}


def end_of(path):
    """Where a linked block ends, .bss included."""
    return max(a + s for a, s in spans(path).values() if a)


def extent(block):
    return end_of(elf_path(block)) - spans(elf_path(block))['.block'][0]


def own_globals(path):
    """{name: address} of what a linked block defines (not the addresses its script gave it)."""
    out = subprocess.run(['mips-linux-gnu-nm', str(path)], capture_output=True, text=True, check=True).stdout
    syms = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in 'TDBR' and '.' not in parts[2]:
            syms.setdefault(parts[2], int(parts[0], 16))
    return syms


def align16(a):
    return (a + 15) // 16 * 16


def region_starts(size, block0_end):
    """{region: start} and the end of the last region, from sizes {block: bytes}."""
    starts = {'title': align16(block0_end)}
    starts['enemy'] = align16(starts['title'] + size[2])
    enemy = max(size[b] for b in ENEMY_BLOCKS)
    starts['slot1'] = align16(starts['enemy'] + enemy)
    starts['last'] = align16(max(starts['slot1'] + enemy, starts['slot1'] + size[6]))
    top = max(starts['last'] + size[b] for b in dict(REGIONS)['last'])
    return starts, top


def original_map():
    size = {b: len(block_image(b)[0]) for b in code_blocks() if b}
    title = block_image(2)[1]
    return region_starts(size, title)


def bases(starts):
    """{block: start} for the code blocks."""
    out = {0: block_image(0)[1]}
    for name, blocks in REGIONS:
        out.update({b: starts[name] for b in blocks})
    return out


def write(path, data):
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)


def save_map(starts):
    vram = {str(b): a for b, a in bases(starts).items()}
    vram.update({str(b): starts[r] for b, r in EMPTY.items()})
    write(PLACED / 'memmap.json', (json.dumps({'vram': vram, 'slot1': starts['slot1']}, indent=1) + '\n').encode())


def copy_all():
    for p in BUILT.glob('block*.bin'):
        write(PLACED / p.name, p.read_bytes())


def main():
    PLACED.mkdir(parents=True, exist_ok=True)
    old, old_top = original_map()
    blocks = code_blocks()
    if not NONMATCHING:
        copy_all()
        save_map(old)
        print('placed: the original memory map')
        return

    size = {b: extent(b) for b in blocks if b}
    new, new_top = region_starts(size, end_of(elf_path(0)))
    old_base, new_base = bases(old), bases(new)

    # the names each overlay's link (at its original address) defined, and how far each moves
    moved = {}
    for b in blocks:
        if not b:
            continue
        for n, a in own_globals(elf_path(b)).items():
            moved.setdefault(n, set()).add(a + new_base[b] - old_base[b])
        if b in ENEMY_BLOCKS:
            for n, a in own_globals(elf_path(b, SLOT1_VRAM)).items():
                moved.setdefault(n, set()).add(a + new['slot1'] - old['slot1'])
    order = sorted(old.items(), key=lambda kv: kv[1])
    low = order[0][1]

    def remap(name, addr):
        if not low <= addr <= old_top:
            return addr  # block 0, the boot program, the hardware, the heap
        if len(moved.get(name, ())) == 1:
            return next(iter(moved[name]))
        if addr == old_top:
            return new_top
        region = max(r for r, a in order if a <= addr)
        return addr + new[region] - old[region]

    link_block.NONMATCHING = True
    link_block.REMAP = remap
    failed = 0
    for b in blocks:
        at = None if b == 0 else new_base[b]
        built, _, problems = link_block.link(b, PLACED, at=at)
        if problems:
            print('FAIL block %d: %s' % (b, '; '.join(problems)))
            failed += 1
            continue
        write(PLACED / ('block%d.bin' % b), built)
        if b in ENEMY_BLOCKS:
            slot1, _, problems = link_block.link(b, PLACED, at=new['slot1'])
            if problems:
                print('FAIL block %d slot 1: %s' % (b, '; '.join(problems)))
                failed += 1
                continue
            write(PLACED / ('block%d.bin' % (b + SLOT1_BLOCKS)), slot1_patch(built, slot1))
    save_map(new)
    print('placed: ' + ', '.join('%s 0x%08X (%+d)' % (r, new[r], new[r] - old[r]) for r, _ in REGIONS)
          + ', end 0x%08X (%+d)' % (new_top, new_top - old_top))
    sys.exit(1 if failed else 0)


if __name__ == '__main__':
    main()
