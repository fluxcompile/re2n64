#!/usr/bin/env python3
"""
Build whole code blocks from their C, and check that each one comes out identical to the ROM.

check_match.py checks one function at a time; this checks that everything fits together.
DECOMP.md ("Building") explains how the pieces are put together.

Usage:
    python tools/build/link_block.py 0 23             blocks 0 and 23
    python tools/build/link_block.py --all            every block with C
    python tools/build/link_block.py 23 --rom re2.z64 --out build/blocks-built
    python tools/build/link_block.py --pack-slot1 build/blocks-built/blocks38_65.bin
"""

import argparse
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

sys.path[:0] = [str(d) for d in Path(__file__).resolve().parents[1].iterdir() if d.is_dir()]  # the other tools/ groups

from check_match import CONFIG, NM, OBJCOPY, ROOT, block_image, build, linux, linux_path, sext16, symbols
from rom import read_rom, table0_entry
import yaml

LD = 'mips-linux-gnu-ld'
R_MIPS_HI16, R_MIPS_LO16 = 5, 6
SLOT1_VRAM = 0x8016E880  # the second enemy slot; the first is 0x80161CF0, where blocks 10-37 load
ENEMY_BLOCKS = range(10, 38)
SLOT1_BLOCKS = 28  # block N's slot-1 patch is Table0 block N + 28


