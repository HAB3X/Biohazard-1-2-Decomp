# Common update

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **common update**

**This folder:** Turning, timers and which machine runs an enemy online.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [common_update.c](common_update.c)

| Function | What it does |
|---|---|
| `Enemy_SwitchTargetToAttacker` | Makes an enemy turn on whoever just hit it, with a chance of the given number in 32 |
| `Actor_TurnTowardPoint` | Turns an actor toward a point by at most the given step this frame |
| `Enemy_CopyPoseAndAdvanceStep` | Moves one enemy onto another's place and angles and starts its next step; the place is also written to its enemy set |
| `set_shared_control_byte` | Stores one byte in a table of control bytes (D_00719F80) |
| `EnemySet_StartRandomTimer` | Sets an enemy set's timer to one of eight values, picked at random from the row for the difficulty and the enemy type (gSetTimerByDifficulty) |
| `Actor_MoveByMotionStep` | Moves an actor by what its animation moves it this frame (root motion), turned the way it faces and scaled by its width and depth (not when move flag 8 is set, ... |
| `Enemy_HoldTargetForRandomFrames` | Makes the enemy hold on to its target (enemy flag 0x20) and answers for how many frames: a number of seconds picked at random from a table of four rows of ... |
| `Enemy_FindFirstPlayerInPlay` | Answers the first of the enemy's four listed players who is in play, or 0 when none is |
| `Enemy_IsSetInOtherRoom` | Answers 1 when the enemy's set belongs to another room than the one loaded now, else 0 |
| `Enemy_AddKnockDown` | Adds a hit to the enemy's knock-down counter; Enemy_DecayKnockDown counts it down again |
| `Enemy_DecayKnockDown` | Counts the knock-down counter down by one every other frame, to 0, so an enemy gets over the hits it took |
| `Enemy_UnpackInterestRows` | Sets the enemy's interest in each player and NPC from the four packed words another machine sent |
| `Enemy_CanActOnMessageClass` | Answers whether an enemy may act on a message of the given class (1 yes, 0 no) |
| `Enemy_CanSlideToSavedPose` | Answers whether this enemy can slide to the pose another machine sent, by asking its type's own check (gEnemyPoseChecks) |
| `Enemy_StartSlideToSavedPose` | Starts the slide to a sent pose, with its type's own function (gEnemySlideStarts) |
| `Enemy_ZeroHandlerA` | Answers 0: the pose check for types that do not slide |
| `Enemy_EmptyHandlerA` | Does nothing: the slide start for types that do not slide |
| `Enemy_EmptyHandlerB` | Does nothing: the door action for types that have none |
| `Enemy_RunDoorAction` | Starts the enemy's door action with its type's own function (gEnemyDoorActions) |
| `Enemy_ZeroHandlerB` | Answers 0: the hit reaction for types that have none here |
| `Enemy_DispatchHitReaction` | Runs the enemy's hit reaction with its type's own function (gEnemyHitReactions) and passes on its answer |
| `Enemy_EmptyHandlerC` | Does nothing: the flag action for types other than zombies |
| `Enemy_RunFlagAction` | Passes a flag it was sent to the enemy's type's own function (gEnemyFlagActions) |
| `Enemy_IsInterestedInPlayerTarget` | Answers 1 when the enemy's target is a player and its interest in them has reached 4000 (a zombie) or 250 (any other type), else 0 |
| `Actor_RunActionFive` | Action 5 of a player character or NPC: runs the step it is in (D_006DD850) |

### [common_update_f2.c](common_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_FollowPendingTargetF2` | When its set's flag 0x20 is up (this clears it), makes an enemy go after the player or NPC its target number (unkC43) names |
| `Enemy_HasActionTwoFlag` | Tells whether an enemy in action 2 has the flag its type tests |
| `Enemy_CopyPoseAndAdvanceStep` | Starts the next step of one enemy with the position and angles of another, and writes the position to its enemy set |
| `Enemy_FindFirstPlayerInPlay` | Returns the first of the four players listed for the enemy that is in play and neither dead nor fading out, or 0 |
| `Enemy_SetFullColour` | Sets the enemy's colour to full white at full opacity |
| `Enemy_CountKillForPlayer` | Counts a kill for a player when it is asked to and the enemy is not marked as exempt: adds one, up to 100, to the player's count, taking the killer from the ... |
| `Enemy_ClearHiddenStep` | Clears the enemy's hidden step and its set's, and tells the other players: event 0x32, or with the flag set the nearest route point as its goal and event 0x1E. ... |
| `move_actor_by_rotated_offset` | Moves an actor by an offset turned to face a point, unless it is already within the given range of that point |
| `Actor_TriggerOnMotionFrame` | Calls the function that takes a flag mask with 2 to the power of the given bit once the actor's motion has crossed the given frame |
| `Actor_RunActionFiveF2` | Action 5 of a player character or NPC: runs the step it is in (D_0071EA20) |
| `Char_ReturnToStanding` | Puts a character back to standing (action 1, motion 0x2050) and tells the other players |
| `Enemy_WriteKillCreditMsg4` | Message 4, write: puts the player who killed the enemy into the message, taken from the owner of the hit when there is one, else from the hitter |
| `Enemy_ApplyHealthMsg8` | Message 8, apply: gives an enemy set the health the message carries and, if its enemy is here, the enemy too; that also clears the set's timer |
| `Enemy_WriteSetTimerMsg9` | Message 9, write: puts the set's timer and one set byte into the message |
| `Enemy_ApplySetTimerMsg9` | Message 9, apply: sets the set's timer to the sender's plus one (at most 254) and takes the set byte |
| `Enemy_WriteAllFieldsMsg` | Writes the enemy's whole state: its position, heading and health go to its set, and with its action and timers to the message |
| `Enemy_ApplyPlaceXMsg20` | Message 20, apply: moves a set's enemy to the x position in the message and puts it in action 2, step 3 |
| `Enemy_WriteMoveStepMsg28` | Message 28, write: puts the enemy's position and heading in its set, and its step, timer and one byte in the message |
| `Enemy_ApplyMoveStepMsg28` | Message 28, apply: puts a set's enemy in the step of action 1 that the message names, with its timer and byte |
| `Enemy_ApplyHurtStartMsg29` | Message 29, apply: puts a set's enemy in action 3 with the position, heading, health and hit bytes of the message |
| `Enemy_ApplyGoalMsg30` | Message 30, apply: gives a set the packed position of the message and its hidden step |
| `func_006EB720` | Writes the enemy's whole state as Enemy_WriteAllFieldsMsg does, with byte 0xD93 in the set's byte 0x39 in place of its posture, and the set's bytes 0x43, 0x45 ... |
| `func_006EB9E0` | The same as func_006EB720 without the set's byte 0x39 in the message |
| `Enemy_WritePlaceByteFullMsg40` | Message 40, write: puts the enemy's position, heading and posture in its set, then writes the message |
| `Enemy_WritePlaceByteFullMsg41` | Message 41, write: puts the enemy's position, heading and posture in its set, then writes the message |
| `Enemy_WritePlaceFullMsg42` | Message 42, write: puts the enemy's position and heading in its set, then writes the message |
| `Enemy_WritePlaceFullMsg46` | Message 46, write: puts the enemy's position and heading in its set, then writes message 47 |
| `Enemy_WriteNumberByteMsg50` | Message 50, write: puts the enemy's number and one byte in the message; the set keeps the byte as its hidden step |
| `Enemy_WriteSetByteMsg52` | Message 52, write: puts the enemy's number and one byte of its set in the message; the given set keeps the byte |
| `Enemy_ApplySetByteMsg52` | Message 52, apply: gives the set the byte of the message |
| `Enemy_ApplyPlaceMsg53` | Message 53, apply: gives a set the packed position of the message and clears its byte |
| `Enemy_ApplyDeathMsg54` | Message 54, apply: puts a set's enemy in action 2 with no health left (health -1, the set's too) |
| `Enemy_WriteRouteBytesMsg56` | Message 56, write: puts the enemy's route node and one more route byte in the message |
| `Enemy_ApplyRouteBytesMsg56` | Message 56, apply: gives a set's enemy the two route bytes of the message |
| `Enemy_WriteSetFlagsMsg57` | Message 57, write: puts one byte of the enemy's set in the message |
| `Enemy_ApplySetFlagsMsg57` | Message 57, apply: gives the set the byte of the message |
| `Enemy_ApplyHitBytesMsg63` | Message 63, apply: gives a set and its enemy the health of the message, and the enemy the bytes of the hit |
| `Enemy_WriteDeadMsg66` | Message 66, write: puts the enemy's position, heading and health in its set, which is marked dead, and one byte in the message |
| `Enemy_ApplyDeadMsg66` | Message 66, apply: puts a set's enemy in action 4 with no health left, with the byte of the message, and marks the set dead |
| `Enemy_ApplyHitBytesSameAsMsg63` | Does what Enemy_ApplyHitBytesMsg63 does, for another enemy type, with one member different |
| `Enemy_ApplyDeadStartToSet` | Puts a set's enemy in action 4 with no health left, at the set's position, with the step and hit bytes from the message, and marks the set dead |
| `Enemy_ApplyGoalMsg76` | Message 76, apply: gives a set the packed position of the message and its hidden step; byte for byte the same as Enemy_ApplyGoalMsg30 |
| `Enemy_WriteDeadStartMsg89` | Message 89, write: writes what Enemy_WriteDeadStartBytes writes, the place, step and hit bytes of a dead enemy |
| `Enemy_ApplyGoalStepMsg90` | Message 90, apply: gives a set the packed position of the message and its hidden step; byte for byte the same as Enemy_ApplyGoalMsg30 |
| `Enemy_PackInterest` | Packs rows of the enemy's interest table, a given number of 13-bit values, into the bit stream and returns where the stream ends |
| `Enemy_UnpackInterest` | Reads a given number of 13-bit values from the bit stream into one row of the enemy's interest table and returns where the stream ends |
| `Enemy_ZeroHandlerC` | Reject a saved pose for types that do not slide |
| `Enemy_EmptyHandlerD` | Do nothing for types without a slide |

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
| `Enemy_SetTargetById` | Makes a player or NPC the enemy's target from one number: with bit 7 (0x80) set it is NPC number (the rest, 0 to 9), else player number (0 to 3) |
| `Enemy_UpdateRouteGoal` | Keeps an enemy walking along a route of the given group (any group when it is set to follow any) |
| `Enemy_UpdateChaseGoal` | Keeps an enemy on its way to its target: straight at it when it can see it, else along a route round what is in the way |
| `Enemy_FindNextRouteDoorPose` | Finds the door an enemy's route of rooms takes out of the room it is in |
| `Enemy_StartSetTimerByDifficulty` | Sets the timer of the enemy's set to one of eight values, picked at random from the row for the difficulty and the enemy type (gSetTimerByDifficulty) |

