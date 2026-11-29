#!/usr/bin/env python3
"""
Disassemble a room's scripts (SCD): the bytecode Sce_scheduler_main runs through Sce_jmp_tbl.

An SCD file starts with a table of ushort offsets, one per event; event n runs from its offset to the
next one. The N64 files are big-endian. Opcode names are the C handlers', and each
length is what its handler adds to pSce->Data.

Usage:
    python tools/extract/scd_dis.py STAGE ROOM [init|leon|claire]   one room's script (default: all three)
    python tools/extract/scd_dis.py check                            decode every room script, report misfits
    python tools/extract/scd_dis.py find OPCODE                      rooms whose scripts use an opcode
    python tools/extract/scd_dis.py events [STAGE [ROOM]]            what each room's scripts do: spawns, flag sets,
                                                                     items, messages, voices (STAGE 0-6 = rooms 1xx-7xx)
    python tools/extract/scd_dis.py events --flag NAME               only the rooms whose scripts set NAME
                                                                     (a flag name or "Common_flg 26")
"""

import re
import struct
import sys
from dataclasses import dataclass, field
from pathlib import Path

sys.path[:0] = [str(d) for d in Path(__file__).resolve().parents[1].iterdir() if d.is_dir()]  # the other tools/ groups

from check_match import ROOT
import msg_text
import rom_files
import rooms


OPS = [
    ('Nop', 1), ('Evt_end', 2), ('Evt_next', 1), ('Evt_chain', 4), ('Evt_exec', 4), ('Evt_kill', 2), ('Ifel_ck', 4),
    ('Else_ck', 4), ('Endif', 2), ('Sleep', 1), ('Sleeping', 3), ('Wsleep', 1), ('Wsleeping', 1), ('For', 6),
    ('Next', 2), ('While', 4), ('Ewhile', 2), ('Do', 4), ('Edwhile', 2), ('Switch', 4), ('Case', 6), ('Default', 2),
    ('Eswitch', 2), ('Goto', 6), ('Gosub', 2), ('Return', 2), ('Break', 2), ('For2', 6), ('Break_point', 1),
    ('Work_copy', 4), ('Nop', 1), ('Nop', 1), ('Nop', 1), ('Ck', 4), ('Set', 4), ('Cmp', 6), ('Save', 4), ('Copy', 3),
    ('Calc', 6), ('Calc2', 4), ('Sce_rnd', 1), ('Cut_chg', 2), ('Cut_old', 1), ('Message_on', 6), ('Aot_set', 20),
    ('Obj_model_set', 38), ('Work_set', 3), ('Speed_set', 4), ('Add_speed', 1), ('Add_aspeed', 1), ('Pos_set', 8),
    ('Dir_set', 8), ('Member_set', 4), ('Member_set2', 3), ('Se_on', 12), ('Sca_id_set', 4), ('Flr_set', 3),
    ('Dir_ck', 8), ('Sce_espr_on', 16), ('Door_aot_set', 32), ('Cut_auto', 2), ('Member_copy', 3), ('Member_cmp', 6),
    ('Plc_motion', 4), ('Plc_dest', 8), ('Plc_neck', 10), ('Plc_ret', 1), ('Plc_flg', 4), ('Sce_em_set', 22),
    ('Col_chg_set', 5), ('Aot_reset', 10), ('Aot_on', 2), ('Super_set', 16), ('Super_reset', 8), ('Plc_gun', 2),
    ('Cut_replace', 3), ('Sce_espr_kill', 5), ('Door_model_set', 22), ('Item_aot_set', 22), ('Sce_key_ck', 4),
    ('Sce_trg_ck', 4), ('Sce_bgm_control', 6), ('Sce_espr_control', 6), ('Sce_fade_set', 6), ('Sce_espr3d_on', 22),
    ('Member_calc', 6), ('Member_calc2', 4), ('Sce_bgmtbl_set', 8), ('Plc_rot', 4), ('Xa_on', 4), ('Weapon_chg', 2),
    ('Plc_cnt', 2), ('Sce_shake_on', 3), ('Mizu_div_set', 2), ('Keep_Item_ck', 2), ('Xa_vol', 2), ('Kage_set', 14),
    ('Cut_be_set', 4), ('Sce_Item_lost', 2), ('Plc_gun_eff', 1), ('Sce_espr_on2', 16), ('Sce_espr_kill2', 2),
    ('Plc_stop', 1), ('Aot_set_4p', 28), ('Door_aot_set_4p', 40), ('Item_aot_set_4p', 30), ('Light_pos_set', 6),
    ('Light_kido_set', 4), ('Rbj_reset', 1), ('Sce_scr_move', 4), ('Parts_set', 6), ('Movie_on', 2), ('Splc_ret', 1),
    ('Splc_sce', 1), ('Super_on', 16), ('Mirror_set', 8), ('Sce_fade_adjust', 4), ('Sce_espr3d_on2', 22),
    ('Sce_item_get', 3), ('Sce_line_start', 4), ('Sce_line_main', 6), ('Sce_line_end', 1), ('Sce_parts_bomb', 16),
    ('Sce_parts_down', 16), ('Light_color_set', 6), ('Light_pos_set2', 6), ('Light_kido_set2', 6),
    ('Light_color_set2', 6), ('Se_vol', 2), ('Sce_item_num_ck', 3), ('Sce_espr_kill_mat', 3), ('Sce_pl_heal', 1),
    ('Sce_status_set', 2), ('Sce_em_line_ck', 6), ('Sce_poison_ck', 1), ('Sce_poison_cure', 1), ('Sce_item_take', 3),
    ('Sce_partner_life_set', 1), ('Sce_rumble_pulse', 6), ('Sce_rumble_set', 6), ('Sce_rumble_ramp', 8),
]

