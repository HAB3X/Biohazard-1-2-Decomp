# Hurt

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **hurt**

**This folder:** Falling, getting up, being shoved and dying.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_three_dispatch_f1.c](action_three_dispatch_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_RunActionThree` | Runs a character's action 3 (hurt or knocked about) by its step; at its first frame our own player stops keeping its old walking direction |

### [hurt.c](hurt.c)

| Function | What it does |
|---|---|
| `Actor_StartDead` | A character whose health was forced to zero starts being dead |
| `Char_RestoreBaseMotion` | Puts a character back on its feet, well again |
| `Char_StepGetUp` | A character that fell over gets back up |
| `Char_StepFallAndKnockDown` | A character falls from a height, lands and is knocked flat |
| `Char_StepDoorHit` | A door breaks open in the character's face |
| `Char_StepSideDrop` | A character is knocked over sideways by someone and drops to the ground |
| `Char_StepShoved` | A character is shoved by someone, staggers and falls over |
| `func_005A1EA0` | The same shove as Char_StepShoved above, with two differences: the side it staggers to is picked at random, and the animations come from another table ... |
| `Actor_StepKnockdownByHitter` | A character is knocked down by whoever hit it |
| `Char_StepDeathFall` | A character with no health left falls down and stays lying |
| `Player_DieAsIfHitFromBehind` | A player's character dies as if struck from behind |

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
| `Player_DieWithoutMotion` | Dead action, step 2: a player's character dies on the spot, with no dying animation |
| `Actor_RunDeadAction` | Runs a character's "dead" action (action 4): tidies its hands, then runs the step for the way it is dying |
| `Char_StepTerminalMotion` | Dead action, step 1: the character lies in its final pose |

### [hurt_dying_f1.c](hurt_dying_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_RemoveDeadFromGame` | Dead action, step 7: a dead character is taken out of the game, quietly |
| `Actor_DieVisible` | Dead action, step 10: a character dies where it stands, in view |
| `Actor_DieVisibleB` | Dead action, step 11: the same as Actor_DieVisible above |

### [hurt_forwards_and_zero_health_hides_f1.c](hurt_forwards_and_zero_health_hides_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `hurt_three_forwards_to_ballistic` | A step of the hurt action that does nothing itself: it hands the character to Char_StepStruck, which plays "struck by a hit". The game has a function of its ... |
| `hurt_three_second_forwards_to_ballistic` | A second step that hands over to Char_StepStruck in the same way |
| `Actor_DieHiddenLoud` | Dead action, step 5: a character dies and is hidden, with the local player's sound |
| `Actor_DieHiddenLoudB` | Dead action, step 6: the same as Actor_DieHiddenLoud above |
| `Actor_DieHiddenLoudC` | Dead action, step 8: the third copy of Actor_DieHiddenLoud |

### [hurt_step_dead.c](hurt_step_dead.c)

| Function | What it does |
|---|---|
| `Char_StepDead` | Dead action, step 4: the character is dead and its animation simply plays on |
| `tick_secondary_three_motion_30C` | A step in which the character cries out, plays one set animation and goes on to step 0x81 of the normal action |
| `Actor_StepHitTurnAway` | Hurt step: hit by another person, the character turns its back to them and flinches |
| `Actor_StepHitByOwner` | Hurt step: the character reacts to the second person named in its hit record (the hitter's "owner"), then stands up again |
| `Actor_StepHitThenDieB` | Hurt step: the same as Actor_StepHitThenDie above, with the animations of another table (D_006D6EB0) |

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
