# Named values: what the game's numbers stand for

The game keeps many things as plain numbers: which enemy this is, which item, which scenario, what a character is
doing. This page lists those numbers with the names the code gives them, so you can read a line such as
`t->kind == 6` and know it is a giant bee.

Each table says where it comes from. Most come from the files in `config/enums/` (one file per kind of number). The
tool `tools/enums.py` turns each of them into a header in `include/enums/`, so the code and this page use the same
names. A number with no name is not known yet. Two words used below:

- **hex**: numbers in base 16, written with `0x` in front. `0x10` is 16 and `0xFF` is 255 ([GLOSSARY.md](GLOSSARY.md)
  has more).
- **How sure**: `proven` when the game's own data or text shows it, `good` when the code shows it clearly, `lead` when
  it is a guess still to be checked.

Field names such as `Enemy.kind` are explained on [FIELDS.md](FIELDS.md).

## Enemy types

An enemy's type is its `kind` field. The same number picks its row in the type table and in the tables of each
type's own functions, and it is the type byte of an enemy file's record (`.emd` files, byte 2). Capcom's own name for
a type is the letter e and the number in two digits: the game loads type 6's motions from files named `e06_...`.

Source: `config/enums/enemy_type.tsv`, made into `include/enums/enemy_type.h`. The leads at the end come from
caprado's File 2 format notes (Format notes by caprado); our code confirms each is a File 2 type, but not yet which
enemy it is.

| Number | Capcom ID | Name in the code | Enemy | Games | How sure | Why we think so |
|---|---|---|---|---|---|---|
| 0 | e00 | `ENEMY_LICKER` | licker | both | proven | its own code is reached through this number, and the type table has its model |
| 1 | e01 | `ENEMY_ZOMBIE` | zombie | both | proven | its own code is reached through this number, and the type table has its model |
| 2 | e02 | `ENEMY_DOG` | dog (Cerberus) | both | proven | its own code is reached through this number, and the type table has its model |
| 4 | e04 | `ENEMY_RAT` | rat | both | proven | its own code is reached through this number, and the type table has its model |
| 5 | e05 | `ENEMY_CROW` | crow | both | proven | its own code is reached through this number, and the type table has its model |
| 6 | e06 | `ENEMY_GIANT_BEE` | giant bee | both | proven | its own code is reached through this number, and the type table has its model |
| 7 | e07 | `ENEMY_GIANT_SPIDER` | giant spider | both | proven | its own code is reached through this number, and the type table has its model |
| 9 | e09 | `ENEMY_GIANT_MOTH` | giant moth | both | proven | its own code is reached through this number, and the type table has its model |
| 10 | e10 | `ENEMY_CATERPILLAR` | caterpillar | both | proven | its own code is reached through this number, and the type table has its model |
| 16 | e16 | `ENEMY_GNEW` | gnew | File 2 | lead | caprado's File 2 format notes call type 0x10 "Gnew"; which enemy that is has not been checked |
| 17 | e17 | `ENEMY_CROWD` | crowd (flat zombies that fill out crowds) | both | proven | its own code is reached through this number, and the type table has its model |
| 19 | e19 | `ENEMY_QUEEN_LEECH` | queen leech | both | proven | its own code is reached through this number, and the type table has its model |
| 20 | e20 | `ENEMY_REGIS_LICKER` | regis licker | both | proven | its own code is reached through this number, and the type table has its model |
| 22 | e22 | `ENEMY_ALPHA_HUNTER` | alpha hunter | both | proven | its own code is reached through this number, and the type table has its model |
| 23 | e23 | `ENEMY_GAMMA_HUNTER` | gamma hunter | both | proven | its own code is reached through this number, and the type table has its model |
| 26 | e26 | `ENEMY_NEPTUNE` | neptune (the mutant shark) | both | proven | its own code is reached through this number, and the type table has its model |
| 27 | e27 | `ENEMY_LEECHMAN` | leechman | both | proven | its own code is reached through this number, and the type table has its model |
| 29 | e29 | `ENEMY_G_MUTANT` | g mutant | both | proven | its own code is reached through this number, and the type table has its model |
| 32 | e32 | `ENEMY_ELEPHANT` | elephant | File 2 | lead | caprado's File 2 format notes call type 0x20 elephant. Checked: File 2 has a model and textures for it (DATA\ROM\MODEL\EM\E32_00 in the main ELF's file list) and row 32 of the motion-event table D_00718320 is Enemy32_PlayMotionEvents; neither says which enemy it is, so the word stays a lead |
| 33 | e33 | `ENEMY_LION` | lion | File 2 | lead | caprado's File 2 format notes call type 0x21 lion. Checked: File 2 has a model and textures for it (DATA\ROM\MODEL\EM\E33_00 in the main ELF's file list) and row 33 of the motion-event table D_00718320 is MotionEvents_00697BA0; neither says which enemy it is, so the word stays a lead |
| 35 | e35 | `ENEMY_IVY` | ivy | File 2 | lead | caprado's File 2 format notes call type 0x23 ivy. Checked: File 2 has a model and textures for it (DATA\ROM\MODEL\EM\E35_00 in the main ELF's file list) and row 35 of the motion-event table D_00718320 is Enemy35_PlayMotionEvents; neither says which enemy it is, so the word stays a lead |
| 36 | e36 | `ENEMY_SCISSORTAIL` | scissortail | both | proven | its own code is reached through this number, and the type table has its model |
| 37 | e37 | `ENEMY_LOW_DETAIL_ZOMBIE` | low detail zombie | both | proven | its own code is reached through this number, and the type table has its model |
| 38 | e38 | `ENEMY_COCOON` | cocoon (a moth cocoon holding a victim) | both | proven | its own code is reached through this number, and the type table has its model |
| 41 | e41 | `ENEMY_TYRANT` | tyrant | File 2 | lead | caprado's File 2 format notes call type 0x29 tyrant. Checked: File 2 has a model and textures for it (DATA\ROM\MODEL\EM\E41_00 in the main ELF's file list) and row 41 of the motion-event table D_00718320 is Enemy41_PlayMotionEventsF2; neither says which enemy it is, so the word stays a lead |
| 43 | e43 | `ENEMY_THANATOS` | thanatos | both | proven | its own code is reached through this number, and the type table has its model |
| 45 | e45 | `ENEMY_AXEMAN` | axeman | File 2 | lead | caprado's File 2 format notes call type 0x2D axeman. Checked: File 2 has a model and textures for it (DATA\ROM\MODEL\EM\E45_00 in the main ELF's file list) and row 45 of the motion-event table D_00718320 is func_005DFD50; neither says which enemy it is, so the word stays a lead |
| 48 | e48 | `ENEMY_FLYING_BUG` | flying bug | File 2 | lead | caprado's File 2 format notes call type 0x30 flying bug. Checked: File 2 has a model and textures for it (DATA\ROM\MODEL\EM\E48_00 in the main ELF's file list) and row 48 of the motion-event table D_00718320 is Enemy48_PlayMotionEvents; neither says which enemy it is, so the word stays a lead |
| 49 | e49 | `ENEMY_HORNBILL` | hornbill | File 2 | lead | caprado's File 2 format notes call type 0x31 hornbill. Checked: File 2 has a model and textures for it (DATA\ROM\MODEL\EM\E49_00 in the main ELF's file list) and row 49 of the motion-event table D_00718320 is Enemy49_PlayMotionEvents; neither says which enemy it is, so the word stays a lead |
| 55 | e55 | `ENEMY_TENTACLE_TIP` | tentacle tip | both | proven | its own code is reached through this number, and the type table has its model |
| 56 | e56 | `ENEMY_RUSTED_RODS` | rusted rods | both | proven | its own code is reached through this number, and the type table has its model |
| 59 | e59 | `ENEMY_SEVERED_ARMS` | severed arms | both | proven | its own code is reached through this number, and the type table has its model |
| 61 | e61 | `ENEMY_TYPEWRITER` | typewriter (the save typewriter) | both | proven | its own code is reached through this number, and the type table has its model |
| 65 | e65 | `ENEMY_HYENA` | hyena | File 2 | lead | caprado's File 2 format notes call type 0x41 hyena. Checked: File 2 has a model and textures for it (DATA\ROM\MODEL\EM\E65_00 in the main ELF's file list) and row 65 of the motion-event table D_00718320 is Dog_PlayMotionEventsF2 (the dog's own); neither says which enemy it is, so the word stays a lead |

Numbers not listed (3, 8, 11 to 15 and others) are not identified yet.

## Characters

The eight people the players and the computer partners play. The number is a person's `character` field and the
number in their model file names (`PL/P<character>_<costume>.NBD`). The order is the game's own: File 1's table of
default character names lists them in this order.

Source: `config/enums/character.tsv`, made into `include/enums/character.h`.

| Number | Name in the code | Plain name | Games | How sure | Why we think so |
|---|---|---|---|---|---|
| 0 | `CHARACTER_KEVIN` | Kevin | both | proven | its place in the default character names D_00217830 |
| 1 | `CHARACTER_MARK` | Mark | both | proven | its place in the default character names D_00217830 |
| 2 | `CHARACTER_JIM` | Jim | both | proven | its place in the default character names D_00217830 |
| 3 | `CHARACTER_GEORGE` | George | both | proven | its place in the default character names D_00217830 |
| 4 | `CHARACTER_DAVID` | David | both | proven | its place in the default character names D_00217830 |
| 5 | `CHARACTER_ALYSSA` | Alyssa | both | proven | its place in the default character names D_00217830 |
| 6 | `CHARACTER_YOKO` | Yoko | both | proven | its place in the default character names D_00217830 |
| 7 | `CHARACTER_CINDY` | Cindy | both | proven | its place in the default character names D_00217830 |

## Difficulty levels

The difficulty a game is played at: `Game.difficulty` (in `gGame`). The same number picks the row of the tables that
change with difficulty, such as enemy health, damage and how soon enemies come back.

Source: `config/enums/difficulty.tsv`, made into `include/enums/difficulty.h`. The order is proven for File 2 only:
its table of difficulty names lists EASY, NORMAL, HARD and VERY HARD in that order. File 1 has the same four words
and a table of them, but no File 1 code of ours reads that table by difficulty yet.

| Number | Name in the code | Plain name | Games | How sure | Why we think so |
|---|---|---|---|---|---|
| 0 | `DIFFICULTY_EASY` | easy | File 2 | proven | row 0 of the difficulty names table D_0021E190 is "EASY"; the lowest row of each enemy's hit point table D_00736390 |
| 1 | `DIFFICULTY_NORMAL` | normal | File 2 | proven | row 1 of the difficulty names table D_0021E190 is "NORMAL" |
| 2 | `DIFFICULTY_HARD` | hard | File 2 | proven | row 2 of the difficulty names table D_0021E190 is "HARD" |
| 3 | `DIFFICULTY_VERY_HARD` | very hard | File 2 | proven | row 3 of the difficulty names table D_0021E190 is "VERY HARD"; the highest row of each enemy's hit point table D_00736390 |

## Scenarios

The game loads a scenario by its number: `Options.scenario` (in `gOptions`) and the number in the scenario's file
names (`r%03d.bin` is `r001.bin` for scenario 1). One numbering covers both games. File 1 code already tests File 2's
numbers 6, 10 and 15.

Source: `config/enums/scenario.tsv`, made into `include/enums/scenario.h`. caprado's File 2 format notes list the
same File 2 numbers (Format notes by caprado).

| Number | Name in the code | Plain name | Games | How sure | Why we think so |
|---|---|---|---|---|---|
| 1 | `SCENARIO_OUTBREAK` | Outbreak | both | proven | pair table D_00358EE8 and the name list; a File 1 scenario |
| 2 | `SCENARIO_HELLFIRE` | Hellfire | both | proven | pair table D_00358EE8 and the name list; a File 1 scenario |
| 28 | `SCENARIO_THE_HIVE` | The Hive | both | proven | pair table D_00358EE8 and the name list; a File 1 scenario |
| 35 | `SCENARIO_BELOW_FREEZING_POINT` | Below Freezing Point | both | proven | pair table D_00358EE8 and the name list; a File 1 scenario |
| 41 | `SCENARIO_DECISIONS_DECISIONS` | Decisions Decisions | both | proven | pair table D_00358EE8 and the name list; a File 1 scenario |
| 6 | `SCENARIO_END_OF_THE_ROAD` | End Of The Road | both | proven | pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) |
| 10 | `SCENARIO_UNDERBELLY` | Underbelly | both | proven | pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) |
| 15 | `SCENARIO_DESPERATE_TIMES` | Desperate Times | both | proven | pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) |
| 20 | `SCENARIO_TRAINING_GROUND` | Training Ground | both | proven | pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) |
| 21 | `SCENARIO_SHOWDOWN_1` | Showdown 1 | both | proven | pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) |
| 22 | `SCENARIO_SHOWDOWN_2` | Showdown 2 | both | proven | pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) |
| 23 | `SCENARIO_SHOWDOWN_3` | Showdown 3 | both | proven | pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) |
| 26 | `SCENARIO_FLASHBACK` | Flashback | both | proven | pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) |
| 27 | `SCENARIO_ELIMINATION_3` | Elimination 3 | both | proven | pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) |
| 29 | `SCENARIO_ELIMINATION_1` | Elimination 1 | both | proven | pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) |
| 30 | `SCENARIO_ELIMINATION_2` | Elimination 2 | both | proven | pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) |
| 40 | `SCENARIO_WILD_THINGS` | Wild Things | both | proven | pair table D_00358EE8 and the name list; a File 2 scenario (caprado's File 2 notes list the same number) |

## Room numbers

A room has no table of names in the code. It is picked by three numbers in `gOptions`:

| Field | What it holds |
|---|---|
| `Options.scenario` | the scenario (table above) |
| `Options.room` | the room inside that scenario |
| `Options.roomVariant` | a third number in the room's file names; what it picks is not proven yet |

The three numbers make the room's file names. `build_room_texture_file_name` (in
`src/engine/starting_up/bootinit.c`) writes `ST\R<scenario>\R<scenario><room><variant>`, with the scenario in three
digits and the other two in two digits each. So scenario 1, room 2, variant 0 is `ST\R001\R0010200`. The room's model
file is the same name with `.NBD` on the end (`load_room_nbd_bundle` in `src/engine/files_and_disc/nbd_loading.c`).
[FORMATS.md](FORMATS.md) lists the room's other files.

