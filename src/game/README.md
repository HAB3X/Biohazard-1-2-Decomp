# Game

**You are in:** [start](../README.md) > [src](..) > **game**

**This folder:** Playing the game: enemies, characters, items, rooms.

## How it works

- **In the game:** everything that happens while you play a scenario: the characters, the enemies, items, rooms, doors, scripts, speech and effects.
- **How:** the game runs in phases (`game_flow/room_change/game_task.c` runs the phase in `gGame.state` once a frame).
- **Numbers:** the game runs 30 frames a second, so 30 frames is one second. Most of this code is built into GAME.BIN; the offline partners' code is in SINGLE.BIN.
- **Read more:** [follow one enemy](../../docs/FOLLOW_ONE_ENEMY.md), [VALUES.md](../../docs/VALUES.md) for the game's numbers, [FIELDS.md](../../docs/FIELDS.md) for its records, [FORMATS.md](../../docs/FORMATS.md) for its data files.

Built into GAME.BIN, SINGLE.BIN, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [camera/](camera) | The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera | 14 |
| [combat/](combat) | Fighting: whether an attack touches someone, and how much damage it does | 32 |
| [effects/](effects) | Smoke, sparks, blood and the other short-lived things drawn on top of a room | 140 |
| [enemies/](enemies) | One folder or file per enemy, and what they share | 2,755 |
| [game_flow/](game_flow) | Starting a game, changing rooms, event flags, record points, the results | 236 |
| [items/](items) | Items in the room and in the inventory | 254 |
| [not_sorted_yet/](not_sorted_yet) | Code whose place nobody has worked out yet | 797 |
| [other_characters/](other_characters) | The characters the computer plays in a scenario, and the commands it gives them | 245 |
| [partner_ai/](partner_ai) | The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking | 299 |
| [player/](player) | The players' characters: moving, getting hurt, struggling free, pushing things | 1,597 |
| [rooms/](rooms) | Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks | 417 |
| [scripts/](scripts) | The scripts that run a room's events: what happens, and when, as players move through it | 520 |
| [sound/](sound) | Which sound effects play during play, and when | 45 |
| [talk/](talk) | The lines characters say out loud, and what decides when each one is said | 158 |
| [weapons/](weapons) | Weapons and ammunition: a character aiming, firing, firing again and putting the weapon away | 34 |

## Files here

### [enemy_motion_tables_f1.c](enemy_motion_tables_f1.c)

**File 1 only.**

### [enemy_motion_tables_f2.c](enemy_motion_tables_f2.c)

**File 2 only.**

### [ik_npc_tables_f1.c](ik_npc_tables_f1.c)

**File 1 only.**

### [ik_npc_tables_f2.c](ik_npc_tables_f2.c)

**File 2 only.**

### [motion_tables.c](motion_tables.c)

### [paired_motions_f1.c](paired_motions_f1.c)

**File 1 only.**

### [paired_motions_f2.c](paired_motions_f2.c)

**File 2 only.**

### [player_task_tables_f2.c](player_task_tables_f2.c)

**File 2 only.**

### [scenario_sebank_tables_f1.c](scenario_sebank_tables_f1.c)

**File 1 only.**

### [scenario_sebank_tables_f2.c](scenario_sebank_tables_f2.c)

**File 2 only.**

### [snd_def_tables_f1.c](snd_def_tables_f1.c)

**File 1 only.**

### [snd_def_tables_f2.c](snd_def_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
