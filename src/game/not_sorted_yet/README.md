# Not sorted yet

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **not sorted yet**

**This folder:** Code whose place nobody has worked out yet.

## How it works

- **In the game:** gameplay code from GAME.BIN whose proper folder nobody has worked out yet: room lights, grabs and break-free steps, sliding room objects, shots, door zones, collision tests and how computer-run characters move.
- **How to help:** when a file's subject is clear, move it to its folder and run `python3 -I tools/signs.py`. [HELP_WANTED.md](../../../docs/HELP_WANTED.md) says how to take a piece.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actor_bursts_and_glints.c](actor_bursts_and_glints.c)

| Function | What it does |
|---|---|
| `create_periodic_effect_task` | Starts the task that makes a zone's repeating sparkle (Zone_RunPeriodicEffect) at the zone's point |
| `Zone_RunPeriodicEffect` | A task, run every frame, that makes a sparkle at a zone's point again and again (Effect_SpawnGlint), waiting the frames the last sparkle asked for plus 4 ... |
| `Effect_SpawnGlint` | Starts one of the three sparkle pictures (effects 0x24, 0x25 and 0x26, picked at random) at pos and sets the caller's wait for the next one |
| `Effect_Spawn41AtActor` | Starts effect 0x41 under bone 10 of an actor (one of its model's movable parts), at the actor's own height (Effect_Spawn41AtBone) |
| `Effect_SpawnBurst72To75` | Bursts effects from a bone of an enemy (for a zombie, thing kind 1: bone 14 or 20 by its body form; other enemies bone 2): effects 0x72 and 0x73 on the bone, ... |
| `Effect_NewFollowing1A` | Starts effect 0x12 (an effect of kind 0x1A, not drawn itself) that begins at an actor's position and turn and follows it, leaving a trail behind it ... |

### [actor_linked_effects_f2.c](actor_linked_effects_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_SpawnScaled` | Starts an effect (Effect_SpawnWithDelay, life frames late, frames at 30 a second) and, unless scale is 1 (full size), gives it that size |
| `Effect_SpawnAtFloorBelow` | Starts effect 7 just above the floor (3 game units) below a point; it stays 90 frames (3 seconds at 30 a second), then fades |
| `Effect_StartBelowActor` | Starts effect 0x5F 424 game units below an actor and clears flag 0x10000 of the effect's first part (a drawing setting of that part; what it does is not named ... |
| `Effect_LinkRandomPairToActor` | Starts effect 0x24 or 0x25 (two of the three sparkle pictures Effect_SpawnGlint also uses), picked at random, at the other actor's position, and ties it to ... |
| `Effect_LinkTurnedToActor` | Starts effect 0x8B at one actor's position, turned to the other actor's heading, and ties it to both |

### [actor_model_works_and_particles.c](actor_model_works_and_particles.c)

| Function | What it does |
|---|---|
| `Identity_S32` | Gives back v unchanged |
| `spawn_effect_b9_burst` | Starts three to six small particles (effect 0xB9) at a point on an enemy: each waits 0 to 7 frames (30 a second) before it shows, sits 5 game units above the ... |
| `spawn_linked_effects_72_73_74` | Starts three effects 5 game units above an actor: 0x74, lying flat (a quarter turn, 0x4000 of 0x10000) along its heading and following it ... |
| `create_three_model_works` | Starts the three effects that tint an actor's model (0x70, 0x6E and 0x6F), and sets the model to its start colour (two fixed numbers kept in the program's ... |
| `Effect_StartColourParticle` | Step 0 of the coloured particle that Effect_SpawnRandomColourParticle starts (the first entry of that particle's list of steps, jtbl_006D4F10): it shortens the ... |
| `integrate_local_effect_motion` | Step 1 of the coloured particle (the second entry of its list of steps, jtbl_006D4F10), run every frame: it moves the particle away from its start point by its ... |
| `init_model_bound_effect` | Step 0 of a model-tint effect (the first entry of its list of steps, D_006D5680): it shows the effect on the bone it follows with a copy of that bone's ... |
| `Effect_UpdateModelWork` | Step 1 of the three model-tint effects create_three_model_works starts (the second entry of D_006D5680), run every frame |

### [actor_shots.c](actor_shots.c)

| Function | What it does |
|---|---|
| `Shot_CreateFromItem` | Makes a shot (type 9, run by Shot_Update every frame) for an owner at a position, with the position and turn it moves by and no end to its life: entry item of ... |
| `create_shot` | Makes a shot (type 9, run by Shot_Update every frame) of the given kind for an owner, from an optional position and position-and-turn, living life frames (30 a ... |

### [alpha_hunter_take_hit.c](alpha_hunter_take_hit.c)

| Function | What it does |
|---|---|
| `AlphaHunter_TakeHit` | Answers a hit on the alpha hunter |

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
| `Char_BounceHeadingOffWall` | Bounces a character's heading off a wall, like a ball off a cushion |

### [camera_view_and_small_jobs.c](camera_view_and_small_jobs.c)

| Function | What it does |
|---|---|
| `Hive_SetRoomFlag` | In The Hive (SCENARIO_THE_HIVE), room 33 (0x21) only: sets the story flag that goes with queen leech number i (0 or 1; kind 19, 0x13, is the queen leech's ... |
| `release_room_gated_effect_resources` | An effect's last step: lets go of its parts (the pieces it is drawn from; Effect_ReleaseParts) and gives its place in the effect pool (the game's fixed store ... |
| `Job_StartKind6AAndFree` | A room job that gives the first active computer-run person with person number 106 (0x6A) its command 1 (Npc_QueueCommandSelector), then ends |
| `draw_choice_cursor` | Draws the cursor box of a two-way choice on the screen: when the first of the job draw hooks (the "draw me" mark a job sets; gJobHooks[0]) is set, the left box ... |
| `Camera_StopAndCancelInteraction` | Stops room camera n when it is the one in use: the time it was set to stay on screen (gForcedCameraTime) goes to 0 and it is marked free, so the normal room ... |
| `Camera_FovFromZoom` | Answers the camera's full angle of view for zoom x (0 counts as 1): how wide the picture is, as an angle, like the angle between the lines from your eye to the ... |
| `Effect_SpawnTurned5CAndBurst` | Starts effect 0x5C at pos, turned to yaw (0x10000 a full turn), and a burst of five effects 0x19 the same way |
| `Eff_SpawnTurned5cPairs` | Starts effect 0x5C at pos, turned to yaw (0x10000 a full turn) and at half size, and three pairs of effects 0x3C and 0x3D at three fixed points around it (kept ... |

### [char_blend_two_motions.c](char_blend_two_motions.c)

| Function | What it does |
|---|---|
| `Char_BlendTwoMotions` | Plays two motions on a character at once, mixed |
| `Enemy_DripBlood` | File 1's copy: counts down a timer (one byte that can go below 0, one a frame) on an enemy and, when it passes 0, starts a drip of blood (effect 0x69) on one ... |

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
| `Char_ChooseNoActionInStepD9` | A step check that never starts a new action: it always answers 0, so nothing (a button press, say) can break the character out of this step |
| `Char_ChooseNoActionInStepDA` | A step check that never starts a new action: it always answers 0, so nothing can break the character out of this step |
| `Char_EndSlot7Job` | Finishes the character's pose job: each player has a list of jobs (small tasks the game runs each frame, gJobs), and place 7 of it holds a pose job (kind 1) ... |
| `Char_KillAndDropItems` | Kills a character at once: on its first frame it sets health to 0, sets two status marks (0x210000 and 0x40; not named yet), drops everything it holds, starts ... |
| `Char_ForwardSetModel` | Runs the step of a character that is hit (Char_StepStruckF2) and nothing else; the second number is passed but never read |
| `func_005A39E0` | Runs Char_PlaceOnHoldingEnemy (not turned into C yet; what it does is not worked out) for a character in two steps only: step 0xBA (186) of action 1, which ... |
| `Char_CancelHitReactionOnEasy` | Softens a hit the character is about to answer: when it carries the charm, or when the difficulty is Easy and the online option bit 8 of gGame.unkC6 (one of ... |
| `advance_four_tracks_then_blend` | Moves a character's four motion tracks (each is one motion's places and turns for every moving part over time) on by one frame at the given speed, mixes them ... |
| `Char_ClassifyFloorSlope` | Tells which way the slope ahead of the character runs against its heading: 0xFF when there is no sloping floor (floor kind 1, Char_IsFloorKind1Ahead) ahead; ... |
| `Char_TakeStepMove` | Limits a walking or running character's forward step (its "move" number, in game units a frame) to 10 game units |
| `Char_ShowHeldItem` | A task that shows the item a character is putting in its hand: it finds the item's hand model (the item it combines with by combination kind 12, 0xC), waits 3 ... |
| `Char_RunActionOneChecks` | Runs the step check of the character's action 1 step (gActionOneStepChecks, by step number; see Char_ChooseNoActionInStepD9) every frame, unless bit 4 of its ... |
| `Char_IsAvailableToEnemy` | Tells an enemy whether a character can still be picked as its target: 0 when the character has status mark 0x400 or 8 (two states not named yet), is out of the ... |

### [char_start_through_door.c](char_start_through_door.c)

| Function | What it does |
|---|---|
| `Char_StartThroughDoor` | Starts character `a` walking through the door whose switch is `doorId`: picks its motion and the offset it starts from by the door's state and shape, and ... |

### [char_walk_to_spot_steps.c](char_walk_to_spot_steps.c)

| Function | What it does |
|---|---|
| `Char_WalkToSpotThenPlayLongMotion` | Normal action, steps 19 and 71 (0x13 and 0x47): the character walks to its spot and plays one long animation there (a scripted move; which scenes use these two ... |
| `Char_WalkToSpotPlayLongMotionNoShadow` | Normal action, steps 20 and 59 (0x14 and 0x3B): as steps 19 and 71 (the function above), but the character casts no shadow, holds its hit timer all through, ... |
| `Char_FallDownLieAndGetUp` | A character falls down, lies there, and gets up |
| `Char_ClimbToDoorLevelThenPlayAction` | Normal action, steps 53, 94 and 99 (0x35, 0x5E and 0x63): the character climbs up or down to the level of a door spot, then plays the step's animation |
| `Char_WalkToSpotThenPlayThreeMotions` | Normal action, step 18 (0x12): the character walks to its spot and plays three animations in a row |

### [character_common_work.c](character_common_work.c)

| Function | What it does |
|---|---|
| `Char_StepCollSphere` | Keeps a copy of last frame's collision sphere (its centre and size), and, while a change of sphere is under way, moves the sphere one step toward the new one ... |
| `Actor_QueueTagged` | Puts a player or computer-run person on this frame's hit list (the list of who an attack can hit this frame; register_hit_entry, group 1, the people): a ... |
| `Char_RotatedDisplacement` | Moves a character by its speed for this frame (game units a frame, given along its own forward, sideways and up lines): turned by its angles, scaled by its ... |
| `Char_UpdateMatrix` | Builds a character's matrix (where its model stands and how it is turned in the room) from its angles and position, and its facing direction (one step forward ... |
| `Char_UpdateHeldItem` | Uses the item in hand |
| `Char_IsInFrontOf` | Answers 1 or 0 by one of two tests, picked by how: how 0, "does p face the same way as o", within a quarter turn (0x4000; 0x10000 a full turn) of o's heading; ... |
| `Player_PutAwayHandItem` | For our own player only: notes that the item in hand was used: it records it as the item in use (useItem, with the player's number kept beside it) and sets the ... |
| `Char_PickAimTarget` | Picks what a character aims at: the nearest enemy within its weapon's range (the weapon's range number in the weapon table gWeapons, times 100 game units) |

### [character_contacts_update.c](character_contacts_update.c)

| Function | What it does |
|---|---|
| `Characters_StepMoveAll` | Moves all 8 player places (gPlayers has 8 places) and then every computer-run person along the floor for this frame (Char_StepMove) |
| `update_active_player_contacts` | For each of the 8 player slots in use: clears what it touched last frame, puts its body shape on the list for the hit tests, and moves its contact spheres (the ... |
| `Npcs_UpdateContacts` | The same for every NPC: clears what it touched, lists its body shape and moves its contact spheres |
| `Enemies_UpdateContacts` | The same for every enemy; an enemy whose enemy flag 2 is set (one of the yes/no marks in its enemy record; what it stands for is not named yet) moves its ... |

### [character_steps_and_update_lists.c](character_steps_and_update_lists.c)

| Function | What it does |
|---|---|
| `func_005437C0` | Runs every task for this frame: calls the update of each one on the task list (gTaskFirst) |
| `run_four_active_large_callbacks` | Runs the update of each of the job system's four large records that is in use (D_003939E0: four records of 496 bytes each, cleared when a room is left; which ... |
| `actor_phase_sequence_motion02fc` | Step 215 (0xD7) of action 1, the normal actions: plays one scripted motion (the first of two named in the program's data, D_006D54B0) and stays in it, with its ... |
| `actor_phase_sequence_motion02fd` | Step 216 (0xD8) of action 1: the same with the second scripted motion (D_006D54B8) |
| `func_00551FF0` | Runs every shot for this frame: calls the update of each one on the shot list (gShotFirst) |
| `Char_StepAimCheck` | Breaks off the character's item action while it holds an item ready: when a room zone takes over (for a player, Char_CheckZonesAndIdle); when the confirm ... |
| `Npc_BreakOffAction4` | The same as Char_StepAimCheck, but the button that must stay held is button bit 4 (CTRL_LEFT in the button list, marked unsure) in place of bit 8 |
| `Mat_GetHeading` | The heading (0x10000 a turn) a turned thing points along, seen from above: m (a matrix, the 16 numbers that hold a thing's position and turn) is applied to ... |
| `initialize_sliding_wait_phase` | The first step of a sliding model (a room model that slides back and forth, SlidingModel_Update): it moves on to step 1 with its speeds and its timer cleared |
| `Actor_HasItem` | Whether o holds item id (Char_FindItemSlot finds a slot) |
| `MotionEvents_Set4` | Plays the footsteps, sounds and effects of some of a character's motions on its second animation layer as their listed frames pass (motions 0x65 to 0x68, ... |
| `tick_item_action_nine_task` | Task of a character using or handing over an item in the "use item" pose (step 36, 0x24, of action 1): puts the item above its holder ... |
| `Render_ClearUpperMaskBit` | Clears bit 28 + n of the room grid's mask word (D_003938E8; one bit for each moving room part n) |
| `Render_SetUpperMaskBit` | Sets bit 28 + n of the room grid's mask word (D_003938E8; one bit for each moving room part n) |

### [code_entry_digits_f1.c](code_entry_digits_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CodeEntry_EditDigitsAndRedrawLine` | One frame of entering the code: any arrow press plays the click (sound 0xB); up and down change the digit under the cursor (0 to `max`, wrapping round), left ... |

### [code_entry_menus_f1.c](code_entry_menus_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `FlagTest` | Is flag n set? The flags are kept 32 to a word: word n / 32, bit n % 32 |
| `tick_four_decimal_digit_code_menu` | The menu of a four digit number: confirm, edit, compare with the right code; the right code sets the story flag |
| `tick_four_alphanumeric_code_menu` | The menu of a four character code (letters and digits): each of three codes sets its own story flag (the job's first three numbers, args[0] to args[2]); the ... |

### [collapse_and_room_sound_steps_f2.c](collapse_and_room_sound_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StartCollapseA` | A character step for a character whose health has run out: on its first frame it sets health to 0, sets two status marks (0x40 and 0x100, together 0x140; not ... |
| `Char_StartCollapseB` | A character step for a character whose health has run out: the same steps as Char_StartCollapseA (health to 0, status marks 0x140, the "dying" motion kind 0xA0 ... |
| `Task_StartRoomSoundA` | A room task of End of the Road (the fourth entry of its scenario task table, D_0074ECF0): in room 6 it starts the room's sound tasks (Sound_StartEffectTasks, ... |
| `Task_StartRoomSoundB` | A room task of Desperate Times (the fourth entry of its scenario task table, D_0074FDC0): in room 14 (0xE) it starts the room's sound tasks ... |
| `Enemy_RunFrameUnhittable` | The every-frame update of two enemy types (entries 12 and 27 of the enemy update table D_006D7110, one entry per enemy type: type 27 is the Leech Man in the ... |
| `Job_ResetAndAskOtherToWait` | A job step (the first entry, kind 0, of the job table D_00750FA0): it turns the job into kind 3 at its first step and puts the other character in reaction 5 ... |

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
| `Stride_MulF` | Multiplies two numbers, for Char_GetStrideFrame |
| `Char_GetStrideFrame` | The frame a switch to motion (0x2003, 0x2005, 0x2010, 0x2013) starts on, keeping the stride's phase from the current one; else Char_MapFrameToMotion's |
| `Task_HideTakenItem` | Each frame, keeps the item in the owner's hand hidden until the time is up or the owner stops taking it (motion 23), then shows it again and ends the task |
| `Char_MoveCollSphere` | Moves a character's collision sphere with it, from where it was to where it is now, and pushes the character out of any wall it meets |
| `register_hit_entry` | Adds a request (a, b) for a character to the queue of 32 that the game empties each frame |
| `Zone_Trigger` | Sets off the trigger zone that somebody has stepped into |
| `Zone_Contains` | Whether p stands in zone z: inside its outline (Polygon_ContainsPointInt) and between its bottom and up to 200 below its top |
| `Item_SpawnSlotEffects` | Sets up the parts of a room item by its id (four ids have their own part numbers) |
| `Char_StepAlwaysZero` | Always answers no (the entry of a step table that has nothing to do) |
| `Char_TryZoneOrIdleAction` | Tells whether a player's character started a zone action or an idle action |
| `Task_StepColorFade` | Steps a keyframed RGB color fade into D_00470924 across 4-short entries in D_0023A908[bank] |
| `Eff_StepBonePeriodicD0` | Emits periodic bone-15 effects while the owner stays in action 1/0x24 or 1/0x40 on clip 0xD0 |
| `Eff_SpawnJitterBurst7B` | Spawns a jittered burst of 0x7B child effects around pos with either random or offset delays |
| `Coll_FindNearestTriHit` | Finds the nearest two-sided triangle hit along from..to in list, writing hit, normal, and kind |
| `Char_StepDirectionalPose` | Evaluates all four directional pose track combinations and blends primary and secondary nodes |

### [collision_proxies_f2.c](collision_proxies_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CollisionProxy_LoadRoomRecords` | Makes the room's zones from its zone data when the room loads |
| `CollisionProxy_ClearTouch` | Switches the touched zone off (clears its "on" mark), so it does not act again until something switches it back on |
| `Zone_StepShutterHitF2` | What a player does at a shutter or a lock zone they touch (entry 13 of the touch table D_006D6D00): at a shutter (kind 2) the player starts door action 42 ... |
| `CollisionProxy_StartJobOnTouch` | When a player this machine controls touches the zone (entry 6 of the touch table D_006D6D40), it starts a job (a small task the game runs each frame) of kind 9 ... |

### [contact_effect_spawners.c](contact_effect_spawners.c)

| Function | What it does |
|---|---|
| `Effect_SpawnTableHitWithSound` | Shows the effect for one kind of contact and plays its sound |

### [contact_sweep_segment_f1.c](contact_sweep_segment_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Contact_SweepSegment` | Tests one hit line of an attack (the line a swing or blow reaches along) against the room and the characters, ends it at the first thing it hits and records ... |

### [contact_sweep_segment_f2.c](contact_sweep_segment_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Contact_SweepSegment` | Sweeps a segment tied to an owner against the room and the characters, ends it at the first hit and records the contact |

### [contact_sweep_tracked_point.c](contact_sweep_tracked_point.c)

| Function | What it does |
|---|---|
| `Identity_S32` | Gives back v unchanged |
| `Identity_F32` | Gives back v unchanged, for the same reason as Identity_S32 above (see Contact_SweepTrackedPoint's note) |
| `Contact_SweepTrackedPoint` | Moves one hit point of an attack (a ball on the actor's body, or on one of its bones) from where it was last frame to where it is now, and tests that path: ... |
| `Contact_SweepSegmentWithMargin` | Tests one hit line of an attack (a line of len game units from a point on the actor's body or a bone) against the room grid, the room's triangles and then the ... |
| `Contact_SweepCone` | As Contact_SweepSegmentWithMargin for a cone: the room shortens it (and narrows it by as much) before the characters inside the cone are tested |

### [effect_and_shot_tasks_f1.c](effect_and_shot_tasks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Pose_FallForward` | Per-frame task of a falling pose effect: the first step starts the fall (speed -2, the floor height under it); the second moves it forward by 1.5 times its ... |
| `Crowd_DebugMoveFigure` | A debug tool the makers left in, for the crowd: outside an online game, the held pad bits 4/8 and 1/2 move the chosen figure 10 game units along x and z, a ... |
| `Effect_SpawnAtTargetBone` | Starts effect 100 on the effect's target at a fixed offset turned by the target's yaw and carried by one of its bones (bone 14, or bone 21 when the target's ... |
| `Effect_StartSplashOnFloorHit` | Plays the effect's start sound once, then casts a segment 30 units down from the given position; on the first hit it marks the effect and starts the splash ... |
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
| `func_00553FE0` | Drops a shot straight down 51 game units a frame, starting below its owner (Effect_StartBelowActor also starts effect 0x5F there on its first frame) |
| `func_005540D0` | Plays sound 54 (0x36) of bank 2 at its place each time its trigger byte is set (by the code that touches it; that code is not traced yet), at most once every ... |
| `func_005541A0` | Plays sound 136 or 137 (0x88 or 0x89) of bank 2, picked at random, at its place each time its trigger byte is set (by code not traced yet), and ends when its ... |
| `Task_SoundWhenEffectDrops` | A room sound task that follows an effect (found by its kind): each time the effect's height falls through the watched level, it plays one of two sounds of bank ... |
| `Task_SoundAtEffectStage` | A room sound task that follows an effect (found by its kind): every frame the effect's stage counter (a number in the effect's record that says how far through ... |
| `Effect_Spawn41AtBone` | Starts effect 0x41 under a bone of an actor: at the bone's place across the floor, at the actor's own height, scaled by scale unless that is 1 (full size) |
| `spawn_surface_effect89` | Starts effect 0x89 on the water below a point: it looks down from 300 game units above the point for a floor of kind 0x81 (water) and, only if it finds water, ... |
| `Effect_SpawnTintedAtSurface` | Starts a tinted effect 0x1E on the water below a point, when the character stands no higher than the water: it looks down from 200 game units above the point ... |
| `Effect_StartScaledAndTinted` | Starts an effect as Effect_SpawnWithDelay does, then scales it when scale is not 1 (full size), and tints it when a tint is given |
| `Effect_SpawnWithDelay` | Starts effect id at an offset from a place-and-turn (a matrix: the 16 numbers that hold a position and a turn; no offset when ofs is NULL, none) |
| `Effect_StartPairAtPoint` | Starts effect 0x6D at a point and, with it, effect 0x75 (an effect of kind 0x35, moved each frame by Effect_UpdateFragmentShower), which waits a random 0 to 9 ... |
| `Effect_StartThreeAroundPoint` | Starts three effects at a point: 0x87 30 game units above it and two of 0x92 at it, the second held back for 3 frames (0.1 seconds at 30 a second) |

### [effect_starters_and_model_slot_raise_f2.c](effect_starters_and_model_slot_raise_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Raised` | Adds rise to height |
| `Char_StepScriptedMotionD9` | Plays one scripted motion of a character once (the motion named in the program's data at D_007173A0, blended in over 10 frames), with its motion kind set to 37 ... |
| `Char_PlayShortMotionThenStandF2` | Plays a short motion of a character (the one named in the program's data at D_0023A7D0) with no blend, and starts a count of half a second on the character (15 ... |
| `Char_WalkToDoorSpotThenPlayMotionF2` | Walks a character to its standing spot in front of a door (Char_StepToDoorSpot), then plays a short motion there (the one named in the program's data at ... |
| `Effect_StartTurnedDelayed` | Starts effect 0x62 at a point, turned a random way about the up-down line, after life frames (30 a second), and scales it unless scale is 1 (full size) |
| `Effect_SpawnFromRequest` | Starts the effects a request names at its point: kind 0 the group of effects that Door_SpawnSplinters (not turned into C yet) starts, for life frames; kind 1 ... |
| `Effect_StartNearMatrixTowardCamera` | Starts effect 0x62 at a random point near a matrix's place (42 to 57 game units across, 109 to 140 up, turned with it), moved 30 game units toward the camera ... |
| `Effect_StartThreeGroundEffects` | Starts three effects 1 game unit above the floor below a point near a character (0x28 with a random spin, 0x29 and 0x2A), all lying flat on the floor (turned a ... |
| `ModelSlot_RaiseAlongCurve` | A task that lifts one of the room's models (a model slot) along a curve (D_0024A5F0 in the program's data: a list of keys, each a height in game units at a ... |

### [effects_npc_walk_and_room_cells_f2.c](effects_npc_walk_and_room_cells_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_U32` | Gives back v unchanged |
| `Identity_S32` | Gives back v unchanged |
| `Effect_StartSplashOnFloorHit` | Part of an effect that falls (Effect_StepSplashPieces calls it each frame): on its first frame it plays its start sound once (the sound number the effect keeps ... |
| `Effect_UpdateSpinParticle` | Moves a spinning particle one frame: it turns, its offset from its base point turns with the spin angle, moves by its speed and speeds up |
| `update_camera_adjusted_effect` | The every-frame update of an effect whose parts lean toward the camera: on its first frame it shows at its offset; each frame it places its parts (the pieces ... |
| `Enemy_RaiseEventFlagWhenTimeUp` | An enemy step (the fourth entry of a File 2 enemy's step table, D_007173F0; which enemy is not worked out yet) run every frame: nothing can hit the enemy, and ... |
| `Enemy_ResetKindBAndEDelays` | Gives every enemy of type 11 or 14 (0xB or 0xE; neither is named in the type list yet) in the room's pool (50 places) a delay of one second (60 divided by ... |
| `Pose_LaunchArc` | A thing thrown in an arc at a target point (a shot step: Shot_Update runs it each frame; the point is kept in the game's memory at D_00476E08, and who sets it ... |
| `func_005542A0` | A shot step (Shot_Update runs it each frame) that waits: after its wait (frames, 30 a second) it ends as soon as its world flag (flag number index of the world ... |
| `Enemy_IsTypeAllowed` | Whether enemy type id may appear in this scenario: one yes/no mark per enemy type in a table kept in the program's data (D_00718200) |
| `DoorZone_TouchPrompt` | Runs when a character touches a door's zone (entry 4 of the touch table D_006D6D40) |
| `Model_AdjustRootY` | Keeps tall poses on the floor: when a character's head bone is higher above their feet than a limit (a fixed number kept in the program's data, D_00239E8C), it ... |
| `Room_ClearUnusedScratch` | Clears 12 bytes of its own that nothing reads, so it changes nothing in the game |
| `Room_FillCellsByDifficulty` | Fills a 128-by-32 table of the room work area (D_00470090.cell: 4,096 small numbers, one per "cell"; what the cells stand for in the game is not worked out ... |
| `Contact_SweepTrackedPoint` | Moves one hit point of an attack (a ball on the actor's body, or on one of its bones) from where it was last frame to where it is now, and tests that path: ... |
| `Effect_SpawnSurfaceEffectAtBone` | Starts surface effect kind on the floor under bone number node of a character's model: mode 0 only on a water floor (floor kind 0x81), mode 1 on any floor |

### [effects_pools_and_room_camera.c](effects_pools_and_room_camera.c)

| Function | What it does |
|---|---|
| `Room_StartEffectSet` | Starts the moving room effects of one of two rooms in the scenario "Outbreak": mode 0 is room 23 (eight scrolling effects), mode 1 is room 20 (seven effects ... |
| `Effects_EndFlaggedEffects` | Ends every room effect that carries the end mark (its flag bit 0x20000): it puts each one in step 2, its last step, which takes it away |
| `Effect_WaitThenShow` | Each frame of a room effect that starts after a delay: counts its wait down by one (frames, 30 a second), then shows it and runs its first moving step (step 2) |
| `Char_StartStepD9` | Reaction 0x17 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step 0xD9, where it gets up after a grab ends ... |
| `Char_StartStepDASynced` | Reaction 0x23 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step 0xDA, where it walks to a spot and slides into ... |
| `Char_StartStepDB` | Reaction 0xB (Char_StartReaction runs it; placing a character at a zone of kind 6 queues it): puts the character into action 1, step 0xDB, where it plays a ... |
| `Char_StartStepDCSynced` | Reaction 0x16 (Char_StartReaction runs it; Below Freezing Point's stand-the-player job queues it): puts the character into action 1, step 0xDC, where it walks ... |
| `Char_StartStepDFSynced` | Reaction 0x19 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step 0xDF, where it walks to a spot, holds an ... |
| `Char_PlayShortMotionThenStand` | Action 1, step 0xDB, every frame (reaction 0xB starts it): the character plays one short animation from the game's data (D_0023A7D0; which move it shows is not ... |
| `Char_WalkToDoorSpotThenPlayMotion` | Action 1, step 0xDC, every frame (reaction 0x16 starts it; in File 1's step table the slot still carries the address name func_0054F1C0): walks the character ... |
| `Char_WalkToSpotThenHoldMotionWithFlag` | Action 1, step 0xDF, every frame (reaction 0x19 starts it): the character walks to its stand spot (unless it is already within 40 game units of it), slides the ... |
| `Room_ModelOfTableEntry` | Answers which of the room's 3D models (a door, a shelf, a part of the scenery) sits in place `id` of the room's list of 16 parts that scripts can show, hide or ... |
| `Shot_Alloc` | Takes a free shot from the game's fixed store of shots (the pool), clears it, notes its place in the store, and puts it in the line-up of live shots: at the ... |
| `Shot_HideAndFree` | Ends a shot or effect: clears its first byte (its in-use mark) and its second (its drawn mark), then gives it back to the free shots (Shot_Free) |
| `Shot_ShowOnFirstFrame` | For shots of kinds 0 and 3 to 5, every frame (Shot_Update runs it): on the shot's first frame it turns on its drawn mark, so it shows from then on; later ... |
| `JointEffect_Update` | Each frame of an effect stuck to a joint of a character's model (Effect_InitOwnerEffect makes it): first starts its fade-out when its owner is gone, dead or no ... |
| `JointEffect_UpdateParts` | Step 2 of the joint-effect step table (D_006D5680): updates the parts of an effect on a joint and, once they have played through, moves it to step 3, which ... |
| `Char_ItemStep8ZoneCheck` | The check for step 8 of action 2 (holding an item ready), asked every frame of that step by Char_RunItemActionStep: answers 1 when the player's character has ... |
| `Char_ItemStep12ZoneCheck` | The same check as Char_ItemStep8ZoneCheck, for step 12 of action 2 (another way of holding an item ready); asked every frame of that step by ... |
| `Char_FindItemPlaceByCount` | Finds which of a character's four item places holds a given item with the smallest count (mode 0) or the largest (mode 1), leaving out counts of 0; answers ... |
| `Job_IsOtherPlayerInStepC5OrC8` | Answers 1 when another active player is caught and struggling (action 1, step 0xC5 or the harder catch 0xC8), else 0; always 0 for a job whose first setting is ... |
| `PoseJob_Run` | Each frame of a pose job (a job that holds a character in a pose): when the game holds the player's controls (File 1: Player_IsBusy; File 2: func_0058EBD0) it ... |
| `PoseJob_Start` | Step 0 of a pose job: moves on to step 1 (set up four poses), with step 3 (resume or cancel) as the step to come back to, clears its two counts and queues ... |
| `Job_FadeRoomModelsByEvent` | A job that starts a fading room effect for an event scene and ends at once |
| `SlidingModel_Update` | Action 2 of the sliding model (a big room part, run as an enemy, that slides back and forth along a track), every frame: runs the phase it is in (its act[1], ... |
| `SlidingModel_FinishCycle` | Action 3 of the sliding model, at the end of one run: clears event flag 0x60 when it is set (what else reads that flag is not known yet), plays bank-2 sound ... |
| `EnemySet_SendEvent49` | In an online game, tells the other players' machines that one enemy set's timer has run out (Enemy_UpdateAll counts each set's timer down once every five ... |
| `Job_EndKind20` | Job kind 20 of Below Freezing Point's job table (D_006D65A0): it only ends the job (Job_Clear) |
| `Job_SendKind3ToStep7` | Moves this console's player's door job (job kind 3) on to its step 7 |
| `Job_SendOwnKind4ToStep5` | Moves this console's player's job of kind 4 on to its step 5 (which job that is is not known yet) |
| `Job_EndRegistered` | A job that only ends itself (Job_Clear) |
| `Char_StartPush` | Starts gliding a character to a point over `frames` frames (at least 1; 30 a second); the step and turn for each frame start at none and the moving code works ... |
| `Camera_AskForKind5View` | Asks for the room camera's height-curve view (special view 5), which starts on the next frame: after `a` frames (the wait), the camera's height follows curve ... |
| `RoomCamera_ClearOverrides` | When an event scene loads (Msg_LoadResources): forgets the two event camera records RoomCamera_RememberRecord keeps, ends the forced camera's time and turns ... |
| `RoomCamera_RememberRecord` | Keeps an event scene's camera record (the data of one camera move in the scene) in one of two places, chosen by the record's second byte: 0 the first place, ... |
| `CutWork_Clear` | When an event scene loads (Msg_LoadResources): wipes the event camera's working record (gMsgCut, where the scene's camera cuts keep their place and timers), so ... |
| `Zone_SetRoomBitOnEntry` | A zone's function (a zone is an invisible area of the room that does something when touched) |
| `Zone_SetOrClearRoomBit` | A zone's function: when a character steps in, switches one of the room script's "timer running" on/off flags (gTimerRunningBits; which one is in the zone's ... |
| `Zone_TurnOff` | A zone's function: turns the zone off, so it does nothing more |
| `Char_StartStepF` | Online, when another machine sends where a Leechman (enemy type 27) is: Enemy_StartSlideToSavedPose runs this from the slide-start table (gEnemySlideStarts, ... |
| `Char_OrMotionTrackEvents` | Adds event marks to a character's first two animation layers (each layer plays its own animation; an event mark tells the game something happens at that point, ... |
| `func_005A7D30` | Each frame of the orange light that a shot step lays down for a character (Effect_StepOrangeLight starts it through create_orange_light_task): ends the light ... |
| `func_005A7D70` | Each frame of the orange light that enemy type 60 lights as it appears (Enemy60_AppearStep starts it through construct_actor_surface_tagged_orange): only runs ... |
| `Task_FlickerThenFadeLight` | The flicker and fade of an orange light (func_005A7D30 and func_005A7D70 run it each frame) |
| `RoomCamera_RunItemOrDoorView` | Each frame, holds the room camera on this machine's player in one of two views: kind 1 sits behind the character and turns with it while it is busy at a door; ... |
| `SoundSlot_Alloc` | Takes a free sound slot from the game's fixed store, clears it, and puts it in the line-up of playing sounds: at the front when `at` is 0, else at the back |
| `Effect_Spawn62AtPoint` | Makes effect 0x62 (98) at a point and gives it mark 0x80 (its byte at 0x23E; what the mark does is not known yet) |
| `Effect_FindFirstOfKind` | Answers the first effect of kind `kind` in the first list of live effects (gRenderWorkHead[0], the start of that list), or nothing (NULL) when there is none |
| `Char_ItemActionBlocked` | Answers 1 when a character cannot start item action `what` now, else 0 |
| `set_control_gate_4bae8d` | Turns on the game's hold-everything mark (gGame's byte 0xBD, seen here as D_0048C01D) to 1: while it is on, the computer partners pick no new goals and the ... |
| `Char_StartStepFByTable` | Online, when another machine sends where a dog (enemy type 2) is: Enemy_StartSlideToSavedPose runs this from the slide-start table (gEnemySlideStarts, row 2) |
| `Char_StartStep8` | Online, when another machine sends where an enemy of type 30 (not named yet) is: Enemy_StartSlideToSavedPose runs this from the slide-start table ... |
| `Char_SetPartOpacity` | While a character is drawn (Actor_DrawByKindF2 asks it for each part of its model): when the part being drawn is the one the character has picked to show ... |
| `func_005E8600` | Empties the list of the room objects' collision triangles (the flat pieces the game tests walls and floors against) before the room's grid (the room cut into ... |
| `Enemy_Wither` | While its enemy set is marked to wither (the set's mark 8), an enemy that is standing (action 1, or action 2 at step 7) loses 5 health a frame (150 a second at ... |
| `Overlay_EmptyStub` | Does nothing |
| `Zone_StepShutterHit` | A zone's function, when a player touches a shutter or a lock (any other character is ignored) |
| `Task_StepCamHeightCurve` | Each frame of the room camera's height-curve view (special view 5; Camera_AskForKind5View asks for it): after its wait, it raises or lowers the camera's eye ... |

### [empty_job_slots_f2.c](empty_job_slots_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_EndAtOnceA` | Job kind 0 of the first player's list for room script op 0xD1 (the script command that starts a job by its kind; the list is D_006D67A0): it ends the job at ... |
| `Job_EndAtOnceB` | Job kind 1 of the same list as Job_EndAtOnceA (the first player's jobs of room script op 0xD1): it ends the job at once, so this kind does nothing |
| `Job_EndAtOnceC` | The job kinds of the other players' list for room script op 0xD1 offline (D_006D67D0) that need no work: it ends the job at once, so those kinds do nothing |
| `EffectJob_EndAtOnce` | Job kind 7 of End of the Road's job table (scenario 6; the table File 1 calls D_006D5CD0, here at 0x0074E350, which RoomJob_RunByKind runs): it ends the job at ... |
| `ScenarioTask_RunTypeHandlerA` | The room job of Desperate Times (scenario 15; row 15 of the room-job table by scenario, D_006D66F0, here at 0x00718750): every frame while a job lives, it runs ... |
| `Job_EndAtOnceD` | Job kind 7 of Underbelly's job table (scenario 10; D_00750AF0, which Job_DispatchB runs): it ends the job at once, so this kind does nothing |
| `Job_EndAtOnceE` | Job kind 9 of Underbelly's job table (scenario 10; D_00750AF0, which Job_DispatchB runs): it ends the job at once, so this kind does nothing |
| `ScenarioTask_RunTypeHandlerB` | The room job of the three Elimination scenarios (rows 27, 29 and 30 of the room-job table by scenario, D_006D66F0, here at 0x00718750): every frame while a job ... |
| `Job_DoNothing` | Does nothing: the function of job kinds in Training Ground (scenario 20) that need no work (kind 0 of its first job table, D_00751090, and kinds 0 to 5 of the ... |

### [enemy_frames_and_small_tasks_f2.c](enemy_frames_and_small_tasks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy_RunFrameByAction` | The every-frame update of enemy type 34 (not named yet; File 2's enemy update table gives this function to that type) |
| `func_00548D70` | Switches enemy type 34 (not named yet) to a new action, remembers the old one and clears the steps and its two counts |
| `Enemy_TickWaitAsRoomOwner` | Action 2 of enemy type 51 (not named yet; row 2 of its action table D_007173F0, which Enemy_RunActionTableAndTell runs every frame) |
| `Item_RunTextTask` | The job that offers the player a fact item to file (job kind 0 of the item jobs, D_00718820), every frame while it lives |
| `func_00590380` | Finds the character's running job of kind 2 in the item jobs (D_00718820; that kind runs Job_RunClaimSteps, kept in D_00718828), marks it (its byte 7 set to 1, ... |
| `CollisionProxy_DoNothingForType10` | Does nothing: what zone kind 10 does when a character touches it (row 10 of the zones' touch table D_006D6D00; a zone is an invisible area of the room that ... |
| `func_005A90B0` | Each frame of the flash light that Light_SpawnFollowFlash makes at a character (an orange glow): runs its flicker and fade (Task_FlickerThenFadeLight) |
| `OwnerTimer_Task` | A short per-player timer: when a character uses a healing item or takes a hit, func_0068FCB0 starts this task and sets that player's count (D_3134E4, one count ... |
| `Enemy41_PlayMotionEventsF2` | Plays what goes with each animation of enemy type 41 (caprado's notes call it the Tyrant; not confirmed) as the listed frames of the animation pass: sounds, ... |
| `Enemy_IsRoomOwnedHere` | Answers 1 when this console runs the enemy: always in a game played alone, and online only when this console's player owns the enemy's room ... |
| `Enemy_HideAtStart` | Action 1 of enemy type 62 (not named yet; row 1 of its action table D_00750340, which Enemy_RunFrameSavingPlace runs every frame): on its first frame it hides ... |

### [enemy_messages_knockback_and_motions.c](enemy_messages_knockback_and_motions.c)

| Function | What it does |
|---|---|
| `Enemy_SendChangedMessage` | In an online game, sends the other players' machines an event about an enemy: `se` is the event's number (0: none, send nothing) |
| `EnemySet_MoveThroughLinkAndTell` | When an enemy walks out through a door in an online game: moves its enemy set's record (where the room keeps the enemy while it is not on screen) to the room ... |
| `Enemy_TellOthersFlag` | In an online game, queues a four-byte message about an enemy set, unless the enemy is scripted: message group 2 for that set, bytes 3 (the message's kind), m ... |
| `Enemy_SendScenarioMessageOnce` | Once for each enemy, tells the other players one of four messages (`mode` 0 to 3) from a table for the scenario (D_006D61E0) |
| `Knockback_StartRandomPair` | As an enemy takes a hit, sets up its two knockbacks (a body part jolts back and eases straight again) to start in 2 sixtieths of a second (2 divided by ... |
| `Quat_AlignToAxis` | Builds the turn (as a quaternion, four numbers for a turn in 3D) that stands a wall-walking enemy's body on a surface whose up direction is `v`. Kind 1 turns ... |
| `Quat_FromDirections` | Builds the turn (a quaternion, four numbers for a turn in 3D) that carries direction `a` onto direction `b`: it takes the direction halfway between them, and ... |
| `Enemy_HasTouchedCharacter` | Answers 1 when the enemy has touched a character and that character is still in the game (the second one it touched, or the first when there is no second; ... |
| `Enemy_StartMotion` | Starts animation row `motion` of the enemy type's animation table on every animation layer (an enemy's body plays up to several animations at once, one per ... |
| `Enemy_StartMotionOnTrack` | As Enemy_StartMotion, but on one animation layer only (`layer`; each layer plays its own animation on the same body): layer 0 plays the row's animation at 0xA, ... |
| `Enemy_StartAction1ByOnline` |  |
| `Npc_MayInteractWith` | Answers 1 when enemy t notices character p, else 0 |
| `Enemy_GetScale` | Answers an enemy's size: the scale of its variant (each enemy type has several variants, its look and strength settings; this is the variant's size number, 1.0 ... |
| `Enemy_StartReactionTimer` | When an enemy goes down or hides, starts its enemy set's timer: the time until the set acts again (for example a zombie getting back up), counted in steps of ... |
| `Enemy_StartReactionTimerAtStep` | As Enemy_StartReactionTimer (the enemy set's timer, in steps of five seconds of game time), but it saves the given step (byte 0xB9E) in place of the current one |

### [enter_steps_and_enemy_frames_f2.c](enter_steps_and_enemy_frames_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Actor_PlayOrContinueMotion` | Starts animation `motion` on every animation layer of the character (each layer plays its own animation on the same body), blended in over 10 frames, unless it ... |
| `Pos_AdjustForFloorBand` | Answers in `out` where a character moving from `ref` to `pos` ends up |
| `Reaction23_EnterStepDA` | Reaction 0x23 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step 0xDA, where it walks to a spot and slides into ... |
| `Reaction16_EnterStepDC` | Reaction 0x16 (Char_StartReaction runs it when that reaction is queued; jobs that place a character at a spot queue it): puts the character into action 1, step ... |
| `Char_ChooseNoActionInStepDF` | The control check of action 1, step 0xDF (the walk to a spot and long hold): each frame of a step, its control check reads the player's buttons and may start ... |
| `func_00554250` | Each frame of a shot of one kind (Shot_Update runs it): when the shot has touched something, or its time runs out (timer0, frames, 30 a second), it marks its ... |
| `GammaHunter_EnterStep7` | Online, when another machine sends where a Gamma Hunter (enemy type 23) is: Enemy_StartSlideToSavedPose runs this from the slide-start table ... |
| `Enemy16_EnterStep7` | Online, when another machine sends where an enemy of type 16 (not named yet) is: Enemy_StartSlideToSavedPose runs this from the slide-start table ... |
| `Player_IsBusyOrFlagged` | Answers 1 while the game holds our player still: our player's status bit 0x4000000 is on, or func_0058EBD0 answers 1 (what sets them is not known yet); else 0 |
| `func_0058EBD0` | Answers 1 when the game holds the player: gGame's byte 0x1E is set, or our player's status bit 0x8000000 is on (what sets either is not known yet); else 0 |
| `EnemySet_StepCounter` | Moves one enemy set's hidden step (its byte 0x2A) up by one (`dir` 1) or down by one (0) |
| `Job_PlaceCharacterAtStandPoint` | Step 2 of an interaction job (D_007188F0, File 2's interaction-job steps): on its first frame it gives the character the spot to stand at and the heading of ... |
| `func_00590010` | Step 3 of an interaction job (D_007188F0), when it completes: File 2's copy of Job_End, with File 2's tables |
| `Job_IsOtherPlayerBusy` | Answers 1 when the job's entry number (args[0]) is odd and another active player is caught and struggling (action 1, step 0xC5 or the harder catch 0xC8); else 0 |
| `Scenario_RunSpecialStep` | Runs the extra step that some scenarios add when a character reaches a spot: in Desperate Times it hands the character to the scenario's event record ... |
| `func_00595390` | File 2's Camera_AskForKind5View: starts the camera height-curve task (Task_ShakeCameraByKeys) with its four values (`b` which curve, `a` the wait in frames, ... |
| `TentacleTip_StartBaseMotion` | Starts the tentacle tip's base animation: row 0xB from frame 50 when it is down (action 4), otherwise row 0 from its start (which rows of its animation table ... |
| `TentacleTip_PickTarget` | Each frame of the tentacle tip's moving steps: looks for a target within 250 game units (0xFA) and for the nearest player; answers 1 when either search found ... |
| `TentacleTip_EnterStep7` | Online, when another machine sends where a tentacle tip (enemy type 55) is: Enemy_StartSlideToSavedPose runs this from the slide-start table ... |
| `Enemy32_EnterStep12` | Online, when another machine sends where an enemy of type 32 (not named yet) is: Enemy_StartSlideToSavedPose runs this from the slide-start table ... |
| `Dog_EnterStep8` | Online, when another machine sends where a dog (enemy type 2, and type 65, which uses the same row's function) is: Enemy_StartSlideToSavedPose runs this from ... |
| `Enemy30_EnterStep8` | Online, when another machine sends where an enemy of type 30 (not named yet) is: Enemy_StartSlideToSavedPose runs this from the slide-start table ... |
| `Actor_StartBoneEffectOnFrame` | When the enemy's animation passes frame `frame` this frame (at animation speed `speed`), starts effect 0x41 at bone 5 of its model, with the setting D_24925C ... |
| `Licker_EnterStepF` | Online, when another machine sends where a licker (enemy type 0) is: Enemy_StartSlideToSavedPose runs this from the slide-start table (gEnemySlideStarts, row 0) |
| `Reaction24_SetCommandFlag` | Reaction 0x24 (Char_StartReaction runs it when that reaction is queued): turns on bit 0x1000 of the character's command marks (its word at 0xBB8; what this bit ... |
| `Reaction28_SetCommandFlagAndMark` | Reaction 0x28: as reaction 0x24 (command mark 0x1000 on), and it also sets the character's byte 0xBE8 to 1 (what it does is not known yet) |
| `GiantSpider_EnterStep8` | Online, when another machine sends where a giant spider (enemy type 7) is: Enemy_StartSlideToSavedPose runs this from the slide-start table (gEnemySlideStarts, ... |
| `Enemy_RunFrameByActionWithMessage` | The every-frame update of enemy type 57 (not named yet; File 2's enemy update table gives it this function): it cannot be hit or aimed at and is not put on the ... |
| `Enemy_StartHiddenWithOneHealth` | Action 0 of enemy type 57 (row 0 of its action table D_0073E780): moves it to action 1, hides it, gives it 1 health, sets its timer to 1 frame and gives it the ... |
| `Enemy_RunStepA` | Action 1 of enemy type 57 (row 1 of D_0073E780), every frame: runs the function for its current step from its step table (jtbl_24A19C) |
| `Enemy_WaitForTarget` | An enemy's waiting step, every frame, only on the machine that runs the enemy and only in piece 0: counts its wait down (timer0, frames, 30 a second) |
| `Enemy_RunStepB` | Action 2 of enemy type 57 (row 2 of D_0073E780), every frame: runs the function for its current step from its step table (jtbl_24A1A0) |
| `Enemy_RunStepFlagged` | Every frame: marks the enemy's set with dead-mark 0x10 for this frame (Enemy_UpdateAll clears it before each enemy's update; what reads it is not known yet) ... |
| `Enemy_RunStepUnhittable` | Every frame: turns on the enemy's marks 1, 8 and 0x200 (players and partners do not aim at it; mark 8 not known yet), makes it unhittable for good, and runs ... |
| `Enemy_ChooseStepNearPoint` | When an enemy comes back after a fall (Enemy_ReappearAction): remembers its old action and step, then picks a step of action 1: step 2 once event flag 0x55 is ... |
| `Enemy_SwitchAction` | Saves the enemy's action and step, starts the given ones with their timers (Enemy_ResetTimersForAction) and, online, tells the other players (event 1) |
| `Enemy_ReadTargetForMatch` | Reads the enemy's target and its piece number and does nothing with them |
| `Enemy_ResetTimersForAction` | Clears the enemy's two timers; in action 1 it then sets a random wait (Enemy_RandomWaitFrames, in frames) at step 0, or 90 frames (3 seconds at 30 a second) at ... |
| `Enemy_RunFrameFlagged` | The every-frame update of enemy type 46 (not named yet; File 2's enemy update table gives it this function): it moves with move bit 1 only (walls do not stop ... |
| `Task_StartTableEffect` | A scenario task (one row of File 2's scenario task table, scenario_callbacks_f2.c): starts the effect of row unk4 (the task's byte 4) of the effect table ... |
| `Enemy_Hide` | Action 4 of enemy type 62 (not named yet; row 4 of its action table D_00750340): hides the enemy (not drawn) every frame it is in this action |
| `apply_variant_e_deltas` | Every frame for a crow or an enemy of type 62 (Crow_Update, Enemy_RunFrameSavingPlace): builds its turn from its three angles, moves it by its own push (turned ... |

### [event_jobs.c](event_jobs.c)

| Function | What it does |
|---|---|
| `Job_EnemyInZoneEvent` | A room job (a small piece of work a room script starts; it runs every frame until it ends): it waits until the room has zones (while all 128 zone places are ... |
| `Job_RandomSoundEvent` | A room job: once its flag (args[1], one of the world flags) is set, it takes one chance in 16 and ends either way |
| `Job_SoundPairEvent` | A room job: once event flag 0x6D is set, it plays bank-2 sound 0x35, then 20 frames later (two thirds of a second at 30 a second) sound 0x36, and ends |
| `run_active_jobs` | Runs every active job once (a job is a small piece of work a room script, zone or item starts; it runs every frame until it ends) |
| `install_job` | Starts a job: puts function `fn` and kind `kind` into place `slot` of a player's job list (offline the given player's list; online our own, list 0, with our ... |

### [fall_stand_and_motion_steps_f2.c](fall_stand_and_motion_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Pose_FallForward` | A falling pose: a body part or an item that tumbles forward and falls to the floor |
| `Char_StartStanding` | Puts a character back to standing: action 1 (moving about), step 0, with the standing animation (0x2050) blended in over 10 frames (a third of a second) |
| `Sound_StepPositional` | A task for a sound that sits at a place (a machine humming, water running): on its first frame it starts bank-2 sound `id` at the loudness and left-right ... |
| `Variant_KeepOrPickMotion` | Starts an animation from frame `start` (blended in over 10 frames when the enemy is in action 1, at once otherwise), or, when that animation is already ... |
| `Enemy_PlayMotion2Step` | An enemy step: on its first frame it starts animation 2 (Enemy_PlayOrContinueMotion), then moves it on one frame each frame |
| `Enemy_PlayOrContinueMotion` | Starts an animation for an enemy, blended in over 10 times gFrameStep (the game's frame step: 2 in normal play at 30 frames a second, so 20; 1 at 60 a second), ... |
| `Enemy_RunFrameSavingPlace` | The every-frame update of enemy type 62 (not named yet; File 2's enemy update table gives it this function): nothing can hit it and it is not put on the floor; ... |
| `Crowd_DebugMoveFigure` | Moves one figure of the crowd with the second controller, ten game units at a time, and shows where it is |

### [floor_effects_and_bone_points.c](floor_effects_and_bone_points.c)

| Function | What it does |
|---|---|
| `spawn_surface_effect89` | Starts effect 0x89 on the water below a point (what it looks like is not known yet): it looks down from 300 game units above the point for a floor of kind 0x81 ... |
| `spawn_surface_effect1e` | Starts a red-tinted effect 0x1E on the water below a point (what it looks like is not known yet): it looks down from 200 game units above the point for a floor ... |
| `spawn_scaled_effect_by_table` | Starts one effect from the game's table of break and blast effects (D_006D7D08: each row is an effect number and a sound number; `index` picks the row) at a ... |
| `spawn_fade_effect51` | Starts effect 0x51 at a fixed offset (D_006D7DF0, turned the way the model faces) from one of the room's models, and plays bank-2 sound 0xC3 there |
| `camera_halfspace_ramp` | Answers how strongly to show something at a point, 0 to 1, by its distance from the camera: 0 when the point is behind the camera (in the half of the room the ... |
| `spawn_yaw_effects_72_73_74` | When a caterpillar dies (Caterpillar_DieAndShrink): starts three effects 2 game units above it, turned to its heading: 0x72, 0x73, and 0x74, which lies flat on ... |
| `create_random_surface_mark` | Lays a mark on the floor (effect 6; which mark is not known yet) where a character stands, turned by a random number of quarter turns so the marks do not all ... |
| `set_head_node_height_by_mode` | Sets the height of bones 24 and 26 of a character's model (which bones those are is not known yet; the name guesses the head) by mode, from its height table ... |
| `average_joint_points` | Finds the middle of up to two points fixed to a character's bones: each point's offset is turned the way its bone faces and moved to the bone; a bone number ... |

### [follow_tasks_f1.c](follow_tasks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Task_PlaySoundAtFollowedPart` | A task that finds the room part of its kind (the part whose number is row `kind` of D_0023B358) and, every frame while that part's value (its float at 0x214; ... |
| `Task_TurnRoomModelWithOwner` | A task that turns one of the room's models: each frame, for a task of kind 0 only, it turns the model's pose by 0x100 (1/256 of a turn; 0x10000 is a full turn) ... |

### [func_005E30B0_f1.c](func_005E30B0_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_ResetStep` | A step that puts an alpha hunter back to its start, hidden |

### [hide_actor.c](hide_actor.c)

| Function | What it does |
|---|---|
| `Enemy_HideAndZeroHealth` | The set-up of one variant of enemy type 58 (File 1: variant 3, the last row of gEnemy58VariantInits; File 2: rows 0, 1 and 4 of D_0073F170): hides the enemy ... |

### [integrate_type7_local_displacement_apply_two_f1.c](integrate_type7_local_displacement_apply_two_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateLocalFlight` | Steps a kind-7 flying effect started by Effect_StartLocalFlight: integrates its local offset and velocity, tests wall and floor segment hits to bounce or ... |

### [item_and_owner_effects.c](item_and_owner_effects.c)

| Function | What it does |
|---|---|
| `Effect_NewPoisonEffect` | Starts the effect a poisoned player carries (effect 7, kind 0x15, the poison effect's list number): after a random wait of 0 to 15 frames, ... |
| `Item_SpawnPickUpEffect` | Starts the effect that some items carry where they lie, on the item's model, so the player can spot them: each item has its own effect and offset |
| `Actor_StartFollowEffect` | Starts effect `n` that follows an enemy around (kind 0x32 in the effect list; Effect_SpawnCharacterSplashes runs it every frame and makes splashes at the ... |
| `Effect_InitOwnerEffect` | Sets an effect up as one of a character's model-tint effects (effect list kind 0xF): row `k` of D_006D5660 (the table of these effects) gives the effect and ... |
| `Effect_HoldThenFree` | A shot step (Shot_Update runs it every frame for shots of its kind; which attack uses it is not known yet): on its first frame it takes its owner's position as ... |
| `Effect_OffsetThenCountdown` | A shot step (Shot_Update runs it every frame for shots of its kind; which attack uses it is not known yet): on its first frame it moves the shot 400 game units ... |
| `Effect_StepOrangeLight` | A shot step (Shot_Update runs it every frame): on its first frame it hides itself, starts effect 0x55 at its place (what it looks like is not known yet) and ... |

### [item_follow_bone_basis.c](item_follow_bone_basis.c)

| Function | What it does |
|---|---|
| `Item_FollowBoneBasis` | Keeps an item's model in a character's hand, every frame (Char_ShowHeldItem calls it) |
| `Task_MoveItemAlongKeyCurves` | Jim's coin toss (character 2, Jim; item 0x193, his coin), File 1 |

### [item_select_use_action_f1.c](item_select_use_action_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Item_SelectUseAction` | Chooses the character action (reload, melee, throw, heal or weapon use) for the held item and weapon flags, starts it and saves the action start |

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
| `CodeInput_EditDigits` | Lets the player edit a four-digit code: up and down change the digit under the cursor (0 up to a limit, wrapping), left and right move the cursor, confirm ... |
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

Drafts that do not match the game yet: `Map_AddTileSprite`.

### [job_ask_three_choices_f1.c](job_ask_three_choices_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `MaskAnd` | The bits of w that m picks |
| `Job_AskThreeChoicesThenReply` | The Hive (job 3 of its list, D_006D52D0): asks a question with three answers (message msg), with the room shown from the job's camera, while our player stands ... |

### [job_ask_to_use_item_f2.c](job_ask_to_use_item_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_SkipToEnd` | Takes the job to its last step, unless it is at the one that says yes |
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_AskThenUseUpItem` | Asks the player; for a yes it sets its flag and uses up the item, for a no, or when its event flag is set already or the player is held, it takes its flags back |

### [job_ask_yes_no_set_player_flag_f1.c](job_ask_yes_no_set_player_flag_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_AskYesNoSetPlayerFlag` | Below Freezing Point (job 3 of its list): asks our player a yes/no question (message args[4]) |

### [job_claim_spot_and_queue_reaction_f1.c](job_claim_spot_and_queue_reaction_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_ClaimSpotAndBendToIt` | Our player claims spot args[0] of the room and, once it is theirs, walks to where it is (args[1]) and bends down to it |

### [job_spawn_effect_list_then_sound.c](job_spawn_effect_list_then_sound.c)

| Function | What it does |
|---|---|
| `Job_SpawnEffectListThenSound` | Decisions, Decisions (job 18 of its list, D_00708230): starts an effect at a set spot (D_00708420) for each of the script's five numbers that is not 0 (each ... |

### [job_spawn_effect_on_room_players_f1.c](job_spawn_effect_on_room_players_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_SpawnEffectOnRoomPlayers` | Every so often makes effect 0x1F at the head (model bone 21) of each player who is in the room on screen and still standing (none of the status bits 0x160: ... |

### [job_watch_room_counter_with_bursts_a_f1.c](job_watch_room_counter_with_bursts_a_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_WatchRoomCounterWithBurstsA` | A job that watches one of the room's counters |

### [job_watch_room_counter_with_bursts_b_f1.c](job_watch_room_counter_with_bursts_b_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_WatchRoomCounterWithBurstsB` | The same job as Job_WatchRoomCounterWithBurstsA with another set of effects, sounds and event flags (0x105 at 80, 0x104 at 0) |

### [lift_menu_f1.c](lift_menu_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_RunLiftMenu` | The lift menu: it takes our player into the lift's zone (reaction 41), dims the models of the rooms not unlocked (player flags 0x10 to 0x15), shows message 0xE ... |

### [lift_menu_seven_stops_f1.c](lift_menu_seven_stops_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_RunSevenStopLiftMenu` | The menu of the seven-stop lift, the same as Job_RunLiftMenu with seven stops (player flags 0x10 to 0x16): it ends at once if the room has changed since it ... |

### [light_puzzle_and_blink_jobs_f1.c](light_puzzle_and_blink_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StartAction1Step37` | Online, when another machine sends where a zombie (enemy type 1) is: Enemy_StartSlideToSavedPose runs this from the slide-start table (gEnemySlideStarts, row 1) |
| `Job_ClearViaTableEntry` | Job kind 2 of Decisions, Decisions' job table (D_00708230): it ends the job at once (Job_Clear), so this kind does nothing |
| `Job_BlinkModelPairs` | A room job of Decisions, Decisions (kind 3 of its job table D_00708230), every frame while it lives: it works on args[2] pairs of the room's models (numbered ... |
| `Job_RunLightPuzzle` | The 4 by 4 light puzzle of Decisions, Decisions (kind 4 of its job table D_00708230), every frame while the job lives: 16 lights on a room model (style slots 3 ... |

### [linked_sequence_actor_f1.c](linked_sequence_actor_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `follow_linked_sequence_actor` | A cocoon's part that follows its cocoon (the actor in unk24) through the cocoon's opening scene; Cocoon_RunEventAction runs it every frame |

### [model_bones_and_leg_chains.c](model_bones_and_leg_chains.c)

| Function | What it does |
|---|---|
| `compose_model_node_matrix` | Works out where one bone of a model is in the world from its parent bone's, as its matrix (16 numbers that place, turn and size it) |
| `update_model_hierarchy` | Places every bone of a skeleton again, starting at its root bone (the first bone, which all others hang from) under the model's own place and turn in the world ... |
| `walk_model_node_child` | Places a bone, then its children (the bones that hang from it) and the bones beside it under the same parent, one after another |
| `IkMiddleBone_NoOp` | Does nothing: a leg chain's middle bone (the knee) is placed by the chain's first bone (solve_two_link_model_constraint) |
| `solve_two_link_model_constraint` | Bends a two-bone limb (an arm or a leg) so its end reaches a target: the first bone turns toward the target and the limb folds at the middle joint by just ... |
| `Ik_Vec3Add` | Adds two places |
| `construct_two_link_constraint_frames` | Runs the route of a record of kind 0: y 0 starts it, y 1 moves it on |
| `Char_PoseSkeletonWithFootIk` | Places a character's skeleton every frame and keeps its feet on the floor |
| `Char_SetupLegIk` | Sets up the two leg chains of a character's model (bones 7 to 9 and 4 to 6), so the feet can follow the floor, with the knee hints 1 and -1 across ... |

### [model_component_parameters.c](model_component_parameters.c)

| Function | What it does |
|---|---|
| `Model_CopyPartParameters` | When a character's walk starts from a move of the same kind (Char_StartWalkMotion), copies the settings of model part `id` (two numbers at 0xD4 and 0xD8 and a ... |

### [motion_set9_and_room_records_f2.c](motion_set9_and_room_records_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Cond_Differs` | Answers 1 when a condition's result is not the one its record expects (`expect`) |
| `MotionEvents_Set9` | Plays the footstep sounds, sounds and floor marks that go with the animations of characters whose animation set is 9 (animations 0x65 to 0x68, 0x125 and 0x12C; ... |
| `Script_CheckCharacterCondition` | Tests one condition of a zone's record against a character; answers 1 when it holds, else 0 |
| `Room_UpdateDoorsAndSwitches` | Runs the room's 16 door and switch records once a frame (records of 0x60 bytes in the room work area, D_00470090) |
| `tick_item_action_nine_task` | A task that goes with a character's item step (action 1, step 0x24): on its first frame it puts the item on the character and, for a character this machine ... |
| `TentacleTip_SetStepTimers` | Sets the wait of the tentacle tip's new step, at random by step, and clears its second count |
| `TentacleTip_HandleHit` | Answers a hit on the tentacle tip |

### [motions_shots_and_room_part_tasks.c](motions_shots_and_room_part_tasks.c)

| Function | What it does |
|---|---|
| `Char_FindPosePlace` | Finds where a character must stand, and which way it must face, to use door or stand place number `id` (a "pose" here is a fixed place and heading a character ... |
| `Char_StartDoorOrPose` | Starts a character at a door or a stand place, by `mode`: 1 and 5 walk it through door `id` (Char_StartThroughDoor, not named yet), 2 puts it at stand place ... |
| `Room_FindModelIndex` | Looks up one of the room's 3D models (a door, a shelf; by its model number `v`) in the room's list of 16 parts that scripts can move (the list sits at 0x8000 ... |
| `Shot_Fire` | A character fires or swings its held weapon (`item`): a shot (the short-lived object that carries the attack) starts and the weapon's sound plays |
| `Shot_Create` | Makes a shot for a character in the room on screen, mostly an enemy's spit or thrown attack (Caterpillar_SpitShot, GiantSpider_SpitSlowStep, ... |
| `Shot_CreateSilent` | Shot_Create without the sound: the G-mutant's cues use it (GMutant_RunPendingCues) |
| `Shot_Update` | One frame of a shot, every frame while it is live (its update hook, set by Shot_Fire, Shot_Create and the other shot makers): counts its life (in frames, 30 a ... |
| `Task_ShakeRoomPartByCounter` | A room part that shakes while one of the room's counters (gRoomCounters[row][col]) is above 0: you see it jolt, with a sound, each time the counter changes, ... |
| `Task_TurnRoomPartByCounter` | A room part that turns once each time one of the room's counters (gRoomCounters[row][col]) changes, with sound 0x13 |
| `Task_MoveFourRoomParts` | Four room parts slide in turn (RoomPart_SlideZWithAcks, one child task each), with sound 0x19 at the start and 0x1A after the first two moves; 20 seconds after ... |
| `Task_MoveFourRoomPartsWithGridBit` | Task_MoveFourRoomParts with the moves D_0023A810, which also holds a player flag while it runs and, between the first and second answers, turns on bit col + 28 ... |
| `Task_RunCodeEntry` | The four-digit code lock: the camera cuts to room camera 23 (0x17) and a yes/no question shows; on yes you pick four digits (0 to 9) with up/down and left/right |
| `CodeEntry_RedrawLine` | Redraws the code lock's line of four digits: the digit under the cursor in the selected style (0x31), the others plain (0x37), each as the character for its ... |
| `update_item_text_task` | Picking up a special item (a file): you are asked to confirm, with the item's name and the yes/no prompts; on yes the item joins the files you have collected ... |
| `Char_CopyMotionTrackBones` | Copies the bones that one animation layer moves (their turn and place) from a character's first skeleton to its second one (why a model keeps two is not known ... |
| `Char_NoteMotionSource` | Notes in the character where an animation set comes from, as two numbers (motionSource and motionSourceArg), so the game knows whose animations it is playing |
| `Char_UnpackMotionRef` | Unpacks motion reference `m` (four two-byte numbers that describe one move) into `info`. Every animation start and length question calls it |
| `Char_GetMotionRef` | Answers the motion reference (the record that says which animation to play) for motion id: ids 0x1nnn are the same for everyone, 0x2nnn depend on the held ... |
| `Char_GetMotionSet` | Answers the animation file (the set of animations) for set number `set`, or nothing (NULL) when that other character is gone |
| `Char_GetMotionEndFrame` | Answers how long motion id's first layer (`which` 0) or second layer (1) is, in animation frames; 0 when its set is missing |
| `Char_GetMotionLoopFrame` | Answers the animation frame that motion id's first layer (`which` 0) or second layer (1) loops back to; 0 when it does not loop or its set is missing |
| `Char_MapFrameToMotion` | Answers where an animation layer would be in motion id if it moved in step with what it plays now: how far through its current animation it is (as a share), ... |
| `Char_StartMotion` | Starts motion id on a character from animation frame `a`, blending into it over `b` frames |
| `Char_StartMotionRef` | Starts motion reference `m` (the record that says which animation to play, as Char_GetMotionRef answers it) on a character from frame `a`, blending over `b` ... |
| `Char_TakeStepMove` | Kevin's step: while his motion 0x67 plays (which move that is is not known yet), takes the root bone's forward move (the root bone is the one the whole body ... |
| `Char_ClearRequestsAndPushWalls` | When a room is left or loaded (Room_ClearForLeaving, Room_FinishLoading, Msg_ReleaseForNext): empties the list of waiting character requests (messages ... |
| `CharRequest_ClearQueue` | Empties the list of waiting character requests (messages characters leave for each other, handled in order): its count (D_0023BD94) goes to 0 and its 256-byte ... |
| `Effect_Spawn54AtOffset` | Makes effect 0x54 (84; what it looks like is not known yet) at an offset from the place and turn `m`, or right at that place when `ofs` is NULL (none) |
| `Enemy_SpawnEffect80OnBody` | Every fifth or sixth call (picked at random each time), makes effect 0x80 (128; what it looks like is not known yet) within 25 game units of one of ten parts ... |
| `test_actor_below_surface_type81_query` | Answers 1 when the floor found from 200 game units above a character is water (floor kind 0x81) and the character is at or below it (under the water's ... |

### [not_sorted_yet.c](not_sorted_yet.c)

| Function | What it does |
|---|---|
| `Char_FloorUnder` | Puts o's floor under the spot at, keeping o where it is |
| `Vec_AddTo` |  |
| `NoTagsLeft` | Answers 1 when no colour tags are left to change (`tags` is 0) |
| `Identity_S32` | Gives back the number it is handed, unchanged |
| `func_005426E0` | Each frame of an effect that rides on something that moves (a bone or a room part; the effect keeps a pointer to its place and turn): copies that place and ... |
| `func_00542D00` | Each frame of a small burst piece made by spawn_effect_b9_burst or Effect_SpawnRandomColourParticle: runs the step it is in (its first step number) from its ... |
| `tick_effect_fade_after_delay` | Each frame of an effect that stays a while and then fades away: moves its parts on (Effect_TurnParts), counts its delay (timer3, in frames, 30 a second) down, ... |
| `Effect_TurnParts` | Moves each part of an effect one step along its program (the list of values each part follows over time) and turns it by the effect's spin (unk9C, added to the ... |
| `optional_handler_zero_stub_a` | Does nothing and answers 0; the first of the two handlers dispatch_optional_zero_stubs can pick |
| `optional_handler_zero_stub_b` | Does nothing and answers 0; the second of the two handlers dispatch_optional_zero_stubs can pick |
| `dispatch_optional_zero_stubs` | Picks handler a (`y` 0) or b (`y` 1) when `x` is 0 and runs it |
| `Actor_RunMotionEvents` | Every frame, before an actor's animations move on: runs the timed events of its animations (footsteps, sounds, hits and effects at set frames) |
| `Motion_PassesFrame` | Answers 1 when animation layer `layer` of `o` reaches frame `frame` during this step of `speed` animation frames, so an event set at that frame (a footstep, a ... |
| `effect_family_noop` | Does nothing |
| `update_periodic_sound_effect` | A sound task of the scenario Hellfire (row 0 of its sound tasks, scenario_callbacks_f1.c), every frame: finds the first live room model of the kind the task ... |
| `update_z_crossing_sound_effect` | A sound task of the scenario Hellfire (row 1 of its sound tasks, scenario_callbacks_f1.c), every frame: finds the first live room model of the kind the task ... |
| `dispatch_work_class_callback_through` | The room job of The Hive (scenario 28; row 28 of the room-job table by scenario, D_006D66F0): every frame while a job lives, it runs the function for the job's ... |
| `patch_selected_color_markup` | Marks the chosen answer of a question on screen: in message `msg` of the loaded set of messages (the message pack) it finds the colour tags ("&lt;cN>", N a colour ... |
| `RoomLight_StartEffect` | When a room loads: makes the light effect for room light `i`, from the room's light record D_00363310[i] |
| `Scenario_StartRenderWorkers` | When a room finishes loading (Room_FinishLoading, Msg_LoadResources): starts the room's moving textures, its colour programs (lists of colour changes over ... |
| `Room_StartTextureEffects` | When a room loads: for each of its texture records (D_00363910) makes a worker that flips an animated texture's frames (Material_AnimateFrames; kind 0x80 and ... |
| `Room_StartColourEffects` | When a room loads: makes a hidden worker for each of the room's colour records (D_003632F0) that runs its colour program (a list of colour changes over time, ... |
| `RoomLight_UpdateEffect` | Each frame of a room light's effect (a glow, a beam, a lamp's halo), from RoomLight_StartEffect |
| `func_00547F30` | Each frame of a burst piece from Effect_SpawnBurst72To75 (effects 0x72 to 0x75): runs the step it is in (its first step number) from its step table ... |
| `func_005488B0` | The every-frame update of a room effect (Effect_SpawnThrownLiquid makes them; what they look like is not known yet): runs the step it is in from the ... |
| `func_005488D0` | Step 0 of a room effect (row 0 of the room-effect step table D_006D5480): moves it to step 1, hides it, slows its forward speed by a fifth for each count in ... |
| `Player_StartGrabbed` | Reaction 0xC (Char_StartReaction runs it when an enemy grab queues it): sets the struggle count to 127 (the presses it takes to break free), turns on status ... |
| `Player_GrabbedMash` | Every frame while an enemy holds the player: shakes the pad every 2 seconds (60 frames) and takes this frame's button presses off the struggle count; once a ... |
| `Player_GrabbedBreakFree` | The control check of step 0xD8 (the grab's second part), every frame: shakes the pad every 60 frames (2 seconds) and takes presses off the struggle count; when ... |
| `func_0054E960` | The control check of action 1, step 0xD9 (getting up after a grab, Char_RecoverFromGrab; File 1's control-check table D_006DDB30): each frame of a step, its ... |
| `func_0054E970` | The control check of action 1, step 0xDA (the walk to a spot and slide into place; D_006DDB30): it never starts another action (it answers 0) |
| `func_0054E980` | The control check of action 1, step 0xDF (the walk to a spot and long hold, Char_WalkToSpotThenHoldMotionWithFlag; D_006DDB30): it never starts another action ... |
| `Char_RecoverFromGrab` | Action 1, step 0xD9 (reaction 0x17 starts it): after a grab ends the character plays its getting-up animation (the one at D_006D54C0, blended in over 10 ... |
| `update_camera_adjusted_effect` | Each frame of a short effect stuck to a target's bone (Effect_SpawnAtTargetBone; a hit spark or splash on a body): the first frame places it at its offset and ... |
| `Weapon_StepShowAndHit` | Each frame of a melee weapon's swing object (shot kind 1, Shot_Update): the first frame shows it; the second frame, when the swing touched something (touch 1 ... |
| `actor_action_two_default_zero_stub` | Does nothing and answers 0 ("no other action"): the control check of a step that needs none |
| `Char_MayBreakOffAction` | A control check (each frame of a step, it may start another action from the player's buttons): answers 1 (another action started) when the player's character ... |
| `Char_StartAction2Step1OnControl` | A control check (each frame of a step, it may start another action from the player's buttons): answers 1 when the player's character steps into a zone or ... |
| `Char_CanBreakOffAction` | The same check as Char_MayBreakOffAction, kept as a second copy in the game: answers 1 when the player's character steps into a zone or stops, or after the ... |
| `Char_HasItem198` | Answers 1 when the character carries the wrench (item 0x198, ITEM_WRENCH) and that item still exists |
| `func_0055F560` | Each frame of a burst piece made by Effect_SpawnBurstForward: runs the step it is in from its step table jtbl_006D5BD8 |
| `InteractionJob_ClaimItemSlot` | Step 1 of an interaction job (a job is a small piece of work the game runs for a character, step by step): asks to hold room thing `args[2]` for this character ... |
| `Job_DigitsMatchCode` | Answers 1 when the four digits entered on a code lock (the task's bytes 0x14, 0x16, 0x18 and 0x1A) match the four of `code`, else 0 |
| `display_at_most_two_indexed_resource` | Shows message `msg` of the loaded set of messages (the message pack, gMsgPack) as up to two lines at the bottom of the screen (x 0x50, y 0x17C and 0x198 ... |
| `str_play_vol` | Shows lines of text through str_play_sub with its last value 0: `ch` picks the text table, `file` the item and `vol` the line count (the names are Monster ... |
| `Slider_StepMove` | Phase 2 of the sliding model (a big room part that slides along a track; D_006D5FF0), each frame: counts its wait (timer0, frames, 30 a second) down while it ... |
| `begin_positive_x_return_after_pause` | Phase 4 of the sliding model (its pause), each frame: counts its wait down, then starts it sliding back along the room's x direction at 5.75 game units a ... |
| `advance_positive_x_return_and_snap` | Phase 5 of the sliding model (its move back), each frame: slides it along the room's x direction, and once it reaches its end point (its number at 0x508) puts ... |
| `EnemySet_SetByte40AndSend` | Sets byte 0x40 of an enemy set (a group of enemies the room places) to `value`; what that byte holds is not known yet, but the route code sets it when it takes ... |
| `write_record39_and_optionally_send` | Sets byte 0x39 of an enemy set (what it holds is not known yet) the same way as EnemySet_SetByte40AndSend, with message 0x34 |
| `write_record2a_and_optionally_send` | Sets an enemy set's hidden step (byte 0x2A: where a set whose enemies are not on screen is in its scripted comings and goings) the same way as ... |
| `dispatch_guest_callback_category` | The room job of Below Freezing Point (scenario 35; row 35 of File 1's room-job table by scenario, D_006D66F0) and of Wild Things (scenario 40; row 40 of File ... |
| `compare_four_task_digit_bytes_code` | Answers 1 when the four digits entered on a code lock match the four of `code` (the same code as Job_DigitsMatchCode) |
| `set_flag28_only_for_scenario23` | When the G-Mutant dies: sets our event flag 0x28, but only in Below Freezing Point (scenario 0x23, 35), room 0x20 (which room that is by name is not known yet) |
| `consume_inventory_content34C2` | Job kind 18 of Below Freezing Point's job table (D_006D65A0): takes the thing numbered 0x34C2 out of its player's inventory (used up), then ends |
| `Job_ClearPlayerFlag` | A job that turns off player flag `args[0]` (an on/off mark kept for each player that room scripts test) for its player, then ends |
| `Job_SetPlayerFlag` | A job that turns on player flag `args[0]` (an on/off mark kept for each player that room scripts test) for its player, then ends |
| `MotionEvents_Set3` | Every frame, for a character using animation set 3 (MotionEvents_Dispatch; which characters use set 3 is not known yet): plays the footsteps, sounds, attacks ... |
| `MotionEvents_Set9` | Every frame, for a character using animation set 9 (which characters use set 9 is not known yet): plays the footsteps, sounds and floor marks tied to frames of ... |
| `install_camera_chunk_channels` | When an event scene starts a camera cut (Msg_RunCameraCuts): resets the cut's clock, then gives the cut's 12 channels (lists of values over time: the camera's ... |
| `collision_proxy_type_ten_empty_original` | Does nothing: what zone kind 10 does when a character touches it (row 10 of the zones' touch table; a zone is an invisible area of the room that does something ... |
| `collision_proxy_request_class_zero_actor` | What a zone of one kind does when touched (a zone is an invisible area of the room that does something): when the character that touched it is a player this ... |
| `set_three_model_instance_scale_fields` | Sets the three numbers at 4, 8 and 0xC of the material (the surface look a model's faces use) of `o`'s model; the game uses them as a size across, up and along |
| `create_delayed_sample_effect` | Makes effect 1, the contact effect (a hit spark or puff, from Effect_SpawnContactByKind), at `pos`, with look `variant`, riding on a copy of the place and turn ... |
| `Effect_SpawnContactStyle` | Makes the contact effect of a style (0 to 8) at pos, following a copy of m when given: styles 3 and 7 are made by Effect_CreateOwnedByMode (modes 0 and 4); the ... |
| `Eff_SpawnPlayerHitByFloor` | When player 1's shot or blow hits something (only for an owner whose kind, its player number, is 0): builds the direction the hit effect faces and makes the ... |
| `Eff_StepSpinShrinkFade` | The wait step of a falling particle: when its wait (frames, 30 a second) runs out it shows it, moves it up to 7 game units at random each way, gives it a ... |
| `Char_LerpBreathNodes` | Moves two bones of the character's model (24 and 26; which bones those are is not known yet: set_head_node_height_by_mode moves the same two) up or down for ... |
| `Eff_SpawnAtItemSlotOffset` | Makes effect `resId` at the spot of place `slot` on a room item (the offset D_006D7DB0[slot], turned with the item; a room item is a thing lying in the room ... |
| `Char_WalkOnThroughDoorway` | Walks on through a doorway: steps forward for the spot's walk-on distance (motion kind 0x44, 0xA for action 0x68), the model's root pulled back by what is left ... |
| `Job_InitFourTargetPoses` | Step 1 of a pose job (D_006D5E70; the pose job is kind 12 of the job table of Outbreak and Hellfire), once: for args[0] 0x30, 0x31, 0x33 or 0x34 gives the ... |

### [not_sorted_yet_f1.c](not_sorted_yet_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Offset` | Adds two numbers; the light puzzle and the door slide add through it |
| `Hit_ComputeDamage` | Works out the damage of a hit `rec` from `attacker` on `victim` (scaled by `scale`) and the class of reaction it asks for (0 to 2, written to `reactionOut`) |
| `Hit_ComputeDamageFromFlatTable` | As Hit_ComputeDamage, for the attackers whose table is the shared one D_007074B0 (by hit code and distance band, no table per attacker) |
| `DoorZone_TouchPrompt` | Runs when a character touches a door's trigger zone (zone type 0x84, from trigger_zones.c) |
| `EnemySet_RecordRoomChangeAndTell` | Online only, for an enemy that is not scripted: records the enemy's new room in its set entry and sends the change to the other players as message `kind`; ... |
| `Turn16` | Turns `deg` degrees into the game's angle units (0x10000 a full turn), rounded |
| `Task_TurnRoomModelAboutY` | A task that spins a room part (a model slot) about its up axis while it lives: from -12 degrees it turns 10 degrees the other way (minus 10) each sixtieth of a ... |
| `Raised` | Adds `rise` to `height`; the lift task adds the curve's height to the part through it |
| `Task_LiftRoomModelByCurve` | A task that lifts a room part (one of the room's movable models) up and down along a curve (a list of heights at set frames) picked by the task (D_0023B328, by ... |
| `Task_TurnRoomModelByCurve` | A task that turns a room part (one of the room's movable models) about its up axis along a curve of angles in radians at set frames (D_0023B334, turned into ... |
| `EnemySet_MoveToRoomOnline` | Online only, for an enemy that is not scripted: moves its set entry to `room`, picks a route point there, sends it to the other players (message 0x33: the set, ... |
| `Job_RunDialLock` | The three-digit dial lock: once world flag 0x46 is set (bit 0x40 of gWorldState.flags[2]), you turn a dial on the room part left and right (36 degrees a digit, ... |
| `Job_RunLightPuzzleB` | The second 4 by 4 light puzzle (as Job_RunLightPuzzle, with other start patterns, other masks and other event flags): once world flag 0x4E is set (bit 0x4000 ... |
| `EnemySet_ApplyToEnemy` | Loads an enemy set entry's state into its enemy when the entry moves room (EnemySet_MoveToRoomOnline, EnemySet_MoveToRoomAndTell) |

### [not_sorted_yet_f2.c](not_sorted_yet_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemySet_RunEndOfTheRoadOp` | The scenario End of the Road's own code for an enemy set (a group of enemies the room places) or an NPC that the scenario moves itself (EnemySet_RunScenarioOp ... |
| `EnemySet_RunFlashbackOp` | The scenario Flashback's own code for an enemy set or an NPC it moves itself: a second copy of EnemySet_RunEndOfTheRoadOp |
| `resolve_scenario_callback_pointer` | Answers entry `idx` of the playing scenario's list of room tasks (small functions a room script can start; one list each for End of the Road, Underbelly, ... |
| `Effect_FreePartsAndSlotAF2` | The last step of an effect: lets go of its parts (the pieces it draws) and frees its place in the effect store |
| `Effect_FreePartsAndSlotBF2` | The same last step as Effect_FreePartsAndSlotAF2 (copy B): lets go of the effect's parts and frees it |
| `Effect_FreePartsAndSlotCF2` | The same last step as Effect_FreePartsAndSlotAF2 (copy C): lets go of the effect's parts and frees it |
| `Enemy_WaitLookingForTarget` | Action 1 of enemy type 34 (not named yet; row 1 of its action table D_00715C60), every frame while it waits: it updates its interest in the players, plays wait ... |
| `Enemy_PlayWaitMotionSounds` | Every frame, the sounds of enemy type 34's wait animations (which sound row that is is not known yet): animation 0x64 plays its sound at frames 20 and 100, ... |
| `Math_PointTowardIfInReach` | Puts in `out` the point at distance r1 from a toward b and returns 1, unless b is further than r1 + r2 away (then returns 0) |
| `Char_StartStepD9F2` | Reaction 0x17 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step 0xD9, where in File 2 it plays one scripted ... |
| `Char_StartStepDBF2` | Reaction 0xB (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step 0xDB, where it plays a short animation and then ... |
| `Char_StartStepDFSyncedF2` | Reaction 0x19 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step 0xDF (walk to a spot and hold an animation, as ... |
| `Char_StartStepDFSyncedVariant1` | Reaction 0x2C: the same as Char_StartStepDFSyncedF2 (action 1, step 0xDF, the walk to a spot and long hold) with variant 1 (which hold the variant picks is not ... |
| `resolve_resource_byte_id_table16` | Answers which of the room's 3D models sits in place `id` of the room's list of 16 parts that scripts can show, hide or move (kept in the room's loaded data), ... |
| `Enemy_RunActionTableAndTell` | The every-frame update of enemy type 51 (not named yet; File 2's enemy update table gives it this function): walls do not stop it and it is not put on the floor |
| `Enemy_StepOrDieByHealth` | Action 1 of enemy type 51 (row 1 of its action table D_007173F0), every frame |
| `f2_func_005521B0` | Only calls Shot_CreateAt (what that does is not known yet) |
| `Char_ShowAtActionStart` | For shots of kinds 0 and 3 to 5, every frame (Shot_Update runs it): on the shot's first frame it turns on its drawn mark, so it shows from then on; later ... |
| `Effect_FollowHeldItemMuzzleF2` | Shot kind 2 (Shot_Update runs it every frame): an invisible shot that stays on the held weapon's muzzle while the weapon fires (by its use, a spray or a ... |
| `Char_StartStepCFAndTell` | Reaction 0x1A (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step 0xCF, where it walks to a spot and turns a ... |
| `EnemySet_HideAndMarkDead` | An enemy's last step: hides it, sets its byte unk31[1] to 0xFF (as the character steps do each frame; what it does is not known yet) and marks its enemy set ... |
| `Char_StartStepBEAndTell` | Puts the character into action 1, step 0xBE, where it walks to a spot, settles onto it while one animation plays and then goes on to another step ... |
| `Job_ClearViaTableEntryF2` | A job kind that only ends the job (Job_Clear), so it does nothing; File 2's copy of Job_ClearViaTableEntry |
| `Job_SendOwnKind3ToStep7` | Moves this console's player's door job (job kind 3) on to its step 7 |
| `Job_SendOwnKind4ToStep5F2` | Moves the player's own job of kind 4 on to its step 5 (which job that is is not known yet) |
| `InteractionJob_BeginAtStep1` | Step 0 of an interaction job (D_007188F0): moves on to step 1 (take hold of the thing), clears its counts and its claim marks, sets step 5 (resume or cancel) ... |
| `route_matching_actor_event_record` | Ends the player's job in place 3 of its job list when it is of kind 11 (which job that is is not known yet), with its count set so the job's end path is taken ... |
| `Char_StepComputerRun` | A computer-run character's frame (an offline partner or another machine's character this console runs) |
| `Npc_WayRunTo` | Way 2 (a way: one of a computer character's ways of moving through a room; Npc_StepWay runs it every frame): turns the character toward its point, then runs to ... |
| `Npc_WayBackAwayTo` | Way 7, every frame from Npc_StepWay: turns the character's back to its point (the turns of Npc_WayRunTo swapped: a turn one way becomes the other, facing it ... |
| `Npc_WayTurnToFacing` | Way 13: turns the character to the facing it is given, then stands and ends the way |
| `Npc_WayTurnThenRun` | Way 15: turns the character to the facing it is given, then runs (step 6 of action 1) while it turns toward its point |
| `Char_SetPushTo` | Gives the character a push to a point that lasts `frames` frames (at least 1), with no step or turn of its own yet |
| `Camera_ClearForcedCamera` | When the room's work is cleared (Room_ClearWork): ends any camera the room forced (its time), the room camera's special view (D_003AEF75) and byte 0x27 of the ... |
| `Plane_IsPointInFrontF2` | Answers 1 when point `p` is behind the flat surface (the plane) through `q` that faces along `n`: the way from `p` to `q` (PointToPoint gives the second point ... |
| `Zone_IsNearCamera` | Answers 1 when a point is near enough the camera to be drawn: nearer than the distance the draw-range table (D_006D6CF0) gives for `range` (measured from 100 ... |
| `Camera_IsPointInRangeLongReach` | The same test as Zone_IsNearCamera, with a longer reach in one case: range 3 counts as range 4 when `alive` is 0 (by the callers, an enemy that is down; not ... |
| `Zone_ResetPool` | Clears the pool of 128 zones and lists each one as free |
| `f2_func_0059F8D0` | Only calls Char_StepStruckF2 (a character's step while it reels from a hit); the model number it is handed is not used |
| `Char_RemoveFromPlayA` | Takes a character out of play, for example when it dies: on screen it vanishes |
| `Char_RemoveFromPlayB` | The same code as Char_RemoveFromPlayA (take a character out of play), a second copy in the step tables (the functions an action runs for each step) |
| `Char_RemoveFromPlayQuietly` | Takes a character with no health left out of play: hides it, sets status marks 0x40, 0x100 and 0x400000 (the out-of-play marks) and, for a player, tells the ... |
| `Char_RemoveFromPlayC` | The same code as Char_RemoveFromPlayA (take a character out of play), a third copy in the step tables (the functions an action runs for each step) |
| `Effect_FindByKind` | Answers the first effect of kind `kind` in File 2's list of live effects (D_0024AF94, the start of that list), or nothing (NULL) when there is none |
| `Characters_StepMoveAll` | Every frame of play (Game_UpdateFrame): settles each of the eight players' characters and every computer-run character after its move (Char_SettleAfterMove: ... |
| `Actor_ClearContactsAndQueueShape` | Every frame, for each enemy, computer character and player (the contacts update): clears the character's hits for the frame (damage, hit stop, touches and its ... |
| `Effect_SpawnWithFloorMarkFullSize` | Starts the effect that leaves a mark on the floor (Effect_SpawnWithFloorMark) at its full size, 1.0 |
| `Effect_SpawnWithCounter` | Makes effect `id` at offset `ofs` from the place and turn `m`, waiting `counter` frames before it shows (Effect_SpawnWithDelay) |
| `Enemy_StepWithInterest10` | Action 1 of the crow (row 1 of its action table D_0071A160), every frame: updates its interest in the players (the last number passed on to ... |
| `Char_StartAction3ByFlag` | Puts the character into action 3 (reeling from a hit), step 7 when its byte 0xBBD is set, else step 6 (which reactions those two steps are is not known yet) |
| `Enemy_StepWithInterest4` | Action 1 of the tentacle tip (row 1 of its action table D_0071A2C0), every frame: updates its interest in the players (the last number passed on is 4 here, ... |
| `Enemy_StartRandomAction1Step` | Saves the enemy's action and moves it to action 1 with a random step from 0 to 2 (those steps are not named yet), sets the step's timers and tells the other ... |
| `Effect_FreePartsAndSlotDF2` | The same last step as Effect_FreePartsAndSlotAF2 (copy D): lets go of the effect's parts and frees it |
| `Effect_SpawnSurfaceEffectOnFloor` | Makes a water effect of kind `kind` (Effect_SpawnSurfaceEffect) on the floor under `pos` when that floor is water (floor kind 0x81) |
| `Effect_SpawnSurfaceEffect` | Makes an effect of kind `kind` at an offset from its owner (a splash or ripple on water and other surfaces): the effect's number comes from the surface-effect ... |
| `Char_StartStep2EVariant2` | Reaction 8 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step 0x2E (a scripted move that waits for a go-ahead; ... |
| `Char_StartStep2EVariant3` | Reaction 9: the same as Char_StartStep2EVariant2 (action 1, step 0x2E, the script holds the controls) with variant 3 |
| `Char_StartStep2EVariant4` | Reaction 0xA: the same as Char_StartStep2EVariant2 (action 1, step 0x2E, the script holds the controls) with variant 4 |
| `Actor_EnterStepB8` | Puts the character into action 1, step 0xB8, where it plays one animation with a sound at a set frame and then stands ... |

### [npc_ways.c](npc_ways.c)

| Function | What it does |
|---|---|
| `Char_GetAimTarget` | Answers the character `o` aims at (by the number at its byte 0xCDC), or nothing (NULL) when it aims at no one (0xFF) |
| `Char_LeanToAim` | Tilts the character's gun up or down toward its aim target: the angle from its bone 0xB (which bone that is is not known yet) to the target's chosen bone, kept ... |
| `Npc_WayRunTo` | Way 2: turns the character toward its point, then runs to it (step 6 of action 1) until it is within 20 game units, where it clears its goal (its byte 0xFCC), ... |
| `run_step_0f_until_within_50` | Ways 3 and 4: puts the character in step 0xF of action 1 (in File 1's step table, the first step of getting onto a lift, Player_LiftEnterA) and keeps running ... |
| `run_step_10_until_within_50` | Way 5: as ways 3 and 4 with step 0x10 of action 1 (in File 1's step table, the second way of getting onto a lift, Player_LiftEnterB): it keeps running that ... |
| `Npc_WayUseZone` | Way 6: uses the zone the character stands in (Char_DoZoneAction; a zone is an invisible area of the room that does something when touched), then runs its step ... |
| `Npc_WayBackAwayTo` | Way 7: turns the character's back to its point (the turns of Npc_WayRunTo swapped: a turn one way becomes the other, facing it becomes turn round 0x15, and its ... |
| `Npc_WayStep48Or49` | Way 8: puts the character in action 1, step 0x48 when its byte 0x1155 (File 2: 0x1167) is 0, else step 0x49 (both steps run ... |
| `Npc_WayStartAiming` | Way 9: raises the gun (from action 1 to action 2, step 0: starting to aim) and runs the aim's step once |
| `Npc_WayAimAndFire` | Way 10: aims (action 2) when the character is not aiming yet, fires once (the shot the fire button would start), and ends the way when the shot is over (its ... |
| `Npc_WayLowerGun` | Way 11: lowers the gun (action 2, step 7: putting the weapon down) and runs that until the character is back in action 1 |
| `Npc_WayFireRepeatedly` | Ways 12 and 14: aims and fires at the target as many times as the character's shot count says (its byte 0x113C), then lowers the gun (step 7 of action 2) |
| `Npc_WayTurnToFacing` | Way 13: turns the character to the facing it is given (the heading the way was given, its halfword at 0x1014; 0x10000 a full turn), then stands and ends the way |
| `Npc_WayTurnThenRun` | Way 15: turns the character to the facing it is given, then runs (step 6 of action 1) while it turns toward its point |

### [npcs_pushed_and_synced.c](npcs_pushed_and_synced.c)

| Function | What it does |
|---|---|
| `Npc_StepBeingPushed` | Moves an NPC that another player is pushing, in online play only: each frame it moves by the push step (pushStep, game units a frame, across and along only: ... |
| `send_periodic_actions_to_others` | Online, tells the other players' machines what an NPC is doing, once a second, each NPC in its own frame of the second (by its number; the game time counts 60 ... |
| `Npc_ClassifyTargetYaw` | Tells where direction `ang` lies from a character's heading (0x10000 a full turn), as the step of action 1 to turn with: 3 within `w` either side (facing it: ... |

### [owned_effects_and_particles_f1.c](owned_effects_and_particles_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateSpinParticle` | Moves one spinning piece of the burst an enemy gives off when it is hit (Effect_SpawnBurst72To75) on by one frame |
| `Effect_FreePartsAndSlotB` | Ends one of the leeches on a leech man: lets go of its parts (Effect_ReleaseParts) and gives its place back to the list of effects the game can show at once ... |
| `Effect_FreePartsAndSlotA` | Ends an effect: lets go of its parts (Effect_ReleaseParts) and gives its place back to the list of effects the game can show at once (Effect_Free) |
| `Effect_FreePartsAndSlotC` | Ends one piece of the burst an enemy gives off when it is hit (Effect_SpawnBurst72To75): lets go of its parts (Effect_ReleaseParts) and gives its place back to ... |
| `Effect_FreePartsAndSlotD` | Ends an effect: lets go of its parts (Effect_ReleaseParts) and gives its place back to the list of effects the game can show at once (Effect_Free) |
| `Effect_SpawnRandomColourParticle` | Starts one small coloured speck on a leech man, so the player sees specks drift off its body |
| `Effect_StartLocalFlight` | Starts a flying effect (kind 7) from a character, at a moment its motion names |
| `Effect_PlaceAtWeaponMuzzle` | Puts an effect at the end of the barrel of the gun its holder has in hand, so a gun's flash or flame comes out of the barrel |
| `Leechman_SpawnLeechEffects` | Puts the leeches on a leech man (enemy kind 0x1B), only in The Hive (scenario 0x1C), so the player sees leeches crawling on its body |
| `Effect_RunOwnedBurst` | The every-frame step of an effect started by Effect_CreateOwnedByMode, coming out of the end of a gun's barrel |
| `Effect_CreateOwnedByMode` | Starts an effect that belongs to a character (kind 9) and runs Effect_RunOwnedBurst each frame |
| `Effect_SpawnThreeAtSpot` | Starts three effects at a spot (what each looks like is not known yet): effects 0x3C and 0x3D there, turned by yaw (0x10000 is a full turn), and effect 0x3E at ... |
| `Effect_RunOwnerParticleBursts` | The every-frame step of a leech man's speck maker (Leechman_SpawnLeechEffects starts it) |

### [place_actor_from_scene_record.c](place_actor_from_scene_record.c)

| Function | What it does |
|---|---|
| `IsFlagged` | Says whether any bit of `mask` is on in the flag word `set` (the result is not 0 then) |
| `PoseAt` | Returns a pointer to the pose stored in slot slot of a pose table |
| `Job_FollowRoomCounterWithTwoTasks` | Follows one counter of the room: starts two child tasks, wakes them whenever the counter changes (the second one also sounds 0x8C), and when they are done sets ... |
| `Job_DropRoomModelByChance` | Starts a child that lowers a room model |
| `Char_StartAction7ByDoorId` | Puts the character in action 7, step 1 when its door id is 16 or more and step 0 otherwise |
| `Zombie_StartAction3IfFlagZero` | When the flag is 0, puts the zombie in action 3, step 2 and makes it wait |
| `GiantSpider_AlignAndMove` | Rebuilds the giant spider's up-direction alignment and applies its movement; in action 1, step 7 it first copies its position into its matrix |
| `GiantSpider_StartAction1Step8` | Puts the giant spider in action 1, step 8 |
| `Char_PlaceAtDoor` | Places a character on the last kind-0 zone of a category: on its room model's pose, moved by the zone's spot offset, facing the zone's way |
| `Actor_PlaceFromScenarioRecord` | Places a character where the last kind-1 zone of a category says (position, facing, action and timer by the zone's own kind) and sets the zone's event flag; ... |
| `Actor_PlaceAtSwitch` | As Actor_PlaceFromScenarioRecord, for a switch: a player takes its stand and motion by the kind of the zone; NPCs and enemies are put on the spot of a zone of ... |
| `Task_SlideRoomModelAlongX` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Task_SlideRoomModelAlongY` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Job_MoveRoomLift` | Runs the lift of a puzzle room while a player is in room 62: it raises or lowers the room's models, and when its time is up sets its event flag and ends |
| `Zone_StartKind1ForPlayer` | Starts the link between this actor and the player: closes the status menu, plays sound 184, stores the actor and the player in the zone of kind 1 with id 0, ... |
| `Job_SpawnEffectTripleList` | Spawns the three-part effect at a table spot for each of the job's five numbers that is set (1 based), then ends the job |
| `CodeEntry_DigitsMatch` | Tells whether four code digits match the four digits entered in the task |
| `CodeEntry_WriteGlyphs` | Fills the four entries of the code menu's table: a mark that shows which digit is selected and the glyph of each digit |
| `Job_PlaySoundWhenFlagSet` | A job that waits for event flag 15 (bit 0x8000 of word 0), plays sound 56 once and ends |
| `CodeEntry_EditDigitsAndWriteGlyphs` | One frame of entering the code: a click on any arrow key; up and down turn the selected digit (0 to max, wrapping round), left and right move the selection (0 ... |
| `Task_RunCodeEntryWithHint` | Runs the four-digit code lock of camera 9: asks first, lets the player enter the digits (with a hint when event flag 7 is set), then compares them with one of ... |
| `Job_WalkPlayerOutOfRoom` | Job: walks our player out of this room |

### [pose_launch_arc_f1.c](pose_launch_arc_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Pose_LaunchArc` | The giant spider's spit in File 1 (shot kind 12, which GiantSpider_SpitStep fires): you see a blob thrown at you in an arc that splashes where it lands |

### [pose_works_rise_and_fall.c](pose_works_rise_and_fall.c)

| Function | What it does |
|---|---|
| `tick_rising_pose_work` | File 1's queen leech spit (shot kind 11; the queen leech fires four at once from its head): each one drops straight down, starting at 0.8 game units a frame ... |
| `Vec3_StepTowardIfClose` | Takes one step from a start point toward an end point, but only when the end is close |
| `tick_falling_pose_work` | A thing an enemy throws that falls to the floor (shot kind 13; the code that throws it is still in assembly) |
| `tick_upward_falling_pose_work` | Another thrown thing that falls to the floor (shot kind 16; the code that throws it is still in assembly) |
| `Shot_UpdateThrownBottle` | Launches a thrown pose work along an arc chosen by its turn index (or its owner's counter when turn is 0xFF), attaches its contact descriptor, lands it on the ... |

### [prompt_jobs_and_helpers.c](prompt_jobs_and_helpers.c)

| Function | What it does |
|---|---|
| `Identity_F32` | A step that does nothing: it hands back the number it is given |
| `FlagTest` | Answers whether flag number n is set (non-zero) or not (0), in a list of flags kept 32 to a word |
| `Actor_AddRotatedVelocity` | Moves a thrown thing one frame along its own speeds (up, sideways and the way it faces), turned the way it faces, so it flies the way it was thrown |
| `Char_FindItemPlaceForUse` | Finds which of a character's item places goes with a room item it wants to use, so a reload knows which item to take |
| `Job_PlayModelCurvesOnCountdowns` | Below Freezing Point (job 16 of its list): moves two room models each time a countdown of the room goes down, and sets a flag when a countdown reaches 0 |
| `Job_AskThenSetThreeFlags` | The Hive (job 10 of its list): a yes/no question (message args[0]) |
| `Job_AskThenSwapCameras` | The Hive (job 9 of its list): shows the room from camera args[3] and asks a yes/no question (message args[1]) |
| `Job_AskAllInRoomThenSetFlags` | The Hive (job 4 of its list): a yes/no question (message args[2]) |
| `tick_selected_player_request8_message` | Below Freezing Point (job 1 of its list): a yes/no question (message args[4]; Yoko gets the next message, args[4] + 1) |
| `Job_AskWithCameraThenText` | Below Freezing Point (job 4 of its list): shows the room from camera args[3] (unless it is 0xFF: no camera) and asks a yes/no question (message args[4]) |
| `Job_OfferClaimedChoice` | Below Freezing Point (job 8 of its list): a choice only one player may take at a time |
| `Job_OfferItem135Use` | Below Freezing Point (job 14 of its list): offers to use up item 0x135 (309; not named yet) |
| `tick_message64_then_flag60` | Below Freezing Point (job 9 of its list; File 2 has it in its own list too): a yes/no question |
| `Job_RollRandomScenarioChoices` | Below Freezing Point (job 5 of its list): rolls the random parts of this game once, when the scenario starts, and ends the same frame |
| `tick_record_selected_transition_channel` | Below Freezing Point (job 10 of its list; File 2 has it in its own list too): asks for claim args[0] (a lock the players' machines agree on, so only one player ... |
| `Job_AskWithCameraThenFlag` | File 1 (job 0 of the list D_006D67A0, started by room script command 0xD1): shows the room from camera args[2] (unless it is 0xFF: no camera) and asks a yes/no ... |
| `Job_AskWithCameraThenFlagBusy` | File 1 (job 1 of the list D_006D67A0, started by room script command 0xD1): the same question as job 0 (camera args[2], message args[4], yes sets event flag ... |
| `tick_prompt_with_flag64_completion` | File 1 (job 2 of the list D_006D67A0, started by room script command 0xD1): shows the room from camera args[2] (unless 0xFF) and asks a yes/no question ... |
| `Job_ClaimSpotAndHoldDoor` | Our player claims spot args[0] of the room and, once it is theirs, goes to a door (args[1]) and holds it: the spot's flag is set as they start and, when it is ... |
| `select_hit_response_motion` | Picks the motion a character plays when hit: one at random from the four of its hit strength and side (dir 0 front, 1 back) that it has and did not play last ... |
| `Job_StepRoom18VisitGate` | Below Freezing Point (job 6 of its list): an event that waits until the players have entered room 0x18 (room 24) as many times as the random set-up picked |

### [response_serial_and_break_off_check.c](response_serial_and_break_off_check.c)

| Function | What it does |
|---|---|
| `restore_packet_response_serial` | Copies an attack's reply number into the character or enemy making the attack (what the number is used for is not known yet), and sets four bytes after it to ... |
| `Char_MayBreakOffActionNarrow` | Answers 1 when a character may stop the item action it is doing, else 0 |

### [room_clear_work_f2.c](room_clear_work_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Room_ClearWork` | Resets the room work area (D_00470090) when the player goes into a room, so nothing from the last room stays: the bindings of room models to moving poses and ... |

### [room_counters_and_script_flags.c](room_counters_and_script_flags.c)

| Function | What it does |
|---|---|
| `initialize_128_room_shared_counter_rows` | Sets every room's 24 counters (numbers the room scripts count things in, kept for each of 128 rooms) to the starting value for the game's difficulty (the ... |
| `set_remapped_model_slot_style_word` | Sets the look (its "style word") of one room model to v |
| `Model_ClearSlotFlag` | Lets room model n stand on its own again: clears its mark that says it follows a moving pose (one bit per model in D_00472D00) and the pose it followed, both ... |

### [room_jobs_f1.c](room_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_SpawnShotAndEffectsFromTables` | The Hive (job 7 of its list, D_006D52D0): places one thing at one of two fixed points (a shot, made with Shot_CreateFromItem) and up to four sets of three ... |
| `Job_SlideTwoDoorSlots` | The Hive (job 5 of its list, D_006D52D0, and of the list D_006D5300): slides two room models the script names (which two depend on the room; the task's name ... |
| `Job_ReturnPlayerFromZone` | File 1, six rooms (job 11 of the list D_006D5300; Char_StartRequestWithNearbyActor also starts it): walks our player back out of an area of the room |

### [room_model_lift.c](room_model_lift.c)

| Function | What it does |
|---|---|
| `Raised` | Adds rise to height (both in game units) |
| `Task_LiftRoomModelWithSound` | A small task that lifts a room model (a part of the room the game moves) along a set path, so the player sees it rise |

### [room_puzzle_jobs_f1.c](room_puzzle_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_RunThreePieces` | Decisions, Decisions (job 10 of its list, D_00708230): the puzzle of the three pieces |
| `Job_RunDialPuzzle` | Decisions, Decisions (job 12 of its list, D_00708230): the puzzle of the dial |

### [room_puzzle_jobs_f2.c](room_puzzle_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_RunCountdownPuzzle` | Wild Things (job 11 of its list, D_0074DE40): the counting puzzle |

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
| `update_saved_target_band` | Online: answers whether a zombie can slide to the place and facing another machine sent for it (row 1 of gEnemyPoseChecks, the zombie's row: enemy type 1), so ... |
| `spawn_job_effects` | Decisions, Decisions (job 19 of its list, D_00708230): starts up to five sets of effects the script lists (args[0] to args[4]; 0 is none) |
| `signal_category_nine_variant` | Decisions, Decisions (job 9 of its list, D_00708230): picks one of four player flags (0x26 to 0x29) at random and sets it, sets player flag 0x59, and ends the ... |
| `Job_StepPairVerticalCurve` | Decisions, Decisions (job 11 of its list, D_00708230): once event flag 0xAD is set, lifts room models 11 and 13 with a sound (two Task_LiftRoomModelWithSound ... |

### [scripted_motion_steps_d7_d8_f2.c](scripted_motion_steps_d7_d8_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepScriptedMotionD7` | File 2: a character plays one set motion a room's scene asks for (the motion D_00717390 names; what it looks like is not known yet), blended in over 10 frames ... |
| `Char_StepScriptedMotionD8` | File 2: as step 0xD7 (Char_StepScriptedMotionD7), but plays the next set motion of the scene (the motion D_00717398 names) |

### [shot_step_drop_below_floor.c](shot_step_drop_below_floor.c)

| Function | What it does |
|---|---|
| `Shot_StepDropBelowFloor` | A thing an enemy throws or drops (shot kind 18; the code that makes it is still in assembly) |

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

### [sliding_model_push_f1.c](sliding_model_push_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `SlidingModel_PushActorsOut` | Pushes every registered character, NPC and enemy that touches the sliding model out of its floor rectangle, along the axis it is least far in on |

### [sliding_model_slide_back.c](sliding_model_slide_back.c)

| Function | What it does |
|---|---|
| `Slider_StartBackAlongX` | Step 1 of a sliding room object (a wall or shelf; the list of steps D_006D5FF0, run every frame by SlidingModel_Update): it keeps moving until its wait is ... |
| `Slider_MoveAlongX` | Places a sliding room object's model: where the room put it, moved along x by how far it has slid (dx, game units) |

### [sliding_model_speed_and_stop.c](sliding_model_speed_and_stop.c)

| Function | What it does |
|---|---|
| `integrate_slider_velocity` | One frame of a sliding room object's movement: it moves by its speed, and its speed grows by its acceleration up to its limit (game units a frame) |
| `slide_door_to_stop` | Step 3 of a sliding room object (the list D_006D5FF0, run every frame): it slides to a stop with a sound |

### [slot_item_and_counter_jobs_f1.c](slot_item_and_counter_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_SlideModelSlotPair` | Decisions, Decisions (job 0 of its lists D_00708230 and D_00708290): slides two room models the script names (the first is model args[2]; the second the one ... |
| `Job_PutFlagsByItemCountAndPair` | Decisions, Decisions (job 16 of its list, D_00708230): sets player flags by how much daylight (item 0x138, ITEM_DAYLIGHT) our player carries and whether their ... |
| `Job_WatchRoomCounterAlarm` | Decisions, Decisions (job 17 of its list, D_00708230): watches one of the room's counters (gRoomCounters, row args[3] and column args[4]; what it counts is set ... |

### [slot_slide_and_event_jobs_f1.c](slot_slide_and_event_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Task_SlideModelSlotKeyframes` | A small task that slides one room model across the room along a set path, in two moves with a wait between, so the player sees it slide one way and then on ... |
| `Job_ReleaseCameraAndPlayerFlag` | Ends a job tidily: lets go of the room camera the job held (if it is still the one in use), frees our player to move again (reaction 0), clears the job's ... |
| `Job_PickOneOfTwoModels` | Decisions, Decisions (one of its room jobs): a choice between two models of the room |
| `Job_SpawnShotEffectAndLight` | Decisions, Decisions (job 14 of its list, D_00708230): at one of two set places (the script picks which), makes a shot (Shot_CreateFromItem, kind 2), effect ... |
| `Job_TurnRoomModelsAndBack` | Decisions, Decisions (job 15 of its list, D_00708230): turns some of the room's models one way while they sink, then back while they rise, with the room seen ... |

### [stand_player_job_f1.c](stand_player_job_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_StandPlayerThenSetFlag` | Below Freezing Point (job 2 of its list, D_006D65A0): makes our player stand at one of the set places (D_006D6660, picked by args[2]) facing its way (reaction ... |

### [task_pool_room_sound_and_camera_control.c](task_pool_room_sound_and_camera_control.c)

| Function | What it does |
|---|---|
| `Task_ResetPool` | Empties the list of 32 tasks (small programs that run every frame, such as a moving part of a room or a timed text) and marks every place in it free to use |
| `Task_Alloc` | Takes a free task from the 32, clears it and adds it to the tasks that run each frame: first in the running order when last is 0, else last |
| `Task_Free` | Ends a task: marks it unused, puts it back among the free ones and takes it out of the running order, so it stops running |
| `create_callback_task` | Starts a task (kind 5) that runs the step fn every frame for owner (an enemy, a room job or a room script command that wants something moved or timed) |
| `Job_ClearLargeRecords` | Clears a block of 1,984 bytes the room jobs use (D_003939E0; what it holds is not known yet), so nothing from the last room is left in it |
| `RoomSound_ClearData` | Clears the room's sound data (its sound areas, its sounds from set places, and its echo) and sets the echo's depth to its starting mark (0x80000000, which ... |
| `RoomSound_Load` | Reads the room's sound data f when a room is loaded: its sound areas (up to 32, each a box in the room with a sound number and a rank, the higher rank winning ... |
| `Plane_IsPointInFront` | Answers 1 when point p is on the front side of a flat surface (a "plane"): the one through point q that faces the way n points; else 0 |
| `SoundSource_BoxContainsPoint` | Answers 1 when point p, raised 10 game units, is inside sound area z's box (eight corners), testing it against each of the box's six faces in turn; 0 at the ... |
| `RoomSound_FindAtPoint` | Answers the sound number of the room at a place: that of the highest-ranked sound area whose box holds the place, else the room's own number (also when no ... |
| `Zone_FindKind1ById` | Finds the room's doorway zone (a zone of kind 1: an area of the room that leads somewhere else) with number id |
| `Shot_ResetPool` | Empties the list of 64 shots (bullets, thrown things and other moving hits) and marks every place in it free to use |
| `Enemy_HideAndSetResetCode` | Hides an enemy (not drawn) when it is placed, and sets its byte 0xC2B by its type (what the numbers do is not known yet; GiantBee_Init calls the same byte the ... |
| `Job_RunAndCleanAll` | Gives every room job its leaving step when a room is left or the game starts (Room_ClearForLeaving, Game_ClearAllSubsystems) |
| `Job_UnregisterDrawFunctions` | Takes the room jobs' two pieces of screen drawing off the screen (the choice cursor and the timer digits) and clears the job hooks (the record of which job ... |
| `Camera_ClearForcedCamera` | Ends any forced room camera when a room's work is cleared (Room_ClearWork): clears its time and the camera's override kind (D_003AEF75: which special way the ... |
| `Camera_ToggleOverride` | Switches the camera's override kind (which special way the camera is run; 0 is the normal choice of room cameras): kind 1 goes back to 0 (normal), any other ... |
| `Camera_ForceRoomCamera` | Shows the room from camera n and holds it there for v frames (30 a second; 0xFFFF holds it until it is let go): it marks the camera in use and sets the ... |
| `RoomCamera_ReleaseForced` | Lets go of the forced room camera: sets the override kind back to 0 (normal), clears the camera's in-use mark and its time, and lets the game pick the room ... |
| `RoomCamera_SetOverride` | Sets the camera's override kind (which special way the camera is run; 0 normal, 4 a forced room camera) to s, and starts the camera's own step again from 0 ... |
| `Zone_ResetPool` | Empties the list of 128 zones (the areas of a room where something happens when a character steps in) and marks every place in it free to use |
| `Room_ClearWork` | File 1's reset of the room work area (D_00470090) when the player goes into a room or a message scene starts, so nothing from the last room stays: the bindings ... |
| `SoundSlot_ResetPool` | Empties the list of 64 sound places (one for each sound playing from a thing in the room) and marks every place free to use |
| `Sound_StartFromBank` | Plays sound number id from one of the game's three sound lists (table 0, 1 or 2: gSoundDefsMain, gSoundDefsSecond, gSoundDefsThird; which sounds each holds is ... |

### [timer_draw_f1.c](timer_draw_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Timer_Draw` | Draws the scenario's countdown on the screen: minutes, seconds and hundredths, from the script timer its job names (the job's third flag picks which of two), ... |

### [trigger_zones.c](trigger_zones.c)

| Function | What it does |
|---|---|
| `Zone_Free` | Gives a zone back: marks its place among the room's 128 zones free and takes it out of the room's list of zones, so it no longer reacts |
| `Zone_IsNearCamera` | Answers 1 when a place, lifted 100 game units, is nearer the camera than the drawing distance picked by range (0 to 3: 20, 80, 180 or 300 game units), else 0 |
| `Zone_Alloc` | Takes a free zone from the room's 128, clears it and adds it to the room's list of zones: as the newest when at is 0, else as the oldest |
| `Zone_LoadRoomZones` | Makes the room's zones from its zone data when the room loads (the room loader calls it from its list of room parts, part 10) |
| `create_type84_proxy` | For a door zone (kind 0), makes the zone of kind 0x84 a character must be in to use the door: the door's box turned into the door model's own frame, its two ... |
| `create_inactive_type85_proxy` | For a kind-2 zone (a door a character touches), makes a helper zone of kind 0x85 that starts switched off: the same area, with its corners set 60 game units ... |
| `Zone_ResetKind5` | Switches a message zone (kind 5) off and clears its settings: shown more than once again, no message, no flag, no characters with their own message, no run of ... |
| `reproject_only_proxy_corners_one` | Was meant to move corners 1 and 2 of a lift or ladder zone (kind 6) with the zone's room model at room load (Zone_LoadRoomZones calls it) |
| `create_active_type80_proxy` | Makes the zone of kind 0x80 around an item lying in the room, where a player can pick it up: index is the item's place in the room's item list, c the four ... |
| `create_active_type81_proxy` | Makes the zone of kind 0x81 over a room object (a box or other thing a player can push or climb): c is the four corners of its area on the floor, bottom and ... |
| `create_active_type82_proxy` | Makes the zone of kind 0x82 on one side of a room object (side 0 or 1: which of the object's two sides is in the room's object data), where a player stands to ... |
| `create_active_type83_proxy` | Makes the zone of kind 0x83 on top of a room object, where a player climbs onto it |
| `Zone_RunKindCallback` | Runs what a zone does when a character steps into it: the step for its kind from the room's kinds 0 to 13 (a door, a message, a flag and the others), or for ... |
| `Zone_SetFlagOnEntry` | The kind-3 zone handler: when a player steps in, sets the flag the zone names (its low 9 bits) for the players it is for |
| `set_missing_session_flag` | Sets flag n if it is not set yet: when which is 0 an event flag (told to the other players), else a player flag of the first flag bank |
| `Zone_GetKind6Value` | Looks through the room's lift and ladder zones (kind 6) for the first one with number id whose own kind of spot is 2 or 6 (what these two mean is not known ... |
| `Zone_CreateKind86` | Makes a zone of kind 0x86 around the typewriter (where a player saves): a copy of the four corners in src, heights b (bottom) and c (top), switched on |
| `Zone_PlaceActorAtSide` | Stands a character at one end of a lift or ladder, as Zone_PlaceActorAtLift does, and also sets which way it goes through: door action 0x10 at the low end (the ... |
| `Zone_CheckLiftFloor` | Each frame while a character rides a lift or ladder, tells whether it has reached the end |

### [variant_e_motion_chain_f1.c](variant_e_motion_chain_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_variant_e_stand_sequence` | A crow plays three motions one after another (motions 0x11, 0x14 and 0x17 of its model; what each looks like is not known yet), each starting when the last one ... |
| `apply_variant_e_deltas` | Every frame for a crow (Crow_Update calls it), after the frame's pushes: works out its turn grid (its matrix: the grid of numbers that holds its place and ... |
| `probe_variant_e_forward` | A crow's look ahead while it flies: checks a straight line of length game units from the crow, along its upward tilt and its heading plus yawOffset (0x10000 is ... |

### [wait_for_player_then_link_sequence_f1.c](wait_for_player_then_link_sequence_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `wait_for_player_action_d7_d8_then_link` | A cocoon's wait (row 1 of its action list D_006D57B0, run every frame) |

### [weapon_load_and_gun_elevation.c](weapon_load_and_gun_elevation.c)

| Function | What it does |
|---|---|
| `Char_CanLoadWeapon` | Answers 1 when a character can reload the weapon in its item place slot now, else 0 |
| `Player_UpdateGunElevation` | File 1: tilts our player's gun up or down while it is raised, so the player can aim at things above or below |

### [zone_and_code_entry_jobs_f1.c](zone_and_code_entry_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Job_RunKind1ZoneForLocalPlayer` | Below Freezing Point (job 13 of its list, D_006D65A0): sends our player through the room's doorway zone number 0 (a zone of kind 1, where a door walk starts) |
| `DigitCode` | Gives the text code (Shift-JIS, the Japanese text code the screen uses) of a digit or letter for the code entry screen: the code of the first sign of its range ... |
| `CodeEntry_WriteCellsWithLetters` | Fills the four boxes of the code a player types at a lock (the four-digit or four-sign code entry) with their signs: digits 0 to 9 as full-width digits, 10 up ... |
| `Job_GiveEventToPlayer` | Below Freezing Point (job 19 of its list, D_006D65A0): picks which player an event happens to and sets its flags, then ends the same frame |

### [zone_proxy_and_fixed_pose.c](zone_proxy_and_fixed_pose.c)

| Function | What it does |
|---|---|
| `dispatch_first_proxy_outside_polygon` | Looks for the switched-on zone on top of room object number subKind (a zone of kind 0x83, where a player climbs onto the object) |
| `find_fixed_interaction_pose` | Looks for the last doorway zone (kind 1) with number id; answers 1 when there is one, else 0 |

### [zone_show_message_on_entry_f1.c](zone_show_message_on_entry_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zone_ShowMessageOnEntry` | The step of a message zone (kind 5): when our own player steps in, shows the zone's message for 60 frames (2 seconds) |

### [zone_start_door_walk_from_kind1_f1.c](zone_start_door_walk_from_kind1_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zone_StartDoorWalkFromKind1` | Zone kind 1, run when a character stands in a door's zone (trigger_zones.c): hands it its door: the door's id, the move for the zone's kind (D_006D6D70), its ... |

### [zone_start_reaction_on_touch_f1.c](zone_start_reaction_on_touch_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zone_StartReactionOnTouch` | Decides how a player or enemy that touches a room object's zone (kinds 2, 4, 5 and 6; kind 3 does nothing) reacts: ladder or door route when motionKind is ... |

Made by `tools/signs.py`.