## Items

An item's number is the `itemId` in its item slot ([FIELDS.md](FIELDS.md), `ItemSlot`). Both games use the same
numbers. Numbers from 10000 up are one scenario's own things and have no name here.

Source: `config/enums/item_id.tsv`, made into `include/enums/item_id.h`. What proves each name: the game's own item
label file gives each number a label (File 1: `itmsg.dat` in `ROMDATA.AFS`; File 2: the last part of
`pit_comn.dat`), and each scenario's item table (`item%03d.dat`) uses the same numbers. The groups are the ones the source file
uses. A row marked "File 1" or "File 2" is a number the two games use for different
things.

### Guns and sprays

| Number (hex) | Number | Name in the code | Item | Games | Notes |
|---|---|---|---|---|---|
| 0x0 | 0 | `ITEM_HANDGUN` | handgun | both | nil |
| 0x1 | 1 | `ITEM_HANDGUN_SG` | handgun sg | both | SG, GL and HP: the letters the labels give the models |
| 0x2 | 2 | `ITEM_HANDGUN_GL` | handgun gl | both | nil |
| 0x3 | 3 | `ITEM_MAGNUM_HANDGUN` | magnum handgun | both | nil |
| 0x4 | 4 | `ITEM_MAGNUM_REVOLVER` | magnum revolver | both | nil |
| 0x5 | 5 | `ITEM_HANDGUN_HP` | handgun hp | both | nil |
| 0x6 | 6 | `ITEM_HIGH_POWER_REVOLVER` | high power revolver | both | not placed |
| 0x7 | 7 | `ITEM_REVOLVER` | revolver | both | nil |
| 0x8 | 8 | `ITEM_BURST_HANDGUN` | burst handgun | both | nil |
| 0xA | 10 | `ITEM_SUBMACHINE_GUN` | submachine gun | both | nil |
| 0xB | 11 | `ITEM_SHOTGUN` | shotgun | both | nil |
| 0xC | 12 | `ITEM_SHOTGUN_E` | shotgun e | both | File 2 label only |
| 0xD | 13 | `ITEM_HUNTING_RIFLE` | hunting rifle | both | nil |
| 0xE | 14 | `ITEM_ASSAULT_RIFLE` | assault rifle | both | nil |
| 0xF | 15 | `ITEM_CAPSULE_SHOOTER_BLUE` | capsule shooter blue | both | File 2 label only; takes recovery medicine |
| 0x10 | 16 | `ITEM_CAPSULE_SHOOTER_RED` | capsule shooter red | both | File 2 label only; takes hemostat |
| 0x11 | 17 | `ITEM_CAPSULE_SHOOTER_GREEN` | capsule shooter green | both | File 2 label only; takes antidote |
| 0x12 | 18 | `ITEM_CAPSULE_SHOOTER_WHITE` | capsule shooter white | both | File 2 label only; takes antivirus |
| 0x13 | 19 | `ITEM_MINE_DETECTOR` | mine detector | File 2 | File 2's item; File 1 gives this number another label (its own row) |
| 0x13 | 19 | `ITEM_UNPLACED_GUN` | unplaced gun | File 1 | File 1's label file calls it a gun; no File 1 scenario places it |
| 0x14 | 20 | `ITEM_ROCKET_LAUNCHER` | rocket launcher | both | nil |
| 0x17 | 23 | `ITEM_GRENADE_LAUNCHER_BURST` | grenade launcher burst | both | 0x17 to 0x1B: the inventory code turns each into its round, |
| 0x18 | 24 | `ITEM_GRENADE_LAUNCHER_FLAME` | grenade launcher flame | both | 0x101 to 0x105 (below) |
| 0x19 | 25 | `ITEM_GRENADE_LAUNCHER_ACID` | grenade launcher acid | both | nil |
| 0x1A | 26 | `ITEM_GRENADE_LAUNCHER_EXTINGUISHER` | grenade launcher extinguisher | both | File 1 label only; not placed |
| 0x1B | 27 | `ITEM_GRENADE_LAUNCHER_GAS` | grenade launcher gas | both | File 1 label only |
| 0x1C | 28 | `ITEM_PESTICIDE_SPRAY` | pesticide spray | both | 0x1C and 0x1D: David's recipes make the flame spray from the |
| 0x1D | 29 | `ITEM_FLAME_SPRAY` | flame spray | both | pesticide spray and keep its count |
| 0x1E | 30 | `ITEM_STUN_GUN` | stun gun | both | File 2 label only; recharged with a battery |
| 0x1F | 31 | `ITEM_NAIL_GUN` | nail gun | both | nil |
| 0x20 | 32 | `ITEM_AMPOULE_SHOOTER` | ampoule shooter | both | takes Daylight |

### Close-range weapons and things to swing or throw

| Number (hex) | Number | Name in the code | Item | Games | Notes |
|---|---|---|---|---|---|
| 0x64 | 100 | `ITEM_SURVIVAL_KNIFE` | survival knife | both | nil |
| 0x65 | 101 | `ITEM_FOLDING_KNIFE` | folding knife | both | nil |
| 0x66 | 102 | `ITEM_KITCHEN_KNIFE` | kitchen knife | both | nil |
| 0x67 | 103 | `ITEM_IRON_PIPE` | iron pipe | both | nil |
| 0x68 | 104 | `ITEM_BENT_IRON_PIPE` | bent iron pipe | both | nil |
| 0x69 | 105 | `ITEM_BROKEN_IRON_PIPE` | broken iron pipe | both | nil |
| 0x6A | 106 | `ITEM_LONG_POLE` | long pole | both | nil |
| 0x6B | 107 | `ITEM_SQUARE_TIMBER` | square timber | both | nil |
| 0x6C | 108 | `ITEM_DETONATOR_SWITCH` | detonator switch | File 2 | File 2's item; File 1 gives this number another label (its own row) |
| 0x6C | 108 | `ITEM_UNPLACED_WOOD` | unplaced wood | File 1 | File 1's label file calls it wood; no File 1 scenario places it |
| 0x6D | 109 | `ITEM_AXE` | axe | both | nil |
| 0x6E | 110 | `ITEM_DECK_BRUSH` | deck brush | both | nil |
| 0x6F | 111 | `ITEM_WOODEN_STICK` | wooden stick | both | nil |
| 0x70 | 112 | `ITEM_STICK_STUB` | stick stub | both | nil |
| 0x71 | 113 | `ITEM_SPEAR` | spear | both | nil |
| 0x72 | 114 | `ITEM_FIREBOMB` | firebomb | both | a lighter and a newspaper bottle make it |
| 0x73 | 115 | `ITEM_HAMMER` | hammer | both | nil |
| 0x74 | 116 | `ITEM_CRUTCH` | crutch | both | nil |
| 0x75 | 117 | `ITEM_STUN_ROD` | stun rod | both | nil |
| 0x76 | 118 | `ITEM_CONCRETE_PIECE` | concrete piece | both | nil |
| 0x77 | 119 | `ITEM_BROKEN_CRUTCH` | broken crutch | both | nil |

### Bottles and the time bomb

| Number (hex) | Number | Name in the code | Item | Games | Notes |
|---|---|---|---|---|---|
| 0x9B | 155 | `ITEM_EMPTY_BOTTLE` | empty bottle | both | File 2 label only |
| 0x9C | 156 | `ITEM_BOTTLE_RED` | bottle red | both | not placed |
| 0x9D | 157 | `ITEM_BOTTLE_SOLVENT` | bottle solvent | File 2 | File 2's item; File 1 gives this number another label (its own row) |
| 0x9D | 157 | `ITEM_UNPLACED_BLUE` | unplaced blue | File 1 | File 1's label file calls it blue; no File 1 scenario places it |
| 0x9E | 158 | `ITEM_BOTTLE_YELLOW` | bottle yellow | both | nil |
| 0x9F | 159 | `ITEM_BOTTLE_GREY` | bottle grey | both | nil |
| 0xA0 | 160 | `ITEM_TIME_BOMB` | time bomb | both | File 2 label only |

### Magazines and speed loaders

| Number (hex) | Number | Name in the code | Item | Games | Notes |
|---|---|---|---|---|---|
| 0xC8 | 200 | `ITEM_HANDGUN_MAGAZINE` | handgun magazine | both | nil |
| 0xC9 | 201 | `ITEM_HANDGUN_SG_MAGAZINE` | handgun sg magazine | both | nil |
| 0xCA | 202 | `ITEM_HANDGUN_GL_MAGAZINE` | handgun gl magazine | both | nil |
| 0xCB | 203 | `ITEM_MAGNUM_HANDGUN_MAGAZINE` | magnum handgun magazine | both | nil |
| 0xCC | 204 | `ITEM_MAGNUM_REVOLVER_LOADER` | magnum revolver loader | both | nil |
| 0xCD | 205 | `ITEM_REVOLVER_LOADER` | revolver loader | both | nil |
| 0xCE | 206 | `ITEM_SUBMACHINE_GUN_MAGAZINE` | submachine gun magazine | both | nil |
| 0xCF | 207 | `ITEM_ASSAULT_RIFLE_MAGAZINE` | assault rifle magazine | both | nil |
| 0xD0 | 208 | `ITEM_SUBMACHINE_GUN_FP_MAGAZINE` | submachine gun fp magazine | both | File 1 label only; not placed. FP: the label's model letters |
| 0xD1 | 209 | `ITEM_BURST_HANDGUN_MAGAZINE` | burst handgun magazine | both | nil |
| 0xD2 | 210 | `ITEM_45_AUTO_MAGAZINE` | 45 auto magazine | both | for Kevin's .45 |
| 0xD3 | 211 | `ITEM_HANDGUN_HP_MAGAZINE` | handgun hp magazine | both | nil |

### Ammunition

| Number (hex) | Number | Name in the code | Item | Games | Notes |
|---|---|---|---|---|---|
| 0xFA | 250 | `ITEM_HANDGUN_ROUNDS` | handgun rounds | both | nil |
| 0xFB | 251 | `ITEM_MAGNUM_HANDGUN_ROUNDS` | magnum handgun rounds | both | nil |
| 0xFC | 252 | `ITEM_MAGNUM_REVOLVER_ROUNDS` | magnum revolver rounds | both | nil |
| 0xFD | 253 | `ITEM_REVOLVER_ROUNDS` | revolver rounds | both | nil |
| 0xFE | 254 | `ITEM_SHOTGUN_SHELLS` | shotgun shells | both | nil |
| 0xFF | 255 | `ITEM_RIFLE_ROUNDS` | rifle rounds | both | for the hunting rifle |
| 0x100 | 256 | `ITEM_ROCKET_ROUNDS` | rocket rounds | both | not placed |
| 0x101 | 257 | `ITEM_GRENADE_BURST` | grenade burst | both | nil |
| 0x102 | 258 | `ITEM_GRENADE_FLAME` | grenade flame | both | nil |
| 0x103 | 259 | `ITEM_GRENADE_ACID` | grenade acid | both | nil |
| 0x104 | 260 | `ITEM_GRENADE_EXTINGUISHER` | grenade extinguisher | both | File 1 label only; not placed |
| 0x105 | 261 | `ITEM_GRENADE_GAS` | grenade gas | both | File 1 label only |
| 0x106 | 262 | `ITEM_45_AUTO_ROUNDS` | 45 auto rounds | both | nil |
| 0x107 | 263 | `ITEM_HIGH_POWER_REVOLVER_ROUNDS` | high power revolver rounds | both | not placed |

### Herbs and medicine

