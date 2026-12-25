# Crow

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **crow**

**This folder:** Crow (type 5).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CrowFlagBit` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Crow_TakeHit` | Applies incoming hit damage, spawns feathers, and routes the crow to hurt, knockdown, or death |
| `Crow_PeckGrabbedPlayer` | Latches onto a player in motionKind 0xB0 near bone 0x15, pecks up to three cycles with feather effects (motions 14 and 9), releases with grabAnswer 0x63 in ... |
| `Crow_DropToFloorAfterHit` | Step 7 of the hurt action: plays motion 0x13, and from its frame 16 falls (speed 8 down, gravity kMinusOnePointEight) to the floor straight below, or 2000 ... |

### [crow.c](crow.c)

| Function | What it does |
|---|---|
| `Crow_RunMoveAction` | Action 1, moving about: updates how interested the crow is in each player (how near they are and whether it can see them), then runs the step it is in |
| `Crow_MoveStep0` | Action 1, step 0: the crow stands and fidgets (motion 0) |
| `Crow_MoveStep1` | Action 1, step 1: the same as Crow_MoveStep0 above, with motion 1, and without the first wait: it picks its next step as soon as the motion has played once |
| `Crow_MoveStep2` | Action 1, step 2: the same as Crow_MoveStep1 above, with motion 2 |
| `Crow_MoveStep6` | Action 1, step 6: the same as Crow_MoveStep0 above, with motion 6 |
| `Crow_TakeOffStep` | Action 1, step 7: the crow takes off |
| `Crow_ChaseFlyStep` | Action 1, step 8: the crow flies after its target |
| `Crow_ClimbAwayStep` | Action 1, step 10: the crow climbs away and is gone |
| `Crow_GlideToSentPose` | Action 1, step 13: the crow glides to the place another player's machine sent for it |
| `Crow_Attack` | Action 2, attacking: runs the step it is in (act[1]) from the action's list of steps |
| `Crow_DivePeckStep` | Action 2, step 0: the crow dives and pecks |
| `Crow_DiveLatchStep` | Action 2, step 1: the crow dives and lands on its target |
| `Crow_TargetContactActor` | Makes the person the crow has just touched its target |
| `Crow_RunHurtAction` | Action 3, hurt: marks the crow's record as "being hurt" (bit 0x10) and runs the step it is in (act[1]) from the action's list of steps |
| `Crow_TakeOffAfterHitStep` | Action 3, step 0: a hit crow flaps up and away |
| `Crow_HurtAndTakeOffStep` | Action 3, steps 1 and 2: a harder hit |
| `Crow_Down` | Action 4, down: the crow is dead |
| `Crow_LieStep` | Action 4: the dead crow lies still (motion 0x15, which repeats) |
| `Crow_Waiting` | Action 5, away: runs the step it is in (act[1]) from the action's list of steps |
| `Crow_CircleStep` | Action 5, steps 0 and 1: a crow waiting out of sight, then circling in the air |
| `Crow_HideStep` | Action 5, step 3: the crow is hidden and out of play |
| `Crow_ChooseAction` | Chooses what a flying crow does about its target |
| `Crow_CheckStepDoesNothing` | Looks at how far through its step a moving crow with a target is, and does nothing with the answer |
| `Crow_StartStepTimers` | Sets the timers of the step the crow is starting |
| `Crow_StartHurt` | Puts the crow in the "hurt" action for a hit it survives |
| `Crow_StartStrongHurt` | Puts the crow in the "hurt" action at its last two steps: step 6 on the ground, step 7 in the air |
| `Crow_ShowModelParts` | Chooses which of the crow's two body models is drawn |
| `Crow_MoveByMotionStep` | Moves the crow by what its motion asks this frame |

### [crow_attack_and_choose_f2.c](crow_attack_and_choose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_AttackF2` | Action 2 of the crow, attacking: when it has a target it runs the function of its current step |
| `Crow_AttackSpinFall` | Attack piece 4 of the crow: it moves by its velocity and acceleration and spins; when the time is up it stops, starts motion 0xC and goes to the next piece |
| `Crow_AttackTurnAway` | Attack piece 5 of the crow: it keeps moving; when its motion ends it turns round, starts motion 7 and goes to action 1, step 8 |
| `func_005B8020` | Keeps the crow at or above its floor limit, finds the floor 500 game units above its position down to it, and starts Effect_SpawnForEnemy when it dropped ... |
| `Crow_LandWhenOnFloor` | When the crow's timer is set and it has fallen to its resting height, it runs its landing and clears the timer |
| `Crow_ChooseActionF2` | Chooses what the crow does about its target: it keeps flying (action 1, step 8) when the target is in a state it ignores, is not noticed within 800 game units ... |
| `Crow_CheckStepDoesNothingF2` | Reads the step of a flying crow with a target and drops it |
| `Crow_StartStepTimersF2` | Sets the timers a step starts with: in action 1 a random wait at step 0 and two to ten seconds at step 8 |
| `Crow_ShowModelPartsF2` | Shows one of the crow's first two model parts and hides the other, by the motion and, for three motions, by the frame |

