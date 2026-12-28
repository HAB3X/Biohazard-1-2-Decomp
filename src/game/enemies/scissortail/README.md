# Scissortail

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **scissortail**

**This folder:** The scissortail (enemy type 36): walking its route, turning away, closing in, and dropping from the ceiling.

## How it works

- **In the game:** the scissortail patrols a route, turns away, closes in, leaps down at its target from a wall or ceiling, and clings to a character it has caught.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. `scissortail_init_hit_and_walls.c` sets it up, takes hits and tests a step sideways along a wall.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Scissortail_TurnAway` | Action 1 (moving about), step 9: the scissortail turns its back on its target |
| `Scissortail_GoToProbePoint` | Action 1 (moving about), steps 17 and 18, in the Outbreak scenario's room 0x12: the scissortail crawls (its walking motion, 8) to one of the room's four set ... |
| `Scissortail_DropInOnTarget` | Action 5 (coming back), step 4: the scissortail waits unseen until it finds a target (Scissortail_FindTarget; only the console that runs the room picks one) |
| `Scissortail_LeapInAndLand` | Action 5 (coming back), step 7: a scissortail that died leaps back in at its respawn point |
| `Scissortail_ClingToWall` | In action 5 step 0 (Scissortail_WaitToPounce), looks straight ahead (as far as D_006DE7A0 reaches, times its size) for a wall it may climb (the surface's marks ... |
| `Scissortail_BitSet` | Answers whether yes/no mark number `bit` (0 to 31) of a number holding 32 of them (word) is set |
| `Scissortail_CheckRoom12Gate` | In the Outbreak scenario (1), room 0x12: watches whether the scissortail has reached one of the room's two gate zones |
| `Scissortail_PitchToSlope` | Tilts the scissortail nose up or nose down (its pitch, rot[0]) to match the slope of the floor just ahead, so it crawls flat on stairs and ramps |
| `Scissortail_ChooseTargetAction` | Picks the scissortail's attack or approach, by where it is and where its target is |

### [aim_target_f1.c](aim_target_f1.c)

**File 1 only.**

### [char_find_aim_target_f1.c](char_find_aim_target_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_FindAimTarget` | Picks the enemy a character aims at when it raises its weapon (Char_PickAimTarget calls it), and returns it (0: none) |

### [hit_shapes_f2.c](hit_shapes_f2.c)

**File 2 only.**

### [probes.c](probes.c)

### [probes_f1.c](probes_f1.c)

**File 1 only.**

### [reactions.c](reactions.c)