| Number (hex) | Number | Name in the code | Item | Games | Notes |
|---|---|---|---|---|---|
| 0x12C | 300 | `ITEM_GREEN_HERB` | green herb | both | nil |
| 0x12D | 301 | `ITEM_BLUE_HERB` | blue herb | both | nil |
| 0x12E | 302 | `ITEM_RED_HERB` | red herb | both | nil |
| 0x12F | 303 | `ITEM_MIXED_HERB_GG` | mixed herb gg | both | nil |
| 0x130 | 304 | `ITEM_MIXED_HERB_GGG` | mixed herb ggg | both | nil |
| 0x131 | 305 | `ITEM_MIXED_HERB_GR` | mixed herb gr | both | nil |
| 0x132 | 306 | `ITEM_MIXED_HERB_GB` | mixed herb gb | both | nil |
| 0x133 | 307 | `ITEM_MIXED_HERB_GGB` | mixed herb ggb | both | nil |
| 0x134 | 308 | `ITEM_MIXED_HERB_GRB` | mixed herb grb | both | nil |
| 0x135 | 309 | `ITEM_FIRST_AID_SPRAY` | first aid spray | both | nil |
| 0x136 | 310 | `ITEM_RECOVERY_MEDICINE` | recovery medicine | both | nil |
| 0x137 | 311 | `ITEM_HEMOSTAT` | hemostat | both | stops bleeding |
| 0x138 | 312 | `ITEM_DAYLIGHT` | daylight | both | nil |
| 0x139 | 313 | `ITEM_MIXED_HERB_BR` | mixed herb br | both | nil |
| 0x13A | 314 | `ITEM_ANTIDOTE` | antidote | both | nil |
| 0x13B | 315 | `ITEM_RECOVERY_MEDICINE_LARGE` | recovery medicine large | both | File 1 label only, as is 0x13D |
| 0x13C | 316 | `ITEM_ANTIVIRUS` | antivirus | both | nil |
| 0x13D | 317 | `ITEM_ANTIVIRUS_LARGE` | antivirus large | both | nil |
| 0x13E | 318 | `ITEM_RECOVERY_BASE` | recovery base | both | nil |

### The characters' own things

| Number (hex) | Number | Name in the code | Item | Games | Notes |
|---|---|---|---|---|---|
| 0x190 | 400 | `ITEM_KEVIN_45` | kevin 45 | both | nil |
| 0x191 | 401 | `ITEM_MARK_HANDGUN` | mark handgun | both | nil |
| 0x192 | 402 | `ITEM_WALLET` | wallet | both | File 1 label only |
| 0x193 | 403 | `ITEM_COIN` | coin | both | nil |
| 0x194 | 404 | `ITEM_KEY_PICK` | key pick | both | File 1 label only |
| 0x195 | 405 | `ITEM_MEDICAL_SET` | medical set | both | nil |
| 0x196 | 406 | `ITEM_TOOL_POUCH` | tool pouch | both | nil |
| 0x197 | 407 | `ITEM_DAVID_KNIFE` | david knife | both | nil |
| 0x198 | 408 | `ITEM_WRENCH` | wrench | both | nil |
| 0x199 | 409 | `ITEM_VINYL_TAPE` | vinyl tape | both | nil |
| 0x19A | 410 | `ITEM_JUNK_PARTS` | junk parts | both | nil |
| 0x19B | 411 | `ITEM_PICKING_TOOL` | picking tool | both | nil |
| 0x19C | 412 | `ITEM_KNAPSACK` | knapsack | both | nil |
| 0x19D | 413 | `ITEM_HERB_CASE` | herb case | both | nil |
| 0x19E | 414 | `ITEM_LOCKPICK_I` | lockpick i | both | nil |
| 0x19F | 415 | `ITEM_LOCKPICK_S` | lockpick s | both | nil |
| 0x1A0 | 416 | `ITEM_LOCKPICK_W` | lockpick w | both | nil |
| 0x1A1 | 417 | `ITEM_LOCKPICK_P` | lockpick p | both | nil |
| 0x1A2 | 418 | `ITEM_TOURNIQUET` | tourniquet | both | File 2 label only, as are 0x1A3 and 0x1A4 |
| 0x1A3 | 419 | `ITEM_LUCKY_COIN` | lucky coin | both | nil |
| 0x1A4 | 420 | `ITEM_CHARM` | charm | both | nil |

### Lighter, bottles, broken guns and battery

| Number (hex) | Number | Name in the code | Item | Games | Notes |
|---|---|---|---|---|---|
| 0x1C2 | 450 | `ITEM_LIGHTER` | lighter | both | nil |
| 0x1C3 | 451 | `ITEM_ALCOHOL_BOTTLE` | alcohol bottle | both | nil |
| 0x1C4 | 452 | `ITEM_NEWSPAPER_BOTTLE` | newspaper bottle | both | nil |
| 0x1C5 | 453 | `ITEM_BROKEN_HANDGUN` | broken handgun | both | nil |
| 0x1C6 | 454 | `ITEM_BROKEN_SHOTGUN` | broken shotgun | both | nil |
| 0x1C7 | 455 | `ITEM_BATTERY` | battery | both | nil |
| 0x1C8 | 456 | `ITEM_BROKEN_HANDGUN_SG` | broken handgun sg | both | File 1 label only |

## Weapon kinds

Which weapon a held item is. It is not the item number: the handgun is item 0 and weapon kind 1. It is what
`Char_GetHeldWeaponKind` returns and the row of the weapon table `gWeapons`.

Source: `config/enums/weapon_kind.tsv`, made into `include/enums/weapon_kind.h`. The scenarios' item tables of both
games give an item the same kind wherever they give it one.

| Number | Name in the code | Plain name | Games | How sure | Why we think so |
|---|---|---|---|---|---|
| 1 | `WEAPON_KIND_HANDGUN` | handgun | both | proven | item tables of both games |
| 2 | `WEAPON_KIND_HANDGUN_SG` | handgun sg | both | proven | item tables of both games |
| 3 | `WEAPON_KIND_HANDGUN_GL` | handgun gl | both | proven | item tables of both games |
| 4 | `WEAPON_KIND_MAGNUM_HANDGUN` | magnum handgun | both | proven | item tables of both games |
| 5 | `WEAPON_KIND_MAGNUM_REVOLVER` | magnum revolver | both | proven | item tables of both games |
| 6 | `WEAPON_KIND_HANDGUN_HP` | handgun hp | both | proven | item tables of both games |
| 7 | `WEAPON_KIND_KEVIN_45` | kevin 45 | both | proven | item tables of both games |
| 8 | `WEAPON_KIND_REVOLVER` | revolver | both | proven | item tables of both games |
| 9 | `WEAPON_KIND_BURST_HANDGUN` | burst handgun | both | proven | item tables of both games |
| 11 | `WEAPON_KIND_SUBMACHINE_GUN` | submachine gun | both | proven | item tables of both games |
| 12 | `WEAPON_KIND_SHOTGUN` | shotgun | both | proven | item tables of both games |
| 13 | `WEAPON_KIND_SHOTGUN_E` | shotgun e | both | proven | item tables of both games |
| 14 | `WEAPON_KIND_HUNTING_RIFLE` | hunting rifle | both | proven | item tables of both games |
| 15 | `WEAPON_KIND_ASSAULT_RIFLE` | assault rifle | both | proven | item tables of both games |
| 20 | `WEAPON_KIND_ROCKET_LAUNCHER` | rocket launcher | both | proven | item tables of both games |
| 22 | `WEAPON_KIND_GRENADE_LAUNCHER_BURST` | grenade launcher burst | both | proven | item tables of both games |
| 23 | `WEAPON_KIND_GRENADE_LAUNCHER_FLAME` | grenade launcher flame | both | proven | item tables of both games |
| 24 | `WEAPON_KIND_GRENADE_LAUNCHER_ACID` | grenade launcher acid | both | proven | item tables of both games |
| 26 | `WEAPON_KIND_GRENADE_LAUNCHER_GAS` | grenade launcher gas | both | proven | item tables of both games |
| 27 | `WEAPON_KIND_PESTICIDE_SPRAY` | pesticide spray | both | proven | item tables of both games |
| 28 | `WEAPON_KIND_FLAME_SPRAY` | flame spray | both | proven | item tables of both games; the lighter too, in some File 2 scenarios |
| 29 | `WEAPON_KIND_FIREBOMB` | firebomb | both | proven | item tables of both games |
| 30 | `WEAPON_KIND_NAIL_GUN` | nail gun | both | proven | item tables of both games |
| 31 | `WEAPON_KIND_SURVIVAL_KNIFE` | survival knife | both | proven | item tables of both games |
| 32 | `WEAPON_KIND_FOLDING_KNIFE` | folding knife | both | proven | item tables of both games; David's knife too |
| 33 | `WEAPON_KIND_KITCHEN_KNIFE` | kitchen knife | both | proven | item tables of both games |
| 34 | `WEAPON_KIND_IRON_PIPE` | iron pipe | both | proven | item tables of both games |
| 35 | `WEAPON_KIND_BENT_IRON_PIPE` | bent iron pipe | both | proven | item tables of both games |
| 36 | `WEAPON_KIND_BROKEN_IRON_PIPE` | broken iron pipe | both | proven | item tables of both games |
| 37 | `WEAPON_KIND_LONG_POLE` | long pole | both | proven | item tables of both games |
| 38 | `WEAPON_KIND_SQUARE_TIMBER` | square timber | both | proven | item tables of both games |
| 40 | `WEAPON_KIND_AXE` | axe | both | proven | item tables of both games |
| 41 | `WEAPON_KIND_DECK_BRUSH` | deck brush | both | proven | item tables of both games |
| 42 | `WEAPON_KIND_WOODEN_STICK` | wooden stick | both | proven | item tables of both games |
| 43 | `WEAPON_KIND_STICK_STUB` | stick stub | both | proven | item tables of both games |
| 44 | `WEAPON_KIND_SPEAR` | spear | both | proven | item tables of both games |
| 50 | `WEAPON_KIND_WRENCH` | wrench | both | proven | item tables of both games |
| 51 | `WEAPON_KIND_MARK_HANDGUN` | mark handgun | both | proven | item tables of both games |
| 52 | `WEAPON_KIND_FIRST_AID_SPRAY` | first aid spray | both | proven | item tables of both games |
| 53 | `WEAPON_KIND_HAMMER` | hammer | both | proven | item tables of both games |
| 54 | `WEAPON_KIND_CRUTCH` | crutch | both | proven | item tables of both games |
| 55 | `WEAPON_KIND_STUN_ROD` | stun rod | both | proven | item tables of both games |
| 56 | `WEAPON_KIND_CONCRETE_PIECE` | concrete piece | both | proven | item tables of both games |
| 59 | `WEAPON_KIND_BOTTLE_SOLVENT` | bottle solvent | both | proven | item tables of both games |
| 60 | `WEAPON_KIND_BOTTLE_YELLOW` | bottle yellow | both | proven | item tables of both games |
| 61 | `WEAPON_KIND_BOTTLE_GREY` | bottle grey | both | proven | item tables of both games |
| 62 | `WEAPON_KIND_BROKEN_CRUTCH` | broken crutch | both | proven | item tables of both games |
| 63 | `WEAPON_KIND_AMPOULE_SHOOTER` | ampoule shooter | both | proven | item tables of both games |
| 64 | `WEAPON_KIND_STUN_GUN` | stun gun | both | proven | item tables of both games |
| 65 | `WEAPON_KIND_CAPSULE_SHOOTER_BLUE` | capsule shooter blue | both | proven | item tables of both games |
| 66 | `WEAPON_KIND_CAPSULE_SHOOTER_RED` | capsule shooter red | both | proven | item tables of both games |
| 67 | `WEAPON_KIND_CAPSULE_SHOOTER_GREEN` | capsule shooter green | both | proven | item tables of both games |
| 68 | `WEAPON_KIND_CAPSULE_SHOOTER_WHITE` | capsule shooter white | both | proven | item tables of both games |
| 69 | `WEAPON_KIND_DETONATOR_SWITCH` | detonator switch | both | proven | item tables of both games |
| 70 | `WEAPON_KIND_MINE_DETECTOR` | mine detector | both | proven | item tables of both games |

## Player actions

What a character is doing is kept in four small numbers, `act[0]` to `act[3]` ([GLOSSARY.md](GLOSSARY.md), "action").
`act[0]` is the **action**, `act[1]` the **step** inside that action, and `act[2]` and `act[3]` the smaller steps
inside that. Each number picks a function from a table, and that function runs every frame while the number stays the
same.

The 14 actions come from `jtbl_006DECD0` in `src/game/player/action_tables_f1.c` (File 1) and
`src/game/player/action_tables_f2.c` (File 2).

