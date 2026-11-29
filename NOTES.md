# RE2 N64 ROM Notes

## ROM Map

`python tools/extract/rom_files.py map` prints the full list. File types come from the id tables the code loads through. "Not identified" means no table found so far names the files.

| Address Range | Files | Contents |
| --- | --- | --- |
| 0x00000000-0x0001441F | | Header, IPL3, boot program (code from `0x1000` at `0x80000480`, data from `0x12150`), Table0 at `0x12CE0` |
| 0x00014420-0x0007260F | | Block 0: main program (zlib) |
| 0x00072610-0x000B6247 | | Blocks 1-37: overlays (zlib) |
| 0x000B6248-0x000C8623 | | Blocks 38-65: second-slot patches for the enemy blocks 10-37 |
| 0x000C8624-0x000D8323 | | Table1: the data file table |
| 0x000D8324-0x0031D2E9 | `0x0001`-`0x063A` | Not identified (1594 files; most start with 8-byte records of signed 16-bit values) |
| 0x0031D2EA-0x0031E11B | `0x063B`-`0x06DB` | Sound: ARMS EDT, CORE EDH, DOOR EDH, ENEM EDT |
| 0x0031E11C-0x0031FC51 | `0x06DC`-`0x0758` | Rooms: EDT, sound edit data |
| 0x0031FC52-0x00338FE9 | `0x0759`-`0x07BA` | Doors: scripts (DOOR_SCD), models (DOOR_MDL) |
| 0x00338FEA-0x00B63105 | `0x07BB` | The movies' audio (588 MORT streams) |
| 0x00B63106-0x0140ED83 | `0x07BC`-`0x07BF` | MusyX `SND_PROJ`, `SND_POOL`, `SND_SMPDIR`, then the sample data |
| 0x0140ED84-0x0142CFF1 | `0x07C0`-`0x084E` | Music: room songs (SONG) |
| 0x0142CFF2-0x014350CB | `0x084F`-`0x092E` | Text: document pages |
| 0x014350CC-0x01440F37 | `0x092F`-`0x0939` | Enemy morph data (SABUN) |
| 0x01440F38-0x02B7D8E9 | `0x093A`-`0x0A49` | Movies: MPEG-2 video, stored plain |
| 0x02B7D8EA-0x02BDDF7B | `0x0A4A`-`0x0F50` | Rooms: RID, RVD, BLK, FLR, LIT, SCA, SCD, MSG |
| 0x02BDDF7C-0x02BDEFB1 | `0x0F51`-`0x0FD6` | Not identified; `0x0FD6` is the backgrounds' type table (`File_id_type`) |
| 0x02BDEFB2-0x03AF17FD | `0x0FD7`-`0x14C2` | JPEG: room backgrounds (one per camera) and 40 others |
| 0x03AF17FE-0x03B05009 | `0x14C3`-`0x14C7` | Staff roll (block 6) |
| 0x03B0500A-0x03BC59D7 | `0x14C8`-`0x15D8` | Images: item pictures (ITP, `0x14D8`-`0x1541`) and others |
| 0x03BC59D8-0x03C6D0AF | `0x15D9`-`0x1721` | Models: enemies (EMD, SEQ, KAN), players (TM3), weapons (WEP TM3) |
| 0x03C6D0B0-0x03E3B6AF | `0x1722`-`0x1B3F` | Model textures (T64) |
| 0x03E3B6B0-0x03F701EB | `0x1B40`-`0x1E66` | Rooms: files named by the PR2 lists, mixed with unidentified ones |
| 0x03F701EC-0x03F96B11 | `0x1E67`-`0x1EC2` | Room textures (E64), effects (EFF), the shadow texture |
| 0x03F96B12-0x03FD0DF5 | `0x1EC3`-`0x1F9A` | Room object models (OMD) and a few others |
| 0x03FD0DF6-0x03FFFFFF | | Zero padding to 64 MB |

## Table 0 — Block Entry Format

66 entries of 16 bytes at `0x12CE0`, then an end marker.

