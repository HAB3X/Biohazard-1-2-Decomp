# Combat

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **combat**

**This folder:** Fighting: whether an attack touches someone, and how much damage it does.

## How it works

- **In the game:** whether a swing, a bite or a shot touches someone, and how much it hurts.
- **How:** an attack in progress is kept as a list entry with its attacker, its definition, a delay, a count of hits and the time between hits (`attacks_in_progress.c`). What a swing or a shot hits on its way is tested against the room's targets, each made of balls (`hit_sweeps_f1.c`).
- **Data:** the contact tables give each hit code a base damage, and for each kind of attacker a multiplier and a reaction by distance: near, middle or far (`contact_tables_f1.c`, `_f2.c`). File 2 also keeps stun limits.
- **Read more:** the hit-point and damage tables are in `game/weapons/`; the hit shapes are in `hit_shapes/`.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [hit_shapes/](hit_shapes) | The shapes used to test hits: whether two of them overlap, and pushing them apart | 19 |

## Files here

### [attacks_in_progress.c](attacks_in_progress.c)

| Function | What it does |
|---|---|
| `Attacks_UpdateInProgress` | File 2: 331 of 445 instructions differ |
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

Made by `tools/signs.py`.
