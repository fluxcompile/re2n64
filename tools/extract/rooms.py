#!/usr/bin/env python3
"""
List the data files that make up each room, and its background pictures.

Usage:
    python tools/extract/rooms.py                 every room and its files
    python tools/extract/rooms.py STAGE ROOM      one room, with ROM addresses and sizes
"""

import struct
import sys
from pathlib import Path

sys.path[:0] = [str(d) for d in Path(__file__).resolve().parents[1].iterdir() if d.is_dir()]  # the other tools/ groups

import rom_files

VRAM = 0x80018A80

# (name, address of its table, what the files hold)
SECTIONS = [
    ('RID', 0x80129144, 'cameras (no name string; the first load)'),
    ('RVD', 0x80129264, 'camera switches'),
    ('BLK', 0x80129384, 'blocks'),
    ('FLR', 0x801294A4, 'floor'),
    ('LIT', 0x801295C4, 'lights'),
    ('SCA', 0x801296E4, 'collision'),
    ('SCD (X)', 0x80129804, 'init script'),
    ('SCD', 0x80129924, 'main script, Leon (Status_flg bit 31 clear)'),
    ('SCD', 0x80129A44, 'main script, Claire (Status_flg bit 31 set)'),
    ('MSG', 0x80129B6C, 'messages'),
    ('EDT', 0x80112408, 'sound edit data'),
]
PR2 = 0x801122E4
BG = 0x8011C3B0

ROOM_NAMES = {
    0x100: 'West Street',
    0x101: 'Kendo Gun Shop',
    0x102: 'Basketball Yard',
    0x103: 'R.P.D. Courtyard',
    0x104: 'East Street',
    0x105: 'R.P.D. Backyard',
    0x106: 'Outside Shed',
    0x107: 'Station Yard',
    0x108: 'Helipad',
    0x109: 'Crow Passage',
    0x10A: 'Helicopter Corridor',
    0x10B: 'Storage Room',
    0x10C: 'West Stairway 2F',
    0x10D: 'Stuffed Tiger Corridor',
    0x10E: 'Taxidermy Display Room',
    0x10F: 'Waiting Room 2F',
    0x110: 'Main Hall 2F',
    0x111: 'Cog Room',
    0x112: 'Library',
    0x113: 'Lounge',
    0x114: 'Office Corridor',
    0x115: 'S.T.A.R.S. Office',
    0x117: 'Main Hall 3F',
    0x118: 'Back Alley',
    0x119: 'Crashed Bus Area',
    0x11A: 'Bus',
    0x11B: 'Courtyard Boulevard',
    0x200: 'Main Hall',
    0x201: 'Waiting Room 1F',
    0x202: 'West Office',
    0x203: 'File Storage',
    0x204: "'L' Corridor",
    0x205: 'Winding Corridor',
    0x206: 'Operations Room',
    0x207: 'West Stairway 1F',
    0x208: 'Dark Room',
    0x209: 'Evidence Room',
    0x20A: 'East Hallway',
    0x20B: 'East Office',
    0x20C: 'Interrogation Corridor',
    0x20D: 'Press Room',
    0x20E: 'Interrogation Room',
    0x20F: "Watchman's Corridor",
    0x210: "Watchman's Room",
    0x211: 'Basement Entrance',
    0x212: 'Outside Area',
    0x213: 'Generator Room',
    0x214: 'Arms Storage',
    0x215: 'Autopsy Room',
    0x216: 'Parking Lot',
    0x219: 'Cell Block Entrance',
    0x21A: 'Kennel',
    0x21B: "Chief Irons' Office",
    0x300: 'Taxidermy Room',
    0x301: 'Cells',
    0x302: 'Underground Area',
    0x303: 'Septic Pool Walkway',
    0x304: 'Filtering Room',
    0x305: 'Cesspool Walkway',
    0x306: 'Cesspool',
    0x307: 'Construction Area',
    0x308: 'Secret Underground Passage',
    0x309: 'Cavernous Walkway',
    0x30A: 'Sewer Entrance',
    0x30C: 'Storeroom West',
    0x30D: 'Storeroom East',
    0x400: 'Sewer South Passage',
    0x402: 'Sewer North Passage',
    0x404: "'T' Corridor",
    0x405: 'Sewer Passage 1',
    0x407: 'Sewer Passage 2',
    0x408: 'Water Pool',
    0x409: 'Upper Walkway',
    0x40A: 'Service Tunnel',
    0x40B: 'Ventilation Tunnel',
    0x40C: 'Garbage Area',
    0x40D: 'Electric Service Tunnel',
    0x40E: 'Sewer Exit',
    0x40F: 'Small Ventilation Tunnel',
    0x410: 'Dumping Area',
    0x500: 'Cable Car',
    0x501: 'Cable Car Platform',
    0x502: 'Factory Tunnel 1',
    0x505: 'Turntable Cabin',
    0x506: 'Turntable Yard',
    0x507: 'Hydrolic Monitor Room',
    0x508: 'Factory Tunnel 2',
    0x600: 'Turntable Yard',
    0x601: 'Elevator',
    0x602: 'Elevator Corridor',
    0x604: 'Power Room',
    0x605: 'Smelting Room',
    0x606: 'Elevator Area',
    0x607: 'Security Room',
    0x608: 'Main Shaft',
    0x609: 'Sleeping Quarters B',
    0x60A: 'Sleeping Quarters A',
    0x60B: 'West Area',
    0x60C: 'East Area',
    0x60D: 'Cold Room',
    0x60E: 'Level 4 Walkway',
    0x60F: 'Culture Experiment Room',
    0x610: 'Active Treatment Experimentation Room',
    0x612: 'Monitor Room',
    0x613: 'Computer Room',
    0x614: 'Lab Entry Corridor',
    0x615: 'P-4 Laboratory',
    0x616: 'Central Corridor',
    0x617: 'Laboratory Cargo Room',
    0x700: 'Gate Platform',
    0x701: 'Main Platform',
    0x702: 'Power Control Platform',
    0x703: 'Train Front Carriage',
    0x704: 'Train Rear Carriage',
}