# Flg_addr (sce1.c): the flag group each Ck/Set names
FLAG_GROUPS = (['System_flg', 'Status_flg', 'Stop_flg', 'Scenario_flg', 'Common_flg', 'Room_flg', 'Enemy_flg',
                'Enemy_flg2', 'Item_flg', 'Map_flg', 'Use_flg', 'Mess_flg', 'Room_enemy_flg'] +
               ['Pri_be_flg[%d]' % i for i in range(16)] +
               ['Zapping_flg', 'Rbj_set_flg', 'Key_flg', 'Map_c_flg[1]', 'Map_i_flg', 'Item_flg2', 'Map_o_flg'])
FLAG_PREFIX = {'Common_flg': 'COM_', 'Scenario_flg': 'SCN_', 'Item_flg': 'IGET_', 'Zapping_flg': 'ZAP_',
               'Key_flg': 'KEY_', 'Map_flg': 'MAP_', 'Item_flg2': 'IGET2_', 'System_flg': 'SYS_', 'Status_flg': 'STAT_',
               'Stop_flg': 'STOP_'}
# Sce_at_jump_tbl (sce_at.c): what an area does when the player stands in it
AOT_TYPES = ['Nothing', 'Door', 'Item', 'Normal', 'Message', 'Event', 'Flg_chg', 'Water', 'Move', 'Save', 'Itembox',
             'Damage', 'Status', 'Hikidashi', 'Windows']
# the script variables: shorts from G.F_atari on, as Cmp/Save/Calc index them
WORK = (['F_atari', 'U_atari', 'Use_id', 'Get_id'] + ['Sce_work[%d]' % i for i in range(8)] +
        ['DSce_work[%d]' % i for i in range(4)] + ['Sce_tmp_work[%d]' % i for i in range(8)] +
        ['Stage_no', 'Room_no', 'Cut_no', 'Room_no_old', 'Cut_no_old', 'Sce_random', 'Player_life', 'Sce_timer',
         'Change_player', 'Def_em_set', 'Def_aot_set', 'Count_down_timer'])
