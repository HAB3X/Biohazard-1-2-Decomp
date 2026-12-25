# Scissortail

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **scissortail**

**This folder:** Scissortail (type 36).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Scissortail_TurnAway` | Plays motion 6, then turns away from its target in motion 0x10 or 0x11 until its timer ends or it faces within 0x1000 of the opposite direction, before ... |
| `Scissortail_GoToProbePoint` | Walks in motion 8 toward the probe point in D_006DE6C0 selected by its step and probeIndex, then picks its target response once within 100 game units |
| `Scissortail_DropInOnTarget` | Waits hidden until this machine owns the room and selects a target, then drops to the floor in motion 0x2C, plays landing motion 0x15, and chooses its next ... |
| `Scissortail_LeapInAndLand` | Enters at full health in motion 0x14 while advancing forward, snaps to floorY for landing motion 0x15, clears its set's respawn byte, and picks a target ... |
| `Scissortail_ClingToWall` | In action 5 step 0 (Scissortail_WaitToPounce), probes forward for a climbable wall (flag 0x100001), aligns the scissortail's pose and quaternion to that ... |
| `Scissortail_BitSet` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Scissortail_CheckRoom12Gate` | Probes forward type-C triggers in scenario 1, room 0x12 and latches probeActive from gWorldState.flagBanks[6] |
| `Scissortail_PitchToSlope` | Pitches rot[0] to match the floor slope ahead while walking on the ground |
| `Scissortail_ChooseTargetAction` | Chooses floor or wall attack/approach step from target range and bearing |

### [aim_target_f1.c](aim_target_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `Char_FindAimTarget`.

### [hit_shapes_f2.c](hit_shapes_f2.c)

**File 2 only.**

### [probes.c](probes.c)

### [probes_f1.c](probes_f1.c)

**File 1 only.**

### [reactions.c](reactions.c)

| Function | What it does |
|---|---|
| `Scissortail_LaunchOffWall` | Launches off its wall normal in motion 0x22, tilts downward into motion 0x23, and falls vertically onto floorY before entering action 4 |
| `Scissortail_KnockbackAndFall` | Knocked away from t->partner in motion 0x24: steps horizontally at 10 game units per frame for 9 frames, then drops straight to floorY and enters action 4 |
| `Scissortail_StepBackAndFall` | Offsets the scissortail from t->partner along D_006DE710, travels 150 game units away over its fall duration in motion 0x24, and enters action 4 on landing |
| `Scissortail_StepSurfaceTurn` | Plays surface-turn or flip motions and restores the queued step and alignment quaternion |

### [route_walk.c](route_walk.c)

| Function | What it does |
|---|---|
| `Scissortail_WalkRoute` | Walks along the scissortail's route in motion 8, steering toward the next route node or switching to step 3 on a wall when routes are absent, until its timer ... |

### [scissortail.c](scissortail.c)

| Function | What it does |
|---|---|
| `Scissortail_PlayMotionLoops` | Idles with the motion kept in act[3] for a number of loops, unless a target comes within 250 |
| `Scissortail_TurnInPlace` | Turns at a fixed rate to the side act[3] gives until the timer ends or a target comes within 250 |
| `Scissortail_HoldThenReact` | Holds the motion kept in act[3] and reacts again when the timer ends or the target is more than a quarter turn off |
| `Scissortail_TurnToTarget` | Turns on the spot (motion 0x10 or 0x11 by the side) until it nearly faces its target or the timer ends, then the step kept in act[3] |
| `Scissortail_GoIntoHiding` | Lies down with motion 0x2F, its 600 frame timer set, then goes to action 1 step 2; from piece 2 it plays motion 6 and starts over |
| `Scissortail_ComeOutOfHiding` | Comes up from 150 below its floor height with full health and motion 0x2E, then picks the base state |
| `Scissortail_LandAfterFall` | Falls with motion 0x25 (turned by 0xE39 after motions 0x23 and 0x24), then goes to action 4, step 2 when dead and step 1 otherwise |
| `Scissortail_GetUp` | Gets up with motion 0x28, its health restored if it had run out, then flinches or falls again |
| `Scissortail_FallDead` | Falls dead with motion 0x26, then goes on to step 4 or 3 of action 4 by its enemy set |
| `Scissortail_LieUntilRespawn` | Lies down with motion 0x27 until the timer ends; with a timer below 0 it lies dead until its gEnemySetTimer entry is 0xFF. Both lead to action 4 step 1 |
| `Scissortail_AppearWhenTargeted` | Waits hidden until it gets a target, then appears with motion 0x2A, tells the others and starts action 1 step 0x10 |
| `Scissortail_GetUpWhenTargeted` | Holds motion 0x2B until it gets a target, then gets up with motion 0x1A from frame 156 and reacts to a target or picks the base state |
| `Scissortail_RiseWhenTargeted` | As Scissortail_AppearWhenTargeted, from 150 below its floor height with motion 0x2D; then it reacts to a target within 250 or picks the base state |
| `Scissortail_WaitHiddenThenHold` | Waits hidden until it gets a target, then holds motion 8 for 300 frames and reacts to a target within 250 or picks the base state |
| `Scissortail_StartMotionForAction` | Starts the motion that fits the current action: 0x27 in action 4, 0x29, 0x2B or 0 in action 5, otherwise the one kept in act[3] |
| `heading_to_target_aligned` | Returns the heading from the actor to a point: in the world in alignment mode 0, or in the frame turned by the actor's alignment in mode 1 |

