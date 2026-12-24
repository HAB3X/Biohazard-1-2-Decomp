# Tentacle tip

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **tentacle tip**

**This folder:** Severed tentacle tip (type 55).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `TentacleTip_SeekItem` | Crawls in motion 2 toward the nearest room item, updating its target item if a closer one appears, and enters step 8 once within 20 units (or falls back to ... |
| `TentacleTip_CheckPoolFloor` | In scenario 0x1C, rooms 0x1D and 0x21, keeps the tentacle tip riding 3 units below a kind 0x81 water surface without a shadow, or restores its floor height and ... |
| `TentacleTip_FallDead` | Launches the killed tentacle tip along +x in motion 0xC until it hits the floor, plays splash effects and sound 0xC in motion 0xD, and enters action 4, step 3 ... |
| `TentacleTip_ClimbOutAndDrop` | Plays climb-out motion 0xE, drops in motion 0xF to the floor, lands in motion 0x10, clears its set's respawn byte, and enters a random idle step of action 1 |
| `TentacleTip_DropFromCeiling` | Plays ceiling-entry motion 6 until frame 50, drops to the floor if still above it, finishes motion 6, and enters action 1, step 0 |
| `TentacleTip_LeapToItem` | Turns toward its resource goal in motion 5, leaps in motion 6, and re-enters action 1, step 7 |
| `TentacleTip_FollowAttachNode` | Positions and orients the tentacle tip at its claimed gTentacleAttachNodes bone or limb bone pair |

### [attach_nodes.c](attach_nodes.c)

### [init_f1.c](init_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `TentacleTip_F32Val` | Identity helper that keeps t->pos[1] and t->pos[2] as the left add.s operand like g_mutant_f1.c |
| `TentacleTip_Init` | Sets up the tentacle tip's matrix, collision spheres, scale, visibility, and starting action (hidden in action 5 or active in action 1) |
| `TentacleTip_ApplyRootMotion` | Rotates and scales the current animation frame's root displacement for attacks, climbs, or normal movement and adds it to t->pos |

### [shared_actions.c](shared_actions.c)

| Function | What it does |
|---|---|
| `TentacleTip_LeapAtTarget` | Plays windup motion 5, launches in motion 6, claims an attachment node on contact, and lands |
| `TentacleTip_ClingAndBite` | Clings to the target node across 6 sub-steps, dealing periodic bite hits until released |
| `TentacleTip_RecoilAndDie` | Launches away from t->partner in motion 0xC, falls to the floor, and finishes dying in motion 0xD |
| `TentacleTip_PickNearestPlayer` | Makes the nearest visible player in its room with status 2 its target and returns 1, or 0 when there is none |
| `TentacleTip_DropAndEnterRoom` | Restores full health, drops into the room in motion 0xF, lands in motion 0x10, clears its set's respawn byte, and enters a random idle step of action 1 |
| `TentacleTip_PickAttachNode` | Picks the nearest unoccupied gTentacleAttachNodes attachment node on t->target and claims it |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [tentacle_tip.c](tentacle_tip.c)

| Function | What it does |
|---|---|
| `TentacleTip_RunMoveAction` | Action 1: keeps track of the players, looks for a target in steps 3 to 6, makes sure it is visible at full size when a step starts, runs the function of its ... |
| `TentacleTip_WaitStep` | Stays in motion 0 until its wait runs out, then picks what to do about its target |
| `TentacleTip_RunAttackAction` | Action 2, the attack: makes sure it is visible at full size when a step starts and runs the function of its current step |
| `dispatch_variant_f_terminal_action_four` | Action 4, dying: as action 2, with byte 0x32 set to 0xFF |
| `dispatch_variant_f_persistent_hidden` | Action 5, hidden or coming back: as action 2, with byte 0x32 at 0xFF and flag 0x100 set, and without making itself visible |
| `TentacleTip_WaitHiddenForTarget` | Stays hidden until its target is within 200, then starts action 5, step 7 and tells the others |
| `TentacleTip_Hide` | Hides it and sets the flags that take it out of play |
| `TentacleTip_PickStepVariant` | Picks act[3], the variant of the step: at random for action 1 step 2, or bytes 0xD0C and 0xD0D packed into one for action 2 step 1 |
| `TentacleTip_SetStepTimers` | Sets how long the step it is starting waits: at random for actions 1 and 2, by the difficulty for action 5 step 8; then picks the step's variant |

### [tentacle_tip_f1.c](tentacle_tip_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `TentacleTip_WaitForItem` | Stays in motion 0, visible, until its enemy set may start (byte 0x2E) |
| `TentacleTip_HeadForItem` | Heads its route at the pickup of act[3] and stays in motion 0 (sound 9 at frame 14) until another pickup, or none, is the nearest one |
| `TentacleTip_Update` | The tentacle tip's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of its current action, moves it and tells ... |
| `TentacleTip_Respawn` | Hides it with full health and, after a wait, puts it at its respawn point (number 0xBB5), or 400 above the floor when the room has none, and starts action 5, ... |
| `TentacleTip_FadeOut` | Fades it out over a second, getting flatter as it goes, then starts action 5, step 8 |
| `TentacleTip_HandleHit` | Answers a hit: takes the damage it was dealt and, when that kills the tip, marks its enemy set as dead, starts the step of action 4 that suits how it was hit ... |

### [tentacle_tip_check_saved_pose_f2.c](tentacle_tip_check_saved_pose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TentacleTip_CheckSavedPose` | Can the tentacle tip slide to the place another player's machine sent for it? What the player sees: online, a tentacle that has drifted from where the other ... |

### [tentacle_tip_choose_action.c](tentacle_tip_choose_action.c)

| Function | What it does |
|---|---|
| `Variant_KeepOrPickMotion` | Starts motion from frame start, blending by 10 in action 1; the same motion just runs on |
| `TentacleTip_ChooseAction` | Picks what to do about its target |
| `TentacleTip_StartActionSavingOld` | Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36 1) |
| `Enemy_StartRandomAction1Step` | Idles: starts action 1 at a random step, 0 to 2 |
| `TentacleTip_StartJumpOrFall` | Starts a jump or fall: from its upward speed v (0xD04), the height h to fall and the gravity step, works out how many frames it takes (unkE) |
| `TentacleTip_PickTarget` | Looks for a target: one it knows well enough (250), and then the nearest player in danger, who comes first |
| `TentacleTip_StartBaseMotion` | Starts motion 0xB from frame 50 (in action 4, dead), or motion 0 from its beginning |

