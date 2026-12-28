# Crow

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **crow**

**This folder:** The crow (enemy type 5): crows stand about or fly, and take off and attack when someone stays near them.

## How it works

- **In the game:** crows stand about or fly. A standing crow fidgets; when someone comes near and stays near, it takes off and attacks. Hit, it flaps away; hit hard enough, it lies dead.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Perching, landing and take-off are steps both games share (`perch_and_landing.c`).
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CrowFlagBit` | Answers whether one mark is set in a word of marks (word AND mask; not 0 when it is set) |
| `Crow_TakeHit` | Answers a hit on the crow: takes the damage, throws out feathers, and puts the crow into its hurt, knocked or death action |
| `Crow_PeckGrabbedPlayer` | Action 2, step 2: the crow clings to the character it dived on and pecks |
| `Crow_DropToFloorAfterHit` | Step 7 of the hurt action: a hit crow drops out of the air |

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
| `Crow_Attack` | Action 2, attacking: runs the step it is in (a dive and peck, or a dive that clings on) from the action's list of steps |
| `Crow_DivePeckStep` | Action 2, step 0: the crow dives and pecks |
| `Crow_DiveLatchStep` | Action 2, step 1: the crow dives and lands on its target |
| `Crow_TargetContactActor` | Makes the person the crow has just touched its target |
| `Crow_RunHurtAction` | Action 3, hurt: marks the crow's enemy set as hurt for this frame (the game clears that mark every frame before the enemy runs) and runs the step it is in from ... |
| `Crow_TakeOffAfterHitStep` | Action 3, step 0: a hit crow flaps up and away |
| `Crow_HurtAndTakeOffStep` | Action 3, steps 1 and 2: a harder hit |
| `Crow_Down` | Action 4, down: the crow is dead |
| `Crow_LieStep` | Action 4: the dead crow lies still (motion 0x15, its lying animation, which repeats) |
| `Crow_Waiting` | Action 5, away: runs the step it is in (waiting hidden, circling, waiting to be let out, or gone) from the action's list of waiting steps |
| `Crow_CircleStep` | Action 5, steps 0 and 1: a crow waiting out of sight, then circling in the air |
| `Crow_HideStep` | Action 5, step 3: the crow is hidden and out of play |
| `Crow_ChooseAction` | Chooses what a flying crow does about its target |
| `Crow_CheckStepDoesNothing` | Looks at how far through its step a moving crow with a target is, and does nothing with the answer |
| `Crow_StartStepTimers` | Sets the timers of the step the crow is starting |
| `Crow_StartHurt` | Puts the crow in the "hurt" action for a hit it survives |
| `Crow_StartStrongHurt` | Puts the crow in the "hurt" action at its last two steps: step 6 on the ground, step 7 in the air (step 7 drops it to the floor, Crow_DropToFloorAfterHit; step ... |
| `Crow_ShowModelParts` | Chooses which of the crow's two body models is drawn |
| `Crow_MoveByMotionStep` | Moves the crow by what its motion asks this frame |

### [crow_attack_and_choose_f2.c](crow_attack_and_choose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_AttackF2` | Action 2 of the crow, attacking: when it has a target it runs the step it is in, from its list of attack steps (step 0 a dive and peck, step 1 a dive that ... |
| `Crow_AttackSpinFall` | Attack piece 4 of the crow, after a dive: it moves on by its speed, which changes each frame by a set amount, and spins nose over tail; it also checks for ... |
| `Crow_AttackTurnAway` | Attack piece 5 of the crow: it keeps moving and checks for water below it; when its motion ends it turns half round, starts its flying motion (7) and goes back ... |
| `func_005B8020` | Keeps the crow from sinking below its floor, then looks for a water surface (floor kind 0x81, water) below a point 500 game units above the crow |
| `Crow_LandWhenOnFloor` | When the crow's first timer is not 0 and it has come down to the water surface that func_005B8020 found, it starts Effect_SpawnForEnemy (most likely the ... |
| `Crow_ChooseActionF2` | Chooses what the flying crow does about its target |
| `Crow_CheckStepDoesNothingF2` | Does nothing the player can see: it looks at how far through its step a flying crow with a target is, and does nothing with the answer |
| `Crow_StartStepTimersF2` | Sets the timers a step starts with: in action 1 a random wait at step 0 (standing) and two to ten seconds at step 8 (flying after its target); every other step ... |
| `Crow_ShowModelPartsF2` | Shows one of the crow's two body models and hides the other, by the motion playing and, for three motions, by the frame: motion 0x96 shows the second until ... |

### [crow_attack_steps_f2.c](crow_attack_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_AttackStep0` | Attack step 0 of the crow, the dive and peck: runs the piece it is in |
| `Crow_AttackSetUp` | Attack piece 0 of the crow: clears its tilt, sets a half-second countdown, a climb of 4 game units a frame, and starts motion 9 (rising) |
| `Crow_AttackClimb` | Attack piece 1 of the crow: it climbs before its dive, by the climb speed Crow_AttackSetUp gave it (unkD0; its motion does not move it), and turns toward its ... |
| `func_005B7DE0` | Starts the crow pulling out of its dive: moves on to the next piece, stops it touching anything, sets a timer of 10 / frame step frames (5 frames at the normal ... |
| `Crow_AttackStep1` | Attack step 1 of the crow, the dive that clings on: runs the piece it is in, the same six pieces as step 0 |
| `Crow_PeckGrabbedPlayer` | Action 2, step 2: the crow clings to the character it dived on and pecks, as File 1's Crow_PeckGrabbedPlayer does (actions_f1.c has the pieces) |
| `Crow_PeckGrabbedPlayer2` | The second copy of the crow holds on to the player it caught and pecks: three pecks (motions 14 and 9) kept at the player's head by Enemy_StayAtTargetHead, ... |
| `Crow_ChooseNextMoveStep` | Chooses the crow's next step when it is not after anyone, and tells the other players |
| `Crow_TakeOffOrChooseNextStepF2` | With a target, takes off (action 1, step 7); but when its interest in the target is under 250 (of 8191) and its stir timer is 0, it only goes on to its next ... |
| `Crow_StartActionF2` | Starts an action at a step: it remembers the action and step it was in, starts the new step's timers and tells the other players: with message 32 (0x20) for ... |
| `Crow_StartSlideToSavedPose` | Puts the crow in step 13 of action 1, the glide to the place another player's machine sent (Crow_GlideToSentPose) |
| `TentacleTip_Update` | The tentacle tip's update (enemy type 55): keeps its old position and angles, measures how far and which way its target is, answers a hit, runs the action it ... |
| `TentacleTip_Init` | Sets up the tentacle tip when it first appears: the way it is turned, the shapes the game tests hits and bumps against, its size, whether it is drawn, and its ... |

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
| `Crow_ProbeForward` | Looks for a wall in front of the flying crow: it tests a straight line of the given length (in game units) from the crow, pointing the way it faces (tilted by ... |

### [crow_hurt_hide_and_move_f2.c](crow_hurt_hide_and_move_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_HurtAndTakeOffStepF2` | Action 3, steps 1 and 2: after a harder hit the crow plays three reactions one after another (motions 0x18, 0x14 and 0x16), then takes to the air after its ... |
| `func_005B8B20` | Hurt step 6 of File 2's crow: it falls dead |
| `Crow_HideStepF2` | Action 5, step 3: hides the crow and takes it out of play: it is not drawn, cannot be hit, is not put on the floor, and players' aim and partners skip it |
| `func_005B96A0` | Action 10 of File 2's crow, a delayed appearance: runs the step it is in from its list of steps |
| `func_005B96C0` | Action 10, step 0: keeps the crow off the floor, unhittable and out of others' notice; shows it at full colour, flying (motion 7 from frame 20), for a time the ... |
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
| `Crow_ClimbAwayStepF2` | Action 1, step 10: the crow climbs away, 2.5 game units a frame, nose up, its sideways lean easing back to level, until it is 1500 game units above the height ... |
| `Crow_ApplyVelocityAndPush` | Moves the crow by its speed (turned the way it faces) and by any push it got this frame, sets both back to 0, and copies its new place into its drawing ... |

### [crow_idle_steps_and_helpers.c](crow_idle_steps_and_helpers.c)

| Function | What it does |
|---|---|
| `Crow_MoveStep3` | Action 1, step 3: plays motion 3 once, then picks the next step |
| `Crow_MoveStep4` | Action 1, step 4: the same as step 3, with motion 4 (it goes for someone once its interest in them reaches 250) |
| `Crow_FindFloorBelow` | Returns the height of the floor under the crow when something blocks the line 3000 game units straight down from it, else -1 |
| `SetVector` | Sets the three parts of a direction or place (across, up, along: x, y and z) at once |
| `Actor_BuildRotationFromTurns` | Builds the table of numbers (a rotation matrix) that turns things by three angles, given in 65536ths of a full turn (0x10000 is one turn) |

### [crow_init_f1.c](crow_init_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `start_step` | Starts a step of an action, from its first part |
| `Crow_Init` | Action 0 of the crow: sets it up as it appears, by what its enemy set remembers |

### [crow_motion_and_next_step.c](crow_motion_and_next_step.c)

| Function | What it does |
|---|---|
| `Crow_SetMotion` | Starts a new motion (animation) for the crow, only when it is playing a different one |
| `Crow_ChooseNextMoveStep` | Chooses the crow's next step when it is not after anyone, and tells the other players |
| `Crow_TakeOffOrChooseNextStep` | With a target, takes off (action 1, step 7); but when its interest in the target is under 250 (of 8191) and its stir timer is 0, it only goes on to its next ... |
| `Crow_StartAction` | Starts an action at a step: it remembers the action and step it was in, starts the new step's timers and tells the other players (message 1) |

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
| `CrowFlagBit` | Answers whether one mark is set in a word of marks (word AND mask; not 0 when it is set) |
| `Crow_DescendAndLand2` | The other enemy's copy of Crow_DescendAndLand (perch_and_landing.c): it levels out and sinks 4.5 game units a frame, starts its landing animation (8) 22.5 game ... |
| `Crow_DiveAndLand2` | The other enemy's copy of Crow_DiveAndLand (perch_and_landing.c): hit, it drops to the ground, lands and flies off again; if it has not landed within half a ... |
| `Crow_WaitReleaseTakeOff2` | The other enemy's copy of Crow_WaitReleaseTakeOff (perch_and_landing.c): it waits out of sight until the room lets it out and its start delay has run out, then ... |

### [crow_start_f2.c](crow_start_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_StartF2` | Sets up a crow: its shapes and its first step: sitting, in the air, or dead when its set was |
| `Crow_StartCopyF2` | As Crow_StartF2, for the second kind of crow |

### [crow_step_fly_about_f2.c](crow_step_fly_about_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_StepFlyAbout` | Flies about without a goal: turns now and then, stays at its height, and keeps clear of walls |

### [crow_step_follow_target_f2.c](crow_step_follow_target_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Crow_StepFollowTarget` | Flies after its target, at the height of its head, until it is near enough to attack or has lost it |

### [effect_spawn_falling_spinners_f1.c](effect_spawn_falling_spinners_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Crow_SpawnFeathers` | Scatters the crow's feathers around it |

### [perch_and_landing.c](perch_and_landing.c)

| Function | What it does |
|---|---|
| `Crow_IdlePeckOrLook` | Action 1, step 5: a standing crow pecks or looks about |
| `Crow_DescendAndLand` | Action 1, step 9: the crow comes down to land |
| `Crow_DropAndTakeOff` | Action 1, step 11: the crow drops to the ground and springs up again |
| `Crow_RoamFlyStep` | Action 1, step 12: the crow flies about with no one to chase |
| `Crow_RecoilAndFlyOff` | Hurt step 3: the crow recoils from a hit in the air |
| `Crow_DiveAndLand` | Hurt steps 4 and 5: a hit crow drops to the ground and gets up again |
| `CrowFlagBit` | Answers whether one mark is set in a word of marks (word AND mask; not 0 when it is set) |
| `Crow_WaitReleaseTakeOff` | Action 5, step 2: a crow waits out of sight until the room lets it out, then flies in |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
