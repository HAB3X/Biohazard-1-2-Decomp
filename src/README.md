# Source

One tree for both games, sorted by subject.

| Folder | Contents |
|---|---|
| [game/](game) | gameplay: enemies, characters, partner AI, items, rooms |
| [engine/](engine) | drawing, sound, files, memory, controllers, movies |
| [menus/](menus) | title screen, character select, inventory, map and files, results |
| [online/](online) | lobby, game session, connection, DNAS |
| [offline_mode/](offline_mode) | the game's messages without a network |

Library code is in [libraries/](../libraries), code only the USA and Europe discs have in [regional/](../regional).
`not_sorted_yet/` holds code without a known place. Each folder's README lists its files and functions.

## File names

| Ending | First comment | Built for |
|---|---|---|
| `_f1` | `/* FILE 1 ONLY ... */` | Outbreak (File 1) |
| `_f2` | `/* FILE 2 ONLY ... */` | Outbreak File 2 |
| none | `/* BOTH GAMES ... */` | both, with `#ifdef VERSION_F2` where they differ |

The DNAS installer's files have no ending, but only File 2 has that program. The first comment can also name a region,
for example `/* FILE 1 JP/US ONLY ... */` ([docs/VERSIONS.md](../docs/VERSIONS.md)).

## Function comments

| Label | Contents |
|---|---|
| `Name:` | where the name comes from |
| `Games:` | which games and regions build the function |
| `Versions:` | which releases the code was written for, and how others differ |
| `When it runs:` | when the game calls it |
| `Code note:`, `match:` | why a line is written oddly: other forms give other bytes |
| `@bug:` | a bug of the original game ([docs/ORIGINAL_BUGS.md](../docs/ORIGINAL_BUGS.md)) |

Gameplay runs at 30 frames a second. Terms are in [docs/GLOSSARY.md](../docs/GLOSSARY.md), numbers in
[docs/VALUES.md](../docs/VALUES.md).

## Things without a folder

| What | Where |
|---|---|
| Enemies per room and their health, by difficulty | [placement_enemy_list.c](game/enemies/placement/placement_enemy_list.c) |
| Enemy waits, by difficulty | `EnemySet_StartRandomTimer` in [common_update.c](game/enemies/common_update/common_update.c), [targeting_interest_and_waits.c](game/enemies/targeting/targeting_interest_and_waits.c) |
| Items in a room, by difficulty | [room_items.c](game/items/room_items/room_items.c) |
| Damage to players, by difficulty | `D_006F9BE0`, used in [player.c](game/player/player.c) |
| Player health, by difficulty (File 2) | [player_model_slots.c](game/player/player_model_slots.c) |
| Lock-picking, by difficulty | `Lockpick_RollProgress` in [door_flags.c](game/game_flow/flags_and_messages/door_flags.c) |
| Difficulty names | `get_mode_and_difficulty_label` in [text.c](engine/text/text.c) |
| Mixing herbs and other items | [carried_items_and_combining.c](game/items/inventory/carried_items_and_combining.c) |
| Partners picking up items and ammunition | [picking_up_items.c](game/partner_ai/picking_up_items.c) |

## Finding code

- `python3 -I tools/where.py Moth_LeaveWall` takes a name, part of one, or an address.
- `python3 -I tools/map.py` writes `build/map.html`.
- [docs/FOLLOW_ONE_ENEMY.md](../docs/FOLLOW_ONE_ENEMY.md) goes through one enemy,
  [docs/enemies/](../docs/enemies/README.md) has a page for each of eight types.

`python3 -I tools/signs.py` writes the folder READMEs and the first comment of each file. Run it after you add, move or
rename files. `tools/folders.py` decides which program a folder is built into.
