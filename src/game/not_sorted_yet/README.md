# Not sorted yet

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **not sorted yet**

**This folder:** Code whose place nobody has worked out yet.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actor_bursts_and_glints.c](actor_bursts_and_glints.c)

| Function | What it does |
|---|---|
| `create_periodic_effect_task` | Creates a periodic-effect task for the zone and copies the zone's source position into it |
| `Zone_RunPeriodicEffect` | Spawns a random effect at the zone's point at a steady interval until the flag the zone names is set |
| `Effect_SpawnGlint` | Spawns one of the three glint sparkles (effects 0x24 to 0x26) at pos, and sets \*wait for the next one: its top bits count 0, 1, 2 round, its low 12 bits hold ... |
| `Effect_Spawn41AtActor` | Effect 0x41 at bone 10 of the actor, at the actor's own height (Effect_Spawn41AtBone does it) |
| `Effect_SpawnBurst72To75` | Bursts effects from a bone of an enemy (type 1: bone 14 or 20 by its variant, others bone 2): effects 0x72 and 0x73 on the bone, a fading effect 0x74 3 units ... |
| `Effect_NewFollowing1A` | Makes a hidden effect of kind 0x1A that starts at o's matrix and follows o, adding effect 0x10 as it goes |

### [actor_linked_effects_f2.c](actor_linked_effects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnScaled` | Starts an effect and, unless `scale` is 1, gives it that scale |
| `Effect_SpawnAtFloorBelow` | Starts effect 7 three units above the floor under a point, lasting 90 frames |
| `Effect_StartBelowActor` | Starts effect 0x5F 424 units under an actor and clears one flag of its first part |
| `Effect_LinkRandomPairToActor` | Starts effect 0x24 or 0x25, picked at random, at the other actor's point and links it to both actors |
| `Effect_LinkTurnedToActor` | Starts effect 0x8B at one actor's position, turned to the other actor's heading, and links it to both actors |

### [actor_model_works_and_particles.c](actor_model_works_and_particles.c)

| Function | What it does |
|---|---|
| `Identity_S32` | Returns its argument unchanged; keeps the compiler from folding the value away |
| `spawn_effect_b9_burst` | Spawns three to six small effects (id 0xB9) at a point, each with a random start of 0 to 7 frames, hanging 5 units above the source's height and following the ... |
| `spawn_linked_effects_72_73_74` | Puts three linked effects at 5 units above an actor: 0x74 turned a quarter turn from its heading and bound to the actor, and 0x72 and 0x73 unturned, numbered ... |
| `create_three_model_works` | Creates three effects on an actor (resources 0x70, 0x6E and 0x6F) |
| `Effect_StartColourParticle` | Step 0 of the coloured particle (Effect_SpawnRandomColourParticle): shortens its life by a random even amount, puts it within 15 units of its bone on the ... |
| `integrate_local_effect_motion` | Moves an effect's local offset by its speed (which accelerates), places the effect at its position plus the offset turned by its own angle, and when it falls ... |
| `init_model_bound_effect` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Effect_UpdateModelWork` | Steps one of the three model works create_three_model_works makes |

### [actor_shots.c](actor_shots.c)

| Function | What it does |
|---|---|
| `Shot_CreateFromItem` | Creates a shot of weapon `item` for an owner at a position, with the matrix it flies by and no end of life: its kind, one byte at 0x30 and the contact ... |
| `create_shot` | Creates a shot of the given kind and weapon item for an owner, with the optional position and matrix to start from and a life in frames, and attaches its ... |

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
| `Hive_SetRoomFlag` | In scenario 0x1C, room 0x21, sets the event flag that goes with object 0 or 1 of kind 0x13 |
| `release_room_gated_effect_resources` | Releases an effect's matrix records and returns its slot to the pool |
| `Job_StartKind6AAndFree` | Sends the first live kind-0x6A entity its command, then frees the calling task |
| `draw_choice_cursor` | When hook 0 is set, draws one of two boxes by its job's halfword at 0xC, and clears the hook |
| `Camera_StopAndCancelInteraction` | Stops camera n when it is the one in use and takes back our player's pending interaction |
| `Camera_FovFromZoom` | The full angle of view for x (0 counts as 1): twice the arc tangent of D_00239EA4 / (D_00239EA0 \* x), times D_00239EA8 |
| `Effect_SpawnTurned5CAndBurst` | Puts effect 0x5C at pos, turned to yaw, and a burst of effect 0x19 the same way |
| `Eff_SpawnTurned5cPairs` | Spawns effect 0x5C at pos turned by yaw, three rotated pairs of effects 0x3C and 0x3D, and optional sound sfx |

### [char_blend_two_motions.c](char_blend_two_motions.c)

| Function | What it does |
|---|---|
| `Char_BlendTwoMotions` | Applies motion ref1 on the primary channel, unpacks ref2 across the secondary channels, and blends both by w |
| `Enemy_DripBlood` | Counts down a signed byte timer on enemy o and spawns blood-drip effect 0x69 on one of its bones when negative |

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
| `Char_ChooseNoActionInStepD9` | Step 0xD9 of action 1 never chooses a new action: it always returns 0 |
| `Char_ChooseNoActionInStepDA` | Step 0xDA of action 1 never chooses a new action: it always returns 0 |
| `Char_EndSlot7Job` | Ends the character's kind-1 job in slot 7 |
| `Char_KillAndDropItems` | Kills a character: puts it down (action 4), makes it drop what it holds and tells the other players |
| `Char_ForwardSetModel` | Runs the step of a character that is hit (Char_StepStruckF2); the number is not used |
| `func_005A39E0` | Runs one helper in two steps of a character: action 1 step 0xBA and action 4 step 9 |
| `Char_CancelHitReactionOnEasy` | Makes a hit harmless when the character holds the charm, or when the difficulty is the lowest and a game option is off |
| `advance_four_tracks_then_blend` | Moves the four motion tracks of an actor on by one step, blends them by the weight given and, for a character, notes whether its motion has passed its marked ... |
| `Char_ClassifyFloorSlope` | Tells which way the floor ahead slopes against the character's heading: 0xFF when there is no suitable floor ahead, otherwise 2, 0 or 1 by the turn between them |
| `Char_TakeStepMove` | Limits the character's forward step to 10 units |
| `Char_ShowHeldItem` | Shows the item a character holds in its hand |
| `Char_RunActionOneChecks` | Runs the step check of the character's action 1 step, unless a status bit that blocks it is set |
| `Char_IsAvailableToEnemy` | Tells whether a character is still in play for the enemy that asks: not in status 8 or 0x400, not out of the game and not in one special state |

### [char_walk_to_spot_steps.c](char_walk_to_spot_steps.c)

| Function | What it does |
|---|---|
| `Char_FloorUnder` | Looks up the floor under another place for a character, without moving the character |
| `Vec_AddTo` | Adds two sets of three numbers: d = a + b |
| `Char_WalkToSpotThenSlideActions13And47` | Normal action, steps 0x13 and 0x47: the character walks to its spot and plays one long animation there |
| `Char_WalkToSpotThenSlideWithDoorMotion` | Normal action, steps 0x14 and 0x3B: the character walks to its spot and plays one long animation there, with no shadow |
| `Char_FallDownLieAndGetUp` | A character falls down, lies there, and gets up |
| `Char_ClimbToDoorLevelThenPlayAction` | Normal action, steps 0x35, 0x5E and 0x63: the character climbs up or down to the level of a door spot, then plays the step's animation |
| `Char_WalkToSpotThenPlayThreeMotions` | Normal action, step 0x12: the character walks to its spot and plays three animations in a row |

### [character_common_work.c](character_common_work.c)

| Function | What it does |
|---|---|
| `Char_StepCollSphere` | Keeps last frame's collision sphere (0x1AC), then moves it towards the one it is changing to (0xCB8) over the frames left in 0xCB2 |
| `Actor_QueueTagged` | Queues the character for this frame's later work, unless bit 2 of 0x54A or the game state's unk28 says not: request (1, 0) for an NPC or, online, another ... |
| `Char_RotatedDisplacement` | likely: Char_ApplyVelocity (high; it only does what the line above says) |
| `Char_UpdateMatrix` | The character's world matrix (at 0x50) from its angles and position, its facing (0xA8), and the frame's pushes (0xD8 in its own frame, 0xE4 in the world's) ... |
| `Char_UpdateHeldItem` | Uses the item in hand, as bit 31 of status asked |
| `Char_IsInFrontOf` | Whether p's heading (how 0) or the direction to p (how 1) is within 90 degrees of o's heading |
| `Player_PutAwayHandItem` | Our own player puts the item in hand away: it is remembered in unkC7F, and item event 0x20 (unkD92) is raised |
| `Char_PickAimTarget` | Picks what to aim at: the nearest enemy within the weapon's range (its byte 0xA, times 100) |

Drafts that do not match the game yet: `Char_FindEnemyInView`.

### [character_contacts_update.c](character_contacts_update.c)

| Function | What it does |
|---|---|
| `Characters_StepMoveAll` | Steps all 8 players and then every NPC along the floor with the movement flag set, then puts the enemies back on the floor |
| `update_active_player_contacts` | For each of the eight players that is active, clears its contacts and queues its shape, then updates its contact spheres |
| `Npcs_UpdateContacts` | For every NPC, clears its contacts and queues its shape, then updates its contact spheres |
| `Enemies_UpdateContacts` | For every enemy, clears its contacts and queues its shape, then updates its contact spheres (by the enemy kind's own routine where its flag 2 is set) |

### [character_steps_and_update_lists.c](character_steps_and_update_lists.c)

| Function | What it does |
|---|---|
| `func_005437C0` | Calls the update function of every object on one linked list |
| `run_four_active_large_callbacks` | Calls the update function of each of the four large actors that is active |
| `actor_phase_sequence_motion02fc` | Plays the motion D_006D54B0 of action 0x25 and stays in it |
| `actor_phase_sequence_motion02fd` | Plays the motion D_006D54B8 of action 0x25 and stays in it |
| `func_00551FF0` | Calls the update function of every object on one linked list |
| `Char_StepAimCheck` | Breaks off the actor's action: for a zone, for a pressed 0x20 or 0x10, and (to action 2, substate 9) once control 8 or both controls of 0x440 are let go; ... |
| `Npc_BreakOffAction4` | As Char_StepAimCheck, with control 4 |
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
| `FlagTest` | Is event flag n set? (The word is read into a local first: that is the original's operand order.) |
| `tick_four_decimal_digit_code_menu` | The menu of a four digit number: confirm, edit, compare with the code of the game's mode; the right code sets the event flag |
| `tick_four_alphanumeric_code_menu` | The menu of a four character code: each of three codes sets its own event flag (args[0] to args[2]), the third only after flag 0x13; message args[4] + n tells ... |

### [collapse_and_room_sound_steps_f2.c](collapse_and_room_sound_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StartCollapseA` | Starts a character that has no health left: sets its flags, stops its motion, announces that it left the room and plays its death sound for the machine that ... |
| `Char_StartCollapseB` | Starts a character that has no health left: sets its flags, stops its motion, announces that it left the room and plays its death sound for the machine that ... |
| `Task_StartRoomSoundA` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Task_StartRoomSoundB` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Enemy_RunFrameUnhittable` | Runs one frame of this enemy: sets its movement and enemy flags, makes it unhittable and runs the handler for its action |
| `Job_ResetAndAskOtherToWait` | A job step: resets the actor to type 3 and asks the other actor to wait for an interaction (reaction 5) |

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

