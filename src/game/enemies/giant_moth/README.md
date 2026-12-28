# Giant moth

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **giant moth**

**This folder:** The giant moth (enemy type 9): how it flies, clings to walls and where it can be hit.

## How it works

- **In the game:** the giant moth flies about the room and clings to walls (File 1 only).
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. It has two lists of hit shapes, one for flying and one for clinging; `pit_f1.c` holds its tables for the room with the pit in Below Freezing Point.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [hit_shapes_f1.c](hit_shapes_f1.c)

**File 1 only.**

### [moth_f1.c](moth_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Moth_Update` | Runs one moth for one frame |
| `Moth_Init` | Action 0: places the moth when the room loads |
| `Moth_Move` | Action 1, moving about: updates how interested the moth is in each player (its sight range and view, the near range in unkBD0 where it senses players outside ... |
| `Moth_Idle` | Action 1, step 0: the moth rests on its wall |
| `Moth_LeaveWall` | Action 1, step 1: the moth drops off the wall |
| `Moth_FlyAndPerch` | Action 1, step 2: the moth flies about |
| `Moth_SwoopAcrossPit` | Action 1, step 3: the moth swoops down into the pit and comes up on the other side |
| `Moth_GlideToSentPose` | Action 1, step 4: the moth glides to the place another player's machine sent for it |
| `Moth_Attack` | Action 2, attacking: runs the step |
| `Moth_DiveAttack` | Action 2, step 0: the moth dives at its target |
| `Moth_Hurt` | Action 3, hurt: marks the moth's enemy set as hurt this frame and runs the step for the kind of hit, from jtbl_006D8C20 (its list of hurt steps; the list is at ... |
| `Moth_HurtOnWall` | Action 3, step 0: a light hit while on the wall |
| `Moth_KnockedOffWall` | Action 3, step 1: a harder hit while on the wall |
| `Moth_KnockedOffWallFast` | Action 3, step 2: the hardest hit while on the wall |
| `Moth_HurtInAir` | Action 3, step 3: a light hit while flying |
| `Moth_HurtInAir2` | Action 3, step 4: a harder hit while flying |
| `Moth_HurtInAir3` | Action 3, step 5: the hardest hit while flying |
| `Moth_DieInAir` | Action 3, step 6: the moth dies in the air |
| `Moth_DieOnWall` | Action 3, step 7: the moth dies while on the wall |
| `Moth_Gone` | Action 4, gone: runs the step |
| `Moth_Hide` | Action 4, step 0: the dead moth is hidden and out of play |
| `Moth_ChangeAction` | The moth moves between its two calm steps: from resting on the wall to leaving it, or from anything else to resting |
| `Moth_FinishIdle` | Ends the moth's rest once it has seen a target |
| `Moth_ChooseAction` | Chooses what a flying moth does next |
| `Moth_SetAction` | Starts an action at a step, from its first piece |
| `Moth_CheckStepDoesNothing` | Looks at how far through its step the moth is, and does nothing with the answer |
| `Moth_StartTimers` | Sets the timers of the step the moth is starting |
| `Moth_TakeHit` | The moth has been hit: works out the damage and what it does about it |
| `Moth_ChooseHurtStep` | Picks the "hurt" step for a hit the moth survives |
| `Moth_ChooseDeathStep` | Picks the "dying" step for a hit that kills the moth: step 6 in the air (Moth_DieInAir), step 7 on the wall (Moth_DieOnWall) |
| `Moth_SetMotion` | Starts a motion (an animation) for the moth, unless that motion is playing already |
| `Moth_KeepMotion` | Starts a motion with no blend (straight into the new pose); if it is playing already, moves it on one frame instead |
| `Moth_HurtMotion` | Which reeling motion the moth plays for a hit in the air |
| `Moth_SideStep` | The moth drops off its wall, to the side with more room |
| `Moth_ProbeWall` | Is there a wall near the moth, in a given direction? When the game runs it: whenever the moth needs to find a wall: to cling to, to land on, or to keep clear of |
| `Moth_StayOutsideWalls` | Keeps the moth from flying through three extra walls of the pit room: it stays on the room's side of them |
| `Moth_EmitEffectAndShot` | Now and then the moth lets off an effect and a shot |

### [pit_f1.c](pit_f1.c)

**File 1 only.**

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

Made by `tools/signs.py`.
