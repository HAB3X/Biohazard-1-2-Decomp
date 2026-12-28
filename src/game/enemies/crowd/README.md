# Crowd

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **crowd**

**This folder:** The crowds of far-off zombies: flat pictures of zombies (enemy type 17) that fill out a crowd cheaply.

## How it works

- **In the game:** the crowds of far-off zombies that fill the streets without costing much to draw.
- **How:** a crowd is made of two kinds of cheap stand-in: flat pictures of zombies that sway from side to side (enemy type 17, "figures") and simple models that walk about (enemy type 37, see `low_detail_zombie.c` one folder up). Each kind has a table of 32.
- **Data:** where the crowds stand is in `crowd_layout_f1.c` and `crowd_layout_f2.c`; their light is one grey, 0.6 of full red, green and blue (`crowd_light.c`).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [crowd.c](crowd.c)

| Function | What it does |
|---|---|
| `Crowd_ClearFigures` | Empties both crowd tables |

### [crowd_figures_f1.c](crowd_figures_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Crowd_SwayFigures` | Sways every figure of one crowd |
| `Crowd_TakeFigure` | Hands out the next free figure |

### [crowd_layout_f1.c](crowd_layout_f1.c)

**File 1 only.**

### [crowd_layout_f2.c](crowd_layout_f2.c)

**File 2 only.**

### [crowd_light.c](crowd_light.c)

### [crowd_update_f1.c](crowd_update_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Crowd_Update` | Runs one crowd for one frame |

Made by `tools/signs.py`.