Drafts that do not match the game yet: `Npc_WayStand`, `Char_GetStrideFrame`, `Zone_Trigger`.

### [collision_proxies_f2.c](collision_proxies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CollisionProxy_ClearTouch` | The touch handler of collision proxy type 12: clears the zone's active flag |
| `Zone_StepShutterHitF2` | Steps a shutter or breakable lock zone hit by a player, updating its lock durability, flags, and stand pose |
| `CollisionProxy_StartJobOnTouch` | When a character we control touches the zone, starts job 9 in slot 8 with the zone's values |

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

### [contact_sweep_tracked_point.c](contact_sweep_tracked_point.c)

| Function | What it does |
|---|---|
| `Identity_S32` | Returns its argument unchanged; keeps the compiler from folding the value away |
| `Identity_F32` | Returns its argument unchanged; keeps the compiler from folding the value away |
| `Contact_SweepTrackedPoint` | Sweeps the point `ref` (on the actor's skeleton, or its own bone) from where the record last saw it to where it is now: against the actor grid (kind 1, twice ... |
| `Contact_SweepSegmentWithMargin` | As Contact_SweepSegment, with the segment's margin passed to the test against the characters, and without the debug line |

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
| `func_00553FE0` | A task that drops an effect 51 units a frame |
| `func_005540D0` | A task that plays a sound each time it is triggered, at most once every quarter of a second, and ends when its event flag is set |
| `func_005541A0` | A task that plays one of two sounds, picked at random, each time it is triggered and ends when its time is up |
| `Task_SoundWhenEffectDrops` | A task that follows an effect and, the first time its height falls to the watched level, plays one of two sounds where it is |
| `Task_SoundAtEffectStage` | A task that follows an effect and plays one of two sounds when the effect's stage counter reaches the watched number |
| `Effect_Spawn41AtBone` | Starts effect 0x41 at a bone of the actor at the actor's own height, scaled by `scale` unless that is 1 |
| `spawn_surface_effect89` | Puts effect 0x89 just above the floor below a point, but only where that floor is of kind 0x81 |
| `Effect_SpawnTintedAtSurface` | Puts a tinted effect (0x1E, 300 frames) just above the floor of kind 0x81 below a point, when the character stands at or below that floor |
| `Effect_StartScaledAndTinted` | Starts an effect like Effect_SpawnWithDelay and then scales it and tints it, each only when asked |
| `Effect_SpawnWithDelay` | Starts effect `id` at an offset from a matrix, or at the origin |
| `Effect_StartPairAtPoint` | Starts effect 0x6D at a point and, with it, a second effect that waits a random 0 to 9 frames |
| `Effect_StartThreeAroundPoint` | Starts three effects around a point: one 30 units above it and two at it, the second held back for 3 frames |

### [effect_starters_and_model_slot_raise_f2.c](effect_starters_and_model_slot_raise_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Raised` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Char_StepScriptedMotionD9` | Step 0xD9 of action 1: plays one scripted motion of the character once, then returns it to its standing action and motion |
| `Char_PlayShortMotionThenStandF2` | Plays a short motion from a table without a blend, waits for it to end, then makes the character stand |
| `Char_WalkToDoorSpotThenPlayMotionF2` | Walks a character to the spot in front of a door, plays a short motion there and then makes it stand |
| `Effect_StartTurnedDelayed` | Starts effect 0x62 at a point with a random turn about the vertical axis, after `life` frames, and scales it unless `scale` is 1 |
| `Effect_SpawnFromRequest` | Starts the effect group a request names: kind 0 a flame group, kind 1 effects 0x81 and 0xC2 (the second held for 3 frames), kind 2 effect 0x41 with a 26-frame ... |
| `Effect_StartNearMatrixTowardCamera` | Starts effect 0x62 at a random point near an actor's matrix, moved 30 units toward the camera |
| `Effect_StartThreeGroundEffects` | Starts three ground effects (0x28 with a random spin, 0x29 and 0x2A) just above the floor under a point, all turned a quarter turn |
| `ModelSlot_RaiseAlongCurve` | A task that raises a model slot along a keyframed curve, with a sound at the start, and unbinds the slot when the curve ends |

### [effects_npc_walk_and_room_cells_f2.c](effects_npc_walk_and_room_cells_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_U32` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Identity_S32` | Returns its argument unchanged; keeps the compiler from folding the value away |
| `Identity_F32` | Returns its argument unchanged; keeps the compiler from folding the value away |
| `Effect_StartSplashOnFloorHit` | Plays the effect's start sound once, then casts a short segment downward |
| `Effect_UpdateSpinParticle` | Moves a spinning particle: its rotation, its offset (turned by the spin angle) around the base position, the offset's speed and its acceleration; once its ... |
| `update_camera_adjusted_effect` | Updates an effect that has several parts: the first frame takes the owner's value; each frame it samples every part, pushes the ones that were sampled toward ... |
| `Enemy_RaiseEventFlagWhenTimeUp` | Keeps the enemy from being hit and counts its timer down |
| `Enemy_ResetKindBAndEDelays` | Resets the delay of every active enemy of type 0xB or 0xE in the room's pool to one second |
| `Pose_LaunchArc` | An effect that is thrown in an arc toward the chosen target |
| `func_005542A0` | A task that waits a number of frames and then ends as soon as its event flag is set |
| `Enemy_IsTypeAllowed` | Tells whether an enemy type may appear: its bit is set in the allowed table |
| `DoorZone_TouchPrompt` | A character stands on a door's zone |
| `Model_AdjustRootY` | While the head bone is higher above the feet than a limit, lowers the model's root bone by the excess, scaled by the character's size, so that tall poses stay ... |
| `Room_ClearUnusedScratch` | Clears a 12-byte local buffer that nothing reads afterwards, so it does nothing the game can see |
| `Room_FillCellsByDifficulty` | Fills the 128 by 32 cells of the room work area with the value the difficulty table gives for the current difficulty |
| `Contact_SweepTrackedPoint` | Sweeps a point on an actor's skeleton from where the contact record last saw it to where it is now, against the other actors and then the room |
| `Effect_SpawnSurfaceEffectAtBone` | Spawns the surface effect of an actor at a bone of its model, if the floor under that point is of kind 0x81 (or any kind in mode 1) |

### [effects_pools_and_room_camera.c](effects_pools_and_room_camera.c)

| Function | What it does |
|---|---|
| `Room_StartEffectSet` | Makes the effects of room 23 (kind 0) or room 20 (kind 1) of scenario 1 |
| `Effects_EndFlaggedEffects` | Sends every effect that carries the end flag to step 2 |
| `Effect_WaitThenShow` | Waits out an effect's delay, then shows it and runs its step 2 |
| `Char_StartStepD9` | Starts action 1, step 0xD9 (what the step does is not known) |
| `Char_StartStepDASynced` | Starts action 1, step 0xDA and tells the other players (message 3) |
| `Char_StartStepDB` | Starts action 1, step 0xDB (what the step does is not known) |
| `Char_StartStepDCSynced` | Starts action 1, step 0xDC and tells the other players (message 3) |
| `Char_StartStepDFSynced` | Starts action 1, step 0xDF and tells the other players (message 3) |
| `Char_PlayShortMotionThenStand` | Plays a short motion from a table without a blend, waits for it to end, then makes the character stand |
| `Char_WalkToDoorSpotThenPlayMotion` | Walks a character to the spot in front of a door, plays a short motion there and then makes it stand |
| `Char_WalkToSpotThenHoldMotionWithFlag` | Motion kind 0x10 at a spot: walks to it (unless within 40), slides into place on motion D_006D54D0, plays D_006D54E0 and holds it for 434 frames (217 at double ... |
| `Room_ModelOfTableEntry` | Returns the room model number for entry id (below 16) of the room data's first table; 0 for a higher id |
| `Shot_Alloc` | A new (cleared) shot with its place in the pool, put last in the list, or first when last is 0; NULL when none is free |
| `Shot_HideAndFree` | Hides a shot and gives it back to its pool |
| `Shot_ShowOnFirstFrame` | Shows a shot on its first frame |
| `JointEffect_Update` | Ends the fade of a joint effect when its owner is gone (JointEffect_FadeOutWhenOwnerGone), then runs the effect's step |
| `JointEffect_UpdateParts` | Updates the parts of an effect on a joint and moves it to its last step once they are through |
| `Char_ItemStep8ZoneCheck` | Step 8 of action 2: for a player's character, checks the zones and idle actions and returns 1 when one started |
| `Char_ItemStep12ZoneCheck` | Step 12 of action 2: the same check as step 8, for a player's character |
| `Char_FindItemPlaceByCount` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Job_IsOtherPlayerInStepC5OrC8` | Tells whether another active player is in action 1, step 0xC5 or 0xC8; always 0 for a job whose first argument is 10 |
| `PoseJob_Run` | Runs a pose job's step; the job is cut short when the control lock is set |
| `PoseJob_Start` | Starts a pose job at step 1, with step 3 to go back to, and starts reaction 5 for the character |
| `Job_FadeRoomModelsByEvent` | For event 41 and event 47, starts fade effects on room models (each ends at its own event flag), then ends the job |
| `SlidingModel_Update` | Runs the handler for the sliding model's current step, then pushes anything touching it out of its rectangle |
| `SlidingModel_FinishCycle` | Ends one cycle of the sliding model with a sound: back to action 1, and the event flag it set is cleared |
| `EnemySet_SendEvent49` | In an online game, tells the other players about an enemy set (event 0x49), unless it is scripted |
| `Job_EndKind20` | Ends the job (the entry for job kind 20) |
| `Job_SendKind3ToStep7` | Sends this machine's player's job of kind 3 to step 7 |
| `Job_SendOwnKind4ToStep5` | Sends this machine's player's job of kind 4 to step 5 |
| `Job_EndRegistered` | Ends the job (the entry of a second kind that ends the same way) |
| `Char_StartPush` | Sets a push that moves a character to a point over a number of frames (at least 1), with no movement or turn per frame yet |
| `Camera_AskForKind5View` | Asks for the room camera's kind 5 view (started on the next frame) with four values |
| `RoomCamera_ClearOverrides` | Clears the two camera records that RoomCamera_RememberRecord keeps, the forced camera's timer and four room bytes |
| `RoomCamera_RememberRecord` | Keeps a camera record in one of two places, by a byte of the record |
| `CutWork_Clear` | Clears the work area of the cutscene camera |
| `Zone_SetRoomBitOnEntry` | A zone's function: a player's character that steps in sets the room flag bit that the zone names, when its id is 0 |
| `Zone_SetOrClearRoomBit` | A zone's function: sets or clears the room flag bit that the zone names (by the zone's value) and turns the zone off unless it is marked to stay on |
| `Zone_TurnOff` | Turns a zone off |
| `Char_StartStepF` | Starts action 1, step 15 without saving where it starts |
| `Char_OrMotionTrackEvents` | Sets event flags on the first two motion tracks of a character: the low four bits of the byte go to the first and the high four to the second |
| `func_005A7D30` | Ends an effect when the character it belongs to has left action 2, step 11, then passes on to the common effect update |
| `func_005A7D70` | Passes straight on to the common effect update |
| `Task_FlickerThenFadeLight` | The task of a flickering light (the one func_005A7D30 and func_005A7D70 pass on to): for 44 frames (22 at half rate) its red and green swing with a sine of the ... |
| `RoomCamera_RunItemOrDoorView` | Each frame, holds the room camera on this machine's player: behind and turning with the character while it uses an item (kind 1), or looking through the door ... |
| `SoundSlot_Alloc` | Takes a cleared sound slot from the free ones and links it in (at the front when `at` is 0, else at the back); NULL when none is free |
| `Effect_Spawn62AtPoint` | Makes effect 98 at a point and marks it with a flag |
| `Effect_FindFirstOfKind` | Finds the first effect of a kind in the first effect list, or NULL |
| `Char_ItemActionBlocked` | Tells whether a character cannot do an action now (what: 1 pick up, 3, 9, 6, 7): its status forbids it, it is not standing, or it is too busy to use an item ... |
| `set_control_gate_4bae8d` | Sets a flag that makes the item-text job end early |
| `Char_StartStepFByTable` | The same as Char_StartStepF, in the entry of another table: starts action 1, step 15 without saving where it starts |
| `Char_StartStep8` | Starts action 1, step 8 without saving where it starts |
| `Char_SetPartOpacity` | Sets the opacity of one model part of a character (render state 0x67 to white with the stored opacity), when the part is the one the character names |
| `func_005E8600` | Empties the list of the room objects' triangles |
| `Enemy_Wither` | While its enemy set is flagged to wither, an enemy that is standing (action 1, or action 2 at step 7) loses 5 health a frame; when that would kill it, and this ... |
| `Overlay_EmptyStub` | Does nothing; a function table of the overlay points at it |
| `Zone_StepShutterHit` | Steps a shutter or breakable lock zone hit by a player, updating its lock durability, flags, and stand pose |
| `Task_StepCamHeightCurve` | Steps a keyframed vertical camera offset on gCameraPos[1] and [4] while camera override mode 5 is active |

Drafts that do not match the game yet: `RoomCamera_UpdateOverride`.

### [empty_job_slots_f2.c](empty_job_slots_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_EndAtOnceA` | Ends this job at once |
| `Job_EndAtOnceB` | Ends this job at once |
| `Job_EndAtOnceC` | Ends this job at once |
| `EffectJob_EndAtOnce` | Ends this effect job at once |
| `ScenarioTask_RunTypeHandlerA` | Runs the handler for the task's type from a table (one of the scenario tasks) |
| `Job_EndAtOnceD` | Ends this job at once |
| `Job_EndAtOnceE` | Ends this job at once |
| `ScenarioTask_RunTypeHandlerB` | Runs the handler for the task's type from a second table (scenario tasks of types 27, 29 and 30) |
| `Job_DoNothing` | Does nothing: the handler of the job slots that need none |

### [enemy_frames_and_small_tasks_f2.c](enemy_frames_and_small_tasks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_RunFrameByAction` | Runs one frame of this enemy: finds the distance and angle to its target, runs the handler for its current action, marks it as down once its health is gone and ... |
| `func_00548D70` | Switches the enemy to a new action and remembers the old one |
| `Enemy_TickWaitAsRoomOwner` | Counts down this enemy's idle wait on the machine that owns its room |
| `Item_RunTextTask` | The task of a special item's text |
| `func_00590380` | Finds the job of this character that runs the function in the table slot D_00718828, marks it and steps it once |
| `CollisionProxy_DoNothingForType10` | Does nothing: it is the handler of collision proxy type 10 |
| `func_005A90B0` | Passes the task on to the cleanup function for tasks |
| `OwnerTimer_Task` | A task that counts down the allowance of its owner's kind and ends one frame after it runs out |
| `Enemy41_PlayMotionEventsF2` | Plays the sounds, footsteps and attacks that go with each motion of enemy type 41 as its listed frames pass |
| `Enemy_IsRoomOwnedHere` | Tells whether this machine owns the enemy's room, where the session asks for an owner |
| `Enemy_HideAtStart` | In step 0 hides the enemy, stops its shadow and starts motion 0x66 on all tracks |

### [enemy_messages_knockback_and_motions.c](enemy_messages_knockback_and_motions.c)

| Function | What it does |
|---|---|
| `Enemy_SendChangedMessage` | In an online game, tells the other players about an enemy (event se; 0: none) when its message has something new |
| `EnemySet_MoveThroughLinkAndTell` | Moves an enemy's set entry to the room and place a door link leads to (a point of that room's route, or where it was when there is none) and tells the other ... |
| `Enemy_TellOthersFlag` | In an online game, queues a four-byte message (3, m) about an enemy set for this machine's player, unless the enemy is scripted |
| `Enemy_SendScenarioMessageOnce` | Once for each enemy (when its enemy set is run by this machine), tells the other players one of four messages (0 to 3) taken from a table for the scenario |
| `Knockback_StartRandomPair` | Sets up an enemy's two knockbacks to wait 2 frames, with arguments from one of four pairs picked at random (0xFF is none) |
| `Quat_AlignToAxis` | Builds the turn that lines a direction up with a fixed axis: kind 1 is one turn, kind 2 two turns multiplied together, any other kind is no turn |
| `Quat_FromDirections` | Builds the turn that carries direction a onto direction b (from the normalised sum of the two, their outer and inner products) |
| `Enemy_HasTouchedCharacter` | Tells whether the character that an enemy has touched still exists (the second one it touched, or the first when there is no second) |
| `Enemy_StartMotion` | Starts a motion on all of an enemy's motion tracks, from the motion table of its type |
| `Enemy_StartMotionOnTrack` | Starts a motion on one motion track of an enemy, from the motion table of its type |
| `Enemy_StartAction1ByOnline` |  |
| `Npc_MayInteractWith` | Tells whether enemy t notices victim p: not while t is in action 2 or p is out of the fight (when p is down it forgets p), nor while p is in some motions; ... |
| `Enemy_GetScale` | Gives an enemy's size, the scale of its variant |
| `Enemy_StartReactionTimer` | Starts the timer of an enemy's reaction: online, when another player runs the enemy, its enemy set's timer restarts by difficulty (plus 2 up to 255); otherwise ... |
| `Enemy_StartReactionTimerAtStep` | The same as the function before it, but keeps the given step instead of the current one |

Drafts that do not match the game yet: `Enemy_RunKnockbacks`.

### [enter_steps_and_enemy_frames_f2.c](enter_steps_and_enemy_frames_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_PlayOrContinueMotion` | Starts a motion on every track of the actor, blended over 10 frames, unless it is already playing; then it just moves the animation on |
| `Pos_AdjustForFloorBand` | Finds where a character that moves from `ref` to `pos` ends up: at `pos`, unless objects are placed in the room and `ref` is 50 to 250 units above the floor ... |
| `Reaction23_EnterStepDA` | Reaction 0x23: puts the character into step 0xDA of action 1, saves where it starts and sends its state to the other players |
| `Reaction16_EnterStepDC` | Reaction 0x16: puts the character into step 0xDC of action 1, saves where it starts and sends its state to the other players |
| `Char_ChooseNoActionInStepDF` | Step 0xDF of action 1 never chooses a new action: it always returns 0 |
| `func_00554250` | Ends an effect when its timer runs out or when it has been touched, and gives its pool record back |
| `GammaHunter_EnterStep7` | Puts the gamma hunter in step 7 of action 1 |
| `Enemy16_EnterStep7` | Puts enemy type 16 in step 7 of action 1 |
| `Player_IsBusyOrFlagged` | Tells whether our player is held still: it has status 0x4000000 or func_0058EBD0 says so |
| `func_0058EBD0` | Tells whether the game byte for it is set or our player is frozen (status 0x8000000) |
| `EnemySet_StepCounter` | Moves a counter of the enemy set of the enemy the zone touch records up (1) or down (0) by one, unless the counter is unused (0xFF) or a game byte is off |
| `Job_PlaceCharacterAtStandPoint` | A job that, once, gives the character the place to stand and the heading of its entry in the table, and then sends the character's reaction for that entry |
| `func_00590010` | Completes an interaction job |
| `Job_IsOtherPlayerBusy` | A job test: returns 1 when args[0] has bit 0 set and another player is in action 1, step 0xC5 or 0xC8; otherwise 0 |
| `Scenario_RunSpecialStep` | Runs the extra step that some scenarios have: the actor event record in Desperate Times, and a helper in the three elimination scenarios |
| `func_00595390` | Starts the callback task that runs a scripted move with the given numbers, and keeps a game flag raised while that task exists |
| `TentacleTip_StartBaseMotion` | Starts the tentacle tip's base motion: motion 0xB from frame 50 when it is down (action 4), otherwise motion 0 |
| `TentacleTip_PickTarget` | Picks the tentacle tip's target within 250 units and checks its contact; returns 1 when either finds something |
| `TentacleTip_EnterStep7` | Puts the tentacle tip in step 7 of action 1 |
| `Enemy32_EnterStep12` | Puts enemy type 32 in step 0x12 of action 1 |
| `Dog_EnterStep8` | Puts the dog (and type 65, which shares the slot) in step 8 of action 1 |
| `Enemy30_EnterStep8` | Puts enemy type 30 in step 8 of action 1 |
| `Actor_StartBoneEffectOnFrame` | Starts the effect at bone 5 when the actor's animation passes the given frame |
| `Licker_EnterStepF` | Puts the licker in step 0xF of action 1 |
| `Reaction24_SetCommandFlag` | Reaction 0x24: sets a command flag of the actor |
| `Reaction28_SetCommandFlagAndMark` | Reaction 0x28: sets the command flag of the actor and a second mark byte |
| `GiantSpider_EnterStep8` | Puts the giant spider in step 8 of action 1 |
| `Enemy_RunFrameByActionWithMessage` | Runs one frame of this enemy: sets its flags, runs the handler for its action and sends the action it chose to the other players |
| `Enemy_StartHiddenWithOneHealth` | The enemy's first action: it starts hidden with one health, and its timer runs out after one update |
| `Enemy_RunStepA` | Runs the handler for the enemy's current step |
| `Enemy_WaitForTarget` | While this machine owns the room and the step is 0, counts down a wait |
| `Enemy_RunStepB` | Runs the handler for the enemy's current step in its second table |
| `Enemy_RunStepFlagged` | Raises flag 0x10 of the enemy's set in gEnemySetsDead (the sets' dead flags) and runs the handler for its current step |
| `Enemy_RunStepUnhittable` | Makes the enemy unhittable and runs the handler for its current step |
| `Enemy_ChooseStepNearPoint` | Remembers the enemy's action and step, then picks a new step of action 1: 2 once the event flag is up, 0 within 70 units of a fixed point and 1 otherwise |
| `Enemy_SwitchAction` | Saves the enemy's action and step, starts the given ones with their timers and tells the other players |
| `Enemy_ReadTargetForMatch` | Reads the enemy's target and a byte and does nothing else |
| `Enemy_ResetTimersForAction` | Clears the enemy's two timers and, in action 1, sets a random wait at step 0 or 90 frames at step 1 |
| `Enemy_RunFrameFlagged` | Runs one frame of this enemy: sets its movement and enemy flags and runs the handler for its action |
| `Task_StartTableEffect` | A task that starts the effect listed in a table, picked by the task's own byte, and then ends |
| `Enemy_Hide` | Hides the enemy |
| `apply_variant_e_deltas` | Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder unless its first state byte is 2), moves the ... |

