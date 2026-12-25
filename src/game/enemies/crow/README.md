# Crow

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **crow**

**This folder:** Crow (type 5).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Crow_TakeHit` | Applies incoming hit damage, spawns feathers, and routes the crow to hurt, knockdown, or death |
| `Crow_PeckGrabbedPlayer` | Latches onto a player in motionKind 0xB0 near bone 0x15, pecks up to three cycles with feather effects (motions 14 and 9), releases with grabAnswer 0x63 in ... |
| `Crow_DropToFloorAfterHit` | Step 7 of the hurt action: plays motion 0x13, and from its frame 16 falls (speed 8 down, gravity kMinusOnePointEight) to the floor straight below, or 2000 ... |

### [crow.c](crow.c)

| Function | What it does |
|---|---|
| `Crow_RunMoveAction` | Action 1 of the crow, moving: looks for targets, then runs the step from the table |
| `Crow_MoveStep0` | Action 1, step 0: stands in motion 0 until its timer runs out and then moves on to another step |
| `Crow_MoveStep1` | Action 1, step 1: as step 0, but plays motion 1 once instead of waiting for a timer |
| `Crow_MoveStep2` | Action 1, step 2: as step 1, with motion 2 |
| `Crow_MoveStep6` | Action 1, step 6: as step 0, with motion 6 |
| `Crow_TakeOffStep` | Action 1, step 7: the crow takes off |
| `Crow_ClimbAwayStep` | Action 1, step 10: climbs away, nose up, until it is 1500 units above its floor value, then goes to action 5, step 3 (hidden) |
| `Crow_GlideToSentPose` | Action 1, step 13: glides over 20 frames to the pose another machine sent, then takes its position, heading, action and timers |
| `Crow_Attack` | Action 2, attacking: runs the step from the table |
| `Crow_TargetContactActor` | Takes the player or NPC that the crow's contact record names as its target; returns 0 when there is none |
| `Crow_RunHurtAction` | Action 3, hurt: raises the hurt flag of its set and runs the step from the table |
| `Crow_TakeOffAfterHitStep` | Action 3, step 0: plays motion 0x10, then takes to the air (action 1, step 8) with motion 7 from frame 20 |
| `Crow_HurtAndTakeOffStep` | Action 3, steps 1 and 2: plays motions 0x18, 0x14 and 0x16 one after another, then takes to the air like step 0 |
| `Crow_Down` | Action 4, down: marks the crow as down and out of reach and runs the step from the table |
| `Crow_LieStep` | Action 4: lies in motion 0x15, which loops; phase 5 starts it again |
| `Crow_Waiting` | Action 5, away: runs the step from the table |
| `Crow_CircleStep` | Action 5, steps 0 and 1: hidden until its set starts, then flies in circles with motion 7, turning at the rate its parameters give |
| `Crow_HideStep` | Action 5, step 3: hides the crow, takes it out of play and marks its set |
| `Crow_ChooseAction` | Chooses what to do about its target: keeps flying (action 1, step 8) when the target is in a state it ignores, is in action 5 or is not noticed within 800 ... |
| `Crow_ReadStepForMatch` | Reads the phase of a moving crow with a target and drops it; it does nothing |
| `Crow_StartStepTimers` | Sets the timers that a step starts with: in action 1 a random time at step 0 and 2 to 10 seconds at step 8 |
| `Crow_StartHurt` | Starts action 3 for a hit of strength 0 to 2: steps 0 to 2 on the ground, steps 3 to 5 in the air |
| `Crow_StartStrongHurt` | Starts action 3 at step 6 on the ground or step 7 in the air |
| `Crow_ShowModelParts` | Shows one of the first two model parts and hides the other, by the motion and, for three motions, the frame |
| `Crow_MoveByMotionStep` | Moves the crow by what its motion moves it this frame, turned by its heading and scaled |

### [crow_attack_and_choose_f2.c](crow_attack_and_choose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_AttackF2` | Action 2 of the crow, attacking: when it has a target it runs the function of its current step |
| `Crow_AttackSpinFall` | Attack sub-step 4 of the crow: it moves by its velocity and acceleration and spins; when the time is up it stops, starts motion 0xC and goes to the next ... |
| `Crow_AttackTurnAway` | Attack sub-step 5 of the crow: it keeps moving; when its motion ends it turns round, starts motion 7 and goes to action 1, step 8 |
| `func_005B8020` | Keeps the crow at or above its floor limit, finds the floor 500 units above its position down to it, and starts Effect_SpawnForEnemy when it dropped through ... |
| `Crow_LandWhenOnFloor` | When the crow's timer is set and it has fallen to its resting height, it runs its landing and clears the timer |
| `Crow_ChooseActionF2` | Chooses what the crow does about its target: it keeps flying (action 1, step 8) when the target is in a state it ignores, is not noticed within 800 units or ... |
| `Crow_ReadStepForMatchF2` | Reads the step of a flying crow with a target and drops it |
| `Crow_StartStepTimersF2` | Sets the timers a step starts with: in action 1 a random wait at step 0 and two to ten seconds at step 8 |
| `Crow_ShowModelPartsF2` | Shows one of the crow's first two model parts and hides the other, by the motion and, for three motions, by the frame |

