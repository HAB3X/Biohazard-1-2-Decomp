# Data file formats

The game keeps its rooms, enemies, scripts and pictures in data files on the disc. This page lists the formats the
code reads, field by field, and says for each part where the facts come from:

- **Our code**: read from a loader we have in C. These parts are proven by the C.
- **Format notes by caprado**: from caprado's File 2 format notes (caprado wrote REOF2, a hand rewrite of File 2, and
  sent us his notes on 10 December 2026). They were made from the Japanese File 2 disc. Where our code reads the same
  data, this page says whether the two agree. Where our code has no C for the loader yet, the part is marked "not
  checked against our code".

Two words first. A **byte** is one number from 0 to 255; a **word** here is 4 bytes kept as one number. An **offset**
is how far into a file or record a value sits, counted in bytes and written in hex (`0x10` is 16). All numbers in
these files are stored lowest byte first (little-endian), as the PS2 reads them. [GLOSSARY.md](GLOSSARY.md) explains
the other words; [VALUES.md](VALUES.md) says what the numbers in many fields stand for; [FIELDS.md](FIELDS.md) lists
the records the files are copied into.

## Where the files are: AFS archives

Almost every file sits inside an **archive**: one big file on the disc (in CRI's AFS format) that holds many smaller
files, found by number. Source: our code, `src/engine/files_and_disc/archive_files.c` and `archives.c`.

| Archive | What it holds | Opened by |
|---|---|---|
| `ROMDATA.AFS` | the default archive: files every scenario uses (`gDefaultArchive`) | `read_default_archive_member` |
| `scenario/rNNN/rNNN.afs` | one scenario's files, NNN its number in three digits (`gRoomArchive`) | `select_room_archive` |
| `rfff/rfff.afs` | the common set, opened when the number is 0xFFFF | `select_room_archive` |

When the game opens a scenario's archive, `select_room_archive` also reads its name list, `RNNN_H.BIN` (`RFFF_H.BIN`
for the common set), from the default archive:

| Offset | Size | What it holds |
|---|---|---|
| 0x0 | 4 | the file number of the first name (`RoomPart.base`) |
| 0x4 | 4 | how many names follow (`RoomPart.count`) |
| 0x8 | 16 each | the names, one per file |

