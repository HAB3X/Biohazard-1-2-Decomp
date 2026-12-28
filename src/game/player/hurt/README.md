# Hurt

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **hurt**

**This folder:** Falling, getting up, being shoved and dying.

## How it works

- **In the game:** characters falling over, getting back up, being shoved, being caught by a breaking door, blown off their feet, and dying.
- **How:** these are the steps of the hurt and dead actions. A character blown off its feet flies, lands, slides to a stop and lies there; a dying character turns to face its attacker, or turns its back, and plays its death.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_three_dispatch_f1.c](action_three_dispatch_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_RunActionThree` | Runs a character's hurt action (action 3): being hit, knocked down, thrown, getting up |

### [char_step_zero_hp_crawl_f1.c](char_step_zero_hp_crawl_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StepCollapse` | Goes down with no health left and lies there: action 4, step 0 |

### [hurt.c](hurt.c)

| Function | What it does |
|---|---|
| `Actor_StartDead` | A character whose health was forced to zero starts being dead |
| `Char_HealAndStand` | Puts a character back on its feet, well again |
| `Char_StepGetUp` | A character that fell over gets back up |
| `Char_StepFallAndKnockDown` | A character falls from a height, lands and is knocked flat |
| `Char_StepDoorHit` | A door breaks open in the character's face |
| `Char_StepSideDrop` | A character is knocked over sideways by someone and drops to the ground |
| `Char_StepShoved` | A character is shoved by someone, staggers and falls over |
| `Char_StepShovedRandomSide` | The same shove as Char_StepShoved above, with two differences: the side it staggers to is picked at random, and the animations come from another table ... |
| `Char_StepKnockedDownByHitter` | A character is knocked down by whoever hit it |
| `Char_StepDeathFall` | A character with no health left falls down and stays lying |
| `Player_DieAsIfHitFromBehind` | A player's character dies as if struck from behind |

### [hurt_f1.c](hurt_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Actor_StepFall` | A character falls off an edge |

### [hurt_blown_away.c](hurt_blown_away.c)

| Function | What it does |
|---|---|
| `Char_StepStruck` | A character is hit |
| `Char_StepBlownAway` | A character is blown off its feet |

### [hurt_die_from_attack_f2.c](hurt_die_from_attack_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_DieFromAttackA` | A character is killed by an attack |
| `Char_DieFromAttackB` | A character is killed by an attack: the same as Char_DieFromAttackA, with this copy's table of death animations (D_00718F50) |
| `Char_DieFromAttackC` | A character is killed by an attack: the same as Char_DieFromAttackA, with this copy's table of death animations (D_00718FD0) |
| `Char_DieFromAttackD` | A character is killed by an attack: the same as Char_DieFromAttackA, with this copy's table of death animations (D_00719020) |
| `Char_DieFromAttackE` | A character is killed by an attack: the same as Char_DieFromAttackA, with this copy's table of death animations (D_007190C0) |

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
| `Char_HurtStepToStruck` | A step of the hurt action that does nothing itself: it hands the character to Char_StepStruck, which plays "struck by a hit". The game has a function of its ... |
| `Char_HurtStepToStruck2` | A second step that hands over to Char_StepStruck in the same way |
| `Actor_DieHiddenLoud` | Dead action, step 5: a character dies and is hidden, with the local player's sound |
| `Actor_DieHiddenLoudB` | Dead action, step 6: the same as Actor_DieHiddenLoud above |
| `Actor_DieHiddenLoudC` | Dead action, step 8: the third copy of Actor_DieHiddenLoud |

### [hurt_step_dead.c](hurt_step_dead.c)

| Function | What it does |
|---|---|
| `Char_StepDead` | Dead action, step 4: the character is dead and its animation simply plays on |
| `Char_StepCryAndPlayMotion` | A step of the hurt action in which the character cries out, plays one fixed animation and goes on to step 0x81 of the normal action |
| `Actor_StepHitTurnAway` | Hurt step: hit by another person, the character turns its back to them and flinches |
| `Actor_StepHitThenDie` | Hurt step: hit by another person, the character reels and dies |
| `Actor_StepHitByOwner` | Hurt step: the character reacts to the second person named in its hit record (the hitter's "owner"), then stands up again |
| `Actor_StepHitThenDieB` | Hurt step: the same as Actor_StepHitThenDie above, with the animations of another table |

### [shove_copies_f2.c](shove_copies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepShoved2` | A character is shoved by someone, staggers and falls over: hurt step 0x50, with its own table of stagger animations (two for each kind of character, one for ... |
| `Char_StepShoved4` | The same shove, stagger and fall as Char_StepShoved2, at hurt step 0x41, with its own table of stagger animations |
| `Char_StepShoved3` | The same shove, stagger and fall as Char_StepShoved2, at hurt step 0x53, with its own table of stagger animations |

### [struck_f2.c](struck_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepStruckF2` | A character is hit |

Made by `tools/signs.py`.
