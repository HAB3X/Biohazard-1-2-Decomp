# File 1: functions that are left

255 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: camera

The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `RoomCam_ChooseAndUpdate` | `game` 0058E7B0 | 228 | [draft](../../src/game/camera/room_cameras.c#L687) | Chooses the room camera for this frame and points the game's camera with it |
| `RoomCam_IsPlayerInside` | `game` 0058F720 | 418 | [draft](../../src/game/camera/room_cameras.c#L346) | Tells whether our player's character stands inside a camera's zone |

## Game: combat

Hit shapes and damage.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `push_players_behind_wall` | `game` 006BE610 | 81 | [draft](../../src/game/combat/hit_shapes/push_walls.c#L82) | Holds the players back from the wall at actor wall->obj: a player with y below -870 is moved to 200 units before the actor's z when it has got past that point |
| `find_segment_sphere_boundary_point_with_additional_admission_margin_candidate` | `game` 00549BB0 | 186 | [hit_sphere_contacts.c](../../src/game/combat/hit_shapes/hit_sphere_contacts.c) | Its name says: find segment sphere boundary point with additional admission margin |
| `resolve_directed_angular_volume_contact_point_candidate` | `game` 006BDEA0 | 274 | [overlap_tests.c](../../src/game/combat/hit_shapes/overlap_tests.c) | Its name says: resolve directed angular volume contact point |
| `resolve_body_overlap` | `game` 006BC150 | 297 | [draft](../../src/game/combat/hit_shapes/actor_pushing.c#L88) | Finds the registered actor of the kinds in `mask` that actor o (registered as entry i, with hit shape `shape`) overlaps most, and pushes the pair apart (push\_actor\_pair\_apart) when o is a character, ... |

## Game: effects

Smoke, sparks, blood and other effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Effect_UpdateParentBoundFadeAndEmit` | `game` 00622140 | 213 | [effect_texture_offsets_and_spinners.c](../../src/game/effects/effect_texture_offsets_and_spinners.c) | Its name says: Effect UpdateParentBoundFadeAndEmit |
| `Effect_SampleTrackPose` | `game` 00560080 | 223 | [draft](../../src/game/effects/effect_part_track_readers_f1.c#L37) | Reads where an effect's part is at the effect's frame |
| `func_005B9E50` | `game` 005B9E50 | 254 | [effect_on_floor_81_and_heights.c](../../src/game/effects/effect_on_floor_81_and_heights.c) | Calls Effect\_Free, Coll\_GetFloorHeight, Effect\_Spawn |
| `Effect_SpawnCharacterSplashes` | `game` 005B99B0 | 294 | [draft](../../src/game/effects/effects.c#L178) | The splashes a character makes: for each of its bones in the table of splash bones (the effect's kind picks the set), one splash where the bone is in the water's band and one where it crosses the ... |
| `update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate` | `game` 00622F00 | 390 | [effect_sampled_updates.c](../../src/game/effects/effect_sampled_updates.c) | Its name says: update resource bound render work parent identity child sampling and fade lifecycle |

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Enemy_DecayInterest` | `game` 006054B0 | 34 | [draft](../../src/game/enemies/targeting/targeting_f1.c#L121) | Lets an enemy's interest in one player or partner fade |
| `Angle_TurnStepToward` | `game` 00603530 | 36 | [draft](../../src/game/enemies/targeting/targeting_angles.c#L64) | Works out one frame's turn from one angle toward another |
| `Neptune_PickStartPosition` | `game` 0069A6E0 | 52 | [draft](../../src/game/enemies/neptune_shark/neptune_shark_hit_f1.c#L45) | Puts the hidden shark where its leap starts |
| `Zombie_ChooseStepByHomeDistance` | `game` 00676E30 | 53 | [draft](../../src/game/enemies/zombie/zombie_choose_by_home_f1.c#L46) | Picks its next step by how far it is from home (its home circle, D\_006E5380, by its variant: a centre and a radius): idling (action 1, step 0) when it is within its circle, going back home (step 20, ... |
| `Enemy_RollWaitByDifficulty` | `game` 00603260 | 77 | [draft](../../src/game/enemies/targeting/targeting_interest_and_waits.c#L70) | Returns a random wait after a hit, in frames of game time (at least 1) |
| `Thanatos_CompareFloorWithDoor` | `game` 006C0BE0 | 89 | [draft](../../src/game/enemies/thanatos/thanatos_turn_and_wait_f1.c#L189) | After a wait, should Thanatos head for a door? It finds the next door on its route (Enemy\_FindNextRouteDoorPose fills in where to stand, standPos at 0xABC, and two more numbers at 0xAC8 and 0xAD0) ... |
| `Crowd_Update` | `game` 00662EB0 | 105 | [draft](../../src/game/enemies/crowd/crowd_update_f1.c#L36) | Runs one crowd for one frame |
| `Enemy_UpdateAll` | `game` 006897A0 | 117 | [draft](../../src/game/enemies/placement/placement.c#L533) | Runs every enemy in the room for one frame |
| `func_00663560` | `game` 00663560 | 125 | [low_detail_zombie.c](../../src/game/enemies/low_detail_zombie.c) | Called by Room\_UpdateDoorsAndSwitches |
| `Route_FindNearestPoint` | `game` 005CD380 | 128 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Its name says: Route FindNearestPoint |
| `Zombie_WalkRouteToNextDoor` | `game` 0066A080 | 173 | [zombie_hidden_waits_f1.c](../../src/game/enemies/zombie/zombie_hidden_waits_f1.c) | Its name says: Zombie WalkRouteToNextDoor |
| `GiantBee_SetStepTimers` | `game` 006979D0 | 174 | [draft](../../src/game/enemies/giant_bee/giant_bee_actions.c#L77) | Sets the timers a step of action 1 starts with: timer1, its wait, and timer0, the flight heading or side to keep |
| `Licker_SteerOffSurface` | `game` 005F1D90 | 176 | [licker_follow_surface.c](../../src/game/enemies/licker/licker_follow_surface.c) | Its name says: Licker SteerOffSurface |
| `Zombie_WaitForEventThenLeave` | `game` 00672060 | 179 | [draft](../../src/game/enemies/zombie/zombie.c#L1208) | Action 5, step 24: the zombie stands in its waiting motion (0x58, from a random frame 0 to 79) at its own speed until the event flag its set-up names (params[5]) is set; then it plays motion 0x25 or ... |
| `GiantSpider_Init` | `game` 0069CE00 | 186 | [giant_spider_update_f1.c](../../src/game/enemies/giant_spider/giant_spider_update_f1.c) | Its name says: GiantSpider Init |
| `Char_FindAimTarget` | `game` 0062D3B0 | 188 | [draft](../../src/game/enemies/scissortail/aim_target_f1.c#L24) | Aims at the nearest enemy o can see within range, ahead of it and at about its height, and returns it (0: none) |
| `Licker_KnockedOffSurfaceStep` | `game` 005EE5B0 | 191 | [draft](../../src/game/enemies/licker/licker_steps_f1.c#L418) | Action 3, step 3 |
| `func_0062A8A0` | `game` 0062A8A0 | 192 | [scissortail_follow_surface.c](../../src/game/enemies/scissortail/scissortail_follow_surface.c) | Called by Scissortail\_WalkRoute, chase\_target\_using\_motion8\_route\_goal, chase\_target\_using\_motion9\_route\_goal. Calls Grid\_ShortenSegment, heading\_to\_target\_aligned, S16\_ClampAbs |
| `Moth_StayOutsideWalls` | `game` 005CCA50 | 195 | [draft](../../src/game/enemies/giant_moth/moth_f1.c#L1990) | Keeps the moth from flying through three extra walls of the pit room: it stays on the room's side of them |
| `Enemy_PackInterestRows` | `game` 0060EB40 | 196 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: Enemy PackInterestRows |
| `Motion_StartWithLayout` | `game` 005A17B0 | 200 | [motion_change.c](../../src/game/enemies/common/motion_change.c) | Its name says: Motion StartWithLayout |
| `Enemy_RaiseInterest` | `game` 00605140 | 211 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Its name says: Enemy RaiseInterest |
| `func_00626050` | `game` 00626050 | 223 | [scissortail_dispatch.c](../../src/game/enemies/scissortail/scissortail_dispatch.c) | Calls Scissortail\_StartMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `select_actor_surface_variant_transition_from_target_geometry_candidate` | `game` 0057E3E0 | 224 | [actions.c](../../src/game/enemies/gamma_hunter/actions.c) | Its name says: select actor surface variant transition from target geometry |
| `Licker_StartReach` | `game` 005F28F0 | 225 | [licker_choose_and_start.c](../../src/game/enemies/licker/licker_choose_and_start.c) | Its name says: Licker StartReach |
| `func_006C2410` | `game` 006C2410 | 230 | [thanatos_turn_and_wait_f1.c](../../src/game/enemies/thanatos/thanatos_turn_and_wait_f1.c) | Calls Thanatos\_SetMotion, Actor\_AdvanceMotionTracks, Actor\_ClearTrackRestartMarks |
| `func_006BFE80` | `game` 006BFE80 | 232 | [thanatos_turn_and_wait_f1.c](../../src/game/enemies/thanatos/thanatos_turn_and_wait_f1.c) | Calls Enemy\_PickTarget, Nav\_NeighbourToward, Thanatos\_ChooseNext |
| `func_0062CF10` | `game` 0062CF10 | 236 | [scissortail_f1.c](../../src/game/enemies/scissortail/scissortail_f1.c) | Called by Char\_UpdateHeldItem. Calls Player\_StartVibration, construct\_positioned\_dual\_pool\_transient, Effect\_SpawnContactStyle |
| `Thanatos_Init` | `game` 006BEE80 | 238 | [thanatos_f1.c](../../src/game/enemies/thanatos/thanatos_f1.c) | Its name says: Thanatos Init |
| `func_00659040` | `game` 00659040 | 243 | [g_mutant_swell_joints.c](../../src/game/enemies/g_mutant/g_mutant_swell_joints.c) | Called by func\_00655B10. Calls Model\_SetPartRotation |
| `Zombie_SetWait` | `game` 006782F0 | 279 | [draft](../../src/game/enemies/zombie/zombie_hit_and_wait.c#L305) | frames per game frame Sets the two waits a zombie counts down in its new step (timer and the second count unkC), by its action and step: for example 5 to 15 seconds on a route walk, 2 to 5 seconds in ... |
| `func_00655B10` | `game` 00655B10 | 304 | [zombie_motion_events_f1.c](../../src/game/enemies/zombie/zombie_motion_events_f1.c) | Calls Enemy\_GetPlayerDistance, Enemy\_DecayKnockDown, GMutant\_NextStaggerMotion |
| `func_00604870` | `game` 00604870 | 305 | [targeting_interest_and_waits.c](../../src/game/enemies/targeting/targeting_interest_and_waits.c) | Called by Enemy\_UpdatePlayerInterest. Calls Char\_IsOutOfGame, Enemy\_MeasurePlayerDistance, Enemy\_DecayInterest |
| `Dog_ChooseNextAction` | `game` 005D8060 | 315 | [actions_f1.c](../../src/game/enemies/dog/actions_f1.c) | Its name says: Dog ChooseNextAction |
| `Thanatos_ChaseWalkStep` | `game` 006C15C0 | 320 | [thanatos_count_apart_frames.c](../../src/game/enemies/thanatos/thanatos_count_apart_frames.c) | Its name says: Thanatos ChaseWalkStep |
| `Enemy_ShowHitEffect` | `game` 006039D0 | 368 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | As in the other game: Shows the effect of a hit on an enemy, where the hit landed |
| `Placement_LoadEnemyList` | `game` 00688640 | 369 | [draft](../../src/game/enemies/placement/placement_enemy_list.c#L140) | Loads the scenario's list of enemies and fills the room's record from it |
| `func_006C0220` | `game` 006C0220 | 391 | [thanatos_turn_and_wait_f1.c](../../src/game/enemies/thanatos/thanatos_turn_and_wait_f1.c) | Calls Coll\_IsBlockedOnGrid0, Nav\_NextPoint, Thanatos\_ChooseNext |
| `Thanatos_ChaseRunStep` | `game` 006C1AC0 | 456 | [thanatos_count_apart_frames.c](../../src/game/enemies/thanatos/thanatos_count_apart_frames.c) | Its name says: Thanatos ChaseRunStep |

## Game: game flow

Starting a game, changing rooms, event flags, record points, the results.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `CharModel_ClearSlot` | `game` 005BB710 | 42 | [draft](../../src/game/game_flow/game_setup/model_loading.c#L220) | Frees the model and the motion set held in a character slot and marks the slot empty |
| `MsgSet_LoadMoves` | `game` 005BFE90 | 42 | [draft](../../src/game/game_flow/game_setup/event_message_scene_end.c#L119) | 20 of 42 words differ, registers and address order only: the original keeps the entry pointer in $t2 and reuses the slot offset for the output base Copies up to 15 (value, extra) entries of a ... |
| `Msg_RunSetMoves` | `game` 005BDEA0 | 84 | [draft](../../src/game/game_flow/messages/message_frame.c#L108) | Runs the moves of a message's character sets (the characters it places): for each set, each of its 7 move lists hands the move whose time has come to Msg\_ApplyActorCommand |
| `configure_scene_actor` | `game` 005C0720 | 102 | [draft](../../src/game/game_flow/game_setup/event_message_scene_end.c#L152) | Fills a scene actor from the roster entry whose character matches (copying the whole actor but keeping its kind), or sets it up fresh when none does, and starts it in action 6; an entry taken over ... |
| `Msg_AttachActor` | `game` 005417C0 | 129 | [draft](../../src/game/game_flow/messages/message_attach_f1.c#L38) | Fixes a message's thing (a prop in a cutscene) to bone n of what it attaches to, a set's or another thing's model, so the prop moves with it |
| `admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate` | `game` 005924E0 | 141 | [door_zones.c](../../src/game/game_flow/door_zones.c) | Its name says: admit collision proxy by actor class policy and local identity |
| `GamePhase_Playing` | `game` 005CDB90 | 171 | [draft](../../src/game/game_flow/room_change/game_phase_playing_f1.c#L38) | Phase 2, play: runs once a frame while you play (GameTask\_RunPhase) |
| `Msg_BeginNext` | `game` 005BC140 | 185 | [draft](../../src/game/game_flow/messages/message_play.c#L257) | Takes the next queued message: collects the players it is for (those in the room of its item's owner, or all), loads it and starts the fade |
| `Msg_RunActorMoves` | `game` 005BE4C0 | 248 | [draft](../../src/game/game_flow/messages/message_frame.c#L164) | Runs the moves of a message's things (models it places, 0x11A0 bytes each): for each thing, each of its 7 move lists does the move whose time has come |
| `func_005BC7D0` | `game` 005BC7D0 | 264 | [message_data.c](../../src/game/game_flow/messages/message_data.c) | Called by MsgPlay\_End, Msg\_PlayQueued. Calls Effect\_FreeAllInList, Msg\_ClearActors, Npcs\_ReleaseModels |
| `Msg_ReserveCharacters` | `game` 005C00E0 | 308 | [draft](../../src/game/game_flow/messages/message_actors_f1.c#L62) | Chooses the characters of a message (cutscene) as it starts (func\_005BF950, not named yet and still in the original machine code, calls it): each set entry of kind 0 (a fixed character) gets the ... |
| `func_005BF950` | `game` 005BF950 | 336 | [event_messages.c](../../src/game/game_flow/game_setup/event_messages.c) | Called by Msg\_LoadResources. Calls Msg\_ReserveCharacters, Msg\_ReleasePlayerModels, Char\_SetFormAndCostume |
| `func_005CECA0` | `game` 005CECA0 | 362 | [screen_pictures.c](../../src/game/game_flow/room_change/screen_pictures.c) | Called by GameTask\_RunPhase. Calls GamePhase\_Enter, func\_005CF250 |
| `func_005CF250` | `game` 005CF250 | 442 | [screen_pictures.c](../../src/game/game_flow/room_change/screen_pictures.c) | Called by func\_005CECA0. Calls GamePhase\_Enter, ErrorPicture\_Load, ErrorPicture\_Draw |

## Game: items

Items in the room and in the inventory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `request_take_item_from_zone` | `game` 00562E10 | 62 | [draft](../../src/game/items/room_items/room_items_f1.c#L104) | A character in an item spot asks to pick up its item |
| `ItemSlot_UseOnceByKind` | `game` 00584150 | 83 | [draft](../../src/game/items/inventory/inventory_f1.c#L184) | Uses an item up by its kind: one comes off an item that gets used up (row flag 0x40000; the last one goes), or the item turns into its next item (row flag 0x80000; the timed item 0x3717, a Decisions, ... |
| `Item_RecordCombineInFile` | `game` 005861E0 | 152 | [draft](../../src/game/items/inventory/item_swap_and_health_effects.c#L886) | Records a combination in the player's file (the game's log of what each player did; Log\_EventRecordWithValues), for the ones the file lists |
| `handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate` | `game` 005C2470 | 196 | [item_actions_4.c](../../src/game/items/item_actions/item_actions_4.c) | Its name says: handle selected resource self or near actor use with slot cleanup |
| `Item_CombineRoomAndHeld` | `game` 005C4400 | 204 | [draft](../../src/game/items/item_actions/item_actions_take_confirmed.c#L195) | Combines the room item item with the carried item held (owner: the player who had the room item, number + 1) |
| `swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate` | `game` 005C4B00 | 248 | [item_actions_give_and_take.c](../../src/game/items/item_actions/item_actions_give_and_take.c) | Its name says: swap owned resource contents with peer claims and authority reporting |
| `handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate` | `game` 005C3150 | 281 | [item_pair_action_f1.c](../../src/game/items/inventory/item_pair_action_f1.c) | Its name says: handle selected resource pair immediate recipe or deferred action and cleanup |
| `Item_StepWeaponParts` | `game` 00682230 | 281 | [draft](../../src/game/items/items_2.c#L46) | Not finished: this C plays the same but does not rebuild the original byte for byte yet, so the build uses the original's machine code |
| `pickup_confirmation_ui_service` | `game` 005C3C70 | 329 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: pickup confirmation ui service |
| `consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate` | `game` 005C5560 | 329 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: consume actor content one nine eight with parameterized instance paths |
| `Char_ThrowHeldItem` | `game` 005C4FB0 | 363 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: Char ThrowHeldItem |

## Game: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Npc_WayStand` | `game` 0058C380 | 78 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1019) | Way 0 (standing about): after two frames, a character not busy with something (actions 3-5, 7) goes back to standing |
| `select_hit_response_motion` | `game` 005A6840 | 89 | [draft](../../src/game/not_sorted_yet/prompt_jobs_and_helpers.c#L976) | Picks the motion a character plays when it is hit, so it does not jerk the same way twice running |
| `Job_SpawnEffectOnRoomPlayers` | `game` 005883E0 | 100 | [draft](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c#L1380) | For each player in this room (unk1E2 the room's id) not flagged 0x160, counts its timer in the job (unkC, one s16 a player) down; past 0 it spawns effect 0x1F at (0, -10, 20) turned by the player's ... |
| `CodeEntry_EditDigitsAndRedrawLine` | `game` 005729D0 | 104 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L1288) | Each frame of the four-digit code lock's digit step (Task\_RunCodeEntry): CodeEntry\_EditDigitsWithRedraw written out, with CodeEntry\_RedrawLine as the redraw: any arrow press plays the click (sound ... |
| `CodeEntry_EditDigitsAndWriteGlyphs` | `game` 006C98C0 | 104 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L1318) | The same as CodeEntry\_EditDigitsAndRedrawLine (the click on arrow presses included), redrawing with CodeEntry\_WriteGlyphs (the digit row of Below Freezing Point's code menus) |
| `CodeInput_EditDigits` | `game` 00586C80 | 109 | [draft](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c#L1333) | Lets the player edit a four-digit code: up and down change the digit under the cursor (0 up to a limit, wrapping), left and right move the cursor, confirm moves on and cancel goes back to a step; ... |
| `Job_AskYesNoSetPlayerFlag` | `game` 005873F0 | 113 | [draft](../../src/game/not_sorted_yet/prompt_jobs_and_helpers.c#L449) | Below Freezing Point (job 3 of its list): a yes/no question (message args[4]) |
| `func_005A7B30` | `game` 005A7B30 | 125 | [room_switches_and_routes.c](../../src/game/not_sorted_yet/room_switches_and_routes.c) | Calls Light\_FreeSlot, Task\_Free, func\_006808F0 |
| `Effect_FillPieceFromTrack` | `game` 005427C0 | 134 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L1020) | Fills one piece of an effect from the effect's track (the list of values the piece follows over time) at `index` (counted from 1; 0 or no piece: nothing, answers 0): its place (with the effect's own ... |
| `Zone_SetFlagOnEntry` | `game` 005939C0 | 145 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L696) | The step of a flag zone (kind 3): when a player steps in, sets the flag the zone names (a number from 0 to 511) for the players it is for, so the room's script knows someone has been there (for ... |
| `tick_FB7_three_explicit_yaw_alignment_and_control_request_completion_candidate` | `game` 0058CA60 | 146 | [npc_ways.c](../../src/game/not_sorted_yet/npc_ways.c) | Its name says: tick FB7 three explicit yaw alignment and control request completion |
| `Job_AskThenSwapCameras` | `game` 00545A30 | 147 | [draft](../../src/game/not_sorted_yet/prompt_jobs_and_helpers.c#L286) | The Hive (job 9 of its list): shows the room from camera args[3] and asks a yes/no question (message args[1]) |
| `Job_WatchRoomCounterWithBurstsB` | `game` 005714D0 | 162 | [draft](../../src/game/not_sorted_yet/place_actor_from_scene_record.c#L270) | The same job as Job\_WatchRoomCounterWithBurstsA with another set of effects, sounds and event flags (0x105 at 80, 0x104 at 0) |
| `Shot_FlyStraightThenReplace` | `game` 00553FD0 | 170 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L652) | Shot kind 15, every frame while it flies (from Shot\_Update): moves the shot forward 50 game units a frame along its facing for up to 60 frames (2 seconds at 30 a second) |
| `func_00548520` | `game` 00548520 | 179 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by Pose\_LaunchArc, tick\_upward\_falling\_pose\_work, Shot\_StepDropBelowFloor. Calls Coll\_GetFloorHeight, Effect\_SpawnStandard, Effect\_InitScaledAndTinted |
| `Job_WatchRoomCounterWithBurstsA` | `game` 005711F0 | 181 | [draft](../../src/game/not_sorted_yet/place_actor_from_scene_record.c#L193) | draft, same behaviour: registers match; the original tests value &lt;= 0x50 once in the delay slot of the first branch, the draft tests it again (186 against 181 instructions) A job that watches one of ... |
| `spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate` | `game` 005ACD50 | 181 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: spawn contact style effect group with special resources and mutable position |
| `spawn_actor_effect_c6_with_random_mode_count_candidate` | `game` 005AD5B0 | 181 | [char_motion_and_held_item_f1.c](../../src/game/not_sorted_yet/char_motion_and_held_item_f1.c) | Its name says: spawn actor effect c6 with random mode count |
| `tick_channel_gated_actor_pose_request_three_with_saved_cleanup_phase_candidate` | `game` 00589770 | 186 | [prompt_jobs_and_helpers.c](../../src/game/not_sorted_yet/prompt_jobs_and_helpers.c) | Its name says: tick channel gated actor pose request three with saved cleanup phase |
| `Job_MoveRoomLift` | `game` 006C90C0 | 193 | [draft](../../src/game/not_sorted_yet/place_actor_from_scene_record.c#L724) | Runs the lift of a puzzle room while a player is in room 62: it raises or lowers the room's models, and when its time is up sets its event flag and ends |
| `Effect_SpawnContactStyle` | `game` 005AC8D0 | 194 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: Effect SpawnContactStyle |
| `Item_SelectUseAction` | `game` 005562F0 | 197 | [weapon_load_and_gun_elevation.c](../../src/game/not_sorted_yet/weapon_load_and_gun_elevation.c) | Its name says: Item SelectUseAction |
| `Zone_StartDoorWalkFromKind1` | `game` 005921B0 | 202 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L775) | Zone kind 1, run when a character stands in a door's zone (trigger\_zones.c): hands it its door: the door's id, the move for the zone's kind (D\_006D6D70), its facing and where to start |
| `tick_actor_category_eight_four_digit_code_entry_candidate` | `game` 006C9530 | 203 | [place_actor_from_scene_record.c](../../src/game/not_sorted_yet/place_actor_from_scene_record.c) | Its name says: tick actor category eight four digit code entry |
| `Char_GetStrideFrame` | `game` 005A6FF0 | 204 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1283) | The frame a switch to motion (0x2003, 0x2005, 0x2010, 0x2013) starts on, keeping the stride's phase from the current one; else Char\_MapFrameToMotion's |
| `Zone_ShowMessageOnEntry` | `game` 00593FE0 | 205 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L777) | The step of a message zone (kind 5): when our own player steps in, shows the zone's message for 60 frames (2 seconds) |
| `ColorProg_TickGlobal` | `game` 00547680 | 207 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Its name says: ColorProg TickGlobal |
| `func_00547AA0` | `game` 00547AA0 | 208 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by Effect\_StartWithNoMotion. Calls Effect\_SampleTrackPose, Eff\_SamplePieceChannels, func\_00547E10 |
| `Char_FindEnemyInView` | `game` 0062D700 | 209 | [draft](../../src/game/not_sorted_yet/character_common_work.c#L100) | Finds the nth enemy a character can see, nearest first, or nothing (NULL) |
| `Enemy_RunKnockbacks` | `game` 00577870 | 212 | [draft](../../src/game/not_sorted_yet/enemy_messages_knockback_and_motions.c#L280) | Each frame, runs an enemy's two knockbacks: a hit makes a body part jolt back, then ease straight again |
| `func_00590D90` | `game` 00590D90 | 216 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Calls Zone\_Alloc, create\_type84\_proxy, create\_inactive\_type85\_proxy |
| `Char_WalkToSpotThenSlideWithMotion` | `game` 0054ECE0 | 221 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: Char WalkToSpotThenSlideWithMotion |
| `collision_proxy_consume_query_or_destroy_inventory_content_and_publish_flag_candidate` | `game` 00593C10 | 226 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Its name says: collision proxy consume query or destroy inventory content and publish flag |
| `func_005510C0` | `game` 005510C0 | 228 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Called by Char\_FindPosePlace |
| `RoomCamera_UpdateOverride` | `game` 0058E420 | 228 | [draft](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c#L948) | Every frame of play (Game\_UpdateFrame): runs the room camera's special view, if one is asked for, then picks the normal room camera |
| `Effect_UpdateRoomMotionTrack` | `game` 005489B0 | 229 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Its name says: Effect UpdateRoomMotionTrack |
| `push_shape_contacts_outside_sliding_model_xz_rectangle_candidate` | `game` 00575980 | 229 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Its name says: push shape contacts outside sliding model xz rectangle |
| `solve_two_link_model_constraint` | `game` 005A5380 | 239 | [draft](../../src/game/not_sorted_yet/model_bones_and_leg_chains.c#L175) | Bends a two-bone chain (a leg: thigh and shin) so its end, the foot, reaches the target point (`tgt`, at 0xAC) |
| `spawn_table_counted_directional_type19_effect_burst_candidate` | `game` 005ADE70 | 241 | [actor_bursts_and_glints.c](../../src/game/not_sorted_yet/actor_bursts_and_glints.c) | Its name says: spawn table counted directional type19 effect burst |
| `create_type84_proxy` | `game` 00595710 | 243 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L349) | For a door zone (kind 0), makes the zone of kind 0x84 where a character must stand to use the door |
| `Char_StepReadyWeapon` | `game` 00555210 | 256 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L315) | A player's ready-weapon check, every frame while they hold a weapon ready |
| `spawn_category_selected_effect8f_and_seeded90_cloud_candidate` | `game` 005AF890 | 256 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | Its name says: spawn category selected effect8f and seeded90 cloud |
| `Job_AskThreeChoicesThenReply` | `game` 00545050 | 266 | [draft](../../src/game/not_sorted_yet/room_jobs_f1.c#L204) | The Hive (job 3 of its list, D\_006D52D0): asks a question with three answers (message msg), with the room shown from the job's camera, while our player stands still |
| `Zone_Trigger` | `game` 005ABBE0 | 268 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1460) | Sets off the trigger zone that a character or enemy of the given kind steps into at a position (the first by its order number, within 200 units below to its bottom); r is the reach for the round zones |
| `query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate` | `game` 0054DB30 | 271 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Its name says: query grid a radius contact with fixed two by two neighborhood |
| `tick_channel_gated_actor_pose_action_with_retained_cleanup_phase_candidate` | `game` 00589320 | 275 | [prompt_jobs_and_helpers.c](../../src/game/not_sorted_yet/prompt_jobs_and_helpers.c) | Its name says: tick channel gated actor pose action with retained cleanup phase |
| `func_005508A0` | `game` 005508A0 | 276 | [not_sorted_yet_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_f1.c) | Called by Char\_StartDoorOrPose, Switch\_PlaceById. Calls Actor\_QueueReaction |
| `construct_two_link_constraint_frames` | `game` 005A5740 | 279 | [draft](../../src/game/not_sorted_yet/model_bones_and_leg_chains.c#L299) | Sets up a two-bone chain (a leg) on bones b0, b1 and b2 (hip, knee and foot) from how the model stands now: the two bone lengths, how each bone sits against the line from hip to foot (so the bend ... |
| `select_actor_resource_pose_motion_and_secondary_channel_pair_candidate` | `game` 005A69B0 | 286 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Its name says: select actor resource pose motion and secondary channel pair |
| `Contact_SweepCone` | `game` 005AB3C0 | 286 | [contact_sweep_tracked_point.c](../../src/game/not_sorted_yet/contact_sweep_tracked_point.c) | Its name says: Contact SweepCone |
| `Char_ApplyMotionRef` | `game` 005A4890 | 289 | [draft](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c#L1705) | Starts motion reference `m` on a character from animation frame `a`, blending over `b` frames |
| `func_005539F0` | `game` 005539F0 | 290 | [item_and_owner_effects.c](../../src/game/not_sorted_yet/item_and_owner_effects.c) | Called by Shot\_Update. Calls Coll\_GetFloorHeight, create\_shot, construct\_actor\_surface\_tagged\_orange |
| `Zone_StartReactionOnTouch` | `game` 00594320 | 294 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Its name says: Zone StartReactionOnTouch |
| `func_005534E0` | `game` 005534E0 | 299 | [pose_works_rise_and_fall.c](../../src/game/not_sorted_yet/pose_works_rise_and_fall.c) | Called by Shot\_Update. Calls Sound\_StartFromBank, Actor\_AddRotatedVelocity, Coll\_GetFloorHeight |
| `integrate_type7_local_displacement_apply_two_contact_queries_and_throttle_sound` | `game` 0055E580 | 309 | [owned_effects_and_particles_f1.c](../../src/game/not_sorted_yet/owned_effects_and_particles_f1.c) | Its name says: integrate type7 local displacement apply two contact queries and throttle sound |
| `update_child_resource65_delay_follow_and_detach_work_candidate` | `game` 0054FBF0 | 312 | [effect_and_shot_tasks_f1.c](../../src/game/not_sorted_yet/effect_and_shot_tasks_f1.c) | Its name says: update child resource65 delay follow and detach work |
| `tick_actor_category_thirteen_binary_model_selection_sequence_candidate` | `game` 006CB420 | 381 | [saved_target_band_and_jobs.c](../../src/game/not_sorted_yet/saved_target_band_and_jobs.c) | Its name says: tick actor category thirteen binary model selection sequence |
| `SoundSource_BoxContainsPoint` | `game` 00543F60 | 412 | [draft](../../src/game/not_sorted_yet/task_pool_room_sound_and_camera_control.c#L495) | Answers 1 when the point p, raised 10 game units, is inside a sound area's box (z: eight corners, six sides), else 0 |
| `select_interaction_response_code_from_actor_policy_and_contact_candidate` | `game` 00575E40 | 475 | [floor_effects_and_bone_points.c](../../src/game/not_sorted_yet/floor_effects_and_bone_points.c) | Its name says: select interaction response code from actor policy and contact |
| `func_00546210` | `game` 00546210 | 476 | [room_jobs_f1.c](../../src/game/not_sorted_yet/room_jobs_f1.c) | Calls close\_status\_menu, Zone\_FindKind1ById, set\_actor\_xyz\_and\_clear\_delta |
| `func_006C7B30` | `game` 006C7B30 | 492 | [slot_item_and_counter_jobs_f1.c](../../src/game/not_sorted_yet/slot_item_and_counter_jobs_f1.c) | Calls Job\_Clear, close\_status\_menu, Zone\_FindKind1ById |
| `Job_RunDialPuzzle` | `game` 006CA940 | 695 | [draft](../../src/game/not_sorted_yet/room_puzzle_jobs_f1.c#L259) | Decisions, Decisions (job 12 of its list, D\_00708230): the puzzle of the dial |

## Game: other characters

Characters the computer plays.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Npc67_WalkToSpot` | `game` 006A4B50 | 70 | [draft](../../src/game/other_characters/commands/npc_model_0x67_walk_f1.c#L47) | File 1: phase 1 of NPC model 0x67's room 0x16 scene (room 22; which person model 0x67 is is not known yet), every frame: the character walks (way 1) to a set place (8482, 310, 7535 in game units: ... |

## Game: player

The players' characters: moving, getting hurt, struggling free, pushing things.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `admit_item_action_24_and_put_away_hand` | `game` 00637740 | 52 | [draft](../../src/game/player/player_11.c#L145) | Starts the "use item" pose (action 1, step 0x24, motion kind 0x15) with the room item in slot: the character puts the item away first if it holds it, and the server gets the notice (kind 2, ... |
| `advance_motion_with_temp_track_ids` | `game` 005A1AD0 | 59 | [draft](../../src/game/player/player_25_f1.c#L180) | Code note: 3 of its 59 machine words still differ |
| `Motion_IsLayoutCompatible` | `game` 005A1550 | 74 | [draft](../../src/game/player/player_25_f1.c#L137) | A near miss kept for later work (see the file top) |
| `lookup_first_nonzero_motion_entry` | `game` 0055CEF0 | 87 | [draft](../../src/game/player/effect_release_copies_f1.c#L49) | Picks the variant of animation `id` from a motion set's table: the first of its `count` variants that is not 0 (or the last one read) |
| `interpolate_position_smooth` | `game` 00634420 | 87 | [draft](../../src/game/player/player_25_f1.c#L314) | A near miss kept for later work (see the file top) |
| `choose_step_3_or_4_by_chance_or_frames` | `game` 00558A60 | 94 | [draft](../../src/game/player/player_start_action_steps.c#L586) | The control check of step 0xBE, the timed button press: in step 0xBE the character steps into a spot and plays one long move there (Char\_SlideIntoSpotThenEndAction) |
| `initialize_custom_actor` | `game` 00637D30 | 104 | [draft](../../src/game/player/player_25_f1.c#L378) | A near miss kept for later work (see the file top) |
| `recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate` | `game` 0068BFA0 | 109 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: recompute near fixed position motion e state and stage second point |
| `classify_rotated_side_offset_forward_probe_surface_bits_candidate` | `game` 00558260 | 118 | [player_4.c](../../src/game/player/player_4.c) | Its name says: classify rotated side offset forward probe surface bits |
| `func_00558440` | `game` 00558440 | 118 | [player_4.c](../../src/game/player/player_4.c) | Called by initialize\_numeric\_action27\_contact. Calls Grid\_ShortenSegment |
| `Char_GetStepTo` | `game` 00631F60 | 118 | [draft](../../src/game/player/player.c#L1593) | Works out the step a frame that brings a character to a place over a number of frames |
| `Char_DoZoneAction` | `game` 0061D7A0 | 126 | [draft](../../src/game/player/movement/action_checks.c#L539) | Does the action of a door or zone the character asked for (doorPending, doorAction): starts the step that the game's table of zone actions gives for that action and for b |
| `Claim_SendChanges` | `game` 0064F8C0 | 129 | [draft](../../src/game/player/player_4.c#L1061) | Once a frame: keeps the room marks in step with the other players' machines |
| `align_states8e_8f` | `game` 005FAD10 | 130 | [draft](../../src/game/player/push_and_scripted/push_and_scripted_tilt_and_turn.c#L378) | Steps 0x8E and 0x8F of action 1 (File 1): the character walks to a door's spot, plays an animation there, then goes on to step 0x90 (from 0x8E) or 0x91 (from 0x8F), where it finishes its work at the ... |
| `compose_related_actor_pair_node0d_pose_correction_from_timer_candidate` | `game` 006012C0 | 153 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: compose related actor pair node0d pose correction from timer |
| `Char_UpdateFace` | `game` 005E9390 | 155 | [draft](../../src/game/player/player.c#L1423) | Moves a character's face for the frame: picks the face list that fits its look (character, costume, zombie form or worn model), moves Cindy's hanging bones where they apply, turns the eyes and joins ... |
| `initialize_actor_animation_channel_in_selected_node_bank_candidate` | `game` 0055CB90 | 160 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Its name says: initialize actor animation channel in selected node bank |
| `Effect_HitOnRandomBodyPart` | `game` 006319F0 | 172 | [player.c](../../src/game/player/player.c) | Its name says: Effect HitOnRandomBodyPart |
| `restore_pair_partner_class_then_play_descriptorbc_and_return_candidate` | `game` 005FCD50 | 173 | [char_step_being_revived_f1.c](../../src/game/player/push_and_scripted/char_step_being_revived_f1.c) | Its name says: restore pair partner class then play descriptorbc and return |
| `Char_StepFaceMotions` | `game` 0064AAC0 | 173 | [player_3.c](../../src/game/player/player_3.c) | Its name says: Char StepFaceMotions |
| `actor_action_one_state24_request_wait_and_motion_candidate` | `game` 0063E8D0 | 179 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one state24 request wait and motion |
| `func_006C5950` | `game` 006C5950 | 180 | [player_3.c](../../src/game/player/player_3.c) | Called by Actor\_PlaceFromRoomData |
| `admit_related_actor_and_update_shared_distance_bound_candidate` | `game` 00634C30 | 182 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Its name says: admit related actor and update shared distance bound |
| `MotEvent_Effect` | `game` 00565DA0 | 186 | [draft](../../src/game/player/motion_events/motion_events_footsteps_and_sounds.c#L245) | An effect event |
| `evaluate_render_effect_child_transform_scalar_tracks_and_camera_adjustment` | `game` 00650AE0 | 191 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: evaluate render effect child transform scalar tracks and camera adjustment |
| `bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta` | `game` 0055C6A0 | 194 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Its name says: bind primary whole model motion with frame blend flags and initial root delta |
| `actor_action_one_state2e_motion_gate_and_bd0_handshake_candidate` | `game` 00640E80 | 195 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one state2e motion gate and bd0 handshake |
| `blend_six_face_matrix_banks_and_rebuild_basis_candidate` | `game` 0064AD80 | 217 | [player_3.c](../../src/game/player/player_3.c) | Its name says: blend six face matrix banks and rebuild basis |
| `Licker_Init` | `game` 005EB300 | 221 | [player_3.c](../../src/game/player/player_3.c) | Its name says: Licker Init |
| `Char_PlaceHandItem` | `game` 006313A0 | 231 | [draft](../../src/game/player/player.c#L3313) | Puts the item in a character's hand: it takes the hand bone's matrix (its place and turn), then is turned and moved by the weapon table's angles and offset for the character's motion set, scaled to ... |
| `TentacleTip_PlayMotionEvents` | `game` 005EA8B0 | 233 | [player.c](../../src/game/player/player.c) | Its name says: TentacleTip PlayMotionEvents |
| `Licker_Update` | `game` 005EAF10 | 252 | [player_3.c](../../src/game/player/player_3.c) | Its name says: Licker Update |
| `actor_action_one_states43_66_offset_motion2021_recovery_candidate` | `game` 006407B0 | 253 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one states43 66 offset motion2021 recovery |
| `create_traced_surface_mark_with_forward_and_downward_fallback_candidate` | `game` 005419D0 | 255 | [player_15.c](../../src/game/player/player_15.c) | Its name says: create traced surface mark with forward and downward fallback |
| `Net_RecvFlagMsg` | `game` 0064C130 | 258 | [draft](../../src/game/player/player_action_one_steps.c#L1724) | Takes a message about the game's shared state from another player's machine (online only) and applies it here |
| `actor_action_one_state3a_contact_bounded_root_compensation_candidate` | `game` 00646150 | 261 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one state3a contact bounded root compensation |
| `Char_UpdateHangingBones` | `game` 005EA470 | 269 | [draft](../../src/game/player/player.c#L1302) | Moves Cindy's hanging bones (character 7, first costume, her own model): two pairs of bones that hang between two other bones and move with them (which part of her model they are is not known yet; ... |
| `func_00601530` | `game` 00601530 | 275 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Called by Player\_StepPairedAction. Calls Char\_GetLinked |
| `actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate` | `game` 0063D300 | 290 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one state5f anchor motion and model root compensation |
| `tick_work_four_digit_flag_selected_code_confirmation_candidate` | `game` 00544BC0 | 291 | [recovery_prompt_f1.c](../../src/game/player/recovery_prompt_f1.c) | Its name says: tick work four digit flag selected code confirmation |
| `Npc_WalkRouteToNextRoom` | `game` 005F46A0 | 292 | [draft](../../src/game/player/commands/commands_f1.c#L53) | Walks an NPC to the end of its route and on through the link to the next room; you see a survivor walk off and leave |
| `align_action30_offset_goal_wait_with_timeout_then_play_two_stage_exit_motion` | `game` 0055A440 | 307 | [player_action_30_descriptors.c](../../src/game/player/player_action_30_descriptors.c) | Its name says: align action30 offset goal wait with timeout then play two stage exit motion |
| `Char_TiltToGround` | `game` 00633D80 | 309 | [draft](../../src/game/player/player.c#L2477) | Leans a character's body to fit a sloping floor, or to lie flat on it (Jim's lie-down and the like; action flag 1 turns it on) |
| `evaluate_timeline_pose_as_single_key_or_quadratic_position_and_degree_angles` | `game` 005412D0 | 316 | [player_15.c](../../src/game/player/player_15.c) | Its name says: evaluate timeline pose as single key or quadratic position and degree angles |
| `Char_SlideToDoorSpot` | `game` 0063BCB0 | 319 | [draft](../../src/game/player/player.c#L5711) | Gets the character to a door's spot by sliding it there smoothly while it turns to the door's heading |
| `func_0069C4C0` | `game` 0069C4C0 | 319 | [player_3.c](../../src/game/player/player_3.c) | Called by dispatch\_relocation\_query. Calls Room\_RemoveLeechmanItem, Leechman\_IsRoomClosed, ItemSlot\_FindUnownedFlagged |
| `Char_StepNetPush` | `game` 00632DC0 | 321 | [draft](../../src/game/player/player.c#L3159) | (Online) Moves another machine's player character smoothly to the place and heading it is to reach (pushEnd, pushEndHeading), by pushStep and pushTurn a frame for pushTime frames (set by ... |
| `Char_GetTurnSpeed` | `game` 0062DBC0 | 330 | [draft](../../src/game/player/player.c#L4340) | How far the character turns this frame (0x10000 is a full turn) |
| `actor_action_one_state67_align_wait_and_consume_root_distance_candidate` | `game` 00645C10 | 333 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one state67 align wait and consume root distance |
| `actor_action_two_secondary_resource_animation_candidate` | `game` 00646570 | 345 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action two secondary resource animation |
| `func_0063F060` | `game` 0063F060 | 347 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_SetStopStatus |
| `tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate` | `game` 00599D80 | 350 | [hurt.c](../../src/game/player/hurt/hurt.c) | Its name says: tick action four zero health motion then gauge dependent recovery or terminal state |
| `Coll_SphereCapsule` | `game` 005E9EE0 | 353 | [draft](../../src/game/player/player.c#L1177) | Answers 1 when a ball (centre p, radius r) touches a capsule c (see hit\_cap\_pk), else 0 |
| `Char_StepDoor` | `game` 0063CAD0 | 376 | [draft](../../src/game/player/player.c#L5589) | Goes through a door: the character gets to the door's spot, plays the door's animation while the door opens, and fades out for the room change |
| `update_paired_response_wait62_active63_and_release4_sequence_candidate` | `game` 00610AC0 | 377 | [held_by_zombie.c](../../src/game/player/held_by_zombie.c) | Its name says: update paired response wait62 active63 and release4 sequence |
| `instantiate_table_driven_render_effect_or_delayed_effect_spawner` | `game` 00650200 | 382 | [player_vibration_f1.c](../../src/game/player/player_vibration_f1.c) | Its name says: instantiate table driven render effect or delayed effect spawner |
| `Player_StepPairedAction` | `game` 005FBF80 | 395 | [draft](../../src/game/player/push_and_scripted/push_and_scripted_paired_f1.c#L58) | Steps 0x98 to 0xA0 of action 1 (File 1): two characters move as a pair, the partner's arm over this character's shoulder |
| `Char_WalkOnThroughDoorway` | `game` 0063FED0 | 428 | [player_3.c](../../src/game/player/player_3.c) | Its name says: Char WalkOnThroughDoorway |
| `Face_UpdateEyes` | `game` 005E9600 | 444 | [draft](../../src/game/player/player.c#L978) | Turns the eyes of a character's face so they look ahead, moving a little with the head (up to four eyes or pairs, each a chain of bones) |
| `Actor_StepFall` | `game` 00597DD0 | 455 | [draft](../../src/game/player/hurt/hurt_f1.c#L51) | A character falls off an edge |

## Game: rooms

Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Coll_TriangleCounts` | `game` 005E6050 | 97 | [draft](../../src/game/rooms/collision/collision.c#L200) | Whether wall triangle t counts for this test: 1 yes, 0 no |
| `Switch_StartFromZone` | `game` 00683A80 | 131 | [draft](../../src/game/rooms/rooms_route_cursor.c#L602) | Sets switch n at rest at the start of the program its door zone's direction picks, when the room's saved state marks switch n (its bit in the room's third column of door bits) |
| `Coll_SweepCrossesPlane` | `game` 005E55D0 | 133 | [draft](../../src/game/rooms/collision/collision.c#L650) | Whether moving ball s goes through the flat of a wall (the plane through point p facing n), and where |
| `Route_PickPointNearby` | `game` 005CD130 | 143 | [rooms_route_search.c](../../src/game/rooms/rooms_route_search.c) | Its name says: Route PickPointNearby |
| `Coll_PushOutVector` | `game` 005E8180 | 163 | [draft](../../src/game/rooms/collision/collision.c#L938) | The push that moves ball s off wall touch number k: out gets it; 1 when there is one, 0 when not |
| `set_door_slot_pose_from_first_key` | `game` 00682CC0 | 192 | [draft](../../src/game/rooms/door_slot_motion_f1.c#L347) | Puts a door slot's model where the first part of its curve puts it at the slot's time, without moving the slot on: the model is turned, slid or lifted by the curve's value, as the slot's mode says |
| `task_slide_door_slot_along_z` | `game` 006841A0 | 211 | [draft](../../src/game/rooms/door_slot_motion_f1.c#L165) | A task that slides the door's model forwards (along its own z) by the curve the character's motion group picks, playing the curve's sounds as the frames pass; at the end it lets go of the slot |
| `Crow_Init` | `game` 005B0060 | 233 | [rooms_2.c](../../src/game/rooms/rooms_2.c) | Its name says: Crow Init |
| `Grid_IsPushPathFree` | `game` 0067D190 | 256 | [draft](../../src/game/rooms/objects/grid_counts_f1.c#L108) | Says whether the room object in slot id can be pushed one square (50 game units) towards dir: 1 towards +y (the grid's y runs along the room's z, front to back), 2 towards +x (across), 4 towards -y, ... |
| `service_record_route_substates_waits_point_progress_and_pose_transitions` | `game` 005A07C0 | 257 | [rooms_2.c](../../src/game/rooms/rooms_2.c) | Its name says: service record route substates waits point progress and pose transitions |
| `start_door_slot_program_for_character` | `game` 00682FC0 | 257 | [draft](../../src/game/rooms/door_slot_motion_f1.c#L60) | Claims the slot of the door model for the character going through it and starts the program the character's door action asks for |
| `select_top_two_eligible_lights` | `game` 00680EF0 | 274 | [draft](../../src/game/rooms/lights/lights.c#L804) | Picks the two strongest lights of the second set (D\_007123A0) at point p and makes them the renderer's second and third lights (b[1] and b[2]), then sends those two (render states 0x5B and 0x5C) when ... |
| `advance_record_route_work_phase_and_select_next_segment_candidate` | `game` 006A23D0 | 289 | [rooms_route_lists.c](../../src/game/rooms/rooms_route_lists.c) | Its name says: advance record route work phase and select next segment |
| `Switch_RunAnimation` | `game` 00682810 | 297 | [draft](../../src/game/rooms/rooms_route_cursor.c#L423) | Moves one of the room's switches (a door, a lift) a frame along its curve |
| `Lights_Init` | `game` 0067ED70 | 325 | [draft](../../src/game/rooms/lights/lights.c#L114) | Sets up the scene's lighting and fog to the game's starting values, and empties the room's light lists |
| `Coll_SweepSphereContacts` | `game` 005E63E0 | 427 | [draft](../../src/game/rooms/collision/collision.c#L499) | Tests a moving character, as a ball of radius r going from "from" to "to", against the walls, and works out the push that keeps it out of them |
| `LightKey_Interpolate` | `game` 00681820 | 473 | [draft](../../src/game/rooms/lights/lights_cutscene_and_orange_f1.c#L62) | Moves a cutscene light's work on by one frame: between its key and the next one (position by a curve, colours, radius and the last value in even steps), or fixed to the key when it is the last |

## Game: scripts

The scripts that run a room's events.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006D3B60` | `game` 006D3B60 | 155 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Called by Thanatos\_ScriptedPatrolWalkStep, func\_006D1150. Calls or\_primary\_motion\_track\_flags\_82, Enemy\_StartMotionForSet, func\_006D4380 |
| `Script_RunForAllPlayers` | `game` 006CCEE0 | 179 | [draft](../../src/game/scripts/scripts_room_script_online.c#L145) | Runs room script thread t (Script\_RunThread calls it) |
| `ScriptOp_MoveEnemySetToPlayer` | `game` 006626A0 | 185 | [draft](../../src/game/scripts/script_ops_pair_flag_and_room_pick_f1.c#L64) | Draft state: the steps are right, only the compiler's choice of working places differs; 124 four-byte words of the built code differ from the original |
| `Thanatos_UpdateScripted` | `game` 006CFD10 | 197 | [scripts_give_partner_item_f1.c](../../src/game/scripts/scripts_give_partner_item_f1.c) | Its name says: Thanatos UpdateScripted |
| `render_registered_timer_digits_or_pulsing_status_glyph_candidate` | `game` 00589FB0 | 232 | [room_script_instructions.c](../../src/game/scripts/room_script_instructions.c) | Its name says: render registered timer digits or pulsing status glyph |
| `Thanatos_ScriptedRouteAheadStep` | `game` 006D0D40 | 260 | [scripts_11_f1.c](../../src/game/scripts/scripts_11_f1.c) | Its name says: Thanatos ScriptedRouteAheadStep |
| `Thanatos_ScriptedChaseWalkStep` | `game` 006D2160 | 269 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Its name says: Thanatos ScriptedChaseWalkStep |
| `Thanatos_ScriptedPatrolWalkStep` | `game` 006D03B0 | 289 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Its name says: Thanatos ScriptedPatrolWalkStep |
| `Thanatos_ScriptedChaseRunStep` | `game` 006D25A0 | 354 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Its name says: Thanatos ScriptedChaseRunStep |
| `Thanatos_ScriptedJumpAtTarget` | `game` 006D2C90 | 417 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Its name says: Thanatos ScriptedJumpAtTarget |

## Game: talk

Spoken lines and when they are said.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `SlotTask_TurnSlotMatrix` | `game` 00684600 | 201 | [draft](../../src/game/talk/speech/speech_5_f1.c#L220) | SlotTask\_TurnSlotMatrix, the turn task the comment above describes: it turns one part of the room's model |
| `Speech_Update` | `game` 00687420 | 405 | [draft](../../src/game/talk/speech/speech.c#L1130) | Every frame (from Speech\_UpdateAll), plays speech s on screen on channel ch (0 our own player's; 1 the others', one line lower): each line of its text fades in over 8 frames (about a quarter of a ... |

## Menus: inventory map and files

The inventory screen, the item box, the map, the file reader and item messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `find_floor_of_room` | `game` 006A8860 | 66 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L576) | Finds which floor of the map a room is on, given a height y (game units): it looks only at floors lower than the floor above y, and gives the first of them whose parts include the room |
| `draw_screen_tab_strip` | `game` 006AA100 | 66 | [draft](../../src/menus/inventory_map_and_files/item_cursor_and_tab_strip_f1.c#L183) | the chosen column Draws the strip at the top of the item message window: the three columns' backgrounds, then the chosen column's highlight over it, all 28 pixels down, and moves the background's ... |
| `store_position_record` | `game` 006B9A20 | 76 | [draft](../../src/menus/inventory_map_and_files/item_message_files_f1.c#L390) | Puts a position record (a place on the map to mark) into the table of 64: a kind 5 record goes in as kind 4; a record with the same id is replaced when it is kind 4 (else the new one is dropped); ... |
| `mark_room_seen` | `game` 006AB300 | 89 | [draft](../../src/menus/inventory_map_and_files/files_and_map_3.c#L202) | Marks a room as seen on the map (reloading the map first when it is loaded) and marks every door mark of the room's groups |
| `load_files_screen_data` | `game` 006A5A30 | 92 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L121) | Loads the files page's background picture (the first time only) and the scenario's file texts after it, past the map in the map's memory |
| `func_006AAE20` | `game` 006AAE20 | 103 | [draft](../../src/menus/inventory_map_and_files/files_and_map_f1.c#L303) | Queues the files screen's four background sprites (D\_006FFB70) after func\_006AAB60, unless D\_0048C00E is clear or this player's flag 0x1000 is set: the second with the picture for the virus level ... |
| `ItemMenu_FillCells` | `game` 006AE0F0 | 159 | [item_notice_f1.c](../../src/menus/inventory_map_and_files/item_notice_f1.c) | Its name says: ItemMenu FillCells |
| `func_006ABD70` | `game` 006ABD70 | 165 | [menu_setup_and_item_actions.c](../../src/menus/inventory_map_and_files/menu_setup_and_item_actions.c) | Called by Msg\_ShowNext, GamePhase\_ChangeRoom. Calls load\_loading\_message, set\_window\_text\_en, set\_window\_text\_jp |
| `func_006AAB60` | `game` 006AAB60 | 175 | [files_and_map_f1.c](../../src/menus/inventory_map_and_files/files_and_map_f1.c) | Called by func\_006AAE20. Calls bounce\_spark\_in\_box |
| `gameplay_ui_update_dispatch` | `game` 006AC510 | 175 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L920) | Runs the in-game menu for one frame during play: reads the pad, updates the virus meter, then acts on the open page (see the file's top) |
| `append_background_sprite` | `game` 006A9E20 | 176 | [draft](../../src/menus/inventory_map_and_files/menu_sprite_packets_f1.c#L283) | Adds one sprite of the files page's backdrop to its packet: the blend and test settings (only what changed since the last sprite), the picture settings and the box, scaled to the screen's width over ... |
| `append_item_icon_sprite` | `game` 006A8FA0 | 192 | [draft](../../src/menus/inventory_map_and_files/item_icon_packets.c#L141) | Adds the drawing commands of an item icon: a copy order that sends its picture to the graphics chip, then one picture drawn scaled to the screen's width (640 dots in the game's own measure) and ... |
| `initialize_map_texture_three_palettes` | `game` 006A69F0 | 219 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L405) | Sets the map screen (gMapScreen) up from the opened map: its tables, its picture size, three palettes (the second colour is dark green in the second and dark red in the third) and two lists of copy ... |
| `append_map_tile_sprite_packet_from_cached_uv_and_draw_state_candidate` | `game` 006A9620 | 220 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Its name says: append map tile sprite packet from cached uv and draw state |
| `place_inventory_cursor` | `game` 006AEA40 | 268 | [draft](../../src/menus/inventory_map_and_files/item_cursor_and_tab_strip_f1.c#L56) | Works out where the item menu's cursor sits on screen, in pixels, for entry `entry` of player `player`'s list, and stores it with the entry's double-width mark (an item that takes a whole row) in one ... |
| `func_006B4470` | `game` 006B4470 | 306 | [item_screen_icons_f1.c](../../src/menus/inventory_map_and_files/item_screen_icons_f1.c) | Called by func\_006B5B60. Calls draw\_item\_icon\_entry, draw\_local\_extra\_storage\_icon |
| `Menu_LoadPlayerItems` | `game` 006AD960 | 307 | [item_icon_packets.c](../../src/menus/inventory_map_and_files/item_icon_packets.c) | Its name says: Menu LoadPlayerItems |
| `init_files_background` | `game` 006A6140 | 311 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L172) | Sets the files page's background up from its picture: 16 colour tables (palettes: the lists of colours a picture's dots pick from) after the picture, two lists of copy orders after them that send ... |
| `func_006AE420` | `game` 006AE420 | 314 | [item_message_files_f1.c](../../src/menus/inventory_map_and_files/item_message_files_f1.c) | Called by pickup\_confirmation\_ui\_service, GamePhase\_Playing, gameplay\_ui\_update\_dispatch. Calls close\_status\_menu, hide\_virus\_meter, load\_item\_message\_files |
| `func_006B5B60` | `game` 006B5B60 | 349 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by draw\_inventory\_screen. Calls draw\_ui\_sprites, func\_006B4470 |
| `func_006AA210` | `game` 006AA210 | 417 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by queue\_menu\_background. Calls append\_background\_sprite, write\_background\_scroll\_uv |
| `func_006B4C70` | `game` 006B4C70 | 431 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by draw\_inventory\_screen. Calls is\_item\_page\_ready, item\_shows\_count, is\_countable\_item |

## Online: game session, keeping players in step

Telling the other players of an online game what happens here, and acting on what they tell.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Char_PickPlayerToHelp` | `game` 0061F060 | 105 | [draft](../../src/online/game_session/keeping_players_in_step/online.c#L171) | Picks a player within 100 game units that this character can help: one standing, walking or in motion kind 3 who is in danger or dying |

## Libraries: engine

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `mwPlyFxGetLumiPrm` | `main` 00161C20 | 28 | [draft](../../libraries/cri/sofdec/mwsfsfx_scan3.c#L52) | Gives how a movie is made see-through by brightness: the two brightness limits (0 to 255), and whether it is the "dark is solid" way (1) or not (0) |
| `memcpy` | `main` 00107B50 | 44 | [libc_125660.c](../../libraries/open_source/newlib/libc_125660.c) | Its name says: memcpy |
| `memmove` | `main` 00107C00 | 65 | [draft](../../libraries/open_source/newlib/newlib_2.c#L40) | Copies bytes from one place to another, safely even when the two areas overlap (the C library's memmove) |
| `Sofdec_latch_first_picture_offset` | `main` 0016EF70 | 66 | [draft](../../libraries/cri/sofdec/sfmpv_scan5.c#L367) | Records, once, how far the first picture to be shown lies from the track's start |
| `_SearchEntry` | `main` 00183E20 | 160 | [draft](../../libraries/sony/not_identified/func_002B8260_f1.c#L34) | Looks for a name in one folder of a memory card, reading the folder a block (1,024 bytes, two entries) at a time |

Made by `tools/todo.py`.