`find_archive_member_index_by_name` finds a file's number from its name. It turns the name into capitals, keeps only
the part after the last `/` or `\`, and swaps `\`, `/`, `.` and `-` for `_` before it looks the name up. A list of the
other kind (`RoomPart.kind` 0) keeps its names with every byte flipped (each byte XOR 0xFF), and
`find_archive_name_in_table` searches that one.

The game also reads file lists (`.dir` files: `0flist.dir` and numbered ones, `rNNN.dir`) for each place files can
come from: the DVD, or the development PC (`src/engine/files_and_disc/file_systems.c`).

## A room's files

A room is picked by three numbers in `gOptions`: the scenario, the room and the room variant ([VALUES.md](VALUES.md),
Room numbers). The file names below are the formats the code passes to `sprintf`. In them `%03d` is a number in three
digits and `%02d` one in two. Source: our code (the format strings and the `Options` fields in `include/options.h`).

| File | Name | What it holds | Read into |
|---|---|---|---|
| Room model | `RSSSRRVV.NBD` (`R%03d%02d%02d.NBD`): scenario, room, variant | the room's textures, model and its object model | `load_room_nbd_bundle` |
| Room textures | `ST\RSSS\RSSSRRVV` (`.TEX` for kind 0) | the room's texture list | `build_room_texture_file_name` |
| Room effects | `eSSSRRVV.bin` (`e%03d%02d%02d.bin`) | three tables for the room's effects (below) | `load_room_effects` |
| Room script | `rSSS.evb` (`r%03d.evb`) | the scenario's event scripts (below) | `Options.script` |
| Room messages | `rSSS.bin` | the messages of the scripted cutscenes | `Options.message` |
| Routes | `rSS.rtp` (`r%02d.rtp`) | enemy patrol routes (below) | `Options.rtp` |
| Respawn points | `rSS.epp` (`r%02d.epp`) | where enemies come back (below) | `Options.emSet` |
| Doors | `doorSSS.dat` (`door%03d.dat`), 0x4000 bytes | the scenario's doors | `Options.door` |
| NPCs | `rSSS.npc` (`r%03d.npc`) | the people the scenario places (below) | `decode_npc_set_file_to_spawns` |
| Room data | the room's `.rdt` file | Format notes by caprado: the fixed cameras, the sound banks, lights, trigger areas and more | `Options.rdtSize`, `Options.unk60` |

Format notes by caprado: files named with two digits (`.rtp`, `.epp`) use the scenario number's last two digits, so
scenario 006 loads `r06.rtp`. Our code agrees: the formats are `r%02d.rtp` and `r%02d.epp`.

### Room model header (`.NBD`)

Source: our code, `RoomNbdHeader` in `src/engine/files_and_disc/nbd_loading.c`. Each value is an offset from the start
of the file to that part.

| Offset | What it holds |
|---|---|
| 0x04 | the textures: a count, then that many file numbers in the scenario's archive |
| 0x14 | the room's model |
| 0x24 | the model's motion |
| 0x34 | the room's object model, when it has one |
| 0x44 | the object model's motion |

`load_room_nbd_bundle` reads each texture out of the archive, unpacks it (`lz_decompress_halfwords`) and gives it a
texture number from 0x1800 up (0x1880 up for the second of its two banks, which it swaps each time).

### Room effects (`eSSSRRVV.bin`)

Source: our code, `RoomEffects` and `load_room_effects` in `src/engine/models_and_animation/charload.c`. The file holds
three tables, each a count and then the rows: rows of 8 bytes, then rows of 12 bytes, then rows of 0x30 bytes. The
object model draws them. When the file is too big the game prints "ROOM EFFECT OVER!!".

## Event scripts (`.evb`)

The scripts that run each scenario's events: doors, items, cutscenes, enemies starting. Source: our code,
`Script_LoadRoomScript` in `src/game/scripts/scripts_room_script_load.c` and `include/script.h`.

| Offset | Size | What it holds |
|---|---|---|
| 0x00 | 32 words | the header: offsets from the start of the file, 0 for none. The loader turns each nonzero one into a pointer. |
| 0x40 to 0x5C | 8 of the 32 words | (header words 16 to 23) tables of offsets, each ending with 0; the loader turns those into pointers too |
| after the header | | the instructions |

Each instruction is one or more words. The low 24 bits of the first word are the **opcode**, the number of the
instruction; the top byte is the length, as a power of two in words (0 is one word, 1 is two, 2 is four, 3 is eight:
`SCRIPT_LEN`). The words after the first are its arguments. Six threads run at once (`ScriptVM.pc[6]`); the loader
starts thread 0 at routine 0 and thread 4 at routine 4. [SCRIPT_OPCODES.md](SCRIPT_OPCODES.md) lists every opcode.

Format notes by caprado agree with all of this: 32 header words made pointers, the same instruction words and six
channels. They add that header words 0 to 7 are the offsets of scripts 0 to 7 (0x80, the end of the header, in every
File 2 file) and that each file also carries slots of 6 bytes (`FF 00 cc 00 FF FF`) giving the enemy types it uses.
The slots are not checked against our code.

## Enemy placement (`.emd`)

Format notes by caprado, File 2. Not checked against our code: the File 2 loader (`Placement_LoadEnemyList`, File 2
0x695FB0) and the File 1 one have no C yet.

The game loads `eNNN.emd` for online play and `sgl_eNNN.emd` for single play. The file starts with a header (word 0:
where the first record starts), then records of 96 bytes (0x60), read until a record whose byte 2 is 0xFF. The game
copies each record it keeps into the scenario's enemy sets (`gEnemySets`, 256 rows of 0x60 bytes; [FIELDS.md](FIELDS.md),
`EnemySet`) and later into the enemy itself (`Enemy_SetUpFromSet`).

Which records it keeps: a scenario starts with one of four patterns (A to D), and byte 0x1E of a record holds a bit
per pattern. Byte 0x49 holds a bit per difficulty. A record is kept only when both bits are set. File 1 stores one
copy of each room's records per pattern instead.

Health does not come from the record: it is a row of a table by type, difficulty and the record's health index
(byte 0x33). Our code agrees on the table: `include/enums/difficulty.h` names `D_00736390` as each enemy's hit point
table, the address caprado gives for single play.

| Offset | Size | What it holds | Our code |
|---|---|---|---|
| 0x00 | 1 | always 1 | not checked |
| 0x01 | 1 | the record's number within the room | not checked |
| 0x02 | 1 | the enemy type ([VALUES.md](VALUES.md), Enemy types) | agrees: `include/enums/enemy_type.h` names byte 2 the type byte |
| 0x03 | 1 | the variant (for zombies, which zombie model) | not checked |
| 0x04 | 4 | flags; bit 8 stops the enemy being moved between rooms | not checked |
| 0x08 | 4 | angle up and down (65536 a full turn) | agrees in place: the enemy's `rot` |
| 0x0C | 4 | angle round (65536 a full turn) | agrees in place: the enemy's `rot` |
| 0x10, 0x14, 0x18 | 4 each | position: left-right, height, front-back | agrees in place: the enemy's `pos` |
| 0x1C | 1 | the room | agrees: `EnemySet.room` at 0x22 |
| 0x1D | 1 | 1: it moves between rooms | caprado puts it at the enemy's 0xBB2; our code calls that field `always`, "placed whatever the room's owner": the two disagree |
| 0x1E | 1 | pattern bits (A to D) | not checked |
| 0x1F | 1 | the route pattern it follows | not checked |
| 0x20 | 1 | the state it starts in (for zombies: standing, lying, sitting, knocking at a door...) | not checked |
| 0x21 | 1 | the direction it takes its routes | agrees: the enemy's `routeGroup` at 0xBB5 ("which routes it walks") |
| 0x22 | 1 | its group, which scripts name to start it | agrees: caprado puts it at the enemy's 0xBC1, which our code calls `group` (scripts pick enemies by it) |
| 0x23 | 1 | its number within the group | not checked |
| 0x24 | 1 | how long it waits before it starts, in seconds | agrees: `EnemySet.startDelay` at 0x41, "seconds it waits once released" |
| 0x25 | 1 | the door it uses to change rooms | not checked |
| 0x26 | 1 | what happens after it dies: 0 the body stays and gets up again, 1 the body goes and the enemy comes back at a respawn point, 2 it never comes back | agrees: `EnemySet.respawn` at 0x44 (0: `Dog_StartDown` sends only 1 to the fade-away, and `Dog_LieDownAndTwitch` gets a dead dog up when its set's timer allows) |
| 0x27 to 0x2A | 4 | starting values each type uses its own way | agrees in place: the enemy's `params` at 0xBC4 ("each type uses them its own way") |
| 0x2B to 0x2F | 5 | more of the same: a motion for zombies, attack settings, a damage figure | inside the enemy's `params` |
| 0x30 | 1 | which respawn point it uses (`.epp`) | inside the enemy's `params` |
| 0x31 | 1 | behaviour (0 normal, others scenario-specific, 0x0A patrols a fixed route) | agrees in place: the enemy's `unk_4` at 0x4, the kind that picks its table of handlers |
| 0x32 | 1 | a behaviour setting | agrees in place: the enemy's `unk5` at 0x5 |
| 0x33 | 1 | health index (8: it cannot be killed) | not checked |
| 0x34, 0x35 | 1 each | turning: table row and speed | not checked |
| 0x36 | 1 | how far away it reacts (a table of distances) | agrees: the enemy's `sightRange` at 0xBE4 |
| 0x37 | 1 | how far it keeps tracking | agrees: the enemy's second range at 0xBE8 |
| 0x38 | 1 | the angle it sees or attacks in | agrees: the enemy's `sightAngle` at 0xCA8 |
| 0x39 | 1 | a second angle | agrees: the enemy's second angle at 0xCAC |
| 0x3A | 1 | a starting sub-state | caprado puts it at the enemy's 0xBBB; our code calls that field `posture` (floor, walls, ceiling) |
| 0x3B | 1 | how hard it hits (a damage table row) | not checked |
| 0x3C | 1 | how soon it comes back (a respawn time row) | not checked |
| 0x3D to 0x3F | 3 | attack numbers | caprado puts them at the enemy's 0xCA2; our code calls 0xCA2 `waitRow`, "row of its random waits": they disagree |
| 0x40 | 1 | speed (a row of speeds) | agrees: the enemy's `speedRow` at 0xBB9 |
| 0x43 | 1 | how fast hits knock it down | agrees in use: the enemy's `knockDown` at 0xC4C builds up with hits and 1000 knocks it down |
| 0x44 | 1 | how long before it moves to the next room | not checked |
| 0x45 to 0x47 | 3 | size in each direction (0: the model's own) | agrees in use: `EnemySet.scale` at 0x57 ("%, 0: the type's") and the enemy's `scale` at 0xB4 |
| 0x48 | 1 | whom it attacks: 0 players only, 1 players and NPCs, 2 NPCs only, 3 and 4 hunters and tyrants | agrees: the enemy's `targetChoice` at 0xBBC (0 players only, 1 players first, 2 NPCs first) |
| 0x49 | 1 | difficulty bits (Easy, Normal, Hard, Very Hard) | not checked |
| 0x4A to 0x4D | 4 | three values File 2 never reads, and the Showdown stage | not checked |
| 0x4E to 0x5F | 18 | zero | not checked |

"Agrees in place" is a field at the place caprado gives, whose name or comment fits his description. The rows marked
as disagreeing are for someone to settle from the loader's assembly.

## People the scenario places (`.npc`)

Format notes by caprado, File 2. Not checked against our code: `decode_npc_set_file_to_spawns` has no C yet.

The file starts with pairs of words (offset, size), one pair per room block. Each block is a count, that many offsets,
then that many records of 0x80 bytes. The main fields of a record: the room (0x04), the NPC's model number (0x0C; the
model is `N<number>.NBD`), its position (0x10 to 0x18, as decimals), its angle (0x1C, 65536 a full turn), how it moves
(0x24) and its health (0x48). Bit 0x10 of the word at 0x4C makes it impossible to kill.

## Enemy routes (`.rtp`)

Format notes by caprado, File 2. Not checked against our code: the lookups that read it (`Route_PickPointNearby`, File
2 0x5CE240) have no C yet; `Options.rtp` holds the loaded file.

| Part | What it holds |
|---|---|
| word 0 | how many rooms the file covers |
| then, per room | a key (room variant in the low byte, room in the high byte) and an offset, two bytes each |
| per room | a count of points, a count of routes, the offsets of each, then the points (three decimals each) and the routes |
| a route | the room it comes from, the room it goes to, a count of steps, then that many point numbers |

A route whose two rooms are the same is a loop inside the room.

## Respawn points (`.epp`)

Format notes by caprado, File 2. Not checked against our code: the lookup (`Epp_LookUpRespawnPoint`, File 2 0x610F90)
has no C yet; `Options.emSet` holds the loaded file.

The file starts with rows of 8 bytes, ending with a row whose first byte is 0xFF: the room (byte 0), the room variant
(byte 1) and where that room's points start (bytes 4 and 5). Each point is 0x14 bytes: how the enemy comes in (byte
0: 0 opens the door, 1 through the wall, 2 over an obstacle, 4 out of a vent), the door (byte 1), its angle (bytes 2
and 3) and its position (three words from 0x04). An enemy's byte 0x30 in the `.emd` file picks which point of its room
it uses.

## Object states (`.sto`)

Format notes by caprado, File 2. Not checked against our code: the loader (`Grid_LoadPlacementsF2`, File 2 0x688BC0)
has no C yet.

Word 0 is the version (always 3) and word 1 the number of records; each record is 0x14 bytes and sets up one door or
object in the room's object table: its kind (byte 0), its number (byte 1), and starting values the table keeps.

## Scenario lists

Source: our code. SUBMAIN.BIN's table `D_00358EE8` pairs each scenario's place in the game's scenario lists with its
number ([VALUES.md](VALUES.md), Scenarios). File 1 names its five scenarios in `gScenarioNamesEnglish`; File 2 names
its twelve in `D_0021E480`.

Format notes by caprado describe a table in File 2's SUBMAIN at 0x35A080: rows of 12 bytes (a two-byte id, a kind, and
a scale from 1.0 to 1.3 among them), 94 rows, the last with id 999. Our symbol list knows the same place as
`gNpcIdRecords`, 12-byte records ending with 999, read as NPC model ids. The two agree on the shape of the table but
not on what it lists: someone needs to check its readers to settle it.

## Texture packs (`.tex`)

Format notes by caprado, File 2. Not checked against our code. A texture pack starts with "MOMO", then a count of
pictures and a pair of words (offset, size) for each. Each picture is a TIM2 picture packed with the game's own LZ
scheme. `select.tex`, the character select pictures, holds 35.