CMP_OPS = ['==', '>', '>=', '<', '<=', '!=', '&']
CALC_OPS = ['+=', '-=', '*=', '/=', '%=', '|=', '&=', '^=', '~', '<<=', '>>=', '>>=(signed)']
# G.Key action bits: Pad_set sets bit n when the pad word has a bit of Key_type[n] (directions appear twice, as
# movement and as menu steps; 0x1000 confirms in Branch_disp)
KEYS = {0x1: 'FORWARD', 0x2: 'RIGHT', 0x4: 'BACK', 0x8: 'LEFT', 0x10: 'MENU_UP', 0x20: 'MENU_DOWN', 0x40: 'FIRE',
        0x80: 'ACTION', 0x100: 'AIM', 0x200: 'RUN', 0x400: 'MENU_LEFT', 0x800: 'MENU_RIGHT', 0x1000: 'CONFIRM',
        0x2000: 'CANCEL', 0x4000: 'STATUS'}
WORK_TARGETS = ['-', 'player', 'partner', 'enemy %d', 'object %d', 'door %d']
OPEN = {'Ifel_ck', 'For', 'For2', 'While', 'Do', 'Switch'}
CLOSE = {'Endif', 'Next', 'Ewhile', 'Edwhile', 'Eswitch'}
BRANCH = {'Else_ck', 'Case', 'Default'}
KINDS = ['init', 'leon', 'claire']
SCRIPT_TABLES = {0x80129804: 'init', 0x80129924: 'leon', 0x80129A44: 'claire'}


def load_names():
    """({item id: name}, {(prefix, bit): flag name}, {actor id: name}) from the C headers."""
    items = {}
    for m in re.finditer(r'ITEM_(\w+) = (\d+)', (ROOT / 'include/common/items.h').read_text()):
        items.setdefault(int(m.group(2)), m.group(1))
    flags = {}
    actors = {}
    types_h = (ROOT / 'include/common/types.h').read_text(encoding='latin-1')
    for m in re.finditer(r'#define ((COM|SCN|IGET2|IGET|ZAP|KEY|MAP)_\w+) (0x[0-9a-fA-F]+|\d+)', types_h):
        flags[(m.group(2) + '_', int(m.group(3), 0))] = m.group(1)
    for m in re.finditer(r'#define ((SYS|STAT|STOP)_\w+) (0x[0-9a-fA-F]+)\s*$', types_h, re.M):
        mask = int(m.group(3), 16)
        if mask & (mask - 1) == 0:
            flags.setdefault((m.group(2) + '_', 32 - mask.bit_length()), m.group(1))
    for m in re.finditer(r'#define ((?:PL|EM|SPL)_[A-Z0-9_]+) (0x[0-9a-fA-F]+|\d+)\s*$', types_h, re.M):
        if not m.group(1).startswith('PL_AIM'):
            actors.setdefault(int(m.group(2), 0), m.group(1))
    return items, flags, actors


ITEMS, FLAGS, ACTORS = load_names()


@dataclass
class ScriptContext:
    """What a script's operands depend on: its room's stage and messages."""
    stage: int = 0
    messages: list = field(default_factory=list)


def lookup(names, i, unknown):
    return names[i] if i < len(names) else unknown % i


def s16(code, offset):
    return struct.unpack_from('>h', code, offset)[0]


def u16(code, offset):
    return struct.unpack_from('>H', code, offset)[0]


def work(i):
    return lookup(WORK, i, 'work[%d]')


def actor(i):
    if i in ACTORS:
        return ACTORS[i]
    if 0x10 <= i < 0x20:
        return 'EM_ZOMBIE+%d' % (i - 0x10)
    return 'id 0x%02X' % i


def item(i):
    return ITEMS.get(i, '0x%02X' % i)


def flag(group, bit):
    name = lookup(FLAG_GROUPS, group, 'group%d')
    macro = FLAGS.get((FLAG_PREFIX.get(name), bit))
    return '%s %d%s' % (name, bit, ' (%s)' % macro if macro else '')


def keys(mask):
    return '|'.join(name for bit, name in sorted(KEYS.items()) if mask & bit) or '0'


