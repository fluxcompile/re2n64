#!/usr/bin/env python3
"""
Show how much of each code block has been decompiled, by function count and by size.

A function counts once check_match.py confirms its C matches. Block 0 is also broken down by
source file. The boot program (src/boot/, lib/ultralib/, asm/boot/) is counted from the ROM link,
so run make first.

Usage:
    python tools/decomp/progress.py            in block order
    python tools/decomp/progress.py --sort     most complete first
"""

import re
import subprocess
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path

sys.path[:0] = [str(d) for d in Path(__file__).resolve().parents[1].iterdir() if d.is_dir()]  # the other tools/ groups

from check_match import BLOCKS, ROOT, symbols, symbols_path

CHECKER_OK = re.compile(r'^OK +(\w+)/(\w+) \(0x([0-9A-F]+) bytes', re.M)
MODULE_TAG = re.compile(r'\bmodule=(\w+)')


@dataclass
class Progress:
    """How much of a set of functions matches, by count and by code size."""
    matched_functions: int = 0
    total_functions: int = 0
    matched_bytes: int = 0
    total_bytes: int = 0

    def add(self, size, is_matched):
        self.total_functions += 1
        self.total_bytes += size
        if is_matched:
            self.matched_functions += 1
            self.matched_bytes += size

    def __iadd__(self, other):
        self.matched_functions += other.matched_functions
        self.total_functions += other.total_functions
        self.matched_bytes += other.matched_bytes
        self.total_bytes += other.total_bytes
        return self

    @property
    def function_percent(self):
        return 100 * self.matched_functions / self.total_functions if self.total_functions else 0.0

    @property
    def byte_percent(self):
        return 100 * self.matched_bytes / self.total_bytes if self.total_bytes else 0.0

    def columns(self):
        """The 'functions' and 'code bytes' columns, each with its own percentage."""
        return '%7d / %-5d %5.1f%%  %9d / %-9d %5.1f%%' % (
            self.matched_functions, self.total_functions, self.function_percent,
            self.matched_bytes, self.total_bytes, self.byte_percent)


@dataclass
class BlockResult:
    block: int
    functions: dict  # {address: (name, size in bytes)}: every function in the block
    matched: dict    # {name: (src/ file, size in bytes)}: the ones the checker accepts
    problem: str = None  # 'build failed' or 'has mismatches'
    progress: Progress = field(init=False)

    def __post_init__(self):
        self.progress = Progress(len(self.matched), len(self.functions),
                                 sum(size for _, size in self.matched.values()),
                                 sum(size for _, size in self.functions.values()))


# ---------------------------------------------------------------------------
# Gathering

def block_functions(block, matched):
    """{function address: (name, size in bytes)} of a block's code: the matching C functions
    the symbol files give an address."""
    functions = {}
    addresses = symbols(block)
    for name, (_, size) in matched.items():
        if name in addresses:
            functions.setdefault(addresses[name], (name, size))
    return functions


def verified_functions(block):
    """Run the checker on src/block<N>/: ({name: (src/ file, size)} of the matching
    functions, and a problem description or None)."""
    if not any((ROOT / 'src' / ('block%d' % block)).rglob('*.c')):
        return {}, None
    checker = subprocess.run([sys.executable, str(ROOT / 'tools' / 'decomp' / 'check_match.py'), '--block', str(block)],
                             cwd=ROOT, capture_output=True, text=True, stdin=subprocess.DEVNULL)
    output = checker.stdout
    matched = {name: (src_file, int(size, 16)) for src_file, name, size in CHECKER_OK.findall(output)}
    if not re.search(r'functions match', output):
        return matched, 'build failed'
    if re.search(r'^(DIFF|CONFLICT)', output, re.M):
        return matched, 'has mismatches'
    return matched, None


def check_block(block):
    matched, problem = verified_functions(block)
    return BlockResult(block, block_functions(block, matched), matched, problem)


def extracted_blocks():
    return sorted(int(path.stem[5:]) for path in BLOCKS.glob('block*.bin') if path.stem[5:].isdigit())


BOOT_PARTS = (('game code', 'build/src/boot/'), ('libultra', 'build/lib/ultralib/'))
BOOT_ASM_DIR = 'build/asm/boot/'
BOOT_ASM = [0, 0]  # (functions, bytes) of asm/boot/, which progress leaves out
MAP_TEXT = re.compile(r'^ \.text\s+0x[0-9a-f]+\s+0x([0-9a-f]+) (build/\S+\.o)$', re.M)
EXPECTED_HASH = re.compile(r'^EXPECTED_HASH := (\w+)', re.M)


def object_functions(obj):
    """The offsets of an object's functions in its .text: FUNC symbols, and the global ones
    of ultralib's asm and asm/boot/ (OBJECT or NOTYPE)."""
    sections = subprocess.run(['readelf', '-SW', str(obj)], capture_output=True, text=True, check=True).stdout
    text = {m.group(1) for m in re.finditer(r'\[\s*(\d+)\] \.text ', sections)}
    offsets = set()
    symbols = subprocess.run(['readelf', '-sW', str(obj)], capture_output=True, text=True, check=True).stdout
    for line in symbols.splitlines():
        fields = line.split()
        if len(fields) >= 8 and fields[6] in text and (
                fields[3] == 'FUNC' or (fields[4] in ('GLOBAL', 'WEAK') and fields[3] != 'SECTION')):
            offsets.add(int(fields[1], 16))
    return sorted(offsets)