def elf_sections(data):
    """{name: (index, file offset, size)} of a 32-bit big-endian ELF's sections."""
    shoff, = struct.unpack_from('>I', data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('>HHH', data, 0x2E)
    heads = [struct.unpack_from('>IIIIIIIIII', data, shoff + i * shentsize) for i in range(shnum)]
    strtab = heads[shstrndx][4]
    name = lambda off: data[strtab + off:data.index(b'\0', strtab + off)].decode()
    return {name(h[0]): (i, h[4], h[5]) for i, h in enumerate(heads)}


def rodata_loads(data, secs, rel, text, orig, found, who):
    """Add to found {.rodata.* section: address} what the relocations in section rel say about the code in
    section text, whose original bytes are orig: the address the original's %hi/%lo pair forms, less the
    addend in ours."""
    sec_name = {v[0]: k for k, v in secs.items()}
    _, symoff, symsize = secs['.symtab']
    sym_sec = [struct.unpack_from('>IIIBBH', data, symoff + i * 16)[5] for i in range(symsize // 16)]
    # a relocation against a global in the section counts from the symbol, not the section
    sym_val = [struct.unpack_from('>IIIBBH', data, symoff + i * 16)[1] for i in range(symsize // 16)]
    word = lambda d, k: struct.unpack_from('>I', d, k)[0]
    _, roff, rsize = secs[rel]
    _, toff, tsize = secs[text]
    built = data[toff:toff + tsize]
    hi = {}
    relocs = [struct.unpack_from('>II', data, roff + r * 8) for r in range(rsize // 8)]
    for r, (off, info) in enumerate(relocs):
        target_sec = sec_name.get(sym_sec[info >> 8], '')
        if not target_sec.startswith('.rodata.'):
            continue
        if info & 0xff == R_MIPS_HI16:
            hi[target_sec] = off
        elif info & 0xff == R_MIPS_LO16:
            # gas puts a %hi shared by several %lo just before the last of them
            h = hi.get(target_sec) if target_sec in hi else next(
                o for o, i in relocs[r + 1:] if i & 0xff == R_MIPS_HI16 and sec_name.get(sym_sec[i >> 8]) == target_sec)
            addend = ((word(built, h) & 0xffff) << 16) + sext16(word(built, off) & 0xffff) + sym_val[info >> 8]
            target = ((word(orig, h) & 0xffff) << 16) + sext16(word(orig, off) & 0xffff)
            addr = (target - addend) & 0xffffffff
            if found.setdefault(target_sec, addr) != addr:
                sys.exit('%s: %s is loaded from both 0x%08X and 0x%08X' % (who, target_sec, found[target_sec], addr))


def placed_rodata(obj, secs, found, data=None, syms=None):
    """{.rodata.* section: (address, size)} from found {section: address}; a section no code loads
    (strings nothing refers to) goes where the symbol files put a symbol it defines."""
    if syms and data:
        sec_name = {v[0]: k for k, v in secs.items()}
        _, symoff, symsize = secs['.symtab']
        _, stroff, _ = secs['.strtab']
        for i in range(symsize // 16):
            name_off, value, _, _, _, shndx = struct.unpack_from('>IIIBBH', data, symoff + i * 16)
            sec = sec_name.get(shndx, '')
            name = data[stroff + name_off:data.index(b'\0', stroff + name_off)].decode()
            if sec.startswith('.rodata.') and sec not in found and name in syms:
                found[sec] = syms[name] - value
    missing = [sec for sec in secs if sec.startswith('.rodata.') and sec not in found]
    if missing:
        sys.exit('%s: no function loads %s, so it has no address' % (Path(obj).name, missing[0]))
    return {sec: (found[sec], size) for sec, (_, _, size) in secs.items() if sec.startswith('.rodata.')}


def segment_rodata_addresses(obj, text_addr, original, vram, syms=None):
    """For a C segment's object (one .text, its functions in order, at text_addr): {.rodata.* section:
    (address, size)}, each where the original code loads it from."""
    data = Path(obj).read_bytes()
    secs = elf_sections(data)
    found = {}
    if '.rel.text' in secs:
        tsize = secs['.text'][2]
        rodata_loads(data, secs, '.rel.text', '.text', original[text_addr - vram:text_addr - vram + tsize], found,
                     Path(obj).name)
    elif not any(sec.startswith('.rodata.') for sec in secs):
        return {}
    return placed_rodata(obj, secs, found, data, syms)


def address_of(name, syms):
    """A name's address: from the symbol files, or for address names (D_800C4F18), from the name."""
    if name in syms:
        return syms[name]
    m = re.fullmatch(r'(?:D|func|jtbl)_([0-9A-F]{8})', name)
    return int(m.group(1), 16) if m else None


def data_address(obj, syms, section):
    """(address, size) of a C file's data section (.data or .bss), from the addresses the symbol
    files give the variables it defines; None if it has none."""
    data = Path(obj).read_bytes()
    secs = elf_sections(data)
    if section not in secs or not secs[section][2]:
        return None
    index, _, size = secs[section]
    _, symoff, symsize = secs['.symtab']
    _, stroff, _ = secs['.strtab']
    bases = {}
    for i in range(symsize // 16):
        name_off, value, _, _, _, shndx = struct.unpack_from('>IIIBBH', data, symoff + i * 16)
        name = data[stroff + name_off:data.index(b'\0', stroff + name_off)].decode()
        if shndx == index and address_of(name, syms) is not None:
            bases.setdefault(address_of(name, syms) - value, []).append(name)
    if len(bases) != 1:
        sys.exit('%s: the symbol files place its %s at %s' % (Path(obj).name, section, ', '.join(
            '0x%08X (%s)' % (b, ', '.join(n)) for b, n in sorted(bases.items())) or 'no address'))
    return next(iter(bases)), size


def c_functions(obj, syms):
    """The global functions an object defines that the symbol files name."""
    return [p[2] for p in (l.split() for l in linux(NM, '--defined-only', obj).splitlines())
            if len(p) == 3 and p[1] == 'T' and p[2] in syms]


def undefined_symbols(objs):
    defined, undefined = set(), set()
    for o in objs:
        for line in linux(NM, o).splitlines():
            parts = line.split()
            if len(parts) == 2 and parts[0] == 'U':
                undefined.add(parts[1])
            elif len(parts) == 3:
                defined.add(parts[2])
    return undefined - defined


BLOCK0_ELF = ROOT / 'build' / 'block0' / 'link' / 'block.elf'  # link(0)


def elf_globals(path):
    """{name: address} of the global symbols in a linked ELF (none if it isn't built)."""
    if not path.exists():
        return {}
    out = subprocess.run([NM, str(path)], capture_output=True, text=True, check=True).stdout
    syms = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1].isupper() and '.' not in parts[2]:
            syms.setdefault(parts[2], int(parts[0], 16))
    return syms


def auto_symbols(block, names):
    """Addresses for names no symbol file has: block 0's from config/undefined_syms_auto.txt and
    undefined_funcs_auto.txt (the boot program, hardware), and address names (D_<address>,
    func_<address>) from the name itself."""
    syms = {}
    if block == 0:
        for name in ('undefined_syms_auto.txt', 'undefined_funcs_auto.txt'):
            path = CONFIG / name
            if path.exists():
                for m in re.finditer(r'^(\w+)\s*=\s*0x([0-9A-Fa-f]+);', path.read_text(), re.M):
                    syms[m.group(1)] = int(m.group(2), 16)
    for n in names:
        m = re.fullmatch(r'(?:D|func|jtbl|dbg|L)_([0-9A-F]{5,8})', n)
        if m and n not in syms:
            syms[n] = int(m.group(1), 16)
    return syms


def link(block, out_dir, at=None):
    """Link block N into out_dir/block<N>.bin and compare it with the original. With at, link
    it there instead, for the second enemy slot: everything inside the block moves with it,
    and the image is only returned. Returns (built image, C functions, problems)."""
    original, vram = block_image(block)
    syms = symbols(block)
    work = ROOT / 'build' / ('block%d' % block) / ('link' if at is None else 'link_%08X' % at)
    work.mkdir(parents=True, exist_ok=True)
    ctx = (original, vram, syms, work)
    return link_pieces(block, out_dir, at, ctx, *segment_pieces(block, ctx))


def segment_pieces(block, ctx):
    """The pieces of a block, from config/block<N>.yaml's files (one per C file, and its .rodata
    and .data where they have their own): each C file's .text at its segment's start, its
    functions in order. Returns (pieces, objects, .bss pieces, {C function: 0})."""
    config = yaml.safe_load((CONFIG / ('block%d.yaml' % block)).read_text())
    subsegments = config['files']
    pieces, objs, bss, c_sizes, c_objs = [], [], [], {}, {}
    original, vram, syms, _ = ctx
    home = vram
    # files whose read-only data has a segment of its own, laid out from the C; the others' C .rodata.*
    # blocks go where the original code loads them
    c_rodata_files = {sub[2] for sub in subsegments if isinstance(sub, list) and len(sub) > 2 and sub[1] == '.rodata'}
    if block == 0:
        # block 0's .rodata and .data segments only mark those ranges: its C's read-only blocks go where its code
        # loads them, and its data where the symbol files put the variables
        c_rodata_files = set()
    # files whose initialized data has a segment of its own; the others' goes where the symbol files put it
    # (block 0)
    c_data_files = {sub[2] for sub in subsegments if isinstance(sub, list) and len(sub) > 2 and sub[1] == '.data'}
    if block == 0:
        c_data_files = set()
    for sub in subsegments:
        if isinstance(sub, dict):
            if sub.get('type') != '.bss':
                sys.exit('block %d: segment %s is not supported' % (block, sub))
            continue  # a C file's .bss, placed by its symbols' addresses
        start, kind = sub[0], sub[1]
        name = sub[2] if len(sub) > 2 else None
        if kind == 'c':
            src = ROOT / 'src' / ('block%d' % block) / (name + '.c')
            # a file whose read-only data has its own segment keeps it as one section, in file order;
            # the others' blocks are placed apart
            build(src, [], block, split_rodata=name not in c_rodata_files)
            o = ROOT / 'build' / ('block%d' % block) / 'src' / (Path(name).name + '.o')
            objs.append(o)
            c_objs[name] = o
            pieces.append((home + start, o, '.text'))
            c_sizes.update(dict.fromkeys(c_functions(o, syms), 0))
            if name not in c_rodata_files:
                for sec, (addr, _) in segment_rodata_addresses(o, home + start, original, vram, syms).items():
                    pieces.append((addr, o, sec))
            placed_bss = data_address(o, syms, '.bss')
            if placed_bss:
                bss.append((placed_bss[0], o, '.bss'))
            placed_data = data_address(o, syms, '.data') if name not in c_data_files else None
            if placed_data:
                pieces.append((placed_data[0], o, '.data'))
        elif kind == '.rodata' and name not in c_rodata_files:
            continue
        elif kind == '.rodata':
            # the object's read-only data blocks in the order written, each at the next offset its alignment
            # allows from the segment's start: the layout they would have had as one section
            data = Path(c_objs[name]).read_bytes()
            secs = elf_sections(data)
            # the alignment each block asked for (.align N right after its section line); the object's
            # sections are all set to 4 (check_match's build), so the linker doesn't pad them
            asm = (ROOT / 'build' / ('block%d' % block) / 'src' / (Path(name).name + '.s')).read_text()
            aligns = {m.group(1): 1 << int(m.group(2))
                      for m in re.finditer(r'^\s*\.section\s+(\.rodata[\w.]*)[^\n]*\n\s*\.align\s+(\d+)', asm, re.M)}
            off = 0
            for sec in sorted((s for s in secs if s == '.rodata' or s.startswith('.rodata.')), key=lambda s: secs[s][0]):
                a = aligns.get(sec, 4)
                off = (off + a - 1) // a * a
                pieces.append((home + start + off, c_objs[name], sec))
                off += secs[sec][2]
        elif kind == '.data' and name not in c_data_files:
            continue
        elif kind == '.data':
            pieces.append((home + start, c_objs[name], kind))
        else:
            sys.exit('block %d: segment type %s is not supported' % (block, kind))
    return sorted(pieces, key=lambda p: p[0]), objs, sorted(bss, key=lambda p: p[0]), c_sizes


NONMATCHING = bool(os.environ.get('LINK_NONMATCHING'))  # a changed build: link it, skip the comparisons
REMAP = None  # tools/build/place_blocks.py: (name, address) -> address, for names outside the block


# config/block<N>.gaps: the padding before each piece of a block (by its original address) and at its
# end, one linker script line each. A matching link writes it; LINK_NONMATCHING links, whose pieces no
# longer end where the original's did, read it.
def gaps_path(block):
    return CONFIG / ('block%d.gaps' % block)


def read_gaps(block):
    """{original address as 0x%08X, or 'end': linker script line} from config/block<N>.gaps."""
    path = gaps_path(block)
    if not path.exists():
        sys.exit('block %d: no %s; a matching link writes it' % (block, path.relative_to(ROOT)))
    return dict(line.split(None, 1) for line in path.read_text().splitlines() if line and not line.startswith('#'))


def write_gaps(block, rules):
    """Write config/block<N>.gaps if its rules changed."""
    text = ''.join('%s %s\n' % (k, v) for k, v in rules.items())
    path = gaps_path(block)
    if not path.exists() or path.read_text() != text:
        path.write_text(text, newline='\n')
        print('wrote %s' % path.relative_to(ROOT))


def gap_rule(cursor, addr):
    """The linker script line that takes the location from cursor to addr: the smallest alignment
    that does it, which still holds if what comes before changes size, or else that many bytes."""
    a = next((a for a in (2, 4, 8, 16, 32, 64, 128) if addr % a == 0 and (cursor + a - 1) // a * a == addr), None)
    return '. = ALIGN(., %d);' % a if a else '. += 0x%X;' % (addr - cursor)


def link_pieces(block, out_dir, at, ctx, pieces, objs, bss, c_sizes):
    """Link the pieces [(VRAM, object, section)] each at its own address. ctx is link()'s
    (original image, VRAM, symbols, work directory)."""
    original, vram, syms, work = ctx
    home, end = vram, vram + len(original)
    delta = (at - vram) if at is not None else 0
    undefined = undefined_symbols(objs) - {'__block_start'}  # the linker script defines it
    known = {**auto_symbols(block, undefined), **syms}
    missing = sorted(u for u in undefined if u not in known)
    if missing:
        sys.exit('block %d: no address for %s' % (block, ', '.join(missing)))
    others = {n for n, a in known.items() if not home <= a < end}
    known = {n: a + delta if home <= a < end else a for n, a in known.items()}  # the block's own move
    if block != 0:  # block 0's names from where its own link put them
        linked = elf_globals(BLOCK0_ELF)
        known.update({u: linked[u] for u in undefined if u in linked})
    if REMAP:  # the other blocks where tools/build/place_blocks.py puts them
        known.update({u: REMAP(u, known[u]) for u in undefined if u in others})
    script = ['SECTIONS', '{', '    .block 0x%08X : AT(0)' % (vram + delta), '    {', '        __block_start = .;']
    # the pieces in the original's order, each after the one before: a gap (padding in the original
    # that no piece holds) becomes the smallest alignment that gives it, or zero bytes if none does,
    # so a piece that changes size moves the ones after it instead of overlapping them
    # a matching link writes its rules to config/block<N>.gaps; a changed one (LINK_NONMATCHING)
    # takes them from there, as its own pieces no longer end where the original's did
    saved = read_gaps(block) if NONMATCHING else None
    rules = {}
    sizes, cursor = {}, home
    for addr, o, sec in pieces:
        if o not in sizes:
            sizes[o] = {k: v[2] for k, v in elf_sections(Path(o).read_bytes()).items()}
        if addr < cursor and not NONMATCHING:
            sys.exit('block %d: %s at 0x%08X overlaps the piece before it (which ends at 0x%08X)'
                     % (block, sec, addr, cursor))
        key = '0x%08X' % addr
        if key in rules:  # a second piece at the same address (the first one was empty)
            rule = None
        else:
            rule = saved.get(key) if saved is not None else (gap_rule(cursor, addr) if addr > cursor else None)
        if rule:
            script.append('        ' + rule)
            rules[key] = rule
        script.append('        %s(%s)' % (linux_path(o), sec))
        cursor = max(cursor, addr) + sizes[o].get(sec, 0)
    rule = saved.get('end') if saved is not None else (gap_rule(cursor, end) if cursor < end else None)
    if rule:
        script.append('        ' + rule)
        rules['end'] = rule
    if at is None and not NONMATCHING:
        write_gaps(block, rules)
    script += ['    }']
    if bss:
        # each piece at its own address, from the image's end
        script += ['    .bss 0x%08X (NOLOAD) :' % (end + delta), '    {']
        cursor = end
        for addr, o, sec in bss:
            if o not in sizes:
                sizes[o] = {k: v[2] for k, v in elf_sections(Path(o).read_bytes()).items()}
            if addr < cursor:
                sys.exit('block %d: .bss %s at 0x%08X overlaps the piece before it (which ends at 0x%08X)'
                         % (block, sec, addr, cursor))
            if addr > cursor:
                script.append('        . += 0x%X;' % (addr - cursor))
            script.append('        %s(%s)' % (linux_path(o), sec))
            cursor = addr + sizes[o].get(sec, 0)
        script += ['    }']
    script += ['    /DISCARD/ : { *(*) }', '}']
    script += ['%s = 0x%08X;' % (u, known[u]) for u in sorted(undefined)]
    ld, elf = work / 'block.ld', work / 'block.elf'
    ld.write_text('\n'.join(script) + '\n', newline='\n')
    out_dir.mkdir(parents=True, exist_ok=True)
    built_path = out_dir / ('block%d.bin' % block) if at is None else work / 'block.bin'
    linux(LD, '-EB', '--no-warn-rwx-segments', '-T', ld, '-o', elf)
    linux(OBJCOPY, '-O', 'binary', '-j', '.block', elf, built_path)
    built = built_path.read_bytes()

    problems = []
    placed = {}
    for line in linux(NM, elf).splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[2] in c_sizes:
            placed[parts[2]] = int(parts[0], 16)
    bss_objs = {o for _, o, _ in bss}
    for o in sorted(bss_objs):
        for line in linux(NM, '--defined-only', o).splitlines():
            parts = line.split()
            if len(parts) == 3 and parts[1] in 'Bb':
                want = address_of(parts[2], syms)
                got = next((int(l.split()[0], 16) for l in linux(NM, elf).splitlines()
                            if l.split()[-1] == parts[2]), None) if want is not None else None
                if want is not None and got != want + delta and not NONMATCHING:
                    problems.append('.bss %s linked at 0x%08X, expected 0x%08X' % (parts[2], got or 0, want + delta))
    for n in sorted(c_sizes):
        if placed.get(n) != syms[n] + delta and not NONMATCHING:
            problems.append('%s linked at 0x%08X, expected 0x%08X' % (n, placed.get(n, 0), syms[n] + delta))
    if at is None and built != original and not NONMATCHING:
        first = next((i for i, (a, b) in enumerate(zip(built, original)) if a != b), min(len(built), len(original)))
        where = max((p for p in pieces if p[0] <= vram + first), default=None, key=lambda p: p[0])
        problems.append('0x%X bytes, original 0x%X; first difference at 0x%08X (in %s)'
                        % (len(built), len(original), vram + first, where[2] if where else '?'))
    return built, len(c_sizes), problems


def slot1_patch(slot0, slot1):
    """Table0's slot-1 format: for each byte that differs, u16 advance from the last one
    (from 0 for the first), the new byte, and a zero byte."""
    out, last = bytearray(), 0
    for pos in range(len(slot0)):
        if slot0[pos] != slot1[pos]:
            if pos - last > 0xFFFF:
                sys.exit('slot-1 patch: 0x%X bytes between changes' % (pos - last))
            out += struct.pack('>HBB', pos - last, slot1[pos], 0)
            last = pos
    return bytes(out)


def patch_position(patch, record):
    """The block offset a patch's record writes to."""
    return sum(struct.unpack_from('>H', patch, k)[0] for k in range(0, 4 * record + 1, 4))


def slot1_check(block, built, out_dir, rom_path):
    """Link enemy block N again for the second slot, write its patch as out_dir/block<N+28>.bin
    and compare it with the ROM's. Returns the problems."""
    slot1, _, problems = link(block, out_dir, at=SLOT1_VRAM)
    if problems:
        return ['slot 1: ' + p for p in problems]
    patch = slot1_patch(built, slot1)
    (out_dir / ('block%d.bin' % (block + SLOT1_BLOCKS))).write_bytes(patch)
    if not rom_path or NONMATCHING:
        return []
    start, size, _, _ = table0_entry(read_rom(rom_path), block + SLOT1_BLOCKS)
    stored = read_rom(rom_path)[start:start + size]
    if patch == stored:
        return []
    k = next((i for i in range(0, min(len(patch), len(stored)), 4) if patch[i:i + 4] != stored[i:i + 4]),
             min(len(patch), len(stored)))
    ours = patch_position(patch, k // 4) if k < len(patch) else None
    rom = patch_position(stored, k // 4) if k < len(stored) else None
    where = lambda pos: 'none' if pos is None else '+0x%X (0x%08X)' % (pos, SLOT1_VRAM + pos)
    return ['slot-1 patch (block %d) differs from record %d on: ours changes %s, the ROM\'s %s'
            % (block + SLOT1_BLOCKS, k // 4, where(ours), where(rom))]


def pack_slot1(out_dir, rom_path, out):
    """Blocks 38-65 back to back, as they are in the ROM, from the patches in out_dir."""
    rom = read_rom(rom_path)
    data = bytearray()
    first = table0_entry(rom, ENEMY_BLOCKS[0] + SLOT1_BLOCKS)[0]
    for block in ENEMY_BLOCKS:
        start, size, _, _ = table0_entry(rom, block + SLOT1_BLOCKS)
        patch = (out_dir / ('block%d.bin' % (block + SLOT1_BLOCKS))).read_bytes()
        if (first + len(data) != start or len(patch) != size) and not NONMATCHING:
            sys.exit('block %d: at ROM 0x%X with 0x%X bytes, Table0 has 0x%X with 0x%X'
                     % (block + SLOT1_BLOCKS, first + len(data), len(patch), start, size))
        data += patch
    Path(out).write_bytes(data)
    print('wrote %s: blocks %d-%d, 0x%X bytes' % (out, ENEMY_BLOCKS[0] + SLOT1_BLOCKS,
                                                  ENEMY_BLOCKS[-1] + SLOT1_BLOCKS, len(data)))


def compressed_check(block, built, rom_path):
    """'' if the built block compresses to the ROM's bytes, else what differs."""
    from compress_blocks import compress
    rom = read_rom(rom_path)
    start, size, _, _ = table0_entry(rom, block)
    try:
        packed = compress(built)
    except SystemExit as e:
        return 'compression skipped: %s' % str(e).splitlines()[0]
    if packed == rom[start:start + size]:
        return ''
    return "compressed 0x%X bytes differ from the ROM's 0x%X" % (len(packed), size)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('blocks', nargs='*', type=int)
    ap.add_argument('--all', action='store_true', help='block 0 and every block with C')
    ap.add_argument('--rom', default=next((str(p) for p in (ROOT / 're2.z64', ROOT / 're2.n64') if p.exists()), None))
    ap.add_argument('--out', type=Path, default=ROOT / 'build' / 'blocks-built')
    ap.add_argument('--pack-slot1', metavar='OUT', help='write blocks 38-65 from the patches in --out')
    args = ap.parse_args()
    if args.pack_slot1:
        if not args.rom:
            sys.exit('--pack-slot1 needs the ROM (--rom) for the Table0 offsets')
        pack_slot1(args.out, args.rom, args.pack_slot1)
        return
    blocks = args.blocks
    if args.all:
        blocks = sorted({0} | {int(d.name[5:]) for d in (ROOT / 'src').glob('block*')
                               if d.name[5:].isdigit() and any(d.rglob('*.c'))})
    failed = 0
    for block in blocks:
        built, n, problems = link(block, args.out)
        status = 'links byte for byte'
        if not problems and args.rom and not NONMATCHING:
            zproblem = compressed_check(block, built, args.rom)
            if not zproblem:
                status += ', compresses to the ROM bytes'
            elif zproblem.startswith('compression skipped'):
                status += '; ' + zproblem
            else:
                problems.append(zproblem)
        if not problems and block in ENEMY_BLOCKS:
            problems += slot1_check(block, built, args.out, args.rom)
            if not problems:
                status += '; slot-1 patch gives block %d' % (block + SLOT1_BLOCKS) + ('' if args.rom else ' (no ROM to compare)')
        if problems:
            # leave no output, so make doesn't take a failed block as up to date
            (args.out / ('block%d.bin' % block)).unlink(missing_ok=True)
            if block in ENEMY_BLOCKS:
                (args.out / ('block%d.bin' % (block + SLOT1_BLOCKS))).unlink(missing_ok=True)
            failed += 1
            print('FAIL block %-3d %d C functions' % (block, n) + ''.join('\n       ' + p for p in problems))
        else:
            print('OK   block %-3d %d C functions; %s' % (block, n, status))
    sys.exit(1 if failed else 0)


if __name__ == '__main__':
    main()
