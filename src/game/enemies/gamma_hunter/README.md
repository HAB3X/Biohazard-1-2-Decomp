# Gamma hunter

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **gamma hunter**

**This folder:** Gamma hunter (type 23).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [gamma_hunter.c](gamma_hunter.c)

| Function | What it does |
|---|---|
| `GammaHunter_IdleStep` | Action 1, step 3: idles (with the treading-water motion when it is in water) and, when the motion ends, chooses its next action toward its target |
| `GammaHunter_Attack` | Action 2: runs the attack step the gamma hunter is in |
| `GammaHunter_BehindAttackStep` | While it has a target, turns to the target's back and attacks with one motion, reaching as far as the target is tall (at most 2.5 times); then goes back to ... |
| `GammaHunter_SwipeStep` | Action 2, step 7: swipes at the target with one attack motion and its hit sound, then goes back to action 1, step 3 |
| `GammaHunter_FlinchBySide` | Action 3, step 1: flinches with one of four motions, chosen by whether it is in water and by the side the hit came from, then chooses its next action |
| `GammaHunter_RollVariant` | Picks at random which of its two motion variants a step will use (in action 1 steps 0, 2, 6 and 7, and action 3 step 0) |

### [gamma_hunter_f1.c](gamma_hunter_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GammaHunter_TurnInPlaceStep` | Action 1, step 2: turns on the spot to one side, with the motion for that side and way of moving, until its wait ends (then it idles) or it finds a target |

### [gamma_hunter_f2.c](gamma_hunter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_GetUpLastStep` | Action 4, step 7: gets up with the last of its three get-up motions, refilling its health if it had none; when the motion ends it chooses its next action |
| `GammaHunter_StartMoving` | Starts action 1, step 0 or 1 by chance (File 2 tests the action it has just set, so the test only looks at the step) |
| `GammaHunter_RollVariant` | Picks at random which of its two motion variants a step will use (action 1 steps 0, 2 and 6, and action 3 step 0) |

### [gamma_hunter_choose_action.c](gamma_hunter_choose_action.c)

| Function | What it does |
|---|---|
| `GammaHunter_ChooseAction` | Picks the next action toward its target: idles when the target holds too little of its interest, otherwise walks on or attacks a target that is in reach, ... |
| `GammaHunter_StartAction` | Starts the given action at the given step and sets that step's timers |
| `GammaHunter_PlayMotion` | Starts a motion, blending into it for a time that depends on the action and on the motion before it; a motion that is already playing plays on |
| `GammaHunter_StartMoving` | Starts action 1: at step 0 (a pause), or, when it was already in step 0, at step 1 (walking) with a chance of 7 in 10 in water and 9 in 10 on land |

### [gamma_hunter_get_up_f1.c](gamma_hunter_get_up_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GammaHunter_GetUpTurnedStep` | Action 4, step 1: gets up with its first get-up motion, first turning round when it was lying in the motion 0x2C, refilling its health if it had none; when the ... |
| `GammaHunter_CollapseStep` | Action 4, step 2: collapses with one motion, health set to 0, then goes to action 4, step 0 to lie there |
| `GammaHunter_LieDownAgainStep` | Action 4, step 3: lies in a second lying motion until its wait is over (or, with no wait, until its enemy set's timer is off), then gets up in action 4, step 4 |
| `GammaHunter_GetUpStep` | Action 4, step 4: gets up with its second get-up motion, refilling its health if it had none; when the motion ends it chooses its next action |
| `GammaHunter_LieDownLastStep` | Action 4, step 6: lies in a third lying motion until its wait is over (or its enemy set's timer is off), then gets up in action 4, step 7 |
| `GammaHunter_GetUpLastStep` | Action 4, step 7: gets up with the last of its three get-up motions, refilling its health if it had none; when the motion ends it chooses its next action |

### [gamma_hunter_get_up_f2.c](gamma_hunter_get_up_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_GetUpStep` | Gets up with the get-up motion, refilling its health if it had none and telling the other players; when the motion ends it chooses its next action |
| `GammaHunter_GetUpTurnedStep` | Gets up as in the previous step, but first turns round when it was lying in the motion 0x2C, and uses the other get-up motion |

### [gamma_hunter_move_f2.c](gamma_hunter_move_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_Move` | Action 1, moving about: updates how interested the gamma hunter is in each player, then runs the step it is in |
| `GammaHunter_TurnInPlaceStep` | Action 1, step 2: turns on the spot to one side with a matching motion until its wait ends (then it idles) or it finds a target |

### [gamma_hunter_resume_and_turn.c](gamma_hunter_resume_and_turn.c)

| Function | What it does |
|---|---|
| `GammaHunter_RestartMotion` | Starts again the motion the gamma hunter should be playing for its action and step (a lying-down motion in action 4, otherwise an idle one, the water one in ... |
| `GammaHunter_SideStepTurnStep` | Action 1, step 5: turns toward its target with a side-step motion (which one depends on water and on the side the target is on) until its wait ends or the ... |

### [gamma_hunter_steps_f1.c](gamma_hunter_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GammaHunter_Move` | Action 1, moving about: updates how interested the gamma hunter is in each player, then runs the step it is in |
| `GammaHunter_Hurt` | Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (meaning not known) and runs the hurt step it is in |
| `GammaHunter_Flinch` | Action 3, step 0: flinches with one of two motions (a different pair in water), then chooses its next action |
| `GammaHunter_Down` | Action 4, being down: runs the step the downed gamma hunter is in |
| `GammaHunter_LieDownStep` | Action 4, step 0: lies on the ground until its wait ends or, when it fell without one, until its enemy set is told to start again; then gets up (action 4, step ... |
| `GammaHunter_DieStep` | Action 4, step 5: dies: sets its health to 0, plays the fall, then lies still (action 4, step 3) |
| `GammaHunter_DieInWaterStep` | Action 4, step 8: dies as in step 5 but with the other fall motion (the one used in water), then lies still (action 4, step 6) |
| `GammaHunter_GrabAttackStep` | Action 2, step 3: reaches for its target with one attack motion and its sound; when the motion ends it goes back to idling, and when the target answers the ... |
| `GammaHunter_GrabAttackOtherStep` | Action 2, step 5: the same grab as step 3 with another motion and sound; when the target answers it takes the target and goes to action 2, step 6 |

Made by `tools/signs.py`.