### [scissortail_f1.c](scissortail_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Scissortail_FadeOut` | Fades it out over a second, with sound 0x11; then starts action 5, step 6, notes 7 in its enemy set and tells the others |
| `Scissortail_Respawn` | Hides it with full health, then, once gEnemySetTimer has no entry for its set, puts it at its respawn point (number 0xBB5) and starts the step of action 5 that ... |
| `Scissortail_ChooseActionFromResponse` | Picks the next action from what it can do to its target: come closer, wait near it or attack, at random for some of the answers |
| `Scissortail_MaybeHide` | On the floor with byte 0xC38 set, one that is ours to run sometimes goes into hiding (action 1, step 13, Scissortail_GoIntoHiding): 4, 8, 20 or 80 times in ... |
| `Scissortail_PickVariant` | Picks act[3], the variant of the current action and step: at random for most, by which side its target is on for action 1 step 9, by the distance to its target ... |
| `Scissortail_CheckSideWall` | Looks for a wall a quarter turn to one side of yaw |
| `Scissortail_StartProbeStep` | When it has reached a probe point, starts action 1 at step 18 (within 100 of the point) or 17 and returns 1 |
| `apply_item_use_result` | Character o uses an item |
| `Scissortail_AlignToSurfaceAndMove` | Turns it to the surface it clings to (its normal at 0xD00, the quaternion at 0xD18) and rebuilds its matrix |

### [scissortail_chase_f1.c](scissortail_chase_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `chase_target_using_motion8_route_goal` | Starts motion 8 and turns the actor towards its route's goal (its target where the room has no route nodes) while its wait runs; picks its next response when ... |
| `chase_target_using_motion9_route_goal` | As chase_target_using_motion8_route_goal, with motion 9 and its turn and animation speeds |
| `retreat_with_motion8_opposite_target` | Starts motion 8, turns the actor away from its target while its wait runs, then picks its next response |
| `retreat_with_motion9_opposite_target` | Starts motion 9, turns the actor away from its target while its wait runs, then picks its next response |
| `Scissortail_KeepHidden` | Keeps an enemy with byte 0xC37 set hidden, outside action 1, step 13; in our own room it tries every 10 seconds, with one chance in two, to go to step 14 |
| `Scissortail_FindTarget` | Looks for a target for an enemy in our own room whose set is triggered; returns 1 when it has one |

### [scissortail_choose_action_f2.c](scissortail_choose_action_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scissortail_ChooseTargetActionF2` | Chooses the scissortail's next action and step |

### [scissortail_dispatch.c](scissortail_dispatch.c)

| Function | What it does |
|---|---|
| `Scissortail_RunMoveAction` | Updates the actor's contact, looks for a target in phases 4 to 8, shows it on its first frame, and runs the handler for its current phase |
| `Scissortail_PlayMotion7ThenIdle` | Starts motion 7, then picks the actor's base state when the animation ends, or reacts to a target |
| `Scissortail_RunAttackAction` | On the first step shows the actor at full colour, then runs the handler for its sub-action from jtbl_006DE630 |
| `Scissortail_AttackTarget` | While the actor has a target, plays attack motion 0x12 with its contact descriptor, then picks its response |
| `Scissortail_RunHurtAction` | Sets bit 0x10 of the actor's set record, on the first step shows it at full colour, then runs the reaction handler for its sub-action |
| `Scissortail_Flinch` | Plays a reaction motion (0x1C + act[3]), then picks the next action by health |
| `Scissortail_RunDownAction` | On the first step shows the actor at full colour and clears its alignment mode (0xBA3), then runs the recovery handler for its sub-action |
| `Scissortail_RunReturnAction` | Sets the actor's 0x301 flags, on the first step restores its full colour, then runs the handler for its sub-action from jtbl_006DE680 |
| `Scissortail_WaitToPounce` | Waits in motion 0x29 until the actor has a target and a surface ahead to attach to, then plays motion 0xA, tells the other consoles and moves to action 1, ... |
| `Scissortail_SetStepTimers` | Sets the timers an enemy starts its action and step with: actions 1 and 2 by step, action 4 steps 0 and 3 (-1 when dead) and action 5 step 6 by the difficulty; ... |
| `snap_actor_to_support` | Puts an actor on the surface under it: traces from its position along its support direction (100 game units sideways, 1 up or down) and, when the hit surface ... |
| `Scissortail_StartAction1Step13` | Starts action 1, step 19 without saving where it starts |
| `Scissortail_PlayMotionEvents` | Plays the sounds of the 65dcb0 actor's primary motions as their listed frames pass |

### [scissortail_drop_and_root_movement.c](scissortail_drop_and_root_movement.c)