### [tentacle_tip_glide_and_die_f2.c](tentacle_tip_glide_and_die_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TentacleTip_GlideToSentPose` | Glides the tentacle tip over 20 frames to the place and heading another player sent, then puts it back in the action it had saved |
| `TentacleTip_DieMotionA` | The tentacle tip's death: plays motion 0xA with its linked effects and a sound, drops its target and health, and goes to action 4, step 3 when the motion ends |
| `TentacleTip_DieMotionB` | The tentacle tip's death: plays motion 0xB with its linked effects and a sound, drops its target and health, and goes to action 4, step 3 when the motion ends |

### [tentacle_tip_hide_and_glide_f1.c](tentacle_tip_hide_and_glide_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `TentacleTip_HideInScenario1C` | In scenario 0x1C, room 0x21, at stage 6 of the timer, hides the enemy (action 5 step 0xA) and tells the others |
| `TentacleTip_GlideToSentPose` | Glides an enemy to the pose another player sent over 20 frames, walking with motion 1 (2 when it is more than 200 away), then takes over the action and timers ... |

### [tentacle_tip_motions.c](tentacle_tip_motions.c)

| Function | What it does |
|---|---|
| `TentacleTip_IdleLoops` | Plays motion 0, counts waits at each animation loop, then picks a random state or reacts to a target |
| `TentacleTip_IdleTimed` | Plays motion 1, counts down the actor's wait, then picks a random state or reacts to a target |
| `TentacleTip_DieA` | Starts motion 0xA with linked effects and a sound, then sends the actor to action 4 when the animation ends |
| `TentacleTip_DieB` | Starts motion 0xB with linked effects and a sound, then sends the actor to action 4 when the animation ends |
| `TentacleTip_HideUntilOurs` | Hides the actor until its room's owner is this player and its record is active, then sends the actor to action 5 |
| `TentacleTip_HideThenDrop` | Hides the actor until its room's owner is this player and its record is active, then sends the actor to action 5, substate 3 |
| `TentacleTip_LookForItem` | While the actor is in an early substate, looks for the nearest pickup and, when one is found, sends the actor to fetch it |

### [tentacle_tip_respawn_f2.c](tentacle_tip_respawn_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TentacleTip_RespawnF2` | Hides it with full health and, after a wait, puts it at its respawn point (number 0xBB5), or 400 above the floor when the room has none, and starts action 5, ... |

### [tentacle_tip_turn_wait.c](tentacle_tip_turn_wait.c)

| Function | What it does |
|---|---|
| `TentacleTip_TurnInPlace` | A variant F actor turning on the spot: it starts the left or right turn motion (by act[3]) and turns 364 (2 degrees) per 60th of a second until its wait runs ... |

### [tentacle_tip_turns.c](tentacle_tip_turns.c)

| Function | What it does |
|---|---|
| `TentacleTip_WalkToTarget` | Variant F walking (motion 1) towards its target; picks the next action when the timer ends or the target is within 100 |
| `TentacleTip_WalkToTargetB` | As TentacleTip_WalkToTarget, with motion 2 and its speed |
| `TentacleTip_TurnToTarget` | Variant F turning on the spot (motion 3 or 4 by the side) until it nearly faces its target or the timer ends, then the action step kept in act[3] |

### [tentacle_tip_wait_step_f2.c](tentacle_tip_wait_step_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TentacleTip_WaitStep` | Starts motion 0, counts down the tentacle tip's wait and then chooses its next action or turn toward its target |

Made by `tools/signs.py`.
