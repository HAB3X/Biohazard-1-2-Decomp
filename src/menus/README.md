# Menus

**You are in:** [start](../README.md) > [src](..) > **menus**

**This folder:** The screens you see: the title screen, character select, the inventory, map and files, the results.

## How it works

- The screens the player sees around the game: the title screen, character select, the inventory, map and files, the Collection menu and the results.
- Each screen runs one step a frame (30 a second): it reads the menu controls, moves its cursor, and adds its pictures and text to the frame's draw lists.
- Waits and fades are counted in frames: 10 frames is a third of a second, 20 frames two thirds.
- A screen's pictures come from texture packs (.tex files) such as select.tex and result.tex (docs/FORMATS.md, Texture packs).

Built into GAME.BIN, DEMO.BIN, SINGLE.BIN, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

See also:

- [src/online/lobby/menus](../online/lobby/menus): the online lobby's own menus and options
- [src/online/lobby/keyboard](../online/lobby/keyboard): the on-screen keyboard

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [character_select/](character_select) | Character select: the lookups behind the select screen and the record pages | 27 |
| [collection/](collection) | The Collection menu, its list screens and unlock flags | 282 |
| [in_game/](in_game) | The map screen's code and File 2's code entry, from GAME.BIN, not yet sorted by screen | 6 |
| [inventory_map_and_files/](inventory_map_and_files) | The file, map, message and inventory screens | 247 |
| [results/](results) | The results and stats screens, and the collected text pages (offline) | 20 |
| [title_screen/](title_screen) | The title screen, the menus before a game, the demos | 188 |

Made by `tools/signs.py`.
