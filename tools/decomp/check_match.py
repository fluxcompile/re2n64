#!/usr/bin/env python3
"""
Compile the C and check that each function matches the original game code.

Needs the SN64 compiler (SN64_CC1, default tools/decomp/cc1n64.sh, which runs SN64 GCC 2.8.1's
cc1n64.exe from ~/toolchains/sn64-281/, and 2.7.2's from ~/toolchains/sn64-272-0001/ for the files in
SN272_FILES), MIPS binutils (apt install binutils-mips-linux-gnu) and cpp.

Usage:
    python tools/extract/extract_blocks.py re2.z64 --all      once, to unpack the blocks
    python tools/decomp/check_match.py [file.c ...]           block 0 (default: all of src/block0/)
    python tools/decomp/check_match.py --block 10 [file.c ...]
    python tools/decomp/check_match.py --all                  every block
"""

import argparse
import os
import re
import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

sys.path[:0] = [str(d) for d in Path(__file__).resolve().parents[1].iterdir() if d.is_dir()]  # the other tools/ groups

import symbol_file
from rom import read_rom, table0_entry

ROOT = Path(__file__).resolve().parents[2]
CPP = 'cpp'
AS = 'mips-linux-gnu-as'
NM = 'mips-linux-gnu-nm'
OBJCOPY = 'mips-linux-gnu-objcopy'
READELF = 'mips-linux-gnu-readelf'

CPP_FLAGS = ['-nostdinc', '-undef', '-P', '-D__GNUC__=2', '-Dmips', '-D__mips__',
             '-D_LANGUAGE_C', '-DLANGUAGE_C', '-Iinclude', '-Ilib/ultralib/include']
# -non_shared: the Linux-targeted assembler defaults to PIC (abicalls) code
AS_FLAGS = ['-EB', '-march=vr4300', '-mabi=32', '-non_shared', '-G0', '-no-pad-sections']

# SN64 GCC 2.8.1 (SN32 BUILD 4.0.0010), a Win32 program run by cc1n64.sh; its plain char is unsigned,
# the game's signed (hence -fsigned-char).
# Assembled with modern gas: binutils 2.6 rejects %lo(sym-N) for large N. fix_asm() makes gas's output
# what SN's asn64 2.78 (the original assembler) gives from the same .s.
SN64_CC1 = os.environ.get('SN64_CC1', str(ROOT / 'tools' / 'decomp' / 'cc1n64.sh'))
SN64_CC1_FLAGS = ['-quiet', *os.environ.get(
    'SN64_CFLAGS', '-O2 -G0 -mips3 -mgp32 -mfp32 -mcpu=r4300 -fno-exceptions -fsigned-char').split()]
# Files built with SN64 GCC 2.7.2 (cc1n64.sh --sn272): block 0's stream and GSM code, a library
# compiled apart from the game (its text epilogue leaves 'addiu sp; jr ra; nop' under asn64)
SN272_FILES = {'block0/sound/stream_rd.c', 'block0/sound/gsm.c'}
# 2.7.2 build 0001 (SN32.3.7.0001) has no -mcpu=r4300 or -fno-exceptions
SN272_CC1_FLAGS = ['-quiet', *os.environ.get(
    'SN64_272_CFLAGS', '-O2 -G0 -mips3 -mgp32 -mfp32 -fsigned-char').split()]

JR_RA_BYTES = bytes.fromhex('03e00008')

CONFIG = ROOT / 'config'             # block layouts (yaml) and symbol files
BLOCKS = ROOT / 'build' / 'blocks'   # decompressed Table0 blocks, from tools/extract/extract_blocks.py
BLOCK0 = BLOCKS / 'block0.bin'
BLOCK0_VRAM = 0x80018A80