def aot(code):
    """The SCE_AOT header Aot_set and friends store: type, sat, floor, super, x, z, w, d."""
    kind, sat, floor, sup = code[:4]
    x, z, w, d = struct.unpack_from('>hhHH', code, 4)
    return '%s sat=0x%02X floor=%d super=%d at (%d, %d) size %dx%d' % (
        lookup(AOT_TYPES, kind, 'type%d'), sat, floor, sup, x, z, w, d)


def operands(name, b, ctx):
    """A readable form of one instruction's operands (b includes the opcode byte)."""
    if name == 'Ck':
        return '%s is %s' % (flag(b[1], b[2]), 'on' if b[3] else 'off')
    if name == 'Set':
        return '%s = %s' % (flag(b[1], b[2]), {0: 'off', 1: 'on', 7: 'toggle'}.get(b[3], b[3]))
    if name == 'Cmp':
        value = s16(b, 4)
        return '%s %s %s' % (work(b[2]), lookup(CMP_OPS, b[3], '?%d'), item(value) if b[2] in (2, 3) else value)
    if name == 'Member_cmp':
        return 'member[%d] %s %d' % (b[2], lookup(CMP_OPS, b[3], '?%d'), s16(b, 4))
    if name == 'Calc':
        return '%s %s %d' % (work(b[3]), lookup(CALC_OPS, b[2], '?%d'), s16(b, 4))
    if name == 'Calc2':
        return '%s %s %s' % (work(b[2]), lookup(CALC_OPS, b[1], '?%d'), work(b[3]))
    if name == 'Save':
        return '%s = %d' % (work(b[1]), s16(b, 2))
    if name == 'Copy':
        return '%s = %s' % (work(b[1]), work(b[2]))
    if name in ('Ifel_ck', 'Else_ck', 'While', 'Do'):
        return 'size %d' % u16(b, 2)
    if name in ('Evt_exec', 'Evt_chain'):
        return 'task %d event %d' % (b[1], b[3])
    if name == 'Gosub':
        return 'event %d' % b[1]
    if name == 'Goto':
        return '%+d' % s16(b, 4)
    if name == 'Sleeping':
        return '%d frames' % u16(b, 1)
    if name == 'For':
        return '%d times, size %d' % (s16(b, 4), u16(b, 2))
    if name == 'Switch':
        return '%s, size %d' % (work(b[1]), u16(b, 2))
    if name == 'Case':
        return '%d, size %d' % (s16(b, 4), u16(b, 2))
    if name == 'Message_on':
        text = ctx.messages[b[2]] if b[2] < len(ctx.messages) else ''
        return 'message %d, attr 0x%X, stop 0x%04X%s' % (b[2], b[3], u16(b, 4), '  ; ' + text if text else '')
    if name in ('Aot_set', 'Aot_set_4p'):
        data = b[14:] if name == 'Aot_set' else b[22:]
        return 'aot %d: %s, data %s' % (b[1], aot(b[2:14]), data.hex(' '))
    if name in ('Item_aot_set', 'Item_aot_set_4p'):
        o = 14 if name == 'Item_aot_set' else 22
        item_id, count, taken = struct.unpack_from('>HhH', b, o)
        taken_group = FLAG_GROUPS.index('Item_flg2' if ctx.stage >= 4 else 'Item_flg')
        return 'aot %d: %s, item %s x%d, taken = %s, model %d, action 0x%02X' % (
            b[1], aot(b[2:14]), item(item_id), count, flag(taken_group, taken), b[o + 6], b[o + 7])
    if name in ('Door_aot_set', 'Door_aot_set_4p'):
        data = b[14:] if name == 'Door_aot_set' else b[22:]
        return 'aot %d: %s, door data %s' % (b[1], aot(b[2:14]), data.hex(' '))
    if name in ('Sce_key_ck', 'Sce_trg_ck'):
        how = 'held' if name == 'Sce_key_ck' else 'pressed'
        return '%s %s%s' % (how, keys(u16(b, 2)), '' if b[1] else ' (negated)')
    if name in ('Keep_Item_ck', 'Sce_Item_lost'):
        return item(b[1])
    if name in ('Sce_item_take', 'Sce_item_get'):
        return '%s x%d' % (item(b[1]), b[2])
    if name == 'Sce_item_num_ck':
        return 'equipped count %s %d' % (lookup(CMP_OPS, b[1], '?%d'), b[2])
    if name == 'Cut_chg':
        return 'camera %d' % (b[1] & 0x7f)
    if name == 'Work_set':
        return WORK_TARGETS[b[1]].replace('%d', str(b[2])) if b[1] < len(WORK_TARGETS) else '?'
    if name == 'Xa_on':
        return 'mode %d, voice %d' % (b[1], u16(b, 2))
    if name == 'Aot_on':
        return 'aot %d' % b[1]
    if name == 'Aot_reset':
        return 'aot %d: %s sat=0x%02X, data %s' % (b[1], lookup(AOT_TYPES, b[2], 'type%d'), b[3], b[4:].hex(' '))
    if name == 'Sce_em_set':
        slot = struct.unpack_from('b', b, 2)[0]
        x, y, z, d = struct.unpack_from('>hhhh', b, 10)
        return 'slot %d: %s, type 0x%04X, floor %d, set flag %d, at (%d, %d, %d) dir %d, motion %d, ctr 0x%04X' % (
            slot, actor(b[3]), u16(b, 4), b[6], b[9], x, y, z, d, s16(b, 18), u16(b, 20))
    if name == 'Obj_model_set':
        return 'object %d, %s' % (b[1], b[2:].hex(' '))
    return b[1:].hex(' ')


