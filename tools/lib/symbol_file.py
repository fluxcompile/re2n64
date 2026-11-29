"""
Read and write the symbol lists in config/symbol_addrs*.txt.

Each line is one name and its address, sorted by address:

    Name = 0x80012345; // module=sub

module= names the source file a function belongs to. Tools only add new entries; anything
already in the file is kept as it is.
"""

import os
import re

ENTRY = re.compile(r'^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;\s*(?://(.*))?$')
TAG = re.compile(r'\bmodule=\w+')


class Entry:
    def __init__(self, name, addr, tags=()):
        self.name, self.addr, self.tags = name, addr, list(tags)

    def line(self):
        return '%s = 0x%08X;%s' % (self.name, self.addr, ' // ' + ' '.join(self.tags) if self.tags else '')


def read(path):
    """The entries of a symbol file (an empty list if there is none). Comments other than
    module= are dropped."""
    entries = []
    if os.path.exists(path):
        for line in open(path):
            m = ENTRY.match(line)
            if m:
                entries.append(Entry(m.group(1), int(m.group(2), 16), TAG.findall(m.group(3) or '')))
    return entries


def merge(entries, new, new_addresses_only=True):
    """Add to entries the ones in new whose name isn't taken yet (and, by default, whose
    address isn't either). Returns how many were added."""
    names, addrs = {e.name for e in entries}, {e.addr for e in entries}
    added = 0
    for e in new:
        if e.name not in names and not (new_addresses_only and e.addr in addrs):
            entries.append(e)
            names.add(e.name)
            addrs.add(e.addr)
            added += 1
    return added


def write(path, entries):
    """Write entries sorted by address (entries at the same address keep their order)."""
    entries = sorted(entries, key=lambda e: e.addr)
    with open(path, 'w', newline='\n') as f:
        f.write(''.join(e.line() + '\n' for e in entries))