### [enemy_floor_slope_and_attacker.c](enemy_floor_slope_and_attacker.c)

| Function | What it does |
|---|---|
| `Enemy_ClassifySlopeFacing` | Says how the enemy stands on the slope of the floor under a point: 1 facing down it, 0 along it, -1 across it (0xFF); 0 off a floor of kind 1 |
| `Enemy_TurnBy` | Turns the enemy's heading by the given difference when that is within one step either way (returns 1), else by one step toward it (returns 0) |
| `Enemy_UpdateFloorAndSlope` | Finds the floor under the enemy and puts it on it, then classifies the slope at a point 18 game units ahead of it, 18 behind it or at its middle, as the byte ... |
| `Enemy_FollowPendingTarget` | When the set's follow flag is up, clears it and makes the player or NPC that the target number names the enemy's target, for as many seconds as the table gives ... |
| `EnemySet_ClearFollowFlag` | Clears the follow flag of an enemy set |
| `Enemy_FindAttacker` | Returns the player, NPC, enemy or object that hit the enemy, named by the hit's kind and number (a player, an NPC, the enemy of a set, or an object of two ... |
| `Enemy_RunHitReaction` | Answers a hit: remembers who or what hit the enemy, runs the handler for the kind of hit and clears the attacker's frame count |
| `Enemy_MoveAllOntoFloor` | Moves every enemy, by what carries it or into the walls, then puts it on its floor |
| `pick_random_available_motion` | Picks at random one of the ids in a list (ended by 0xFFFF) out of the first 16 that a motion lookup accepts for the enemy; 0 when it accepts none |
| `Enemy_TickEverySecond` | Counts frames for an enemy that this machine runs and returns 1 once a second, 0 otherwise |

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
| `Enemy_ApplyHitDamage` | Takes the hit's damage off the enemy's health unless it cannot die |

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