def decode(data, start, end):
    """([(offset, name, bytes)] for the instructions from start to end, where decoding stopped); a byte that
    isn't an opcode ends the list with name None."""
    out = []
    p = start
    while p < end:
        op = data[p]
        if op >= len(OPS):
            out.append((p, None, data[p:p + 1]))
            break
        name, size = OPS[op]
        out.append((p, name, data[p:p + size]))
        p += size
    return out, p


def events(data):
    """[(event, start, end)] from the offset table at the start of the file."""
    count = u16(data, 0) // 2
    starts = [u16(data, 2 * i) for i in range(count)]
    bounds = sorted(set(starts + [len(data)]))
    return [(i, start, next(x for x in bounds if x > start)) for i, start in enumerate(starts)]


def event_listing(data, start, end, ctx):
    """(offset, depth, name, operand text) for one event's instructions; name is None for a byte that
    isn't an opcode, its text the byte."""
    depth = 1
    for offset, name, code in decode(data, start, end)[0]:
        if name is None:
            yield offset, depth, None, '0x%02X' % code[0]
            continue
        if name in CLOSE or name in BRANCH:
            depth = max(1, depth - 1)
        yield offset, depth, name, operands(name, code, ctx)
        if name in OPEN or name in BRANCH:
            depth += 1


def disassemble(data, title, ctx):
    print('; %s, %d bytes' % (title, len(data)))
    for event, start, end in events(data):
        print('\nevent %d:  ; 0x%04X' % (event, start))
        for offset, depth, name, text in event_listing(data, start, end, ctx):
            if name is None:
                print('  %04X  ?? %s  ; not an opcode' % (offset, text))
            else:
                print('  %04X  %s%s%s' % (offset, '  ' * (depth - 1), name, ' ' + text if text else ''))


class Scripts:
    """Every room's scripts and messages, read from the ROM and block 0."""

    def __init__(self):
        self.rom, self.table = rom_files.load()
        block0 = rooms.read_block0()
        self.files = {}
        for address, kind in SCRIPT_TABLES.items():
            for key, file_id in rooms.room_ids(block0, address).items():
                if file_id not in (0, 0xFFFF):
                    self.files.setdefault(key, {})[kind] = file_id
        self.messages = msg_text.room_messages(self.rom, self.table, block0)

    def rooms(self):
        return sorted(self.files)

    def scripts(self, key, kinds=KINDS):
        """[(kind, file id, data)] for the room's scripts of those kinds."""
        found = self.files.get(key, {})
        return [(kind, found[kind], rom_files.unpack(self.rom, self.table[found[kind]])) for kind in kinds
                if kind in found]

    def context(self, key):
        return ScriptContext(key[0], self.messages.get(key, []))