### [crow_attack_steps_f2.c](crow_attack_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_AttackStep0` | Attack step 0 of the crow: runs the function of its current piece (there are six) |
| `Crow_AttackSetUp` | Attack piece 0 of the crow: clears its tilt, sets a half-second countdown and a speed, and starts motion 9 |
| `func_005B7A30` | Attack piece 1 of the crow: rises by its speed (no root motion), kept 20 below the room's ceiling for variants other than 0, and turns toward its target; when ... |
| `func_005B7DE0` | Moves to the next action step, sets a blend length from the frame rate and spreads its velocity and the return to level pitch over that time (the same function ... |
| `Crow_AttackStep1` | Attack step 1 of the crow: runs the function of its current piece, the same six as step 0 |
| `Crow_PeckGrabbedPlayer` | Latches onto a player in motionKind 0xB0 near bone 0x15, pecks up to three cycles with feather effects (motions 14 and 9), releases with grabAnswer 0x63 in ... |
| `Crow_PeckGrabbedPlayer2` | The second copy of the crow holds on to the player it caught and pecks: three pecks (motions 14 and 9) kept at the player's head by Enemy_StayAtTargetHead, ... |
| `Crow_ChooseNextMoveStep` | Chooses the crow's next step in action 1 by cycling through its table at random, and tells the other players |
| `Crow_TakeOffOrChooseNextStepF2` | With a target, takes off (action 1, step 7), or goes on to the next move step when its interest in the target is under 250 and its timer is clear |
| `Crow_StartActionF2` | Starts an action at a step, keeps the old pair and tells the other players |
| `Crow_StartSlideToSavedPose` | Puts the crow in step 13 of action 1 |
| `TentacleTip_Update` | The tentacle tip's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of its current action, moves it and tells ... |
| `TentacleTip_Init` | Sets up the tentacle tip's matrix, collision spheres, scale, visibility, and starting action (hidden in action 5 or active in action 1) |

### [crow_drop_f2.c](crow_drop_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_DropToFloorF2` | Falls from the air after a hit, to the floor or far below it, and goes to action 4 there |
| `Crow_DropToFloorCopyF2` | As Crow_DropToFloorF2, for the second kind of crow |

### [crow_flight_steps_f2.c](crow_flight_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_TurnFromWall` | Turns it away from a wall, to the side of `turn` |
| `Crow_TurnFromWallFast` | Crow_TurnFromWall, by a third more |
| `Crow_Bank` | Leans it into its turn: `way` 1 to one side, else to the other |
| `Crow_StepFlyAtTarget` | Flies about its target, or where it lost it, away from walls and between two heights, leaning as it turns |
| `Crow_StepFlyRoute` | Flies from nav point to nav point in the same way until it finds a target |

### [crow_forward_probe_f2.c](crow_forward_probe_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_ProbeForward` | Casts a segment of the given length forward from the crow, turned by its pitch and by its heading plus an offset, against the room |

### [crow_hurt_hide_and_move_f2.c](crow_hurt_hide_and_move_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_HurtAndTakeOffStepF2` | Action 3, steps 1 and 2: plays motions 0x18, 0x14 and 22 one after another, then takes to the air (action 1, step 8) with motion 7 from frame 20 |
| `func_005B8B20` | A fall: plays motions 0x11, 0x14 and 0x17 in turn, then goes to action 4, step 1 when its set's respawn byte is 1 (it comes back) and step 0 otherwise ... |
| `Crow_HideStepF2` | Action 5, step 3: hides the crow, takes it out of play and marks its set |
| `func_005B96A0` | Action 10: runs its step from jtbl_249820 (func_005B96C0) |
| `func_005B96C0` | Action 10, step 0: keeps the crow off the floor, unhittable and out of others' notice; shows it at full colour flying (motion 7 from frame 20) for ten frames ... |
| `Crow_MoveByMotionStepF2` | Moves the crow by what its motion moves it this frame, turned by its heading and scaled by its size and speed |

### [crow_idle_and_take_off_f2.c](crow_idle_and_take_off_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_MoveStep0F2` | Action 1, step 0: stands in motion 0 until its timer runs out and then moves on to another step |
| `Crow_MoveStep1F2` | Action 1, step 1: as step 0, but plays motion 1 once instead of waiting for a timer |
| `Crow_MoveStep2F2` | Action 1, step 2: as step 1, with motion 2 |
| `Crow_MoveStep6F2` | Action 1, step 6: as step 0, with motion 6 |
| `Crow_TakeOffStepF2` | Action 1, step 7: the crow takes off |
| `Crow_ClimbAwayStepF2` | Action 1, step 10: climbs away until it is high above its floor value, easing its tilt back, then goes to action 5, step 3 (hidden) |
| `Crow_ApplyVelocityAndPush` | Moves the crow by its velocity turned to its heading plus its push, clears both and copies its new position into its matrix |

### [crow_idle_steps_and_helpers.c](crow_idle_steps_and_helpers.c)

| Function | What it does |
|---|---|
| `Crow_MoveStep3` | Action 1, step 3: plays motion 3 once, then picks the next step, or waits and goes for a target that has come within 250 game units |
| `Crow_MoveStep4` | Action 1, step 4: the same as step 3, with motion 4 |
| `Crow_FindFloorBelow` | Returns the height of the floor under the crow when something blocks the line 3000 game units straight down from it, else -1 |
| `SetVector` | Sets the x, y and z of a vector |
| `Actor_BuildRotationFromTurns` | Builds the rotation matrix for three angles, in units of 0x10000 to a full turn |

### [crow_motion_and_next_step.c](crow_motion_and_next_step.c)

| Function | What it does |
|---|---|
| `Crow_SetMotion` | Changes motion only when the crow is playing a different one |
| `Crow_ChooseNextMoveStep` | Goes on to another step of action 1 and tells the other players: from steps 0 to 6 one or two on, at random, in the round of three that the crow's variant ... |
| `Crow_TakeOffOrChooseNextStep` | With a target, takes off (action 1, step 7), or goes on to the next move step when its interest in the target is under 250 and its timer is clear |
| `Crow_StartAction` | Starts an action at a step, keeps the old pair and tells the other players |

### [crow_move_steps_f2.c](crow_move_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_MoveStep3F2` | Step 3 of the crow's moving action: it plays animation 3 once and looks for someone to attack |
| `Crow_MoveStep4F2` | Step 4 of the crow's moving action: the same as step 3 (Crow_MoveStep3F2 above), with animation 4 |

### [crow_second_copies_f2.c](crow_second_copies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CrowFlagBit` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Crow_DescendAndLand2` | The second copy of Crow_DescendAndLand |
| `Crow_DiveAndLand2` | The second copy of Crow_DiveAndLand |
| `Crow_WaitReleaseTakeOff2` | The second copy of Crow_WaitReleaseTakeOff |

### [crow_start_f2.c](crow_start_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_StartF2` | Sets up a crow: its shapes and its first step: sitting, in the air, or dead when its set was |
| `Crow_StartCopyF2` | As Crow_StartF2, for the second kind of crow |

### [perch_and_landing.c](perch_and_landing.c)

| Function | What it does |
|---|---|
| `Crow_IdlePeckOrLook` | Plays motion 5 or 0x1B once at random before picking the next idle step, or waits out its reaction timer when it notices a target |
| `Crow_DescendAndLand` | Levels the crow's roll and pitch while descending at 4.5 game units a frame, switches to landing motion 8 near the floor, and enters action 1, step 0 once ... |
| `Crow_DropAndTakeOff` | Drops to its recorded floor height during motion 0x1A while accelerating upward, then switches to motion 7 and climbs into action 1, step 8 once its upward ... |
| `Crow_RoamFlyStep` | Action 1, step 12: flies from route node to route node while banking around walls and holding cruising altitude, switching to chase flight at step 8 as soon as ... |
| `Crow_RecoilAndFlyOff` | Slides along glideYaw during the first half of hurt motion 0x12 and reverses direction for the second half, then starts motion 7 from frame 20 and enters ... |
| `Crow_DiveAndLand` | Dives from motion 0x19, lands on groundY in motions 0x14 and 0x16, and resumes step 8 |
| `CrowFlagBit` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Crow_WaitReleaseTakeOff` | Keeps the crow hidden until its enemy set is released and its start delay runs out, then sets its event flag, starts motion 7 from frame 20, picks a route ... |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