### [enemy_packed_place_messages_f2.c](enemy_packed_place_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_WriteActionPlaceMsg34` | Message 34, write: puts the enemy's four action numbers, heading and packed position in the message |
| `Enemy_ApplyNumberByteMsg50` | Message 50, apply: copies the byte of the message into the set and into the enemy found for it |
| `Enemy_WritePlaceMsg53` | Message 53, write: puts the enemy's position in its set and the packed position in the message |
| `Enemy_ApplySetHealthMsg78` | Message 78, apply: gives a set the packed position, health and two bytes of the message |
| `Enemy_ApplySetBytesMsg79` | Message 79, apply: gives a set the packed position and two bytes of the message |

### [enemy_place_messages_f2.c](enemy_place_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_WritePlaceBytesMsg18` | Message 18, write: puts the enemy's position, heading and four of its state bytes in its set and in the message |
| `Enemy_ApplyPlaceBytesMsg18` | Message 18, apply: takes a free enemy for the set, gives it the position, heading and state bytes of the message and returns it (NULL when none is free) |
| `Enemy_WriteHurtStartMsg29` | Message 29, write: puts the enemy's position, heading and health in its set and the message, with its hit bytes |
| `Enemy_WriteTimerActionMsg61` | Message 61, write: puts the enemy's position, heading, timer, action and step in its set and the message |
| `Enemy_WriteActionBytesMsg68` | Message 68, write: puts the enemy's position and heading in its set and the message, with its four action numbers and four state bytes |
| `Enemy_WriteHealthPlaceMsg71` | Message 71, write: puts the enemy's position, heading and health in its set, and its position, heading, action and one state byte in the message |
| `Enemy_WriteTimerStepMsg74` | Message 74, write: puts the enemy's position and heading in its set and the message, with its timer, step and one state byte |
| `Enemy_ApplyTimerStepMsg74` | Message 74, apply: takes a free enemy for the set, gives it the position, heading, timer and state byte of the message and puts it in action 2 at the step the ... |
| `Enemy_ApplySetHealthFlagMsg` | Does what Enemy_ApplySetHealthMsg78 does and also clears one set byte when the set is of type 1 and its next byte is 1 |
| `Enemy_WriteTargetActionMsg87` | Message 87, write: puts the enemy's position, heading and action bytes in its set and the message, then writes the rest with the helper that packs the interest ... |
| `Enemy_ApplyFollowMsg88` | Message 88, apply: takes a free enemy for the set and makes it follow the player the message names |

