# Not sorted yet

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **not sorted yet**

**This folder:** Code whose place nobody has worked out yet.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actor_bursts_and_glints.c](actor_bursts_and_glints.c)

| Function | What it does |
|---|---|
| `create_periodic_effect_task` | Starts the task that makes a zone's repeating sparkle (Zone_RunPeriodicEffect) at the zone's point |
| `Zone_RunPeriodicEffect` | A task, run every frame, that makes a sparkle at a zone's point again and again (Effect_SpawnGlint), waiting the frames the last sparkle asked for plus 4 ... |
| `Effect_SpawnGlint` | Starts one of the three sparkles (effects 0x24 to 0x26, picked at random) at pos and sets \*wait for the next: its top bits count 0, 1, 2 round, and its low 12 ... |
| `Effect_Spawn41AtActor` | Starts effect 0x41 under bone 10 of an actor, at the actor's own height (Effect_Spawn41AtBone) |
| `Effect_SpawnBurst72To75` | Bursts effects from a bone of an enemy (thing kind 1: bone 14 or 20 by its form; others bone 2): effects 0x72 and 0x73 on the bone, effect 0x74 lying flat 3 ... |
| `Effect_NewFollowing1A` | Starts a hidden effect (0x12, kind 0x1A) that begins at an actor's matrix and follows it, leaving a trail (Effect_UpdateTrailAfterParent) |

### [actor_linked_effects_f2.c](actor_linked_effects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnScaled` | Starts an effect (Effect_SpawnWithDelay, life frames late) and, unless scale is 1, gives it that size |
| `Effect_SpawnAtFloorBelow` | Starts effect 7 3 game units above the floor below a point; it stays 90 frames (3 seconds at 30 a second), then fades |
| `Effect_StartBelowActor` | Starts effect 0x5F 424 game units below an actor and clears flag 0x10000 of its first part |
| `Effect_LinkRandomPairToActor` | Starts effect 0x24 or 0x25, picked at random, at the other actor's point (bytes 0x200), and ties it to both actors so it follows their pose |
| `Effect_LinkTurnedToActor` | Starts effect 0x8B at one actor's position, turned to the other actor's heading, and ties it to both |

### [actor_model_works_and_particles.c](actor_model_works_and_particles.c)

| Function | What it does |
|---|---|
| `Identity_S32` | Gives back v unchanged |
| `spawn_effect_b9_burst` | Starts three to six small particles (effect 0xB9) at a point on an enemy: each waits 0 to 7 frames (30 a second) before it shows, sits 5 game units above the ... |
| `spawn_linked_effects_72_73_74` | Starts three effects 5 game units above an actor: 0x74, lying flat (a quarter turn, 0x4000 of 0x10000) along its heading and following it ... |
| `create_three_model_works` | Starts the three effects that tint an actor's model (0x70, 0x6E and 0x6F), and sets the model to its start colour (D_00239D14, D_00239D18) |
| `Effect_StartColourParticle` | Step 0 of the coloured particle that Effect_SpawnRandomColourParticle starts (row 0 of the effect step table jtbl_006D4F10): it shortens the particle's life by ... |
| `integrate_local_effect_motion` | Step 1 of the coloured particle (row 1 of jtbl_006D4F10), run every frame: it moves the particle's offset by its speed (which grows by its pull), places it at ... |
| `init_model_bound_effect` | Step 0 of a model-tint effect (row 0 of the effect step table D_006D5680): it shows the effect on the bone it follows with a copy of that bone's matrix, raises ... |
| `Effect_UpdateModelWork` | Step 1 of the three model-tint effects create_three_model_works starts (row 1 of D_006D5680), run every frame |

### [actor_shots.c](actor_shots.c)

| Function | What it does |
|---|---|
| `Shot_CreateFromItem` | Makes a shot (type 9, run by Shot_Update every frame) for an owner at a position, with the matrix it moves by and no end to its life: row item of the shot ... |
| `create_shot` | Makes a shot (type 9, run by Shot_Update every frame) of the given kind for an owner, from an optional position and matrix, living life frames (30 a second), ... |

### [alpha_hunter_take_hit.c](alpha_hunter_take_hit.c)

| Function | What it does |
|---|---|
| `AlphaHunter_TakeHit` | Answers a hit on the alpha hunter: notes the attacker and the side the hit came from (turning round first when it was in motion 0x1C and high enough), plays ... |

### [bone_follow_effects_f2.c](bone_follow_effects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_StartAtTargetBone` | Starts a child effect (0x64) on its target: at a fixed offset turned by the target's heading and carried by one of the target's bones (bone 14, or 21 for some ... |
| `Eff_SpawnBoneFollow65` | Spawns child effect 0x65 at the target enemy's bone offset (bone 14 or 21) and binds its matrix records |
| `Eff_StepBoneFollow65Children` | Emits child effects 0x66 at the work matrix offset and 0x67 snapped onto the floor beneath it |

### [bounce_heading_off_wall.c](bounce_heading_off_wall.c)

| Function | What it does |
|---|---|
| `Char_BounceHeadingOffWall` | Bounces a character's heading off a wall: the wall's direction is the cross product of up and the given normal vector, and the character's forward direction is ... |

### [camera_view_and_small_jobs.c](camera_view_and_small_jobs.c)

| Function | What it does |
|---|---|
| `Hive_SetRoomFlag` | In The Hive (SCENARIO_THE_HIVE), room 0x21 only: sets, as ours, the event flag that goes with thing i (0 or 1) of kind 0x13 (the two flags in D_0023A7B4) |
| `release_room_gated_effect_resources` | An effect's last step: lets go of its parts (Effect_ReleaseParts) and gives its place in the effect pool back (Effect_Free) |
| `Job_StartKind6AAndFree` | A room job that gives the first active computer-run character of model 0x6A command 1 (Npc_QueueCommandSelector), then ends |
| `draw_choice_cursor` | Draws the cursor box of a two-way choice on the screen: when draw hook 0 is set, the left box (0x188, 0x198) if its job's choice (bytes 0xC) is 0, else the ... |
| `Camera_StopAndCancelInteraction` | Stops room camera n when it is the one in use (its forced time goes to 0 and it is marked free) and puts our player's reaction back to 0 |
| `Camera_FovFromZoom` | Answers the camera's full angle of view for zoom x (0 counts as 1): twice the arc tangent of D_00239EA4 / (D_00239EA0 times x), times D_00239EA8 |
| `Effect_SpawnTurned5CAndBurst` | Starts effect 0x5C at pos, turned to yaw (0x10000 a full turn), and a burst of five effects 0x19 the same way |
| `Eff_SpawnTurned5cPairs` | Starts effect 0x5C at pos, turned to yaw (0x10000 a full turn) and at half size, and three pairs of effects 0x3C and 0x3D at the offsets D_006D7D70 turned the ... |

### [char_blend_two_motions.c](char_blend_two_motions.c)

| Function | What it does |
|---|---|
| `Char_BlendTwoMotions` | Starts motion ref1 on a character's main tracks, starts motion ref2 (its set and two frames) on the other tracks, and blends the two by weight w |
| `Enemy_DripBlood` | File 1's copy: counts down a timer (a signed byte, one a frame) on an enemy and, when it passes 0, starts a drip of blood (effect 0x69) on one of its bones: ... |

