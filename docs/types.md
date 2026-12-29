# Shared types

Offsets in the headers are File 1's, then File 2's where they differ (`0xDB0 / 0xDC0`).

## Actors

| Type | Header | What it is | Size (File 1 / File 2) | Pool |
|---|---|---|---|---|
| `Character` | `include/character.h` | player characters and computer partners | 0x10E0 / 0x1100 | `gPlayers`, 8 |
| `Npc` | `include/npc.h` | other people the scenario places | 0x1170 / 0x1180 | `gNpcPool`, 10 |
| `Enemy` | `include/enemy.h` | enemies | 0xD90 / 0xDB0 | `gEnemyPool`, 50 |

- All three start with the members in `include/actor_fields.h`, so code that needs only those works on any actor.
- `Character` and `Npc` then share `include/person_fields.h`.
- `Character` ends with the computer partner's state. `Npc` has its walk and script step. `Enemy` has its enemy set
  (`set`), target, sight ranges, interest in each player and `params`.
- `include/actor.h` has the small types they use: `IkChain`, `MotionTrack`, `EnemyMotions`.
- Some enemies have their own members after the shared ones, in a struct of their own.

A size or member that differs uses `VER(a, b)` or `#ifdef`. `SIZE_CHECK` and `OFFSET_CHECK` (`include/common.h`) stop
the build when a struct has the wrong size or offsets. The European File 1 has sizes of its own.

An unknown member is named by its offset (`unkB34`). `unk_B34` is one that an older header gave another shape.

## Old names

`object.h` defines `DrawObjFull` as `Character`, and `thing.h` defines `Thing` as `Enemy`. Most files still use the old
names. `include/old_names/` lays the old structs over the new ones; members with an `o_` prefix are old names that the
new struct uses for something else. Use the new names in new code.

## Other types

| Type | Header | What it is |
|---|---|---|
| `EnemySet` | `include/enemy.h` | a place an enemy can appear and its saved state (0x60 bytes, table `gEnemySets`) |
| `ThingDef`, `ThingKind` | `include/enemy.h` | an enemy type's variants and what each loads |
| `RoomEnemyKinds`, `NpcModel` | `include/enemy.h` | what a room loads for its enemies and people |
| `WorldState`, `WorldPlayer`, `ScriptTimers` | `include/world_state.h` | the scenario's state: flags, claims, players' places, rooms |
| `Slot1468` | `include/model.h` | a loaded model |
| `Ctrl` | `include/ctrl.h` | a controller's state |
| `SoftKeyboard` | `include/keyboard.h` | the lobby's on-screen keyboard (`lpSKey`) |

## Prototypes

Each function is declared once, in a header. Capcom's maths library is in `include/vu0.h`. Its matrices are `void *`,
because the game keeps them as `f32[16]`, `f32[4][4]` and `Mat44`. A few files declare a maths function differently to
match, with a `match:` note, and don't include `vu0.h`.

## Named numbers

`include/enums/` is generated from `config/enums/`. Edit the `.tsv` and run
`python3 -I tools/enums.py --emit include/enums`.

| Header | Numbers |
|---|---|
| `enemy_type.h` | `Enemy.kind` |
| `character.h` | the eight playable characters, `CHARACTER_KEVIN` (0) to `CHARACTER_CINDY` (7) |
| `scenario.h` | `Options.scenario`, the number in the r%03d file names |
| `item_id.h` | `ItemSlot.itemId`. 0x13, 0x6C and 0x9D are another item in each game |
| `weapon_kind.h` | `ItemInfo.unkF` |
| `act_*.h` | each enemy's actions |

[VALUES.md](VALUES.md) lists them all.
