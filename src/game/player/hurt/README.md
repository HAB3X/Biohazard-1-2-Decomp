# Hurt

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **hurt**

**This folder:** Falling, getting up, being shoved and dying.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [hurt.c](hurt.c)

| Function | What it does |
|---|---|
| `Actor_StartDead` | Sets up an actor forced to zero health: flags it, drops its held items and moves it to action 4 |
| `Char_RestoreBaseMotion` | Clears the character's status (Char_Recover 3) and puts it back in action 1, step 0 with motion 0x2050 |
| `Char_StepGetUp` | Plays the get-up motion after a fall, cut short when in danger, and returns to the idle state |
| `Char_StepFallAndKnockDown` | Jumps up (8 a frame, falling by 3 a frame each frame; both halved at the full frame rate), drops to 40 above the floor, plays the landing motion 0x1042 with ... |
| `Char_StepDoorHit` | Walks to the door spot, plays the door motion and applies the knock and damage on its hit frame |
| `Char_StepSideDrop` | Turns with or against the actor in contact, plays the drop motions for its front or back and ends in substate 0x4A |
| `Char_StepShoved` | Turns to face the actor in contact, plays the shove reaction for its side, then knocks the character down |
| `func_005A1EA0` | Char_StepShoved with the side picked at random and its own table of motions (D_007190E0) |
| `Actor_StepKnockdownByHitter` | File 2 sets move flag 0x10 too, keeps its fields 0x18 later (two fewer at 0x544) and knocks down with its own routine |
| `Char_StepDeathFall` | Plays the fall of a character without health, then its lying motion; our own also plays a sound |
| `Player_DieAsIfHitFromBehind` | A player dying as if hit from behind: leaves its room, plays our own player's sound 0, sets the hit's direction to half a turn off its heading and leaves the ... |

### [hurt_f1.c](hurt_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `Actor_StepFall`.

### [hurt_blown_away.c](hurt_blown_away.c)

| Function | What it does |
|---|---|
| `Char_StepStruck` | A character is hit: it turns to or from the hit and staggers, or for a hard hit (strength 2) falls and slides, or crawls when there is no room behind it |
| `Char_StepBlownAway` | A character is knocked off its feet: it turns to or from the hit, flies by gFlightDefs (its rows 2 and 3), lands and slides until it lies there |

### [hurt_die_from_attack_f2.c](hurt_die_from_attack_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_DieFromAttackA` | Kills a character with an attack: turns it toward or away from the attacker, plays the motion its own table gives for that side, then drops its items and ... |
| `Char_DieFromAttackB` | Kills a character with an attack, the same as Char_DieFromAttackA with the motion table of the second copy |
| `Char_DieFromAttackC` | Kills a character with an attack, the same as Char_DieFromAttackA with the motion table of the third copy |
| `Char_DieFromAttackD` | Kills a character with an attack, the same as Char_DieFromAttackA with the motion table of the fourth copy |
| `Char_DieFromAttackE` | Kills a character with an attack, the same as Char_DieFromAttackA with the motion table of the fifth copy |

### [hurt_die_without_motion.c](hurt_die_without_motion.c)

| Function | What it does |
|---|---|
| `Player_DieWithoutMotion` | A player dying without a motion: health 0, leaves the room, and our own player makes sound 0 |
| `Actor_RunDeadAction` | Runs a character's action 4 (dying) by its step: puts the item in hand away and drops what it carries first |
| `Char_StepTerminalMotion` | Starts terminal death motion 0x1043 or 0x1044 from torso orientation (or sub-step 1..2) and ticks its tracks |

### [hurt_dying_f1.c](hurt_dying_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_RemoveDeadFromGame` | Takes a dead character out of the game: hidden, health 0, its status set and its movement stopped; a player also leaves the room |
| `Actor_DieVisible` | Sets up an actor whose health is gone: flags it, stops its motion, requests its room owner and plays its death sound |
| `Actor_DieVisibleB` | The same as Actor_DieVisible |

### [hurt_forwards_and_zero_health_hides_f1.c](hurt_forwards_and_zero_health_hides_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `hurt_three_forwards_to_ballistic` | Only passes on to Char_StepStruck |
| `hurt_three_second_forwards_to_ballistic` | Only passes on to Char_StepStruck |
| `Actor_DieHiddenLoud` | Takes a dead character out of the game: hidden, health 0, its status set and its movement stopped |
| `Actor_DieHiddenLoudB` | The same again |
| `Actor_DieHiddenLoudC` | The same again |

### [hurt_step_dead.c](hurt_step_dead.c)

| Function | What it does |
|---|---|
| `Char_StepDead` | Sets up an actor whose health is gone, then ticks its animation with its root movement cleared |
| `tick_secondary_three_motion_30C` | Cries out, plays motion D_006D5818 and goes on to step 0x81 |
| `Actor_StepHitTurnAway` | Hit by the character 0x148 and 0x149 name: turns its back to it and plays the reaction of its motion set, then goes on to step 0x4A. Without such a character ... |
| `Actor_StepHitByOwner` | As Actor_StepHitThenDie for the character 0x14A and 0x14B name, with other motions, and o stands up again |
| `Actor_StepHitThenDieB` | As Actor_StepHitThenDie, with the motions of D_006D6EB0 |

### [shove_copies_f2.c](shove_copies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepShoved2` | The shove step again (0x005A19E0) |
| `Char_StepShoved4` | A fourth copy of the shove step, with its own table of shove motions (D_00718F30); it also keeps the turn it gives bone 1 in that bone's posed rotation |
| `Char_StepShoved3` | The shove step again (0x005A2130) |

### [struck_f2.c](struck_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepStruckF2` | A character is hit: it turns to or from the hit and staggers, or for a hard hit (strength 2) falls and slides |

Made by `tools/signs.py`.
