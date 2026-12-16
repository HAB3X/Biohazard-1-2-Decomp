# Game

**You are in:** [start](../README.md) > [src](..) > **game**

**This folder:** Playing the game: enemies, characters, items, rooms.

Built into GAME.BIN, SINGLE.BIN, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [camera/](camera) | The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera | 13 |
| [combat/](combat) | Hit shapes and damage | 16 |
| [effects/](effects) | Smoke, sparks, blood and other effects | 101 |
| [enemies/](enemies) | One folder or file per enemy, and what they share | 1,927 |
| [game_flow/](game_flow) | Starting a game, changing rooms, event flags, record points, the results | 194 |
| [items/](items) | Items in the room and in the inventory | 229 |
| [not_sorted_yet/](not_sorted_yet) | Code whose place nobody has worked out yet | 779 |
| [other_characters/](other_characters) | Characters the computer plays | 225 |
| [partner_ai/](partner_ai) | The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking | 274 |
| [player/](player) | The players' characters: moving, getting hurt, struggling free, pushing things | 1,317 |
| [rooms/](rooms) | Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks | 261 |
| [scripts/](scripts) | The scripts that run a room's events | 477 |
| [sound/](sound) | Sound effects | 35 |
| [talk/](talk) | Spoken lines and when they are said | 139 |
| [weapons/](weapons) | Weapons and ammunition: a character aiming, firing, firing again and putting the weapon away | 19 |

Made by `tools/signs.py`.