### [event_jobs.c](event_jobs.c)

| Function | What it does |
|---|---|
| `Job_EnemyInZoneEvent` | Event job: sets its event flag when an enemy of kind 1 stands in the zone (kind 3) with the flag's id, then ends |
| `Job_RandomSoundEvent` | Event job: once its event flag is set, one time in 16 plays sound 0x85 or 0x86 and sets player flag 0x32 or 0x33 (by args[4]) |
| `Job_SoundPairEvent` | Event job: once event flag 0x2000 of word 3 is set, plays sound 0x35 and 20 frames later 0x36 |
| `run_active_jobs` | Calls every active job of bank 0; when the session is offline, also those of banks 1 and 2, each with the player number set to its bank |
| `install_job` | Start job `slot` of the given kind for `player` (offline) or for us |

### [fall_stand_and_motion_steps_f2.c](fall_stand_and_motion_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Pose_FallForward` | A falling effect: it starts a fall at speed -2, moves forward by one and a half times its facing and down by the fall speed, and when it reaches the floor ... |
| `Char_StartStanding` | Puts the character in action 1, step 0 and starts its standing motion |
| `Sound_StepPositional` | A task for a sound that follows a place: it starts the sound at the volume and pan the listener's position gives and, each update, eases them toward the new ... |
| `Variant_KeepOrPickMotion` | Starts a motion from the given frame, blended over 10 frames in action 1, unless it is playing already, in which case the animation just goes on |
| `Enemy_PlayMotion2Step` | Step that starts motion 2 in its first phase and keeps the animation going in its second |
| `Enemy_PlayOrContinueMotion` | Starts the given motion (blended, unless the enemy is in action 0) or lets it go on when it is playing already |
| `Enemy_RunFrameSavingPlace` | Runs one frame of this enemy: saves its previous position and angles, then runs the handler for its action |