def room_id(stage, room):
    """The number the game's ROOMxxx names use: stage 0's first room is 0x100."""
    return (stage + 1) << 8 | room


def room_label(stage, room):
    return 'ROOM%X' % room_id(stage, room)


def parse_number(text):
    """A command-line number: decimal, or hex with 0x."""
    return int(text, 16) if text.lower().startswith('0x') else int(text)


def read_block0():
    return rom_files.BLOCK0_BIN.read_bytes()


def bg_ids(b):
    """{(stage, room): [the background JPEG of each camera]}."""
    out = {}
    stage_ptrs = [p for _, p, _ in stages(b, BG)]
    room_lists = []
    for s, p in enumerate(stage_ptrs):
        r = 0
        while True:
            a = p + 4 * r
            if a >= (stage_ptrs[s + 1] if s + 1 < len(stage_ptrs) else BG):
                break
            q, = struct.unpack_from('>I', b, a - VRAM)
            if 0x80100000 <= q < stage_ptrs[0]:  # the camera lists come before the stage arrays
                room_lists.append(((s, r), q))
            r += 1
    # each room's cameras run to the next room's list (the lists are in order)
    starts = sorted(set(q for _, q in room_lists))
    for key, q in room_lists:
        nxt = next((x for x in starts if x > q), stage_ptrs[0])
        n = (nxt - q) // 2
        ids = [struct.unpack_from('>H', b, q - VRAM + 2 * k)[0] for k in range(n)]
        out[key] = [i for i in ids if i]  # the lists are padded to 4 bytes with 0
    return out


def stages(b, table):
    """[(stage, address of its ushort array, rooms)]: the pointers before the table, in order."""
    ptrs = []
    for i in range(8):
        p, = struct.unpack_from('>I', b, table - VRAM + 4 * i)
        if not (0x80100000 <= p < table) or (ptrs and p < ptrs[-1]):
            break
        ptrs.append(p)
    ends = ptrs[1:] + [table]
    return [(s, p, (e - p) // 2) for s, (p, e) in enumerate(zip(ptrs, ends))]


def room_ids(b, table):
    """{(stage, room): file id} for one section."""
    out = {}
    for s, p, n in stages(b, table):
        for r in range(n):
            out[(s, r)], = struct.unpack_from('>H', b, p - VRAM + 2 * r)
    return out


def pr2_ids(b, stage, room):
    p, = struct.unpack_from('>I', b, PR2 - VRAM + 4 * stage)
    if not 0x80100000 <= p < 0x80140000:
        return []  # the stage has no list
    lst, = struct.unpack_from('>I', b, p - VRAM + 4 * room)
    ids = []
    while 0x80100000 <= lst < 0x80140000:
        i, = struct.unpack_from('>H', b, lst - VRAM + 2 * len(ids))
        if i == 0xFFFF or len(ids) > 32:
            break
        ids.append(i)
    return ids


def print_room(block0, tables, key):
    """One room's files, with where each is in the ROM and its unpacked size."""
    _, files = rom_files.load()

    def show(section, file_id, what=''):
        file = files.get(file_id)
        line = '  %-8s 0x%04X  0x%08X  %6d bytes' % (
            section, file_id, file.start if file else 0, file.unpacked_size if file else 0)
        print(line + '  ' + what if what else line)

    print('stage %d room 0x%02X (%s)' % (key[0], key[1], room_label(*key)))
    for name, what, ids in tables:
        file_id = ids.get(key)
        if file_id not in (None, 0xFFFF):
            show(name, file_id, what)
    for camera, file_id in enumerate(bg_ids(block0).get(key, [])):
        show('BG', file_id, 'camera %d background (JPEG)' % camera)
    for file_id in pr2_ids(block0, *key):
        show('PR2', file_id)


def print_table(block0, tables):
    """Every room's file of each section, and how many cameras it has."""
    keys = sorted(set().union(*[set(ids) for _, _, ids in tables]))
    bgs = bg_ids(block0)
    print('ROOM    ' + ' '.join('%-7s' % name[:7] for name, _, _ in tables) + ' cameras')
    for key in keys:
        cells = []
        for _, _, ids in tables:
            file_id = ids.get(key)
            cells.append('   -   ' if file_id in (None, 0xFFFF) else ' 0x%04X' % file_id)
        print(room_label(*key) + ''.join(cells) + '  %d' % len(bgs.get(key, [])))


def main():
    block0 = read_block0()
    tables = [(name, what, room_ids(block0, address)) for name, address, what in SECTIONS]
    if len(sys.argv) == 3:
        print_room(block0, tables, (parse_number(sys.argv[1]), parse_number(sys.argv[2])))
    else:
        print_table(block0, tables)


if __name__ == '__main__':
    main()
