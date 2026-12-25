# Combat

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **combat**

**This folder:** Hit shapes and damage.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [hit_shapes/](hit_shapes) | Hit shapes: overlaps and pushing apart | 20 |

## Files here

### [attacks_in_progress.c](attacks_in_progress.c)

| Function | What it does |
|---|---|
| `Attacks_UpdateInProgress` | Once a frame: runs each attack's hit test, books its damage and ends the spent ones |
| `Actor_ClearContactsAndQueueShape` | Clears o's hits for the frame and, unless it is still in its hit wait (0x32; 0xFF: never), lists it among the targets (when it has a hit shape, 0x1D8) |
| `Char_UpdateContactSpheres` | Where o's hit spheres are this frame (into 0x1DC, their number into 0x1E0), by its bones |
| `Actor_UpdateContactSpheres` | The same for a thing, by its own matrix (0x50) |

### [contact_tables_f1.c](contact_tables_f1.c)

**File 1 only.**

### [contact_tables_f2.c](contact_tables_f2.c)

**File 2 only.**

### [hit_shape_bank_tables_f1.c](hit_shape_bank_tables_f1.c)

**File 1 only.**

### [hit_shape_bank_tables_f2.c](hit_shape_bank_tables_f2.c)

**File 2 only.**

### [hit_sweeps_f1.c](hit_sweeps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Hit_SweepBall` | Moves a ball from one point to another past the targets, and hits those it touches: each once when the attack hits all, else only the nearest |
| `Hit_SweepAngle` | Hits the targets in a part of a ball: within a distance and two opening angles of a direction |
| `Hit_SweepLine` | Follows a line, or a ball along it when the radius is above 0, and hits what it meets first: in each target when the attack hits all, else in the nearest |

### [hit_sweeps_f2.c](hit_sweeps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Hit_SweepLine` | Sends an attack along the line from `from` to `to`, `radius` thick |
| `Hit_SweepBall` | Hits the targets within `radius` of the line from `from` to `to`: the nearest, or all of them for an attack that goes through |
| `Hit_SweepAngle` | Hits the targets inside an angle that opens from `from` along `aim`: the nearest, or all of them for an attack that goes through |
| `Hit_AddDamage` | Adds an attack's damage to what target t takes this frame, by what the two are to each other, and puts how strong the hit is in strength |

### [shot_may_hit_f2.c](shot_may_hit_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Shot_MayHit` | Whether a shot may hit a character: not who fired it or who owns that one, and only the kinds its mask has |

Made by `tools/signs.py`.