- Each entry is: byte `0xB0`, a 24-bit ROM start, the stored size, the RAM start and the RAM end (RAM end - start is the decompressed size).
- Blocks are back to back in table order at even offsets.
- Entries 5, 7 and 8 are empty.
- The end marker holds ROM start `0xC8624` (Table1) and size `0xCDCDCDCD`.
- Blocks with the same RAM start share that memory: the overlays at `0x8015B030`/`0x8017B410`, the enemy blocks at `0x80161CF0`, their patches at `0x8016E880`.
- `config/residentevilii.yaml` and `config/block*.yaml` hold the full layout.

## Table 1 — The Data File Table

At `0xC8624`: the file count (8091) at `0x00`, the build date `Tue Sep 28 02:31:44 1999` at `0x08`, and from `0x28` one `{offset, size}` per id. The offset is from `0xC8624`.

Each file is followed, at its size rounded up to even, by an 8-byte footer: a halfword codec, a halfword, and the unpacked size. Codecs:
- 1: plain.
- 0x10: zlib.
- 2: run-length. A control byte n of 1-127 copies n bytes; 0x80-0xFF repeats the next byte 256 - n times.
- 4: run-length in halfwords, with a signed halfword count.

`tools/extract/rom_files.py` lists (`list`), maps (`map`), unpacks (`dump`) and finds constant ids in the code (`refs`).

Image files start with a header of five words `{fmt, w, h, palette w, palette h}`. The pixels follow at `0x14` (4-bit for fmt 0 or 0xFF, else 8-bit), then an RGBA5551 palette. The staff roll is 320-pixel lines: RGB24 for the logos, 1 bit per pixel (LSB first) for the credits.

### Rooms

Rooms are never loaded by a constant id, so `refs` misses them. Each RDT section is its own file. A table per section holds one pointer per stage to a `ushort` array of file ids, one per room (`0xFFFF` = none).

| Section | Table |
| --- | --- |
| RID (cameras) | `0x80129144` |
| RVD (camera switches) | `0x80129264` |
| BLK | `0x80129384` |
| FLR | `0x801294A4` |
| LIT | `0x801295C4` |
| SCA (collision) | `0x801296E4` |
| SCD (init) | `0x80129804` |
| SCD (main, Leon / Claire) | `0x80129924` / `0x80129A44` |
| MSG | `0x80129B6C` |
| EDT | `0x80112408` |
| PR2 (file list per room) | `0x801122E4` |

The 7 stages have 30, 28, 14, 18, 10, 24 and 6 rooms. Background JPEG ids are in a `[stage][room][camera]` table at `0x8011C3B0`. `tools/extract/rooms.py [STAGE ROOM]` prints the tables or one room's files. `tools/extract/scd_dis.py STAGE ROOM` disassembles a room's scripts (big-endian; opcode names and lengths are `Sce_jmp_tbl`'s handlers), `check` decodes all 367, `find OPCODE` lists its uses, `events [STAGE [ROOM]]` (or `--flag NAME`) lists each room's spawns, flag sets, items, messages and voices. `tools/extract/msg_text.py STAGE ROOM` / `find REGEX` decodes the room text (MSG offsets are little-endian; glyphs `0x0C`-`0x15` digits, `0x1D` A, `0x3D` a; voiced cutscene lines are empty on the N64); scd_dis prints it beside `Message_on`.

## MORT Block Format

File `0x07BB` is the M2V movies' audio, which block 1 plays with them. It starts with a count (588) and one offset per stream. The top byte of an offset gives the rate: 0 = 8000 Hz, else 16000 Hz.

| Offset | Field |
| --- | --- |
| 0x00 | `"MORT"` |
| 0x04 | u16: number of 160-sample frames |
| 0x06 | u16: sample rate (8000 or 16000) |
| 0x08 | low 24 bits: payload length in words |
| 0x0C | payload, read LSB first out of 32-bit words |

The payload is GSM 06.10 full-rate frames with run-length coding added. When no run is going, 1 bit chooses:
- `1`: 4 bits n, then n + 1 silent frames.
- `0`: 7 bits n, then n + 1 speech frames.

Each speech frame is GSM's 260-bit frame in GSM order.

## Sound Sample Directory

`SND_SMPDIR` has 1192 28-byte entries. Each holds the sample id, an offset into `0x07BF`, base note 60, the rate, the format with the sample count, and the loop.