def run(cmd):
    r = subprocess.run([str(c) for c in cmd], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        sys.exit('%s failed:\n%s%s' % (Path(cmd[0]).name, r.stdout, r.stderr))
    return r.stdout


def symbols_path(block=0):
    return CONFIG / ('symbol_addrs.txt' if block == 0 else 'symbol_addrs_b%02d.txt' % block)


def symbols(block=0):
    """Block 0's symbols, and for an overlay its own on top (they win on a clash)."""
    syms = {}
    for path in [symbols_path(0)] + ([symbols_path(block)] if block else []):
        syms.update({e.name: e.addr for e in symbol_file.read(path)})
    return syms


def block_image(block):
    """(decompressed image, VRAM) of a Table0 block, from tools/extract/extract_blocks.py's output."""
    path = BLOCK0 if block == 0 else BLOCKS / ('block%d.bin' % block)
    if not path.exists():
        sys.exit('%s not found: run tools/extract/extract_blocks.py first' % path.name)
    if block == 0:
        return path.read_bytes(), BLOCK0_VRAM
    rom = next((p for p in (ROOT / 're2.z64', ROOT / 're2.n64') if p.exists()), None)
    if rom is None:
        sys.exit('re2.z64 not found: it gives the overlay load addresses')
    return path.read_bytes(), table0_entry(read_rom(rom), block)[2]


def linux_path(p):
    p = Path(p).resolve()
    return '/mnt/%s%s' % (p.drive[0].lower(), p.as_posix()[2:]) if os.name == 'nt' else str(p)


def linux(tool, *args):
    """Run a Linux tool. Path arguments are converted with linux_path."""
    args = [linux_path(a) if isinstance(a, Path) else str(a) for a in args]
    if os.name != 'nt':
        return run([os.path.expanduser(tool), *args])
    cmd = ' '.join([tool] + ["'%s'" % a for a in args])
    return run(['wsl.exe', '-e', 'bash', '-c', cmd])


def move_as_addu(asm):
    """asn64 expands move as addu; modern gas uses or."""
    return re.sub(r'^(\s+)move\s+(\$\w+),\s*(\$\w+)', r'\1addu\t\2,\3,$0', asm, flags=re.M)


def expand_divides(asm):
    """div/divu/rem/remu macros, written out as asn64 expands them."""
    return re.sub(r'^\s+(div|divu|rem|remu)\s+(\$\w+),\s*(\$\w+),\s*(\$\w+)\s*$', expand_div, asm, flags=re.M)


def expand_div(m):
    """One div/rem macro: asn64 puts the divide first and the zero check after it (an empty
    delay slot); modern gas puts the divide in the bnez delay slot."""
    op, d, s, t = m.groups()
    lines = ['%s\t$0,%s,%s' % (op.replace('rem', 'div'), s, t), 'bnez\t%s,1f' % t, 'nop', 'break\t7', '1:']
    if not op.endswith('u'):
        lines += ['li\t$at,-1', 'bne\t%s,$at,2f' % t, 'lui\t$at,0x8000', 'bne\t%s,$at,2f' % s, 'nop',
                  'break\t6', '2:']
    lines.append('%s\t%s' % ('mfhi' if op.startswith('rem') else 'mflo', d))
    return '\t.set\tnoreorder\n\t.set\tnoat\n%s\n\t.set\tat\n\t.set\treorder' % (
        '\n'.join(l if l.endswith(':') else '\t' + l for l in lines))


# No multiply is in a delay slot in the original code (0 of 1,385 mult; 33 are mult / branch / nop):
# SN's asn64 moves an integer or FP multiply out of a noreorder delay slot and leaves a nop there
# (the VR4300 multiply bug)
MULTS = {'mult', 'multu', 'dmult', 'dmultu', 'mul.s', 'mul.d'}
FP_MULTS = {'mul.s', 'mul.d'}
BRANCHES = re.compile(r'^(j|jal|jalr|jr|b|beq|bne|beqz|bnez|blez|bgtz|bltz|bgez|bltzal|bgezal|bc1t|bc1f)$')


def unfill_multiplies(asm):
    """Where cc1 filled a branch's delay slot with a multiply, move it before the branch and leave
    the slot empty, as asn64 does. (cc1 never fills one with a load or coprocessor move: 0 of the
    11,878 slots it fills in block 0, so asn64 leaving those in place never shows.)"""
    lines = asm.split('\n')
    out = []
    i = 0
    while i < len(lines):
        line = lines[i]
        # cc1's own fill: .set noreorder / .set nomacro / branch / slot / .set macro / .set reorder
        if (line.strip() == '.set\tnoreorder' and i + 5 < len(lines) and lines[i + 1].strip() == '.set\tnomacro'
                and lines[i + 4].strip() == '.set\tmacro' and lines[i + 5].strip() == '.set\treorder'):
            br, slot = ((l.split(None, 1) + ['', ''])[:2] for l in (lines[i + 2], lines[i + 3]))
            if BRANCHES.match(br[0]) and slot[0] in MULTS:
                # asn64 checks the hilo hazard with the multiply still in the slot, then moves it:
                # an mflo/mfhi among the two instructions before the branch gets no nops, so
                # those go in the noreorder block as well (gas would pad them in reorder mode)
                start = hilo_before(out)
                moved = [l for l in out[start:] if l.strip() and not l.strip().startswith('#')] if start is not None else []
                if start is not None:
                    del out[start:]
                out += [line, lines[i + 1], *moved, lines[i + 3], lines[i + 2], '\tnop', lines[i + 4], lines[i + 5]]
                i += 6
                continue
        out.append(line)
        i += 1
    return '\n'.join(out)


def real_insn(line):
    """The mnemonic of an instruction line, or None for a directive, label, comment or blank."""
    s = line.strip()
    return None if not s or s.startswith(('.', '#')) or s.endswith(':') else s.split(None, 1)[0]


def hilo_before(out):
    """Index in out of an mflo/mfhi among its last two instructions (directives and comments
    skipped, a label ends the search), or None."""
    k, seen, found = len(out), 0, None
    while k > 0 and seen < 2:
        k -= 1
        s = out[k].strip()
        if s.endswith(':'):
            break
        op = real_insn(out[k])
        if op:
            seen += 1
            if op in ('mflo', 'mfhi'):
                found = k
    return found


def literals_after_hilo(asm):
    """gas emits its pending hilo-hazard nops at a section change, so a literal block from
    literal_loads() straight after an mflo/mfhi gets two nops that asn64 (2.78, checked on
    Gfx_sprite's raw cc1 output) doesn't put there. Write such a block two instructions later
    (the load refers to it by label); the .rodata blocks stay in the order they were written."""
    lines = asm.split('\n')
    out = []
    i = 0
    while i < len(lines):
        if lines[i].strip() == '.section\t.rodata' and hilo_before(out) is not None:
            j = next(k for k in range(i, len(lines)) if lines[k].strip() == '.previous')
            block, i, n = lines[i:j + 1], j + 1, 0
            while i < len(lines) and n < 2:
                s = lines[i].strip()
                if s.startswith(('.section', '.end', '.set', '.previous')) or s.endswith(':'):
                    break
                n += real_insn(lines[i]) is not None
                out.append(lines[i])
                i += 1
            out += block
            continue
        out.append(lines[i])
        i += 1
    return '\n'.join(out)


def no_slot_filling(asm):
    """SN's asn64 (2.78, the original assembler) never fills a delay slot itself: in reorder mode
    every branch and jump gets a nop after it. gas moves the instruction before it into the slot.
    Write each such branch in noreorder with its nop."""
    out = []
    reorder = True
    for line in asm.split('\n'):
        stripped = line.strip()
        if stripped == '.set\tnoreorder':
            reorder = False
        elif stripped == '.set\treorder':
            reorder = True
        elif reorder and stripped and BRANCHES.match(stripped.split(None, 1)[0]):
            out += ['\t.set\tnoreorder', line, '\tnop', '\t.set\treorder']
            continue
        out.append(line)
    return '\n'.join(out)


def fp_multiply_nops(asm):
    """asn64 puts a nop after an FP multiply (mul.s/mul.d) that another multiply (integer or FP)
    follows, in either mode and across labels (the VR4300 multiply bug); gas doesn't."""
    out = []
    prev = ''
    for line in asm.split('\n'):
        stripped = line.strip()
        if stripped and not stripped.startswith(('.', '#')) and not stripped.endswith(':'):
            op = stripped.split(None, 1)[0]
            if prev in FP_MULTS and op in MULTS:
                out.append('\tnop')
            prev = op
        out.append(line)
    return '\n'.join(out)


def literal_loads(asm):
    """li.s/li.d: modern gas builds the constant in $at and moves it over (lui/mtc1); the
    original loads it from a literal in .rodata (lui $at, %hi / lwc1 or ldc1 %lo($at)),
    which is what l.s/l.d of a .rodata literal expand to."""
    n = 0

    def lit(m):
        nonlocal n
        n += 1
        ind, kind, reg, val = m.groups()
        size, align = ('.float', 2) if kind == 's' else ('.double', 3)
        return ('%s.section\t.rodata\n%s.align\t%d\n.Lfplit%d:\n%s%s\t%s\n%s.previous\n%sl.%s\t%s,.Lfplit%d'
                % (ind, ind, align, n, ind, size, val, ind, ind, kind, reg, n))
    return re.sub(r'^(\s+)li\.(s|d)\s+(\$f\d+),\s*(\S+)\s*$', lit, asm, flags=re.M)


def fp_compare_nops(asm):
    """The original always has an instruction between an FP compare and the bc1t/bc1f that
    tests it, as MIPS II needs (in block 0, 209 of 217 c.cond are followed by a nop); modern
    gas with -mips3 lets the branch follow at once. Put a nop between them, in noreorder so gas
    doesn't move it into the branch's delay slot."""
    lines = asm.split('\n')
    out = []
    for k, line in enumerate(lines):
        out.append(line)
        if re.match(r'^\s+c\.\w+\.(s|d)\s', line):
            nxt = next((l.strip() for l in lines[k + 1:] if l.strip() and not l.strip().startswith(('.', '#'))), '')
            if nxt.startswith('bc1'):
                out += ['\t.set\tnoreorder', '\tnop', '\t.set\treorder']
    return '\n'.join(out)


def rdata_sections(asm):
    """SN64 2.8.1 writes each local initializer and jump table as its own .rdata block, and they
    would all land in one section. Give each block a section of its own,
    so a function with two (an initializer before it and a jump table in it) has each placed where
    the original code loads it, not both at one offset from one base. literal_loads()'s float
    literals (.section .rodata) are numbered in the same sequence, so the sections' order is the
    order the data was written in."""
    k = iter(range(1 << 20))
    return re.sub(r'^\s*(\.rdata|\.section\s+\.rodata)\s*$', lambda _: '\t.section\t.rodata.r%d,"a",@progbits' % next(k),
                  asm, flags=re.M)


ASM_FIXES = (move_as_addu, expand_divides, literal_loads, literals_after_hilo, fp_compare_nops, unfill_multiplies,
             no_slot_filling, fp_multiply_nops)


def fix_asm(s, split_rodata=False):
    """Rewrite cc1 output (the file s) so that modern gas assembles it as SN's asn64 2.78 does,
    applying each of ASM_FIXES in turn, then rdata_sections() if split_rodata."""
    asm = Path(s).read_text()
    for fix in ASM_FIXES + ((rdata_sections,) if split_rodata else ()):
        asm = fix(asm)
    Path(s).write_text(asm, newline='\n')


def src_key(src):
    """src's path under src/ (block0/sound/gsm.c), or its folder and name if it is elsewhere."""
    try:
        return Path(src).resolve().relative_to(ROOT / 'src').as_posix()
    except ValueError:
        return '%s/%s' % (Path(src).parent.name, Path(src).name)


def build(src, includes, block=0, split_rodata=True):
    """Compile src; returns (.text bytes, [(function, offset, size)], [(offset, relocation, symbol)]).
    split_rodata gives each read-only data block its own section (rdata_sections): what the address
    checks want. link_block.py passes False for a file whose read-only data has its own segment,
    which keeps it as one section in file order."""
    out = ROOT / 'build' / ('block%d' % block) / 'src'
    out.mkdir(parents=True, exist_ok=True)
    i, s, o, b = (out / (src.stem + ext) for ext in ('.i', '.s', '.o', '.text.bin'))
    linux(CPP, *CPP_FLAGS, *('-I' + linux_path(d) for d in includes), src, i)
    if src_key(src) in SN272_FILES:
        linux(SN64_CC1, '--sn272', *SN272_CC1_FLAGS, i, '-o', s)
    else:
        linux(SN64_CC1, *SN64_CC1_FLAGS, i, '-o', s)
    fix_asm(s, split_rodata)
    linux(AS, *AS_FLAGS, s, '-o', o)
    # gas aligns .text and .data to 16 and .rodata to 8; the original files follow each other on 4
    # (block 21's em2a code at 0xF2C, block 22's em2b read-only data at 0x4314, block 9's diespr
    # data at 0x3344)
    # (each .rodata block of 2.8.1's output is a section of its own, rdata_sections(): 4 as well, so the
    # linker never pads one; their alignment within the file comes from their .align lines)
    sections = linux(READELF, '-S', '-W', o)
    rodata_secs = sorted(set(re.findall(r'\]\s+(\.rodata[\w.]*)\s', sections)))
    bss = ['--set-section-alignment', '.bss=4'] if re.search(r'\]\s+\.bss\s', sections) else []
    linux(OBJCOPY, '--set-section-alignment', '.text=4', '--set-section-alignment', '.data=4', *bss,
          *[a for sec in rodata_secs or ['.rodata'] for a in ('--set-section-alignment', '%s=4' % sec)], o)
    linux(OBJCOPY, '-O', 'binary', '-j', '.text', o, b)
    text_size = b.stat().st_size
    # a function runs to the next one
    starts = []
    for line in linux(NM, '--defined-only', o).splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in 'Tt' and parts[2] not in ('gcc2_compiled.', '__gnu_compiled_c'):
            starts.append((int(parts[0], 16), parts[2]))
    starts.sort()
    text = b.read_bytes()
    funcs = []
    for k, (off, name) in enumerate(starts):
        end = starts[k + 1][0] if k + 1 < len(starts) else text_size
        # drop section padding: GCC functions end with jr $ra and its delay slot
        ret = text.rfind(JR_RA_BYTES, off, end)
        while ret > off and (ret - off) % 4:
            ret = text.rfind(JR_RA_BYTES, off, ret)
        funcs.append((name, off, (ret + 8 if ret >= off else end) - off))
    relocs = []
    section = None
    for line in linux(READELF, '-r', '-W', o).splitlines():
        m = re.match(r"Relocation section '([^']+)'", line)
        if m:
            section = m.group(1)
            continue
        parts = line.split()
        if section == '.rel.text' and len(parts) >= 5 and parts[2].startswith('R_MIPS_'):
            relocs.append((int(parts[0], 16), parts[2], parts[4]))
    return b.read_bytes(), funcs, relocs


def words(data):
    return list(struct.unpack('>%dI' % (len(data) // 4), data))


def sext16(x):
    return x - 0x10000 if x & 0x8000 else x


def check(name, built, orig, base, relocs, syms, data_syms, obj, local, func_off):
    """Compare one function; returns None on a match, or a description of the first problem.

    obj names the object, so its section symbols (.rodata+N) are kept apart from other
    objects'; local maps .text offsets to this object's functions, for calls within it, and
    func_off is this function's own offset in .text."""
    bw, ow = words(built), words(orig)
    if not bw:
        return 'built function is empty'
    if len(bw) != len(ow):
        return 'size 0x%X, original has 0x%X' % (len(built), len(orig))
    mask = [0xffffffff] * len(bw)
    for off, kind, sym in relocs:
        mask[off // 4] = 0xfc000000 if kind == 'R_MIPS_26' else 0xffff0000
    for k, (b, o) in enumerate(zip(bw, ow)):
        if b & mask[k] != o & mask[k]:
            return 'first difference at +0x%X (0x%08X): %08X, original %08X' % (k * 4, base + k * 4, b, o)
    found = []
    hi = {}
    # every HI16 of a symbol by its field: in a loop, a LO16's HI16 can come after it in code order,
    # and HI16s with the same field (the same addend) can't be told apart from the object alone
    his = defaultdict(list)
    for off, kind, sym in relocs:
        if kind == 'R_MIPS_HI16':
            his[sym, bw[off // 4] & 0xffff].append(off // 4)
    alternatives = {}
    # in code order: gas lists each HI16 next to its first LO16, which can come after other
    # LO16s that pair with an earlier HI16 of the same symbol (a %hi reused around a loop)
    for off, kind, sym in sorted(relocs, key=lambda r: r[0]):
        k = off // 4
        if kind == 'R_MIPS_26' and sym == '.text':
            dest = (bw[k] & 0x3ffffff) << 2
            target = 0x80000000 | (ow[k] & 0x3ffffff) << 2
            if bw[k] >> 26 == 2 and func_off <= dest < func_off + len(built):
                # SN64 emits j .Llabel for jumps inside a function
                if target != base + dest - func_off:
                    return 'j at +0x%X lands on 0x%08X, expected 0x%08X' % (off, target, base + dest - func_off)
                continue
            if dest not in local:
                return 'call at +0x%X into .text+0x%X, which starts no function' % (off, dest)
            sym = local[dest]
        elif sym.startswith('.'):
            sym = '%s:%s:%s' % (obj, name, sym)  # a module file holds only some of its functions' data
        if kind == 'R_MIPS_26':
            target = 0x80000000 | (ow[k] & 0x3ffffff) << 2
            if sym in syms:
                if syms[sym] != target:
                    return 'call to %s lands on 0x%08X, expected 0x%08X' % (sym, target, syms[sym])
            else:
                found.append((sym, target - ((bw[k] & 0x3ffffff) << 2)))
        elif kind == 'R_MIPS_HI16':
            hi[sym] = k
        elif kind == 'R_MIPS_LO16':
            if sym not in hi:
                return 'LO16 for %s at +0x%X has no HI16' % (sym, off)
            h = hi[sym]
            addend = ((bw[h] & 0xffff) << 16) + sext16(bw[k] & 0xffff)
            target = ((ow[h] & 0xffff) << 16) + sext16(ow[k] & 0xffff)
            found.append((sym, (target - addend) & 0xffffffff))
            alternatives[len(found) - 1] = {((ow[a] & 0xffff) << 16) + sext16(ow[k] & 0xffff) - addend & 0xffffffff
                                            for a in his[sym, bw[h] & 0xffff]}
        else:
            return 'unhandled relocation %s at +0x%X' % (kind, off)
    for i, (sym, addr) in enumerate(found):
        # a known symbol must resolve to its address: a wrong struct layout would
        # otherwise match, with every field access off by the same amount
        if sym in syms and syms[sym] != addr:
            if syms[sym] not in alternatives.get(i, ()):
                return '%s resolves to 0x%08X, expected 0x%08X' % (sym, addr, syms[sym])
            found[i] = (sym, syms[sym])
    for sym, addr in found:
        data_syms[sym].add(addr)
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-I', dest='includes', action='append', default=[], help='extra include directory')
    ap.add_argument('--block', type=int, default=0, help='Table0 block to build (default 0)')
    ap.add_argument('--update-symbols', action='store_true',
                    help='add the data and function addresses derived from matching functions '
                         'to symbol_addrs.txt (and, for an overlay, its own symbol file)')
    ap.add_argument('--all', action='store_true',
                    help='check block 0 and every block with a src/block<N>/, print a summary, and '
                         'exit non-zero if any of them fails')
    ap.add_argument('files', nargs='*', type=Path)
    args = ap.parse_args()
    if args.all:
        sys.exit(check_all(args.update_symbols))
    original, vram = block_image(args.block)
    syms = symbols(args.block)
    files = [f.resolve() for f in args.files] or sorted((ROOT / 'src' / ('block%d' % args.block)).rglob('*.c'))
    data_syms = defaultdict(set)
    ok = bad = conflicts = 0
    for src in files:
        text, funcs, relocs = build(src, [Path(d).resolve() for d in args.includes], args.block)
        for name, off, size in funcs:
            if name not in syms:
                print('?    %s/%s: no address in symbol_addrs.txt' % (src.stem, name))
                continue
            base = syms[name]
            rom = base - vram
            if not 0 <= rom < len(original):
                print('?    %s/%s: 0x%08X is outside block %d' % (src.stem, name, base, args.block))
                continue
            own = [(o - off, kind, sym) for o, kind, sym in relocs if off <= o < off + size]
            local = {o: n for n, o, _ in funcs}
            problem = check(name, text[off:off + size], original[rom:rom + size], base, own, syms, data_syms,
                            src.stem, local, off)
            if problem:
                print('DIFF %s/%s: %s' % (src.stem, name, problem))
                bad += 1
            else:
                print('OK   %s/%s (0x%X bytes at 0x%08X)' % (src.stem, name, size, base))
                ok += 1
    derived = {}
    for sym, addrs in sorted(data_syms.items()):
        if sym in syms:
            addrs = addrs | {syms[sym]}
        if len(addrs) > 1:
            print('CONFLICT %s: used as %s' % (sym, ', '.join('0x%08X' % a for a in sorted(addrs))))
            conflicts += 1
        else:
            print('     %s = 0x%08X' % (sym, next(iter(addrs))))
            if ':' not in sym:  # section symbols like pc_sys:.rodata have no name to give
                derived[sym] = next(iter(addrs))
    print('%d/%d functions match' % (ok, ok + bad) + (', %d symbol conflicts' % conflicts if conflicts else ''))
    if args.update_symbols and not conflicts:
        own = {s: a for s, a in derived.items() if args.block and vram <= a < vram + len(original)}
        update_symbols({s: a for s, a in derived.items() if s not in own}, 0)
        if own:
            update_symbols(own, args.block)
    sys.exit(1 if bad or conflicts else 0)


def check_all(update):
    """Run the check for every block that has C, in parallel unless symbols are being updated
    (overlays can write to symbol_addrs.txt too). Returns the exit status."""
    blocks = sorted(int(d.name[5:]) for d in (ROOT / 'src').glob('block*')
                    if d.name[5:].isdigit() and any(d.rglob('*.c')))

    def one(block):
        cmd = [sys.executable, str(Path(__file__).resolve()), '--block', str(block)]
        r = subprocess.run(cmd + (['--update-symbols'] if update else []), cwd=ROOT,
                           capture_output=True, text=True)
        out = r.stdout + r.stderr
        m = re.search(r'^(\d+)/(\d+) functions match(?:, (\d+) symbol conflicts)?', out, re.M)
        diffs = re.findall(r'^DIFF (\S+)', out, re.M)
        if not m:
            last = [l for l in out.splitlines() if l.strip()][-1:] or ['no output']
            return block, None, None, 0, diffs, last[0][:70]
        return block, int(m.group(1)), int(m.group(2)), int(m.group(3) or 0), diffs, ''

    if update:
        results = [one(b) for b in blocks]
    else:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(max(1, (os.cpu_count() or 2) // 2)) as pool:
            results = list(pool.map(one, blocks))
    failed = 0
    total_ok = total = 0
    for block, ok, n, conflicts, diffs, error in results:
        modules = ' '.join(sorted(p.stem for p in (ROOT / 'src' / ('block%d' % block)).rglob('*.c')))
        if ok is None:
            status = 'BUILD FAILED: ' + error
        elif ok < n or conflicts:
            status = 'FAIL' + (' (%d symbol conflicts)' % conflicts if conflicts else '')
            status += ''.join('\n          DIFF ' + d for d in diffs)
        else:
            status = 'ok'
        failed += status != 'ok'
        total_ok += ok or 0
        total += n or 0
        print('block %-3d %-28s %9s  %s' % (block, modules[:28], '%s/%s' % (ok, n) if ok is not None else '-', status))
    print('%d/%d functions match in %d blocks%s' % (total_ok, total, len(blocks),
                                                    ', %d blocks failing' % failed if failed else ''))
    return 1 if failed else 0


def update_symbols(derived, block):
    """Add derived symbols whose names are new to a block's symbol file."""
    path = symbols_path(block)
    entries = symbol_file.read(path)
    new = []
    for name, addr in derived.items():
        new.append(symbol_file.Entry(name, addr))
    added = symbol_file.merge(entries, new, new_addresses_only=False)
    symbol_file.write(path, entries)
    print('%s: %d symbols (%d new)' % (path.name, len(entries), added))


if __name__ == '__main__':
    main()
