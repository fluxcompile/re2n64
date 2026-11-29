#!/usr/bin/env python3
"""
List the ROM's data files, find where the code loads them, or save one to disk.

Every data file (pictures, sounds, movies, room data, text) has an id. NOTES.md ("Table 1 - The
Data File Table") describes the table and the ways files are stored.

Usage:
    python tools/extract/rom_files.py list [ROM]            every file: id, where it is, its type
    python tools/extract/rom_files.py map [ROM]             the ROM's file ranges, neighbors of one type merged
    python tools/extract/rom_files.py refs [ROM]            the code that loads a file by a fixed id
    python tools/extract/rom_files.py dump ID OUT [ROM]     save one file (unpacked) to OUT

ROM defaults to re2.z64. `map` and `refs` read the built blocks, so run `make` first.
"""

import re
import struct
import subprocess
import sys
import zlib
from collections import Counter, namedtuple
from pathlib import Path

sys.path[:0] = [str(d) for d in Path(__file__).resolve().parents[1].iterdir() if d.is_dir()]  # the other tools/ groups

from check_match import ROOT
from rom import read_rom

DEFAULT_ROM = ROOT / 're2.z64'
BLOCK0_BIN = ROOT / 'build/blocks/block0.bin'
BLOCK0_ELF = ROOT / 'build/block0/link/block.elf'

FILE_TABLE = 0xC8624
FILE_TABLE_HEADER = 0x28

# how a file is stored: the codec in its footer
STORED_PLAIN = 0x1
STORED_RUNS = 0x2
STORED_RUNS_16 = 0x4
STORED_ZLIB = 0x10
CODEC_NAMES = {STORED_PLAIN: 'plain', STORED_RUNS: 'runs', STORED_RUNS_16: 'runs16', STORED_ZLIB: 'zlib'}

# the functions that load a file, and the argument that holds the file id
LOADERS = {
    'File_read': 'a0',
    'func_80004EC4': 'a0',
    'File_read_top': 'a0',
    'Kan_unpack': 'a0',
    'func_800479C8': 'a2',  # loads a picture
    'Bg_request': 'a0',     # chooses the background picture to show
}

RomFile = namedtuple('RomFile', 'id start size codec unpacked_size')


def files(rom):
    """Every data file that has contents, in id order."""
    count, = struct.unpack_from('>I', rom, FILE_TABLE)
    found = []
    for file_id in range(count):
        offset, size = struct.unpack_from('>II', rom, FILE_TABLE + FILE_TABLE_HEADER + 8 * file_id)
        if size == 0:
            continue
        start = FILE_TABLE + offset
        footer = start + size + (size & 1)  # the footer starts at an even address
        codec, _, unpacked_size = struct.unpack_from('>HHI', rom, footer)
        found.append(RomFile(file_id, start, size, codec, unpacked_size))
    return found


def load(rom_path=DEFAULT_ROM):
    """(the ROM, {file id: RomFile})."""
    rom = read_rom(rom_path)
    return rom, {file.id: file for file in files(rom)}


def unpack_runs(data, size):
    """Undo the byte run-length coding: a count below 0x80 copies that many bytes, above repeats the next one."""
    out = bytearray()
    i = 0
    while len(out) < size and i < len(data):
        count = data[i]
        i += 1
        if count < 0x80:
            out += data[i:i + count]
            i += count
        else:
            out += bytes(data[i:i + 1]) * (0x100 - count)
            i += 1
    return bytes(out)


def unpack_runs_16(data, size):
    """The same run-length coding, counting in 16-bit values: a positive count copies, a negative one repeats."""
    out = bytearray()
    i = 0
    while len(out) < size and i + 2 <= len(data):
        count, = struct.unpack_from('>h', data, i)
        i += 2
        if count > 0:
            out += data[i:i + 2 * count]
            i += 2 * count
        elif count < 0:
            out += bytes(data[i:i + 2]) * -count
            i += 2
        else:
            break
    return bytes(out[:size])


def unpack(rom, file):
    """The file's contents, or None if it is stored in a way this tool can't read."""
    data = rom[file.start:file.start + file.size]
    if file.codec == STORED_PLAIN:
        return data
    if file.codec == STORED_RUNS:
        return unpack_runs(data, file.unpacked_size)
    if file.codec == STORED_RUNS_16:
        return unpack_runs_16(data, file.unpacked_size)
    if file.codec == STORED_ZLIB:
        return zlib.decompress(data)
    return None