### [floor_effects_and_bone_points.c](floor_effects_and_bone_points.c)

| Function | What it does |
|---|---|
| `spawn_surface_effect89` | Puts effect 0x89 on the floor under a point when that floor, looked for from 300 units above, is of kind 0x81: 2 units above it, with a random heading |
| `spawn_surface_effect1e` | Puts effect 0x1E on the floor under a point when that floor, looked for from 200 units above, is of kind 0x81: 3 units above it, with its own colour override ... |
| `spawn_scaled_effect_by_table` | Starts the effect the table D_006D7D08 names for index at a point, scaled unless scale is 1, and plays the sound beside it in the table (-1: none) |
| `spawn_fade_effect51` | Written this way so it rebuilds the original exactly; the game plays the same |
| `camera_halfspace_ramp` | 0 for a point behind the camera or nearer than `near`, 1 beyond `far`, and in between a ramp from 0 to 1 over the distance |
| `spawn_yaw_effects_72_73_74` | Puts three effects 2 units above an actor's position, turned to its heading: 0x72, 0x73, and 0x74, which is also turned a quarter turn about x and lasts 300 ... |
| `create_random_surface_mark` | Written this way so it rebuilds the original exactly; the game plays the same |
| `set_head_node_height_by_mode` | Sets the height (local y) of the model's bones 24 and 26 by mode: 0 and 3 the table's first value, 2 its third, 1 halfway between; mode 3 also shows the second ... |
| `average_joint_points` | The average of up to two points fixed to joints: each offset is turned by its joint's matrix and moved to the joint; joints below 0 are skipped |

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
| `AlphaHunter_ResetStep` | Written this way so it rebuilds the original exactly; the game plays the same |
| `AlphaHunter_TakeHit` | Answers a hit on the alpha hunter: notes the attacker and the side the hit came from (turning round first when it was in motion 0x1C and high enough), plays ... |

### [hide_actor.c](hide_actor.c)

| Function | What it does |
|---|---|
| `Enemy_HideAndZeroHealth` | Hides the actor and its shadow, clears four of its bytes and takes its health |

### [hit_sweep_drafts_f2.c](hit_sweep_drafts_f2.c)

**File 2 only.**

Drafts that do not match the game yet: `record_hit_on_target`, `Hit_SweepSphereOnTargets`, `record_volume_hit`, `Hit_SweepAngularVolume`, `Zone_StartReactionOnTouch`.

### [item_and_owner_effects.c](item_and_owner_effects.c)

| Function | What it does |
|---|---|
| `Effect_NewPoisonEffect` | (A poisoned player) its effect |
| `Item_SpawnPickUpEffect` | The effects some items carry (a glow and the like), started on their thing o |
| `Actor_StartFollowEffect` | Starts t's effect n (a kind 0x32 effect following t), except for type 1's flagged variants |
| `Effect_InitOwnerEffect` | Sets effect p up as kind 0xF, entry k of D_006D5660 (with b), for owner |
| `Effect_HoldThenFree` | An effect's update: step 0 takes its owner's position as its offset and waits 10 frames in step 1, then Shot_HideAndFree |
| `Effect_OffsetThenCountdown` | An effect's update: step 0 lowers its z by 400; step 1 counts unkC down while unk116 is clear |
| `Effect_StepOrangeLight` | An effect's update: step 0 hides it, makes effect 0x55 at its position and tells its owner (create_orange_light_task); after 0x4B frames it sets bit 0 of ... |

### [item_follow_bone_basis.c](item_follow_bone_basis.c)

| Function | What it does |
|---|---|
| `Item_FollowBoneBasis` | Aligns an attached item's matrix and position to a normalized bone basis and scaled offset on character o |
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
| `start_sliding` | Starts the sliding action when bit 0 of D_0048ADDC is set: stops the slide's speed, starts three looping sounds and plays sound 0x7A |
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

### [light_puzzle_and_blink_jobs_f1.c](light_puzzle_and_blink_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StartAction1Step37` | Puts the character in action 1, step 37 and clears its next step |
| `Job_ClearViaTableEntry` | Ends the job: a table entry that only calls Job_Clear |
| `Job_BlinkModelPairs` | Job: args[2] pairs of room models, numbered from args[3] (two each), resolved to model slots (kept in args[0x13]) |
| `Job_RunLightPuzzle` | Runs the 4 by 4 light puzzle: pad presses move a cursor over the grid and flip a pattern of lights around it; when all 16 are lit it sets an event flag |

### [linked_sequence_actor_f1.c](linked_sequence_actor_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `follow_linked_sequence_actor` | A linked sequence actor that follows the actor in unk24 |