| Function | What it does |
|---|---|
| `Scissortail_LaunchOffWall` | Action 3 (hurt), step 3: a hit shoots the scissortail off its wall |
| `Scissortail_KnockbackAndFall` | Action 3 (hurt), step 4: the scissortail is knocked back off its feet |
| `Scissortail_StepBackAndFall` | Action 3 (hurt), step 5: the scissortail is thrown back and falls |
| `Scissortail_StepSurfaceTurn` | Action 1 (moving about), step 15: the scissortail crawls from one surface onto another without stopping (from the floor onto a wall, or round a wall's edge) |

### [route_walk.c](route_walk.c)

| Function | What it does |
|---|---|
| `Scissortail_WalkRoute` | Action 1 (moving about), step 2: one of the scissortail's idle steps |

### [scissortail.c](scissortail.c)

| Function | What it does |
|---|---|
| `Scissortail_PlayMotionLoops` | One of the scissortail's idle steps: you see it stand and play an idle animation (the motion number the step was started with, kept in act[3]: its variant), ... |
| `Scissortail_TurnInPlace` | One of the scissortail's idle steps: you see it turn on the spot (act[3], the step's variant, set: motion 0x11 and one way; else motion 0x10 and the other way) ... |
| `Scissortail_HoldThenReact` | The scissortail holds still facing its target, playing the motion kept in act[3] (the step's variant) |
| `Scissortail_TurnToTarget` | The scissortail turns on the spot toward its target (motion 0x10 to one side, 0x11 to the other), at most 0xB6 a 60th of a second (about 1 degree), times ... |
| `Scissortail_GoIntoHiding` | The scissortail goes into hiding: you see it sink out of sight (motion 0x2F) and nothing can hit it |
| `Scissortail_ComeOutOfHiding` | The scissortail comes out of hiding: you see it rise (motion 0x2E) from 150 game units below the height of its floor, with its health full again |
| `Scissortail_LandAfterFall` | The scissortail hits the ground after a fall: you see it land (motion 0x25) |
| `Scissortail_GetUp` | The scissortail gets back up (motion 0x28): its health is made full again if it had run out, its knock-down count goes back to 0, its enemy set's get-up timer ... |
| `Scissortail_FallDead` | The scissortail falls dead: you see it collapse (motion 0x26); nothing can hit or aim at it |
| `Scissortail_LieUntilRespawn` | The scissortail lies on the ground (motion 0x27), forgetting its targets; nothing can hit or aim at it |
| `Scissortail_AppearWhenTargeted` | Action 5 (coming back), step 1: the scissortail waits unseen until it finds a target (Scissortail_FindTarget) |
| `Scissortail_GetUpWhenTargeted` | Action 5 (coming back), step 2: the scissortail lies in wait (motion 0x2B) until it finds a target, then gets up (motion 0x1A, from its animation frame 156: ... |
| `Scissortail_RiseWhenTargeted` | Action 5 (coming back), step 3: the scissortail waits unseen until it finds a target, then you see it rise (motion 0x2D) from 150 game units below its floor's ... |
| `Scissortail_WaitHiddenThenHold` | Action 5 (coming back), step 5: the scissortail waits unseen until it finds a target, then you see it appear and crawl (its walking motion, 8) for 300 60ths of ... |
| `Scissortail_StartMotionForAction` | Starts the first animation of a scissortail the room has just placed, so you see it in the right pose: lying (0x27) when it starts down (action 4); waiting to ... |
| `heading_to_target_aligned` | Returns the direction (0x10000 a full turn) from the scissortail to a point, so it can turn toward a target or a point it walks to |

### [scissortail_f1.c](scissortail_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Scissortail_FadeOut` | Action 4 (down), step 4: a dead scissortail that comes back later fades away |
| `Scissortail_Respawn` | Action 5 (coming back), step 6: a scissortail that died waits to come back |
| `Scissortail_ChooseActionFromResponse` | Picks the next action from what it can do to its target |
| `Scissortail_MaybeHide` | On the floor with its byte at 0xC38 set (the enemy's pickup member; for the scissortail what sets it is not known yet), one that this console runs (the room's ... |
| `Scissortail_PickVariant` | Picks act[3], the variant of the current action and step: which of the step's animations it plays (a different idle, turn, attack or flinch) |
| `Scissortail_SteerOffSurface` | Turns the scissortail square to the edge it is about to cross, by at most its turn speed, so that it steps straight onto the next surface |
| `Scissortail_CheckSideWall` | Looks for a wall a quarter turn (90 degrees) to one side of the direction given (yaw: a heading, 0x10000 a full turn), as far as D_006DE7B0 reaches (times its ... |
| `Scissortail_StartProbeStep` | In the Outbreak scenario's room 0x12, when it has a probe point (a set point of the room it walks to: D_006DE6C0; unkD2F set, unkD2E its number), starts action ... |
| `apply_item_use_result` | Character o uses an item (this file holds it though it is about characters, not the scissortail) |
| `Scissortail_AlignToSurfaceAndMove` | Lines the scissortail up with the wall or floor it clings to, so you see it flat on the surface, and places it for drawing |

### [scissortail_chase_f1.c](scissortail_chase_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `chase_target_using_motion8_route_goal` | Action 1 (moving about), step 6: the scissortail walks after its target |
| `chase_target_using_motion9_route_goal` | Action 1 (moving about), step 7: the scissortail runs after its target |
| `retreat_with_motion8_opposite_target` | Action 1 (moving about), step 10: the scissortail walks away from its target |
| `retreat_with_motion9_opposite_target` | Action 1 (moving about), step 11: the scissortail runs away from its target: as step 10 (retreat_with_motion8_opposite_target), in its running motion (9), with ... |
| `Scissortail_KeepHidden` | Keeps a hiding scissortail hidden: Scissortail_Update runs it every frame |
| `Scissortail_FindTarget` | Looks for a target, for its waiting and coming-back steps |

### [scissortail_choose_action_f2.c](scissortail_choose_action_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scissortail_ChooseTargetActionF2` | Chooses the scissortail's next action and step |

### [scissortail_dispatch.c](scissortail_dispatch.c)

| Function | What it does |
|---|---|
| `Scissortail_RunMoveAction` | Action 1 (moving about): runs every frame the scissortail is not attacking, hurt, down or coming back, and runs its step (act[1]) from its table of move steps ... |
| `Scissortail_PlayMotion7ThenIdle` | One of the scissortail's idle steps: you see it play its motion 7 once, then it starts another idle step; someone with at least 250 interest makes it react to ... |
| `Scissortail_RunAttackAction` | Action 2 (attacking): runs every frame the scissortail attacks, and runs its attack step (act[1]) from its table of attack steps (jtbl_006DE630, ... |
| `Scissortail_AttackTarget` | Action 2 (attacking), step 0: the scissortail slashes at its target |
| `Scissortail_RunHurtAction` | Action 3 (hurt): runs every frame after a hit, and runs its hurt step (act[1]) from its table of hurt steps (jtbl_006DE640) |
| `Scissortail_Flinch` | Action 3 (hurt), step 0: after a light hit |
| `Scissortail_RunDownAction` | Action 4 (down): runs every frame the scissortail is down, and runs its down step (act[1]) from its table of down steps (jtbl_006DE660) |
| `Scissortail_RunReturnAction` | Action 5 (coming back): runs every frame while the scissortail waits out of sight or comes back into play, and runs its step (act[1]) from its table of ... |
| `Scissortail_WaitToPounce` | Action 5 (coming back), step 0: the scissortail waits to pounce (motion 0x29) until it has a target and a wall ahead to cling to (Scissortail_ClingToWall) |
| `Scissortail_SetStepTimers` | Sets the timers an enemy starts its action and step with, then picks the step's variant (act[3]: which of its animations it uses) |
| `snap_actor_to_support` | Keeps the scissortail stuck to the surface it crawls on, so you see it hug the wall or floor |
| `Scissortail_StartAction1Step13` | Starts action 1, step 19 (0x13): the glide online to the place another player's console sent (Scissortail_GlideToSentPose), without saving where it starts |
| `Scissortail_PlayMotionEvents` | Plays the scissortail's sounds as its animations pass set frames, so you hear its steps, claws and cries in time with what it does |

### [scissortail_drop_and_root_movement.c](scissortail_drop_and_root_movement.c)

| Function | What it does |
|---|---|
| `Identity_F32` | Returns v unchanged |
| `accumulate_aligned_root_translation` | Moves the scissortail by the distance its animation moves it this frame (its root movement, unk4E4: each motion carries its own movement, as a crawl carries ... |

### [scissortail_follow_surface.c](scissortail_follow_surface.c)

| Function | What it does |
|---|---|
| `start_surface_turn` | Remembers what the scissortail was doing and starts turning onto another surface, at the given piece of its surface-turn step (Scissortail_StepSurfaceTurn) |
| `Scissortail_FollowSurfaceEdge` | Follows the wall the scissortail clings to round a corner, or goes back to the last place that held it, so you see it crawl over walls and round their edges ... |
| `Scissortail_TurnOntoWallAhead` | Turns the scissortail onto the wall it walks into: straight up it, or by an eighth to one side first when it meets the wall at a slant and that side has room |

### [scissortail_init_f2.c](scissortail_init_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scissortail_InitF2` | Sets it up: its size by its kind, the wall it hangs on, its health, and its first action by its set |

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
| `Scissortail_StepLeap` | Attack, step 1: the scissortail leaps along the floor at its target |
| `Scissortail_LeapDownAttack` | Attack, step 2: the scissortail leaps down from a wall or ceiling |
| `Scissortail_GrabTarget` | Attack, step 3: the scissortail clings to a character it caught |

### [scissortail_reactions.c](scissortail_reactions.c)

| Function | What it does |
|---|---|
| `Scissortail_WaitFacingTarget` | Action 1 (moving about), step 5: the scissortail holds still facing its target, ready to strike |
| `Scissortail_RecoilThenRecover` | Action 3 (hurt), step 1: after a middling hit |
| `Scissortail_RecoilThenFall` | Action 3 (hurt), step 2: after a hard hit |
| `Scissortail_WakeUp` | Action 5 (coming back), step 8: a scissortail that died wakes up at its respawn point |
| `Scissortail_ChooseAfterReaction` | Sends the scissortail on when a flinch or recoil ends (Scissortail_Flinch, Scissortail_RecoilThenRecover): with no health it falls dead (action 4, step 2); ... |

### [scissortail_sent_pose_f1.c](scissortail_sent_pose_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Scissortail_CanGlideToSentPose` | Online: whether the scissortail can glide to the place and heading another player's console sent for it, so it looks the same on every screen |
| `Scissortail_GlideToSentPose` | Action 1 (moving about), step 19: online, the scissortail glides to the place and heading another player's console sent, so it looks the same on every screen |

### [scissortail_set_action.c](scissortail_set_action.c)

| Function | What it does |
|---|---|
| `Scissortail_SetAction` | Starts action act at step step from its first piece, keeping the old action and step in prevAct (at 0xBE8), with that step's timers (File 2 sets them with its ... |
| `Scissortail_BuildMatrixAndMove` | Places and turns the scissortail for drawing each frame, so you see it where it is, turned the right way and flat on its wall |
| `Mot_ChangeBlend` | How many frames to mix the old animation into the new one (blend), so the change looks smooth; Scissortail_StartMotion asks it |
| `Scissortail_StartMotion` | Starts one of the scissortail's animations (motion), mixed in over the frames Mot_ChangeBlend gives; an animation already playing just moves on a frame |
| `Scissortail_PlayMotion6` | Pieces 10 and 11 of its moving-about steps: you see the scissortail get ready (motion 6, played to its end); then the step starts at piece 0 |
| `Scissortail_ReactToTarget` | Picks what to do about its target; its steps call it when they end or someone comes near |
| `Scissortail_StartIdle` | Starts one of the scissortail's idle steps (action 1): step 0 or, when it was already idling (steps 0 to 3), at random out of 16: step 0 once, step 1 once, ... |
| `Scissortail_StartJumpOrFall` | Starts a jump or fall: it keeps its upward speed v (forward[1], at 0xAC) and the pull of gravity for one frame (unkD0: gFrameStep game units a frame), and ... |
| `Scissortail_StartMotion8Or9` | After a surface turn (Scissortail_StepSurfaceTurn), starts again the animation of the step it was in (k, an action 1 step): its walking motion (8) for the ... |

### [scissortail_snap_to_surface_f1.c](scissortail_snap_to_surface_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Scissortail_SnapToSurfaceAndPlayMotion8` | Action 1 (moving about), step 16: right after it appears (Scissortail_AppearWhenTargeted), the scissortail grabs onto the nearest wall beside it ... |

### [scissortail_update.c](scissortail_update.c)

| Function | What it does |
|---|---|
| `Scissortail_Update` | The scissortail's frame: runs once a frame for each scissortail in the room |
| `Scissortail_TakeHit` | The scissortail takes a hit: the damage, what it lets go of, and the action it goes to by what it was doing |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [wall_probe.c](wall_probe.c)

| Function | What it does |
|---|---|
| `Scissortail_ProbeNearestWall` | Looks for the nearest wall the scissortail may climb, when it is set up on a wall (Scissortail_Init) or grabs one as it appears ... |

Made by `tools/signs.py`.
