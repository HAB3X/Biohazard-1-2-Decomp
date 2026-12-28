# Dog

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **dog**

**This folder:** Cerberus, the zombie dog (enemy type 2): how it runs at a player, leaps, bites and bounces off.

## How it works

- **In the game:** Cerberus, the zombie dog: it chases, leaps, bites a character it holds, rests in ambush, and can come back after dying.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Its hurt, down, hidden and attack actions each run the step the dog is in from a table (`dog_action_dispatchers.c`).
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [docs/enemies/dog.md](../../../../docs/enemies/dog.md), [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_offsets.c](action_offsets.c)

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Dog_BiteHeldTarget` | Action 2, step 2: the dog bites the character it has grabbed |
| `Dog_StepBallisticRecoil` | Action 3, step 4: a hit knocks the dog through the air |
| `Dog_LieDownAndTwitch` | Action 4, step 1: the dog lies on the ground (animation 0x2B, from frame 102), twitching now and then (animation 0x27) |
| `Dog_ChooseTargetAction` | Chooses how the dog goes at its target, by setting its action and step (the caller starts it) |
| `Dog_ChooseNextAction` | Starts the dog's next action |
| `Dog_TakeHit` | Answers a hit on the dog: finds the attacker, plays the hit effect and sound 6, takes the damage and picks the dog's reaction |
| `Dog_DropInStep` | Action 5, step 3: the dog drops in from above |

### [dog.c](dog.c)

| Function | What it does |
|---|---|
| `Dog_RunMoveAction` | Action 1, moving: runs the step the dog is in |
| `Dog_MoveStep2` | Action 1, step 2: the dog plays animation 0x12 once then goes on to the step it keeps to go to next |
| `Dog_ReactToTargetStep` | Action 1, step 3 (step 2 in File 2's table): the dog has just found a target |
| `Dog_MoveStep6` | Action 1, step 6: the dog plays animation 0xD once, at the animation speed its row of the enemy speed table gives, then goes on to the step it keeps to go to ... |
| `Dog_MoveStep8` | Action 1, step 8: with a target, the dog plays animation 0xB once, then chooses what to do next |
| `Dog_WatchTargetStep` | Action 1, step 10: the dog stands and watches its target, its head turned to it (animation 2) |
| `Dog_WatchTargetLoopStep` | Action 1, step 11: the same as step 10 with animation 3 |
| `Dog_EmptyMoveStep13` | Action 1, step 13: does nothing |
| `Dog_EmptyMoveStep14` | Action 1, step 14: does nothing |
| `Dog_LungeAndGrabStep` | Action 2, step 1: the dog lunges at its target to grab it |
| `Dog_ThrowBackStep` | Action 3, step 1: a hit throws the dog back |
| `Dog_RecoilStep` | Action 3, step 2: the dog recoils from a hit (animation 0x20, its recoil, once), then Dog_ChooseAfterHit decides: back to the fight, or down |
| `Dog_FallDownStep` | Action 3, step 3: the dog falls over (animation 0x21, its fall, once) |
| `Dog_GetUpStep` | Action 4, step 2: the dog gets back up (animation 0x28) |
| `Dog_DownStep3` | Action 4, step 3: the dog goes down (animation 0x29, dropping to the ground, once) |
| `Dog_DownStep4` | Action 4, step 4: the same as step 3 with animation 0x2A, another drop to the ground |
| `Dog_FadeAwayStep` | Action 4, step 5: a dead dog fades out over one second |
| `Dog_PickIdleStep` | Starts action 1 with a calm step: idling (step 0) 7 times in 10, else roaming (step 1) |
| `Dog_StartReactToTarget` | Starts action 1, step 3: the dog reacts to the target it has just found |
| `Dog_ChooseAfterHit` | Decides what follows a hit |
| `Dog_PickStepVariant` | Picks the variant (which version of the step; kept with the step) of a step that has one: idling (action 1, step 0) picks one of two idle animations at random; ... |
| `Dog_StartStepTimers` | Sets the timers a new step starts with, then picks the step's variant |
| `Dog_StartJumpTimer` | Starts a jump or a fall: keeps the dog's upward speed and the pull down (one game unit a frame, times the frame step: 2 a frame in play) and sets its timer to ... |

### [dog_f1.c](dog_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Gives back the number it is given |
| `Dog_Setup` | Action 0: sets up a dog that has just been placed in the room, then starts it |
| `Dog_ChaseStep` | Action 1, step 4: the dog chases its target (animation 6), turning to it by up to 91 (0x5B) 65536ths of a turn a frame (about half a degree), its head looking ... |
| `Dog_TumbleOffLedgeStep` | Action 3, step 5: a dog knocked over on a slope tumbles down it |
| `Dog_AmbushRestStep` | Action 5, step 4: the dog lies in wait until its set is let loose |
| `Dog_HiddenReturnStep` | Action 5, step 5: a dog that died waits, unseen, to come back |
| `Dog_MoveByMotionStep` | Moves the dog by the distance its animation moves it this frame, turned the way the dog faces and stretched by its size |
| `Dog_IsPathBlocked` | Answers 1 when a wall is within the given distance in the direction the dog moves, else 0 (also for no distance or no movement) |
| `Dog_CountWallTurnFrames` | Looks 120 game units ahead for a wall |
| `Dog_StartWallTurn` | Looks 150 game units ahead for a wall |
| `Dog_RoamStep` | Action 1, step 1: the dog roams about |
| `Dog_StepHeadTrack` | Turns the dog's neck and head a step toward the angles asked for |
| `Dog_PitchToSlope` | Tilts the dog nose up or down to match the slope of the floor 60 game units ahead, while it moves |

### [dog_f2.c](dog_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_RunHurtActionF2` | Action 3, hurt: runs the hurt step the dog is in (gDogHurtStepsF2) |
| `Dog_FlinchF2` | Action 3, step 0: the dog flinches from a hit, with one of three animations (0x17, 0x18 or 0x19, picked at random by Dog_PickStepVariantF2) |
| `Dog_TurnBackToAttackerStepF2` | Action 3, step 1: a hit throws the dog back |
| `Dog_RunDownActionF2` | Action 4, down: runs the down step the dog is in (gDogDownStepsF2) |
| `Dog_PlayHurtMotionF2` | Action 4, step 0: the dog falls down after a hit (animation 0x1F, its fall, once; the name's "hurt motion" is this fall), then lies there or, dead, fades away ... |
| `Dog_PlayFallMotion` | Action 4, step 3: the dog falls down (animation 0x22, its other fall, once), then lies there or, dead, fades away (Dog_StartDown) |
| `Dog_RunHiddenActionF2` | Action 5, hidden: runs the hidden step the dog is in (gDogHiddenStepsF2) |
| `Dog_WaitForSignalStepF2` | Action 5, step 0: the dog waits, unseen, for its enemy set to be let loose |
| `Dog_HiddenReturnStepF2` | Action 5, step 4: a dog that died waits, unseen, to come back |
| `Dog_PickIdleStepF2` | Starts action 1 with a calm step |
| `Dog_PickStepVariantF2` | Picks the variant (which version of the step; kept with the step) of a step that has one: idling (action 1, step 0) picks one of two idle animations at random; ... |
| `Dog_IsPathBlockedF2` | Answers 1 when a wall is within the given distance in the direction the dog moves, else 0 (also for no distance or no movement) |

### [dog_action_dispatchers.c](dog_action_dispatchers.c)

| Function | What it does |
|---|---|
| `Dog_RunHurtAction` | Action 3, hurt: runs the hurt step the dog is in (gDogHurtSteps) |
| `Dog_RunDownAction` | Action 4, down: runs the down step the dog is in (gDogDownSteps) |
| `Dog_RunHiddenAction` | Action 5, hidden: runs the hidden step the dog is in (gDogHiddenSteps) |
| `Dog_WaitForSignalStep` | Action 5, step 0: the dog waits, unseen, for its enemy set to be let loose |
| `Dog_Flinch` | Action 3, step 0: the dog flinches from a hit, with one of three flinch animations (0x1C, 0x1D or 0x1E, picked at random by Dog_PickStepVariant) |
| `Dog_PlayFallMotion` | Action 4, step 0: the dog falls down (animation 0x26, its fall, once), then lies there or, dead, fades away (Dog_StartDown) |
| `Dog_Attack` | Action 2, attacking: runs the attack step the dog is in (gDogAttackSteps) |
| `Dog_IdleStep` | Action 1, step 0: the dog idles |
| `Dog_ApproachTargetStep` | Action 1, step 7: the dog moves toward its target with animation 7, turning to it by up to 91 (0x5B) 65536ths of a turn a frame (about half a degree) |
| `Dog_TurnToTargetStep` | Action 1, step 12: the dog turns on the spot to face its target (animation 0x13, its turn) |
| `Dog_RunInStep` | Action 5, step 1: the dog comes out of hiding and runs in |
| `Dog_CircleTargetStep` | Action 1, step 9: the dog circles its target with animation 6 |

### [dog_change_motion_f2.c](dog_change_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_ChangeMotion` | Starts one of the dog's animations ("motions", known by number), from the given frame |

### [dog_chase_and_lunge_f2.c](dog_chase_and_lunge_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Its value as it is: the original adds two of the three sums in the other order |
| `Dog_ChaseStepF2` | Runs after its target; its time being up, the target close ahead or too far away, it chooses what to do next |
| `Dog_StepTurnRound` | Turns round to its target in one motion (frames 6 to 30), then goes on with an action it had chosen: a move, or from step 10 an attack |
| `Dog_StepTurnAndLunge` | Turns to its target, lunges at it, and holds it when it catches it |
| `Dog_ChooseNextAction` | Chooses the next step: without a target that interests it, an idle one; after an attack at close range a short move; else by distance, with a turn put before ... |
| `Dog_MoveByMotionStep` | Moves the dog by its motion's step, turned by its heading and scaled by its size; while it leaps it keeps to the height of the floor |
| `Dog_BiteHeldTarget` | Holds on to a target that lies on the floor and bites it four times, until it is kicked off or the target gets free |
| `Dog_RoamStepF2` | Walks along its route until its time is up, then picks another idle step; a target it notices makes it choose what to do |
| `Dog_StepRunToTarget` | Runs at its target; when it has run past it, it turns to it and runs on |

### [dog_choose_and_return_f2.c](dog_choose_and_return_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemySet_SetStepAndTell` | Sets how the enemy's set stands, here and for the others |
| `Dog_ChooseAction` | Chooses its next action by how far its target is and how it stands to it: a bite, a leap, a run, or a walk round one who is out of the game |
| `Dog_DropInStepF2` | Comes back with full health: jumps in, falls to the floor and goes on with its step 4 |

### [dog_fade_away_f2.c](dog_fade_away_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_FadeAwayStepF2` | Action 4, step 5: a dead dog fades out over one second |

### [dog_fall_from_wall_f2.c](dog_fall_from_wall_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_RunAttackActionF2` | Action 2: at its start the dog is shown in full colour with its shadow, then the step runs |
| `Dog_LeapAndFallStepF2` | Leaps; when it touches a character or something is in its way in the air it turns round and falls to the floor there, else it lands where the leap ends |

### [dog_get_up_f2.c](dog_get_up_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_GetUpStepF2` | Action 4, step 2: the dog gets back up (animation 0x21, getting up) |

### [dog_hurt_steps_f2.c](dog_hurt_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_LieDownStepF2` | Action 4, step 4: the dog goes down (animation 0x23, dropping to the ground, always from its start), then lies there or, dead, fades away (Dog_StartDown) |
| `Dog_ChooseAfterHitF2` | Decides what follows a hit |

### [dog_idle_steps_f2.c](dog_idle_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_IdleWaitStepF2` | Action 1, step 6: the dog stands and watches its target, its head turned to it, in one of two animations (2 or 3, by the variant, the version of the step ... |
| `Dog_SearchIdleStepF2` | Action 1, step 0: the dog idles while looking for a target |

### [dog_leap_attack_step_f1.c](dog_leap_attack_step_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Dog_LeapAttackStep` | Action 2, step 0: the dog leaps at its target |

### [dog_motion_and_actions.c](dog_motion_and_actions.c)

| Function | What it does |
|---|---|
| `Dog_ChangeMotion` | Starts one of the dog's animations ("motions", known by number), from the given frame |
| `Dog_StartDown` | Sends the dog down (action 4) |
| `Dog_StartAction` | Starts an action at a step, from its first piece, and keeps the action and step it leaves (prevAct) |
| `Dog_StraightenUpperBody` | Puts the dog's head and neck straight at once: clears the head-track angles, their steps per frame and whether it was looking at something |
| `Dog_StepHeadTrack` | Turns the dog's neck and head a step toward the angles asked for |
| `Dog_StartTurnToTarget` | Starts an about-turn toward the target: the turn animation for that side (0xF for a target at a negative angle, else 0xE), from frame 12 |
| `Dog_StartTurnToTargetSide` | Starts a turn on the move toward the side the target is on: animation 0xA and a turn of 313 (0x139) 65536ths of a turn the one way for a target at a negative ... |
| `Dog_StartSetupMotion` | Starts the first animation of a dog that has just been set up: a dog that starts down (action 4) lies still (frame 102 of animation 0x2B, lying); any other ... |

### [dog_recoil_and_twitch_f2.c](dog_recoil_and_twitch_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_LieDownAndTwitchF2` | A dog lies on the ground and twitches |

### [dog_rush_target_step_f1.c](dog_rush_target_step_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Dog_RushTargetStep` | Action 1, step 5: the dog runs at its target |

### [dog_slope_f2.c](dog_slope_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_PitchToSlope` | Pitches the dog to the floor under its front, by the height there; level when the step is too high or too low |

### [dog_update_f1.c](dog_update_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Dog_Update` | Runs the dog for one frame |
| `Dog_ClassifyFloorAhead` | Looks at the floor 60 game units ahead in the direction the dog moves |
| `Dog_IsDropAheadTowardTarget` | Answers 1 when the floor 60 game units off toward the target is more than 20 game units below the dog, else 0 |

### [dog_update_f2.c](dog_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Dog_Update` | Runs the dog for one frame |
| `func_0058B640` | Dog_Update's copy for another enemy: the same order of work, but with that enemy's own hit answer, step timers and table of actions (all still machine code) |
| `Dog_RunMoveActionF2` | Action 1, moving: runs the step the dog is in (gDogMoveSteps) |
| `Dog_RecoilStepF2` | Action 3, step 2: the dog recoils from a hit (animation 0x1B, its recoil, once), then Dog_ChooseAfterHitF2 decides what follows |
| `Dog_FallDownStepF2` | Action 3, step 3: the dog falls over (animation 0x1C, its fall, once), then goes down (Dog_StartDown) |
| `Dog_ChooseByDistance` | Chooses what the dog does on finding a target: within 200 game units it chooses as usual (Dog_ChooseNextAction); further off it reacts to the target first ... |
| `Dog_StartSetupMotion` | Starts the first animation of a dog that has just been set up: a dog that starts down (action 4) lies still (frame 102 of animation 0x24, lying); any other ... |

### [dog_update_head_track.c](dog_update_head_track.c)

| Function | What it does |
|---|---|
| `Dog_UpdateHeadTrack` | Aims the dog's head and neck for this frame |

### [dog_wait_and_glide.c](dog_wait_and_glide.c)

| Function | What it does |
|---|---|
| `Dog_WaitOutDelayStep` | Action 5, step 2: a hidden dog waits until its enemy set is let loose, then waits the set's start delay, then drops in |
| `Dog_GlideToSentPose` | Moves the dog smoothly to the place and pose another player's machine sent, then carries on with the action sent |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