def kind(data):
    """A short description of what the file holds, guessed from its contents."""
    if data is None:
        return '?'
    if data.startswith(b'\xff\xd8\xff'):
        return 'jpeg'
    if data.startswith(b'\x00\x00\x01\xb3'):
        return 'm2v'
    if data.startswith(b'MORT'):
        return 'mort'
    if len(data) >= 0x14:
        image_format, width, height, _, _ = struct.unpack_from('>5I', data)
        fits = len(data) >= 0x14 + width * height // 2
        if image_format in (0, 1, 0xFF) and 0 < width <= 1024 and 0 < height <= 1024 and fits:
            return 'image %dx%d' % (width, height)
    if data and all(c in b'\r\n\t' or 0x20 <= c < 0x7F for c in data):
        return 'text'  # a page of a document in the game
    return ''


# objdump -M no-aliases listings: a constant is always `addiu reg,zero,N` or `ori reg,zero,N`
FUNCTION = re.compile(r'^[0-9a-f]{8} <(\w+)>:$')
INSTRUCTION = re.compile(r'^([0-9a-f]{8}):\s+(\w+)\s*(.*)$')
SET_CONSTANT = re.compile(r'^(\w+),zero,(-?\d+|0x[0-9a-f]+)$')
CALLED = re.compile(r'^[0-9a-f]+ <(\w+)>$')
BRANCH_TO = re.compile(r'([0-9a-f]{8}) <[^>]*>$')


def linked_blocks():
    """(block, linked ELF, section) for the boot code and every block that has been built."""
    found = [('boot', ROOT / 'build/residentevilii.elf', '.boot')]
    for elf in sorted((ROOT / 'build').glob('block*/link/block.elf'), key=lambda p: int(p.parts[-3][5:])):
        found.append((elf.parts[-3], elf, None))
    return [b for b in found if b[1].exists()]


def disassembly(elf, section):
    command = ['mips-linux-gnu-objdump', '-d', '-M', 'no-aliases', '--no-show-raw-insn', str(elf)]
    if section:
        command[2:2] = ['-j', section]
    return subprocess.run(command, capture_output=True, text=True, check=True).stdout.split('\n')


def branch_targets(lines):
    """Every address a branch or jump goes to: code arrives there with unknown registers."""
    targets = set()
    for line in lines:
        instruction = INSTRUCTION.match(line.strip())
        if instruction and instruction.group(2)[0] in 'bj' and instruction.group(2) not in ('jal', 'jalr', 'jr'):
            target = BRANCH_TO.search(instruction.group(3))
            if target:
                targets.add(target.group(1))
    return targets


def refs():
    """Every call to a loader whose file id is a fixed number in the code.

    Gives (block, function, address, loader, file id). Ids that are worked out while the game
    runs (from tables, for example) can't be found this way. Reads the linked blocks, so it sees
    the matched C as well as the functions still in asm.
    """
    found = []
    for block, elf, section in linked_blocks():
        lines = disassembly(elf, section)
        targets = branch_targets(lines)
        function = None
        constants = {}  # register: the number it was last set to
        pending = None  # a call whose delay slot hasn't been read yet: (address, the function or None)
        for line in lines:
            line = line.strip()
            header = FUNCTION.match(line)
            if header:
                function, constants, pending = header.group(1), {}, None
                continue
            instruction = INSTRUCTION.match(line)
            if not instruction:
                continue
            address, op, args = instruction.groups()
            if address in targets and not pending:
                constants = {}
            constant = SET_CONSTANT.match(args)
            if op in ('addiu', 'ori') and constant:
                constants[constant.group(1)] = int(constant.group(2), 0)
            else:
                written = re.match(r'(\w+),', args)
                if written:
                    constants.pop(written.group(1), None)
            if pending:
                # the delay slot runs before the call, so it can still set the id
                call_address, called = pending
                pending = None
                if called in LOADERS and LOADERS[called] in constants:
                    found.append((block, function, call_address.upper(), called, constants[LOADERS[called]]))
                constants = {}  # a call can change any register
                continue
            if op in ('jal', 'jalr'):
                called = CALLED.match(args) if op == 'jal' else None
                pending = (address, called.group(1) if called else None)
    return found


# files the room tables don't name but whose role is known (NOTES.md, "MORT Block Format")
KNOWN = {
    0x07BB: 'movie audio (MORT)',
    0x07BC: 'MusyX SND_PROJ',
    0x07BD: 'MusyX SND_POOL',
    0x07BE: 'MusyX SND_SMPDIR',
    0x07BF: 'MusyX samples',
}