### [enemy_route_goal_f2.c](enemy_route_goal_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_UpdateRouteGoal` | Moves the enemy along a route of the given group (any group when it is set to follow any): from the node at its feet when restarting, else on to the next node ... |

### [enemy_saves_action_in_set_f1.c](enemy_saves_action_in_set_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy_HasActionTwoFlag` | Tells whether an enemy's present attack should be written into the room's record of it |

### [enemy_small_messages_f2.c](enemy_small_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_WriteHealthMsg8` | Message 8, write: puts the enemy's health in the message; the set keeps it too |
| `Enemy_WritePlaceXMsg20` | Message 20, write: puts the enemy's x position in the message |
| `Enemy_WriteActionTimersMsg55` | Message 55, write: puts the enemy's action numbers, two timers and target in the message; the set keeps its health |
| `Enemy_ApplyActionTimersMsg55` | Message 55, apply: gives a set's enemy the action numbers, timers and target of the message |
| `Enemy_ApplySetTimerMsg73` | Message 73, apply: sets the timer of the set to the value of the message |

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
| `Enemy_TakeNoticedTarget` | Makes an enemy that is already after someone take the character it is with (its partner) as its target, when it notices them within its sight range |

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
| `transform_local_offset_by_actor_yaw` | Gives the world position of an offset from the actor, turned by the actor's heading |

Made by `tools/signs.py`.