| Action | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 | `Char_ActAppear` | `Char_ActAppear` | Action 0: the character appears (then the action's kind runs at once). |
| 1 | `Char_RunKindStep` | `Char_RunKindStep` | Clears the status bit before calling the handler for this step of the action. |
| 2 | `actor_action_two_secondary_resource_animation_candidate` | `actor_action_two_secondary_resource_animation_candidate` | no C yet |
| 3 | `Char_RunActionThree` | `func_0059CC00` | Runs a character's hurt action (action 3): being hit, knocked down, thrown, getting up. |
| 4 | `Actor_RunDeadAction` | `func_0059D250` | Runs a character's "dead" action (action 4): tidies its hands, then runs the step for the way it is dying. |
| 5 | `Actor_RunActionFive` | `Actor_RunActionFiveF2` | Action 5 of a character or NPC: sets its status flags, on the first frame lets go of the direction it kept since the camera cut when this machine plays it, and runs the step from the table. |
| 6 | `Char_StepAction6` | `Char_StepAction6` | Runs action 6, a scripted motion: clears the movement and the motion layers at step 0, shows the actor at step 1, then plays the script's motion and its callback. |
| 7 | `Noop_Void` | `func_00652CA0` | (empty) File 1 only. |
| 8 | `actor_dispatch_noop` | `func_00640860` | Empty function. |
| 9 | `actor_dispatch_noop` | `func_00640860` | Empty function. |
| 10 | `actor_dispatch_noop` | `func_00640860` | Empty function. |
| 11 | `actor_dispatch_noop` | `func_00640860` | Empty function. |
| 12 | `actor_dispatch_noop` | `func_00640860` | Empty function. |
| 13 | `actor_dispatch_noop` | `func_00640860` | Empty function. |

### The 226 steps of action 1

Action 1 holds almost everything a character does by choice: standing, walking, running, turning, doors, picking
things up, using items and the scripted moves of cutscenes. Its step, `act[1]`, picks one of 226 functions.

Both games have 226 steps. 114 of them run the very same function in both games, at the same number. Many of the
others do the same job under another function, such as the lift going up or down (steps 0x0F and 0x10). A few
differ: step 0x0C does nothing in File 1 and stands in File 2. The last column gives both games' descriptions
wherever the functions differ, so you can compare them. File 1's table has two more rows, 226 and 227, which hold
zero.

Sources: File 1's table is `D_006DED10` in `src/menus/in_game/game_extra_tables_f1.c`; File 2's is `jtbl_006DED10`
in `src/game/player/action_tables_f2.c`. The descriptions are the first sentence of each function's opening comment in
the code. "No C yet" is a function nobody has turned into C, so it has no description. Names that start with `func_`
are functions nobody has named yet; many of the long lower-case names are old guesses that will be replaced.

| Step (hex) | Step | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|---|
| 0x00 | 0 | `Char_StepStand` | same | Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x01 | 1 | `Char_StepTurn` | same | Kind 1/2 of action 1: turning on the spot (act[1] 1 one way, else the other). |
| 0x02 | 2 | `Char_StepTurn` | same | Kind 1/2 of action 1: turning on the spot (act[1] 1 one way, else the other). |
| 0x03 | 3 | `Char_StepWalk` | same | Action 1, steps 3-5: walking (turning left 4, right 5), its motion 0x2003 at the walking speed. |
| 0x04 | 4 | `Char_StepWalk` | same | Action 1, steps 3-5: walking (turning left 4, right 5), its motion 0x2003 at the walking speed. |
| 0x05 | 5 | `Char_StepWalk` | same | Action 1, steps 3-5: walking (turning left 4, right 5), its motion 0x2003 at the walking speed. |
| 0x06 | 6 | `Char_StepRun` | same | The run steps of action 1: runs ahead with motion 0x2005 (turning left in step 7 and right in step 8 at the turn speed), and goes back to standing when the motion changes. |
| 0x07 | 7 | `Char_StepRun` | same | The run steps of action 1: runs ahead with motion 0x2005 (turning left in step 7 and right in step 8 at the turn speed), and goes back to standing when the motion changes. |
| 0x08 | 8 | `Char_StepRun` | same | The run steps of action 1: runs ahead with motion 0x2005 (turning left in step 7 and right in step 8 at the turn speed), and goes back to standing when the motion changes. |
| 0x09 | 9 | `actor_action_one_states_09_0a_0b` | same | Turns the character while it walks forward, with the walk motion running at its own speed. |
| 0x0A | 10 | `actor_action_one_states_09_0a_0b` | same | Turns the character while it walks forward, with the walk motion running at its own speed. |
| 0x0B | 11 | `actor_action_one_states_09_0a_0b` | same | Turns the character while it walks forward, with the walk motion running at its own speed. |
| 0x0C | 12 | `actor_action_one_step0c_secondary_noop` | `Char_StepStand` | File 1: Empty function. File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x0D | 13 | `actor_action_one_step0c_secondary_noop` | `Char_StepStand` | File 1: Empty function. File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x0E | 14 | `actor_action_one_step0c_secondary_noop` | `Char_StepStand` | File 1: Empty function. File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x0F | 15 | `Player_LiftEnterA` | `Player_LiftEnterUp` | File 1: Plays motion 0x205D, then waits on the lift floor check and moves to step 0x34 when the lift is not moving. File 2: Action handler of a player: step 0 enters state 0x1A (byte 0x54B) and falls into step 1, which starts motion 0x205D, blending over 6 frames unless it comes from motion 0x205C. |
| 0x10 | 16 | `Player_LiftEnterB` | `Player_LiftEnterDown` | File 1: Plays motion 0x205E, then waits on the lift floor check and moves to step 0x34 when the lift is not moving (the 0x205D twin). File 2: The same steps as Player_LiftEnterUp with motion 0x205E, asking Zone_CheckLiftFloor with 1. |
| 0x11 | 17 | `hold_visual1e_secondary_descriptor` | same | Holds motion D_006DC410 on top of the standing one until sub-step 0xFF, then plays D_006DC418 and stands; the standing motion is the unhurt one whatever its condition. |
| 0x12 | 18 | `Char_WalkToSpotThenPlayThreeMotions` | same | Normal action, step 0x12: the character walks to its spot and plays three animations in a row. |
| 0x13 | 19 | `Char_WalkToSpotThenPlayLongMotion` | `func_0060B880` | Normal action, steps 0x13 and 0x47: the character walks to its spot and plays one long animation there (a scripted move; which scenes use these two steps is not known yet). File 2: no C yet. |
| 0x14 | 20 | `Char_WalkToSpotPlayLongMotionNoShadow` | `func_0060BE10` | Normal action, steps 0x14 and 0x3B: as steps 0x13 and 0x47 (the function above), but the character casts no shadow, holds its hit timer all through, and takes its animations from D_006DC3F0. File 2: no C yet. |
| 0x15 | 21 | `Char_StepTurnRound` | same | Action 1, step 0x15 (?): turning round on the spot (motion 0x200A, then 0x200B), then standing. |
| 0x16 | 22 | `Char_StepPickUp` | `func_00641F50` | Action 1/0x16: picking up item unkC7A (Char_StartPickUp): (0-2) the motion for its height (or a carried one's), (3) until the frame it's taken, then asks for it (online: the server answers in unkB34, 4), (5) partners wait and take it (apply_inventory_admission), players until pickup_confirmation_ui_service says, (6) the rest of the motion, (7) back to standing. File 2: no C yet. |
| 0x17 | 23 | `Char_StepDoor` | same | first draft; File 1: 191 instructions differ (original: 376), File 2: 192 instructions differ (original: 376) Both games. |
| 0x18 | 24 | `Player_UseDoor` | same | Walks the actor to its door spot, plays the door's own motion and starts the door model at its frame, then returns to idle. |
| 0x19 | 25 | `actor_action_one_step19_secondary_noop` | `Char_StepStand` | File 1: Empty function. File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x1A | 26 | `Char_AlignAndHoldForPickUpConfirm` | same | Normal action, step 0x1A: a character walks to its spot beside something, bends to it, and waits for the "pick this up?" answer. |
| 0x1B | 27 | `actor_action_one_step1b_root_distance` | `Player_DoorSlideOut` | File 1: Plays motion 0x204B until its root motion has moved 120 units sideways, then plays 0x2024 and returns to idle. File 2: Action handler: step 0 enters state 0xD, step 1 starts motion 0x204B and starts adding up the root motion's x, step 2 adds each frame's move until the sum reaches 120 and starts motion 0x2024, step 3 waits for the animation and ends through Job_SendOwnKind4ToStep5F2, and step 0xFF restarts the action with motion 0x2050 (for the local player it also drops the stick direction kept over a camera cut). |
| 0x1C | 28 | `actor_action_one_step1c_motion204c` | `func_006448A0` | File 1: Plays motion 0x204C, then returns the actor to its idle state when it ends. File 2: Empty function. |
| 0x1D | 29 | `Player_DoorPush` | `func_006448B0` | Walks to the door spot, then plays the first two motions of one of three sets (0x203A, 0x203D or 0x2040 by act[3]) and turns the actor round. File 2: no C yet. |
| 0x1E | 30 | `actor_action_one_step1e_motion_three` | same | Plays the last motion of one of three sets (0x203C, 0x203F or 0x2042 by act[3]), then stops the actor and returns to idle. |
| 0x1F | 31 | `actor_action_one_step1f_secondary_noop` | `Char_StepStand` | File 1: Empty function. File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x20 | 32 | `actor_action_one_step20_motion204d` | `Char_StepStand` | File 1: Plays motion 0x204D, then returns the actor to its idle state when it ends. File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x21 | 33 | `actor_action_one_states21_22_motion` | same | Plays the list of motions of action 1 step 0x21 or 0x22, turning a remote player by the stored step meanwhile, then returns the character to idle. |
| 0x22 | 34 | `actor_action_one_states21_22_motion` | same | Plays the list of motions of action 1 step 0x21 or 0x22, turning a remote player by the stored step meanwhile, then returns the character to idle. |
| 0x23 | 35 | `Char_StepScriptedMotion` | same | Starts a scripted actor's motion on its first step and advances it afterwards, applying a pending second track motion. |
| 0x24 | 36 | `actor_action_one_state24_request_wait_and_motion_candidate` | same | no C yet |
| 0x25 | 37 | `actor_action_one_step25_completion` | same | Plays motion 0x2057, then at the end of its animation plays motion 0x2051 and returns the actor to action 1. |
| 0x26 | 38 | `Char_StepDoorMotion` | same | Walks to the door spot, then plays the door's motion from the table and starts the door at the motion's event frame. |
| 0x27 | 39 | `Char_StepDoorMotion` | same | Walks to the door spot, then plays the door's motion from the table and starts the door at the motion's event frame. |
| 0x28 | 40 | `Char_StepDoorMotion` | same | Walks to the door spot, then plays the door's motion from the table and starts the door at the motion's event frame. |
| 0x29 | 41 | `Char_StepDoorMotion` | same | Walks to the door spot, then plays the door's motion from the table and starts the door at the motion's event frame. |
| 0x2A | 42 | `func_0063F060` | same | no C yet |
| 0x2B | 43 | `func_0063F5D0` | `Player_DoorExit` | File 1: Goes through a door: walks to its spot, plays motion 0x2053, marks the player as leaving at frame 500, then fades out and changes room. File 2: Action handler for entering a door: step 0 enters state 0xB, requests the room owner when the actor has the byte at 0xABA, remembers the door spot from the actor's members and steps toward it; later steps keep stepping, start motion 0x2053 and run the animation (setting flag 0x10000 on the event frame), start the color fade, and step 4 either restarts the action (type 1) or runs the admitted cross-room action. |
| 0x2C | 44 | `Char_WalkOnThroughDoorway` | `func_00646710` | no C yet File 2: no C yet. |
| 0x2D | 45 | `Player_LiftRecover` | same | Puts the actor back at its saved spot and plays motion 0x2054, then returns to idle with a short guard time. |
| 0x2E | 46 | `actor_action_one_state2e_motion_gate_and_bd0_handshake_candidate` | same | no C yet |
| 0x2F | 47 | `Char_StepTakeInHand` | same | Action 1/0x2F: taking item unkC7F in hand (Char_StartUseItem): (0) the motion, the item into the hand (or put away if it's the one held), its effect's frames; (1) until the motion ends, then standing (or action 0x40 if asked). |
| 0x30 | 48 | `Char_HideAtAction1Step30` | same | Action 1, step 0x30: the character stays where it is, hidden. |
| 0x31 | 49 | `actor_action_one_step31_motion2017` | same | Plays motion 0x2017, then returns the actor to its idle state when it ends or passes frame 18. |
| 0x32 | 50 | `actor_action_one_step32_noop` | `Char_StepStand` | File 1: Empty function. File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x33 | 51 | `Char_StepDoorAlign` | `Char_StepDoorAlignF2` | File 1: Walks to the door spot, then eases the character onto it, facing it, before going on to the next state. File 2: A character walks to a set spot, lines itself up there, and goes on to step 0x34 of the normal action. |
| 0x34 | 52 | `actor_action_one_step34_motion205f_hold` | `Player_LiftWait` | File 1: Starts motion 0x205F and holds it, ticking the animation. File 2: Action handler of a player: starts motion 0x205F (blending over 6 frames, or at once from motion 0x205C) and then plays it at the speed at 0xBC0. |
| 0x35 | 53 | `Char_ClimbToDoorLevelThenPlayAction` | `f2_func_006482D0` | Normal action, steps 0x35, 0x5E and 0x63: the character climbs up or down to the level of a door spot, then plays the step's animation. File 2: no C yet. |
| 0x36 | 54 | `Player_LiftBoardOnline` | `func_006487D0` | Walks the actor to the grid slot it pushes, counts it onto the slot in session modes 1 and 2, and plays the slot's lift motion (0x202B or 0x2053). File 2: no C yet. |
| 0x37 | 55 | `Player_LiftLeaveOnline` | `func_00648D30` | Takes the actor off its grid slot (counting it off in session modes 1 and 2), plays the slot's lift-down motion (0x202C or 0x2054) and returns to idle. File 2: no C yet. |
| 0x38 | 56 | `Char_StepReload` | same | Loads the weapon in hand (action 1, steps 0x38, 0x3E and 0x3F) from what the character carries: a whole magazine if it has one, else round by round, with the motions for its kind of weapon. |
| 0x39 | 57 | `actor_action_one_step39_anchor` | same | Puts the actor on its stand point and heading, then holds the middle motion of one of three sets (0x203B, 0x203E or 0x2041). |
| 0x3A | 58 | `actor_action_one_state3a_contact_bounded_root_compensation_candidate` | same | no C yet |
| 0x3B | 59 | `Char_WalkToSpotPlayLongMotionNoShadow` | `func_0060BE10` | Normal action, steps 0x14 and 0x3B: as steps 0x13 and 0x47 (the function above), but the character casts no shadow, holds its hit timer all through, and takes its animations from D_006DC3F0. File 2: no C yet. |
| 0x3C | 60 | `play_visual_42_then_return` | same | Plays motion D_0023AC58, then stands. |
| 0x3D | 61 | `Char_StepStand` | `func_0060E6C0` | Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. File 2: no C yet. |
| 0x3E | 62 | `Char_StepReload` | same | Loads the weapon in hand (action 1, steps 0x38, 0x3E and 0x3F) from what the character carries: a whole magazine if it has one, else round by round, with the motions for its kind of weapon. |
| 0x3F | 63 | `Char_StepReload` | same | Loads the weapon in hand (action 1, steps 0x38, 0x3E and 0x3F) from what the character carries: a whole magazine if it has one, else round by round, with the motions for its kind of weapon. |
| 0x40 | 64 | `Char_StepCombineItems` | same | Loads one item with another, both picked on the item screen (loadItem, loadWith; action 1, step 0x40). |
| 0x41 | 65 | `Char_StepStand` | `func_0060BE10` | Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. File 2: no C yet. |
| 0x42 | 66 | `Char_WalkOutThroughDoor` | same | Normal action, steps 0x42 and 0x65: a character walks out through a door. |
| 0x43 | 67 | `actor_action_one_states43_66_offset_motion2021_recovery_candidate` | same | no C yet |
| 0x44 | 68 | `Char_GoThroughDoor` | same | Goes through a door from where it stands: plays motion 0x205D (step 0x44) or 0x205E for the frames the door type's row gives, then fades out and changes room. |
| 0x45 | 69 | `actor_action_one_states45_5c_consume` | `Player_LiftArrive` | File 1: Plays motion 0x205D (step 0x45) or 0x205E, using up the actor's walk distance by its root motion; at 0 it goes to step 0x34. File 2: Action handler: step 0 refreshes the actor's class, moves it to its saved position and starts the effect, step 1 starts motion 0x205D or 0x205E by the action step and remembers the distance at 0xACC, step 2 counts the distance down by the speed at 0x4E8 and, when spent, restarts the action 1 step 0x34 and sends the state message. |
| 0x46 | 70 | `actor_action_one_step46_motion2018` | `Char_StepStand` | File 1: Plays motion 0x2018, then returns the actor to its idle state when it ends. File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x47 | 71 | `Char_WalkToSpotThenPlayLongMotion` | `func_0060B880` | Normal action, steps 0x13 and 0x47: the character walks to its spot and plays one long animation there (a scripted move; which scenes use these two steps is not known yet). File 2: no C yet. |
| 0x48 | 72 | `actor_action_one_states48_49_direct` | `Char_PlayScriptedMotion` | File 1: Plays the actor's motion-set 1 (step 0x48) or set 2 (step 0x49) motion on all tracks, counting each loop. File 2: Action handler: steps 0 and 1 pick the motion by the action's step (0x48 or 0x49, the second possibly swapped for the value at 0xFF2 and with a random wait of 5 to 14), set the bytes at 0xCE8 and 0xCE9 and start the motion; step 2 runs the animation, then either counts the byte at 0xFD4 up or counts the wait down and returns to step 1. |
| 0x49 | 73 | `actor_action_one_states48_49_direct` | `Char_PlayScriptedMotion` | File 1: Plays the actor's motion-set 1 (step 0x48) or set 2 (step 0x49) motion on all tracks, counting each loop. File 2: Action handler: steps 0 and 1 pick the motion by the action's step (0x48 or 0x49, the second possibly swapped for the value at 0xFF2 and with a random wait of 5 to 14), set the bytes at 0xCE8 and 0xCE9 and start the motion; step 2 runs the animation, then either counts the byte at 0xFD4 up or counts the wait down and returns to step 1. |
| 0x4A | 74 | `actor_action_one_step4a_motion1010_hold` | same | Starts motion 0x1010 and holds it, ticking the animation. |
| 0x4B | 75 | `Player_TurnInPlace` | same | Turns the actor left (step 0x4B) or right (step 0x4C) at its turn speed while playing motion 0x1013 or 0x1014. |
| 0x4C | 76 | `Player_TurnInPlace` | same | Turns the actor left (step 0x4B) or right (step 0x4C) at its turn speed while playing motion 0x1013 or 0x1014. |
| 0x4D | 77 | `Player_TurnLoopA` | `func_0064BDD0` | File 1: Action 1, substates 0x4D to 0x4F: holds motion 0x1011 while standing still (0x4D) or turning one way (0x4E) or the other (0x4F); a pending motion change goes to substate 0x4A. File 2: Holds motion 0x1011, turning the actor one way in substate 0x4E and the other in 0x4F; a motion change sends it to substate 0x4A. |
| 0x4E | 78 | `Player_TurnLoopA` | `func_0064BDD0` | File 1: Action 1, substates 0x4D to 0x4F: holds motion 0x1011 while standing still (0x4D) or turning one way (0x4E) or the other (0x4F); a pending motion change goes to substate 0x4A. File 2: Holds motion 0x1011, turning the actor one way in substate 0x4E and the other in 0x4F; a motion change sends it to substate 0x4A. |
| 0x4F | 79 | `Player_TurnLoopA` | `func_0064BDD0` | File 1: Action 1, substates 0x4D to 0x4F: holds motion 0x1011 while standing still (0x4D) or turning one way (0x4E) or the other (0x4F); a pending motion change goes to substate 0x4A. File 2: Holds motion 0x1011, turning the actor one way in substate 0x4E and the other in 0x4F; a motion change sends it to substate 0x4A. |
| 0x50 | 80 | `Player_TurnLoopB` | `func_0064BF20` | File 1: As Player_TurnLoopA, for substates 0x50 to 0x52 and motion 0x1015. File 2: Holds motion 0x1015, turning the actor one way in substate 0x51 and the other in 0x52; a motion change sends it to substate 0x4A. |
| 0x51 | 81 | `Player_TurnLoopB` | `func_0064BF20` | File 1: As Player_TurnLoopA, for substates 0x50 to 0x52 and motion 0x1015. File 2: Holds motion 0x1015, turning the actor one way in substate 0x51 and the other in 0x52; a motion change sends it to substate 0x4A. |
| 0x52 | 82 | `Player_TurnLoopB` | `func_0064BF20` | File 1: As Player_TurnLoopA, for substates 0x50 to 0x52 and motion 0x1015. File 2: Holds motion 0x1015, turning the actor one way in substate 0x51 and the other in 0x52; a motion change sends it to substate 0x4A. |
| 0x53 | 83 | `actor_action_one_states53_54_55` | same | Turns the actor at its turn speed (right for steps 0x53 and 0x54, left for 0x55) while playing motion 0x1012. |
| 0x54 | 84 | `actor_action_one_states53_54_55` | same | Turns the actor at its turn speed (right for steps 0x53 and 0x54, left for 0x55) while playing motion 0x1012. |
| 0x55 | 85 | `actor_action_one_states53_54_55` | same | Turns the actor at its turn speed (right for steps 0x53 and 0x54, left for 0x55) while playing motion 0x1012. |
| 0x56 | 86 | `actor_action_one_step56_door` | `Player_DoorEnter` | File 1: Walks the actor to its door spot and plays motion 0x1016, then goes to step 0x4A. File 2: Action handler of a player going to a door: step 0 keeps the spot at 0xABC and the heading at 0xAC8 and starts walking there, and steps go on until the player has arrived. |
| 0x57 | 87 | `actor_action_one_step57_door3` | `Player_DoorEnterQuick` | File 1: Walks the actor to its door spot (way 3) and plays motion 0x1017, then returns to idle. File 2: Action handler for leaving a door: on a motion change it restarts the action 1 step 0x4A; otherwise step 0 remembers the door spot from the actor's members and steps toward it, later steps keep stepping, then start motion 0x1017 and wait for it, and step 0xFF restarts the action with motion 0x2050. |
| 0x58 | 88 | `actor_action_one_step58_vertical` | `Player_DropIntoWater` | File 1: Walks to the door spot and plays a drop (motion 0x1018) until the actor reaches the floor, then lands with a footstep, a splash and motion 0x1019. File 2: Action handler for a door jump: step 0 remembers the door spot and steps toward it; later steps start motion 0x1018, wait for it, fall until the actor reaches the floor, start motion 0x1019 with the surface effects and wait again before restarting the actor at action 1 step 0x4A. |
| 0x59 | 89 | `actor_action_one_step59_motion101a` | same | Stops the actor and plays motion 0x101A with a short guard time, then goes to step 0x4A. |
| 0x5A | 90 | `actor_action_one_step5a_halfturn` | same | Plays motion 0x101B, turns the actor round, plays 0x101C, then goes to step 0x4A. |
| 0x5B | 91 | `Char_GoThroughDoor` | same | Goes through a door from where it stands: plays motion 0x205D (step 0x44) or 0x205E for the frames the door type's row gives, then fades out and changes room. |
| 0x5C | 92 | `actor_action_one_states45_5c_consume` | `Player_LiftArrive` | File 1: Plays motion 0x205D (step 0x45) or 0x205E, using up the actor's walk distance by its root motion; at 0 it goes to step 0x34. File 2: Action handler: step 0 refreshes the actor's class, moves it to its saved position and starts the effect, step 1 starts motion 0x205D or 0x205E by the action step and remembers the distance at 0xACC, step 2 counts the distance down by the speed at 0x4E8 and, when spent, restarts the action 1 step 0x34 and sends the state message. |
| 0x5D | 93 | `Char_StepDoorAlign` | `Char_StepDoorAlignF2` | File 1: Walks to the door spot, then eases the character onto it, facing it, before going on to the next state. File 2: A character walks to a set spot, lines itself up there, and goes on to step 0x34 of the normal action. |
| 0x5E | 94 | `Char_ClimbToDoorLevelThenPlayAction` | `f2_func_006482D0` | Normal action, steps 0x35, 0x5E and 0x63: the character climbs up or down to the level of a door spot, then plays the step's animation. File 2: no C yet. |
| 0x5F | 95 | `actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate` | same | no C yet |
| 0x60 | 96 | `Char_FallDownLieAndGetUp` | `func_0060C370` | A character falls down, lies there, and gets up. File 2: no C yet. |
| 0x61 | 97 | `align_scripted_target_wait_then_move` | `Char_AlignWaitThenMoveF2` | File 1: Walks to a spot and heading, waits there for a set number of frames, then walks on for a set distance and stands. File 2: A character walks to a set spot and heading, waits there, then walks on a set distance and stands. |
| 0x62 | 98 | `Player_ConditionChangeMotion` | `Char_PlayConditionMotion` | File 1: Plays the motion that changes the actor's look from its last health condition to its present one (table D_006E77B0), or returns to idle. File 2: Action handler: picks the motion from the table D_00728F40 by the byte at 0xBB3 and the actor's condition (column 3 while flag 8 is set), starts it and waits for the animation; the motion 0x2050 or the end of the animation restarts the action at step 1. |
| 0x63 | 99 | `Char_ClimbToDoorLevelThenPlayAction` | `f2_func_006482D0` | Normal action, steps 0x35, 0x5E and 0x63: the character climbs up or down to the level of a door spot, then plays the step's animation. File 2: no C yet. |
| 0x64 | 100 | `Char_GoToDoorAndTurnAround` | same | Written this way so it rebuilds the original exactly; the game plays the same. |
| 0x65 | 101 | `Char_WalkOutThroughDoor` | same | Normal action, steps 0x42 and 0x65: a character walks out through a door. |
| 0x66 | 102 | `actor_action_one_states43_66_offset_motion2021_recovery_candidate` | same | no C yet |
| 0x67 | 103 | `actor_action_one_state67_align_wait_and_consume_root_distance_candidate` | same | no C yet |
| 0x68 | 104 | `Char_WalkOnThroughDoorway` | `func_00646710` | no C yet File 2: no C yet. |
| 0x69 | 105 | `Char_StepDoorMotion` | same | Walks to the door spot, then plays the door's motion from the table and starts the door at the motion's event frame. |
| 0x6A | 106 | `Char_StepDoorMotion` | same | Walks to the door spot, then plays the door's motion from the table and starts the door at the motion's event frame. |
| 0x6B | 107 | `align_actor_then_play_descriptor2d3` | same | Written this way so it rebuilds the original exactly; the game plays the same. |
| 0x6C | 108 | `play_resource_flagged_descriptor2d5` | `func_00605590` | Plays motion D_006DC118 with the door's model moving along and the top flag of the item in hand's object set, then turns half round and goes on to step 0x6D. File 2: no C yet. |
| 0x6D | 109 | `initialize_resource_flag` | `func_00605820` | File 1: Clears the top flag of the object in hand, then plays the motion D_006DC138 of action 0x2B and stays in it. File 2: Action-state handler: marks the actor busy (status flags, byte 0x54B = 0x2B), starts the motion set entry at D_0071DC78 (phase 0 sets the state up and falls into phase 1) and plays it from then on. |
| 0x6E | 110 | `play_resource_release_descriptors2d7_26e` | same | Plays motion D_006DC120 with the door's model moving along and the top flag of the item in hand's object cleared, turns half round with motion D_006DC140 and stands. |
| 0x6F | 111 | `play_descriptor_2d6_with_task` | same | Plays the motion reference of descriptor 0x2D6 with the actor flags set and binds a callback task, waits for the animation and then returns to the base action with motion 0x2050. |
| 0x70 | 112 | `snap_saved_target_and_loop_descriptor2d4` | same | Puts o at the door's spot and heading at once and holds motion D_006DC130 there. |
| 0x71 | 113 | `align_states71_72` | `Char_GoToDoorAndStartModelF2` | File 1: Written this way so it rebuilds the original exactly; the game plays the same. File 2: Written this way so it rebuilds the original exactly; the game plays the same. |
| 0x72 | 114 | `align_states71_72` | `Char_GoToDoorAndStartModelF2` | File 1: Written this way so it rebuilds the original exactly; the game plays the same. File 2: Written this way so it rebuilds the original exactly; the game plays the same. |
| 0x73 | 115 | `align_states71_72` | `Char_GoToDoorAndStartModelF2` | File 1: Written this way so it rebuilds the original exactly; the game plays the same. File 2: Written this way so it rebuilds the original exactly; the game plays the same. |
| 0x74 | 116 | `Char_PlayAction2DMotion` | `func_00606390` | File 1: Plays the motion D_006DC170 of action 0x2D and stays in it. File 2: Plays the looping motion of action 0x2D and ticks its animation. |
| 0x75 | 117 | `Char_SteerWhileTurningInPlace` | same | Turns the actor by its turn speed, one way in step 0x75 and the other in step 0x76, while it holds motion 0x2DE; goes to action 1 step 0x74 when the motion set changes. |
| 0x76 | 118 | `Char_SteerWhileTurningInPlace` | same | Turns the actor by its turn speed, one way in step 0x75 and the other in step 0x76, while it holds motion 0x2DE; goes to action 1 step 0x74 when the motion set changes. |
| 0x77 | 119 | `steer_states77_78_79` | same | Steps 0x77 to 0x79 of action 1: holds the moving motion D_006DC188 going straight on (0x77) or turning one way or the other (0x78, 0x79); interrupted, it goes to step 0x74. |
| 0x78 | 120 | `steer_states77_78_79` | same | Steps 0x77 to 0x79 of action 1: holds the moving motion D_006DC188 going straight on (0x77) or turning one way or the other (0x78, 0x79); interrupted, it goes to step 0x74. |
| 0x79 | 121 | `steer_states77_78_79` | same | Steps 0x77 to 0x79 of action 1: holds the moving motion D_006DC188 going straight on (0x77) or turning one way or the other (0x78, 0x79); interrupted, it goes to step 0x74. |
| 0x7A | 122 | `steer_states7a_7b_7c` | same | As steer_states77_78_79, for steps 0x7A to 0x7C and motion D_006DC190. |
| 0x7B | 123 | `steer_states7a_7b_7c` | same | As steer_states77_78_79, for steps 0x7A to 0x7C and motion D_006DC190. |
| 0x7C | 124 | `steer_states7a_7b_7c` | same | As steer_states77_78_79, for steps 0x7A to 0x7C and motion D_006DC190. |
| 0x7D | 125 | `play_descriptor_2dd_then_step_74` | same | Plays the motion reference of descriptor 0x2DD, waits for the animation and switches to action 1 step 0x74. |
| 0x7E | 126 | `play_descriptor_2e1_then_return` | same | Plays the motion reference of descriptor 0x2E1, waits for the animation and then returns to the base action with motion 0x2050. |
| 0x7F | 127 | `align_then_play_descriptor399` | `Char_GoToSpotThenPlayMotionF2` | File 1: Goes to a spot, plays motion D_006DC1D0 without a shadow and goes on to step 0x81. File 2: The character goes to a spot, plays one animation there (with no shadow) and goes on to step 0x81. |
| 0x80 | 128 | `play_descriptors39c_39e_clear_mask2` | same | Plays motions D_006DC1F0 and D_006DC200 without a shadow, then stands. |
| 0x81 | 129 | `initialize_visual31_and_loop` | `func_00607050` | File 1: Plays the motion D_006DC1D8 of action 0x31 and stays in it. File 2: Plays the looping motion of action 0x31 and ticks its animation. |
| 0x82 | 130 | `play_side_motion_and_classify_collision` | `Char_EdgeSideways` | File 1: Moves sideways (step 0x82 to one side, others to the other) without a shadow; what the probe to that side finds stops the movement or sends o on to step 0x80. File 2: Normal action, step 0x82 and its twin: the character moves sideways, one way or the other, with no shadow. |
| 0x83 | 131 | `play_side_motion_and_classify_collision` | `Char_EdgeSideways` | File 1: Moves sideways (step 0x82 to one side, others to the other) without a shadow; what the probe to that side finds stops the movement or sends o on to step 0x80. File 2: Normal action, step 0x82 and its twin: the character moves sideways, one way or the other, with no shadow. |
| 0x84 | 132 | `Char_StepStand` | `func_0055DD90` | File 1: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. File 2: Action 0x30 with motion D_007179C0: plays it with all five move flags, status bit 0x2000 and flag 0x40, no shadow and no hits, then finishes the player's interaction job (func_00590380) and stands. |
| 0x85 | 133 | `Char_StepStand` | same | Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x86 | 134 | `Char_StepStand` | same | Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x87 | 135 | `Char_StepStand` | same | Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x88 | 136 | `Char_WalkToSpotThenPlayDoorEntry` | same | Starts a character's work at a door: it walks to the door's spot and plays the getting-into-place animation. |
| 0x89 | 137 | `finish_interaction_then_loop_ab9_pair` | `Char_EndInteractionAndWaitF2` | File 1: Ends an interaction and holds its waiting motion, one for door type 0x18 and one for the others. File 2: Ends a character's work at a door and holds its waiting animation (one for door type 0x18, one for the others). |
| 0x8A | 138 | `clear_interaction_flags_play_ab9_pair` | same | Leaves the zone it was using, plays the second motion of finish_interaction_then_loop_ab9_pair's two sets and stands. |
| 0x8B | 139 | `loop_ab9_pair_descriptor_plus_three` | same | Holds the third motion of the same two sets. |
| 0x8C | 140 | `play_ab9_pair_descriptor_plus_four` | same | Plays the fourth motion of the same two sets, then stands. |
| 0x8D | 141 | `func_005FABC0` | same | Plays motion D_0023AC48, then stands. |
| 0x8E | 142 | `align_states8e_8f` | `func_00607DE0` | Walks to the door spot, then plays the motion for the alignment and starts the next state. File 2: no C yet. |
| 0x8F | 143 | `align_states8e_8f` | `func_00607DE0` | Walks to the door spot, then plays the motion for the alignment and starts the next state. File 2: no C yet. |
| 0x90 | 144 | `complete_interaction_and_wait_timed` | `Char_EndInteractionAndHoldF2` | File 1: Written this way so it rebuilds the original exactly; the game plays the same. File 2: Written this way so it rebuilds the original exactly; the game plays the same. |
| 0x91 | 145 | `complete_interaction_and_wait_timed` | `Char_EndInteractionAndHoldF2` | File 1: Written this way so it rebuilds the original exactly; the game plays the same. File 2: Written this way so it rebuilds the original exactly; the game plays the same. |
| 0x92 | 146 | `play_visual33_exit_descriptors` | same | Plays the motion that ends an interaction (steps 0x92 to 0x95, another one when in danger), then stands; the first two also make a sound (kind 0 in File 1, 3 in File 2) and log event 0x12 for our player. |
| 0x93 | 147 | `play_visual33_exit_descriptors` | same | Plays the motion that ends an interaction (steps 0x92 to 0x95, another one when in danger), then stands; the first two also make a sound (kind 0 in File 1, 3 in File 2) and log event 0x12 for our player. |
| 0x94 | 148 | `play_visual33_exit_descriptors` | same | Plays the motion that ends an interaction (steps 0x92 to 0x95, another one when in danger), then stands; the first two also make a sound (kind 0 in File 1, 3 in File 2) and log event 0x12 for our player. |
| 0x95 | 149 | `play_visual33_exit_descriptors` | same | Plays the motion that ends an interaction (steps 0x92 to 0x95, another one when in danger), then stands; the first two also make a sound (kind 0 in File 1, 3 in File 2) and log event 0x12 for our player. |
| 0x96 | 150 | `play_visual34_descriptor16d` | `Char_StepStand` | File 1: Plays the motion D_006DC2C0 of action 0x34, then puts the actor back in action 1, standing (motion 0x2050). File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x97 | 151 | `play_visual34_descriptor16e` | `Char_StepStand` | File 1: As play_visual34_descriptor16d, with the motion D_006DC2C8. File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0x98 | 152 | `Player_StepPairedAction` | `func_00608D70` | Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions. File 2: no C yet. |
| 0x99 | 153 | `Player_StepPairedAction` | `func_00608D70` | Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions. File 2: no C yet. |
| 0x9A | 154 | `Player_StepPairedAction` | `func_00608D70` | Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions. File 2: no C yet. |
| 0x9B | 155 | `Player_StepPairedAction` | `func_00608D70` | Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions. File 2: no C yet. |
| 0x9C | 156 | `Player_StepPairedAction` | `func_00608D70` | Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions. File 2: no C yet. |
| 0x9D | 157 | `Player_StepPairedAction` | `func_00608D70` | Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions. File 2: no C yet. |
| 0x9E | 158 | `Player_StepPairedAction` | `func_00608D70` | Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions. File 2: no C yet. |
| 0x9F | 159 | `Player_StepPairedAction` | `func_00608D70` | Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions. File 2: no C yet. |
| 0xA0 | 160 | `Player_StepPairedAction` | `func_00608D70` | Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions. File 2: no C yet. |
| 0xA1 | 161 | `Char_ShoulderPartner` | same | Action 1, step 0x97: waits for the partner, steps beside it while both turn, plays the motions that put its arm over the character's shoulder, and goes on to step 0x98. |
| 0xA2 | 162 | `Char_StepReleasePair` | same | Releases a paired actor: plays the release motion and clears the hold flag on both characters. |
| 0xA3 | 163 | `Char_StepBeingRevived` | `func_006098B0` | Normal action, steps 0xA3 to 0xAC: a character on the ground is helped up by another. File 2: no C yet. |
| 0xA4 | 164 | `Char_StepBeingRevived` | `func_006098B0` | Normal action, steps 0xA3 to 0xAC: a character on the ground is helped up by another. File 2: no C yet. |
| 0xA5 | 165 | `Char_StepBeingRevived` | `func_006098B0` | Normal action, steps 0xA3 to 0xAC: a character on the ground is helped up by another. File 2: no C yet. |
| 0xA6 | 166 | `Char_StepBeingRevived` | `func_006098B0` | Normal action, steps 0xA3 to 0xAC: a character on the ground is helped up by another. File 2: no C yet. |
| 0xA7 | 167 | `Char_StepBeingRevived` | `func_006098B0` | Normal action, steps 0xA3 to 0xAC: a character on the ground is helped up by another. File 2: no C yet. |
| 0xA8 | 168 | `Char_StepBeingRevived` | `func_006098B0` | Normal action, steps 0xA3 to 0xAC: a character on the ground is helped up by another. File 2: no C yet. |
| 0xA9 | 169 | `Char_StepBeingRevived` | `func_006098B0` | Normal action, steps 0xA3 to 0xAC: a character on the ground is helped up by another. File 2: no C yet. |
| 0xAA | 170 | `Char_StepBeingRevived` | `func_006098B0` | Normal action, steps 0xA3 to 0xAC: a character on the ground is helped up by another. File 2: no C yet. |
| 0xAB | 171 | `Char_StepBeingRevived` | `func_006098B0` | Normal action, steps 0xA3 to 0xAC: a character on the ground is helped up by another. File 2: no C yet. |
| 0xAC | 172 | `Char_StepBeingRevived` | `func_006098B0` | Normal action, steps 0xA3 to 0xAC: a character on the ground is helped up by another. File 2: no C yet. |
| 0xAD | 173 | `restore_pair_partner_class_then_play_descriptorbc_and_return_candidate` | same | no C yet |
| 0xAE | 174 | `Char_HoldAtGrid` | same | Turns o square to the grid and holds motion D_006DC360 at a room grid object; when the object is gone o stands. |
| 0xAF | 175 | `Char_PlayMotionAtGrid` | `Char_PlayAtPushBoxF2` | File 1: Plays motion D_006DC368 at a room grid object; when the object is gone o stands. File 2: The character plays one animation (D_0071DE98) at a thing in the room that can be pushed; if the thing is gone, it stands. |
| 0xB0 | 176 | `Char_PushGridWithSound` | `Char_PushBoxWithSoundF2` | File 1: Plays the room grid object's sound and motion D_006DC370, sends request 4 about the object, then stands. File 2: The character plays a pushable thing's sound and the animation D_0071DEA0, sends "request 4" about the thing to the other players, then stands. |
| 0xB1 | 177 | `Char_SendGridRequest4AndPlay` | `Char_SendPushRequestAndStandF2` | File 1: Sends request 4 about the room grid object o uses, plays motion D_006DC378, then stands. File 2: The character sends "request 4" about the pushable thing it is using, plays the animation D_0071DEA8, then stands. |
| 0xB2 | 178 | `Char_PushTogether` | `func_0060ABC0` | Pushes an object of the room, together with whoever pushes it too: more hands push faster. File 2: no C yet. |
| 0xB3 | 179 | `Char_StepStand` | `func_0060EAF0` | Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. File 2: no C yet. |
| 0xB4 | 180 | `Char_EndGridPush` | `Char_EndPushF2` | File 1: Ends o's push of a room grid object: turns o square to the grid and holds motion D_006DC388; when the object is gone o stands. File 2: Ends a character's push of a thing in the room: the character is turned square to the room's grid and holds the animation D_0071DEB0; when the thing is gone it stands. |
| 0xB5 | 181 | `Char_StepReleasePair` | same | Releases a paired actor: plays the release motion and clears the hold flag on both characters. |
| 0xB6 | 182 | `play_visual36_descriptors125_126` | same | Plays motions D_006DC3B0 and D_006DC3B8 one after the other, then stands. |
| 0xB7 | 183 | `play_visual37_descriptorf6` | same | Plays visual 0x37 at the global animation speed: starts its motion reference, waits for the animation and then returns to the base action with motion 0x2050. |
| 0xB8 | 184 | `play_visual3f_motion2034_and_emit_sound` | same | Plays the motion D_006E77E0 names, with sound 0x28 at the frame given for the character's motion set and condition, then stands. |
| 0xB9 | 185 | `Char_PlayMotion2AThenNext` | `func_0060ED50` | Plays the motion D_006D5920 of action 0x2A, then puts the actor in action 1, substate 0xBA. File 2: no C yet. |
| 0xBA | 186 | `Char_PlayHoldMotion1` | `func_0060EF00` | Plays the motion D_006D5928 of action 0x2A and stays in it. File 2: no C yet. |
| 0xBB | 187 | `Char_PlayHoldMotion2` | `Char_StepStand` | File 1: Plays the motion D_006D5930 of action 0x2A and stays in it. File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0xBC | 188 | `Char_PlayMotionThenIdle1` | `Char_StepStand` | File 1: Plays the motion D_006D5938 of action 0x2A, then puts the actor back in action 1, standing (motion 0x2050). File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0xBD | 189 | `Char_PlayMotionThenIdle2` | `Char_StepStand` | File 1: As Char_PlayMotionThenIdle1, with the motion D_006D5940. File 2: Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. |
| 0xBE | 190 | `Char_SlideIntoSpotThenEndAction` | same | A character walks to a spot, settles onto it while one animation plays, and at frame 130 of that animation goes on to another step. |
| 0xBF | 191 | `Player_InteractionMotionA` | `f2_func_0055C520` | File 1: Plays the motion D_006D5958 of action 0x30, ends the player's job that waits for it and puts the actor back in action 1, standing (motion 0x2050); a pending motion change puts it back at once. File 2: Plays one motion of action 0x30 once, runs func_00590380 and returns the actor to its standing action and motion 0x2050; a motion change on the way ends it early. |
| 0xC0 | 192 | `play_hidden_flag_action30` | same | Plays motion D_006D5960 without a shadow, then goes on to step 0xC8. |
| 0xC1 | 193 | `Player_InteractionMotionB` | `func_0055C870` | File 1: As Player_InteractionMotionA, with the motion D_006D5968. File 2: Plays another motion of action 0x30 once, runs func_00590380 and returns the actor to its standing action and motion 0x2050; a motion change on the way ends it early. |
| 0xC2 | 194 | `Char_AlignAction30ToGoal` | same | Written this way so it rebuilds the original exactly; the game plays the same. |
| 0xC3 | 195 | `align_action30_offset_goal_wait_with_timeout_then_play_two_stage_exit_motion` | same | no C yet |
| 0xC4 | 196 | `delay_action3d_motion` | same | Waits D_0023A7F8 frames, plays motion D_006D5980 without a shadow, completes the event job's request and stands. |
| 0xC5 | 197 | `hold_action30_descriptor7092c8` | `func_0055D440` | File 1: Plays the motion D_006D5998 of action 0x30 and stays in it. File 2: Plays one motion of action 0x30 and ticks its animation. |
| 0xC6 | 198 | `play_ba0_flagged_action30` | same | Plays motion D_006D5988 without a shadow, completes the event job's request and stands. |
| 0xC7 | 199 | `play_ba0_ba4_flagged_action30` | `f2_func_0055D6D0` | File 1: Plays the motion D_006D59A0 of action 0x30, then puts the actor in action 1, substate 0xC8. File 2: play_ba0_ba4_flagged_action30's copy with its own motion (D_007179A0); it ends in action 1, substate 0xC8. |
| 0xC8 | 200 | `hold_action30_descriptor7092d8` | `func_0055D830` | File 1: Plays the motion D_006D59A8 of action 0x30 and stays in it. File 2: Plays another motion of action 0x30 and ticks its animation. |
| 0xC9 | 201 | `play_ba0_ba4_flagged_action30_c5` | `play_ba0_ba4_flagged_action30` | File 1: As play_ba0_ba4_flagged_action30, with the motion D_006D59B0 and substate 0xC5. File 2: Plays the motion D_006D59A0 of action 0x30, then puts the actor in action 1, substate 0xC8. |
| 0xCA | 202 | `Char_StepSinkToDeath` | `func_0055DA90` | A character sinks and dies. File 2: no C yet. |
| 0xCB | 203 | `play_paired_related_actor_motion` | same | Plays one half of a paired motion while the character it is linked to plays the other, then runs the zone's action. |
| 0xCC | 204 | `initialize_action3b_then_play` | same | Plays the motion D_006DC328 of action 0x3B and holds its last frame. |
| 0xCD | 205 | `initialize_numeric_action27_contact` | same | Plays the looping motion of action 0x27 and ticks its animation. |
| 0xCE | 206 | `align_actor_to_saved_goal` | `Char_PlayQuarterTurnAtSpotF2` | File 1: Walks to a spot, plays a motion, turns a quarter turn with the next one and goes on to step 0xCD (steps 0xCE and 0xCF turn opposite ways). File 2: Normal action, steps 0xCE and 0xCF: a character walks to a spot, plays one animation, turns a quarter turn into a second one, and goes on to step 0xCD. |
| 0xCF | 207 | `align_actor_to_saved_goal` | `Char_PlayQuarterTurnAtSpotF2` | File 1: Walks to a spot, plays a motion, turns a quarter turn with the next one and goes on to step 0xCD (steps 0xCE and 0xCF turn opposite ways). File 2: Normal action, steps 0xCE and 0xCF: a character walks to a spot, plays one animation, turns a quarter turn into a second one, and goes on to step 0xCD. |
| 0xD0 | 208 | `Char_StepSideRoll` | same | Rolls to one side (substate 0xD0 or 0xD1); by what the probe finds there it rolls on, stops after one of two distances and enters that follow-up substate, or stays in place. |
| 0xD1 | 209 | `Char_StepSideRoll` | same | Rolls to one side (substate 0xD0 or 0xD1); by what the probe finds there it rolls on, stops after one of two distances and enters that follow-up substate, or stays in place. |
| 0xD2 | 210 | `play_d2_d3_recovery_motion` | same | Plays the motion of step 0xD2 or 0xD3, turns a quarter turn to that step's side and goes back to step 0xCD. |
| 0xD3 | 211 | `play_d2_d3_recovery_motion` | same | Plays the motion of step 0xD2 or 0xD3, turns a quarter turn to that step's side and goes back to step 0xCD. |
| 0xD4 | 212 | `play_d4_d5_two_motions` | same | Plays two motions one after the other (a pair each for steps 0xD4 and 0xD5), then holds still until told to stand up. |
| 0xD5 | 213 | `play_d4_d5_two_motions` | same | Plays two motions one after the other (a pair each for steps 0xD4 and 0xD5), then holds still until told to stand up. |
| 0xD6 | 214 | `Char_PlayMotion27ThenIdle` | `f2_func_00558E50` | Plays the motion D_006D5820 of action 0x27, then puts the actor in action 1, substate 0xCD. File 2: no C yet. |
| 0xD7 | 215 | `actor_phase_sequence_motion02fc` | `Char_StepScriptedMotionD7` | File 1: Plays the motion D_006D54B0 of action 0x25 and stays in it. File 2: Step 0xD7 of action 1: plays one scripted motion of the character (motion class 0x25), frozen in place without a shadow, and keeps the animation going. |
| 0xD8 | 216 | `actor_phase_sequence_motion02fd` | `Char_StepScriptedMotionD8` | File 1: Plays the motion D_006D54B8 of action 0x25 and stays in it. File 2: Step 0xD8 of action 1: plays the next scripted motion of the character (motion class 0x25) and keeps the animation going. |
| 0xD9 | 217 | `Char_RecoverFromGrab` | `Char_StepScriptedMotionD9` | File 1: As Char_PlayMotionThenIdle1, for action 0x25 and the motion D_006D54C0. File 2: Step 0xD9 of action 1: plays one scripted motion of the character once, then returns it to its standing action and motion. |
| 0xDA | 218 | `Char_WalkToSpotThenSlideWithMotion` | same | no C yet |
| 0xDB | 219 | `Char_PlayShortMotionThenStand` | `Char_PlayShortMotionThenStandF2` | File 1: Plays a short motion from a table without a blend, waits for it to end, then makes the character stand. File 2: Plays a short motion from a table without a blend, waits for it to end, then makes the character stand. |
| 0xDC | 220 | `func_0054F1C0` | `Char_WalkToDoorSpotThenPlayMotionF2` | File 1: no C yet. File 2: Walks a character to the spot in front of a door, plays a short motion there and then makes it stand. |
| 0xDD | 221 | `Char_StepReleasePair` | same | Releases a paired actor: plays the release motion and clears the hold flag on both characters. |
| 0xDE | 222 | `play_descriptor2e3_turn_half_circle` | same | Plays the motion reference of descriptor 0x2E3, then turns the actor half a circle and switches to action 1 step 0x74. |
| 0xDF | 223 | `Char_WalkToSpotThenHoldMotionWithFlag` | `func_0054E290` | Motion kind 0x10 at a spot: walks to it (unless within 40), slides into place on motion D_006D54D0, plays D_006D54E0 and holds it for 434 frames (217 at double speed), putting on player flag unkAD6 (below 0x200) for our player, then plays D_006D54F0 and stands. File 2: no C yet. |
| 0xE0 | 224 | `delay_resource_release` | same | Waits 30 frames, then plays motion D_006DC148 with the top flag of the item in hand's object cleared and a sound at frame 16, and stands. |
| 0xE1 | 225 | `Char_UseHandItemAtDoorSpot` | `func_006DEF70` | The last entry of the player's scripted action table: walks to the door spot (standPos, standHeading), plays motion D_0023B3E8 with the top flag of the item in hand's object set, then clears the flag and stands (motion 0x2050, action 1). File 2: no C yet. |

## Motion kinds

A character's `motionKind` field is a short code for what its current move is, kept so that other code (enemies,
partners, the camera, the sounds) can check it without knowing the move. For example File 2's zombie grab checks
whether its target's motion kind is 0xB0, "held by an enemy", before it goes on (`zombie_grab_steps_f2.c`). The game has no table of these. This table lists every value our C sets
or tests, from a search of `src/` (`git grep motionKind`).

The name column gives the words the code's own comments use. "Not named yet" values still have the functions that
set them, which say which moves use them.

| Value (hex) | Value | Name | Places that set it | Set by, for example | Tested by, for example |
|---|---|---|---|---|---|
| 0x00 | 0 | nothing special | 206 | `Player_StepPairedAction`, `play_visual_42_then_return` | none found |
| 0x01 | 1 | not named yet | 3 | `Char_StepWalk`, `Partner_SetActionForMoveStep2` | none found |
| 0x02 | 2 | not named yet | 2 | `actor_action_one_states_09_0a_0b` | `Player_SetStickButtons`, `Char_CheckObstacle` |
| 0x03 | 3 | not named yet | 3 | `Char_StepRun`, `Partner_SetActionForMoveStep2` | `Dog_ChooseTargetAction` |
| 0x05 | 5 | not named yet | 1 | `Char_StepTurnRound` | none found |
| 0x07 | 7 | not named yet | 5 | `Char_WalkOutThroughDoor`, `Char_WalkToSpotThenPlayThreeMotions` | none found |
| 0x08 | 8 | not named yet | 10 | `Char_PlayAtPushBoxF2`, `Char_PushBoxWithSoundF2` | `func_00822520`, `Player_BecomeZombie`, `count_other_actors_in_motion_8` |
| 0x09 | 9 | not named yet | 3 | `Char_AlignAndHoldForPickUpConfirm`, `Char_StartPickUp` | `run_single_actor_request_669340`, `ItemMenu_Run`, `draw_item_screen_item_model` |
| 0x0A | 10 | busy at a door | 8 | `Char_StepDoorHit`, `Char_StepDoor` | `RoomCamera_UpdateOverride`, `Enemy_CanTargetPlayer`, `Enemy_CanTargetPlayerF2` |
| 0x0B | 11 | 0xB, the code of these walk-to-a-spot moves | 12 | `Char_WalkToSpotThenPlayLongMotion`, `Char_WalkToSpotPlayLongMotionNoShadow` | none found |
| 0x0D | 13 | not named yet | 6 | `Char_AlignAndHoldForPickUpConfirm`, `Player_DoorSlideOut` | none found |
| 0x0E | 14 | not named yet | 1 | `actor_action_one_step1c_motion204c` | none found |
| 0x0F | 15 | not named yet | 3 | `Player_DoorPush`, `actor_action_one_step1e_motion_three` | none found |
| 0x10 | 16 | not named yet | 2 | `Char_WalkToSpotThenHoldMotionWithFlag` | none found |
| 0x11 | 17 | not named yet | 1 | `actor_action_one_step20_motion204d` | none found |
| 0x12 | 18 | not named yet | 3 | `actor_action_one_states21_22_motion`, `Char_UseItemOnCharacter` | `run_single_reference_request_6694c0` |
| 0x13 | 19 | not named yet | 2 | `actor_action_one_states21_22_motion` | none found |
| 0x14 | 20 | not named yet | 1 | `Char_StepScriptedMotion` | none found |
| 0x15 | 21 | not named yet | 2 | `admit_item_action_24_and_put_away_hand`, `actor_action_one_step25_completion` | `func_00822520`, `Partner_TakeOfferedItem`, `run_owned_item_reference_goal` |
| 0x16 | 22 | not named yet | 5 | `Char_ShoulderPartner`, `play_paired_related_actor_motion` | `Char_HandleJointRequest`, `Player_SetStickButtons`, `func_00823FF0` |
| 0x17 | 23 | not named yet | 3 | `Char_DrawItemForUse`, `Char_StartUseItem` | `Partner_StepUseItem` |
| 0x18 | 24 | not named yet | 1 | `Char_HideAtAction1Step30` | none found |
| 0x19 | 25 | not named yet | 1 | `actor_action_one_step31_motion2017` | none found |
| 0x1A | 26 | not named yet | 15 | `Char_ClimbToDoorLevelThenPlayAction`, `Partner_SetActionForMoveStep2` | `select_position_node_query_mode`, `advance_single_actor_navigation`, `set_single_actor_navigation_destination` |
| 0x1C | 28 | not named yet | 5 | `Char_DrawItemForUse`, `Char_StartCombineItems` | `Partner_StepCombineItem`, `ItemMenu_RunScreen` |
| 0x1D | 29 | not named yet | 2 | `actor_action_one_step46_motion2018`, `func_005FABC0` | none found |
| 0x1E | 30 | not named yet | 1 | `hold_visual1e_secondary_descriptor` | none found |
| 0x1F | 31 | getting up | 1 | `Char_StepGetUp` | none found |
| 0x20 | 32 | not named yet | 2 | `Char_PlayScriptedMotion`, `actor_action_one_states48_49_direct` | none found |
| 0x21 | 33 | not named yet | 10 | `Player_DoorEnter`, `Player_DoorEnterQuick` | none found |
| 0x22 | 34 | not named yet | 2 | `func_0064BDD0`, `Player_TurnLoopA` | none found |
| 0x23 | 35 | not named yet | 1 | `actor_action_one_states53_54_55` | none found |
| 0x24 | 36 | not named yet | 2 | `func_0064BF20`, `Player_TurnLoopB` | none found |
| 0x25 | 37 | not named yet | 6 | `actor_phase_sequence_motion02fc`, `actor_phase_sequence_motion02fd` | `Partner_ChooseGoal` |
| 0x26 | 38 | not named yet | 2 | `Char_PlayShortMotionThenStandF2`, `Char_PlayShortMotionThenStand` | none found |
| 0x27 | 39 | not named yet | 11 | `Char_PlayQuarterTurnAtSpotF2`, `align_actor_to_saved_goal` | `run_single_waypoint_actions_six_seven` |
| 0x28 | 40 | not named yet | 2 | `Char_FallDownLieAndGetUp` | `Player_RoomStartOwn` |
| 0x29 | 41 | not named yet | 2 | `Char_PlayConditionMotion`, `Player_ConditionChangeMotion` | none found |
| 0x2A | 42 | not named yet | 5 | `Char_PlayMotion2AThenNext`, `Char_PlayHoldMotion1` | none found |
| 0x2B | 43 | not named yet | 9 | `play_descriptor_2d6_with_task`, `align_actor_then_play_descriptor2d3` | `play_footstep_sound`, `run_partner_go_to_place_step`, `Npc_StartAction1StepE0From6D` |
| 0x2C | 44 | not named yet | 2 | `Char_GoToDoorAndStartModelF2`, `align_states71_72` | none found |
| 0x2D | 45 | not named yet | 10 | `Char_SteerWhileTurningInPlace`, `play_descriptor_2dd_then_step_74` | none found |
| 0x2E | 46 | not named yet | 2 | `steer_states77_78_79` | none found |
| 0x2F | 47 | not named yet | 2 | `steer_states7a_7b_7c` | none found |
| 0x30 | 48 | not named yet | 17 | `Char_SlideIntoSpotThenEndAction`, `Char_StepSinkToDeath` | `Partner_ChooseGoal`, `Partner_StepFollowFirstPlayer`, `maintain_reference_interaction` |
| 0x31 | 49 | not named yet | 11 | `Char_GoToSpotThenPlayMotionF2`, `align_then_play_descriptor399` | `GammaHunter_ChooseAction`, `run_single_waypoint_action_thirteen` |
| 0x32 | 50 | not named yet | 6 | `Char_WalkToSpotThenPlayDoorEntry`, `Char_EndInteractionAndWaitF2` | none found |
| 0x33 | 51 | not named yet | 4 | `Char_EndInteractionAndHoldF2`, `complete_interaction_and_wait_timed` | none found |
| 0x34 | 52 | not named yet | 2 | `play_visual34_descriptor16d`, `play_visual34_descriptor16e` | none found |
| 0x35 | 53 | not named yet | 2 | `Char_WalkToDoorSpotThenPlayMotionF2`, `Char_WalkToDoorSpotThenPlayMotion` | none found |
| 0x36 | 54 | not named yet | 1 | `play_visual36_descriptors125_126` | none found |
| 0x37 | 55 | not named yet | 2 | `play_visual37_descriptorf6` | none found |
| 0x38 | 56 | not named yet | 6 | `Char_StepDoorHit`, `Char_StepDoor` | none found |
| 0x39 | 57 | not named yet | 1 | `Char_StepDoorMotion` | `Char_PlayMotionSet0Events`, `Char_PlayMotionSet1Events` |
| 0x3A | 58 | not named yet | 1 | `Char_StepDoorMotion` | `RoomCamera_UpdateOverride` |
| 0x3B | 59 | not named yet | 3 | `initialize_action3b_then_play`, `Char_StepBeingRevived` | `Partner_ChooseGoal`, `test_single_actor_goal_interruption_mask`, `Partner_ShouldEndFightStep` |
| 0x3D | 61 | not named yet | 1 | `delay_action3d_motion` | none found |
| 0x3E | 62 | not named yet | 3 | `Item_PickUpFromRoom`, `take_from_owner` | none found |
| 0x3F | 63 | not named yet | 2 | `func_0063D680`, `play_visual3f_motion2034_and_emit_sound` | `func_007DB970` |
| 0x40 | 64 | not named yet | 4 | `Char_AlignWaitThenMoveF2`, `align_scripted_target_wait_then_move` | none found |
| 0x41 | 65 | not named yet | 12 | `Char_PlayMotionAndHoldGunLevel`, `Char_StepTiltTurnF2` | `Player_UpdateVirus`, `Player_SetStickButtons`, `Char2_IsInMotion41` |
| 0x42 | 66 | not named yet | 2 | `play_visual_42_then_return` | none found |
| 0x43 | 67 | not named yet | 2 | `Char_UseHandItemAtDoorSpot` | `Map_IsBlocked` |
| 0x46 | 70 | not named yet | 0 | none found | `Player_UpdateVirus` |
| 0x80 | 128 | not named yet | 19 | `Char_StepFire`, `Char_StepAimAtTarget` | `Partner_StepFireWeapon`, `Partner_HoldButton400UntilAction`, `Char_PlaceHandItem` |
| 0x90 | 144 | being shoved or knocked over | 19 | `Char_StepSideDrop`, `Char_StepShoved` | none found |
| 0xA0 | 160 | dying | 65 | `Player_BecomeZombie`, `Char_StepComputerRun` | `TentacleTip_ClingAndBite` |
| 0xB0 | 176 | held by an enemy | 10 | `Char_BittenByPattern`, `Char_HeldAndDragged` | `Crow_PeckGrabbedPlayer`, `Zombie_PlacedGrabWait`, `SeveredArms_WaitForHold` |

## Buttons

The game reads the controller in two ways, and each has its own bits. A **bit** is one yes-or-no piece of a number;
each button is one bit, so one number can hold every button at once ([GLOSSARY.md](GLOSSARY.md), "bit" and "mask").

### Controller buttons (menus and the pad reader)

The bits of `PadState.held`, `pressed`, `released` and `repeat` (in `gPadState`), which `PadState_Update` builds from
Sony's pad library every frame. The menus read these. Each is named for the button it is in the default
configuration. `held` is a button kept down, `pressed` one pushed this frame, `released` one let go this frame, and
`repeat` one held long enough to repeat, like a key on a keyboard.

Source: `config/enums/pad_button.tsv` and `include/capcom/pad_2.h`.

| Bit (hex) | Name in the code | Games | How sure | Why we think so |
|---|---|---|---|---|
| 0x0001 | `PAD_R3` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x0002 | `PAD_L3` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x0004 | `PAD_L2` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x0008 | `PAD_L1` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x0010 | `PAD_R2` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x0020 | `PAD_CIRCLE` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x0040 | `PAD_CROSS` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x0080 | `PAD_R1` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x0100 | `PAD_TRIANGLE` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x0200 | `PAD_SQUARE` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x0400 | `PAD_RIGHT` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x0800 | `PAD_LEFT` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x1000 | `PAD_DOWN` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x2000 | `PAD_UP` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x4000 | `PAD_SELECT` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |
| 0x8000 | `PAD_START` | both | proven | include/capcom/pad_2.h (PadState_Update builds it from the pad library's bit for that button) |

`PAD_DPAD` (0x3C00) is the four direction buttons together and `PAD_ALL` (0xFFFF) is every button.

### Game controls (what a character is told to do)

The bits of `Ctrl.pressed`, `released`, `cur` and `repeat`, one set per player (each character's `ctrl` field). These
are the game's own controls, not buttons: which button gives each depends on the control setup. The computer partners
write the same bits to steer their characters.

Source: `config/enums/ctrl_button.tsv` and `include/ctrl_bits.h`.

| Bit (hex) | Name in the code | Games | How sure | Why we think so |
|---|---|---|---|---|
| 0x1 | `CTRL_FORWARD` | both | good | include/ctrl_bits.h: the bit the walking checks test for forward |
| 0x2 | `CTRL_BACK` | both | good | include/ctrl_bits.h: the bit the walking checks test for back |
| 0x4 | `CTRL_LEFT` | both | lead | include/ctrl_bits.h: gStickDirectionBits (padread.c) gives 4 for a stick pushed left, and File 2's keyboard fallback pairs 0x4 with the Left Arrow key |
| 0x8 | `CTRL_RIGHT` | both | lead | include/ctrl_bits.h: gStickDirectionBits (padread.c) gives 8 for a stick pushed right, and File 2's keyboard fallback pairs 0x8 with the Right Arrow key |
| 0x10 | `CTRL_RUN` | both | good | include/ctrl_bits.h: the run bit of the walking checks; the partners set it to run (partner_ai/walking.c) |
| 0x20 | `CTRL_CONFIRM` | both | good | include/ctrl_bits.h: the action button, confirm at a door, zone or item |
| 0x40 | `CTRL_AIM_FREE` | both | good | include/ctrl_bits.h: aim at nothing in particular |
| 0x400 | `CTRL_AIM` | both | good | include/ctrl_bits.h: aim at the nearest target; the partners set it to aim (partner_ai/aiming_and_keeping_distance.c) |
| 0x440 | `CTRL_AIM_ANY` | both | good | include/ctrl_bits.h: CTRL_AIM / CTRL_AIM_FREE, either way of aiming |
| 0x800 | `CTRL_USE_ITEM` | both | good | include/ctrl_bits.h: use the item in hand (a reload, as a good guess) |