### [char_motion_and_held_item_f1.c](char_motion_and_held_item_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `start_motion_with_second_motion` | Starts motion id on a character, loads the first frames of motion id2's two motion tracks from its motion set and blends the two motions by the weight w |
| `advance_four_tracks_then_blend` | Advances the four motion tracks of a character by a speed, blends them by the weight w and sets its motion flags (the mark frame passed, and for the local ... |
| `Char_ClassifyFloorSlope` | Tells how the floor ahead of a character slopes against its heading: 0xFF when there is no kind-1 floor ahead, else 2, 0 or 1 by the turn between the two |
| `Char_ShowHeldItem` | Per-frame task: after a short delay (shorter with the half-rate option) it creates the object for the item the owner holds and keeps it on bone 15 of the ... |
| `Sound_StepPositional` | Per-frame task of a sound tied to a position: the first call starts the sound at the volume and pan its position gives; later calls ease the volume and pan to ... |
| `Task_PlaceDoorLight` | Makes a light from a preset and places it at the door the selected view points at: at the door model's position moved by the door's offset |
| `Effect_Spawn82Cluster` | Makes effect 130 on a character; with mode 2 it makes two more at half size, each a random height (0 to 31) above it |
| `Char_RunHandlerForType` | Runs the function for the character's type: from the offline table when the game is offline and the character has a part set, from the normal table otherwise |

### [char_motion_and_held_item_f2.c](char_motion_and_held_item_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_ChooseNoActionInStepD9` | A step check that never starts a new action: it always answers 0 |
| `Char_ChooseNoActionInStepDA` | A step check that never starts a new action: it always answers 0 |
| `Char_EndSlot7Job` | Finishes the character's pose job: when job slot 7 holds an active job of kind 1 for this character, it sets its count to 1 and ends it (Job_FinishPose) |
| `Char_KillAndDropItems` | Kills a character at once: on its first frame it sets health to 0, drops everything it holds, starts action 4 (down) with what others see set to 0xA0 (dying), ... |
| `Char_ForwardSetModel` | Runs the step of a character that is hit (Char_StepStruckF2); the second number is not used |
| `func_005A39E0` | Runs Char_PlaceOnHoldingEnemy for a character that is in action 1 step 0xBA or in action 4 step 9; nothing in any other step |
| `Char_CancelHitReactionOnEasy` | Softens a hit the character is about to answer: when it carries the charm, or when the difficulty is Easy and game option bit 8 (gGame.unkC6) is off, six heavy ... |
| `advance_four_tracks_then_blend` | Moves a character's four motion tracks on by one frame at the given speed, blends them by weight w (w for the new motion, 1 - w for the old) and, for a player, ... |
| `Char_ClassifyFloorSlope` | Tells which way the slope ahead of the character runs against its heading: 0xFF when there is no floor of kind 1 ahead; otherwise 2, 0 or 1 as the turn between ... |
| `Char_TakeStepMove` | Limits a walking or running character's forward step (0x4EC, game units a frame) to 10 game units |
| `Char_ShowHeldItem` | A task that shows the item a character is putting in its hand: it finds the item's model (kind 0xC), waits 3 frames (0.1 seconds at 30 a second; 6 in 60ths of ... |
| `Char_RunActionOneChecks` | Runs the step check of the character's action 1 step (gActionOneStepChecks, by step number) every frame, unless status bit 4 (unkBBC) holds it back |
| `Char_IsAvailableToEnemy` | Tells an enemy whether a character can still be picked: 0 when the character has status bit 0x400 or 8, is out of the game, or is in motion 0x41; otherwise 1 |

### [char_start_through_door.c](char_start_through_door.c)

| Function | What it does |
|---|---|
| `Char_StartThroughDoor` | Starts character `a` walking through the door whose switch is `doorId`: picks its motion and the offset it starts from by the door's state and shape, and ... |

### [char_walk_to_spot_steps.c](char_walk_to_spot_steps.c)

| Function | What it does |
|---|---|
| `Char_WalkToSpotThenPlayLongMotion` | Normal action, steps 0x13 and 0x47: the character walks to its spot and plays one long animation there (a scripted move; which scenes use these two steps is ... |
| `Char_WalkToSpotPlayLongMotionNoShadow` | Normal action, steps 0x14 and 0x3B: as steps 0x13 and 0x47 (the function above), but the character casts no shadow, holds its hit timer all through, and takes ... |
| `Char_FallDownLieAndGetUp` | A character falls down, lies there, and gets up |
| `Char_ClimbToDoorLevelThenPlayAction` | Normal action, steps 0x35, 0x5E and 0x63: the character climbs up or down to the level of a door spot, then plays the step's animation |
| `Char_WalkToSpotThenPlayThreeMotions` | Normal action, step 0x12: the character walks to its spot and plays three animations in a row |

### [character_common_work.c](character_common_work.c)

| Function | What it does |
|---|---|
| `Char_StepCollSphere` | Keeps last frame's collision sphere (0x1AC) and, while a change is under way, moves the sphere one step toward the new one (0xCB8) each frame for the frames ... |
| `Actor_QueueTagged` | Puts a player or NPC on this frame's hit list (register_hit_entry, group 1): an NPC, or online another player, with tag 0; our own player with tag 3 |
| `Char_RotatedDisplacement` | Moves a character by its velocity (0x4E4, game units a frame in its own frame): turned by its angles, scaled by its width and depth unless move flag 8 says not ... |
| `Char_UpdateMatrix` | Builds a character's world matrix (0x50) from its angles and position and its facing direction (0xA8), after it adds this frame's pushes (0xD8 in its own ... |
| `Char_UpdateHeldItem` | Uses the item in hand when status bit 31 asks (the bit is cleared first) |
| `Char_IsInFrontOf` | Answers 1 when, with how 0, p faces within a quarter turn (0x4000; 0x10000 a full turn) of o's heading, or with how 1, the direction from o to p is within a ... |
| `Player_PutAwayHandItem` | For our own player only: records the item in hand as the item in use (useItem, with the player's number in itemA) and raises item event 0x20 |
| `Char_PickAimTarget` | Picks what a character aims at: the nearest enemy within its weapon's range (the weapon table's byte 0xA times 100 game units) |

Drafts that do not match the game yet: `Char_FindEnemyInView`.

### [character_contacts_update.c](character_contacts_update.c)

| Function | What it does |
|---|---|
| `Characters_StepMoveAll` | Moves all 8 player slots and then every NPC along the floor for this frame (Char_StepMove, with the room grid's floors on while they move), then puts the ... |
| `update_active_player_contacts` | For each of the 8 player slots in use: clears what it touched last frame, puts its body shape on the list for the hit tests, and moves its contact spheres (the ... |
| `Npcs_UpdateContacts` | The same for every NPC: clears what it touched, lists its body shape and moves its contact spheres |
| `Enemies_UpdateContacts` | The same for every enemy; an enemy whose flag 2 is set moves its contact spheres its own way (Actor_UpdateContactSpheres) |

### [character_steps_and_update_lists.c](character_steps_and_update_lists.c)

| Function | What it does |
|---|---|
| `func_005437C0` | Runs every task for this frame: calls the update of each one on the task list (gTaskFirst) |
| `run_four_active_large_callbacks` | Runs the update of each of the four large actors that is in use |
| `actor_phase_sequence_motion02fc` | Plays motion D_006D54B0 of action 0x25 and stays in it |
| `actor_phase_sequence_motion02fd` | Plays motion D_006D54B8 of action 0x25 and stays in it |
| `func_00551FF0` | Runs every shot for this frame: calls the update of each one on the shot list (gShotFirst) |
| `Char_StepAimCheck` | Breaks off the actor's action: for a zone, for a pressed 0x20 or 0x10, and (to action 2, substate 9) once control 8 or both controls of 0x440 are let go; ... |
| `Npc_BreakOffAction4` | The same as Char_StepAimCheck, but it watches control 4 |
| `Mat_GetHeading` | The heading (0x10000 a turn) that matrix m turns the y axis to, seen from above |
| `initialize_sliding_wait_phase` | Moves an action on to step 1 with its speeds and its timer cleared |
| `Actor_HasItem` | Whether o holds item id (Char_FindItemSlot finds a slot) |
| `MotionEvents_Set4` | Plays the footsteps, sounds and effects of seven motions of a character's second layer as their listed frames pass; motion 0x125 also makes a class two ... |
| `tick_item_action_nine_task` | Task of a character handing over an item (action 1 step 0x24): makes the item, says the character's line when it is not our player, and removes the item when ... |
| `Render_ClearUpperMaskBit` | Clears bit n + 28 of D_003938E8 |
| `Render_SetUpperMaskBit` | Sets bit n + 28 of D_003938E8 |

### [code_entry_menus_f1.c](code_entry_menus_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `FlagTest` | Is flag n set? (The word is read into a local first: that is the original's operand order.) |
| `tick_four_decimal_digit_code_menu` | The menu of a four digit number: confirm, edit, compare with the code of the game's mode; the right code sets the event flag |
| `tick_four_alphanumeric_code_menu` | The menu of a four character code: each of three codes sets its own event flag (args[0] to args[2]), the third only after flag 0x13; message args[4] + n tells ... |

### [collapse_and_room_sound_steps_f2.c](collapse_and_room_sound_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StartCollapseA` | A character step for a character whose health has run out: on its first frame it sets health to 0, shows the dying state (0xA0) to the other players, tells ... |
| `Char_StartCollapseB` | A character step for a character whose health has run out: on its first frame it sets health to 0, shows the dying state (0xA0) to the other players, tells ... |
| `Task_StartRoomSoundA` | A room task of End of the Road (row 3 of its scenario task table D_0074ECF0): in room 6 it starts the room's sound tasks (Sound_StartEffectTasks with ... |
| `Task_StartRoomSoundB` | A room task of Desperate Times (row 3 of its scenario task table D_0074FDC0): in room 0xE it starts the room's sound tasks (Sound_StartEffectTasks with ... |
| `Enemy_RunFrameUnhittable` | The every-frame update of two kinds of enemy (rows 12 and 27 of the enemy update table D_006D7110): nothing can hit it, it is not put on the floor, players and ... |
| `Job_ResetAndAskOtherToWait` | A job step (kind 0 of the job table D_00750FA0): it sets the job back to kind 3 at its first step and puts the other character in reaction 5 (waiting for the ... |

### [collision_and_npc_movement.c](collision_and_npc_movement.c)

| Function | What it does |
|---|---|
| `Actor_DrawSecondaryList` | Draws each active, visible entry of the second list of actors |
| `Hit_RollReactionFlag` | Sets a reaction flag on a hit actor with the chance (in 100) that the hit's data gives |
| `Hit_ChangeReaction3To9` | Changes reaction 3 of an enemy or an actor of type 3 into reaction 9 |
| `Coll_NearestTriangleHitInCell` | Counts the triangles of one cell (of the wanted kinds) that the segment from-to crosses, and gives the nearest hit with its normal and kind (0xFF for none) |
| `Coll_SegmentCrossTriangle` | Whether the segment from-to crosses the triangle; hit gets the crossing (nudged past it) |
| `Grid_ShortenSegment` | Finds the nearest hit along from-to on the first collision grid and the room objects' triangles (of the wanted kinds); returns 1 when there is one, with the ... |
| `Coll_Grid0CellsOnSegment` | Lists the cells of the first collision grid that the segment from-to crosses, in order and without repeats, stepping 0.4 of a cell; the list ends with 0 |
| `Coll_IsBlockedOnGrid0` | Tells whether anything on the first collision grid, or among the room objects' triangles, blocks the segment from-to |
| `Coll_CellTriangleBlocksSegment` | Tells whether a triangle of a cell's list (of the wanted kinds) blocks the segment from-to; gives the blocker's kind (0xFF for none) |
| `Coll_GetPairKind` | What kind of pair a and b are: 0 player on enemy, 1 enemy on player, 2 two players, 3 two enemies; 0x63 anything else |
| `Coll_Grid1CellsOnSegment` | The cells of grid 1 the segment from-to crosses (in x/z), in order, without repeats; out ends with 0 |
| `Coll_AnyTriangleBlocksSegment` | Tells whether any triangle of a cell's list blocks the segment from-to; kind 0xFF is any kind and skip is a kind to ignore |
| `Grid_FirstTriangleHit` | Casts the segment from-to through the second collision grid and stops at the first cell that has a hit; returns how many cells hit |
| `Coll_IsLineBlocked` | Whether anything of kind (0xFF: any) other than skip blocks the line from-to |
| `Zone_FindFacedBoxSide` | Which side of zone's box (its corners' x and z extent) a character at pos facing yaw reaches first: 2 or 8 for the high or low x side, 1 or 4 for the high or ... |
| `Coll_NearestTriangleHitWithRadius` | Like Coll_NearestTriangleHitInCell for a sphere of the given radius moving from-to: a triangle of the wanted kinds counts when the segment crosses it, when the ... |
| `Task_CopyMatricesScaledByFrame` | Copies the source character's matrix into the owner's two matrix slots, scaling the first by a factor that follows the owner's motion frame (motions 0x15E and ... |
| `resolve_resource_byte_id_table32` | Returns the entry of the room data's second table for a room model (below 32); 0 for a higher number |
| `Zone_CheckFloorSwitches` | The floor switches (zones of kind 0x85 whose switch is armed) a character steps on |
| `Shot_DrawAll` | Draws each active, visible shot |
| `Char_StepComputerRun` | Runs a computer-run character each frame: starts its down action when its health is 0, takes any pending hit, then runs its current action or, while it is ... |
| `Npc_StepWay` | Runs the movement step of a character's current way of moving: standing, walking to a point and the other ways, one function for each |
| `Npc_WayStand` | Way 0 (standing about): after two frames, a character not busy with something (actions 3-5, 7) goes back to standing |
| `Char_TurnToward` | Turns the character toward its walking goal (kind 2 turns away from it), eased, by at most 1024 angle units a frame |
| `Npc_WayWalkTo` | Way 1: walks to the goal (Char_GetStepToward picks the step: 3 when facing it, 1 or 2 turning, 21 turning round), then stands once within 20 units |
| `Char_GetStepToward` | The step that turns the character toward `to`: 3 already facing it (within tol), 1 turning left (0xA000 and over), 2 right (under 0x6000), 0x15 turning round |
| `Zone_ItemAllows` | (Item zones, kind 0x81) whether o sets the zone off: anyone but a player does; a player when Grid_IsAtPushSide says so for the zone's item |
| `Char_StepAlwaysOne` | Always answers yes (the entry of a step table that has nothing to check) |
| `Char_Breathe` | Makes a character breathe: while it is alive and idle, moves its chest bones to the next point of the breathing curve at the breath timer, then advances the ... |
| `Model_AdjustRootY` | While a character's head bone is higher above its feet than a limit, sets the model root's height offset from how far it is, scaled by the character's size and ... |
| `Task_HideTakenItem` | Each frame, keeps the item in the owner's hand hidden until the time is up or the owner stops taking it (motion 23), then shows it again and ends the task |
| `Char_MoveCollSphere` | Moves a character's collision sphere with it, from where it was to where it is now, and pushes the character out of any wall it meets |
| `register_hit_entry` | Adds a request (a, b) for a character to the queue of 32 that the game empties each frame |
| `Zone_Contains` | Whether p stands in zone z: inside its outline (Polygon_ContainsPointInt) and between its bottom and up to 200 below its top |
| `Item_SpawnSlotEffects` | Sets up the parts of a room item by its id (four ids have their own part numbers) |
| `Char_StepAlwaysZero` | Always answers no (the entry of a step table that has nothing to do) |
| `Char_TryZoneOrIdleAction` | Tells whether a player's character started a zone action or an idle action |
| `Task_StepColorFade` | Steps a keyframed RGB color fade into D_00470924 across 4-short entries in D_0023A908[bank] |
| `Eff_StepBonePeriodicD0` | Emits periodic bone-15 effects while the owner stays in action 1/0x24 or 1/0x40 on clip 0xD0 |
| `Eff_SpawnJitterBurst7B` | Spawns a jittered burst of 0x7B child effects around pos with either random or offset delays |
| `Coll_FindNearestTriHit` | Finds the nearest two-sided triangle hit along from..to in list, writing hit, normal, and kind |
| `Char_StepDirectionalPose` | Evaluates all four directional pose track combinations and blends primary and secondary nodes |

Drafts that do not match the game yet: `Char_GetStrideFrame`, `Zone_Trigger`.

### [collision_proxies_f2.c](collision_proxies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CollisionProxy_ClearTouch` | Clears the touched zone's active byte (0x3C) |
| `Zone_StepShutterHitF2` | What a player does at a shutter or a lock zone they touch (row 13 of D_006D6D00): at a shutter (kind 2) the player starts door action 0x2A and the shutter's ... |
| `CollisionProxy_StartJobOnTouch` | When a player this machine controls touches the zone (row 6 of D_006D6D40), it starts job kind 9 in slot 8 with function Job_AskToResetSetCounter (D_00718824) ... |

Drafts that do not match the game yet: `CollisionProxy_LoadRoomRecords`.

### [contact_effect_spawners.c](contact_effect_spawners.c)

| Function | What it does |
|---|---|
| `Effect_SpawnTableHitWithSound` | Shows the effect for one kind of contact (a hit, a splash) and plays its sound |

### [contact_sweep_segment_f1.c](contact_sweep_segment_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Contact_SweepSegment` | Sweeps a segment tied to an owner against the room and the characters, ends it at the first hit and records the contact |

### [contact_sweep_segment_f2.c](contact_sweep_segment_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Contact_SweepSegment` | Sweeps a segment tied to an owner against the room and the characters, ends it at the first hit and records the contact |

### [contact_sweep_tracked_point.c](contact_sweep_tracked_point.c)

| Function | What it does |
|---|---|
| `Identity_S32` | Gives back v unchanged |
| `Identity_F32` | Gives back v unchanged |
| `Contact_SweepTrackedPoint` | Moves one hit point of an attack (a ball on the actor's body, or on one of its bones) from where it was last frame to where it is now, and tests that path: ... |
| `Contact_SweepSegmentWithMargin` | Tests one hit line of an attack (a line of len game units from a point on the actor's body or a bone) against the room grid, the room's triangles and then the ... |

### [effect_and_shot_tasks_f1.c](effect_and_shot_tasks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Pose_FallForward` | Per-frame task of a falling pose effect: the first step starts the fall (speed -2, the floor height under it); the second moves it forward by 1.5 times its ... |
| `Effect_SpawnAtTargetBone` | Starts effect 100 on the effect's target at a fixed offset turned by the target's yaw and carried by one of its bones (bone 14, or bone 21 when the target's ... |
| `func_00547E10` | Plays the effect's start sound once, then casts a segment 30 units down from the given position; on the first hit it marks the effect and starts the splash ... |
| `Effect_FollowHeldItemMuzzle` | Per-frame task: copies the held item's muzzle position and matrix each frame until the item is gone or its owner's flag 1 is set, then marks the effect done ... |
| `Effect_UpdateOnJoint` | Refreshes the matrix an effect follows from a bone of its target, samples each of its parts into the part flags, then steps its two render counters by 2 |
| `Char_PickFollowUpOrInterrupt` | Tells whether the character's action may move on: in step 2 or 5 a press of control 0x20 picks the next step (3 or 6 inside the motion's frame window, 10 or 11 ... |
| `Task_CopyMatricesScaledByFrame` | Copies the source character's matrix into the owner's two matrix slots, scaling the first by a factor that follows the owner's motion frame (motions 0x15E and ... |
| `Shot_Create` | Creates a shot for a character in the current room: it flies from the given matrix, position and angles for 180 frames |
| `Effect_WalkOnFloorWithFollower` | Per-frame task: the first step makes the follower effect (or frees itself when none can be made) and sets its timer; then every frame it moves by a fixed ... |
| `Shot_CreateSilent` | The same as Shot_Create but it plays no sound for the new shot |
| `Eff_SpawnBoneFollow65` | Spawns child effect 0x65 at the target enemy's bone offset (bone 14 or 21) and binds its matrix records |
| `Eff_StepBoneFollow65Children` | Emits child effects 0x66 at the work matrix offset and 0x67 snapped onto the floor beneath it |

### [effect_drops_and_sound_tasks_f2.c](effect_drops_and_sound_tasks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00553FE0` | Drops a thing straight down 51 game units a frame from below its owner (Effect_StartBelowActor sets it there on its first frame) |
| `func_005540D0` | Plays bank-2 sound 0x36 at its place each time something triggers it, at most once every 15 frames (half a second at 30 a second), and ends when its event flag ... |
| `func_005541A0` | Plays bank-2 sound 0x88 or 0x89, picked at random, at its place each time something triggers it, and ends when its timer (frames, 30 a second) runs out |
| `Task_SoundWhenEffectDrops` | A room sound task that follows an effect (found by its kind): each time the effect's height falls through the watched level, it plays one of two bank-2 sounds ... |
| `Task_SoundAtEffectStage` | A room sound task that follows an effect (found by its kind): while the effect's stage counter (bytes 0xF6) equals the watched number, it plays one of two ... |
| `Effect_Spawn41AtBone` | Starts effect 0x41 under a bone of an actor: at the bone's place across the floor, at the actor's own height, scaled by scale unless that is 1 |
| `spawn_surface_effect89` | Starts effect 0x89 on the water below a point: it looks down from 300 game units above the point for a floor of kind 0x81 (water) and, only if it finds water, ... |
| `Effect_SpawnTintedAtSurface` | Starts a tinted effect 0x1E on the water below a point, when the character stands no higher than the water: it looks down from 200 game units above the point ... |
| `Effect_StartScaledAndTinted` | Starts an effect as Effect_SpawnWithDelay does, then scales it when scale is not 1, and tints it when a tint is given (its fourth number, when not 1, sets the ... |
| `Effect_SpawnWithDelay` | Starts effect id at an offset from a matrix's place (no offset when ofs is NULL) |
| `Effect_StartPairAtPoint` | Starts effect 0x6D at a point and, with it, effect 0x75 (kind 0x35, run by Effect_UpdateFragmentShower), which waits a random 0 to 9 frames |
| `Effect_StartThreeAroundPoint` | Starts three effects at a point: 0x87 30 game units above it and two of 0x92 at it, the second held back for 3 frames (0.1 seconds) |

### [effect_starters_and_model_slot_raise_f2.c](effect_starters_and_model_slot_raise_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Raised` | Adds rise to height |
| `Char_StepScriptedMotionD9` | Plays one scripted motion of a character once (the motion D_007173A0 names, blended in over 10 frames) |
| `Char_PlayShortMotionThenStandF2` | Plays a short motion of a character (D_0023A7D0) with no blend and starts a counter of 15 frames (half a second at 30 a second; 30 in 60ths of a second) on ... |
| `Char_WalkToDoorSpotThenPlayMotionF2` | Walks a character to its standing spot in front of a door (Char_StepToDoorSpot), then plays a short motion there (D_0023A7D8), blended in from 16 frames back ... |
| `Effect_StartTurnedDelayed` | Starts effect 0x62 at a point, turned a random amount about the vertical axis, after life frames (30 a second), and scales it unless scale is 1 |
| `Effect_SpawnFromRequest` | Starts the effects a request names at its point: kind 0 the effect group func_005B2C80 starts (for life frames), kind 1 effects 0x81 and 0xC2 (the second 3 ... |
| `Effect_StartNearMatrixTowardCamera` | Starts effect 0x62 at a random point near a matrix (42 to 57 game units across, 109 to 140 up, turned with it), moved 30 game units toward the camera |
| `Effect_StartThreeGroundEffects` | Starts three effects 1 game unit above the floor below a point near a character (0x28 with a random spin, 0x29 and 0x2A), all lying flat (turned a quarter ... |
| `ModelSlot_RaiseAlongCurve` | A task that lifts one of the room's models (a model slot) along a curve of keys (D_0024A5F0, heights in game units against times in 60ths of a second, so two ... |

### [effects_npc_walk_and_room_cells_f2.c](effects_npc_walk_and_room_cells_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_U32` | Gives back v unchanged |
| `Identity_S32` | Gives back v unchanged, so the compiler keeps the order of loads the original has |
| `Identity_F32` | Gives back v unchanged, so the compiler keeps the order of loads the original has |
| `Effect_StartSplashOnFloorHit` | Part of an effect that falls (func_00547AA0 calls it each frame): on its first frame it plays its start sound once (timer3, a bank-12 sound); until it lands it ... |
| `Effect_UpdateSpinParticle` | Moves a spinning particle one frame: it turns, its offset from its base point turns with the spin angle, moves by its speed and speeds up |
| `update_camera_adjusted_effect` | The every-frame update of an effect whose parts lean toward the camera: on its first frame it shows at its offset; each frame it places its parts from their ... |
| `Enemy_RaiseEventFlagWhenTimeUp` | An enemy step (row 3 of D_007173F0) run every frame: nothing can hit the enemy, and its timer counts down (frames, 30 a second); once it has passed 0 it sets ... |
| `Enemy_ResetKindBAndEDelays` | Gives every enemy of type 0xB or 0xE in the room's pool (50 places) a delay of one second (60 divided by the frame step) |
| `Pose_LaunchArc` | An effect thrown in an arc at the target D_00476E08 (Shot_Update runs it each frame): on its first frame it faces the target, starts upward at 15 game units a ... |
| `func_005542A0` | A shot step (Shot_Update runs it each frame) that waits: after its wait (frames, 30 a second) it ends as soon as flag index of gWorldState.flags is set |
| `Enemy_IsTypeAllowed` | Whether enemy type id may appear in this scenario: its bit in D_00718200 |
| `DoorZone_TouchPrompt` | Runs when a character touches a door's zone (kind 4 of the zone table D_006D6D40) |
| `Model_AdjustRootY` | Keeps tall poses on the floor: when a character's head bone is higher above their feet than a limit (D_00239E8C), it lowers the model's root bone by the ... |
| `Room_ClearUnusedScratch` | Clears 12 bytes of its own that nothing reads, so it changes nothing in the game |
| `Room_FillCellsByDifficulty` | Fills the 128 by 32 cells of the room work area (D_00470090.cell) with the value the difficulty table D_007253B0 gives for the current difficulty |
| `Contact_SweepTrackedPoint` | Sweeps a point on an actor's skeleton from where the contact record last saw it to where it is now, against the other actors and then the room |
| `Effect_SpawnSurfaceEffectAtBone` | Starts surface effect kind on the floor under bone node of a character's model: mode 0 only on a floor of collision kind 0x81, mode 1 on any floor |

### [effects_pools_and_room_camera.c](effects_pools_and_room_camera.c)

| Function | What it does |
|---|---|
| `Room_StartEffectSet` | Makes the room effects of scenario 1's room 23 (mode 0: Effect_SpawnRoom17Scrollers) or room 20 (mode 1: Effect_SpawnRoom14Followers) |
| `Effects_EndFlaggedEffects` | Sends every room effect with the end flag (0x20000) to its last step (2), so it goes away |
| `Effect_WaitThenShow` | Each frame of an effect waiting to appear: counts its wait (timer0, frames, 30 a second) down, then shows it and runs its first moving step (step 2) |
| `Char_StartStepD9` | Puts the character in action 1, step 0xD9 and saves where it starts (what the step does is not known yet) |
| `Char_StartStepDASynced` | Puts the character in action 1, step 0xDA, saves where it starts and tells the other players' machines (update kind 3) |
| `Char_StartStepDB` | Puts the character in action 1, step 0xDB and saves where it starts (what the step does is not known yet) |
| `Char_StartStepDCSynced` | Puts the character in action 1, step 0xDC, saves where it starts and tells the other players' machines (update kind 3) |
| `Char_StartStepDFSynced` | Puts the character in action 1, step 0xDF, saves where it starts and tells the other players' machines (update kind 3) |
| `Char_PlayShortMotionThenStand` | Every frame of a short action: plays the animation D_0023A7D0 with no blend, waits for it to end, then stands the character (the standing animation blended in ... |
| `Char_WalkToDoorSpotThenPlayMotion` | Every frame of an action at a door: walks the character to its spot in front of the door (Char_StepToDoorSpot), plays the animation D_0023A7D8 there, then ... |
| `Char_WalkToSpotThenHoldMotionWithFlag` | Every frame of an action at a spot (others see motion kind 0x10): walks the character there (unless it is within 40 game units), slides it into place over 10 ... |
| `Room_ModelOfTableEntry` | Returns the room model number for entry id (below 16) of the room data's first table; 0 for a higher id |
| `Shot_Alloc` | A new (cleared) shot with its place in the pool, put last in the list, or first when last is 0; NULL when none is free |
| `Shot_HideAndFree` | Hides a shot (active and visible off) and gives it back to the free shots |
| `Shot_ShowOnFirstFrame` | The first frame of a shot's object (Shot_Update): shows it; later frames do nothing |
| `JointEffect_Update` | Ends the fade of a joint effect when its owner is gone (JointEffect_FadeOutWhenOwnerGone), then runs the effect's step |
| `JointEffect_UpdateParts` | Updates the parts of an effect on a joint and moves it to its last step once they are through |
| `Char_ItemStep8ZoneCheck` | A control check for step 8 of action 2 (holding an item ready): answers 1 when the player character steps into a zone or goes idle (Char_CheckZonesAndIdle), ... |
| `Char_ItemStep12ZoneCheck` | The same check as Char_ItemStep8ZoneCheck, for step 12 of action 2 |
| `Char_FindItemPlaceByCount` | Finds which of a character's four item places holds a given item with the smallest count (mode 0) or the largest (mode 1), leaving out counts of 0; returns ... |
| `Job_IsOtherPlayerInStepC5OrC8` | Tells whether another active player is in action 1, step 0xC5 or 0xC8; always 0 for a job whose first argument is 10 |
| `PoseJob_Run` | Runs a pose job's step; the job is cut short when the control lock is set |
| `PoseJob_Start` | A pose job's first step: goes to step 1, with step 3 to go back to, and gives the character reaction 5 |
| `Job_FadeRoomModelsByEvent` | A job that starts room model fades for an event scene: for event 0x2F (47) fade 1 (ends at event flag 0x12D); for event 0x29 (41) fade 0 (flag 0x130) or fade 2 ... |
| `SlidingModel_Update` | Each frame of a sliding room object (a moving wall or shelf): runs its step (one of six, by act[1]), then pushes anything touching it out of its rectangle (x ... |
| `SlidingModel_FinishCycle` | A sliding room object's last step: clears event flag 0x60 if set, plays sound 0x7B where it is and goes back to action 1 (waiting) |
| `EnemySet_SendEvent49` | In an online game, tells the other players about an enemy set (event 0x49), unless it is scripted |
| `Job_EndKind20` | A job step that ends the job (only calls Job_Clear), the entry for job kind 20 |
| `Job_SendKind3ToStep7` | Sends this console's player's job of kind 3 to step 7 (Job_SetStepOfOwnJob) |
| `Job_SendOwnKind4ToStep5` | Sends this console's player's job of kind 4 to step 5 |
| `Job_EndRegistered` | A job step that ends the job (only calls Job_Clear), for a second job kind |
| `Char_StartPush` | Sets a push that moves a character to a point over a number of frames (at least 1), with no movement or turn per frame yet |
| `Camera_AskForKind5View` | Asks for the room camera's kind 5 view, which starts on the next frame: a height curve (bank b of D_0023A91C, scale d) that RoomCamera_UpdateOverride hands to ... |
| `RoomCamera_ClearOverrides` | When an event scene loads (Msg_LoadResources): forgets the two camera records RoomCamera_RememberRecord keeps, ends the forced camera's time and clears the ... |
| `RoomCamera_RememberRecord` | Keeps an event scene's camera record in one of two places, by its byte 1 (0: the first) |
| `CutWork_Clear` | When an event scene loads (Msg_LoadResources): clears the event camera's work (gMsgCut) |
| `Zone_SetRoomBitOnEntry` | A zone's function: a player's character that steps in sets the room flag bit that the zone names, when its id is 0 |
| `Zone_SetOrClearRoomBit` | A zone's function: sets or clears the room flag bit that the zone names (by the zone's value) and turns the zone off unless it is marked to stay on |
| `Zone_TurnOff` | A zone's function: turns the zone off, so it does nothing more |
| `Char_StartStepF` | Puts the character in action 1, step 0xF without saving where it starts |
| `Char_OrMotionTrackEvents` | Sets event flags on the first two motion tracks of a character: the low four bits of the byte go to the first and the high four to the second |
| `func_005A7D30` | Each frame of an orange light (create_orange_light_task) tied to a character: ends it once that character leaves action 2, step 0xB, then runs the flicker step ... |
| `func_005A7D70` | Each frame of an orange light from construct_actor_surface_tagged_orange: only runs the flicker step (Task_FlickerThenFadeLight) |
| `Task_FlickerThenFadeLight` | The step of a flickering light (from func_005A7D30 and func_005A7D70): for 22 frames (about three quarters of a second) its red and green swing with a sine of ... |
| `RoomCamera_RunItemOrDoorView` | Each frame, holds the room camera on this machine's player: behind and turning with the character while it uses an item (kind 1), or looking through the door ... |
| `SoundSlot_Alloc` | Takes a cleared sound slot from the free ones and links it in (at the front when `at` is 0, else at the back); NULL when none is free |
| `Effect_Spawn62AtPoint` | Makes effect 0x62 (98) at pos and marks it (flag 0x80) |
| `Effect_FindFirstOfKind` | Answers the first effect of kind kind in the first effect list (gRenderWorkHead[0]), or NULL. Nothing in our C calls it |
| `Char_ItemActionBlocked` | Tells whether a character cannot do an action now (what: 1 pick up, 3, 9, 6, 7): its status forbids it, it is not standing, or it is too busy to use an item ... |
| `set_control_gate_4bae8d` | Sets D_0048C01D to 1, which makes the item-text job end early |
| `Char_StartStepFByTable` | The same code as Char_StartStepF (action 1, step 0xF, start not saved), a second copy for another table |
| `Char_StartStep8` | Puts the character in action 1, step 8 without saving where it starts |
| `Char_SetPartOpacity` | While a character is drawn (Actor_DrawByKindF2): when the model part being drawn is the one the character names (its byte at 0xCA0 in File 1, 0xCBA in File 2; ... |
| `func_005E8600` | Empties the list of the room objects' collision triangles before the room's grid fills it (Grid_SetUpRoom, Grid_AddAllCollision) |
| `Enemy_Wither` | While its enemy set is flagged to wither, an enemy that is standing (action 1, or action 2 at step 7) loses 5 health a frame; when that would kill it, and this ... |
| `Overlay_EmptyStub` | Does nothing; a function table points at it |
| `Zone_StepShutterHit` | A zone's function, when a player touches a shutter or a lock: a shutter (kind 2) gets 200 lock points and the player's door action 0x2A. A lock (kind 6) loses ... |
| `Task_StepCamHeightCurve` | Each frame of the camera kind 5 view (from Camera_AskForKind5View): after its wait, moves the camera's height (gCameraPos[1] and [4]) along the key curve ... |

Drafts that do not match the game yet: `RoomCamera_UpdateOverride`.

### [empty_job_slots_f2.c](empty_job_slots_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_EndAtOnceA` | Ends the job at once (Job_Clear), so a job of this kind does nothing |
| `Job_EndAtOnceB` | Ends the job at once (Job_Clear), so a job of this kind does nothing |
| `Job_EndAtOnceC` | Ends the job at once (Job_Clear), so a job of this kind does nothing |
| `EffectJob_EndAtOnce` | Ends the job at once (Job_Clear), so a job of this kind does nothing |
| `ScenarioTask_RunTypeHandlerA` | Runs the function for the task's type from jtbl_0074EE20 |
| `Job_EndAtOnceD` | Ends the job at once (Job_Clear), so a job of this kind does nothing |
| `Job_EndAtOnceE` | Ends the job at once (Job_Clear), so a job of this kind does nothing |
| `ScenarioTask_RunTypeHandlerB` | Runs the function for the task's type from jtbl_00750F80 |
| `Job_DoNothing` | Does nothing: the function of job kinds that need none (kind 0 of D_00751090 and kinds 0 to 5 of D_007510B0, which Job_DispatchC runs) |

### [enemy_frames_and_small_tasks_f2.c](enemy_frames_and_small_tasks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_RunFrameByAction` | The every-frame update of one kind of enemy (row 23 of the enemy update table D_006D7110, which Placement gives it by type): it measures the distance and angle ... |
| `func_00548D70` | Switches an enemy to a new action (state), remembers the old one and clears the steps |
| `Enemy_TickWaitAsRoomOwner` | Action 2 of one kind of enemy (row 2 of D_007173F0, which Enemy_RunActionTableAndTell runs every frame): nothing can hit it; only the machine that owns its ... |
| `Item_RunTextTask` | The job of a special item's text (D_00718820): while it runs it waits when the player is busy and keeps the player in reaction 5 |
| `func_00590380` | Finds the character's job that runs Job_RunClaimSteps (the job function in D_00718828), marks it (unk7) and runs one more step of it (func_00590010) |
| `CollisionProxy_DoNothingForType10` | Does nothing: it is the handler of collision stand-in type 10 (row 10 of D_006D6D00) |
| `func_005A90B0` | Runs Task_FlickerThenFadeLight on the task it is given |
| `OwnerTimer_Task` | A task that counts down the allowance of its owner's kind (D_3134E4, one count a frame) and ends one frame after it runs out |
| `Enemy41_PlayMotionEventsF2` | Plays what goes with each motion of enemy type 41 (caprado's notes call it the Tyrant; not confirmed) as the listed frames of the motion pass: sounds, varied ... |
| `Enemy_IsRoomOwnedHere` | Tells whether this machine runs the enemy (Enemy_IsRunByThisMachine) |
| `Enemy_HideAtStart` | Action 1 of one kind of enemy (row 1 of D_00750340, which Enemy_RunFrameSavingPlace runs every frame): on its first frame it hides the enemy, turns off its ... |

### [enemy_messages_knockback_and_motions.c](enemy_messages_knockback_and_motions.c)

| Function | What it does |
|---|---|
| `Enemy_SendChangedMessage` | In an online game, tells the other players about an enemy (event se; 0: none) when its message has something new |
| `EnemySet_MoveThroughLinkAndTell` | Moves an enemy's set entry to the room and place a door link leads to (a point of that room's route, or where it was when there is none) and tells the other ... |
| `Enemy_TellOthersFlag` | In an online game, queues a four-byte message (3, m) about an enemy set for this machine's player, unless the enemy is scripted |
| `Enemy_SendScenarioMessageOnce` | Once for each enemy (when its enemy set is run by this machine), tells the other players one of four messages (0 to 3) taken from a table for the scenario |
| `Knockback_StartRandomPair` | Sets up an enemy's two knockbacks (a push that fades out) to start in 2 frames (divided by the frame step), with arguments from one of the four pairs in args ... |
| `Quat_AlignToAxis` | Builds the turn that lines a direction up with a fixed axis: kind 1 is one turn, kind 2 two turns multiplied together, any other kind is no turn |
| `Quat_FromDirections` | Builds the turn that carries direction a onto direction b (from the normalised sum of the two, their outer and inner products) |
| `Enemy_HasTouchedCharacter` | Tells whether the character that an enemy has touched still exists (the second one it touched, or the first when there is no second) |
| `Enemy_StartMotion` | Starts row motion of an enemy type's motion table on every animation layer: the row gives the motion set and the motion each layer plays (one for layer 0, one ... |
| `Enemy_StartMotionOnTrack` | The same as Enemy_StartMotion, but on one animation layer only (layer) |
| `Enemy_StartAction1ByOnline` |  |
| `Npc_MayInteractWith` | Tells whether enemy t notices victim p: not while t is in action 2 or p is out of the fight (when p is down it forgets p), nor while p is in some motions; ... |
| `Enemy_GetScale` | Gives an enemy's size, the scale of its variant |
| `Enemy_StartReactionTimer` | Starts the timer of an enemy's reaction: online, when another player runs the enemy, its enemy set's timer restarts by difficulty (plus 2 up to 255); otherwise ... |
| `Enemy_StartReactionTimerAtStep` | The same as Enemy_StartReactionTimer, but it keeps the given step instead of the current one |

Drafts that do not match the game yet: `Enemy_RunKnockbacks`.

### [enter_steps_and_enemy_frames_f2.c](enter_steps_and_enemy_frames_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_PlayOrContinueMotion` | Starts a motion on every track of the actor, blended over 10 frames, unless it is already playing; then it just moves the animation on |
| `Pos_AdjustForFloorBand` | Answers in out where a character moving from ref to pos ends up: pos, unless the room's objects are placed and ref is 50 to 250 game units above the floor mark ... |
| `Reaction23_EnterStepDA` | Reaction 0x23: puts the character into step 0xDA of action 1, saves where it starts and sends its state to the other players |
| `Reaction16_EnterStepDC` | Reaction 0x16: puts the character into step 0xDC of action 1, saves where it starts and sends its state to the other players |
| `Char_ChooseNoActionInStepDF` | The control check for step 0xDF of action 1: never starts another action (answers 0) |
| `func_00554250` | Each frame of a shot (Shot_Update): when it touched something, or its time (timer0, frames, 30 a second) runs out, marks contact flag 1 and gives the shot back ... |
| `GammaHunter_EnterStep7` | Puts the Gamma Hunter in action 1, step 7 |
| `Enemy16_EnterStep7` | Puts an enemy of type 16 in action 1, step 7 |
| `Player_IsBusyOrFlagged` | Answers 1 while our player is held still: its status has bit 0x4000000 or func_0058EBD0 answers 1 |
| `func_0058EBD0` | Answers 1 when the game byte gGame.unk1E[0] is set or our player is frozen (status bit 0x8000000) |
| `EnemySet_StepCounter` | Moves a counter of the enemy set of the enemy the zone touch records up (1) or down (0) by one, unless the counter is unused (0xFF) or a game byte is off |
| `Job_PlaceCharacterAtStandPoint` | A job that, once, gives the character the place to stand and the heading of its entry in the table, and then sends the character's reaction for that entry |
| `func_00590010` | Completes an interaction job |
| `Job_IsOtherPlayerBusy` | A job test: returns 1 when args[0] has bit 0 set and another player is in action 1, step 0xC5 or 0xC8; otherwise 0 |
| `Scenario_RunSpecialStep` | Runs the extra step that some scenarios have: the actor event record in Desperate Times, and a helper in the three elimination scenarios |
| `func_00595390` | Starts the task Task_ShakeCameraByKeys with the four numbers (a camera move: the animation-frame camera shakes and the scripted camera steps call it), and sets ... |
| `TentacleTip_StartBaseMotion` | Starts the tentacle tip's base motion: motion 0xB from frame 50 when it is down (action 4), otherwise motion 0 |
| `TentacleTip_PickTarget` | Each frame of the tentacle tip's moving steps: looks for a target within 250 game units (0xFA) and for the nearest player; answers 1 when either finds something |
| `TentacleTip_EnterStep7` | Puts the tentacle tip in action 1, step 7 |
| `Enemy32_EnterStep12` | Puts an enemy of type 32 in action 1, step 0x12 |
| `Dog_EnterStep8` | Puts the dog (and type 65, which shares the slot) in action 1, step 8 |
| `Enemy30_EnterStep8` | Puts an enemy of type 30 in action 1, step 8 |
| `Actor_StartBoneEffectOnFrame` | Starts effect 0x41 at bone 5 of the actor when its animation passes frame frame this step |
| `Licker_EnterStepF` | Puts the licker in action 1, step 0xF. The game runs it from gEnemySlideStarts (one entry per enemy type) |
| `Reaction24_SetCommandFlag` | Reaction 0x24: sets bit 0x1000 of the actor's command flags (unkBB8) |
| `Reaction28_SetCommandFlagAndMark` | Reaction 0x28: sets bit 0x1000 of the command flags and the mark byte at 0xBE8 |
| `GiantSpider_EnterStep8` | Puts the giant spider in action 1, step 8 |
| `Enemy_RunFrameByActionWithMessage` | Runs one frame of this enemy: sets its flags, runs the handler for its action and sends the action it chose to the other players |
| `Enemy_StartHiddenWithOneHealth` | The enemy's first action: it starts hidden with one health, and its timer runs out after one update |
| `Enemy_RunStepA` | Each frame: runs the enemy's step from the table at jtbl_24A19C. The game runs it from an action table |
| `Enemy_WaitForTarget` | While this console runs the room and the step is 0, counts down a wait (frames, 30 a second) |
| `Enemy_RunStepB` | Each frame: runs the enemy's step from the table at jtbl_24A1A0 |
| `Enemy_RunStepFlagged` | Each frame: sets dead flag 0x10 of the enemy's set and runs its step from jtbl_24A3E4 |
| `Enemy_RunStepUnhittable` | Each frame: makes the enemy unhittable (flags 0x209, no-hit forever) and runs its step from jtbl_24A3E8 |
| `Enemy_ChooseStepNearPoint` | When an enemy comes back after a fall (Enemy_ReappearAction): remembers its action and step, then picks a step of action 1: 2 once event flag bank 6 bit ... |
| `Enemy_SwitchAction` | Saves the enemy's action and step, starts the given ones with their timers and tells the other players |
| `Enemy_ReadTargetForMatch` | Reads the enemy's target and a byte and does nothing else |
| `Enemy_ResetTimersForAction` | Clears the enemy's two timers; in action 1 it then sets a random wait (Enemy_RandomWaitFrames) at step 0, or 3 seconds (90 frames) at step 1 |
| `Enemy_RunFrameFlagged` | Every frame of this enemy: moves with flag 1 only, cannot be hit or aimed at (0x209), and runs its action from jtbl_0074E9E0 |
| `Task_StartTableEffect` | A scenario task (scenario_callbacks_f2.c): starts the effect of row unk4 of the table D_0074FEE0 (16-byte rows), with its own number, 0x27 and 2.0, then ends |
| `Enemy_Hide` | Hides the enemy (not drawn) |
| `apply_variant_e_deltas` | Every frame for a crow or a falling enemy (Crow_Update, Enemy_RunFrameSavingPlace): builds its matrix from its three angles, moves it by its local push (turned ... |

### [event_jobs.c](event_jobs.c)

| Function | What it does |
|---|---|
| `Job_EnemyInZoneEvent` | A room job that waits for the room's zones, then looks once: when an enemy of thing kind 1 stands in the zone of kind 3 whose number is the job's event flag, ... |
| `Job_RandomSoundEvent` | A room job: once its flag (args[1], in gWorldState.flags) is set, one time in 16 it plays bank-2 sound 0x85 or 0x86 and sets player flag 0x32 (when args[4] is ... |
| `Job_SoundPairEvent` | A room job: once event flag 0x6D is set (flag bank 6, word 3, bit 0x2000) it plays bank-2 sound 0x35, then 20 frames later (two thirds of a second) sound 0x36, ... |
| `run_active_jobs` | Runs every active job once: the 10 job slots of list 0 and, offline, those of lists 1 and 2 too, with gGame.playerNo set to the list's player while they run (0 ... |
| `install_job` | Starts job slot slot with function fn and kind kind: offline in the given player's list, online in ours (list 0, our player number) |

### [fall_stand_and_motion_steps_f2.c](fall_stand_and_motion_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Pose_FallForward` | A thing that tumbles forward and falls to the floor (a shot step: Shot_Update runs it every frame) |
| `Char_StartStanding` | Puts a character back to standing: action 1, step 0, with the standing motion (0x2050) blended in over 10 frames (a third of a second) |
| `Sound_StepPositional` | A task for a sound that sits at a place: on its first frame it starts bank-2 sound id at the loudness and left-right balance that place gives for the listener; ... |
| `Variant_KeepOrPickMotion` | Starts a motion from frame start, blended over 10 frames when the enemy is in action 1 (none otherwise), or, when that motion is already playing, moves it on ... |
| `Enemy_PlayMotion2Step` | An enemy step: on its first frame it starts motion 2 (Enemy_PlayOrContinueMotion), then moves the motion on one frame each frame |
| `Enemy_PlayOrContinueMotion` | Starts a motion for an enemy, blended in over 10 frames times gFrameStep (none in action 0), or, when that motion is already playing, moves it on one frame |
| `Enemy_RunFrameSavingPlace` | The every-frame update of one kind of enemy (row 43 of the enemy update table D_006D7110): nothing can hit it and it is not put on the floor; it saves where it ... |

### [floor_effects_and_bone_points.c](floor_effects_and_bone_points.c)

| Function | What it does |
|---|---|
| `spawn_surface_effect89` | Starts effect 0x89 on the water below a point: it looks down from 300 game units above the point for a floor of kind 0x81 (water) and, only if it finds water, ... |
| `spawn_surface_effect1e` | Starts a tinted effect 0x1E on the water below a point: it looks down from 200 game units above the point for a floor of kind 0x81 (water), starts the effect 3 ... |
| `spawn_scaled_effect_by_table` | Starts the effect that row index of D_006D7D08 names at a point, scaled unless scale is 1, and plays the bank-2 sound beside it in the row (-1: none) |
| `spawn_fade_effect51` | Starts effect 0x51 at a fixed offset (D_006D7DF0) from a room model, which fades away once event flag flag is set (Effect_UpdateThenFadeOnEventFlag), and plays ... |
| `camera_halfspace_ramp` | Answers how strongly to show something at a point by its distance from the camera: 0 when the point is behind the camera or nearer than near, 1 beyond far, and ... |
| `spawn_yaw_effects_72_73_74` | Starts three effects 2 game units above an actor, turned to its heading: 0x72, 0x73, and 0x74, which lies flat (a quarter turn about x, 0x4000 of 0x10000) and ... |
| `create_random_surface_mark` | Lays a mark on the floor (effect 6) where an actor stands, turned by a random number of quarter turns, unless the actor is below a water surface ... |
| `set_head_node_height_by_mode` | Sets the height of bones 24 and 26 of a character's model by mode, from its height table (Kevin's D_006D75A0, everyone else's D_006D75D0): 0 and 3 the first ... |
| `average_joint_points` | Finds the middle of up to two points fixed to a character's bones: each offset is turned by its bone's matrix and moved to the bone; a bone number below 0 is ... |

### [follow_tasks_f1.c](follow_tasks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Task_PlaySoundAtFollowedPart` | Task that finds the room part of its kind and, while that part's value stays at or above a threshold, plays one of two sounds (picked at random) at its ... |
| `Task_TurnRoomModelWithOwner` | Task that turns a room model's pose 1/256 of a turn a frame in the direction its owner's value asks (1 one way, 2 the other), places it at the slot's table ... |

### [func_005E30B0_f1.c](func_005E30B0_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_ResetStep` | On its first step resets an enemy with its first motion: white, on the route node nearest to it, its enemy set's bytes set again, the others told; then starts ... |

### [hide_actor.c](hide_actor.c)

| Function | What it does |
|---|---|
| `Enemy_HideAndZeroHealth` | Hides the actor and its shadow, clears four of its bytes and takes its health |

### [item_and_owner_effects.c](item_and_owner_effects.c)

| Function | What it does |
|---|---|
| `Effect_NewPoisonEffect` | Starts the effect a poisoned player carries (effect 7, kind 0x15): it waits 0 to 15 frames, then Effect_SpawnUnderOwnerPeriodically runs it every frame |
| `Item_SpawnPickUpEffect` | Starts the effect that some items carry where they lie, on the item's model: the Firebomb (ITEM_FIREBOMB), thing 0x3200, the Pesticide Spray, the Flame Spray ... |
| `Actor_StartFollowEffect` | Starts effect n that follows an actor (kind 0x32, run by Effect_SpawnCharacterSplashes), except for the forms of thing kind 1 flagged in their table |
| `Effect_InitOwnerEffect` | Sets an effect up as one of an owner's model-tint effects (kind 0xF): row k of D_006D5660 gives the effect and its flags, b is its form, and JointEffect_Update ... |
| `Effect_HoldThenFree` | On its first frame it takes its owner's position as its own, then after 10 frames (a third of a second) it ends |
| `Effect_OffsetThenCountdown` | On its first frame it moves 400 game units back along z; after that its timer goes down one a frame while byte 0x116 is clear |
| `Effect_StepOrangeLight` | On its first frame it hides itself, starts effect 0x55 at its place and the orange light task there for its owner (create_orange_light_task); 75 frames later ... |

### [item_follow_bone_basis.c](item_follow_bone_basis.c)

| Function | What it does |
|---|---|
| `Item_FollowBoneBasis` | Keeps an item's model in a character's hand: it takes the bone's matrix (with its size taken out), adds a fixed offset (D_006D7918) scaled by the character's ... |
| `Task_MoveItemAlongKeyCurves` | Callback task of a motion of character 2 (action 1, step 0xB6 or 0x40, motion 0x125): creates item object 0x193 at an offset turned to the character's facing, ... |

### [item_use_and_interaction_jobs.c](item_use_and_interaction_jobs.c)

| Function | What it does |
|---|---|
| `tick_surface_mark` | Keeps an effect for 240 frames (150 in File 2), lowers its fade value to zero over the next 60 frames, then frees it |
| `Effect_RunStepOrEndIfTargetGone` | Runs an effect's current step; when the effect has no target, or its target is in another room, it first goes to step 2 and clears a flag byte on the target |
| `Effect_ShowAndRunStep1` | Shows an effect, starts its step 1 and runs it |
| `resolve_scenario_callback_pointer` | Returns the entry of the current scenario's callback table for the given index, or NULL for a scenario without a table |
| `Material_AnimateFrames` | Flips a material's texture through a run of pictures, holding each picture for a set number of frames |
| `Effect_RunStepByType` | Runs an effect's current step from the table for its type |
| `Effect_StartWithNoMotion` | Shows an effect, clears its movement, loads its time from its data and runs step 1 |
| `Effect_SpawnFloorBurst` | Creates a burst effect at a point, then drops the point down to the floor and emits a short delayed burst there |
| `Effect_InitScaledAndTinted` | Fills in an effect of type 13 from a parameter block: its scale, then an optional new tint and size |
| `Zone_FindContainingPoint` | Returns the data of the newest zone of kind 12 with this key when the point is inside it, else NULL |
| `Shot_Free` | Gives a shot back to its pool of 64 and unlinks it from the active list; returns 0 when the pool is already full |
| `Shot_FreeWhenHit` | Waits until a shot has finished its work, then marks it done and gives it back to its pool |
| `JointEffect_FadeOutWhenOwnerGone` | Starts a 30-frame fade of an effect on a joint of a model when its owner is gone, dead or no longer the one it was made for |
| `Char_RunItemActionStep` | Runs the step of a character's action 2 (using an item) that its current step number names, unless a motion change is waiting |
| `Char_ItemStepReady` | Step 0 of action 2: reads the kind of the held weapon, then uses it on the use control or starts the character's own action on the other |
| `Char_ItemStepRepeatUseBroad` | Stops a weapon that is used repeatedly (such as automatic fire) by going to step 8 when its control is let go or its item runs out; otherwise any of a wide set ... |
| `Char_ItemStepRepeatUseNarrow` | The same as Char_ItemStepRepeatUseBroad, but only the use controls interrupt |
| `Char_ItemStepLeaveOnControl` | Lets a character leave using an item: a zone action or a reload ends the step, and a held movement control sends the character back to action 1, step 0 |
| `Char_StartOwnSpecialStep` | Starts the character's own special action of action 2, one step for each character (steps 20 to 27 in File 1, 30 to 37 in File 2) |
| `Char_EndItemUse` | Ends using an item: the character of this machine's player (and partners) goes to action 2 step 1, or to step 9 when the weapon has flag 2; other players' ... |
| `InteractionJob_Run` | Runs the step of a character's interaction job; ends the wait when the character has the end flag, and records whether the character is a real player or a ... |
| `InteractionJob_Start` | Starts an interaction job at step 1, with step 5 to go back to, and starts reaction 5 for the character |
| `Job_End` | Completes an interaction job |
| `InteractionJob_WaitForClaim` | Waits for an interaction job's timed claim to resolve, then clears its flag and ends the job; while it waits it asks again every 300 frames |
| `InteractionJob_Cancel` | Ends an interaction job: clears its flag, releases its claim and clears the job |
| `InteractionJob_ResumeOrCancel` | Moves an interaction job on to its saved step while the character is still valid; otherwise clears its flag, releases its claim and ends the job (in File 2's ... |
| `InteractionJob_FinishForPlayer` | Finishes this player's interaction job when it is the one of kind 6 in the third job slot, marking it as answered |
| `Job_SpawnPoseShot` | Creates a pose shot at a fixed place and ends the job |
| `Job_SpawnListedEffects` | Makes the effects that the job's five numbers name (0: none) from three tables, then ends the job |
| `Job_FinishPose` | Ends a pose job: starts reaction 0 for the character when needed, clears the job's two player flags and frees the job |
| `PoseJob_FinishForPlayer` | Finishes this player's pose job when it is the one of kind 12 in the first job slot, marking it as answered |
| `PoseJob_ResumeOrCancel` | Moves a pose job on to its saved step while the character is still valid; otherwise clears the job's two flags and ends it |
| `CameraJob_Finish` | Ends a job that forced a room camera: releases the camera when it is the job's own, clears the reaction of this machine's player and the job's player flag |
| `str_play_sub` | Shows the first n (one or two) lines of tbl as text, for msg frames |
| `start_sliding` | Action 1 of the sliding model (sliding_model_f1.c): waits until the room's switch starts it, then starts a slide |
| `Enemy_StartKind34Action` | Sends the first enemy of type 52 into action 2, step 3 for 45 frames when this machine runs it, and tells the other players |
| `EnemySet_MoveAndTell` | Stores a new position in an enemy set; in an online game it also tells the other players (event 0x35), unless the enemy set is scripted |
| `write_record_position_flag` | The same for the position and the enemy set's hidden step, with event 0x4C |
| `EnemySet_SetPoseResetAndTell` | The same for the position, health and two flag bytes, with event 0x4D; for enemy type 1 with its flag set it also clears the enemy set's wait byte |
| `write_record_pose` | The same for the position, health and two flag bytes, with event 0x4E |
| `write_record_position_flags` | The same for the position and two flag bytes, with event 0x4F |
| `EnemySet_MoveToRoomAndTell` | In an online game, stores a position, room and flag in an enemy set that this machine runs, tells the other players (event 0x33) and brings the live enemy up ... |
| `Enemy_AlignToFloorByType` | Sets an enemy upright on the floor below it and moves it, by a function of its own type (the licker, giant bee, giant spider and two more) |
| `Job_SpawnEffectsOnPlayer` | Spawns a group of contact effects at a fixed place on the selected player's character and ends the job |
| `Job_SetPlayerFlagAfterRandomDelay` | Waits for one of eight random times and then sets a player flag; a time of 0 ends the job without the flag |
| `Job_SetStepOfOwnJob` | Sets the step of this machine's player's first active job of a kind that still runs that kind's own function |
| `Job_ForceRoomCameraUntilReleased` | Forces a room camera (the job's first argument) and holds it until another part of the game clears a flag, then releases it and ends the job |
| `Zone_MarkUsedAndFlagPlayer` | A zone's function: marks the zone as used and, for this machine's player, records it in the room's flags and flags the character |
| `Zone_PlayCenterSound` | Plays a zone's sound at the middle of its box and clears the zone's flag, when its information says it is a sound zone |
| `Char_SetRenderOffset` | Moves a character's render matrix up by the first or second of two stored heights |
| `Char_StartOverrideMotion` | Replaces the standing and walking motions by one motion and the running and turning ones by another |
| `Task_KeepItemInHand` | Keeps an item shown in the hand of its owner while the timer runs and the owner stays in one of four steps of action 1; then frees the item and the task |
| `ShotPool2_Release` | Gives a sound slot back to its pool of 64 and unlinks it from the active list; returns 0 when the pool is already full |
| `trace_contact_surface` | Traces the segment through the first collision grid and then, up to that hit, the second one |
| `Effect_SpawnContactByKind` | Makes the contact effect of a kind (1 to 12; none for 0, 9 or above 12) at pos, following m: plain effects 0, 0x84 or 0x2A, effect 0x66 or (at a random size of ... |
| `Effect_NewHiddenPerPlayer` | Makes one hidden effect of kind 23 for each player's character |
| `Effect_SpawnCeilingDebris` | The debris an alpha hunter brings down as it drops into the room: effect 0x7D 100 units above it after a delay, and 8 pieces of 0x7E, each 120 units above it ... |
| `Effect_SpawnDoorBreak` | A door breaking: on the room model's matrix, effect 0x54 at D_006D7DE0 (turned with it), effect 0x52 100 up with its sound 0xBC there, and ten pieces of effect ... |
| `Effect_SpawnWithCounter` | Makes effect number id on a matrix at an offset (or at its middle) and sets its counter |
| `Char_TooBusyToUseItem` | Tells whether a character is too busy to use an item: not in action 1, or in one of ten steps; a partner in an offline game is free in steps 0 to 11 |
| `Actor_PlaceFromRoomData` | When the room matches, places the actor from the room data of the given kind, then stores the room id and refreshes the actor's room |
| `Job_RandomizeEightFlags` | Picks one of 22 8-flag scenario presets (0x1F2..0x1F9), sets player flag 0x5E, and sets one of 0x20..0x23 |

Drafts that do not match the game yet: `Map_AddTileSprite`, `CodeInput_EditDigits`, `Job_SpawnEffectOnRoomPlayers`.

### [job_ask_to_use_item_f2.c](job_ask_to_use_item_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_SkipToEnd` | Takes the job to its last step, unless it is at the one that says yes |
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_AskThenUseUpItem` | Asks the player; for a yes it sets its flag and uses up the item, for a no, or when its event flag is set already or the player is held, it takes its flags back |

### [job_spawn_effect_list_then_sound.c](job_spawn_effect_list_then_sound.c)

| Function | What it does |
|---|---|
| `Job_SpawnEffectListThenSound` | Spawns an effect at a table spot for each of the job's five numbers that is set (1 based), plays sound 165 and ends the job |

### [light_puzzle_and_blink_jobs_f1.c](light_puzzle_and_blink_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StartAction1Step37` | Puts a character in action 1, step 0x25, from its first piece |
| `Job_ClearViaTableEntry` | Ends the job at once (Job_Clear) |
| `Job_BlinkModelPairs` | A room job for args[2] pairs of room models (numbered from args[3], two each) |
| `Job_RunLightPuzzle` | The 4 by 4 light puzzle: 16 lights on a room model (style slots 3 to 18) |

### [linked_sequence_actor_f1.c](linked_sequence_actor_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `follow_linked_sequence_actor` | A cocoon's part that follows the actor in unk24 (Cocoon_RunEventAction runs it every frame) |

### [model_bones_and_leg_chains.c](model_bones_and_leg_chains.c)

| Function | What it does |
|---|---|
| `compose_model_node_matrix` | Works out where one bone of a model is in the world (its matrix: the numbers that place, turn and size it) from its parent bone's: its own size (bytes 0x104 ... |
| `update_model_hierarchy` | Places every bone of a skeleton again, from its root bone under the model's world matrix m (walk_model_node_child) |
| `walk_model_node_child` | Places a bone, then its children (under it) and its brothers (beside it), one after another |
| `IkMiddleBone_NoOp` | Does nothing: a leg chain's middle bone (the knee) is placed by the chain's first bone (solve_two_link_model_constraint) |
| `Char_PoseSkeletonWithFootIk` | Places a character's skeleton every frame and keeps its feet on the floor: it poses the skeleton; when a leg chain is on (0x560 left, 0x620 right) it aims each ... |
| `Char_SetupLegIk` | Sets up the two leg chains of a character's model (bones 7 to 9 and 4 to 6), so the feet can follow the floor |

Drafts that do not match the game yet: `solve_two_link_model_constraint`, `construct_two_link_constraint_frames`.

### [model_component_parameters.c](model_component_parameters.c)

| Function | What it does |
|---|---|
| `Model_CopyPartParameters` | Copies the parameters of the model part with the given id into the matching slot of the instance's part bank |

### [motion_set9_and_room_records_f2.c](motion_set9_and_room_records_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Cond_Differs` | Whether a condition's result is not the one its record expects |
| `MotionEvents_Set9` | Plays the footstep sounds, sounds and effects that go with the motions of characters whose motion set is 9 (motions 0x65 to 0x68, 0x125 and 0x12C), as the ... |
| `Script_CheckCharacterCondition` | Tests one condition of a zone's record against a character; answers 1 when it holds |
| `Room_UpdateDoorsAndSwitches` | Runs the room's 16 door and switch records once a frame (records of 0x60 bytes in the room work area, D_00470090): it applies a style override to the 128 model ... |
| `tick_item_action_nine_task` | A task that follows a character using an item (action 1 step 0x24): on its first frame it puts the item on the character and, for a character this machine does ... |
| `TentacleTip_SetStepTimers` | Sets the wait of the tentacle tip's new step, at random by step: in action 1, 5 to 10 seconds for steps 1 and 4, half a second to 1.5 seconds for 2 and 6, 1 to ... |
| `TentacleTip_HandleHit` | Answers a hit on the tentacle tip: it shows the hit effect, plays bank-12 sound 6 and takes the damage |

### [motions_shots_and_room_part_tasks.c](motions_shots_and_room_part_tasks.c)

| Function | What it does |
|---|---|
| `Char_FindPosePlace` | Finds where a character must stand, and which way it must face, to use pose or door number id: numbers from 0x10 on are fixed poses ... |
| `Char_StartDoorOrPose` | Starts a character on a door or pose, by kind (mode): 1 and 5 walk it through door id (Char_StartThroughDoor), 2 starts pose id (Actor_PlaceAtSwitch), 4 places ... |
| `Room_FindModelIndex` | Looks up room model number v in the room data's list of 16 (at 0x8000 in the room script) and answers its place in the list, or 0xFF when it is not there |
| `Shot_Fire` | A character fires its held weapon (item): a shot starts at the weapon's muzzle and its sound plays |
| `Shot_Create` | Makes a shot for a character in the room on screen, mostly an enemy's spit or thrown attack (Caterpillar_SpitShot, GiantSpider_SpitSlowStep, ... |
| `Shot_CreateSilent` | Shot_Create without the sound: the G-mutant's cues use it (GMutant_RunPendingCues) |
| `Shot_Update` | One frame of a shot, every frame while it is live (its update hook, set by Shot_Fire, Shot_Create and the other shot makers): counts its life (in frames, 30 a ... |
| `Task_ShakeRoomPartByCounter` | A room part that shakes while one of the room's counters (gRoomCounters[row][col]) is above 0: you see it jolt, with a sound, each time the counter changes, ... |
| `Task_TurnRoomPartByCounter` | A room part that turns once each time one of the room's counters (gRoomCounters[row][col]) changes, with sound 0x13 |
| `Task_MoveFourRoomParts` | Four room parts slide in turn (RoomPart_SlideZWithAcks, one child task each), with sound 0x19 at the start and 0x1A after the first two moves; 20 seconds after ... |
| `Task_MoveFourRoomPartsWithGridBit` | Task_MoveFourRoomParts with the modes D_0023A810, which also holds a player flag while it runs and sets bit col + 28 of the room grid word D_003938E8 between ... |
| `Task_RunCodeEntry` | The four-digit code lock: the camera cuts to room camera 23 (0x17) and a yes/no question shows; on yes you pick four digits (0 to 9) with up/down and left/right |
| `CodeEntry_RedrawLine` | Redraws the code lock's line of four digits: the digit under the cursor in the selected style (0x31), the others plain (0x37), each as the character for its ... |
| `update_item_text_task` | Picking up a special item: you are asked to confirm, with the item's name and the yes/no prompts; on yes the item joins those you have (gWorldState.files) and ... |
| `Char_CopyMotionTrackBones` | Copies the bones that one motion track (layer) moves, their turn and position, from a character's first skeleton to its second one |
| `Char_NoteMotionSource` | Notes in the character which motion set a motion comes from: 0 to 2 its own (the shared set, its number + 2 for a player, 10 for a non-player character), 6 to ... |
| `Char_UnpackMotionRef` | Unpacks motion reference m (four 16-bit numbers) into info: its motion set, its two tracks' motion numbers (frame0, frame1), its move entries and its events |
| `Char_GetMotionRef` | Answers the motion reference for motion id: ids 0x1nnn are the same for everyone, 0x2nnn depend on the held weapon's kind and the character's condition, 0x3nnn ... |
| `Char_GetMotionSet` | Answers the motion file for motion set number set: 0 to 5 the character's own three sets (a non-player character always uses its second), 6 to 8 the character ... |
| `Char_GetMotionEndFrame` | Answers how long motion id's first track (which 0) or second track (1) is, in animation frames; 0 when its set is missing |
| `Char_GetMotionLoopFrame` | Answers the animation frame that motion id's first track (which 0) or second track (1) loops back to; 0 when it does not loop or its set is missing |
| `Char_MapFrameToMotion` | Answers where a track would be in motion id if it moved in step with what it plays now: the share of the current motion already played, laid over motion id ... |
| `Char_StartMotion` | Starts motion id on a character from animation frame a, blending into it over b frames |
| `Char_StartMotionRef` | Starts motion reference m on a character from frame a, blending over b frames, and records its id (the reference's last number) as its current motion |
| `Char_TakeStepMove` | Kevin's step: while motion 0x67 plays, takes the root bone's forward move out of the animation and adds it to his own step distance (0x4EC, kept 0 to 10 game ... |
| `Char_ClearRequestsAndPushWalls` | Clears the queue of character requests and the push walls when a room is left or loaded (Room_ClearForLeaving, Room_FinishLoading, Msg_ReleaseForNext) |
| `CharRequest_ClearQueue` | Empties the queue of character requests (its count D_0023BD94 and the 256-byte list D_00386650) |
| `Effect_Spawn54AtOffset` | Makes effect 0x54 (84) at an offset from matrix m, or at its origin when ofs is NULL. Enemy60_AppearStep uses it when that enemy appears |
| `Enemy_SpawnEffect80OnBody` | Every fifth or sixth call, makes effect 0x80 (128) within 25 game units of one of ten parts of an enemy's model, picked at random (D_006D7E00); t->hasGoal is ... |
| `test_actor_below_surface_type81_query` | Answers 1 when the floor found from 200 game units above a character is of kind 0x81 and the character is at or below it (under that surface), else 0 |

Drafts that do not match the game yet: `Char_ApplyMotionRef`.

### [not_sorted_yet.c](not_sorted_yet.c)

| Function | What it does |
|---|---|
| `NoTagsLeft` | Answers 1 when no colour tags are left to change (tags is 0) |
| `Identity_S32` | Gives back the number it is handed, unchanged |
| `func_005426E0` | Each frame of an effect that follows a moving matrix (a bone or a room part): copies the matrix, places the effect at its offset turned by it, and moves each ... |
| `func_00542D00` | Each frame of a thing made by spawn_effect_b9_burst or Effect_SpawnRandomColourParticle: runs the step for its action number (act[0]) from the table ... |
| `tick_effect_fade_after_delay` | Each frame of an effect that stays a while and then fades away: moves its parts on (Effect_TurnParts), counts its delay (timer3, in frames, 30 a second) down, ... |
| `Effect_TurnParts` | Moves each part of an effect one step along its program and turns it by the effect's spin (unk9C, added to the part's angle each frame) |
| `optional_handler_zero_stub_a` | Does nothing and answers 0; the first of the two handlers dispatch_optional_zero_stubs can pick |
| `optional_handler_zero_stub_b` | Does nothing and answers 0; the second of the two handlers dispatch_optional_zero_stubs can pick |
| `dispatch_optional_zero_stubs` | Picks handler a (y 0) or b (y 1) when x is 0 and runs it |
| `Actor_RunMotionEvents` | Every frame, before an actor's animations move on: runs the timed events of its animations (footsteps, sounds, hits and effects at set frames) |
| `Motion_PassesFrame` | Answers 1 when animation layer layer of o reaches frame frame during this step of speed animation frames, so an event set at that frame (a footstep, a sound) ... |
| `effect_family_noop` | Does nothing |
| `update_periodic_sound_effect` | Each frame of a sound helper in one scenario's rooms (scenario_callbacks_f1.c): finds the first live room model whose kind is D_0023A794[unk4] and follows it |
| `update_z_crossing_sound_effect` | Each frame of a sound helper in one scenario's rooms (scenario_callbacks_f1.c): finds the first live room model whose kind is D_0023A798[unk4] and follows it, ... |
| `dispatch_work_class_callback_through` | Runs the actor's step for its type (player, NPC, enemy...) from one of two tables: D_006D5300 in offline play when the actor's flag at unkF4[0xC] is set, ... |
| `patch_selected_color_markup` | Marks the chosen answer of a question on screen: in message msg of the loaded message pack it finds the colour tags ("&lt;cN>") in the first 64 bytes and makes ... |
| `RoomLight_StartEffect` | When a room loads: makes the light effect for room light i, from the room's light record D_00363310[i] |
| `Scenario_StartRenderWorkers` | When a room finishes loading (Room_FinishLoading, Msg_LoadResources): starts the room's moving textures, its colour programs and a light effect for each room ... |
| `Room_StartTextureEffects` | When a room loads: for each of its texture records (D_00363910) makes a worker that flips an animated texture's frames (Material_AnimateFrames; kind 0x80 and ... |
| `Room_StartColourEffects` | When a room loads: makes a hidden worker for each of the room's colour records (D_003632F0) that runs its colour program (ColorProg_TickGlobal), and gives it ... |
| `RoomLight_UpdateEffect` | Each frame of a room light's effect, from RoomLight_StartEffect |
| `func_00547F30` | Each frame of a burst effect from Effect_SpawnBurst72To75: runs the step for its action number from the table jtbl_006D53C8 |
| `func_005488B0` | Each frame of a thing: runs the step for its action number from the table jtbl_006D5480 |
| `func_005488D0` | Starts a small effect from an effect table: hidden, in action 1, its forward speed cut by a fifth for each step of its number unk5 (0.2 times unk5), a random ... |
| `Player_StartGrabbed` | When an enemy grabs the player: sets the struggle count to 127 (the presses it takes to break free), sets status bit 1, starts the shake timer at 2 seconds (60 ... |
| `Player_GrabbedMash` | Every frame while an enemy holds the player: shakes the pad every 2 seconds (60 frames) and takes this frame's button presses off the struggle count; once a ... |
| `Player_GrabbedBreakFree` | Every frame of the grab's next part (step 0xD8): shakes the pad every 2 seconds (60 frames) and takes presses off the struggle count; when it reaches 0 and the ... |
| `func_0054E960` | Does nothing and answers 0: an empty control check in an action table |
| `func_0054E970` | Does nothing and answers 0: an empty control check in an action table |
| `func_0054E980` | Does nothing and answers 0: an empty control check in an action table |
| `Char_RecoverFromGrab` | After a grab ends: the character plays its getting-up animation (D_006D54C0, blended in over 10 frames) while walls and hits do not touch it, then goes back to ... |
| `update_camera_adjusted_effect` | Each frame of a short effect stuck to a target's bone (Effect_SpawnAtTargetBone): the first frame places it at its offset and shows it; then it moves each part ... |
| `Weapon_StepShowAndHit` | Each frame of a melee weapon's swing object (Shot_Update): the first frame shows it; the second frame, when the swing touched something (touch 1 or 2 holds a ... |
| `actor_action_two_default_zero_stub` | Does nothing and answers 0 ("no other action"); nothing in our C names it |
| `Char_MayBreakOffAction` | A control check for a character's action: answers 1 (another action started) when the player character steps into a zone or goes idle (Char_CheckZonesAndIdle), ... |
| `Char_StartAction2Step1OnControl` | A control check for a character's action: answers 1 when the player character steps into a zone or goes idle, or when it holds a weapon and presses forward or ... |
| `Char_CanBreakOffAction` | The same check as Char_MayBreakOffAction, kept as a second copy in the game: answers 1 when the player character steps into a zone or goes idle, or after the ... |
| `Char_HasItem198` | Answers 1 when the character carries the wrench (item 0x198, ITEM_WRENCH) in a live item slot |
| `func_0055F560` | Each frame of a thing: runs the step for its action number from the table jtbl_006D5BD8 |
| `InteractionJob_ClaimItemSlot` | A job step (a job: a small task the game runs for a character, step by step): asks for the room item slot args[2] for o for 10 seconds (300 frames), so two ... |
| `Job_DigitsMatchCode` | Answers 1 when the four digits entered on a code lock (bytes 0x14, 0x16, 0x18 and 0x1A of task) match the four of code, else 0 |
| `display_at_most_two_indexed_resource` | Shows message msg of the loaded message pack (gMsgPack) as up to two lines at the bottom of the screen (x 0x50, y 0x17C and 0x198 pixels, size 0x18), in colour ... |
| `str_play_vol` | Shows vol lines of text table ch, item file (str_play_sub with pause 0) |
| `Slider_StepMove` | Each frame of a sliding room object (a moving wall or shelf): counts its wait (timer0, frames, 30 a second) down while it slides along x; when the wait runs ... |
| `begin_positive_x_return_after_pause` | Each frame of a sliding room object's pause: counts its wait down, then starts it sliding back along x at 5.75 game units a frame, plays sound 0x7A where it ... |
| `advance_positive_x_return_and_snap` | Each frame of a sliding room object's move back: slides it along x, and once x reaches its end (the float at 0x508) sets it exactly at its home spot ... |
| `EnemySet_SetByte40AndSend` | Sets byte 0x40 of an enemy set (a group of enemies the room places) to value |
| `write_record39_and_optionally_send` | Sets byte 0x39 of an enemy set the same way as EnemySet_SetByte40AndSend, with message 0x34 |
| `write_record2a_and_optionally_send` | Sets an enemy set's hidden step (byte 0x2A) the same way as EnemySet_SetByte40AndSend, with message 0x32 |
| `dispatch_guest_callback_category` | Runs the actor's step for its type from one of two tables: one in offline play when the actor's flag at unkF4[0xC] is set, the other otherwise |
| `compare_four_task_digit_bytes_code` | Answers 1 when the four digits entered on a code lock match the four of code (the same code as Job_DigitsMatchCode) |
| `set_flag28_only_for_scenario23` | When the G-Mutant dies: sets our event flag 0x28, but only in scenario 0x23, room 0x20 |
| `consume_inventory_content34C2` | A job: takes item 0x34C2 out of its player's inventory (used up), then ends |
| `Job_ClearPlayerFlag` | A job: clears player flag args[0] for its player, then ends |
| `Job_SetPlayerFlag` | A job: sets player flag args[0] for its player, then ends |
| `MotionEvents_Set3` | Every frame, for a character using motion set 3 (MotionEvents_Dispatch): plays the footsteps, sounds, attacks and effects tied to frames of the animation ... |
| `MotionEvents_Set9` | Every frame, for a character using motion set 9: plays the footsteps, sounds and effects tied to frames of its animations, as MotionEvents_Set3 does for set 3 |
| `install_camera_chunk_channels` | When an event scene starts a camera cut (Msg_RunCameraCuts): resets the cut's clock, then for each entry of the camera data gives the 12 channels (place, aim ... |
| `collision_proxy_type_ten_empty_original` | Does nothing: the step for collision helper type 10 in an actor table |
| `collision_proxy_request_class_zero_actor` | Step of a collision helper (an invisible box tied to an actor): when its actor is a player that this console controls, starts job 9 in slot 8 for that player ... |
| `set_three_model_instance_scale_fields` | Sets the three numbers at 4, 8 and 0xC of the material entry for o's model (used as a size for x, y and z) |
| `create_delayed_sample_effect` | Makes effect 1 at pos (a contact effect from Effect_SpawnContactByKind), with variant number variant, following a copy of basis when one is given, and starts ... |
| `Eff_SpawnPlayerHitByFloor` | When a player's shot or blow hits something: builds the direction the hit effect faces (kind 1: facing the hit surface; kind 2: facing back along the shot) and ... |
| `Eff_StepSpinShrinkFade` | Each frame of a falling particle's wait: when its wait (frames) runs out it shows it, moves it up to 7 game units at random each way, gives it a random spin ... |
| `Char_LerpBreathNodes` | Moves the character's chest bones (24 and 26) up or down for breathing during an event scene: phase 0 eases from the first key to the second over breathTimer ... |
| `Eff_SpawnAtItemSlotOffset` | Makes effect resId at the spot of slot slot on a room item (the offset D_006D7DB0[slot], turned with the item) |
| `Job_InitFourTargetPoses` | A job step, once: for args[0] 0x30, 0x31, 0x33 or 0x34 gives the character one of four fixed spots to walk to (place in game units, heading where 0x10000 is a ... |

### [not_sorted_yet_f1.c](not_sorted_yet_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Offset` | Adds two numbers; the light puzzle and the door slide add through it so the code rebuilds the same |
| `Hit_ComputeDamage` | Works out the damage of a hit `rec` from `attacker` on `victim` (scaled by `scale`) and the class of reaction it asks for (0 to 2, written to `reactionOut`) |
| `Hit_ComputeDamageFromFlatTable` | As Hit_ComputeDamage, for the attackers whose table is the flat D_007074B0 (by hit code and distance band, no per-kind table) |
| `DoorZone_TouchPrompt` | Runs when a character touches a door's trigger zone (zone type 0x84, from trigger_zones.c): hands it the door's motion and facing; our own character also marks ... |
| `EnemySet_RecordRoomChangeAndTell` | Online only, for an enemy that is not scripted: records the enemy's new room in its set entry (for event 0x33 also the place it was last at) and sends the ... |
| `Turn16` | Turns deg degrees into the game's angle units (0x10000 a full turn), rounded |
| `Task_TurnRoomModelAboutY` | A task that spins a room part (a model slot) about its up axis while it lives: from -12 degrees it turns 10 degrees further each sixtieth of a second (2 steps ... |
| `Raised` | Adds rise to height; the lift task adds the curve's height to the part through it so the code rebuilds the same |
| `Task_LiftRoomModelByCurve` | A task that lifts a room part (a model slot) up and down along a curve of keys picked by the task (D_0023B328); It steps 2 key frames each game frame (keys are ... |
| `Task_TurnRoomModelByCurve` | A task that turns a room part (a model slot) about its up axis along a curve of key angles in radians (D_0023B334, turned into 0x10000 a turn) |
| `EnemySet_MoveToRoomOnline` | Online only, for an enemy that is not scripted: moves its set entry to room, picks a route point there, sends it to the other players (event 0x33) and ... |
| `Job_RunDialLock` | The three-digit dial lock: once world flag 0x40 of gWorldState.flags[2] is set, you turn a dial on the room part left and right (36 degrees a digit, 10 digits ... |
| `Job_RunLightPuzzleB` | The second 4 by 4 light puzzle (as Job_RunLightPuzzle, with other start patterns, other masks and other event flags): once world flag 0x4000 of ... |
| `EnemySet_ApplyToEnemy` | Loads an enemy set entry's state into its enemy when the entry is in the current room (health, posture and the action its type starts in); otherwise hides the ... |

Drafts that do not match the game yet: `Char_StepReadyWeapon`, `Shot_FlyStraightThenReplace`, `Zone_StartDoorWalkFromKind1`, `Effect_FillPieceFromTrack`, `CodeEntry_EditDigitsWithRedraw`, `CodeEntry_EditDigitsAndRedrawLine`, `CodeEntry_EditDigitsAndWriteGlyphs`.

### [not_sorted_yet_f2.c](not_sorted_yet_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00545410` | One of the scenario's enemy set ops (EnemySet_RunScenarioOp): for x 0 it runs the route start of kind y (0: EnemySet_InitRouteWorkPhase, 1: func_006B2460) and ... |
| `func_005454A0` | The same code as func_00545410, a second copy EnemySet_RunScenarioOp also uses |
| `resolve_scenario_callback_pointer` | Answers entry idx of the playing scenario's table of room steps (End of the Road, Underbelly, Desperate Times, Flashback, Elimination 2, Wild Things), or NULL ... |
| `Effect_FreePartsAndSlotAF2` | The last step of an effect: lets go of its parts and frees its slot |
| `Effect_FreePartsAndSlotBF2` | The same last step as Effect_FreePartsAndSlotAF2 (copy B) |
| `Effect_FreePartsAndSlotCF2` | The same last step as Effect_FreePartsAndSlotAF2 (copy C) |
| `Enemy_WaitLookingForTarget` | Updates the enemy's interest in the players, plays one of two motions and counts down its wait; when it picks a target within range it reacts to it |
| `Enemy_PlayWaitMotionSounds` | Every frame, the wait animations' sounds: animation 0x64 plays its sound at frames 20 and 100, animation 0x65 at frame 40 (Enemy_PlaySoundAtFrame) |
| `Math_PointTowardIfInReach` | Puts in `out` the point at distance r1 from a toward b and returns 1, unless b is further than r1 + r2 away (then returns 0) |
| `Char_StartStepD9F2` | Puts the character in action 1, step 0xD9 and saves where it starts |
| `Char_StartStepDBF2` | Puts the character in action 1, step 0xDB and saves where it starts |
| `Char_StartStepDFSyncedF2` | Puts the character in action 1, step 0xDF (variant 0), saves where it starts and tells the other players' machines (update kind 3) |
| `Char_StartStepDFSyncedVariant1` | The same as Char_StartStepDFSyncedF2 with variant 1 |
| `resolve_resource_byte_id_table16` | Answers the model number at place id of the room data's table of 16, or 0 for id 16 and up |
| `Enemy_RunActionTableAndTell` | Sets the enemy's flags by its health, runs the function for its current action and tells the other players what changed |
| `Enemy_StepOrDieByHealth` | With no health left the enemy is made unhittable (its no-hit timer set to 255); otherwise it is hittable, runs its steps and, when its health runs out, goes to ... |
| `f2_func_005521B0` | Only calls Shot_CreateAt |
| `Char_ShowAtActionStart` | The first frame of a shot's object (Shot_Update): shows it |
| `Effect_FollowHeldItemMuzzleF2` | Per-frame task: copies the held item's position and matrix while the item has an object and the owner is still in action 2 at the step the task started in; ... |
| `Char_StartStepCFAndTell` | Puts the character in action 1, step 0xCF, saves where it starts and tells the other players' machines (update kind 3) |
| `EnemySet_HideAndMarkDead` | An enemy's last step: hides it, sets byte unk31[1] to 0xFF and marks its enemy set (the room's record of the group it came from) dead, so the room does not ... |
| `Char_StartStepBEAndTell` | Puts the character in action 1, step 0xBE, saves where it starts and tells the other players' machines (update kind 3) |
| `Job_ClearViaTableEntryF2` | A job step that ends the job (only calls Job_Clear) |
| `Job_SendOwnKind3ToStep7` | Sends the character's own job of kind 3 to step 7 (Job_SetStepOfOwnJob) |
| `Job_SendOwnKind4ToStep5F2` | Sends the player's own job of kind 4 to step 5 |
| `InteractionJob_BeginAtStep1` | A job step: starts an interaction job at step 1 with its counters cleared and gives the character reaction 5 |
| `route_matching_actor_event_record` | Ends the player's job in slot 3 when it is of kind 11, with its count set so the player is not told |
| `Char_StepComputerRun` | A computer-run character's frame: at health 0 it goes down (action 4, dropping what it holds); then it takes its pending hit and runs its action, on its own ... |
| `Npc_WayRunTo` | Way 2 (a way: one of a computer character's ways of moving through a room; Npc_StepWay runs it every frame): turns the character toward its point ... |
| `Npc_WayBackAwayTo` | Way 7, every frame from Npc_StepWay: turns the character's back to its point (the turning steps of Npc_WayRunTo swapped), then moves to it facing away (step 9) |
| `Npc_WayTurnToFacing` | Way 13: turns the character to the facing it is given, then stands and ends the way |
| `Npc_WayTurnThenRun` | Way 15: turns the character to the facing it is given, then moves on (step 6) while it turns toward its point |
| `Char_SetPushTo` | Gives the character a push to a point that lasts `frames` frames (at least 1), with no step or turn of its own yet |
| `Camera_ClearForcedCamera` | When the room's work is cleared (Room_ClearWork): ends any camera the room forced (its time), the override kind (D_003AEF75) and one more byte (at 0x3B31F7, ... |
| `Plane_IsPointInFrontF2` | Answers 1 when point p is on the front side of the plane through q facing along n |
| `Zone_IsNearCamera` | Answers 1 when a point is near enough the camera to be drawn: nearer than the distance D_006D6CF0 gives for range (measured from 100 game units above the point ... |
| `Camera_IsPointInRangeLongReach` | The same test as Zone_IsNearCamera with a longer reach for some characters: range 3 counts as 4 when `alive` is 0 |
| `Zone_ResetPool` | Clears the pool of 128 zones and lists each one as free |
| `f2_func_0059F8D0` | Only calls Char_StepStruckF2 (the model number is not used) |
| `Char_RemoveFromPlayA` | Takes a character out of play: hides it, sets its flags, empties its health and stops it; for a player it announces that it left the room, and this machine's ... |
| `Char_RemoveFromPlayB` | The same code as Char_RemoveFromPlayA, a second copy in the step tables |
| `Char_RemoveFromPlayQuietly` | Takes a character with no health left out of play: hides it, flags it dead and, for a player, announces that it left the room |
| `Char_RemoveFromPlayC` | The same code as Char_RemoveFromPlayA, a third copy in the step tables |
| `Effect_FindByKind` | Answers the first effect of kind kind in the effect list (D_0024AF94), or NULL. The sound tasks that wait for an effect use it |
| `Characters_StepMoveAll` | Runs the collision step on the eight players' characters and every computer-run character, then puts the enemies onto the floor |
| `Actor_ClearContactsAndQueueShape` | Clears a character's hits for the frame and, unless it is still in its no-hit wait (255: never), lists it among the hit targets when it has a hit shape |
| `func_005B14E0` | Only calls Effect_SpawnWithFloorMark for effects of their own size |
| `Effect_SpawnWithCounter` | Makes effect id on matrix m at offset ofs that waits counter frames before it shows (Effect_SpawnWithDelay) |
| `Enemy_StepWithInterest10` | Each frame of a crow (its step table): updates its interest in the players (with 10), then runs its step from D_0071A190 |
| `Char_StartAction3ByFlag` | Puts the character in action 3, step 7 when byte 0xBBD is set, step 6 otherwise |
| `Enemy_StepWithInterest4` | Updates the enemy's interest in the players (reach 4), looks for a target in steps 3 to 6, shows the enemy in white at its type's scale on its first frame and ... |
| `Enemy_StartRandomAction1Step` | Saves the enemy's action and moves it to action 1 with a random step from 0 to 2, and tells the other players |
| `Effect_FreePartsAndSlotDF2` | The same last step as Effect_FreePartsAndSlotAF2 (copy D) |
| `Effect_SpawnSurfaceEffectOnFloor` | Makes a surface effect of kind kind on the floor under pos when that floor is of kind 0x81; scale, if given, becomes the effect's speed |
| `Effect_SpawnSurfaceEffect` | Creates an effect of the given kind at an offset from its owner: the effect id comes from a table by kind, the matrix is the owner's and the flags are fixed |
| `Char_StartStep2EVariant2` | Puts the character in action 1, step 0x2E, variant 2, saves where it starts and sets unkBD0 to 1 |
| `Char_StartStep2EVariant3` | The same as Char_StartStep2EVariant2 with variant 3 |
| `Char_StartStep2EVariant4` | The same as Char_StartStep2EVariant2 with variant 4 |
| `Actor_EnterStepB8` | Puts the character in action 1, step 0xB8, saves where it starts and sends its new step to the other players' machines |

### [npc_ways.c](npc_ways.c)

| Function | What it does |
|---|---|
| `Char_GetAimTarget` | The character o aims at, or NULL |
| `Char_LeanToAim` | Tilts the character's gun up or down toward its aim target, at most 0x2000 (an eighth of a full turn, 0x10000) either way |
| `Npc_WayRunTo` | Way 2: turns the character toward its point, then runs to it (step 6) until it is within 20 game units |
| `run_step_0f_until_within_50` | Ways 3 and 4: runs the character's step 0xF toward its goal until it is within 50 game units, then holds |
| `run_step_10_until_within_50` | Way 5: runs the character's step 0x10 toward its goal until it is within 50 game units, then holds |
| `Npc_WayUseZone` | Way 6: uses the zone the character stands in (Char_DoZoneAction), then runs its step until it is back at step 0 or at step 0x34 |
| `Npc_WayBackAwayTo` | Way 7: turns the character's back to its point, then backs away to it (step 9) until it is within 20 game units |
| `Npc_WayStep48Or49` | Way 8: puts the character in action 1, step 0x48 or 0x49 (by a flag), then runs that step |
| `Npc_WayStartAiming` | Way 9: raises the gun (from action 1 to aiming, action 2) and runs the aim's step once |
| `Npc_WayAimAndFire` | Way 10: aims (action 2) when the character is not aiming yet, fires once (the shot the fire button would start), and ends the way when the shot is over |
| `Npc_WayLowerGun` | Way 11: lowers the gun (aiming, action 2, step 7) and runs that until the character is back in action 1 |
| `Npc_WayFireRepeatedly` | Ways 12 and 14: aims and fires at the target as many times as the count at 0x113C says, then lowers the gun (step 7) |
| `Npc_WayTurnToFacing` | Way 13: turns the character to the facing it is given, then stands and ends the way |
| `Npc_WayTurnThenRun` | Way 15: turns the character to the facing it is given, then runs on (step 6) while it turns toward its point |

### [npcs_pushed_and_synced.c](npcs_pushed_and_synced.c)

| Function | What it does |
|---|---|
| `Npc_StepBeingPushed` | Moves an NPC that another player is pushing, in online play only: each frame it moves by the push step (pushStep, game units a frame) for pushTime frames, ... |
| `send_periodic_actions_to_others` | Online, tells the other players' machines what an NPC is doing, once a second, each NPC in its own frame of the second (by its number): action request 3 half a ... |
| `Npc_ClassifyTargetYaw` | Tells where direction ang lies from a character's heading (0x10000 a full turn): 3 within w either side, 1 behind on one side (from 0xA000), 2 on the other ... |

### [owned_effects_and_particles_f1.c](owned_effects_and_particles_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateSpinParticle` | Moves a spinning particle on by one frame: it turns, its offset from its base point turns with the spin angle and moves by its speed, and the speed grows by ... |
| `Effect_FreePartsAndSlotB` | An effect's last step: lets go of its parts (Effect_ReleaseParts) and gives its place in the effect pool back (Effect_Free) |
| `Effect_FreePartsAndSlotA` | An effect's last step: lets go of its parts (Effect_ReleaseParts) and gives its place in the effect pool back (Effect_Free) |
| `Effect_FreePartsAndSlotC` | An effect's last step: lets go of its parts (Effect_ReleaseParts) and gives its place in the effect pool back (Effect_Free) |
| `Effect_FreePartsAndSlotD` | An effect's last step: lets go of its parts (Effect_ReleaseParts) and gives its place in the effect pool back (Effect_Free) |
| `Effect_SpawnRandomColourParticle` | Starts one small particle on a character (effect 0xB9): its colour is picked at random from 16 in the colour list of its kind (D_006D4F00; flag 0x80 adds 5 to ... |
| `Effect_StartLocalFlight` | Starts a flying effect (kind 7) for an owner: the style picks a row of D_006D5B20, which gives the effect (D_006D5A98) and an offset (D_006D5AB0) |
| `Effect_PlaceAtWeaponMuzzle` | Moves an effect to the muzzle of the weapon its holder has in hand: the weapon's muzzle offset (gWeapons, bytes 0x38 on) is turned by the gun model's matrix ... |
| `Leechman_SpawnLeechEffects` | Puts the leeches on a leech man in The Hive (SCENARIO_THE_HIVE, 0x1C) only: one particle controller (effect 0xB9, run by Effect_RunOwnerParticleBursts) and 25 ... |
| `Effect_RunOwnedBurst` | The every-frame update of an effect made by Effect_CreateOwnedByMode |
| `Effect_CreateOwnedByMode` | Starts an effect owned by a character (kind 9): the mode plus the variant number in sel picks a row of D_006D4D00 (the effect and its form) |
| `Effect_SpawnThreeAtSpot` | Starts three effects at a spot: 0x3C and 0x3D there, turned by yaw (0x10000 a full turn), and 0x3E on the floor below an offset from it (D_006D7D98, turned the ... |
| `Effect_RunOwnerParticleBursts` | The every-frame update of a leech man's particle controller (Leechman_SpawnLeechEffects starts it) |

### [place_actor_from_scene_record.c](place_actor_from_scene_record.c)

| Function | What it does |
|---|---|
| `PoseAt` | Returns a pointer to the pose stored in slot slot of a pose table |
| `Job_FollowRoomCounterWithTwoTasks` | Follows one counter of the room: starts two child tasks, wakes them whenever the counter changes (the second one also sounds 0x8C), and when they are done sets ... |
| `Job_DropRoomModelByChance` | Starts a child that lowers a room model |
| `Char_StartAction7ByDoorId` | Puts the character in action 7, step 1 when its door id is 16 or more and step 0 otherwise |
| `Zombie_StartAction3IfFlagZero` | When the flag is 0, puts the zombie in action 3, step 2 and makes it wait |
| `GiantSpider_AlignAndMove` | Rebuilds the giant spider's up-direction alignment and applies its movement; in action 1, step 7 it first copies its position into its matrix |
| `GiantSpider_StartAction1Step8` | Puts the giant spider in action 1, step 8 |
| `Actor_PlaceFromScenarioRecord` | Places a character where the last kind-1 zone of a category says (position, facing, action and timer by the zone's own kind) and sets the zone's event flag; ... |
| `Actor_PlaceAtSwitch` | As Actor_PlaceFromScenarioRecord, for a switch: a player takes its stand and motion by the kind of the zone; NPCs and enemies are put on the spot of a zone of ... |
| `Task_SlideRoomModelAlongX` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Task_SlideRoomModelAlongY` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Zone_StartKind1ForPlayer` | Starts the link between this actor and the player: closes the status menu, plays sound 184, stores the actor and the player in the zone of kind 1 with id 0, ... |
| `Job_SpawnEffectTripleList` | Spawns the three-part effect at a table spot for each of the job's five numbers that is set (1 based), then ends the job |
| `CodeEntry_DigitsMatch` | Tells whether four code digits match the four digits entered in the task |
| `CodeEntry_WriteGlyphs` | Fills the four entries of the code menu's table: a mark that shows which digit is selected and the glyph of each digit |
| `Job_PlaySoundWhenFlagSet` | A job that waits for event flag 15 (bit 0x8000 of word 0), plays sound 56 once and ends |
| `Job_WalkPlayerOutOfRoom` | Job: walks our player out of this room |

Drafts that do not match the game yet: `Job_WatchRoomCounterWithBurstsA`, `Job_WatchRoomCounterWithBurstsB`, `Job_MoveRoomLift`.

### [pose_launch_arc_f1.c](pose_launch_arc_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Pose_LaunchArc` | Launches a pose effect in an arc toward a stored position (step 0), then moves it along the arc until it reaches the floor (step 1): there it makes a sound, ... |

### [pose_works_rise_and_fall.c](pose_works_rise_and_fall.c)

| Function | What it does |
|---|---|
| `tick_rising_pose_work` | A thing that rises: it starts moving at -0.8 game units a frame and its speed grows by D_00239D58 each frame; after 3 seconds (90 frames at 30 a second), or as ... |
| `Vec3_StepTowardIfClose` | When to is no further from from than step + slack (game units), writes into out a step of length step toward it and answers 1; otherwise answers 0 |
| `tick_falling_pose_work` | A thing that is thrown and falls: it turns by its own number of quarter turns, starts moving 8 game units a frame up and 4 back, slows by its pulls each frame ... |
| `tick_upward_falling_pose_work` | Like tick_falling_pose_work but thrown 4 game units a frame up and 8 forward, with its own pull (D_00239D7C), and it starts two trails on its owner at the ... |

### [prompt_jobs_and_helpers.c](prompt_jobs_and_helpers.c)

| Function | What it does |
|---|---|
| `Identity_F32` | Answers v unchanged; Actor_AddRotatedVelocity adds through it so the code rebuilds the same |
| `FlagTest` | Answers whether flag n is set in the flag words flags (the jobs here test event flags with it) |
| `Actor_AddRotatedVelocity` | Moves a character or thing by its own velocity turned by its three angles, once a frame: the throw and fall steps of thrown things and falling poses ... |
| `Char_FindItemPlaceForUse` | Answers which of character o's item places goes with the room item in slot slot for a use of kind 1 (load a weapon) or 0xC (top up from a pile), or 0xFF for ... |
| `Job_PlayModelCurvesOnCountdowns` | Watches two countdowns (D_473160[0] and [1]), each with an event flag (args[0], args[1]), a room model (args[2], args[3]) and a curve task (kept in args[5], ... |
| `Job_AskThenSetThreeFlags` | A yes/no question (message args[0]) |
| `Job_AskAllInRoomThenSetFlags` | A yes/no question (message args[2]) |
| `tick_selected_player_request8_message` | A yes/no question (message args[4]; Yoko gets the next message) |
| `Job_AskWithCameraThenText` | A yes/no question (message args[4]) with room camera args[3] forced (unless it is 0xFF) |
| `Job_OfferClaimedChoice` | Takes claim 1 (a claim is a lock so that only one player at a time takes the choice online; it runs out after 300 frames (10 seconds)) |
| `Job_OfferItem135Use` | Shows text args[1] |
| `tick_message64_then_flag60` | A yes/no question (message args[1]) |
| `Job_RollRandomScenarioChoices` | Rolls this game's random set-up once, then ends: gScriptCounters[2] gets one of eight values (D_0023A868), [1] becomes 1 and [0] 0; it sets player flags for ... |
| `tick_record_selected_transition_channel` | Takes claim args[0] (a lock so that only one player at a time takes it online; 300 frames, 10 seconds) and waits for the answer; when it is ours, sets player ... |
| `Job_AskWithCameraThenFlag` | A yes/no question (message args[4]) with room camera args[2] forced (unless it is 0xFF) |
| `Job_AskWithCameraThenFlagBusy` | As Job_AskWithCameraThenFlag, and our player stands still while the question is up |
| `tick_prompt_with_flag64_completion` | As Job_AskWithCameraThenFlag, but an event flag args[1] that is set already counts as yes, and no sets player flag args[0] instead of clearing it |
| `Job_StepRoom18VisitGate` | Counts the times the players enter room 0x18 (in gScriptCounters[0], room in [1]); once the count reaches gScriptCounters[2] (set by ... |

Drafts that do not match the game yet: `Job_AskThenSwapCameras`, `Job_AskYesNoSetPlayerFlag`, `select_hit_response_motion`.

### [response_serial_and_break_off_check.c](response_serial_and_break_off_check.c)

| Function | What it does |
|---|---|
| `restore_packet_response_serial` | Copies the response serial of a packet into the actor (and its linked partner) and clears four related bytes |
| `Char_MayBreakOffActionNarrow` | Tells whether the actor may break off its action: when idle in a zone, or when a control in mask 0x440 is pressed and its policy allows it |

### [room_clear_work_f2.c](room_clear_work_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Room_ClearWork` | Clears the room work area: the model slot bindings, the style overrides, the model records and the 16 interaction records |

### [room_counters_and_script_flags.c](room_counters_and_script_flags.c)

| Function | What it does |
|---|---|
| `initialize_128_room_shared_counter_rows` | Fills the 24 counters of each of the 128 rooms with the starting value the difficulty's row of D_006E36D0 gives |
| `set_remapped_model_slot_style_word` | Sets the room script variable that entry i of the script's variable map names (the map's offset is the script header's word at 0x8004) to v |
| `Model_ClearSlotFlag` | Lets room model n follow the room again: it clears the model's bound bit and the place it was bound to, which bind_model_slot_to_pose set |

### [room_jobs_f1.c](room_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_SpawnShotAndEffectsFromTables` | Places the job's thing (a shot, Shot_CreateFromItem) at one of two fixed points and up to four sets of three effects at fixed spots (Effect_SpawnThreeAtSpot) ... |
| `Job_SlideTwoDoorSlots` | A job that slides two room models (door slots) in two moves each: it starts one child task per model, waits for each move to end (with a render-mask bit set ... |
| `Job_ReturnPlayerFromZone` | A job for six rooms: it takes the room's kind-1 zone, remembers the zone's facing, position and scale as the character's return spot (reaction 29); once the ... |

Drafts that do not match the game yet: `Job_AskThreeChoicesThenReply`.

### [room_model_lift.c](room_model_lift.c)

| Function | What it does |
|---|---|
| `Raised` | Adds rise to height |
| `Task_LiftRoomModelWithSound` | A task, run every frame, that lifts a room model along a fixed curve of keys (D_0023B330: heights in game units against times in 60ths of a second, so two ... |

### [room_puzzle_jobs_f1.c](room_puzzle_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_RunThreePieces` | The puzzle of the three pieces: shows each piece in its place once its event flag is set, or sets that flag and shows it when a player has just put it there |

Drafts that do not match the game yet: `Job_RunDialPuzzle`.

### [room_puzzle_jobs_f2.c](room_puzzle_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_RunCountdownPuzzle` | Runs a room's counting puzzle: a digit shows how many are left, and when none are, a sound plays, the round's event flag goes up (0x2D, then 0x2E) and its ... |

### [room_switches_and_routes.c](room_switches_and_routes.c)

| Function | What it does |
|---|---|
| `Route_StepKind0Record` | Runs the route of a record of kind 0: y 0 starts it, y 1 moves it on |
| `read_zone_link_endpoint` | Switch id's zone (ids from 0x10 are pooled objects, Zone_FindKind1ById): \*kind, \*room and \*bit as the switch flags take them; 0 when there is none |
| `Switch_PlaceById` | Char_StartThroughDoor for a below 0x10, Actor_PlaceAtSwitch for the rest (from 0) |
| `Route_Word3BitSet` | Whether bit of row's word 3 is set |
| `Route_Word0BitSet` | Whether bit of row's word 0 is set |
| `Switch_GetStatus` | The state of the room's switch id: 1 / 2 / 3 by its flags (columns 2, 0, 3 of the room's row); else by its kind (4-6), 0 if the room has no such switch |
| `Route_StepKind0RecordOther` | The same as Route_StepKind0Record, for another caller |
| `Room_ClearTextureAnimations` | Clears byte 2 of the room's 16 texture animations (0x60 each at 0x4730) |
| `Switch_UpdateAll` | Each frame: runs each player's pending Door_ReleaseForPlayer (all players offline, our own online), then steps the 16 switches' animations (File 2 also counts ... |
| `Room_UpdateDoorsAndSwitches` | Once a frame while playing: fills the 128 model style slots with the override when one is set, makes a special call in scenario 1, room 0x19, starts each ... |
| `bind_model_slot_to_pose` | Marks pose slot k as bound to an external pose, stores the pose pointer, and copies the slot's current pose into it |
| `Room_ResetModelStyles` | Sets the room's 0x80 words at 0x920 to -1 |

### [saved_target_band_and_jobs.c](saved_target_band_and_jobs.c)

| Function | What it does |
|---|---|
| `update_saved_target_band` | For a character with a saved target of kind 0 to 21 (not 9; File 1 also 22): works out the way and the turn to it, and answers 1 when it is nearer than 500 ... |
| `spawn_job_effects` | Starts up to five sets of effects listed in the job (a 0 entry is none): each one effect 0x5C with three pairs at its row's spot and turn, and its sound ... |
| `signal_category_nine_variant` | Sets one of four player flags (0x26 to 0x29), picked at random, then player flag 0x59, for the job's player, and ends |
| `Job_StepPairVerticalCurve` | Once event flag 0xAD is set (flag bank 6, word 5, bit 0x2000) it starts two tasks that lift room models 11 and 13 with a sound (Task_LiftRoomModelWithSound), ... |

### [scripted_motion_steps_d7_d8_f2.c](scripted_motion_steps_d7_d8_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepScriptedMotionD7` | Plays one scripted motion of a character (the motion D_00717390 names, blended in over 10 frames, a third of a second) with no shadow, then keeps it playing; ... |
| `Char_StepScriptedMotionD8` | The same with the motion D_00717398 names |

### [shot_step_drop_below_floor.c](shot_step_drop_below_floor.c)

| Function | What it does |
|---|---|
| `Shot_StepDropBelowFloor` | Launches a shot's pose effect by its owner's action, steps its velocity, and frees it once it drops below floor |

### [shots_lights_and_parts_f2.c](shots_lights_and_parts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Shot_CreateAt` | Makes a shot of the given kind (0 to 12) for its owner at a place, facing as the matrix does, and plays its sound |
| `Light_StepTwoFrameFlash` | A flash: for two frames the task's lights get a power and a reach from the table, then both are freed and the task ends |
| `Effect_StepFallAndFade` | A piece that flies off, falls and spins; after 20 frames it fades out over 10 |
| `RoomPart_TurnQuarter` | Turns a part of the room a quarter about the upright axis, one way or the other |
| `Timer_DrawGlyph` | Draws a glyph of the timer at one of its places in the given colour |
| `Timer_DrawWhiteGlyph` | Draws one of the white glyphs at one of their places |

### [sliding_model_slide_back.c](sliding_model_slide_back.c)

| Function | What it does |
|---|---|
| `Slider_StartBackAlongX` | Lets the sliding model go on until its wait is over, then sends it back along x with a growing speed (from -1, at most -9) for 180 frames |
| `Slider_MoveAlongX` | Copies the sliding model's matrix from the room, moved along x by dx, and gives dx to the thing linked to it when that one is shown |

### [sliding_model_speed_and_stop.c](sliding_model_speed_and_stop.c)

| Function | What it does |
|---|---|
| `integrate_slider_velocity` | One step of a sliding model: moves it by its speed, speeds it up by the acceleration up to the limit, and puts the panel's bounds half the distance from the ... |
| `slide_door_to_stop` | A sliding model brought to a stop: the first frame sets its speed limit and acceleration to 0, starts a 20-frame timer and a sound (with a camera shake and ... |

### [slot_item_and_counter_jobs_f1.c](slot_item_and_counter_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_SlideModelSlotPair` | Job: starts two Task_SlideModelSlotKeyframes tasks on the model slots from resource args[2] on, and raises player flag args[1] while it runs |
| `Job_PutFlagsByItemCountAndPair` | Job: counts our player's items 0x138 |
| `Job_WatchRoomCounterAlarm` | Job: watches room counter gRoomCounters[row][col] |

### [slot_slide_and_event_jobs_f1.c](slot_slide_and_event_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Task_SlideModelSlotKeyframes` | Slides a model slot along a keyframed horizontal path in two moves with a delay between them, tells the job that started it when each move is done, and ... |
| `Job_ReleaseCameraAndPlayerFlag` | Lets go of the room camera this job held (if it is still the current one), puts the local player's character back to reaction 0, drops the job's player flag ... |
| `Job_SpawnShotEffectAndLight` | Spawns a pose shot, effect 142 and a blue light at one of two preset positions (picked by the job), plays sound 198 and ends the job |
| `Job_TurnRoomModelsAndBack` | Turns the room's models and back: it holds the local player (reaction 5), starts a Task_TurnRoomModelWithOwner for each model slot from first to 3, turns them ... |

### [stand_player_job_f1.c](stand_player_job_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_StandPlayerThenSetFlag` | Event job: stands this machine's player at a table point (the job's third argument) with reaction 22, waits (half as long in room 19), then sets the event flag ... |

### [task_pool_room_sound_and_camera_control.c](task_pool_room_sound_and_camera_control.c)

| Function | What it does |
|---|---|
| `Task_ResetPool` | Empties the pool of 32 tasks (small programs that run every frame, such as room-part moves and timed text) and lists each as free |
| `Task_Alloc` | Takes a free task, clears it and links it into the list of running tasks: at the front when last is 0, else at the back |
| `Task_Free` | Ends task p: marks it unused, puts it back on the free list and unlinks it from the running list |
| `create_callback_task` | Starts a task (kind 5) that runs function fn every frame for owner (an enemy, a room job, a room script op); answers the task, or NULL when none is free |
| `Job_ClearLargeRecords` | Clears the job system's large records (D_003939E0, 1,984 bytes) |
| `RoomSound_ClearData` | Clears the room's sound data: its sound areas, its ambient sounds and its echo (reverb) |
| `RoomSound_Load` | Reads the room's sound data f: its sound areas (up to 32, each a box with a sound number and a rank), its ambient sounds (up to 4, each at a place) and its ... |
| `Plane_IsPointInFront` | Answers 1 when point p is on the front side of the flat plane through q that faces direction n |
| `RoomSound_FindAtPoint` | Answers the sound number for point p: that of the highest-ranked sound area whose box holds it, else the room's default (also when p is NULL) |
| `Zone_FindKind1ById` | Finds the zone (a trigger area in the room) of kind 1 with number id, or NULL when there is none |
| `Shot_ResetPool` | Empties the pool of 64 shots and lists each as free |
| `Enemy_HideAndSetResetCode` | Hides an enemy (not drawn) and gives it the reset code (unkC2B) for its type: 0x11 for a zombie (1); 1 for an Alpha Hunter (0x16), a Leechman (0x1B) and type ... |
| `Job_RunAndCleanAll` | Ends every job (a room's small programs, 10 for each of 3 players) when a room is left or the game starts: while the game is in state 4 it runs each live job's ... |
| `Job_UnregisterDrawFunctions` | Takes the job system's two drawing functions off the screen (the choice cursor and the timer digits) and clears the job hooks |
| `Camera_ClearForcedCamera` | Clears the forced room camera's time and the camera override kind (D_003AEF75) when a room's work is cleared (Room_ClearWork) |
| `Camera_ToggleOverride` | Switches the camera override kind: 1 goes to 0, any other kind goes to 3 |
| `Camera_ForceRoomCamera` | Cuts to room camera n and holds it for v frames (30 a second; 0xFFFF holds it until it is let go): marks the camera in use and sets the camera override kind to ... |
| `RoomCamera_ReleaseForced` | Lets go of the forced room camera: clears its override, its in-use mark and its time, then lets the game pick the room camera again (RoomCam_ChooseAndUpdate) |
| `RoomCamera_SetOverride` | Sets the camera override kind to s and starts the camera's step again |
| `Zone_ResetPool` | Empties the pool of 128 zones (the trigger areas in a room) and lists each as free |
| `Room_ClearWork` | Resets the room's work for a new room (or a message scene): the model slots' poses from their saved copies, their styles and their 16 records, the effect tint ... |
| `SoundSlot_ResetPool` | Empties the pool of 64 sound slots (one for each sound playing from a thing) and lists each as free |
| `Sound_StartFromBank` | Starts sound id from sound table 0, 1 or 2 for owner (a character, enemy, shot or effect) in a free sound slot, so the sound follows it; does nothing when no ... |

Drafts that do not match the game yet: `SoundSource_BoxContainsPoint`.

### [trigger_zones.c](trigger_zones.c)

| Function | What it does |
|---|---|
| `Zone_Free` | Gives zone a back to the free pool and unlinks it from the room's zone list |
| `Zone_IsNearCamera` | Answers 1 when a point (lifted 100 game units) is nearer the camera than the draw distance picked by range (20, 80, 180 or 300 game units) |
| `Zone_Alloc` | Takes a cleared zone from the free pool and links it into the room's zone list: as the newest when at is 0, else as the oldest |
| `create_inactive_type85_proxy` | For a kind-2 zone, makes a zone of kind 0x85 that starts off: the same box, with its corners set 60 game units either side of the room model's plane |
| `Zone_ResetKind5` | Turns a message zone (kind 5) off and clears its settings: no flag, no camera, the count of messages back to 0 |
| `reproject_only_proxy_corners_one` | Moves corners 1 and 2 of a lift zone (kind 6) to follow its room model's matrix |
| `create_active_type80_proxy` | Makes the zone of kind 0x80 that lets players pick up the item in room item slot index: footprint c, from height bottom to top, on from the start |
| `create_active_type81_proxy` | Makes the zone of kind 0x81 over a room object (a box or other thing you can push or climb): footprint c, from bottom to top, on |
| `create_active_type82_proxy` | Makes the zone of kind 0x82 on one side (0 or 1) of a room object, where a player stands to push it |
| `create_active_type83_proxy` | Makes the zone of kind 0x83 on top of a room object, where a player climbs onto it |
| `Zone_RunKindCallback` | Runs the handler for zone a's kind, when a character steps into it: kinds 0 to 13 from one table, the game's own kinds from 0x80 from a second |
| `set_missing_session_flag` | Sets flag n if it is not set yet: which 0 is an event flag (told to the other players), anything else a flag of player flag block 0 |
| `Zone_GetKind6Value` | Answers the sub-kind (2 or 6) of the first lift zone (kind 6) with this id that has one of those two; -1 when none |
| `Zone_CreateKind86` | Makes a zone of kind 0x86 from a copy of footprint src and heights b (bottom) and c (top), on from the start; NULL when none is free |
| `Zone_PlaceActorAtSide` | As Zone_PlaceActorAtLift, and also sets the character's door action: 0x10 at the low end (sub-kind 4), 0x0F at the high end |
| `Zone_CheckLiftFloor` | Each frame while a character rides a lift, tells whether it has reached the end of the lift zone of its model |

Drafts that do not match the game yet: `Zone_LoadRoomZones`, `create_type84_proxy`, `Zone_SetFlagOnEntry`, `Zone_ShowMessageOnEntry`.

### [variant_e_motion_chain_f1.c](variant_e_motion_chain_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_variant_e_stand_sequence` | A crow step: it plays three motions one after another (0x11, 0x14, 0x17), each starting when the last one ends, then starts action 4 |
| `apply_variant_e_deltas` | Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder unless its first state byte is 2), moves the ... |
| `probe_variant_e_forward` | Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus yawOffset, against the room; when it hits, ... |

### [wait_for_player_then_link_sequence_f1.c](wait_for_player_then_link_sequence_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `wait_for_player_action_d7_d8_then_link` | A cocoon's wait (row 1 of the action table D_006D57B0, run every frame): it is shown only while flag bit 0x4000000 of D_0048AC18 is clear |

### [weapon_load_and_gun_elevation.c](weapon_load_and_gun_elevation.c)

| Function | What it does |
|---|---|
| `Char_CanLoadWeapon` | Whether o can load the weapon in slot now (not full, and ammunition of its kinds at hand, Char_FindItemPlaceForUse) |
| `Player_UpdateGunElevation` | Our player's gun elevation (0xBC8) from the stick's up and down (ctrl bits 1, 2): eased toward +-0x1FFF when smooth, else set to +-0x2000; a computer partner ... |

### [zone_and_code_entry_jobs_f1.c](zone_and_code_entry_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_RunKind1ZoneForLocalPlayer` | Hands the kind-1 zone with id 0 to this machine's player (stores the player in it), runs the zone's function and ends the job |
| `DigitCode` | The two-byte character code step places after the pair's first one |
| `CodeEntry_WriteCellsWithLetters` | Fills the four cells of the code line: the selected one in the highlight style, each with the glyph code of its digit (digits from 10 up use the second table) |
| `Job_GiveEventToPlayer` | Decides which player an event belongs to and sets its flags: with first argument 0x18, player 0 gets it 3 times in 4 (event flag args[3], player flags args[4] ... |

### [zone_proxy_and_fixed_pose.c](zone_proxy_and_fixed_pose.c)

| Function | What it does |
|---|---|
| `dispatch_first_proxy_outside_polygon` | Finds the first live zone of kind 0x83 and the given sub-kind and, if the point is outside its outline, notes who set it off and runs its function; the search ... |
| `find_fixed_interaction_pose` | Looks up the last zone of kind 1 with the given id; answers 1 when there is one, else 0 |

Made by `tools/signs.py`.