def elf_section(path, name):
    """(address, bytes) of one section of a 32-bit big-endian ELF."""
    elf = path.read_bytes()
    shoff, = struct.unpack_from('>I', elf, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('>HHH', elf, 0x2E)
    headers = [struct.unpack_from('>IIIIII', elf, shoff + i * shentsize) for i in range(shnum)]
    names = headers[shstrndx][4]
    for sh_name, _, _, addr, offset, size in headers:
        if elf[names + sh_name:elf.index(b'\0', names + sh_name)].decode() == name:
            return addr, elf[offset:offset + size]
    raise KeyError(name)


def data_symbols():
    """{symbol: its values} for block 0's code and data in the linked block: each value a halfword, or
    ('ptr', symbol) for a word that is a symbol's address. A symbol runs to the next one."""
    base, data = elf_section(BLOCK0_ELF, '.block')
    nm = subprocess.run(['mips-linux-gnu-nm', '-n', str(BLOCK0_ELF)], capture_output=True, text=True, check=True)
    symbols = []
    for line in nm.stdout.splitlines():
        parts = line.split()
        if len(parts) == 3 and base <= int(parts[0], 16) < base + len(data):
            symbols.append((int(parts[0], 16), parts[2]))
    at = {address: name for address, name in reversed(symbols)}  # the first name at an address
    ends = [address for address, _ in symbols[1:]] + [base + len(data)]
    found = {}
    for (address, name), end in zip(symbols, ends):
        values = found.setdefault(name, [])
        for i in range(address - base, end - base - 1, 2):
            if i % 4 == 0 and i + 4 <= end - base:
                word, = struct.unpack_from('>I', data, i)
                if word in at:
                    values.append(('ptr', at[word]))
                    continue
            elif i % 4 == 2 and values and isinstance(values[-1], tuple):
                continue  # the low half of a pointer
            values.append(struct.unpack_from('>H', data, i)[0])
    return found


def halfwords(symbols, name):
    return [v for v in symbols.get(name, []) if isinstance(v, int)]


def reachable(symbols, name, seen=None):
    """Every halfword in a table and the tables it points to."""
    seen = set() if seen is None else seen
    if name in seen:
        return []
    seen.add(name)
    out = []
    for v in symbols.get(name, []):
        out += reachable(symbols, v[1], seen) if isinstance(v, tuple) else [v]
    return out


# tables of file ids in block 0, each read by one loader that names what it loads
ID_TABLES = [
    ('D_8010DBC0', 'player model (TM3)'),            # Pl_load (player.c)
    ('D_8010DB80', 'animation (SEQ)'),
    ('D_8010DBA0', 'joints (KAN)'),
    ('D_800EB1E8', 'enemy morph data (SABUN)'),      # Emd_load (em_set.c)
    ('Item_img_file', 'item picture (ITP)'),         # sce2.c, st_sub00.c
    ('D_80132018', 'door model (DOOR_MDL)'),         # door.c
    ('D_80131FA8', 'door script (DOOR_SCD)'),
    ('D_80115FD8', 'sound (CORE EDH)'),              # snd.c
    ('D_80115E64', 'sound (ARMS EDT)'),
    ('D_80116000', 'sound (DOOR EDH)'),
    ('D_80116F68', 'sound (ENEM EDT)'),              # Snd_sys_enem_set
    ('Esp_file_tbl', 'effect (EFF)'),                # Esp_data_set0
    ('D_801124D4', 'room texture (E64)'),            # Set_room
]
POINTER_TABLES = [
    ('D_80110CD0', 'weapon model (WEP TM3)'),        # pl_wep.c: one table per player
    ('D_80110D50', 'animation (SEQ)'),
    ('D_80110D90', 'joints (KAN)'),
]


def code_types(table):
    """{file id: what it is} from the id tables the code loads through (NOTES.md, "Table 1")."""
    symbols = data_symbols()
    found = {}

    def put(ids, name):
        for file_id in ids:
            if file_id in table:
                found.setdefault(file_id, name)

    # Emd_load: an enemy's (Tmd, File) pair is at [(Id - 0x10) * 4 + 2] of one of four tables (by scenario and
    # player); D_80126C80[File + 1] to [File + 6] are its three SEQ/KAN pairs and [File + 7] its EMD
    emd = halfwords(symbols, 'D_80126C80')
    for name in ('Emd_set_tbl_a', 'Emd_set_tbl_b', 'Emd_set_tbl_a_pl14', 'Emd_set_tbl_bonus'):
        pairs = halfwords(symbols, name)
        for k in range(2, len(pairs) - 1, 4):
            start = pairs[k + 1]
            if start + 7 < len(emd):
                put([emd[start + 7]], 'enemy model (EMD)')
                put(emd[start + 1:start + 7:2], 'animation (SEQ)')
                put(emd[start + 2:start + 7:2], 'joints (KAN)')
    # PresetObjectGT3_neo: texture sets, each a width W, a height H and W x H texture ids (W or H 0: empty)
    textures = halfwords(symbols, 'D_801275C0')
    k = 0
    while k + 2 <= len(textures):
        w, h = textures[k], textures[k + 1]
        if w and h:
            put(textures[k + 2:k + 2 + w * h], 'model texture (T64)')
        k += 2 + w * h
    for name, what in ID_TABLES:
        put(halfwords(symbols, name), what)
    for name, what in POINTER_TABLES:
        put([v for v in reachable(symbols, name) if v], what)
    # Set_room's object models: for each scenario, stage and room a count, then (OMD id, texture set) pairs
    models = reachable(symbols, 'D_8012BA84')
    for k in range(len(models) - 1):
        if models[k] >= 0x1E00 and models[k + 1] < len(textures):
            put([models[k]], 'room object model (OMD)')
    # the room music records hold song numbers (below 0x0700) and song file ids
    put([v for v in halfwords(symbols, 'Room_bgm_pkt') + halfwords(symbols, 'Room_bgm_sub_pkt')
         if 0x0700 <= v < 0xFFFF], 'music (SONG)')
    return found


def types(rom, table):
    """{file id: what it is}, from block 0's room and background tables, KNOWN, the code's id tables and the
    contents."""
    import rooms  # rooms imports this module

    block0 = BLOCK0_BIN.read_bytes()
    found = {}
    room_keys = set()
    for name, address, _ in rooms.SECTIONS:
        section = 'SCD init' if name == 'SCD (X)' else name
        for key, file_id in rooms.room_ids(block0, address).items():
            room_keys.add(key)
            if file_id in table:
                found.setdefault(file_id, 'room ' + section)
    for ids in rooms.bg_ids(block0).values():
        for file_id in ids:
            found.setdefault(file_id, 'room background (JPEG)')
    for key in sorted(room_keys):
        for file_id in rooms.pr2_ids(block0, *key):
            if file_id in table:
                found.setdefault(file_id, 'room PR2')
    found.update(KNOWN)
    for file_id, what in code_types(table).items():
        found.setdefault(file_id, what)
    for file in table.values():
        if file.id in found:
            continue
        what = kind(unpack(rom, file))
        if what.startswith('image'):
            what = 'image'
        found[file.id] = {'jpeg': 'JPEG (other)', 'm2v': 'movie (M2V)', 'image': 'image',
                          'text': 'text'}.get(what, 'not identified')
    return found


def print_map(rom, table):
    """The files in ROM order, neighbors of one type merged into one range."""
    what = types(rom, table)
    runs = []  # [start, end, type, ids, codecs]
    for file in sorted(table.values(), key=lambda f: f.start):
        end = file.start + file.size + (file.size & 1) + 8  # with its footer
        if runs and runs[-1][2] == what[file.id] and file.start <= runs[-1][1] + 2:
            runs[-1][1] = max(runs[-1][1], end)
            runs[-1][3].append(file.id)
            runs[-1][4][file.codec] += 1
        else:
            runs.append([file.start, end, what[file.id], [file.id], Counter({file.codec: 1})])
    print('ROM range              type                      files')
    for start, end, name, ids, codecs in runs:
        stored = ', '.join('%s %d' % (CODEC_NAMES.get(c, hex(c)), n) for c, n in codecs.most_common())
        print('0x%08X-0x%08X  %-24s  0x%04X-0x%04X (%d)  %s' % (start, end - 1, name, min(ids), max(ids), len(ids), stored))
    print()
    for name, n in Counter(what.values()).most_common():
        print('%5d  %s' % (n, name))


def print_list(rom, table):
    print('id      ROM start  stored    codec  unpacked  kind')
    for file in table.values():
        print('0x%04X  0x%08X 0x%06X  %-5s  0x%06X  %s' % (
            file.id, file.start, file.size, hex(file.codec), file.unpacked_size, kind(unpack(rom, file))))


def print_refs(rom, table):
    for block, function, address, loader, file_id in refs():
        file = table.get(file_id)
        where = '0x%08X %s' % (file.start, kind(unpack(rom, file))) if file else 'no such file'
        print('%-7s %-24s %s  %s(0x%04X)  %s' % (block, function, address, loader, file_id, where))


def save(rom, table, file_id, out_path):
    file = table[file_id]
    data = unpack(rom, file)
    if data is None:
        sys.exit("file 0x%X is stored with codec 0x%X, which this tool can't read" % (file_id, file.codec))
    Path(out_path).write_bytes(data)


def main():
    args = sys.argv[1:]
    command = args[0] if args else None
    if command not in ('list', 'map', 'refs', 'dump') or (command == 'dump' and len(args) < 3):
        sys.exit(__doc__)
    rom_args = args[3:] if command == 'dump' else args[1:]
    rom, table = load(rom_args[0] if rom_args else DEFAULT_ROM)
    if command == 'list':
        print_list(rom, table)
    elif command == 'map':
        print_map(rom, table)
    elif command == 'refs':
        print_refs(rom, table)
    else:
        save(rom, table, int(args[1], 0), args[2])


if __name__ == '__main__':
    main()
