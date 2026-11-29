#!/usr/bin/env python3
"""
Compress code blocks exactly as the ROM has them.

This needs zlib 1.0.4 (see DECOMP.md, "Compression"). The first run downloads it into
build/zlib/ and compiles it with $CC (default cc).

Usage:
    python tools/build/compress_blocks.py --check re2.n64    compare every block with the ROM
    python tools/build/compress_blocks.py in.bin out.zlib    compress one block
"""

import hashlib
import os
import subprocess
import sys
import tarfile
import urllib.request
from pathlib import Path

sys.path[:0] = [str(d) for d in Path(__file__).resolve().parents[1].iterdir() if d.is_dir()]  # the other tools/ groups

from check_match import ROOT
from extract_blocks import extract
from rom import TABLE0_COUNT, read_rom, table0_entry

ZLIB = 'zlib-1.0.4'
URL = 'https://zlib.net/fossils/%s.tar.gz' % ZLIB
SHA256 = 'e5c260cd3db1370fb3e0c193e9cbd9f127a9bd055d622b3fb55b82747f6e5b24'
SETTINGS = ('9', '8', '14')  # level, memLevel, windowBits
OUT = ROOT / 'build' / 'zlib'
EXE = OUT / ('zlib_compress' + ('.exe' if os.name == 'nt' else ''))


def compressor():
    """The path of the zlib 1.0.4 compressor, downloading and building it if needed."""
    if EXE.exists():
        return EXE
    OUT.mkdir(parents=True, exist_ok=True)
    tarball = OUT / (ZLIB + '.tar.gz')
    if not tarball.exists():
        print('downloading', URL)
        urllib.request.urlretrieve(URL, tarball)
    digest = hashlib.sha256(tarball.read_bytes()).hexdigest()
    if digest != SHA256:
        sys.exit('%s: sha256 %s, expected %s' % (tarball, digest, SHA256))
    with tarfile.open(tarball) as t:
        t.extractall(OUT, filter='data')
    src = OUT / ZLIB
    cc = os.environ.get('CC', 'cc')
    r = subprocess.run([cc, '-O2', '-w', '-I', str(src), '-o', str(EXE), str(ROOT / 'tools' / 'build' / 'zlib_compress.c'),
                        *(str(src / f) for f in ('deflate.c', 'trees.c', 'adler32.c', 'zutil.c'))],
                       capture_output=True, text=True)
    if r.returncode:
        sys.exit('building the compressor with %s failed (set CC to a host C compiler):\n%s' % (cc, r.stderr))
    return EXE


def compress(data):
    r = subprocess.run([str(compressor()), *SETTINGS], input=data, capture_output=True)
    if r.returncode:
        sys.exit('zlib_compress failed with exit code %d' % r.returncode)
    return r.stdout


def check(rom_path):
    rom = read_rom(rom_path)
    good = bad = 0
    for block in range(TABLE0_COUNT):
        data = extract(rom, block)
        if data is None:
            continue
        start, size, _, _ = table0_entry(rom, block)
        stored, built = rom[start:start + size], compress(data)
        if built == stored:
            good += 1
            print('OK   block %2d: 0x%X bytes -> 0x%X' % (block, len(data), len(built)))
        else:
            bad += 1
            first = next((i for i, (a, b) in enumerate(zip(built, stored)) if a != b), min(len(built), len(stored)))
            print('DIFF block %2d: 0x%X bytes, ROM 0x%X; first difference at 0x%X' % (block, len(built), len(stored), first))
    print('%d/%d zlib blocks recompress to the ROM bytes' % (good, good + bad))
    return 1 if bad else 0


def main():
    if len(sys.argv) == 3 and sys.argv[1] == '--check':
        sys.exit(check(sys.argv[2]))
    if len(sys.argv) != 3:
        sys.exit(__doc__.strip())
    with open(sys.argv[1], 'rb') as f:
        data = f.read()
    with open(sys.argv[2], 'wb') as f:
        f.write(compress(data))


if __name__ == '__main__':
    main()
