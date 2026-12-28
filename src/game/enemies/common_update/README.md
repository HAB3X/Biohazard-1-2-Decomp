# Common update

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **common update**

**This folder:** What runs for every enemy: turning, timers, and which player's console runs an enemy online.

## How it works

- **In the game:** turning on whoever hit it, holding on to a target, being knocked down after enough hits, and, online, which player's console runs each enemy.
- **How:** an enemy's knock-down counter builds up with hits and knocks it down at 1000 (see [FORMATS.md](../../../../docs/FORMATS.md)). Online, one machine runs each enemy and sends the others messages with its place and state; File 2's messages 18, 29, 61, 68, 71, 74, 87 and 88 carry where an enemy is (`enemy_place_messages_f2.c`).
- **Also here:** taking damage, walking a route or straight at a target, and the grabbed character's side of twelve kinds of grab (File 1, `paired_grabs_f1.c`).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [char_step_paired_grab_f1.c](char_step_paired_grab_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_HeldFacingEnemy` | Being held (action 5), step 2: the character stands turned to the enemy that holds it |

### [common_update.c](common_update.c)

| Function | What it does |
|---|---|
| `Enemy_SwitchTargetToAttacker` | Makes an enemy turn on whoever just hit it, with a chance of the given number in 32 |
| `Actor_TurnTowardPoint` | Turns an actor toward a point by at most the given step this frame |
| `Enemy_CopyPoseAndAdvanceStep` | Moves one enemy onto another's place and angles and starts its next step; the place is also written to its enemy set |
| `set_shared_control_byte` | Stores one value in a shared table of 80 one-byte values; its only caller is room script command 0x102 (Script_SetSharedControlByte) |
| `EnemySet_StartRandomTimer` | Sets an enemy set's wait timer to one of eight values, picked at random from the row for the difficulty and the enemy type (gSetTimerByDifficulty) |
| `Actor_MoveByMotionStep` | Moves an actor by the distance its animation moves it this frame, turned the way it faces and stretched by its width and depth, times its speed factor |
| `Enemy_HoldTargetForRandomFrames` | Makes the enemy hold on to its target (sets its "holding on" mark) and answers for how many frames: a number of seconds picked at random from a table of four ... |
| `Enemy_FindFirstPlayerInPlay` | Answers the first of the enemy's four listed players who is in play, or 0 when none is |
| `Enemy_IsSetInOtherRoom` | Answers 1 when the enemy's set belongs to another room than the one loaded now, else 0 |
| `Enemy_AddKnockDown` | Adds a hit to the enemy's knock-down counter; Enemy_DecayKnockDown counts it down again |
| `Enemy_DecayKnockDown` | Counts the knock-down counter down by one every other frame, to 0, so an enemy gets over the hits it took |
| `Enemy_UnpackInterestRows` | Sets the enemy's interest in each player and NPC from four numbers another machine sent |
| `Enemy_CanActOnMessageClass` | Answers whether an enemy may act on a message from another player's machine (1 yes, 0 no) |
| `Enemy_CanSlideToSavedPose` | Answers whether this enemy can slide to the pose another machine sent, by asking its type's own check (gEnemyPoseChecks) |
| `Enemy_StartSlideToSavedPose` | Starts the slide to a sent pose, with its type's own function (gEnemySlideStarts) |
| `Enemy_ZeroHandlerA` | Answers 0: the entry in the per-type table of pose checks (gEnemyPoseChecks) for types that do not slide |
| `Enemy_EmptyHandlerA` | Does nothing: the entry in the per-type table of slide starts (gEnemySlideStarts) for types that do not slide |
| `Enemy_EmptyHandlerB` | Does nothing: the entry in the per-type table of door actions (gEnemyDoorActions) for types that have none |
| `Enemy_RunDoorAction` | Starts the enemy's door action with its type's own function (gEnemyDoorActions) |
| `Enemy_ZeroHandlerB` | Answers 0: the entry in the per-type table of hit reactions (gEnemyHitReactions) for types that have none here |
| `Enemy_DispatchHitReaction` | Runs the enemy's hit reaction with its type's own function (gEnemyHitReactions) and passes on its answer |
| `Enemy_EmptyHandlerC` | Does nothing: the entry in the per-type table of scripted-death actions (gEnemyFlagActions) for types other than zombies |
| `Enemy_RunFlagAction` | Passes a number it was sent to the enemy's type's own function (gEnemyFlagActions) |
| `Enemy_IsInterestedInPlayerTarget` | Answers 1 when the enemy's target is a player and its interest in them has reached 4000 (a zombie) or 250 (any other type), else 0 |
| `Actor_RunActionFive` | Action 5 of a player character or NPC, being held by an enemy (a zombie's or a dog's grab, a bite): runs the step it is in, from the table of held steps (one ... |

### [common_update_f2.c](common_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_FollowPendingTargetF2` | When its set carries the "follow" mark (this clears it), makes an enemy go after the player or NPC whose number it keeps as its target number |
| `Enemy_HasActionTwoFlag` | Tells whether an enemy is still holding someone in its grip: it is attacking (action 2) and its "holding" mark is on (the Neptune shark keeps its own byte for ... |
| `Enemy_CopyPoseAndAdvanceStep` | Starts the next step of one enemy with the position and angles of another, and writes the position to its enemy set |
| `Enemy_FindFirstPlayerInPlay` | Returns the first of the four players listed for the enemy that is in play and neither dead nor fading out, or 0 |
| `Enemy_SetFullColour` | Sets the enemy's colour to full white at full opacity, so it is drawn as normal again |
| `Enemy_CountKillForPlayer` | Counts a kill for a player: adds one, up to 100, to that player's kill count |
| `Enemy_ClearHiddenStep` | Brings a hidden enemy out: clears its hidden step (the step it waited in) and its set's, and tells the other players |
| `move_actor_by_rotated_offset` | Moves an actor by a short distance it is given, turned to point at a place, unless it is already within the given range of that place (in game units) |
| `Actor_TriggerOnMotionFrame` | Once the actor's animation passes the given frame, starts a camera move with the value 1, 2, 4 or 8 (2 to the power of `bit`) |
| `Actor_RunActionFiveF2` | Action 5 of a player character or NPC, being held by an enemy (a zombie's or a dog's grab, a bite): runs the step it is in, from the table of held steps (one ... |
| `Char_ReturnToStanding` | Puts a character back to standing (action 1, the standing animation) and tells the other players |
| `Enemy_WriteKillCreditMsg4` | Message 4, write: puts the player who killed the enemy into the message |
| `Enemy_ApplyHealthMsg8` | Message 8, apply: gives an enemy set the health the message carries and, if its enemy is here, the enemy too; that also switches off the set's wait timer |
| `Enemy_WriteSetTimerMsg9` | Message 9, write: puts the set's wait timer and one of the enemy's values (not known yet) into the message, and keeps that value in the set too |
| `Enemy_ApplySetTimerMsg9` | Message 9, apply: sets the set's wait timer to the sender's plus one (at most 254; 255 is off) and takes the other value in the message (not known yet) |
| `Enemy_WriteAllFieldsMsg` | Writes the enemy's whole state: its position, heading, posture and health go to its set; its action and step, two more values (not known yet), heading, health, ... |
| `Enemy_ApplyPlaceXMsg20` | Message 20, apply: moves a set's enemy to the x position in the message and starts step 3 of its attack (action 2) |
| `Enemy_WriteMoveStepMsg28` | Message 28, write: puts the enemy's position and heading in its set, and its step of moving about (action 1), its timer and one more value (not known yet) in ... |
| `Enemy_ApplyMoveStepMsg28` | Message 28, apply: puts a set's enemy in the step of moving about (action 1) that the message names, with its timer and the other value Message 28 carries |
| `Enemy_ApplyHurtStartMsg29` | Message 29, apply: starts a set's enemy being hurt (action 3) with the position, heading, health and hit details of the message |
| `Enemy_ApplyGoalMsg30` | Message 30, apply: gives a set the place in the message (a packed position) and its hidden step |
| `func_006EB720` | Writes the enemy's whole state for the other players' machines, as Enemy_WriteAllFieldsMsg does, with three differences: the set gets one of the enemy's values ... |
| `func_006EB9E0` | Writes the enemy's whole state for the other players' machines, the same as func_006EB720 except that the message leaves out the last of the set's values |
| `Enemy_WritePlaceByteFullMsg40` | Message 40, write: puts the enemy's position, heading and posture in its set, then writes the message with Enemy_WriteInterestStepMsg43 (still machine code: it ... |
| `Enemy_WritePlaceByteFullMsg41` | Message 41, write: the same as message 40, but the message is written by Enemy_WriteInterestStepMsg44 (still machine code; it too writes a packed position and ... |
| `Enemy_WritePlaceFullMsg42` | Message 42, write: puts the enemy's position and heading in its set, then writes the message with Enemy_WriteHitMsg (still machine code: it writes a packed ... |
| `Enemy_WritePlaceFullMsg46` | Message 46, write: puts the enemy's position and heading in its set, then writes the rest as message 47 does (Enemy_WriteActionTargetMsg47, still machine code; ... |
| `Enemy_WriteNumberByteMsg50` | Message 50, write: puts the enemy's number and its hidden step (the step it waits in while hiding, plus one) in the message; the set keeps the hidden step too |
| `Enemy_WriteSetByteMsg52` | Message 52, write: puts the enemy's number and its set's script count (for zombies, how many script commands it has run) in the message, and keeps the count in ... |
| `Enemy_ApplySetByteMsg52` | Message 52, apply: gives the set the script count of the message (for zombies, how many script commands it has run) |
| `Enemy_ApplyPlaceMsg53` | Message 53, apply: gives a set the place in the message (a packed position) and sets its script count back to 0 |
| `Enemy_ApplyDeathMsg54` | Message 54, apply: puts a set's enemy in action 2 (for most enemies, attacking) with no health left (health -1, the set's too) and gives it the first shared ... |
| `Enemy_WriteRouteBytesMsg56` | Message 56, write: puts the route point the enemy goes to next, and one more value about its route (not known yet), in the message |
| `Enemy_ApplyRouteBytesMsg56` | Message 56, apply: gives a set's enemy the next route point and the other route value of the message |
| `Enemy_WriteSetFlagsMsg57` | Message 57, write: puts the route point the enemy's set was last at (0xFF when it is off its route) in the message |
| `Enemy_ApplySetFlagsMsg57` | Message 57, apply: gives the set the route point the message carries, the one it was last at (0xFF: off its route) |
| `Enemy_ApplyHitBytesMsg63` | Message 63, apply: gives a set and its enemy the health of the message, the enemy the hit details, and sets a mark on the enemy (not known yet) |
| `Enemy_WriteDeadMsg66` | Message 66, write: puts the enemy's position, heading and health in its set, which is marked dead, and one of the enemy's values (not known yet) in the message |
| `Enemy_ApplyDeadMsg66` | Message 66, apply: puts a set's enemy down dead (action 4) with no health left, gives it the value of the message (not known yet), makes it impossible to hit, ... |
| `Enemy_ApplyHitBytesSameAsMsg63` | Does what Enemy_ApplyHitBytesMsg63 does, with two differences: the set takes the health the enemy gets (not the set's own health in the message), and the mark ... |
| `Enemy_ApplyDeadStartToSet` | Puts a set's enemy down dead (action 4) with no health left, at the set's position, with the step of dying and the hit details (and how hard it was hit) from ... |
| `Enemy_ApplyGoalMsg76` | Message 76, apply: gives a set the place in the message (a packed position) and its hidden step; it does exactly what Enemy_ApplyGoalMsg30 does |
| `Enemy_WriteDeadStartMsg89` | Message 89, write: writes what Enemy_WriteDeadStartBytes writes: the place, the step of dying and the hit details of an enemy that has just died |
| `Enemy_ApplyGoalStepMsg90` | Message 90, apply: gives a set the place in the message (a packed position) and its hidden step; it does exactly what Enemy_ApplyGoalMsg30 does |
| `Enemy_PackInterest` | Writes the enemy's interest in a given number of players or NPCs (one row of its interest table) into a message, squeezed to 13 binary digits each (0 to 8191, ... |
| `Enemy_UnpackInterest` | Reads the enemy's interest in a given number of players or NPCs (one row of its interest table) from a message, 13 binary digits each (0 to 8191), and returns ... |
| `Enemy_ZeroHandlerC` | Answers 0: the entry in the per-type table of pose checks for types that do not slide to a sent place |
| `Enemy_EmptyHandlerD` | Does nothing: the entry in the per-type table of slide starts for types without a slide |

### [enemy_apply_packed_state_f2.c](enemy_apply_packed_state_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_ApplySetMessage` | Unpacks a message with all that matters about an enemy into its set, and into the enemy when it is there: place, heading, health, action, and who hit it |
| `Enemy_ApplyHitPlaceMsg2` | Applies message 2: an enemy's place, health and step after a hit, and who hit it, how |
| `Enemy_ApplyHitPlaceMsg3` | Applies message 3: Enemy_ApplyHitPlaceMsg2 with one value more |
| `Enemy_ApplyHitStepMsg45` | Applies message 45: an enemy's health and step after a hit, and who hit it, how |

### [enemy_damage_and_route_goal.c](enemy_damage_and_route_goal.c)

| Function | What it does |
|---|---|
| `Enemy_ApplyHitDamage` | Takes a hit's damage off the enemy's health |
| `Enemy_SetTargetById` | Makes a player or NPC the enemy's target from one number: a number of 128 or more is an NPC (the number less 128, 0 to 9), a smaller one a player (0 to 3) |
| `Enemy_UpdateRouteGoal` | Keeps an enemy walking along a route of the given group (any group when it is set to follow any) |
| `Enemy_UpdateChaseGoal` | Keeps an enemy on its way to its target: straight at it when it can see it, else along a route round what is in the way |
| `Enemy_FindNextRouteDoorPose` | Finds the door an enemy's route of rooms takes out of the room it is in |
| `Enemy_StartSetTimerByDifficulty` | Sets the timer of the enemy's set to one of eight values, picked at random from the row for the difficulty and the enemy type (gSetTimerByDifficulty) |

### [enemy_floor_slope_and_attacker.c](enemy_floor_slope_and_attacker.c)

| Function | What it does |
|---|---|
| `Enemy_ClassifySlopeFacing` | Says which way the enemy faces on the slope of the floor under a point |
| `Enemy_TurnBy` | Turns the enemy's heading by the given difference when that is within one step either way (returns 1), else by one step toward it (returns 0) |
| `Enemy_UpdateFloorAndSlope` | Finds the floor under the enemy and puts it on it, then checks the slope (Enemy_ClassifySlopeFacing) at a point that depends on last frame's answer, which the ... |
| `Enemy_FollowPendingTarget` | When the set's follow mark is on, clears it and makes the player or NPC whose number the enemy keeps as its target number its target |
| `EnemySet_ClearFollowFlag` | Clears the follow flag of an enemy set |
| `Enemy_FindAttacker` | Returns the player, NPC, enemy or thing that hit the enemy |
| `Enemy_RunHitReaction` | Answers a hit: remembers who or what hit the enemy, runs the hit effect for the kind of hit (from the table of hit effects, one per kind) and sets back to 0 a ... |
| `Enemy_MoveAllOntoFloor` | Moves every enemy, by what carries it or into the walls, then puts it on its floor |
| `pick_random_available_motion` | Picks at random one animation from a list of animation numbers, among the first 16 that this enemy has (a number it lacks is skipped); 0 when it has none of ... |
| `Enemy_TickEverySecond` | Counts frames for an enemy that this machine runs and returns 1 about once a second, 0 otherwise |

### [enemy_goal_and_tilt_messages_f2.c](enemy_goal_and_tilt_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemyMsg_ApplyStepOneInterest` | Applies a message with an enemy's step, both timers, its place and one interest; an enemy of type 32 that is coming out in room 7 is left alone |
| `EnemyMsg_ApplyStepAndTiltB` | Applies a message with an enemy's step, its place, how it leans and both of its interests |
| `EnemyMsg_ApplyStepAndGoal` | Applies a message with an enemy's step, its timer, its place and the point it goes to, and what types 33, 41 and 43 add |

### [enemy_handlers_f1.c](enemy_handlers_f1.c)

**File 1 only.**

### [enemy_handlers_f2.c](enemy_handlers_f2.c)

**File 2 only.**

### [enemy_hit_and_pose_messages_f2.c](enemy_hit_and_pose_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_WriteHitMsg` | Writes the message of a hit: the enemy's place, actions, timers and health, who hit it and how hard |
| `Enemy_ApplyPoseMsg` | Applies the message of a pose: actions, timers and interest, sliding to its place when it can |

### [enemy_hit_damage_f2.c](enemy_hit_damage_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_ApplyHitDamage` | Takes the hit's damage off the enemy's health unless it cannot die (health 32767, the highest) |

### [enemy_hurt_messages_f2.c](enemy_hurt_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_WriteHurtMsg17` | Message 17, write: the place, health and hit of an enemy that was hurt |
| `Enemy_ApplyPlaceStepMsg31` | Message 31, apply: gives the set and its enemy the place, heading, health, actions and timers of the message |
| `Enemy_WriteInterestStepMsg44` | Message 44, write: message 43 with the interest in two groups of characters |
| `Enemy_ApplyGrabStepMsg46` | Message 46, apply: gives the enemy the place, actions and timers of the message, and the character it goes for as the one it holds |

### [enemy_message_dispatch_f2.c](enemy_message_dispatch_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_ApplyMessage` | Applies the message `msg` to its enemy set, by its kind; one that we sent ourselves is left alone |
| `Enemy_WriteMessage` | Writes the message of kind `kind` about an enemy, by its kind, and counts it; not for one that is only ours, or that is in another room than its set |

### [enemy_pack_interest_rows_f1.c](enemy_pack_interest_rows_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_PackInterestRows` | Keeps the four highest player and NPC interest scores on an enemy and packs their slot and kind bits |

### [enemy_packed_place_messages_f2.c](enemy_packed_place_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_WriteActionPlaceMsg34` | Message 34, write: puts the enemy's action, step and the two numbers after them (act[0] to act[3]: the action, the step inside it, the piece of that step and a ... |
| `Enemy_ApplyNumberByteMsg50` | Message 50, apply: gives the set and its enemy the hidden step the message carries (the step it waits in while hiding, plus one; 0 when it is not hiding) |
| `Enemy_WritePlaceMsg53` | Message 53, write: puts the enemy's position in its set, and in the message squeezed into fewer bytes by encode_float_xyz (a packed position) |
| `Enemy_ApplySetHealthMsg78` | Message 78, apply: gives a set the place (a packed position), health, dead mark and last route point of the message |
| `Enemy_ApplySetBytesMsg79` | Message 79, apply: gives a set the place (a packed position), hidden step and last route point of the message |

### [enemy_place_messages_f2.c](enemy_place_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_WritePlaceBytesMsg18` | Message 18, write: puts the enemy's position and heading in its set and in the message, and four more values in the message only: two of the enemy's values ... |
| `Enemy_ApplyPlaceBytesMsg18` | Message 18, apply: gives the set the position and heading of the message; then finds the set's enemy, if it is in this room, and gives it the position, ... |
| `Enemy_WriteHurtStartMsg29` | Message 29, write: puts the enemy's position, heading and health in its set and the message, with one more value (not known yet) and the hit details (who hit ... |
| `Enemy_WriteTimerActionMsg61` | Message 61, write: puts the enemy's position and heading in its set and the message, and its timer, action and step in the message only |
| `Enemy_WriteActionBytesMsg68` | Message 68, write: puts the enemy's position and heading in its set and the message, and in the message also its action, step and the two numbers after them, ... |
| `Enemy_WriteHealthPlaceMsg71` | Message 71, write: puts the enemy's position, heading and health in its set, and its position, heading, action and the number of the door it uses in the message |
| `Enemy_WriteTimerStepMsg74` | Message 74, write: puts the enemy's position and heading in its set and the message, and its timer, step and one more value (not known yet) in the message only |
| `Enemy_ApplyTimerStepMsg74` | Message 74, apply: gives the set the position and heading of the message; then finds the set's enemy, if it is in this room, gives it the position, heading, ... |
| `Enemy_ApplySetHealthFlagMsg` | Does what Enemy_ApplySetHealthMsg78 does (place, health, dead mark and last route point), and for a zombie set (type 1) whose value after the dead mark is 1 ... |
| `Enemy_WriteTargetActionMsg87` | Message 87, write: puts the enemy's position and heading in its set and the message, and in the message also its action, step, one more value (not known yet) ... |
| `Enemy_ApplyFollowMsg88` | Message 88, apply: finds the set's enemy, if it is in this room, gives the set the dead mark of the message (which carries the follow mark), and makes the ... |

### [enemy_route_goal_f2.c](enemy_route_goal_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_UpdateRouteGoal` | Keeps an enemy walking along a route of the given group (any group when it is set to follow any) |

### [enemy_saves_action_in_set_f1.c](enemy_saves_action_in_set_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_HasActionTwoFlag` | Tells whether an enemy is still in the part of its attack where it holds someone in its grip |

### [enemy_small_messages_f2.c](enemy_small_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_WriteHealthMsg8` | Message 8, write: puts the enemy's health in the message; the set keeps it too |
| `Enemy_WritePlaceXMsg20` | Message 20, write: puts the enemy's x position in the message |
| `Enemy_WriteActionTimersMsg55` | Message 55, write: puts the enemy's action, step and the two numbers after them, two of its timers and its target number in the message; the set keeps its ... |
| `Enemy_ApplyActionTimersMsg55` | Message 55, apply: gives a set's enemy the action, step and two numbers after them, the two timers and the target number of the message, so it does the same ... |
| `Enemy_ApplySetTimerMsg73` | Message 73, apply: sets the set's wait timer to the value of the message |

### [enemy_step_and_tilt_messages_f2.c](enemy_step_and_tilt_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemyMsg_ApplyStepAndTimers` | Applies a message with an enemy's step, both timers, its place and what it is interested in |
| `EnemyMsg_ApplyStepAndPart` | Applies a message with an enemy's step, both timers, the part that was hit and its place |
| `EnemyMsg_ApplyStepAndTilt` | Applies a message with an enemy's step, its place and how it leans |
| `EnemyMsg_WriteHurtStep` | Writes the message of a hurt enemy: its step, both timers, its place and health, and what hit it |
| `EnemyMsg_WriteHurtStepB` | EnemyMsg_WriteHurtStep with one more byte of the enemy, which its set keeps too |
| `Enemy_ApplyHoldStepMsg47` | Applies message 47: the step in which an enemy holds its target, and whom |
| `Enemy_WritePlaceTiltMsg6` | Writes message 6: an enemy's place, step, how it is tilted, and its interest in the players and the partners |
| `Enemy_WritePlaceTiltMsg7` | Writes message 7: Enemy_WritePlaceTiltMsg6 without the interest in the partners |

### [enemy_step_messages_f2.c](enemy_step_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_ApplyPlaceStepMsg16` | Message 16, apply: gives the set and its enemy the place, heading, health, actions and timers of the message |
| `Enemy_ApplyPlaceStepMsg32` | Message 32, apply: message 16 with one more byte for the set |
| `Enemy_ApplyHurtMsg17` | Message 17, apply: gives the enemy the place, health and hit of the message and starts its hurt action (3) |
| `Enemy_WriteInterestStepMsg43` | Message 43, write: the enemy's actions, timers, heading, packed place, and who it is interested in |
| `Enemy_ApplyInterestStepMsg43` | Message 43, apply: gives the enemy the actions, timers and target of the message and starts it on them |
| `Enemy_ApplyInterestStepMsg44` | Message 44, apply: message 43 with the interest in two groups of characters |
| `Enemy_ApplySlideMsg71` | Message 71, apply: keeps what the enemy was doing and moves it to the place of the message, sliding there when it can |
| `Enemy_ApplySlideStepMsg` | Applies a message that gives an enemy its action, its step and a wait: it slides to the place in the message when it can, else it is put there |
| `Enemy_WriteGoalStepMsg` | Writes the enemy's place, heading, health, actions, target and goal into the message and its set |

### [enemy_switch_target_f2.c](enemy_switch_target_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_SwitchTargetToAttacker` | An enemy that was just hit may turn on its attacker |

### [enemy_take_noticed_target.c](enemy_take_noticed_target.c)

| Function | What it does |
|---|---|
| `Enemy_TakeNoticedTarget` | Makes an enemy that is already holding on to a target turn on whoever last did something to it (its "partner"; when it has just been hit, the one who hit it), ... |

### [enemy_walk_messages_f2.c](enemy_walk_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_WritePlaceStepMsg0` | Message 0, write: the enemy's actions, timers, place and who it is interested in, in two groups |
| `Enemy_WritePlaceStepMsg1` | Message 1, write: message 0 with the interest in one group |
| `Enemy_ApplyNodeStepMsg14` | Message 14, apply: starts a step of action 1 towards a nav point, at the place of the message, sliding there when it can |
| `Enemy_ApplyTargetStepMsg19` | Message 19, apply: starts a step of action 5 against the player of the message, sliding to the place it gives |
| `Enemy_ApplyChaseMsg64` | Message 64, apply: gives the enemy the place, actions, goal and target (a player or another enemy) of the message |
| `Enemy_ApplyActionMsg67` | Message 67, apply: gives the enemy the actions of the message and slides it to its place; type 41 and Thanatos are put there at once |
| `Enemy_ApplyNodeActionMsg68` | Message 68, apply: message 67 with the nav points the enemy comes from and goes to, and two more bytes for type 33 |
| `Enemy_PublishNetMessage` | Sends the message in gNetMsg about an enemy to the other players: only from the one who runs its room, and to 2, 3 or 4 by the enemy's type |
| `EnemySet_SendToRoom` | Moves an enemy's set to a point of another room and tells the other players (message 0x23) |

### [knockdown_f1.c](knockdown_f1.c)

**File 1 only.**

### [knockdown_f2.c](knockdown_f2.c)

**File 2 only.**

### [paired_grabs_f1.c](paired_grabs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StepPairedGrab3` | Action 5, the licker's grab: the character's side |
| `Char_StepPairedGrab8` | Action 5, grab kind 8: the character's side |
| `Char_StepPairedGrab7` | Action 5, grab kind 7: the character's side |
| `Char_StepPairedGrab17` | Action 5, grab kind 17: the character's side |
| `Char_StepPairedGrab19` | Action 5, grab kind 19: the character's side |
| `Char_StepPairedGrab11` | Action 5, grab kind 11: the character's side |
| `Char_StepPairedGrab12` | Action 5, grab kind 12: the character's side |
| `Char_StepPairedGrab18` | Action 5, grab kind 18: the character's side |
| `Char_StepPairedGrab21` | Action 5, grab kind 21: the character's side |
| `Char_StepPairedGrab26` | Action 5, grab kind 26: the character's side |
| `Char_StepPairedGrab6` | Action 5, grab kind 6: the character's side |
| `Char_StepPairedGrab23` | Action 5, grab kind 23: the character's side |

### [paired_offsets.c](paired_offsets.c)

### [paired_offsets_f2.c](paired_offsets_f2.c)

**File 2 only.**

### [transform_local_offset_by_actor_yaw_f1.c](transform_local_offset_by_actor_yaw_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `transform_local_offset_by_actor_yaw` | Works out a place near an actor: it takes a distance given as so far sideways, up and forward, turns it the way the actor faces, and adds it to the actor's ... |

Made by `tools/signs.py`.