### [crow_attack_steps_f2.c](crow_attack_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_AttackStep0` | Attack step 0 of the crow: runs the function of its current sub-step (there are six) |
| `Crow_AttackSetUp` | Attack sub-step 0 of the crow: clears its tilt, sets a half-second countdown and a speed, and starts motion 9 |
| `func_005B7A30` | Attack sub-step 1 of the crow: rises by its speed (no root motion), kept 20 below the room's ceiling for variants other than 0, and turns toward its target; ... |
| `func_005B7DE0` | Moves to the next action step, sets a blend length from the frame rate and spreads its velocity and the return to level pitch over that time (the same function ... |
| `Crow_AttackStep1` | Attack step 1 of the crow: runs the function of its current sub-step, the same six as step 0 |
| `Crow_PeckGrabbedPlayer` | Latches onto a player in motionKind 0xB0 near bone 0x15, pecks up to three cycles with feather effects (motions 14 and 9), releases with grabAnswer 0x63 in ... |
| `Crow_PeckGrabbedPlayer2` | The second copy of the crow holds on to the player it caught and pecks: three pecks (motions 14 and 9) kept at the player's head by Enemy_StayAtTargetHead, ... |
| `Crow_ChooseNextMoveStep` | Chooses the crow's next step in action 1 by cycling through its table at random, and tells the other players |
| `Crow_TakeOffOrChooseNextStepF2` | With a target, takes off (action 1, step 7), or goes on to the next move step when its interest in the target is under 250 and its timer is clear |
| `Crow_StartActionF2` | Starts an action at a step, keeps the old pair and tells the other players |
| `Crow_EnterStepD` | Puts the crow in step 0xD of action 1 |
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
| `Crow_HurtAndTakeOffStepF2` | Action 3, steps 1 and 2: plays motions 0x18, 0x14 and 0x16 one after another, then takes to the air (action 1, step 8) with motion 7 from frame 20 |
| `func_005B8B20` | A fall: plays motions 0x11, 0x14 and 0x17 in turn, then goes to action 4, step 1 when its set's byte 0x44 is 1 and step 0 otherwise (Enemy_ThreePartMotion's ... |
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
| `Crow_MoveStep3` | Action 1, step 3: plays motion 3 once, then picks the next step, or waits and goes for a target that has come within 250 units |
| `Crow_MoveStep4` | Action 1, step 4: the same as step 3, with motion 4 |
| `Crow_FindFloorBelow` | Returns the height of the floor under the crow when something blocks the line 3000 units straight down from it, else -1 |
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
| `Crow_MoveStep3F2` | Action 1, step 3: plays motion 3 once, then picks the next step, or waits and goes for a target that has come near |
| `Crow_MoveStep4F2` | Action 1, step 4: plays motion 4 once, then picks the next step, or waits and goes for a target that has come near |

### [crow_second_copies_f2.c](crow_second_copies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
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
| `Crow_DescendAndLand` | Levels the crow's roll and pitch while descending at 4.5 units a frame, switches to landing motion 8 near the floor, and enters action 1, step 0 once landed |
| `Crow_DropAndTakeOff` | Drops to its recorded floor height during motion 0x1A while accelerating upward, then switches to motion 7 and climbs into action 1, step 8 once its upward ... |
| `Crow_RecoilAndFlyOff` | Slides along glideYaw during the first half of hurt motion 0x12 and reverses direction for the second half, then starts motion 7 from frame 20 and enters ... |
| `Crow_DiveAndLand` | Dives from motion 0x19, lands on groundY in motions 0x14 and 0x16, and resumes step 8 |
| `Crow_WaitReleaseTakeOff` | Keeps the crow hidden until its enemy set is released and its start delay runs out, then sets its event flag, starts motion 7 from frame 20, picks a route ... |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