### [model_bones_and_leg_chains.c](model_bones_and_leg_chains.c)

| Function | What it does |
|---|---|
| `compose_model_node_matrix` | A bone's world matrix from its parent's (whose scale px, py, pz it takes back out): its own scale (0x104, also into scale for its children), turn (0x40) and ... |
| `update_model_hierarchy` | Updates the skeleton from its root bone under the world matrix m |
| `walk_model_node_child` | Updates bone and its children and siblings from parent: each with an IK chain on it runs its callback (0x178; compose_model_node_matrix also gets the scale and ... |
| `IkMiddleBone_NoOp` | The chain's middle bone: posed with its first (solve_two_link_model_constraint) |
| `Char_PoseSkeletonWithFootIk` | The feet on the floor: with any chain on, each leg's chain (0x560, 0x620) aims at its foot and lifts it to the floor under it (0xAA0, 0xAA4), then the skeleton ... |
| `Char_SetupLegIk` | Fits two-link constraint frames to the actor's model bones |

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
| `MotionEvents_Set9` | Plays the sounds, footsteps and effects for the characters whose motion set is 9: motions 0x65 to 0x68, 0x125 and 0x12C, at their frames |
| `Script_CheckCharacterCondition` | Runs one condition of a script against a character: mode 1 or 2 compares its player number or its character with the value (the result must equal what the ... |
| `Room_UpdateDoorsAndSwitches` | Runs the room's 16 interaction records once a frame |
| `tick_item_action_nine_task` | A task that follows a character using an item |
| `TentacleTip_SetStepTimers` | Starts the timers of the tentacle tip's step: a random time scaled by the frame rate that depends on the step |
| `TentacleTip_HandleHit` | Answers a hit: takes the damage it was dealt and, when that kills the tip, marks its enemy set as dead, starts the step of action 4 that suits how it was hit ... |

### [motions_shots_and_room_part_tasks.c](motions_shots_and_room_part_tasks.c)

| Function | What it does |
|---|---|
| `Char_FindPosePlace` | Where character o stands, and which way it faces, for pose id: from 0x10 on a fixed pose (find_fixed_interaction_pose), below that func_005510C0's |
| `Char_StartDoorOrPose` | Starts a character on a door or pose by kind: 1 and 5 walk through the door, 2 and 4 use their own starts, 0 and 3 do nothing |
| `Room_FindModelIndex` | Finds where a room model number is in the room data's table of 16 and returns its index; 0xFF when it is not there |
| `Shot_Fire` | A character fires its held weapon: starts a shot from the muzzle matrix and position (or from the weapon's own model for weapons that need it), with the ... |
| `Shot_Create` | Creates a shot for a character in the current room: it flies from the given matrix, position and angles for 180 frames |
| `Shot_CreateSilent` | The same as Shot_Create but it plays no sound for the new shot |
| `Shot_Update` | Runs one frame of a shot: counts its life down, gives it back to its pool at 0, then runs the function for its kind |
| `Task_ShakeRoomPartByCounter` | Follows one of the room's counters with a child that shakes a room part: the child starts again from the part's pose when the counter drops to 0 or changes, ... |
| `Task_TurnRoomPartByCounter` | Follows one of the room's counters (two event flags can clear it): starts a child that turns a room part, tells it each time the counter changes (with a ... |
| `Task_MoveFourRoomParts` | Starts four children that each slide a room part, steps through their three acknowledgements (with a sound after the first and the second), waits, then sets ... |
| `Task_MoveFourRoomPartsWithGridBit` | Task_MoveFourRoomParts with the modes D_0023A810, which also holds a player flag while it runs, and sets its room grid's bit (D_003938E8, bit col + 28) between ... |
| `Task_RunCodeEntry` | Runs the four-digit code lock: asks first, lets the player enter the digits, then compares them with one of four codes chosen by room flags |
| `CodeEntry_RedrawLine` | Redraws the four-digit code line: the digit under the cursor in the selected style, each digit as its character |
| `update_item_text_task` | Runs the text of a special item: asks for confirmation with the item's name and prompts shown; on yes it notes the item among those collected and deactivates it |
| `Char_CopyMotionTrackBones` | Copies the bones that one motion track moves from a character's first skeleton to its second |
| `Char_NoteMotionSource` | Notes which motion set a motion comes from: the shared set or the character's own, the character's number (players) or 10 (NPCs), or another character's (the ... |
| `Char_UnpackMotionRef` | Unpacks motion reference m (set 0xF: the character's own entry, m's last number on) |
| `Char_GetMotionRef` | Returns the motion reference for a motion id: ids from 0x1000 are plain, from 0x2000 depend on the held weapon and the character's condition, from 0x3000 on ... |
| `Char_GetMotionSet` | Returns the motion file for a motion set number: the character's own three sets, or those of another character (the one it follows or the one that hit it) |
| `Char_GetMotionEndFrame` | The length in frames of motion id's first motion track (which 0) or second one (1) |
| `Char_GetMotionLoopFrame` | The frame that motion id's first motion track (which 0) or second one (1) loops back to; 0 when it does not loop |
| `Char_MapFrameToMotion` | Where a motion track is in motion id, mapped from the frames of the motion it is playing onto the frames of motion id (from its loop frame to its end frame) |
| `Char_StartMotion` | Starts motion id on a character from the start frame a, blending over b frames; some weapon, condition and character cases start a different motion first |
| `Char_StartMotionRef` | Starts motion reference m on a character and records its id (the reference's last number) as the character's current motion |
| `Char_TakeStepMove` | Takes the root bone's forward move out of the step motions into the character's own step distance (0 to 10), for motion 0x67 while it runs; other characters ... |
| `Char_ClearRequestsAndPushWalls` | Clears the queue of character requests and the push walls |
| `CharRequest_ClearQueue` | Clears the queue of character requests |
| `Effect_Spawn54AtOffset` | Makes effect 84 at an offset on a matrix (at its origin when the offset is NULL) |
| `Enemy_SpawnEffect80OnBody` | Every fifth or sixth call, makes effect 128 within 25 units of a randomly picked one of ten parts of an enemy's model |
| `test_actor_below_surface_type81_query` | Tells whether the floor found 200 units above a character is of kind 0x81 and the character is at or below its height |

Drafts that do not match the game yet: `Char_ApplyMotionRef`.

### [not_sorted_yet.c](not_sorted_yet.c)

| Function | What it does |
|---|---|
| `NoTagsLeft` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Identity_S32` | i read through this goes second in first + i (as in the original) |
| `func_005426E0` | Moves an effect's parts one step of their program on, at the place its followed matrix gives; the frame count restarts when it runs out |
| `func_00542D00` | Runs the handler for the actor's action from jtbl_006D4F10 |
| `tick_effect_fade_after_delay` | Updates an effect, waits out its delay, then fades it out and frees it |
| `Effect_TurnParts` | Written this way so it rebuilds the original exactly; the game plays the same |
| `optional_handler_zero_stub_a` | Returns 0 |
| `optional_handler_zero_stub_b` | Returns 0 |
| `dispatch_optional_zero_stubs` | Runs the optional handler stub chosen by y (0: a, 1: b) when x is 0; both stubs do nothing and return 0 |
| `Actor_RunMotionEvents` | Before the motions advance, runs the motion events of the actor's type: a character's or NPC's (MotionEvents_Dispatch) or an enemy's (Enemy_RunMotionEvents) |
| `Motion_PassesFrame` | Whether layer's motion passes frame in this step of speed (twice as fast when Options.unkC is 1), wrapping at the loop |
| `effect_family_noop` | Empty function |
| `update_periodic_sound_effect` | Update of an effect that follows the first live effect whose type matches D_0023A794[unk4]; while the target is below height 0x45D it plays sound 0x2E or 0x2F ... |
| `update_z_crossing_sound_effect` | Update of an effect that follows the first live effect whose type matches D_0023A798[unk4]; plays sound 0x72 at the target's world position when the target ... |
| `dispatch_work_class_callback_through` | Runs the callback for the actor's class: one table when the game is idle and the actor is flagged, another otherwise |
| `patch_selected_color_markup` | Rewrites the colour tags of a message so that the selected choice shows in one colour and the others in another |
| `RoomLight_StartEffect` | Sets up the light effect for room light i |
| `Scenario_StartRenderWorkers` | Starts the scene's texture, colour and render program workers |
| `Room_StartTextureEffects` | Creates a render work item for each texture animation record of the scene, and hooks up the texture of the first plain one |
| `Room_StartColourEffects` | Creates a render work item for each global colour record of the scene and fills in its start values |
| `RoomLight_UpdateEffect` | Each frame of a room light's effect: shown only while its script mask bit (or D_0048BF88) is set; on the first frame it resets its place, scale, angles and ... |
| `func_00547F30` | Runs the handler for the actor's action from jtbl_006D53C8 |
| `func_005488B0` | Runs the handler for the actor's action from jtbl_006D5480 |
| `func_005488D0` | Starts the thing hidden in action 1, shrinks its value at 0xA8 by its number, seeds its random value and runs its first step |
| `Player_StartGrabbed` | Puts the actor in action 1, substate 0xD7 and starts its random counters |
| `Player_GrabbedMash` | Counts down a vibration timer and puts the actor in action 1, substate 0xD8 when its metric changes; returns 0 |
| `Player_GrabbedBreakFree` | Counts down a vibration timer and, once the metric has run out and a flag is set, clears a player flag and puts the actor in substate 0xD9; returns 0 |
| `func_0054E960` | Returns 0 |
| `func_0054E970` | Returns 0 |
| `func_0054E980` | Returns 0 |
| `Char_RecoverFromGrab` | As Char_PlayMotionThenIdle1, for action 0x25 and the motion D_006D54C0 |
| `update_camera_adjusted_effect` | Update of an effect that samples its parts and shifts each one shown by 15 relative to the camera until its time (unkE, down by 2 a frame) is below 0, then ... |
| `Weapon_StepShowAndHit` | Written this way so it rebuilds the original exactly; the game plays the same |
| `actor_action_two_default_zero_stub` | Returns 0 |
| `Char_MayBreakOffAction` | Tells whether the actor may break off its action: when it is idle in a zone, or when a control in mask 0xB3F is pressed and its policy allows it |
| `Char_StartAction2Step1OnControl` | Puts the actor in action 2, substate 1 when its resource and a control bit allow it (returns 1), else applies the control policy and returns 0 |
| `Char_CanBreakOffAction` | Tells whether the actor may break off its action: when it is idle in a zone, or when a control in mask 0xB3F is pressed and its policy allows it |
| `Char_HasItem198` | Returns 1 when the actor holds item 0x198 in an active slot; takes an inactive copy out of its inventory |
| `func_0055F560` | Runs the handler for the actor's action from jtbl_006D5BD8 |
| `InteractionJob_ClaimItemSlot` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Job_DigitsMatchCode` | Tells whether four digit bytes of a task match the given four-digit code |
| `display_at_most_two_indexed_resource` | Shows up to two lines of message msg from the loaded message pack (gMsgPack), at (0x50, 0x17C) and the line below, in the given colour and mode, then runs the ... |
| `str_play_vol` | Shows vol lines of the text table ch, for file frames, with priority 0 |
| `Slider_StepMove` | Counts down the actor's wait, then moves it to its next substate with the sliding contact flag set; until then slides it |
| `begin_positive_x_return_after_pause` | Counts down a pause, then starts the actor's return along positive x with a sound and a 480-frame timer |
| `advance_positive_x_return_and_snap` | Moves the actor along x and, when it reaches its limit, snaps it to its home position and ends the move |
| `EnemySet_SetByte40AndSend` | Sets byte 0x40 of an enemy set and, in an online session, sends it to the other players as message 0x39; online a set whose unk2B is 1 stays as it is |
| `write_record39_and_optionally_send` | Sets byte 0x39 of an enemy set the same way, with message 0x34 |
| `write_record2a_and_optionally_send` | Sets byte 0x2A of an enemy set the same way, with message 0x32 |
| `dispatch_guest_callback_category` | Runs the callback for the actor's class: one table when the game is idle and the actor is flagged, another otherwise |
| `compare_four_task_digit_bytes_code` | Tells whether four digit bytes of a task match the given four-digit code |
| `set_flag28_only_for_scenario23` | Sets event flag 0x28 when the scenario is 0x23 and the room is 0x20 |
| `consume_inventory_content34C2` | Job: destroys the first item 0x34C2 its player carries and ends |
| `Job_ClearPlayerFlag` | Job: clears the player flag args[0] for the job's player and ends |
| `Job_SetPlayerFlag` | Job: sets the player flag args[0] for the job's player and ends |
| `MotionEvents_Set3` | Plays the footsteps, sounds and effects of the characters whose motion set is 3, as the frames of each motion (0x65 to 0x68 and others) pass |
| `MotionEvents_Set9` | Plays the footsteps, sounds and effects of the characters whose motion set is 9, as the frames of each motion (0x65 to 0x68 and others) pass |
| `install_camera_chunk_channels` | Starts a message's camera cut from a chunk: each channel in an entry's mask (the first one set) gets the entry's keys, and the cut ends at the last time of ... |
| `collision_proxy_type_ten_empty_original` | Empty function |
| `collision_proxy_request_class_zero_actor` | For a collision proxy of a locally controlled class 0 actor, queues the actor's callback record and stores the proxy's value |
| `set_three_model_instance_scale_fields` | Sets the three floats at 4 of o's model's gMaterials entry |
| `create_delayed_sample_effect` | Creates the effect of resource 1 at pos, following a copy of the matrix when one is given, with a variant number, and starts its parts |
| `Eff_SpawnPlayerHitByFloor` | Builds a basis or look-at matrix for a player owner's contact hit and spawns its floor-dependent hit effect |
| `Eff_StepSpinShrinkFade` | Counts down a particle's delay, then jitters its base position, randomizes its spin, and starts it |
| `Char_LerpBreathNodes` | Interpolates chest breath bone y-offsets 24 and 26 toward, at, or back from the first keyframe over breathTimer |
| `Eff_SpawnAtItemSlotOffset` | Spawns effect resId at room item slot's table offset rotated into world space |
| `Job_InitFourTargetPoses` | Sets one of four fixed stand positions, headings, and walk radii from job args[0] (0x30..0x34) once |

### [not_sorted_yet_f1.c](not_sorted_yet_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `IsFlagged` | Written this way so it rebuilds the original exactly; the game plays the same |
| `func_00550220` | Starts character `a` walking through the door whose switch is `doorId`: picks its motion and the offset it starts from by the door's state and shape, and ... |
| `Offset` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Hit_ComputeDamage` | Works out the damage of a hit `rec` from `attacker` on `victim` (scaled by `scale`) and the class of reaction it asks for (0 to 2, written to `reactionOut`) |
| `Hit_ComputeDamageFromFlatTable` | As Hit_ComputeDamage, for the attackers whose table is the flat D_007074B0 (by hit code and distance band, no per-kind table) |
| `DoorZone_TouchPrompt` | Hands the character standing in a door's trigger zone the door's motion and facing; this machine's own character also marks the door as seen and notes the room ... |
| `EnemySet_RecordRoomChangeAndTell` | Records a change to an enemy's set entry (its new room, and for event 0x33 the position it was last at) in the shared message and tells the other players; only ... |
| `Turn16` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Task_TurnRoomModelAboutY` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Raised` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Task_LiftRoomModelByCurve` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Task_TurnRoomModelByCurve` | Written this way so it rebuilds the original exactly; the game plays the same |
| `EnemySet_MoveToRoomOnline` | Moves an enemy's set entry to a room and tells the other players where it is (event 0x33); then refreshes the enemy the entry is linked to |
| `Job_RunDialLock` | The three-digit dial lock: picks one of eight codes, turns the dial on the model as the player steps through the digits against a time limit (9000 frames), and ... |
| `Job_RunLightPuzzleB` | The 4 by 4 light puzzle of Job_RunLightPuzzle with other start patterns, other toggle masks and other event flags (0x1EF and 0x11C when solved) |
| `EnemySet_ApplyToEnemy` | Loads an enemy set entry's state into its enemy when the entry is in the current room (health, posture and the action its type starts in); otherwise hides the ... |

Drafts that do not match the game yet: `Char_StepReadyWeapon`, `Shot_FlyStraightThenReplace`, `Zone_StartDoorWalkFromKind1`, `Effect_FillPieceFromTrack`, `CodeEntry_EditDigitsWithRedraw`, `CodeEntry_EditDigitsAndRedrawLine`, `CodeEntry_EditDigitsAndWriteGlyphs`.

### [not_sorted_yet_f2.c](not_sorted_yet_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00545410` | Sets up a route for step 0: the usual way for variant 0, another way for variant 1 |
| `func_005454A0` | The same as func_00545410 (the second of two identical copies) |
| `resolve_scenario_callback_pointer` | Returns the entry for the given index of the current scenario's callback table, or NULL for a scenario without a table |
| `Effect_FreePartsAndSlotAF2` | Releases an effect's matrix records and returns its slot to the pool |
| `Effect_FreePartsAndSlotBF2` | Releases an effect's matrix records and returns its slot to the pool |
| `Effect_FreePartsAndSlotCF2` | Releases an effect's matrix records and returns its slot to the pool |
| `Enemy_WaitLookingForTarget` | Updates the enemy's interest in the players, plays one of two motions and counts down its wait; when it picks a target within range it reacts to it |
| `Enemy_PlayWaitMotionSounds` | Plays the sounds of motions 100 and 101 at their frames |
| `Math_PointTowardIfInReach` | Puts in `out` the point at distance r1 from a toward b and returns 1, unless b is further than r1 + r2 away (then returns 0) |
| `Char_StartStepD9F2` | Puts the character in action 1, step 217 and saves where it started |
| `Char_StartStepDBF2` | Puts the character in action 1, step 219 and saves where it started |
| `Char_StartStepDFSyncedF2` | Puts the character in action 1, step 223 (variant 0), saves where it started and tells the other players |
| `Char_StartStepDFSyncedVariant1` | The same as Char_StartStepDFSyncedF2 with variant 1 |
| `resolve_resource_byte_id_table16` | Returns the model number at index `id` of the room data's table of 16, or 0 for an index above 15 |
| `Enemy_RunActionTableAndTell` | Sets the enemy's flags by its health, runs the function for its current action and tells the other players what changed |
| `Enemy_StepOrDieByHealth` | With no health left the enemy is made unhittable (its no-hit timer set to 255); otherwise it is hittable, runs its steps and, when its health runs out, goes to ... |
| `f2_func_005521B0` | Calls func_005521C0 |
| `Char_ShowAtActionStart` | Shows the character in the first step of its action |
| `Effect_FollowHeldItemMuzzleF2` | Per-frame task: copies the held item's position and matrix while the item has an object and the owner is still in action 2 at the step the task started in; ... |
| `Char_StartStepCFAndTell` | Puts the character in action 1, step 207, saves where it started and tells the other players |
| `EnemySet_HideAndMarkDead` | Hides the enemy, resets a byte and marks its enemy set dead |
| `Char_StartStepBEAndTell` | Puts the character in action 1, step 190, saves where it started and tells the other players |
| `Job_ClearViaTableEntryF2` | Ends the job: a table entry that only calls Job_Clear |
| `Job_SendOwnKind3ToStep7` | Sets the step of the first matching job of kind 3 to 7 |
| `Job_SendOwnKind4ToStep5F2` | Sets the step of the first matching job of kind 4 to 5 |
| `InteractionJob_BeginAtStep1` | Starts an interaction job at step 1 and gives the character reaction 5 |
| `route_matching_actor_event_record` | Ends the player's job in slot 3 when it is of kind 11, with its count set so that the player is not told |
| `Char_StepComputerRun` | A computer-run character's frame: at health 0 it goes down (action 4, dropping what it holds); then it takes its pending hit and runs its action, on its own ... |
| `Npc_WayRunTo` | Way 2: turns the character toward its point, then moves to it (step 6) until it is within 20 units |
| `Npc_WayBackAwayTo` | Way 7: turns the character's back to its point, then moves to it facing away (step 9) until it is within 20 units |
| `Npc_WayTurnToFacing` | Way 13: turns the character to the facing it is given, then stands and ends the way |
| `Npc_WayTurnThenRun` | Way 15: turns the character to the facing it is given, then moves on (step 6) while it turns toward its point |
| `Char_SetPushTo` | Gives the character a push to a point that lasts `frames` frames (at least 1), with no step or turn of its own yet |
| `Camera_ClearForcedCamera` | Clears the forced room camera's timer and override kind, and one more flag byte |
| `Plane_IsPointInFrontF2` | Tells whether point p is in front of the plane through q with normal n |
| `Zone_IsNearCamera` | Tells whether a position is nearer to the camera than the distance a table gives for the range (measured from 100 units above the point for ranges over 0); ... |
| `Camera_IsPointInRangeLongReach` | The same test as Zone_IsNearCamera with a longer reach for some characters: range 3 counts as 4 when `alive` is 0 |
| `Zone_ResetPool` | Clears the pool of 128 zones and lists each one as free |
| `f2_func_0059F8D0` | Only passes on to Char_StepStruckF2 |
| `Char_RemoveFromPlayA` | Takes a character out of play: hides it, sets its flags, empties its health and stops it; for a player it announces that it left the room, and this machine's ... |
| `Char_RemoveFromPlayB` | The same as Char_RemoveFromPlayA (the second of three identical copies) |
| `Char_RemoveFromPlayQuietly` | Takes a character with no health left out of play: hides it, flags it dead and, for a player, announces that it left the room |
| `Char_RemoveFromPlayC` | The same as Char_RemoveFromPlayA (the third of three identical copies) |
| `Effect_FindByKind` | Finds the first effect with the given kind in the list; NULL when there is none |
| `Characters_StepMoveAll` | Runs the collision step on the eight players' characters and every computer-run character, then puts the enemies onto the floor |
| `Actor_ClearContactsAndQueueShape` | Clears a character's hits for the frame and, unless it is still in its no-hit wait (255: never), lists it among the hit targets when it has a hit shape |
| `func_005B14E0` | Calls func_005B1210 with 1.0 |
| `Effect_SpawnWithCounter` | Spawns an effect by id with the given matrix, offset and counter |
| `Enemy_StepWithInterest10` | Updates the enemy's interest in the players (reach 10), then runs the function for its current step |
| `Char_StartAction3ByFlag` | Puts the character in action 3, step 7 when a flag is set and step 6 otherwise |
| `Enemy_StepWithInterest4` | Updates the enemy's interest in the players (reach 4), looks for a target in steps 3 to 6, shows the enemy in white at its type's scale on its first frame and ... |
| `Enemy_StartRandomAction1Step` | Saves the enemy's action and moves it to action 1 with a random step from 0 to 2, and tells the other players |
| `Effect_FreePartsAndSlotDF2` | Releases an effect's matrix records and returns its slot to the pool |
| `Effect_SpawnSurfaceEffectOnFloor` | Starts an effect at the floor height under a position when that floor is of kind 0x81; an optional vector becomes the effect's velocity |
| `Effect_SpawnSurfaceEffect` | Creates an effect of the given kind at an offset from its owner: the effect id comes from a table by kind, the matrix is the owner's and the flags are fixed |
| `Char_StartStep2EVariant2` | Puts the character in action 1, step 46, variant 2, and saves where it started |
| `Char_StartStep2EVariant3` | Puts the character in action 1, step 46, variant 3, and saves where it started |
| `Char_StartStep2EVariant4` | Puts the character in action 1, step 46, variant 4, and saves where it started |
| `Actor_EnterStepB8` | Puts the character in action 1, step 184, saves where it started and tells the other players |

### [npc_ways.c](npc_ways.c)

| Function | What it does |
|---|---|
| `Char_GetAimTarget` | The character o aims at, or NULL |
| `Char_LeanToAim` | Turns the character's gun elevation toward its aim target, within +-0x2000 |
| `Npc_WayRunTo` | Way 2: turns the character toward its point, then runs to it (step 6) until it is within 20 units |
| `run_step_0f_until_within_50` | Steps the actor toward its goal in substate 0xF until it is within 50 units, then holds |
| `run_step_10_until_within_50` | Steps the actor toward its goal in substate 0x10 until it is within 50 units, then holds |
| `Npc_WayUseZone` | Way 6: uses the zone the character stands in (Char_DoZoneAction), then runs its step until it is back in step 0 or in step 0x34 |
| `Npc_WayBackAwayTo` | Way 7: turns the character's back to its point, then backs away to it (step 9) until it is within 20 units |
| `Npc_WayStep48Or49` | Way 8: puts the character in action 1, step 0x48 or 0x49 (by a flag), then runs its after-step |
| `Npc_WayStartAiming` | Way 9: raises the gun (from action 1 to aiming, action 2) and runs the aim's after-step once |
| `Npc_WayAimAndFire` | Way 10: aims (action 2) if the character is not aiming yet, fires once (the shot the fire button would start), and ends the way when the shot is over |
| `Npc_WayLowerGun` | Way 11: lowers the gun (aiming, action 2, step 7) and runs it until the character is back in action 1 |
| `Npc_WayFireRepeatedly` | Ways 12 and 14: aims and fires at the target as many times as the count at 0x113C says, then lowers the gun (step 7); File 2 also keeps the gun turned toward ... |
| `Npc_WayTurnToFacing` | Way 13: turns the character to the facing it is given, then stands and ends the way |
| `Npc_WayTurnThenRun` | Way 15: turns the character to the facing it is given, then runs on (step 6) while it turns toward its point |

### [npcs_pushed_and_synced.c](npcs_pushed_and_synced.c)

| Function | What it does |
|---|---|
| `Npc_StepBeingPushed` | An NPC being pushed (0xD80 a frame for 0xD90 frames, ending at 0xD74): 2 while it lasts, 1 on its last frame, 0 when there's none (or it can't be pushed now, ... |
| `send_periodic_actions_to_others` | Every 30 (2-frame) ticks, in its kind's slot: the NPC's idle Npc_SendActionToOthers requests (3 in the slot 15 later; 5 when 0xBA0 has 0x80000, else 7 in ... |
| `Npc_ClassifyTargetYaw` | Where the direction ang lies from o's heading: 3 within w either side, 1 behind-left (from 0xA000), 2 right (below 0x6000), 0x15 straight behind |

### [owned_effects_and_particles_f1.c](owned_effects_and_particles_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateSpinParticle` | Moves a spinning particle: its rotation, its offset (turned by the spin angle) around the base position, the offset's speed and its acceleration; once its ... |
| `Effect_FreePartsAndSlotB` | Releases an effect's matrix records and returns its slot to the pool |
| `Effect_FreePartsAndSlotA` | Releases an effect's matrix records and returns its slot to the pool |
| `Effect_FreePartsAndSlotC` | Releases an effect's matrix records and returns its slot to the pool |
| `Effect_FreePartsAndSlotD` | Releases an effect's matrix records and returns its slot to the pool |
| `Effect_SpawnRandomColourParticle` | Starts a particle on a character: its colour is picked at random from a table by kind (flag 0x80 adds 5), its height is 5 above the character's, and its delay ... |
| `Effect_StartLocalFlight` | Starts a flying effect (kind 7) for an owner from a table by style, at the matrix's position and turned to face where the matrix faces; does nothing when the ... |
| `Effect_PlaceAtWeaponMuzzle` | Places an effect at its weapon's muzzle: the offset and matrix follow the weapon the holder has in hand |
| `Leechman_SpawnLeechEffects` | Puts the leeches on a leech man (kind 0x1B) in scenario 0x1C: the burst controller 0xB9 (Effect_RunOwnerParticleBursts) and 25 leech effects (27 for its def 8) ... |
| `Effect_RunOwnedBurst` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Effect_CreateOwnedByMode` | Creates an effect owned by a character, picked from a table by its mode and variant, at an offset and optional matrix |
| `Effect_SpawnThreeAtSpot` | Makes three effects at a spot: ids 60 and 61 at the spot turned by a yaw, and id 62 on the floor under a turned offset (it fades out); plays a sound when one ... |
| `Effect_RunOwnerParticleBursts` | Runs an effect's bursts of particles on its owner: one every 15 to 30 frames, and six or ten every frame, as the owner's flags ask; ends the effect when the ... |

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
| `tick_rising_pose_work` | Lifts a pose work for 3 seconds (or until it is hit) with a growing speed, then releases it |
| `Vec3_StepTowardIfClose` | When the target is within step + slack of the start, writes the step vector toward it (the unit direction times step) and returns 1; otherwise returns 0 |
| `tick_falling_pose_work` | Throws a pose work out turned by its own number of quarter turns and lets it fall with a growing speed until it reaches the floor, where it settles and is ... |
| `tick_upward_falling_pose_work` | The second falling pose work: like the first but thrown more upward (4 and 8), and it tells its owner at the start |

### [prompt_jobs_and_helpers.c](prompt_jobs_and_helpers.c)

| Function | What it does |
|---|---|
| `Identity_F32` | Returns its argument unchanged; keeps the compiler from folding the value away |
| `FlagTest` | Is event flag n set? (The word is read into a local first: that is the original's operand order.) |
| `Actor_AddRotatedVelocity` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Char_FindItemPlaceForUse` | The slot in o's inventory that goes with room item slot `slot` for a use of `kind` (1 or 0xC), 0xFF for none |
| `Job_PlayModelCurvesOnCountdowns` | Job: follows two countdowns (D_473160[0] and [1]), each with a flag (args[0], args[1], in player flag block 6), a room model (args[2], args[3]) and a curve ... |
| `Job_AskThenSetThreeFlags` | Job: a yes/no prompt (message args[0]) |
| `Job_AskAllInRoomThenSetFlags` | Job: a yes/no prompt (message args[2]) |
| `tick_selected_player_request8_message` | Job: a yes/no prompt (message args[4], the next one for character 6); yes sets event flag args[1] and plays sound 0x66 at our player |
| `Job_AskWithCameraThenText` | Job: a yes/no prompt (message args[4]) with room camera args[3] forced unless it is 0xFF; yes shows text args[2] |
| `Job_OfferClaimedChoice` | Job: claims timed slot 1 and, when the claim is ours, forces room camera 7 and asks message args[4] |
| `Job_OfferItem135Use` | Job: shows text args[1] and, when our player carries item 0x135, claims timed slot 2 and counts 60 frames down (twice as fast while the claim is pending) |
| `tick_message64_then_flag60` | Job: a yes/no prompt (message args[1]); yes sets event flag args[0] and shows text args[2] |
| `Job_RollRandomScenarioChoices` | Job: rolls this game's random choices |
| `tick_record_selected_transition_channel` | Job: asks for timed claim args[0] and waits for the answer; when it is ours, sets player flag args[1] |
| `Job_AskWithCameraThenFlag` | Job: a yes/no prompt (message args[4]) with room camera args[2] forced unless it is 0xFF; yes sets event flag args[1] |
| `Job_AskWithCameraThenFlagBusy` | As Job_AskWithCameraThenFlag, also marking our player as busy with the prompt (code 5) |
| `tick_prompt_with_flag64_completion` | As Job_AskWithCameraThenFlag, but an event flag that is set already counts as yes, and no sets the player flag instead of clearing it |
| `Job_StepRoom18VisitGate` | Tracks room 0x18 entries in gScriptCounters and claims slot 0 once the visit threshold is met to set flags |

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
| `initialize_128_room_shared_counter_rows` | Fills every room's 0x18 entries from the difficulty's table |
| `set_remapped_model_slot_style_word` | Sets the script variable that entry i of the script's variable map (its header word 0x8004) names |
| `Model_ClearSlotFlag` | Clears flag n and its value |

### [room_jobs_f1.c](room_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_SpawnShotAndEffectsFromTables` | Places the job's first pose shot and its four optional effects from fixed tables (0xFF: none), then ends the job |
| `Job_SlideTwoDoorSlots` | A job that slides two room models (door slots) in two moves each: it starts one child task per model, waits for each move to end (with a render-mask bit set ... |
| `Job_ReturnPlayerFromZone` | A job for six rooms: it takes the room's kind-1 zone, remembers the zone's facing, position and scale as the character's return spot (reaction 29); once the ... |

Drafts that do not match the game yet: `Job_AskThreeChoicesThenReply`.

### [room_model_lift.c](room_model_lift.c)

| Function | What it does |
|---|---|
| `Raised` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Task_LiftRoomModelWithSound` | Written this way so it rebuilds the original exactly; the game plays the same |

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
| `Switch_PlaceById` | func_00550220 for a below 0x10, func_005508A0 for the rest (from 0) |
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
| `update_saved_target_band` | Updates the turn error toward the saved target and whether it is in the near band (within 200) or the far band (within 500); tells whether the target is within ... |
| `spawn_job_effects` | Spawns the table effect for each of the job's five selected entries, then clears the job |
| `signal_category_nine_variant` | Sets one of four completion flags of the job's player by a random pick, then the common flag, and ends the job |
| `Job_StepPairVerticalCurve` | Spawns two vertical-curve slot tasks once flag 0x2000 in gWorldState.flagBanks[6][5] is set, waits 30 frames, and sets flag 0x83 |

### [scripted_motion_steps_d7_d8_f2.c](scripted_motion_steps_d7_d8_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepScriptedMotionD7` | Step 0xD7 of action 1: plays one scripted motion of the character (motion class 0x25), frozen in place without a shadow, and keeps the animation going |
| `Char_StepScriptedMotionD8` | Step 0xD8 of action 1: plays the next scripted motion of the character (motion class 0x25) and keeps the animation going |

### [shot_step_drop_below_floor.c](shot_step_drop_below_floor.c)

| Function | What it does |
|---|---|
| `Shot_StepDropBelowFloor` | Launches a shot's pose effect by its owner's action, steps its velocity, and frees it once it drops below floor |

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
| `Job_SpawnEffectListThenSound` | Spawns an effect at a table spot for each of the job's five numbers that is set (1 based), plays sound 165 and ends the job |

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
| `Task_ResetPool` | Clears the pool of 32 tasks and lists each one as free |
| `Task_Alloc` | Takes a cleared task from the free ones and links it in (at the front when `last` is 0, else at the back); NULL when none is free |
| `Task_Free` | Frees task t (takes it out of the list) |
| `create_callback_task` | Creates a task of kind 5 that runs a function each frame for its owner; NULL when no task is free |
| `Job_ClearLargeRecords` | Clears the four large records of the job system |
| `RoomSound_ClearData` | Clears the room's sound work area: its sound sources, ambient sounds and reverb |
| `RoomSound_Load` | Takes the room's sound sources, ambient sounds and reverb from the room data |
| `Plane_IsPointInFront` | Tells whether a point is in front of the plane through q with normal n |
| `RoomSound_FindAtPoint` | Gives the sound id for a point: that of the highest-ranked sound source whose box holds the point, else the room's own |
| `Zone_FindKind1ById` | Finds the zone of kind 1 with this id; NULL when there is none |
| `Shot_ResetPool` | Clears the pool of 64 shots and lists each one as free |
| `Enemy_HideAndSetResetCode` | Hides an enemy and stores the reset code for its type |
| `Job_RunAndCleanAll` | Runs every live job's saved step once and frees the finished ones (when the game is in state 4); otherwise the later players' jobs run once and the whole job ... |
| `Job_UnregisterDrawFunctions` | Removes the two drawing functions of the job system (the choice cursor and the timer digits) and clears their data |
| `Camera_ClearForcedCamera` | Clears the forced room camera's timer and the camera override kind |
| `Camera_ToggleOverride` | Camera override kind 1 goes to 0; any other kind, including 0, goes to 3 |
| `Camera_ForceRoomCamera` | Forces room camera n for a number of frames (v): marks it as in use and sets the camera override kind to 4 |
| `RoomCamera_ReleaseForced` | Ends the forced room camera: clears its override and in-use mark, then lets the game choose the room camera again |
| `RoomCamera_SetOverride` | Sets the room camera's override kind and clears the camera's step |
| `Zone_ResetPool` | Clears the pool of 128 zones and lists each one as free |
| `Room_ClearWork` | Resets the room data's model slots, their styles and sixteen records for a new room, and clears the forced camera |
| `SoundSlot_ResetPool` | Clears the pool of 64 sound slots and lists each one as free |
| `Sound_StartFromBank` | Starts sound id from one of three sound tables (0, 1 or 2) for an owner, in a free sound slot |

Drafts that do not match the game yet: `SoundSource_BoxContainsPoint`.

### [trigger_zones.c](trigger_zones.c)

| Function | What it does |
|---|---|
| `Zone_Free` | Takes a zone out of the active list and puts it back among the free ones; returns 0 if those are full |
| `Zone_IsNearCamera` | Tells whether a point (100 units up) is within a distance of the camera taken from a table by range; never while the hold byte is set |
| `Zone_Alloc` | Takes a cleared zone from the free ones and links it in (as the newest when `at` is 0, else as the oldest); NULL when none is free |
| `create_inactive_type85_proxy` | Makes a zone of kind 0x85 (starting off) for a kind-2 zone: the same box with its corners 60 units either side of the model's plane |
| `Zone_ResetKind5` | Resets the parameters of a zone of kind 5 and turns it off |
| `reproject_only_proxy_corners_one` | Moves corners 1 and 2 of a kind-6 zone with the matrix of its room model (taken from the model's frame) |
| `create_active_type80_proxy` | Makes a zone of kind 0x80 for an item slot: footprint c with the heights top and bottom, on from the start |
| `create_active_type81_proxy` | Makes a zone of kind 0x81 for a room object (its own area) |
| `create_active_type82_proxy` | Makes a zone of kind 0x82 for one side (0 or 1) of a room object |
| `create_active_type83_proxy` | Makes a zone of kind 0x83 for the top of a room object |
| `Zone_RunKindCallback` | Runs the function for a zone's kind (kinds from 0x80 up use a second table) |
| `set_missing_session_flag` | Sets flag n when it is not set yet: an event flag (which 0, told to the other players) or a bit of the first row of the player flags |
| `Zone_GetKind6Value` | Gives the value (2 or 6) of the first kind-6 zone with this id that has one of those values; -1 when there is none |
| `Zone_CreateKind86` | Makes a zone of kind 0x86 from a copy of a footprint and two heights; NULL when no zone is free |
| `Zone_PlaceActorAtSide` | @bug: called elsewhere with a pointer argument while taking u8 side here |
| `Zone_CheckLiftFloor` | Checks whether actor has reached the matching type-6 lift floor zone (upper 0 or 1) and returns 0..3 |

Drafts that do not match the game yet: `Zone_LoadRoomZones`, `create_type84_proxy`, `Zone_SetFlagOnEntry`, `Zone_ShowMessageOnEntry`.

### [variant_e_motion_chain_f1.c](variant_e_motion_chain_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_variant_e_stand_sequence` | A variant E actor's chain of three motions (0x11, 0x14, 0x17): each one starts the next when its animation ends, and the last one changes the actor's action to ... |
| `apply_variant_e_deltas` | Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder unless its first state byte is 2), moves the ... |
| `probe_variant_e_forward` | Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus yawOffset, against the room; when it hits, ... |

### [wait_for_player_then_link_sequence_f1.c](wait_for_player_then_link_sequence_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `wait_for_player_action_d7_d8_then_link` | Waits until a player enters step 0xD7 or 0xD8 and takes hold of them (action 2 step 0); without one, event flag 0x8000000 starts action 2 step 1 |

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
| `Job_GiveEventToPlayer` | A job that decides which player an event belongs to and sets the event and player flags for that player; then, if another player is still in the game in room ... |

### [zone_proxy_and_fixed_pose.c](zone_proxy_and_fixed_pose.c)

| Function | What it does |
|---|---|
| `dispatch_first_proxy_outside_polygon` | Finds the first live zone of kind 0x83 and the given sub-kind and, if the point is outside its outline, notes who set it off and runs its function; the search ... |
| `find_fixed_interaction_pose` | Looks up the last kind 1 zone with the given id |

Made by `tools/signs.py`.
