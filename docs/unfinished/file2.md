# File 2: functions that are left

185 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: camera

The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `RoomCam_ChooseAndUpdate` | `game` 00594F00 | 231 | [draft](../../src/game/camera/room_cameras.c#L687) | Chooses the room camera for this frame and points the game's camera with it |

## Game: combat

Hit shapes and damage.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `push_players_behind_wall` | `game` 006CE480 | 76 | [draft](../../src/game/combat/hit_shapes/push_walls.c#L82) | Holds the players back from the wall at actor wall->obj: a player with y below -870 is moved to 200 units before the actor's z when it has got past that point |
| `resolve_directed_angular_volume_contact_point_candidate` | `game` 006CDD10 | 274 | [overlap_tests.c](../../src/game/combat/hit_shapes/overlap_tests.c) | Its name says: resolve directed angular volume contact point |
| `resolve_body_overlap` | `game` 006CBFB0 | 297 | [draft](../../src/game/combat/hit_shapes/actor_pushing.c#L105) | Finds the registered actor of the kinds in `mask` that actor o (registered as entry i, with hit shape `shape`) overlaps most, and pushes the pair apart (push\_actor\_pair\_apart) when o is a character, ... |

## Game: effects

Smoke, sparks, blood and other effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006E75A0` | `game` 006E75A0 | 195 | [effect_release_and_spawn_jobs_f2.c](../../src/game/effects/effect_release_and_spawn_jobs_f2.c) | Calls Job\_Clear |
| `Effect_UpdateParentBoundFadeAndEmit` | `game` 00628200 | 213 | [effect_random_yaw_and_spinner_f2.c](../../src/game/effects/effect_random_yaw_and_spinner_f2.c) | Its name says: Effect UpdateParentBoundFadeAndEmit |
| `Effect_SampleTrackPose` | `game` 005641B0 | 223 | [draft](../../src/game/effects/effect_part_track_readers_f2.c#L52) | Reads where an effect's part is at the effect's frame |
| `func_00661AF0` | `game` 00661AF0 | 228 | [effect_parts_and_fragments_f2.c](../../src/game/effects/effect_parts_and_fragments_f2.c) | Called by Effect\_UpdateTimedParts. Calls Effect\_SampleTrackPose, Key\_Interpolate, Effect\_SampleTextureOffsets |
| `func_005B9E50` | `game` 005BE4A0 | 254 | [effect_on_floor_81_and_heights.c](../../src/game/effects/effect_on_floor_81_and_heights.c) | Calls Effect\_Free, Coll\_GetFloorHeight, Effect\_Spawn |
| `Effect_SpawnCharacterSplashes` | `game` 005BDFF0 | 298 | [draft](../../src/game/effects/effects.c#L178) | The splashes a character makes: for each of its bones in the table of splash bones (the effect's kind picks the set), one splash where the bone is in the water's band and one where it crosses the ... |
| `func_00561240` | `game` 00561240 | 301 | [effect_spawns_by_kind_f2.c](../../src/game/effects/effect_spawns_by_kind_f2.c) | Calls Grid\_ShortenSegment, Grid\_FirstTriangleHit, Effect\_Free |

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Enemy45_IsStrongerHit` | `game` 005E9A70 | 19 | [draft](../../src/game/enemies/zombie/zombie_f2.c#L987) | 1 when a type 45 enemy is in its light-hit reaction (action 3, step 0) and the new hit is harder than light (hitStrength 1 or 2); else 0 |
| `Enemy_DecayInterest` | `game` 00613B60 | 35 | [draft](../../src/game/enemies/targeting/targeting_f2.c#L270) | Lets an enemy's interest in one player, partner or enemy fade |
| `Zombie_ChooseStepByHomeDistance` | `game` 00684E60 | 53 | [zombie_door_f2.c](../../src/game/enemies/zombie/zombie_door_f2.c) | Its name says: Zombie ChooseStepByHomeDistance |
| `Enemy_RollWaitByDifficulty` | `game` 00611330 | 77 | [draft](../../src/game/enemies/targeting/targeting_interest_and_waits.c#L70) | Returns a random wait after a hit, in frames of game time (at least 1) |
| `func_006D0CA0` | `game` 006D0CA0 | 93 | [enemy_steps_and_timers_f2.c](../../src/game/enemies/enemy_steps_and_timers_f2.c) | Called by Thanatos\_StepStand. Calls Enemy\_IsRunHere, Enemy\_FindNextRouteDoorPose, Thanatos\_GetRoomFloorBand |
| `Zombie_ProbeAhead` | `game` 00683140 | 104 | [draft](../../src/game/enemies/zombie/zombie_thrown_off_f2.c#L545) | A zombie at a door checks what is in its way |
| `func_0054CF20` | `game` 0054CF20 | 109 | [regis_licker_anchor_task.c](../../src/game/enemies/regis_licker/regis_licker_anchor_task.c) | Calls Task\_Free |
| `Enemy58_BreakWithLightB` | `game` 006B5150 | 120 | [type_58_run_actions_f2.c](../../src/game/enemies/type_58/type_58_run_actions_f2.c) | Its name says: Enemy58 BreakWithLightB |
| `Enemy_UpdateAll` | `game` 006973F0 | 122 | [draft](../../src/game/enemies/placement/placement.c#L533) | Runs every enemy in the room for one frame |
| `func_00663560` | `game` 00674640 | 125 | [low_detail_zombie.c](../../src/game/enemies/low_detail_zombie.c) | Called by Room\_UpdateDoorsAndSwitches |
| `Route_FindNearestPoint` | `game` 005CE490 | 128 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Its name says: Route FindNearestPoint |
| `GiantBee_SetStepTimers` | `game` 006AA290 | 174 | [draft](../../src/game/enemies/giant_bee/giant_bee_actions.c#L77) | Sets the timers a step of action 1 starts with: timer1, its wait, and timer0, the flight heading or side to keep |
| `Zombie_WaitForEventThenLeave` | `game` 006807E0 | 179 | [draft](../../src/game/enemies/zombie/zombie.c#L1211) | Action 5, step 24: the zombie stands in its waiting motion (0x58, from a random frame 0 to 79) at its own speed until the event flag its set-up names (params[5]) is set; then it plays motion 0x25 or ... |
| `func_006F04C0` | `game` 006F04C0 | 199 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Called by Enemy\_WriteRouteMsg59, Enemy\_WritePlaceActionMsg60, Enemy\_WriteGoalStepMsg |
| `Enemy_RaiseInterest` | `game` 006137F0 | 211 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Its name says: Enemy RaiseInterest |
| `func_00683880` | `game` 00683880 | 219 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Actor\_StartFollowEffect, create\_three\_model\_works, read\_zone\_link\_endpoint |
| `Licker_StartReach` | `game` 005FEB20 | 225 | [licker_motion_and_heading_f2.c](../../src/game/enemies/licker/licker_motion_and_heading_f2.c) | Its name says: Licker StartReach |
| `func_005E68C0` | `game` 005E68C0 | 226 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Char\_FindPosePlace, Enemy45\_SetStep, Enemy45\_GoOnWithMotion |
| `func_00687210` | `game` 00687210 | 234 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Called by Zombie\_FallAction, Zombie\_FallActionFromStart, Zombie\_FallBySide. Calls Zombie\_HasAltBody, Char\_FindFloor |
| `func_005FD4D0` | `game` 005FD4D0 | 238 | [licker_steps_f2.c](../../src/game/enemies/licker/licker_steps_f2.c) | Called by func\_005F8070. Calls Grid\_ShortenSegment, Licker\_BuildMatrixAndMove |
| `func_006825F0` | `game` 006825F0 | 242 | [zombie_enemy45_f2.c](../../src/game/enemies/zombie/zombie_enemy45_f2.c) | Calls Zombie\_SetMotion, Actor\_AdvanceMotionTracks, Effect\_SpawnGlint |
| `func_00659040` | `game` 0066A440 | 243 | [g_mutant_swell_joints.c](../../src/game/enemies/g_mutant/g_mutant_swell_joints.c) | Called by func\_00666FE0. Calls Model\_SetPartRotation |
| `Zombie_SetWait` | `game` 00685AF0 | 280 | [draft](../../src/game/enemies/zombie/zombie_hit_and_wait.c#L305) | frames per game frame Sets the two waits a zombie counts down in its new step (timer and the second count unkC), by its action and step: for example 5 to 15 seconds on a route walk, 2 to 5 seconds in ... |
| `func_00629DC0` | `game` 00629DC0 | 298 | [scissortail_update.c](../../src/game/enemies/scissortail/scissortail_update.c) | Calls Scissortail\_ProbeNearestWall, Quat\_AlignToAxis, Coll\_GetFloorHeight |
| `func_00666FE0` | `game` 00666FE0 | 303 | [zombie_motion_events_f2.c](../../src/game/enemies/zombie/zombie_motion_events_f2.c) | Calls Enemy\_GetPlayerDistance, Enemy\_DecayKnockDown, GMutant\_NextStaggerMotion |
| `func_005ED090` | `game` 005ED090 | 306 | [enemy_dying_steps_f2.c](../../src/game/enemies/enemy_dying_steps_f2.c) | Calls Enemy\_BearingFromTarget, AlphaHunter\_ChangeMotionF2, Actor\_AdvanceMotionTracks |
| `func_005FCD30` | `game` 005FCD30 | 311 | [enemy_steps_and_timers_f2.c](../../src/game/enemies/enemy_steps_and_timers_f2.c) | Called by func\_005F8070. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `func_005B71A0` | `game` 005B71A0 | 364 | [perch_and_landing.c](../../src/game/enemies/crow/perch_and_landing.c) | Calls Crow\_SetMotion, Actor\_SetTrackRestartMarks, flGetHierarchySI |
| `Placement_LoadEnemyList` | `game` 00695FB0 | 383 | [draft](../../src/game/enemies/placement/placement_enemy_list.c#L140) | Loads the scenario's list of enemies and fills the room's record from it |
| `func_005B66F0` | `game` 005B66F0 | 391 | [crow_idle_and_take_off_f2.c](../../src/game/enemies/crow/crow_idle_and_take_off_f2.c) | Calls Actor\_AdvanceMotionTracks, Enemy\_PickTarget, Crow\_SetMotion |

## Game: game flow

Starting a game, changing rooms, event flags, record points, the results.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `MsgSet_LoadMoves` | `game` 005C46A0 | 42 | [draft](../../src/game/game_flow/game_setup/event_message_scene_f2.c#L57) | Copies up to 15 moves of character n's list into the character set of the same slot in the message and counts them, as a message (cutscene) is set up: each move is two numbers (unk6 and unk8 of its ... |
| `configure_scene_actor` | `game` 005C4F30 | 98 | [draft](../../src/game/game_flow/game_setup/event_message_scene_f2.c#L102) | Gets a character ready to act in a message (cutscene): copies the player whose character matches (or marks the character set new when none does), hands the character to the cutscene (its action 6, ... |
| `func_00598D10` | `game` 00598D10 | 147 | [door_zones.c](../../src/game/game_flow/door_zones.c) | Called by Zone\_ContainsCharacter |
| `func_00598990` | `game` 00598990 | 221 | [door_zones.c](../../src/game/game_flow/door_zones.c) | Calls Zone\_GetCentre, set\_missing\_session\_flag |
| `func_005C10C0` | `game` 005C10C0 | 258 | [message_data.c](../../src/game/game_flow/messages/message_data.c) | Called by MsgPlay\_End, Msg\_PlayQueued. Calls Effect\_FreeAllInList, Msg\_ClearActors, Npcs\_ReleaseModels |
| `Msg_ReserveCharacters` | `game` 005C48F0 | 308 | [draft](../../src/game/game_flow/messages/message_actors_f2.c#L198) | File 2's copy: chooses the characters of a message (cutscene) as it starts (File 2's func\_005BF950, not named yet and still in the original machine code, calls it): each set entry of kind 0 (a fixed ... |
| `func_005BF950` | `game` 005C4160 | 336 | [event_messages.c](../../src/game/game_flow/game_setup/event_messages.c) | Called by Msg\_LoadResources. Calls Msg\_ReserveCharacters, Msg\_ReleasePlayerModels, Char\_SetFormAndCostume |
| `func_005CFFF0` | `game` 005CFFF0 | 427 | [screen_pictures.c](../../src/game/game_flow/room_change/screen_pictures.c) | Called by GameTask\_RunPhase. Calls GamePhase\_Enter, func\_005D06A0 |
| `func_005D06A0` | `game` 005D06A0 | 485 | [screen_pictures.c](../../src/game/game_flow/room_change/screen_pictures.c) | Called by func\_005CFFF0. Calls GamePhase\_Enter, ErrorPicture\_Load, ErrorPicture\_Draw |

## Game: items

Items in the room and in the inventory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_0061FFC0` | `game` 0061FFC0 | 57 | [draft](../../src/game/items/items_f2.c#L167) | Starts the character's step for using one of a few special items, by the item: the coin (0x193) starts step 0xB6 (two animations one after the other, Actor\_EnterStepB6); the time bomb (0xA0) and the ... |
| `Item_CombineRoomAndHeld` | `game` 005C8BB0 | 196 | [draft](../../src/game/items/item_actions/item_actions_take_confirmed.c#L195) | Combines the room item item with the carried item held (owner: the player who had the room item, number + 1) |
| `swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate` | `game` 005C9280 | 249 | [item_actions_give_and_take.c](../../src/game/items/item_actions/item_actions_give_and_take.c) | Its name says: swap owned resource contents with peer claims and authority reporting |
| `pickup_confirmation_ui_service` | `game` 005C8600 | 253 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: pickup confirmation ui service |
| `func_00631EE0` | `game` 00631EE0 | 259 | [item_use_steps_f2.c](../../src/game/items/item_use_steps_f2.c) | Called by update\_held\_item. Calls Player\_StartVibration, Light\_SpawnFlash, Effect\_SpawnAtBoneByKind |
| `consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate` | `game` 005C9CE0 | 323 | [item_actions_f2.c](../../src/game/items/item_actions/item_actions_f2.c) | Its name says: consume actor content one nine eight with parameterized instance paths |
| `func_005C79B0` | `game` 005C79B0 | 329 | [item_pair_action.c](../../src/game/items/inventory/item_pair_action.c) | Calls Item\_GetCombineKind, Item\_FindPairAction, Char\_SaveStart |
| `Char_ThrowHeldItem` | `game` 005C9740 | 359 | [item_actions_f2.c](../../src/game/items/item_actions/item_actions_f2.c) | Its name says: Char ThrowHeldItem |

## Game: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `select_hit_response_motion` | `game` 005A6EE0 | 89 | [draft](../../src/game/not_sorted_yet/prompt_jobs_and_helpers.c#L976) | Picks the motion a character plays when it is hit, so it does not jerk the same way twice running |
| `func_00544E90` | `game` 00544E90 | 116 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by Effect\_UpdateHeldSpray, func\_005AF2E0. Calls Effect\_AllocForId, Effect\_SelectVariant, Effect\_FindDefinition |
| `func_005AF2E0` | `game` 005AF2E0 | 138 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Called by func\_00631EE0, func\_006B3030. Calls Effect\_SpawnStandard, Effect\_SetTint, func\_00544E90 |
| `tick_FB7_three_explicit_yaw_alignment_and_control_request_completion_candidate` | `game` 005930B0 | 146 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Its name says: tick FB7 three explicit yaw alignment and control request completion |
| `Shot_FlyStraightThenReplace` | `game` 00553A30 | 170 | [pose_works_rise_and_fall.c](../../src/game/not_sorted_yet/pose_works_rise_and_fall.c) | Its name says: Shot FlyStraightThenReplace |
| `func_00548520` | `game` 00547EE0 | 179 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by Pose\_LaunchArc, tick\_upward\_falling\_pose\_work, Shot\_StepDropBelowFloor. Calls Coll\_GetFloorHeight, Effect\_SpawnStandard, Effect\_InitScaledAndTinted |
| `func_005B0DC0` | `game` 005B0DC0 | 195 | [actor_bursts_and_glints.c](../../src/game/not_sorted_yet/actor_bursts_and_glints.c) | Called by Job\_RunSwitchedLamps, func\_005B2C80. Calls Effect\_AllocForId, Effect\_SelectVariant |
| `RoomCamera_UpdateOverride` | `game` 00594BD0 | 204 | [draft](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c#L965) | Every frame of play (Game\_UpdateFrame): runs the room camera's special view, if one is asked for, then picks the normal room camera |
| `Char_GetStrideFrame` | `game` 005A7EC0 | 204 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1279) | The frame a switch to motion (0x2003, 0x2005, 0x2010, 0x2013) starts on, keeping the stride's phase from the current one; else Char\_MapFrameToMotion's |
| `func_00547AA0` | `game` 00547460 | 208 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by Effect\_StartWithNoMotion. Calls Effect\_SampleTrackPose, Eff\_SamplePieceChannels, Effect\_StartSplashOnFloorHit |
| `Enemy_RunKnockbacks` | `game` 0057C370 | 212 | [draft](../../src/game/not_sorted_yet/enemy_messages_knockback_and_motions.c#L280) | Each frame, runs an enemy's two knockbacks: a hit makes a body part jolt back, then ease straight again |
| `Char_FindEnemyInView` | `game` 006328D0 | 216 | [draft](../../src/game/not_sorted_yet/character_common_work.c#L103) | Finds the nth enemy a character can see, nearest first, or nothing (NULL) |
| `spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate` | `game` 005AF680 | 221 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: spawn contact style effect group with special resources and mutable position |
| `CollisionProxy_LoadRoomRecords` | `game` 005975C0 | 224 | [draft](../../src/game/not_sorted_yet/collision_proxies_f2.c#L82) | Builds one collision stand-in for each record in the room's list of them |
| `Effect_UpdateRoomMotionTrack` | `game` 00548370 | 229 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Its name says: Effect UpdateRoomMotionTrack |
| `solve_two_link_model_constraint` | `game` 005A5A20 | 239 | [draft](../../src/game/not_sorted_yet/model_bones_and_leg_chains.c#L175) | Bends a two-bone chain (a leg: thigh and shin) so its end, the foot, reaches the target point (`tgt`, at 0xAC) |
| `spawn_table_counted_directional_type19_effect_burst_candidate` | `game` 005B09F0 | 241 | [actor_bursts_and_glints.c](../../src/game/not_sorted_yet/actor_bursts_and_glints.c) | Its name says: spawn table counted directional type19 effect burst |
| `create_type84_proxy` | `game` 0059C120 | 243 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L349) | For a door zone (kind 0), makes the zone of kind 0x84 where a character must stand to use the door |
| `Zone_Trigger` | `game` 005AE270 | 264 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1456) | Sets off the trigger zone that a character or enemy of the given kind steps into at a position (the first by its order number, within 200 units below to its bottom); r is the reach for the round zones |
| `query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate` | `game` 0054C1C0 | 271 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Its name says: query grid a radius contact with fixed two by two neighborhood |
| `func_005510C0` | `game` 00550110 | 272 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Called by Char\_FindPosePlace |
| `func_005B22E0` | `game` 005B22E0 | 277 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | Called by Effect\_SpawnContactByKind, Effect\_HitOnRandomBodyPart. Calls Effect\_Spawn, Light\_SpawnFlashAtPos |
| `construct_two_link_constraint_frames` | `game` 005A5DE0 | 279 | [draft](../../src/game/not_sorted_yet/model_bones_and_leg_chains.c#L299) | Sets up a two-bone chain (a leg) on bones b0, b1 and b2 (hip, knee and foot) from how the model stands now: the two bone lengths, how each bone sits against the line from hip to foot (so the bend ... |
| `func_005534E0` | `game` 00552F50 | 299 | [pose_works_rise_and_fall.c](../../src/game/not_sorted_yet/pose_works_rise_and_fall.c) | Called by Shot\_Update. Calls Sound\_StartFromBank, Actor\_AddRotatedVelocity, Coll\_GetFloorHeight |
| `func_006B3030` | `game` 006B3030 | 305 | [enter_steps_and_enemy_frames_f2.c](../../src/game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c) | Calls Char\_IsAvailableToEnemy, Actor\_IsPlayerInClearLine, Vec\_RotateByAngles |
| `func_005A7050` | `game` 005A7050 | 311 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Called by Char\_StepAim, Char\_StepFire, Char\_StepAimMotion. Calls Char\_StartMotion, Char\_GetMotionSet, Actor\_StartTrackOfBank |
| `update_child_resource65_delay_follow_and_detach_work_candidate` | `game` 0054EBE0 | 312 | [bone_follow_effects_f2.c](../../src/game/not_sorted_yet/bone_follow_effects_f2.c) | Its name says: update child resource65 delay follow and detach work |
| `func_00553460` | `game` 00553460 | 314 | [item_and_owner_effects.c](../../src/game/not_sorted_yet/item_and_owner_effects.c) | Called by Shot\_Update. Calls Coll\_GetFloorHeight, create\_shot, Light\_SpawnFollowFlash |
| `Contact_SweepCone` | `game` 005AD9E0 | 315 | [contact_sweep_tracked_point.c](../../src/game/not_sorted_yet/contact_sweep_tracked_point.c) | Its name says: Contact SweepCone |
| `Item_SelectUseAction` | `game` 00557160 | 326 | [weapon_load_and_gun_elevation.c](../../src/game/not_sorted_yet/weapon_load_and_gun_elevation.c) | Its name says: Item SelectUseAction |
| `func_005A5000` | `game` 005A5000 | 326 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | Called by Char\_StartMotion, Char\_StartMotionRef, Char\_BlendTwoMotions. Calls Char\_UnpackMotionRef, Char\_OrMotionTrackEvents, Char\_GetMotionSet |
| `func_005A8320` | `game` 005A8320 | 326 | [char_motion_and_held_item_f2.c](../../src/game/not_sorted_yet/char_motion_and_held_item_f2.c) | Called by Char\_StepAimWhileWalking. Calls Char\_GetMotionLoopFrame, Char\_GetMotionRef, Actor\_SetTrackRestartMarks |
| `func_0059CC00` | `game` 0059CC00 | 402 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Calls Char\_StepStruckF2, Char\_KillAndDropItems, Char\_StartStanding |
| `SoundSource_BoxContainsPoint` | `game` 00545DB0 | 412 | [draft](../../src/game/not_sorted_yet/task_pool_room_sound_and_camera_control.c#L495) | Answers 1 when the point p, raised 10 game units, is inside a sound area's box (z: eight corners, six sides), else 0 |
| `func_00595EB0` | `game` 00595EB0 | 416 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Called by RoomCam\_ChooseAndUpdate. Calls UnitNormalVectorCCW, Plane\_IsPointInFrontF2 |
| `func_005B2C80` | `game` 005B2C80 | 491 | [actor_linked_effects_f2.c](../../src/game/not_sorted_yet/actor_linked_effects_f2.c) | Called by Job\_ShowDoorBlows, Effect\_SpawnFromRequest, Job\_ShowDoorBlowsB. Calls Effect\_StartTurnedDelayed, Effect\_SpawnStandard, Effect\_SpawnRolledFragment |

## Game: other characters

Characters the computer plays.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006F89F0` | `game` 006F89F0 | 62 | [draft](../../src/game/other_characters/scripted_jobs/scripted_jobs_f2.c#L115) | File 2: one phase of the scripted character's job: walks the character (way 1) to one of two set places ((7830, 1500, 3550), or in room 0x41 (13955, 400, 3480), which also sets its status bit 0x4000; ... |
| `Npc67_WalkToSpot` | `game` 006B4800 | 70 | [draft](../../src/game/other_characters/commands/npc_model_0x67_walk_f2.c#L52) | File 2: phase 1 of NPC model 0x67's room 0x16 scene (room 22), every frame: the character walks (way 1, unless it is held: status bit 0x08000000, a scripted action running) to a set place (D\_006FD8E0) |
| `func_006CA7A0` | `game` 006CA7A0 | 178 | [npc_models_0x65_0x67_f2.c](../../src/game/other_characters/commands/npc_models_0x65_0x67_f2.c) | Called by Npc65\_RunScenarioScript. Calls Npc\_WalkTo, Char\_GetDistance |

## Game: player

The players' characters: moving, getting hurt, struggling free, pushing things.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00661020` | `game` 00661020 | 22 | [draft](../../src/game/player/player_near_misses_f2.c#L175) | A room script op (one instruction of a room's script): sets one yes-or-no mark (number `bit`) of one area of the room state (the bytes of gGame from 0xCE, one per area; area counted from 1, and 0 is ... |
| `func_0070D990` | `game` 0070D990 | 49 | [draft](../../src/game/player/player_20_f2.c#L153) | Draft (does not rebuild the original yet) |
| `admit_item_action_24_and_put_away_hand` | `game` 0063D220 | 52 | [draft](../../src/game/player/player_11.c#L148) | Starts the "use item" pose (action 1, step 0x24, motion kind 0x15) with the room item in slot: the character puts the item away first if it holds it, and the server gets the notice (kind 2, ... |
| `func_007101B0` | `game` 007101B0 | 64 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0060F7C0. Calls Enemy44\_HurtFirstPart, Enemy44\_StartGlowChange, Enemy44\_StartTrackMotion |
| `interpolate_position_smooth` | `game` 00639B90 | 87 | [draft](../../src/game/player/player_32_f2.c#L566) | Gives the point a fraction x / y of the way from from to to, eased so the move starts and ends gently |
| `func_0055F9D0` | `game` 0055F9D0 | 88 | [player_3.c](../../src/game/player/player_3.c) | Called by Char\_LookUpMotionVariant, Char\_LookUpMotionVariantEntry |
| `Vec3_BlendSpeedingUp` | `game` 00639CF0 | 88 | [draft](../../src/game/player/player_32_f2.c#L597) | The same as interpolate\_position\_smooth, eased so the move starts slowly and ends fast |
| `choose_step_3_or_4_by_chance_or_frames` | `game` 0055B8B0 | 94 | [draft](../../src/game/player/player_39_f2.c#L106) | File 2's draft of the timed button press of step 0xBE (File 1's, also a draft, is in player\_start\_action\_steps.c) |
| `Char_GetStepTo` | `game` 00637970 | 118 | [draft](../../src/game/player/player.c#L1599) | Works out the step a frame that brings a character to a place over a number of frames |
| `Claim_SendChanges` | `game` 006607E0 | 129 | [draft](../../src/game/player/player_4.c#L1012) | Once a frame: keeps the room marks in step with the other players' machines |
| `func_00569C90` | `game` 00569C90 | 134 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Actor\_PlayMotionOnAllTracks, Enemy12\_ReachForHead, Sound\_StartFromBank |
| `Char_DoZoneAction` | `game` 00623C40 | 135 | [draft](../../src/game/player/movement/action_checks.c#L567) | Does the action of a door or zone the character asked for (doorPending, doorAction): starts the step that the game's table of zone actions gives for that action and for b |
| `compose_related_actor_pair_node0d_pose_correction_from_timer_candidate` | `game` 0060F090 | 153 | [char_action_steps_f2.c](../../src/game/player/char_action_steps_f2.c) | Its name says: compose related actor pair node0d pose correction from timer |
| `Char_StepFaceMotions` | `game` 00653100 | 173 | [player_3.c](../../src/game/player/player_3.c) | Its name says: Char StepFaceMotions |
| `Char_SendOwnUpdate` | `game` 0065DB60 | 175 | [send_char_update.c](../../src/game/player/send_char_update.c) | As in the other game: (Online) tells the other players' machines what our own character is doing |
| `Char_UpdateFace` | `game` 005F64A0 | 188 | [draft](../../src/game/player/player.c#L1429) | Moves a character's face for the frame: picks the face list that fits its look (character, costume, zombie form or worn model), moves Cindy's hanging bones where they apply, turns the eyes and joins ... |
| `func_0055DA90` | `game` 0055DA90 | 189 | [player_action_30_descriptors.c](../../src/game/player/player_action_30_descriptors.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta` | `game` 0055F170 | 194 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Its name says: bind primary whole model motion with frame blend flags and initial root delta |
| `func_0063E650` | `game` 0063E650 | 200 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by nudge\_actor\_by\_surface\_offset. Calls GridRecord\_GetPosition, Dir\_ToBits |
| `MotEvent_Effect` | `game` 0056B150 | 202 | [draft](../../src/game/player/motion_events/motion_events_footsteps_and_sounds.c#L245) | An effect event |
| `blend_six_face_matrix_banks_and_rebuild_basis_candidate` | `game` 006533C0 | 217 | [player_3.c](../../src/game/player/player_3.c) | Its name says: blend six face matrix banks and rebuild basis |
| `TentacleTip_PlayMotionEvents` | `game` 005F7A10 | 233 | [player.c](../../src/game/player/player.c) | Its name says: TentacleTip PlayMotionEvents |
| `func_005F8070` | `game` 005F8070 | 243 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Enemy\_MeasureTargetDistance, Licker\_GetHeadingToPoint, Enemy\_DecayKnockDown |
| `func_005F8440` | `game` 005F8440 | 243 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Licker\_ProbeSurfaces, Quat\_AlignToAxis, Licker\_ClearLookHistory |
| `func_00544990` | `game` 00544990 | 257 | [player_15.c](../../src/game/player/player_15.c) | Called by Hit\_SweepLine. Calls trace\_contact\_surface, Grid\_FirstTriangleHit, Coll\_PutOnFloor |
| `func_005F7600` | `game` 005F7600 | 259 | [player.c](../../src/game/player/player.c) | Called by Char\_UpdateFace. Calls hit\_cap\_pk, Coll\_SphereCapsule |
| `func_00636CB0` | `game` 00636CB0 | 259 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Called by consume\_actor\_content\_one\_nine\_eight\_with\_parameterized\_instance\_paths\_candidate. Calls Item\_GetWeaponKind |
| `func_0060E6C0` | `game` 0060E6C0 | 265 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate` | `game` 00643D20 | 290 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one state5f anchor motion and model root compensation |
| `Char_TiltToGround` | `game` 00639500 | 309 | [draft](../../src/game/player/player.c#L2483) | Leans a character's body to fit a sloping floor, or to lie flat on it (Jim's lie-down and the like; action flag 1 turns it on) |
| `func_00600A70` | `game` 00600A70 | 313 | [commands_f2.c](../../src/game/player/commands/commands_f2.c) | Called by Npc67\_EndRoute, Npc65\_EndRoute, func\_006A09D0. Calls Char\_FindPosePlace, Npc\_QueueTransitionMessage, Npc\_SetAction |
| `evaluate_timeline_pose_as_single_key_or_quadratic_position_and_degree_angles` | `game` 005444A0 | 316 | [player_15.c](../../src/game/player/player_15.c) | Its name says: evaluate timeline pose as single key or quadratic position and degree angles |
| `Char_GetTurnSpeed` | `game` 00632DA0 | 326 | [draft](../../src/game/player/player.c#L4346) | How far the character turns this frame (0x10000 is a full turn) |
| `func_0062B8A0` | `game` 0062B8A0 | 332 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Scissortail\_StartMotion, Actor\_SetTrackRestartMarks, Sound\_StartFromBank |
| `func_0063F060` | `game` 00645860 | 347 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_SetStopStatus |
| `Char_StepDoor` | `game` 006434F0 | 376 | [draft](../../src/game/player/player.c#L5595) | Goes through a door: the character gets to the door's spot, plays the door's animation while the door opens, and fades out for the room change |
| `instantiate_table_driven_render_effect_or_delayed_effect_spawner` | `game` 00661170 | 396 | [char_hits_bleeding_and_head_turn_f2.c](../../src/game/player/char_hits_bleeding_and_head_turn_f2.c) | Its name says: instantiate table driven render effect or delayed effect spawner |
| `Face_UpdateEyes` | `game` 005F6790 | 444 | [draft](../../src/game/player/player.c#L978) | Turns the eyes of a character's face so they look ahead, moving a little with the head (up to four eyes or pairs, each a chain of bones) |
| `func_00628FB0` | `game` 00628FB0 | 446 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls Light\_SpawnActionFlash, create\_orange\_light\_task, Eff\_SampleChildTrack |
| `func_00608D70` | `game` 00608D70 | 489 | [shoulder_partner.c](../../src/game/player/shoulder_partner.c) | Calls Char\_GetLinked, Char\_TakeMotionChange, Char\_SaveStart |

## Game: rooms

Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006E4290` | `game` 006E4290 | 63 | [room_model_and_choice_jobs_f2.c](../../src/game/rooms/room_model_and_choice_jobs_f2.c) | Calls Effect\_SpawnWithFloorMark, Effect\_SpawnWithCounter, Job\_Clear |
| `Coll_TriangleCounts` | `game` 005F3070 | 96 | [draft](../../src/game/rooms/collision/collision.c#L200) | Whether wall triangle t counts for this test: 1 yes, 0 no |
| `Switch_StartFromZone` | `game` 00691910 | 131 | [draft](../../src/game/rooms/rooms_route_cursor.c#L602) | Sets switch n at rest at the start of the program its door zone's direction picks, when the room's saved state marks switch n (its bit in the room's third column of door bits) |
| `Coll_SweepCrossesPlane` | `game` 005F25F0 | 133 | [draft](../../src/game/rooms/collision/collision.c#L650) | Whether moving ball s goes through the flat of a wall (the plane through point p facing n), and where |
| `Route_PickPointNearby` | `game` 005CE240 | 143 | [rooms_route_search.c](../../src/game/rooms/rooms_route_search.c) | Its name says: Route PickPointNearby |
| `func_006FADD0` | `game` 006FADD0 | 148 | [room_door_and_choice_jobs_f2.c](../../src/game/rooms/room_door_and_choice_jobs_f2.c) | Calls Job\_Clear |
| `func_0068BF70` | `game` 0068BF70 | 157 | [world_position_to_grid_cell_f2.c](../../src/game/rooms/objects/world_position_to_grid_cell_f2.c) | Called by Char\_StepClimbOntoRoomModel. Calls Grid\_GetPos |
| `Coll_PushOutVector` | `game` 005F5160 | 163 | [draft](../../src/game/rooms/collision/collision.c#L938) | The push that moves ball s off wall touch number k: out gets it; 1 when there is one, 0 when not |
| `func_0058E6A0` | `game` 0058E6A0 | 190 | [climb_and_press_jobs_f2.c](../../src/game/rooms/climb_and_press_jobs_f2.c) | Calls Claim\_RequestOrRelease, Actor\_QueueReaction, classify\_timed\_claim\_slot\_against\_local |
| `func_0070AE60` | `game` 0070AE60 | 194 | [enemy_set_routes_f2.c](../../src/game/rooms/enemy_set_routes_f2.c) | Calls bind\_model\_slot\_to\_pose, Model\_ClearSlotFlag, Task\_Free |
| `collision_proxy_consume_query_or_destroy_inventory_content_and_publish_flag_candidate` | `game` 0059A430 | 226 | [zone_flag_and_reaction_f2.c](../../src/game/rooms/zone_flag_and_reaction_f2.c) | Its name says: collision proxy consume query or destroy inventory content and publish flag |
| `func_00690E30` | `game` 00690E30 | 266 | [door_first_pose_f2.c](../../src/game/rooms/door_first_pose_f2.c) | Called by Actor\_StartDoorModelProgram. Calls Room\_FindModelIndex, bind\_model\_slot\_to\_pose |
| `func_006900C0` | `game` 006900C0 | 279 | [lights.c](../../src/game/rooms/lights/lights.c) | Calls ItemActor\_UpdateHeldOrRoom, interpolate\_key\_pairs\_and\_mark\_end |
| `Switch_RunAnimation` | `game` 00690680 | 297 | [draft](../../src/game/rooms/rooms_route_cursor.c#L423) | Moves one of the room's switches (a door, a lift) a frame along its curve |
| `func_006B2460` | `game` 006B2460 | 297 | [rooms_route_lists.c](../../src/game/rooms/rooms_route_lists.c) | Called by run\_underbelly\_enemy\_set\_operation, run\_desperate\_times\_enemy\_set\_operation, func\_00545410. Calls EnemySet\_FindRouteList, EnemySet\_Respawns, Route\_RoomsEitherSide |
| `Lights_Init` | `game` 0068C820 | 341 | [draft](../../src/game/rooms/lights/lights.c#L114) | Sets up the scene's lighting and fog to the game's starting values, and empties the room's light lists |
| `func_0055A470` | `game` 0055A470 | 365 | [ask_and_answer_jobs_f2.c](../../src/game/rooms/ask_and_answer_jobs_f2.c) | Calls Actor\_QueueReaction, Prompt\_ShowMessage, PlayerFlag\_Put |
| `Coll_SweepSphereContacts` | `game` 005F33D0 | 427 | [draft](../../src/game/rooms/collision/collision.c#L499) | Tests a moving character, as a ball of radius r going from "from" to "to", against the walls, and works out the push that keeps it out of them |
| `func_0068F4A0` | `game` 0068F4A0 | 451 | [lights_drafts_f2.c](../../src/game/rooms/lights/lights_drafts_f2.c) | Called by Msg\_Play. Calls Coll\_GetFloorSubKind |

## Game: scripts

The scripts that run a room's events.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Script_RemoveNpc` | `game` 0066EF90 | 38 | [draft](../../src/game/scripts/scripts_f2.c#L638) | Room script op 0x8E: takes NPC args[0] (200 and up: one of the room's own) out of the room |
| `Script_RunForAllPlayers` | `game` 006D6FE0 | 177 | [draft](../../src/game/scripts/scripts_room_script_online.c#L145) | Runs room script thread t (Script\_RunThread calls it) |
| `task_slide_door_slot_along_z` | `game` 00692020 | 210 | [draft](../../src/game/scripts/scripts_20_f2.c#L105) | A task that slides a door's model along its own front-back line on a scripted curve: each frame (twice in normal play, when the half-rate setting gOptions.halfRate is set, since the curves count 60 ... |
| `render_registered_timer_digits_or_pulsing_status_glyph_candidate` | `game` 0058EEE0 | 341 | [room_script_instructions.c](../../src/game/scripts/room_script_instructions.c) | Its name says: render registered timer digits or pulsing status glyph |

## Game: sound

Sound effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006ACB10` | `game` 006ACB10 | 236 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls Enemy\_MeasureTargetDistance, GiantSpider\_GetYawToPoint, Enemy\_DecayKnockDown |
| `select_interaction_response_code_from_actor_policy_and_contact_candidate` | `game` 0057A8E0 | 475 | [enemy_motion_sounds_f2.c](../../src/game/sound/enemy_motion_sounds_f2.c) | Its name says: select interaction response code from actor policy and contact |

## Game: talk

Spoken lines and when they are said.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Speech_Update` | `game` 00694DE0 | 395 | [draft](../../src/game/talk/speech/speech.c#L1091) | Every frame (from Speech\_UpdateAll), plays speech s on screen on channel ch (0 our own player's; 1 the others', one line lower): each line of its text fades in over 8 frames (about a quarter of a ... |

## Game: weapons

Weapons and ammunition: a character aiming, firing, firing again and putting the weapon away.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_005A7750` | `game` 005A7750 | 271 | [aim_pose_and_combo_f2.c](../../src/game/weapons/aim_pose_and_combo_f2.c) | Called by Char\_StepAimWhileWalking. Calls Char\_GetMotionRef, Char\_GetMotionSet, Actor\_StartTrackOfBank |

## Menus: inventory map and files

The inventory screen, the item box, the map, the file reader and item messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `store_position_record` | `game` 006C9570 | 76 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Its name says: store position record |
| `find_floor_of_room` | `game` 006B8130 | 78 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L604) | Finds which floor of the map a room is on, given a height y (game units): it looks only at floors lower than the floor above y, and gives the first of them whose parts include the room |
| `mark_room_seen` | `game` 006BAF10 | 89 | [draft](../../src/menus/inventory_map_and_files/files_and_map_3.c#L204) | Marks a room as seen on the map (reloading the map first when it is loaded) and marks every door mark of the room's groups |
| `ItemMenu_FillCells` | `game` 006BDB50 | 157 | [item_notices_f2.c](../../src/menus/inventory_map_and_files/item_notices_f2.c) | Its name says: ItemMenu FillCells |
| `append_item_icon_sprite` | `game` 006B88A0 | 192 | [draft](../../src/menus/inventory_map_and_files/item_icon_packets.c#L141) | Adds the drawing commands of an item icon: a copy order that sends its picture to the graphics chip, then one picture drawn scaled to the screen's width (640 dots in the game's own measure) and ... |
| `gameplay_ui_update_dispatch` | `game` 006BBDC0 | 192 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L948) | Runs the in-game menu for one frame during play: reads the pad, updates the virus meter, then acts on the open page (see the file's top) |
| `append_map_tile_sprite_packet_from_cached_uv_and_draw_state_candidate` | `game` 006B8F20 | 220 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Its name says: append map tile sprite packet from cached uv and draw state |
| `func_006B6110` | `game` 006B6110 | 224 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by open\_map\_view. Calls append\_palette\_uploads, append\_map\_psm4\_texture\_upload\_reference |
| `place_inventory_cursor` | `game` 006BE460 | 266 | [draft](../../src/menus/inventory_map_and_files/item_screen_f2.c#L249) | Works out where the item cursor of a player's slot sits on the item screen: the cell for the player's place among the other players in the room, then the cells laid two to a row (a full-width item ... |
| `func_006AE420` | `game` 006BDE70 | 302 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Called by pickup\_confirmation\_ui\_service, GamePhase\_RunPlay, gameplay\_ui\_update\_dispatch. Calls close\_status\_menu, hide\_virus\_meter, load\_item\_message\_files |
| `Menu_LoadPlayerItems` | `game` 006BD3C0 | 305 | [item_icon_packets.c](../../src/menus/inventory_map_and_files/item_icon_packets.c) | Its name says: Menu LoadPlayerItems |
| `init_files_background` | `game` 006B5960 | 309 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L175) | Sets the files page's background up from its picture: 16 colour tables (palettes: the lists of colours a picture's dots pick from) after the picture, two lists of copy orders after them that send ... |
| `func_006B5B60` | `game` 006C5750 | 347 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by draw\_inventory\_screen. Calls draw\_ui\_sprites, ItemScreen\_DrawPlayerItems |
| `func_006AA210` | `game` 006B9B10 | 415 | [files_background_f2.c](../../src/menus/inventory_map_and_files/files_background_f2.c) | Called by queue\_menu\_background. Calls append\_background\_sprite, write\_background\_scroll\_uv |
| `func_006B4C70` | `game` 006C47F0 | 431 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by draw\_inventory\_screen. Calls is\_item\_page\_ready, item\_shows\_count, is\_countable\_item |

## Online: game session, keeping players in step

Telling the other players of an online game what happens here, and acting on what they tell.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Char_PickPlayerToHelp` | `game` 00625420 | 126 | [draft](../../src/online/game_session/keeping_players_in_step/online.c#L171) | Picks a player within 100 game units that this character can help: one standing, walking or in motion kind 3 who is in danger or dying |

## Libraries: engine

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `mwPlyFxGetLumiPrm` | `main` 00161BA0 | 28 | [draft](../../libraries/cri/sofdec/mwsfsfx_scan3.c#L52) | Gives how a movie is made see-through by brightness: the two brightness limits (0 to 255), and whether it is the "dark is solid" way (1) or not (0) |
| `memcpy` | `main` 00107AB8 | 44 | [libc_125660.c](../../libraries/open_source/newlib/libc_125660.c) | Its name says: memcpy |
| `memmove` | `main` 00107B68 | 65 | [draft](../../libraries/open_source/newlib/newlib_2.c#L40) | Copies bytes from one place to another, safely even when the two areas overlap (the C library's memmove) |
| `Sofdec_latch_first_picture_offset` | `main` 0016EEF0 | 66 | [draft](../../libraries/cri/sofdec/sfmpv_scan5.c#L367) | Records, once, how far the first picture to be shown lies from the track's start |
| `func_001840A8` | `main` 001840A8 | 157 | [draft](../../libraries/sony/not_identified/func_002B8260_f2.c#L36) | Looks for a name in one folder of a memory card, reading the folder a block (1,024 bytes, two entries) at a time |

Made by `tools/todo.py`.