def script_title(key, kind, file_id):
    title = '%s %s script (file 0x%04X)' % (rooms.room_label(*key), kind, file_id)
    name = rooms.ROOM_NAMES.get(rooms.room_id(*key))
    return title + ', ' + name if name else title


def check(scripts):
    bad = seen = 0
    for key in scripts.rooms():
        for kind, file_id, data in scripts.scripts(key):
            seen += 1
            for event, start, end in events(data):
                code, stop = decode(data, start, end)
                if stop != end or (code and code[-1][1] is None):
                    bad += 1
                    print('%s %-6s 0x%04X event %d: stops at 0x%04X, event ends 0x%04X' % (
                        rooms.room_label(*key), kind, file_id, event, stop, end))
    print('%d scripts, %d events that do not decode cleanly' % (seen, bad))


def find(scripts, opcode):
    for key in scripts.rooms():
        ctx = scripts.context(key)
        for kind, file_id, data in scripts.scripts(key):
            for event, start, end in events(data):
                for offset, name, code in decode(data, start, end)[0]:
                    if name == opcode:
                        print('%s %-6s event %2d 0x%04X  %s %s' % (
                            rooms.room_label(*key), kind, event, offset, name, operands(name, code, ctx)))


# events: a per-room index of the instructions below, one shortened line each
EVENT_OPS = {'Sce_em_set', 'Set', 'Item_aot_set', 'Item_aot_set_4p', 'Sce_item_get', 'Message_on', 'Xa_on', 'Movie_on'}
EVENT_STOP = re.compile(r', stop 0x[0-9A-F]{4}')
EVENT_ITEM_AOT = re.compile(r'Item_aot_set(?:_4p)? aot \d+: \w+ sat=0x[0-9A-F]{2} floor=\d+ super=\d+ at \([^)]*\) size \S+, ')


def event_summary(name, text):
    """The shortened line for one instruction, or None for a Message_on without text."""
    line = ' '.join(('%s %s' % (name, text)).split())
    if name == 'Message_on' and ';' not in line:
        return None
    return EVENT_ITEM_AOT.sub('Item ', EVENT_STOP.sub('', line))


def event_rows(scripts, key):
    """[(script header, event, line)] for the room's EVENT_OPS instructions."""
    rows = []
    ctx = scripts.context(key)
    name = rooms.ROOM_NAMES.get(rooms.room_id(*key))
    for kind, _, data in scripts.scripts(key):
        header = '%X %s' % (rooms.room_id(*key), kind) + (' (%s)' % name if name else '')
        for event, start, end in events(data):
            for _, _, op, text in event_listing(data, start, end, ctx):
                line = event_summary(op, text) if op in EVENT_OPS else None
                if line:
                    rows.append((header, event, line))
    return rows


def room_events(scripts, args):
    flag = None
    if args[:1] == ['--flag']:
        flag = ' '.join(args[1:])
        args = []
    stages = [rooms.parse_number(args[0])] if args else range(7)
    room_numbers = [rooms.parse_number(args[1])] if len(args) > 1 else range(48)
    for stage in stages:
        for room in room_numbers:
            rows = event_rows(scripts, (stage, room))
            if not rows or (flag and not any(line.startswith('Set ') and flag in line for _, _, line in rows)):
                continue
            last = None
            for header, event, line in rows:
                if header != last:
                    print('\n## ROOM%s' % header)
                    last = header
                print('  e%-3s %s' % (event, line))


def main():
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    scripts = Scripts()
    if args[0] == 'check':
        check(scripts)
    elif args[0] == 'find':
        find(scripts, args[1])
    elif args[0] == 'events':
        room_events(scripts, args[1:])
    else:
        key = (rooms.parse_number(args[0]), rooms.parse_number(args[1]))
        for kind, file_id, data in scripts.scripts(key, args[2:] or KINDS):
            disassemble(data, script_title(key, kind, file_id), scripts.context(key))
            print()


if __name__ == '__main__':
    main()