| Function | What it does |
|---|---|
| `Identity_F32` | Returns v unchanged |
| `accumulate_aligned_root_translation` | Moves the actor by its motion's root translation, turned by its rotation (and its alignment in modes 1 and 2) and scaled |

### [scissortail_follow_surface.c](scissortail_follow_surface.c)

| Function | What it does |
|---|---|
| `start_surface_turn` | Remembers what the scissortail was doing and starts turning onto another surface, at the given piece |
| `Scissortail_FollowSurfaceEdge` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Scissortail_TurnOntoWallAhead` | Turns the scissortail onto the wall it walks into: straight up it, or by an eighth to one side first when it meets the wall at a slant and that side has room |

### [scissortail_init_hit_and_walls.c](scissortail_init_hit_and_walls.c)

| Function | What it does |
|---|---|
| `Scissortail_Init` | Action 0: sets a scissortail up |
| `Scissortail_TakeHit` | Answers a hit on a scissortail |
| `Scissortail_StepOntoWall` | Lets a moving scissortail climb onto a wall it is about to run into |
| `Scissortail_PickStepVariantF2` | Picks the variant (act[3]) of the action and step the scissortail is starting |
| `Scissortail_CannotStepSideways` | Tests whether the scissortail cannot step sideways along the surface it clings to, and if so turns it away |

### [scissortail_leap_and_grab.c](scissortail_leap_and_grab.c)

| Function | What it does |
|---|---|
| `Scissortail_LeapDownAttack` | Attack, step 2: the scissortail leaps down from a wall or ceiling |
| `Scissortail_GrabTarget` | Attack, step 3: the scissortail clings to a character it caught |

### [scissortail_reactions.c](scissortail_reactions.c)

| Function | What it does |
|---|---|
| `Scissortail_WaitFacingTarget` | Plays motion 3 plus its last action byte until its wait ends or the target is more than a quarter turn off its heading, then picks a new response to the target |
| `Scissortail_RecoilThenRecover` | Plays motion 0x20 to its end, then recovers by the health left |
| `Scissortail_RecoilThenFall` | Plays motion 0x21 to its end, then starts action 4, step 0 |
| `Scissortail_WakeUp` | Plays motion 8 for three seconds with full health restored, then picks the next action by whether a target is near |
| `Scissortail_ChooseAfterReaction` | After a reaction: a dead actor starts action 4, step 2, one in step 1 goes back to action 1, step 0, any other may flinch |

### [scissortail_sent_pose_f1.c](scissortail_sent_pose_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Scissortail_CanGlideToSentPose` | Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0 to 11), and neither its 0xBA3 nor its 0xCCB is set, ... |
| `Scissortail_GlideToSentPose` | Glides an enemy to the pose another player sent over 20 frames, walking with motion 8 (9 when it is more than 200 away), then takes over the action and timers ... |

### [scissortail_set_action.c](scissortail_set_action.c)

| Function | What it does |
|---|---|
| `Scissortail_SetAction` | Starts action act at step step, keeping the old pair in unkBE8, with that step's timers, and tells the others (unkC36 7) |
| `Scissortail_BuildMatrixAndMove` | Builds the actor's matrix from its rotation (and posture quaternion), adds the local push turned by that matrix plus the world push to its position, then ... |
| `Mot_ChangeBlend` | The frames to blend into motion over, from the motion being left (blend when none applies) |
| `Scissortail_StartMotion` | Starts motion with the blend and start frame that suit the change; the same motion just runs on |
| `Scissortail_PlayMotion6` | Pieces 10 and 11: motion 6 to its end, then back to piece 0 |
| `Scissortail_ReactToTarget` | Picks what to do about its target |
| `Scissortail_StartIdle` | Idles: action 1 at step 0 or, when it was already idling, at random step 0, 1, 3 or (mostly) 2; coming from a run (step 5) it starts at piece 10 |
| `Scissortail_StartJumpOrFall` | Starts a jump or fall: from its upward speed v (0xAC), the height h to fall and the gravity step, works out how many frames it takes (unkE) |
| `Scissortail_StartMotion8Or9` | Starts motion 8 (k 2, 6, 10 or 0x10), 9 (k 7 or 0xB) or 0 from its beginning |

### [scissortail_snap_to_surface_f1.c](scissortail_snap_to_surface_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Scissortail_SnapToSurfaceAndPlayMotion8` | Moves it onto the surface found next to it, plays motion 8 for two seconds and then goes for a target or idles |

### [scissortail_update.c](scissortail_update.c)

| Function | What it does |
|---|---|
| `Scissortail_Update` | The scissortail's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of its current action, moves it and keeps it ... |
| `Scissortail_TakeHit` | The scissortail takes a hit: the damage, what it lets go of, and the action it goes to by what it was doing |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [wall_probe.c](wall_probe.c)

| Function | What it does |
|---|---|
| `Scissortail_ProbeNearestWall` | Probes four cardinal segments around the scissortail, writes the nearest wall normal and hit point when requested, and returns the signed heading delta toward ... |

Made by `tools/signs.py`.