def boot_progress():
    """{part: Progress} for the boot program's code, from the ROM link (build/residentevilii.map):
    the game's C (src/boot/) and libultra (lib/ultralib/), matched when the built ROM matches;
    otherwise a string saying why there are no figures. asm/boot/ is left out (only tallied in
    BOOT_ASM): it is hand-written code, and libgcc's division, whose original source and compiler
    are not known, so it can't be called unfinished C."""
    import hashlib
    rom, link_map = ROOT / 'build' / 'residentevilii.z64', ROOT / 'build' / 'residentevilii.map'
    if not rom.exists() or not link_map.exists():
        return 'not built: run make'
    if hashlib.sha1(rom.read_bytes()).hexdigest() != EXPECTED_HASH.search((ROOT / 'Makefile').read_text()).group(1):
        return 'the built ROM does not match: run make verify'
    parts = {title: Progress() for title, _ in BOOT_PARTS}
    for size, obj in MAP_TEXT.findall(link_map.read_text()):
        size = int(size, 16)
        if obj.startswith(BOOT_ASM_DIR):
            BOOT_ASM[0] += len(object_functions(ROOT / obj))
            BOOT_ASM[1] += size
            continue
        title = next((title for title, prefix in BOOT_PARTS if obj.startswith(prefix)), None)
        if title is None:
            continue
        offsets = object_functions(ROOT / obj)
        if offsets:
            offsets[0] = 0  # any bytes before the first symbol go with it
        ends = offsets[1:] + [size]
        for start, end in zip(offsets, ends):
            parts[title].add(end - start, True)
    return parts


def block0_progress_by_file(result):
    """{source file: Progress} for block 0: each function counts toward its src/ file."""
    by_file = defaultdict(Progress)
    for name, size in result.functions.values():
        by_file[result.matched[name][0]].add(size, True)
    return by_file


def overlay_name(block):
    """'main' for block 0; otherwise the module most of the block's named functions are in."""
    if block == 0:
        return 'main'
    path = symbols_path(block)
    modules = MODULE_TAG.findall(path.read_text()) if path.exists() else []
    if not modules:
        return '?'
    return max(sorted(set(modules)), key=modules.count)  # a tie goes to the first by name


# ---------------------------------------------------------------------------
# Printing

def print_block0_files(by_file, most_complete_first):
    def order(src_file):
        return -by_file[src_file].byte_percent if most_complete_first else 0, src_file

    print('block 0 by source file')
    print('%-16s %22s  %28s' % ('file', 'functions', 'code bytes'))
    for src_file in sorted(by_file, key=order):
        print('%-16s %s' % (src_file[:16], by_file[src_file].columns()))


def print_blocks(results):
    print('%-5s %-9s %22s  %28s' % ('block', 'overlay', 'functions', 'code bytes'))
    for result in results:
        note = '  (%s)' % result.problem if result.problem else ''
        print('%-5d %-9s %s%s' % (result.block, overlay_name(result.block), result.progress.columns(), note))


def print_boot(boot):
    print('%-15s %22s  %28s' % ('boot program', 'functions', 'code bytes'))
    if isinstance(boot, str):
        print('  (%s)' % boot)
        return
    for title, progress in boot.items():
        print('%-15s %s' % (title, progress.columns()))
    print('(not counted: asm/boot/, %d functions, 0x%X bytes: hand-written entry.s, cop0.s and exceptasm.s, '
          'and libgcc\'s division, whose source and compiler are unknown)' % tuple(BOOT_ASM))


def print_totals(results, boot):
    groups = (('main', lambda r: r.block == 0), ('overlays', lambda r: r.block != 0), ('total', lambda r: True))
    for title, in_group in groups:
        total = Progress()
        for result in filter(in_group, results):
            total += result.progress
        if title == 'total' and not isinstance(boot, str):
            boot_total = Progress()
            for progress in boot.values():
                boot_total += progress
            print('%-15s %s' % ('boot', boot_total.columns()))
            total += boot_total
        print('%-15s %s' % (title, total.columns()))
    print('(matched functions are those tools/decomp/check_match.py verifies; the boot program\'s are the '
          'ones built from source, in a ROM that matches)')


def main():
    most_complete_first = '--sort' in sys.argv
    blocks = extracted_blocks()
    if not blocks:
        sys.exit('no blocks in %s: run tools/extract/extract_blocks.py re2.z64 --all first' % BLOCKS)
    with ThreadPoolExecutor(4) as pool:
        results = [r for r in pool.map(check_block, blocks) if r.functions]
    if most_complete_first:
        results.sort(key=lambda r: -r.progress.byte_percent)

    # block 0's detail first, so the per-block overview and totals end the output
    block0 = next(r for r in results if r.block == 0)
    print_block0_files(block0_progress_by_file(block0), most_complete_first)
    print()
    print_blocks(results)
    print()
    boot = boot_progress()
    print_boot(boot)
    print()
    print_totals(results, boot)


if __name__ == '__main__':
    main()
