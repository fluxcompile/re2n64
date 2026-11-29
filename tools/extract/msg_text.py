#!/usr/bin/env python3
"""
Decode the game's English text: the rooms' message files (MSG) that Message_on shows.

A MSG file starts with a little-endian ushort offset per message (the PSX layout, kept on the N64).
Glyph codes, as mojidisp.c's mess_trans draws them: 0x00 space, 0x0C-0x15 the digits, 0x1D-0x36 A-Z,
0x3D-0x56 a-z, a few punctuation marks between; EE/EF/F0 + byte pick a glyph from another page (the
files still hold Japanese drafts written that way). Control codes: FE end, FC new line, FD xx wait for
the button, FA xx text mode, F9 xx color (1 highlights), F8 xx the name of item xx, FB xx a yes/no choice.

Usage:
    python tools/extract/msg_text.py STAGE ROOM            one room's messages
    python tools/extract/msg_text.py find REGEX            every room message that matches
"""

import re
import struct
import sys
from pathlib import Path

sys.path[:0] = [str(d) for d in Path(__file__).resolve().parents[1].iterdir() if d.is_dir()]  # the other tools/ groups

import rom_files
import rooms

MSG_TABLE = 0x80129B6C

GLYPHS = {0x00: ' ', 0x01: '.', 0x09: '"', 0x0A: '"', 0x16: ':', 0x18: ',', 0x1A: '!', 0x1B: '?', 0x38: '/',
          0x3A: "'", 0x3B: '"', 0x3C: '.'}
GLYPHS.update({0x0C + i: str(i) for i in range(10)})
GLYPHS.update({0x1D + i: chr(ord('A') + i) for i in range(26)})
GLYPHS.update({0x3D + i: chr(ord('a') + i) for i in range(26)})
END, NEW_LINE, COLOR, ITEM_NAME, CHOICE = 0xFE, 0xFC, 0xF9, 0xF8, 0xFB
SKIPPED = (0xFA, 0xFD)
OTHER_PAGE = (0xEE, 0xEF, 0xF0)


def decode(data, o):
    """The text of the message at offset o, with control codes in <...>."""
    out = []
    while o < len(data) and data[o] != END:
        code = data[o]
        if code == NEW_LINE:
            out.append(' / ')
        elif code == COLOR:
            out.append('*')
            o += 1
        elif code == ITEM_NAME:
            out.append('<item %s>' % data[o + 1])
            o += 1
        elif code == CHOICE:
            out.append(' [yes/no]')
            o += 1
        elif code in SKIPPED:
            o += 1
        elif code in OTHER_PAGE:
            out.append('#')
            o += 1
        else:
            out.append(GLYPHS.get(code, '{%02X}' % code))
        o += 1
    return re.sub(r'#+', '<jp>', ''.join(out)).strip()


def messages(data):
    count = struct.unpack_from('<H', data, 0)[0] // 2
    return [decode(data, struct.unpack_from('<H', data, 2 * i)[0]) for i in range(count)]


def room_messages(rom, table, block0):
    """{(stage, room): [message text]}."""
    out = {}
    for key, file_id in rooms.room_ids(block0, MSG_TABLE).items():
        if file_id not in (0, 0xFFFF) and file_id in table:
            out[key] = messages(rom_files.unpack(rom, table[file_id]))
    return out


def main():
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    rom, table = rom_files.load()
    msgs = room_messages(rom, table, rooms.read_block0())
    if args[0] == 'find':
        pattern = re.compile(args[1], re.I)
        for key in sorted(msgs):
            for n, text in enumerate(msgs[key]):
                if pattern.search(text):
                    print('%s %2d  %s' % (rooms.room_label(*key), n, text))
        return
    key = (rooms.parse_number(args[0]), rooms.parse_number(args[1]))
    for n, text in enumerate(msgs.get(key, [])):
        print('%2d  %s' % (n, text))


if __name__ == '__main__':
    main()
