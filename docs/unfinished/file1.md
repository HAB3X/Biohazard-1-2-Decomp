# File 1: functions that are left

475 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: camera

The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `RoomCam_ChooseAndUpdate` | `game` 0058E7B0 | 228 | [draft](../../src/game/camera/room_cameras.c#L559) | Once a frame: picks the camera (the one held by unk6, else the highest-priority one whose zone our player is in, keeping the current one among equals); a new camera waits up to 8 frames when it ranks ... |
| `RoomCam_IsPlayerInside` | `game` 0058F720 | 418 | [draft](../../src/game/camera/room_cameras.c#L283) | Whether our player (10 up) is inside camera c's zone (eight corners) |

## Game: combat

Hit shapes and damage.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `push_players_behind_wall` | `game` 006BE610 | 81 | [draft](../../src/game/combat/hit_shapes/push_walls.c#L81) | Holds the players back from the wall at actor wall->obj: a player with y below -870 is moved to 200 units before the actor's z when it has got past that point |
| `find_segment_sphere_boundary_point_with_additional_admission_margin_candidate` | `game` 00549BB0 | 186 | [hit_sphere_contacts.c](../../src/game/combat/hit_shapes/hit_sphere_contacts.c) | Its name says: find segment sphere boundary point with additional admission margin |
| `resolve_directed_angular_volume_contact_point_candidate` | `game` 006BDEA0 | 274 | [overlap_tests.c](../../src/game/combat/hit_shapes/overlap_tests.c) | Its name says: resolve directed angular volume contact point |
| `resolve_body_overlap` | `game` 006BC150 | 297 | [draft](../../src/game/combat/hit_shapes/actor_pushing.c#L88) | Finds the registered actor of the kinds in `mask` that actor o (registered as entry i, with hit shape `shape`) overlaps most, and pushes the pair apart (push\_actor\_pair\_apart) when o is a character, ... |
| `test_capsule_capsule_overlap` | `game` 006BD1F0 | 692 | [draft](../../src/game/combat/hit_shapes/overlap_tests.c#L137) | Tests capsule A against capsule B (their radii added): returns 1 when they overlap, and writes in `push` the move that takes B out of A, as the draft below computes it |
| `func_00549EA0` | `game` 00549EA0 | 744 | [hit_sphere_contacts.c](../../src/game/combat/hit_shapes/hit_sphere_contacts.c) | Called by Contact\_SweepSegment, Contact\_SweepSegmentWithMargin. Calls Coll\_IsBlockedOnGrid0, find\_segment\_sphere\_boundary\_point\_with\_additional\_admission\_margin\_candidate, Hit\_TestSegmentSphere |

## Game: effects

Smoke, sparks, blood and other effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `sample_parent_bound_effect_then_hold_fade_and_emit_type1e_parent_particles` | `game` 00622140 | 213 | [effect_texture_offsets_and_spinners.c](../../src/game/effects/effect_texture_offsets_and_spinners.c) | Its name says: sample parent bound effect then hold fade and emit type1e parent particles |
| `Effect_SampleTrackPose` | `game` 00560080 | 223 | [draft](../../src/game/effects/effect_part_track_readers_f1.c#L25) | Samples every channel of one part's tracks at the effect's frame into out: position and scale (the key's value over 16) and the three angles as 16-bit turns |
| `func_005B9E50` | `game` 005B9E50 | 254 | [effect_on_floor_81_and_heights.c](../../src/game/effects/effect_on_floor_81_and_heights.c) | Calls Effect\_Free, Coll\_GetFloorHeight, Effect\_Spawn |
| `Effect_SpawnCharacterSplashes` | `game` 005B99B0 | 294 | [draft](../../src/game/effects/effects.c#L177) | The splashes a character makes: for each of its bones in the table of splash bones (the effect's kind picks the set), one splash where the bone is in the water's band and one where it crosses the ... |
| `func_00623570` | `game` 00623570 | 296 | [effects.c](../../src/game/effects/effects.c) | Calls RoomLight\_SetCurrent, Effect\_Free |
| `update_resource_bound_render_work_parent_identity_child_sampling_and_fade_lifecycle_candidate` | `game` 00622F00 | 390 | [effect_sampled_updates.c](../../src/game/effects/effect_sampled_updates.c) | Its name says: update resource bound render work parent identity child sampling and fade lifecycle |

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Enemy_PickRandomWait` | `game` 006031E0 | 29 | [draft](../../src/game/enemies/targeting/targeting_angles.c#L33) | One of the eight waits in row of D\_006F7700 at random, in game frames (at least 1) |
| `Enemy_DecayInterest` | `game` 006054B0 | 34 | [draft](../../src/game/enemies/targeting/targeting_f1.c#L99) | Lowers how well t knows a player (group 0) or NPC (group 1), by a step that shrinks as the divisor grows; it goes back to 0 when it leaves 0 to 0x1FFF. |
| `Angle_TurnStepToward` | `game` 00603530 | 36 | [draft](../../src/game/enemies/targeting/targeting_angles.c#L48) | How far to turn from one angle towards another this time: limit, or a single unit once less than limit is left; 0 when they are equal |
| `Neptune_PickStartPosition` | `game` 0069A6E0 | 52 | [draft](../../src/game/enemies/neptune_shark/neptune_shark_hit_f1.c#L35) | Puts the shark at its start: level with the player in z, or at a random point along the pool two times in three, facing across the pool |
| `Zombie_ChooseStepByHomeDistance` | `game` 00676E30 | 53 | [draft](../../src/game/enemies/zombie/zombie_choose_by_home_f1.c#L32) | Picks its next step by how far it is from home: idling when it is within its circle, going back home when it is outside it |
| `Enemy_RollWaitByDifficulty` | `game` 00603260 | 77 | [draft](../../src/game/enemies/targeting/targeting_interest_and_waits.c#L51) | One of kind's eight waits at random, by the difficulty (D\_006F7740, in seconds), scaled by the percentage the weapon that hit t has in D\_006F79E0, in game frames (at least 1) |
| `Thanatos_CompareFloorWithDoor` | `game` 006C0BE0 | 89 | [draft](../../src/game/enemies/thanatos/thanatos_turn_and_wait_f1.c#L143) | Compares where it stands with the door it is heading for, by Thanatos\_GetRoomFloorBand's number for a place in the room |
| `Crowd_Update` | `game` 00662EB0 | 105 | [draft](../../src/game/enemies/crowd/crowd_update_f1.c#L18) | Runs the crowd enemy for a frame: the first time it takes a figure for each place in its row of the table and starts each at a random point of its sway; after that it only sways them |
| `Enemy_UpdateAll` | `game` 006897A0 | 117 | [draft](../../src/game/enemies/placement/placement.c#L473) | Runs every enemy of the room for one frame: its step function, its move and its hit, in list order |
| `func_00663560` | `game` 00663560 | 125 | [low_detail_zombie.c](../../src/game/enemies/low_detail_zombie.c) | Called by Room\_UpdateDoorsAndSwitches |
| `find_nearest_route_point_index_for_neighbor_filters_candidate` | `game` 005CD380 | 128 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Its name says: find nearest route point index for neighbor filters |
| `func_006C4EE0` | `game` 006C4EE0 | 161 | [thanatos_count_apart_frames.c](../../src/game/enemies/thanatos/thanatos_count_apart_frames.c) | Called by Thanatos\_WanderStep, Thanatos\_WaitStep, func\_006C15C0. Calls Enemy\_IsRunByThisMachine, Thanatos\_GetRoomFloorBand, flGetHierarchySI |
| `follow_resolved_record_destination_with_periodic_dynamic_probe_and_route_refresh` | `game` 0066A080 | 173 | [zombie_hidden_waits_f1.c](../../src/game/enemies/zombie/zombie_hidden_waits_f1.c) | Its name says: follow resolved record destination with periodic dynamic probe and route refresh |
| `GiantBee_SetStepTimers` | `game` 006979D0 | 174 | [draft](../../src/game/enemies/giant_bee/giant_bee_actions.c#L60) | Sets the wait (timer1) and the heading to keep that each step of action 1 starts with |
| `steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate` | `game` 005F1D90 | 176 | [licker_steps_f1.c](../../src/game/enemies/licker/licker_steps_f1.c) | Its name says: steer actor 61c3e0 away from surface boundaries or segments |
| `Zombie_WaitForEventThenLeave` | `game` 00672060 | 179 | [draft](../../src/game/enemies/zombie/zombie.c#L918) | An enemy waiting for event flag 0xBB1 (in its own time, 0xBB2 tenths of a second): it idles (motion 0x58 from a random frame) until the flag is set, then starts motion 0x25 or 0x10 (or, in step 2, ... |
| `Char_FindAimTarget` | `game` 0062D3B0 | 188 | [draft](../../src/game/enemies/scissortail/aim_target_f1.c#L19) | Aims at the nearest enemy o can see within range, ahead of it and at about its height, and returns it (0: none) |
| `Licker_KnockedOffSurfaceStep` | `game` 005EE5B0 | 191 | [draft](../../src/game/enemies/licker/licker_steps_f1.c#L414) | Action 3, step 3 |
| `func_0062A8A0` | `game` 0062A8A0 | 192 | [scissortail_set_action.c](../../src/game/enemies/scissortail/scissortail_set_action.c) | Called by Scissortail\_WalkRoute, chase\_target\_using\_motion8\_route\_goal, chase\_target\_using\_motion9\_route\_goal. Calls Grid\_ShortenSegment, heading\_to\_target\_aligned, S16\_ClampAbs |
| `delay_hidden_interaction_restore_then_replay_directional_walk_until_duration_expiry` | `game` 00671430 | 192 | [zombie_hidden_waits_f1.c](../../src/game/enemies/zombie/zombie_hidden_waits_f1.c) | Its name says: delay hidden interaction restore then replay directional walk until duration expiry |
| `Moth_StayOutsideWalls` | `game` 005CCA50 | 195 | [draft](../../src/game/enemies/giant_moth/moth_f1.c#L1455) | In scenario 0x23, room 0x18, pushes the moth back out when its step crossed one of three fixed walls |
| `retain_top_four_target_scores_and_emit_compact_rank_words_candidate` | `game` 0060EB40 | 196 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: retain top four target scores and emit compact rank words |
| `configure_actor_motion_with_node_layout_admission_candidate` | `game` 005A17B0 | 200 | [motion_change.c](../../src/game/enemies/common/motion_change.c) | Its name says: configure actor motion with node layout admission |
| `func_00629C30` | `game` 00629C30 | 208 | [scissortail_set_action.c](../../src/game/enemies/scissortail/scissortail_set_action.c) | Called by Scissortail\_Update. Calls Grid\_ShortenSegment, Scissortail\_CheckSideWall, Scissortail\_BuildMatrixAndMove |
| `func_00605140` | `game` 00605140 | 211 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Called by Enemy\_ScoreTargetInView. Calls Enemy\_TableRowHasBits |
| `func_006295B0` | `game` 006295B0 | 217 | [scissortail_dispatch.c](../../src/game/enemies/scissortail/scissortail_dispatch.c) | Called by Scissortail\_Update. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `sample_two_actor_joint_surface_heights_and_approach_incline_angles_candidate` | `game` 00679960 | 221 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Its name says: sample two actor joint surface heights and approach incline angles |
| `func_00626050` | `game` 00626050 | 223 | [scissortail_dispatch.c](../../src/game/enemies/scissortail/scissortail_dispatch.c) | Calls Scissortail\_StartMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `select_actor_surface_variant_transition_from_target_geometry_candidate` | `game` 0057E3E0 | 224 | [actions.c](../../src/game/enemies/gamma_hunter/actions.c) | Its name says: select actor surface variant transition from target geometry |
| `tick_six_node_curve_phases_and_random_heading_wander` | `game` 00663A40 | 224 | [low_detail_zombie_f1.c](../../src/game/enemies/low_detail_zombie_f1.c) | Its name says: tick six node curve phases and random heading wander |
| `prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate` | `game` 005F28F0 | 225 | [licker_choose_and_start.c](../../src/game/enemies/licker/licker_choose_and_start.c) | Its name says: prepare actor 61c3e0 goal distance scale and pitch blended action |
| `probe_oriented_lateral_segment_and_admit_turn_on_height_or_missing_contact_candidate` | `game` 0062B4F0 | 225 | [scissortail_f1.c](../../src/game/enemies/scissortail/scissortail_f1.c) | Its name says: probe oriented lateral segment and admit turn on height or missing contact |
| `func_005F0B50` | `game` 005F0B50 | 229 | [licker.c](../../src/game/enemies/licker/licker.c) | Called by dispatch\_actor\_61c3e0\_root\_with\_surface\_modes\_and\_collision\_admission\_candidate. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `func_0057AA10` | `game` 0057AA10 | 230 | [gamma_hunter_resume_and_turn.c](../../src/game/enemies/gamma_hunter/gamma_hunter_resume_and_turn.c) | Calls GammaHunter\_PlayMotion, Actor\_AdvanceMotionTracks, Actor\_SetTrackRestartMarks |
| `func_006C2410` | `game` 006C2410 | 230 | [thanatos_turn_and_wait_f1.c](../../src/game/enemies/thanatos/thanatos_turn_and_wait_f1.c) | Calls Thanatos\_SetMotion, Actor\_AdvanceMotionTracks, Actor\_ClearTrackRestartMarks |
| `classify_actor_state_tuple_for_snapshot_policy_candidate` | `game` 0060D820 | 231 | [enemy_damage_and_route_goal.c](../../src/game/enemies/common_update/enemy_damage_and_route_goal.c) | Its name says: classify actor state tuple for snapshot policy |
| `func_0057B140` | `game` 0057B140 | 232 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls Grid\_ShortenSegment, Coll\_GetFloorHeight, GammaHunter\_StartAction |
| `func_006BFE80` | `game` 006BFE80 | 232 | [thanatos_turn_and_wait_f1.c](../../src/game/enemies/thanatos/thanatos_turn_and_wait_f1.c) | Calls Enemy\_PickTarget, Nav\_NeighbourToward, Thanatos\_ChooseNext |
| `probe_actor_61c3e0_forward_surface_transition_and_reposition_candidate` | `game` 005F11F0 | 234 | [licker_steps_f1.c](../../src/game/enemies/licker/licker_steps_f1.c) | Its name says: probe actor 61c3e0 forward surface transition and reposition |
| `func_0062CF10` | `game` 0062CF10 | 236 | [scissortail_f1.c](../../src/game/enemies/scissortail/scissortail_f1.c) | Called by Char\_UpdateHeldItem. Calls Player\_StartVibration, construct\_positioned\_dual\_pool\_transient, dispatch\_nine\_contact\_effect\_styles\_and\_construct\_resource\_children\_candidate |
| `func_006C0DA0` | `game` 006C0DA0 | 236 | [thanatos_attack_f1.c](../../src/game/enemies/thanatos/thanatos_attack_f1.c) | Calls Thanatos\_SetMotion, Enemy\_IsInView, Thanatos\_SetTurnToPoint |
| `func_006BEE80` | `game` 006BEE80 | 238 | [thanatos_f1.c](../../src/game/enemies/thanatos/thanatos_f1.c) | Calls Enemy\_FindFirstPlayerInPlay, Thanatos\_Hide, Thanatos\_SetMotion |
| `func_00659040` | `game` 00659040 | 243 | [g_mutant_pattern_choice.c](../../src/game/enemies/g_mutant/g_mutant_pattern_choice.c) | Called by func\_00655B10. Calls Model\_SetPartRotation |
| `func_00673DB0` | `game` 00673DB0 | 252 | [zombie_chase_and_grab_hold_f1.c](../../src/game/enemies/zombie/zombie_chase_and_grab_hold_f1.c) | Calls Actor\_RotateVector, Zone\_Trigger, Enemy\_EnterAction |
| `func_00626880` | `game` 00626880 | 256 | [scissortail_dispatch.c](../../src/game/enemies/scissortail/scissortail_dispatch.c) | Calls Scissortail\_StartMotion, Actor\_AdvanceMotionTracks, Actor\_SetTrackRestartMarks |
| `func_005D5C20` | `game` 005D5C20 | 272 | [dog_action_dispatchers.c](../../src/game/enemies/dog/dog_action_dispatchers.c) | Calls Dog\_ChangeMotion, Sound\_StartFromBank, Actor\_AdvanceMotionTracks |
| `Zombie_SetWait` | `game` 006782F0 | 279 | [draft](../../src/game/enemies/zombie/zombie_hit_and_wait.c#L264) | frames per game frame Sets an enemy's wait before its next move from its action and step: a fixed, random or difficulty-scaled number of frames (-1 when a downed fighter should not wait at all) |
| `func_00617440` | `game` 00617440 | 285 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, classify\_actor\_state\_tuple\_for\_snapshot\_policy\_candidate |
| `update_paired_same_yaw_two_descriptor_ground3_release_candidate` | `game` 00615840 | 286 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired same yaw two descriptor ground3 release |
| `initialize_actor_655560_variant_resources_bounds_support_and_entry_state_candidate` | `game` 00624070 | 287 | [scissortail_f1.c](../../src/game/enemies/scissortail/scissortail_f1.c) | Its name says: initialize actor 655560 variant resources bounds support and entry state |
| `replay_roster_interaction_class_into_motion_wait_or_three_clip_chain` | `game` 00670FB0 | 287 | [zombie_hidden_waits_f1.c](../../src/game/enemies/zombie/zombie_hidden_waits_f1.c) | Its name says: replay roster interaction class into motion wait or three clip chain |
| `primary_three_state3_ballistic_response_away_from_bound_entity_candidate` | `game` 0057C390 | 290 | [shared_actions.c](../../src/game/enemies/gamma_hunter/shared_actions.c) | Its name says: primary three state3 ballistic response away from bound entity |
| `tick_actor_6055e0_secondary_five_approach_obstacle_and_reversal_candidate` | `game` 005D4F00 | 290 | [dog_f1.c](../../src/game/enemies/dog/dog_f1.c) | Its name says: tick actor 6055e0 secondary five approach obstacle and reversal |
| `func_006263D0` | `game` 006263D0 | 297 | [scissortail_dispatch.c](../../src/game/enemies/scissortail/scissortail_dispatch.c) | Calls Scissortail\_StartMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_00604870` | `game` 00604870 | 305 | [targeting_interest_and_waits.c](../../src/game/enemies/targeting/targeting_interest_and_waits.c) | Called by Enemy\_UpdatePlayerInterest. Calls Char\_IsOutOfGame, Enemy\_MeasurePlayerDistance, Enemy\_DecayInterest |
| `choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate` | `game` 005D8060 | 315 | [actions_f1.c](../../src/game/enemies/dog/actions_f1.c) | Its name says: choose actor 6055e0 next action with policy cached target and turn interposition |
| `func_00612210` | `game` 00612210 | 317 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006C15C0` | `game` 006C15C0 | 320 | [thanatos_count_apart_frames.c](../../src/game/enemies/thanatos/thanatos_count_apart_frames.c) | Calls Enemy\_IsInView, Thanatos\_SetMotion, Actor\_ClearTrackRestartMarks |
| `func_006BF270` | `game` 006BF270 | 328 | [thanatos_hide.c](../../src/game/enemies/thanatos/thanatos_hide.c) | Calls Enemy\_SendScenarioMessageOnce, Thanatos\_SetMotion, Actor\_ClearTrackRestartMarks |
| `actor_variant_e_six_phase_related_node_approach_and_rebound_candidate` | `game` 005B25E0 | 341 | [crow.c](../../src/game/enemies/crow/crow.c) | Its name says: actor variant e six phase related node approach and rebound |
| `func_005B1900` | `game` 005B1900 | 345 | [perch_and_landing.c](../../src/game/enemies/crow/perch_and_landing.c) | Calls Crow\_SetMotion, Actor\_SetTrackRestartMarks, flGetHierarchySI |
| `func_005E2340` | `game` 005E2340 | 346 | [alpha_hunter.c](../../src/game/enemies/alpha_hunter/alpha_hunter.c) | Calls Char\_StartDoorOrPose, AlphaHunter\_ChangeMotionNoBlend, Actor\_SetTrackRestartMarks |
| `func_005B0F00` | `game` 005B0F00 | 347 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls Actor\_AdvanceMotionTracks, Enemy\_PickTarget, Crow\_SetMotion |
| `func_00612EF0` | `game` 00612EF0 | 354 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, classify\_actor\_state\_tuple\_for\_snapshot\_policy\_candidate |
| `select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate` | `game` 005D98E0 | 358 | [dog_motion_and_actions.c](../../src/game/enemies/dog/dog_motion_and_actions.c) | Its name says: select target or fixed upper body turn and interpolation count |
| `func_005B2020` | `game` 005B2020 | 366 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls Crow\_SetMotion, Actor\_SetTrackRestartMarks, S16\_ClampAbs |
| `Enemy_ShowHitEffect` | `game` 006039D0 | 368 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | As in the other game: Shows the effect of a hit on an enemy: builds a matrix facing back along the hit direction (flat), picks the effect from the hit kind, changed for some enemy types by the weapon ... |
| `Placement_LoadEnemyList` | `game` 00688640 | 369 | [draft](../../src/game/enemies/placement/placement_enemy_list.c#L125) | Loads the scenario's list of enemies from the disc (e%03d.emd, or sgl\_e%03d.emd offline) and copies the enemies of this difficulty and game variant into the table of enemy sets, noting where each ... |
| `update_paired_response_wait62_active63_and_release4_sequence_candidate` | `game` 00610AC0 | 377 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired response wait62 active63 and release4 sequence |
| `func_006C0220` | `game` 006C0220 | 391 | [thanatos_turn_and_wait_f1.c](../../src/game/enemies/thanatos/thanatos_turn_and_wait_f1.c) | Calls Coll\_IsBlockedOnGrid0, Nav\_NextPoint, Thanatos\_ChooseNext |
| `func_00613480` | `game` 00613480 | 404 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006180F0` | `game` 006180F0 | 407 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00611B80` | `game` 00611B80 | 417 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `update_paired_opposite_yaw_one62_stage_then63_terminal_candidate` | `game` 006149F0 | 418 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired opposite yaw one62 stage then63 terminal |
| `tick_actor_60f710_primary_seven_endpoint_or_point_selected_interaction_candidate` | `game` 005E29E0 | 425 | [alpha_hunter_move_action.c](../../src/game/enemies/alpha_hunter/alpha_hunter_move_action.c) | Its name says: tick actor 60f710 primary seven endpoint or point selected interaction |
| `update_paired_directional_offset_interpolation_yaw_and_health_events_candidate` | `game` 00618F60 | 433 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired directional offset interpolation yaw and health events |
| `func_006C1AC0` | `game` 006C1AC0 | 456 | [thanatos_count_apart_frames.c](../../src/game/enemies/thanatos/thanatos_count_apart_frames.c) | Calls Enemy\_IsInView, Thanatos\_SetMotion, Actor\_ClearTrackRestartMarks |
| `update_paired_same_yaw_two62_stages_then63_release_candidate` | `game` 006142B0 | 461 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired same yaw two62 stages then63 release |
| `update_actor_paired_contact_response_phases_and_partner_signals_candidate` | `game` 0060F3F0 | 490 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update actor paired contact response phases and partner signals |
| `update_paired_opposite_yaw_joint_alignment_then_recoil_and_directional_release_candidate` | `game` 00615080 | 495 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired opposite yaw joint alignment then recoil and directional release |
| `func_00612710` | `game` 00612710 | 503 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `update_paired_timed_turn_wait62_response_with_three_release_branches_candidate` | `game` 00613AD0 | 504 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired timed turn wait62 response with three release branches |
| `probe_actor_61c3e0_surface_basis_boundaries_and_three_segment_continuation_candidate` | `game` 005F15A0 | 506 | [licker_steps_f1.c](../../src/game/enemies/licker/licker_steps_f1.c) | Its name says: probe actor 61c3e0 surface basis boundaries and three segment continuation |
| `update_paired_directional_health_escape_and_terminal_motion_variants_candidate` | `game` 00618750 | 515 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired directional health escape and terminal motion variants |
| `func_00658830` | `game` 00658830 | 515 | [g_mutant_pattern_choice.c](../../src/game/enemies/g_mutant/g_mutant_pattern_choice.c) | Called by func\_00655B10 |
| `func_006178C0` | `game` 006178C0 | 523 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00629F70` | `game` 00629F70 | 588 | [scissortail_set_action.c](../../src/game/enemies/scissortail/scissortail_set_action.c) | Called by Scissortail\_Update. Calls Scissortail\_BuildMatrixAndMove, Scissortail\_CheckSideWall, Grid\_ShortenSegment |
| `Placement_CreateRoomEnemies` | `game` 00688C40 | 617 | [draft](../../src/game/enemies/placement/placement.c#L111) | Creates the enemies of the room the players have entered from its enemy sets, loading their assets and sounds, and the enemies other players' consoles have admitted |
| `func_006110B0` | `game` 006110B0 | 691 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006168B0` | `game` 006168B0 | 738 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, classify\_actor\_state\_tuple\_for\_snapshot\_policy\_candidate |
| `func_00615CC0` | `game` 00615CC0 | 763 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `update_paired_actor_response_with_orientation_banks_terminal_loops_and_partner_offsets_candidate` | `game` 0060FBA0 | 967 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: update paired actor response with orientation banks terminal loops and partner offsets |
| `Zombie_PlayMotionEvents` | `game` 00653870 | 2,213 | [draft](../../src/game/enemies/common/motion_change.c#L33) | The zombie's frame events: sounds (steps and the like) on frames of its motions; standing in water picks the other set |
| `construct_actor_state_message_by_opcode_and_update_snapshot_candidate` | `game` 00606500 | 3,045 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Its name says: construct actor state message by opcode and update snapshot |

## Game: game flow

Starting a game, changing rooms, event flags, record points, the results.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `CharModel_ClearSlot` | `game` 005BB710 | 42 | [draft](../../src/game/game_flow/game_setup/model_loading.c#L191) | Releases the model and the motion set held in a character slot and marks the slot empty |
| `MsgSet_LoadMoves` | `game` 005BFE90 | 42 | [draft](../../src/game/game_flow/game_setup/event_message_scene_end.c#L118) | 20 of 42 words differ, registers and address order only: the original keeps the entry pointer in $t2 and reuses the slot offset for the output base Copies up to 15 (value, extra) entries of a ... |
| `Msg_RunSetMoves` | `game` 005BDEA0 | 84 | [draft](../../src/game/game_flow/messages/message_frame.c#L90) | Each frame of a message: runs the moves of the sets that are due now |
| `configure_scene_actor` | `game` 005C0720 | 102 | [draft](../../src/game/game_flow/game_setup/event_message_scene_end.c#L151) | Fills a scene actor from the roster entry whose character matches (copying the whole actor but keeping its kind), or sets it up fresh when none does, and starts it in action 6; an entry taken over ... |
| `Msg_AttachActor` | `game` 005417C0 | 129 | [draft](../../src/game/game_flow/messages/message_attach_f1.c#L27) | Puts a thing on node n of what it attaches to (a set's or another thing's model; category 10 keeps its node matrices in another list) |
| `GamePhase_Playing` | `game` 005CDB90 | 171 | [draft](../../src/game/game_flow/room_change/game_phase_playing_f1.c#L31) | Phase 2: plays the game, or the map while it is open: runs the frame, counts the play time, and leaves for the message (4), the room change (3), the end of the scenario (12) or the exit (15) when ... |
| `Msg_BeginNext` | `game` 005BC140 | 185 | [draft](../../src/game/game_flow/messages/message_play.c#L256) | Takes the next queued message: collects the players it is for (those in the room of its item's owner, or all), loads it and starts the fade |
| `func_005C08C0` | `game` 005C08C0 | 205 | [message_load.c](../../src/game/game_flow/messages/message_load.c) | Called by Msg\_LoadEventFile |
| `Msg_RunActorMoves` | `game` 005BE4C0 | 248 | [draft](../../src/game/game_flow/messages/message_frame.c#L137) | Each frame of a message: runs the moves of the things that are due now |
| `func_005BC7D0` | `game` 005BC7D0 | 264 | [message_data.c](../../src/game/game_flow/messages/message_data.c) | Called by MsgPlay\_End, Msg\_PlayQueued. Calls Effect\_FreeAllInList, Msg\_ClearActors, Npcs\_ReleaseModels |
| `Msg_ReserveCharacters` | `game` 005C00E0 | 308 | [draft](../../src/game/game_flow/messages/message_actors_f1.c#L47) | When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players) and tells the game which ids are taken |
| `func_005BF950` | `game` 005BF950 | 336 | [event_messages.c](../../src/game/game_flow/game_setup/event_messages.c) | Called by Msg\_LoadResources. Calls Msg\_ReserveCharacters, Msg\_ReleasePlayerModels, Char\_SetFormAndCostume |
| `func_005CECA0` | `game` 005CECA0 | 362 | [screen_pictures.c](../../src/game/game_flow/room_change/screen_pictures.c) | Called by GameTask\_RunPhase. Calls GamePhase\_Enter, func\_005CF250 |
| `func_005CF250` | `game` 005CF250 | 442 | [screen_pictures.c](../../src/game/game_flow/room_change/screen_pictures.c) | Called by func\_005CECA0. Calls GamePhase\_Enter, ErrorPicture\_Load, ErrorPicture\_Draw |
| `func_005D04B0` | `game` 005D04B0 | 536 | [results_f1.c](../../src/game/game_flow/room_change/results_f1.c) | Called by func\_005CFB00. Calls ResultScreen\_DrawFrame, ScreenSprites\_Draw, ResultScreen\_DrawPictureCursor |
| `func_005CFB00` | `game` 005CFB00 | 537 | [results_f1.c](../../src/game/game_flow/room_change/results_f1.c) | Called by GamePhase\_ShowResultsOnline. Calls ResultScreen\_CountEntries, ResultScreen\_DrawStatsPage, ResultScreen\_DrawEventList |
| `func_005D0D10` | `game` 005D0D10 | 553 | [results_f1.c](../../src/game/game_flow/room_change/results_f1.c) | Called by func\_005CFB00. Calls ResultScreen\_DrawFrame, ScreenSprites\_Draw, ResultScreen\_DrawPictureCursor |

## Game: items

Items in the room and in the inventory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `request_take_item_from_zone` | `game` 00562E10 | 62 | [draft](../../src/game/items/room_items/room_items_f1.c#L83) | 4 words in the prologue: the original tests a0 for NULL and copies it to s1 after loading a->who; this copies first and tests s1 |
| `consume_item_by_type_flags` | `game` 00584150 | 83 | [draft](../../src/game/items/inventory/inventory_f1.c#L138) | the result flag lands in s0 and the slot pointer in s1 (swapped), and the two early returns of 0 are laid out differently (about 41 of 83 words differ) |
| `record_local_actor_resource_recipe` | `game` 005861E0 | 152 | [draft](../../src/game/items/inventory/item_swap_and_health_effects.c#L685) | After combining (kind, giving item arg), the file notes it unlocks for o's character (Log\_EventRecordWithValues): character 3's (kinds 15/16) and 4's (17-19), anyone's 0x19 |
| `sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate` | `game` 005C3610 | 187 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: sequence selected resource disassociation request reply and action two five |
| `handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate` | `game` 005C2470 | 196 | [item_actions_4.c](../../src/game/items/item_actions/item_actions_4.c) | Its name says: handle selected resource self or near actor use with slot cleanup |
| `Item_CombineRoomAndHeld` | `game` 005C4400 | 204 | [draft](../../src/game/items/item_actions/item_actions_take_confirmed.c#L159) | Combines the room item `item` with the carried item `held`. `mode` 0 is our own character's request and 1 another player's |
| `swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate` | `game` 005C4B00 | 248 | [item_actions_give_and_take.c](../../src/game/items/item_actions/item_actions_give_and_take.c) | Its name says: swap owned resource contents with peer claims and authority reporting |
| `handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate` | `game` 005C3150 | 281 | [item_actions_4.c](../../src/game/items/item_actions/item_actions_4.c) | Its name says: handle selected resource pair immediate recipe or deferred action and cleanup |
| `Item_StepWeaponParts` | `game` 00682230 | 281 | [draft](../../src/game/items/items_2.c#L30) | regalloc; the original reads v[1..3] through address registers and doesn't fold w - 1 into the address |
| `test_actor_inventory_resource_predicate_by_selector_candidate` | `game` 00584E00 | 320 | [inventory_flagged_item_positions.c](../../src/game/items/inventory/inventory_flagged_item_positions.c) | Its name says: test actor inventory resource predicate by selector |
| `pickup_confirmation_ui_service` | `game` 005C3C70 | 329 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: pickup confirmation ui service |
| `consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate` | `game` 005C5560 | 329 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: consume actor content one nine eight with parameterized instance paths |
| `consume_current_actor_resource_with_cross_room_and_parameterized_instance_paths_candidate` | `game` 005C4FB0 | 363 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: consume current actor resource with cross room and parameterized instance paths |
| `classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate` | `game` 005C2940 | 513 | [item_actions_4.c](../../src/game/items/item_actions/item_actions_4.c) | Its name says: classify ordered resource pair deferred action and reorder id bytes |

## Game: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Npc_WayStand` | `game` 0058C380 | 78 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1367) | Way 0 (standing about): after two frames, a character not busy with something (actions 3-5, 7) goes back to standing |
| `select_hit_response_motion` | `game` 005A6840 | 89 | [draft](../../src/game/not_sorted_yet/prompt_jobs_and_helpers.c#L841) | 8 words: the original builds the two row addresses in other registers (a0/v1 swapped) and starts the loop counter with `andi s5,zero,0xFF` |
| `Job_SpawnEffectOnRoomPlayers` | `game` 005883E0 | 100 | [draft](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c#L1387) | For each player in this room (unk1E2 the room's id) not flagged 0x160, counts its timer in the job (unkC, one s16 a player) down; past 0 it spawns effect 0x1F at (0, -10, 20) turned by the player's ... |
| `CodeEntry_EditDigitsAndRedrawLine` | `game` 005729D0 | 104 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L1202) | The same as CodeEntry\_EditDigitsWithRedraw, redrawing with CodeEntry\_RedrawLine |
| `CodeEntry_EditDigitsAndWriteGlyphs` | `game` 006C98C0 | 104 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L1228) | The same as CodeEntry\_EditDigitsWithRedraw, redrawing with CodeEntry\_WriteGlyphs |
| `CodeInput_EditDigits` | `game` 00586C80 | 109 | [draft](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c#L1340) | Lets the player edit a four-digit code: up and down change the digit under the cursor (0 up to a limit, wrapping), left and right move the cursor, confirm moves on and cancel goes back to a step; ... |
| `Job_AskYesNoSetPlayerFlag` | `game` 005873F0 | 113 | [draft](../../src/game/not_sorted_yet/prompt_jobs_and_helpers.c#L394) | Job: a yes/no prompt (message args[4]); yes plays sound 0x75 and puts player flag args[0] on, no puts it off; 20 frames later (at once for no) our player stops waiting and the job ends |
| `func_005A7B30` | `game` 005A7B30 | 125 | [room_switches_and_routes.c](../../src/game/not_sorted_yet/room_switches_and_routes.c) | Calls Light\_FreeSlot, Task\_Free, func\_006808F0 |
| `spawn_matrix_index_effect54_52_and_ten_randomized_53_parts_candidate` | `game` 005AF390 | 129 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Its name says: spawn matrix index effect54 52 and ten randomized 53 parts |
| `Effect_FillPieceFromTrack` | `game` 005427C0 | 134 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L959) | Fills a piece of a joint effect from the effect's scene track at `index` (counted from 1): its position (with the effect's own offset), colour, angles and scale, shifted to face the camera unless the ... |
| `admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate` | `game` 005924E0 | 141 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Its name says: admit collision proxy by actor class policy and local identity |
| `func_005AF150` | `game` 005AF150 | 143 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by AlphaHunter\_AppearAfterDelay. Calls Effect\_Spawn, Effect\_AllocForId, Effect\_SelectVariant |
| `Zone_SetFlagOnEntry` | `game` 005939C0 | 145 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L640) | A zone of kind 3 that a character steps into: sets an event flag or a player flag that the zone names, and optionally shows a message, for the characters it is meant for |
| `tick_FB7_three_explicit_yaw_alignment_and_control_request_completion_candidate` | `game` 0058CA60 | 146 | [npc_ways.c](../../src/game/not_sorted_yet/npc_ways.c) | Its name says: tick FB7 three explicit yaw alignment and control request completion |
| `Job_AskThenSwapCameras` | `game` 00545A30 | 147 | [draft](../../src/game/not_sorted_yet/prompt_jobs_and_helpers.c#L244) | Job: forces room camera args[3] and asks a yes/no question (message args[1]) |
| `Job_WatchRoomCounterWithBurstsB` | `game` 005714D0 | 162 | [draft](../../src/game/not_sorted_yet/place_actor_from_scene_record.c#L297) | The same job as Job\_WatchRoomCounterWithBurstsA with another set of effects, sounds and event flags (0x105 at 80, 0x104 at 0) |
| `func_005A8590` | `game` 005A8590 | 167 | [item_follow_bone_basis.c](../../src/game/not_sorted_yet/item_follow_bone_basis.c) | Calls ItemActor\_New, ItemActor\_Free, Task\_Free |
| `spawn_table_selected_actor_effect_and_position_notification_candidate` | `game` 005AD030 | 167 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: spawn table selected actor effect and position notification |
| `Shot_FlyStraightThenReplace` | `game` 00553FD0 | 170 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L606) | Flies a thrown pose effect forward 50 units a frame; when its time runs out or it hits, it is replaced by the effect a table names (a white flash for 0x6B) or is released |
| `func_00548520` | `game` 00548520 | 179 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by Pose\_LaunchArc, tick\_upward\_falling\_pose\_work, Shot\_StepDropBelowFloor. Calls Coll\_GetFloorHeight, Effect\_SpawnStandard, Effect\_InitScaledAndTinted |
| `Job_WatchRoomCounterWithBurstsA` | `game` 005711F0 | 181 | [draft](../../src/game/not_sorted_yet/place_actor_from_scene_record.c#L220) | draft, same behaviour: registers match; the original tests value &lt;= 0x50 once in the delay slot of the first branch, the draft tests it again (186 against 181 instructions) A job that watches one of ... |
| `spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate` | `game` 005ACD50 | 181 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: spawn contact style effect group with special resources and mutable position |
| `spawn_actor_effect_c6_with_random_mode_count_candidate` | `game` 005AD5B0 | 181 | [char_motion_and_held_item_f1.c](../../src/game/not_sorted_yet/char_motion_and_held_item_f1.c) | Its name says: spawn actor effect c6 with random mode count |
| `tick_channel_gated_actor_pose_request_three_with_saved_cleanup_phase_candidate` | `game` 00589770 | 186 | [prompt_jobs_and_helpers.c](../../src/game/not_sorted_yet/prompt_jobs_and_helpers.c) | Its name says: tick channel gated actor pose request three with saved cleanup phase |
| `dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate` | `game` 005AC3D0 | 193 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Its name says: dispatch actor contact effect type to bounded emission helpers |
| `Job_MoveRoomLift` | `game` 006C90C0 | 193 | [draft](../../src/game/not_sorted_yet/place_actor_from_scene_record.c#L878) | Runs the lift of a puzzle room while a player is in room 62: it raises or lowers the room's models, and when its time is up sets its event flag and ends |
| `dispatch_nine_contact_effect_styles_and_construct_resource_children_candidate` | `game` 005AC8D0 | 194 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: dispatch nine contact effect styles and construct resource children |
| `select_resource_use_action_from_quantity_class_template_and_character_flags` | `game` 005562F0 | 197 | [weapon_load_and_gun_elevation.c](../../src/game/not_sorted_yet/weapon_load_and_gun_elevation.c) | Its name says: select resource use action from quantity class template and character flags |
| `Zone_StartDoorWalkFromKind1` | `game` 005921B0 | 202 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L726) | Hands the character standing in a door's zone its door: the door's id, motion, facing and where to start; for this machine's own character it also notes the room it goes to, and raises the zone's ... |
| `tick_actor_category_eight_four_digit_code_entry_candidate` | `game` 006C9530 | 203 | [place_actor_from_scene_record.c](../../src/game/not_sorted_yet/place_actor_from_scene_record.c) | Its name says: tick actor category eight four digit code entry |
| `Char_GetStrideFrame` | `game` 005A6FF0 | 204 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1630) | The frame a switch to motion (0x2003, 0x2005, 0x2010, 0x2013) starts on, keeping the stride's phase from the current one; else Char\_MapFrameToMotion's |
| `Zone_ShowMessageOnEntry` | `game` 00593FE0 | 205 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L711) | A zone of kind 5 that a character steps into: shows its message (picked by a flag, an item or an event, per character, or one of a run counted by visits), forces a room camera when the zone names ... |
| `func_00547680` | `game` 00547680 | 207 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Calls Effect\_StepKeyedChannel |
| `func_00547AA0` | `game` 00547AA0 | 208 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by Effect\_StartWithNoMotion. Calls Effect\_SampleTrackPose, Eff\_SamplePieceChannels, func\_00547E10 |
| `Char_FindEnemyInView` | `game` 0062D700 | 209 | [draft](../../src/game/not_sorted_yet/character_common_work.c#L77) | The nth enemy in o's view, nearest first, or NULL. It has to be up and about (0xC94 bit 0 clear), within range, at most 300 above and 100 below, in sight, and within half of fov of o's heading: by ... |
| `Enemy_RunKnockbacks` | `game` 00577870 | 212 | [draft](../../src/game/not_sorted_yet/enemy_messages_knockback_and_motions.c#L245) | Runs an enemy's two knockbacks (a push that fades out), with their strengths in defs |
| `func_00590D90` | `game` 00590D90 | 216 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Calls Zone\_Alloc, create\_type84\_proxy, create\_inactive\_type85\_proxy |
| `Char_WalkToSpotThenSlideWithMotion` | `game` 0054ECE0 | 221 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: Char WalkToSpotThenSlideWithMotion |
| `collision_proxy_consume_query_or_destroy_inventory_content_and_publish_flag_candidate` | `game` 00593C10 | 226 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Its name says: collision proxy consume query or destroy inventory content and publish flag |
| `func_005510C0` | `game` 005510C0 | 228 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Called by Char\_FindPosePlace |
| `RoomCamera_UpdateOverride` | `game` 0058E420 | 228 | [draft](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c#L761) | Once a frame, runs the room camera's special views: following a character who uses an item (kind 1) or goes through a door (kind 2), a timed forced camera (kinds 3 and 4) and a camera task with four ... |
| `func_005489B0` | `game` 005489B0 | 229 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Called by Effect\_WaitThenShow. Calls Coll\_GetFloorHeight, play\_bank\_12\_sound\_when\_tagged, Effect\_Spawn |
| `push_shape_contacts_outside_sliding_model_xz_rectangle_candidate` | `game` 00575980 | 229 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Its name says: push shape contacts outside sliding model xz rectangle |
| `func_005E31F0` | `game` 005E31F0 | 231 | [func_005E30B0_f1.c](../../src/game/not_sorted_yet/func_005E30B0_f1.c) | Called by AlphaHunter\_Update. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `solve_two_link_model_constraint` | `game` 005A5380 | 239 | [draft](../../src/game/not_sorted_yet/model_bones_and_leg_chains.c#L143) | The chain's first bone: aims the two bones at the target (0xAC), bending at the middle by the cosine rule, or straight when it is out of reach; the up vector by mode (0 none, 1 in the parent's frame, ... |
| `spawn_table_counted_directional_type19_effect_burst_candidate` | `game` 005ADE70 | 241 | [actor_bursts_and_glints.c](../../src/game/not_sorted_yet/actor_bursts_and_glints.c) | Its name says: spawn table counted directional type19 effect burst |
| `create_type84_proxy` | `game` 00595710 | 243 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L347) | For a door zone (kind 0), makes a zone of kind 0x84: the same box in the door model's frame, with its two corners nearest the model's plane pushed half its depth out and the other two four depths in |
| `func_006CBB10` | `game` 006CBB10 | 251 | [slot_slide_and_event_jobs_f1.c](../../src/game/not_sorted_yet/slot_slide_and_event_jobs_f1.c) | Calls Camera\_ForceRoomCamera, Actor\_QueueReaction, create\_callback\_task |
| `Char_StepReadyWeapon` | `game` 00555210 | 256 | [draft](../../src/game/not_sorted_yet/not_sorted_yet_f1.c#L282) | The standing ready-weapon action of a player: takes the weapon out, starts the aim, the fire or the reload from the buttons, and counts down the repeat delay |
| `spawn_category_selected_effect8f_and_seeded90_cloud_candidate` | `game` 005AF890 | 256 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | Its name says: spawn category selected effect8f and seeded90 cloud |
| `Job_AskThreeChoicesThenReply` | `game` 00545050 | 266 | [draft](../../src/game/not_sorted_yet/room_jobs_f1.c#L183) | A job that asks a three-answer question |
| `Zone_Trigger` | `game` 005ABBE0 | 268 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1806) | Sets off the trigger zone that a character or enemy of the given kind steps into at a position (the first by its order number, within 200 units below to its bottom); r is the reach for the round zones |
| `query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate` | `game` 0054DB30 | 271 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Its name says: query grid a radius contact with fixed two by two neighborhood |
| `tick_channel_gated_actor_pose_action_with_retained_cleanup_phase_candidate` | `game` 00589320 | 275 | [prompt_jobs_and_helpers.c](../../src/game/not_sorted_yet/prompt_jobs_and_helpers.c) | Its name says: tick channel gated actor pose action with retained cleanup phase |
| `func_005508A0` | `game` 005508A0 | 276 | [not_sorted_yet_f1.c](../../src/game/not_sorted_yet/not_sorted_yet_f1.c) | Called by Char\_StartDoorOrPose, Switch\_PlaceById. Calls Actor\_QueueReaction |
| `construct_two_link_constraint_frames` | `game` 005A5740 | 279 | [draft](../../src/game/not_sorted_yet/model_bones_and_leg_chains.c#L252) | (angle goes in f12 wherever it is listed; listed third, callers load it first, as the original does) |
| `actor_action_three_secondary_dispatch` | `game` 005961F0 | 281 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Its name says: actor action three secondary dispatch |
| `select_actor_resource_pose_motion_and_secondary_channel_pair_candidate` | `game` 005A69B0 | 286 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Its name says: select actor resource pose motion and secondary channel pair |
| `query_owner_bound_angular_contact_volume_with_scene_length_clipping_candidate` | `game` 005AB3C0 | 286 | [contact_sweep_tracked_point.c](../../src/game/not_sorted_yet/contact_sweep_tracked_point.c) | Its name says: query owner bound angular contact volume with scene length clipping |
| `Char_ApplyMotionRef` | `game` 005A4890 | 289 | [draft](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c#L1475) | Starts motion reference m on a character: sets its move per frame and the motions of its tracks |
| `func_005539F0` | `game` 005539F0 | 290 | [item_and_owner_effects.c](../../src/game/not_sorted_yet/item_and_owner_effects.c) | Called by Shot\_Update. Calls Coll\_GetFloorHeight, create\_shot, construct\_actor\_surface\_tagged\_orange |
| `Zone_StartReactionOnTouch` | `game` 00594320 | 294 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Its name says: Zone StartReactionOnTouch |
| `func_005534E0` | `game` 005534E0 | 299 | [pose_works_rise_and_fall.c](../../src/game/not_sorted_yet/pose_works_rise_and_fall.c) | Called by Shot\_Update. Calls Sound\_StartFromBank, Actor\_AddRotatedVelocity, Coll\_GetFloorHeight |
| `integrate_type7_local_displacement_apply_two_contact_queries_and_throttle_sound` | `game` 0055E580 | 309 | [owned_effects_and_particles_f1.c](../../src/game/not_sorted_yet/owned_effects_and_particles_f1.c) | Its name says: integrate type7 local displacement apply two contact queries and throttle sound |
| `update_child_resource65_delay_follow_and_detach_work_candidate` | `game` 0054FBF0 | 312 | [effect_and_shot_tasks_f1.c](../../src/game/not_sorted_yet/effect_and_shot_tasks_f1.c) | Its name says: update child resource65 delay follow and detach work |
| `tick_actor_category_thirteen_binary_model_selection_sequence_candidate` | `game` 006CB420 | 381 | [saved_target_band_and_jobs.c](../../src/game/not_sorted_yet/saved_target_band_and_jobs.c) | Its name says: tick actor category thirteen binary model selection sequence |
| `SoundSource_BoxContainsPoint` | `game` 00543F60 | 412 | [draft](../../src/game/not_sorted_yet/task_pool_room_sound_and_camera_control.c#L452) | Tells whether a point (10 units up) is inside a sound source's box (eight corners, tested face by face) |
| `select_interaction_response_code_from_actor_policy_and_contact_candidate` | `game` 00575E40 | 475 | [floor_effects_and_bone_points.c](../../src/game/not_sorted_yet/floor_effects_and_bone_points.c) | Its name says: select interaction response code from actor policy and contact |
| `func_00546210` | `game` 00546210 | 476 | [room_jobs_f1.c](../../src/game/not_sorted_yet/room_jobs_f1.c) | Calls close\_status\_menu, Zone\_FindKind1ById, set\_actor\_xyz\_and\_clear\_delta |
| `func_006C7B30` | `game` 006C7B30 | 492 | [slot_item_and_counter_jobs_f1.c](../../src/game/not_sorted_yet/slot_item_and_counter_jobs_f1.c) | Calls Job\_Clear, close\_status\_menu, Zone\_FindKind1ById |
| `Zone_StartInteractionForCharacter` | `game` 005947C0 | 574 | [draft](../../src/game/not_sorted_yet/place_actor_from_scene_record.c#L503) | Starts what a zone of a given kind asks of the character that steps into it: kinds 3 and 4 start a timed job; kinds 2, 13, 14, 26, 27, 31, 33 and 34 aim the character at the zone (some also set ... |
| `func_0054B5C0` | `game` 0054B5C0 | 619 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Called by query\_owner\_bound\_angular\_contact\_volume\_with\_scene\_length\_clipping\_candidate. Calls Coll\_IsBlockedOnGrid0, resolve\_directed\_angular\_volume\_contact\_point\_candidate, Coll\_GetPairKind |
| `func_0054AB30` | `game` 0054AB30 | 633 | [pose_works_rise_and_fall.c](../../src/game/not_sorted_yet/pose_works_rise_and_fall.c) | Called by Contact\_SweepTrackedPoint. Calls Vec3\_StepTowardIfClose, find\_segment\_sphere\_boundary\_point\_with\_additional\_admission\_margin\_candidate, Coll\_GetPairKind |
| `tick_actor_category_twelve_two_stage_twelve_position_rotation_puzzle_candidate` | `game` 006CA940 | 695 | [saved_target_band_and_jobs.c](../../src/game/not_sorted_yet/saved_target_band_and_jobs.c) | Its name says: tick actor category twelve two stage twelve position rotation puzzle |
| `func_005E8620` | `game` 005E8620 | 736 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Called by Enemy\_RunMotionEvents. Calls Enemy\_PlaySoundAtFrame |
| `tick_actor_category_ten_three_condition_model_reveal_sequence_candidate` | `game` 006C9C80 | 744 | [saved_target_band_and_jobs.c](../../src/game/not_sorted_yet/saved_target_band_and_jobs.c) | Its name says: tick actor category ten three condition model reveal sequence |
| `Zone_OnDoorTouched` | `game` 005929E0 | 974 | [draft](../../src/game/not_sorted_yet/zone_and_code_entry_jobs_f1.c#L164) | Works out what a door zone does when a character touches it: the character's door action (open, locked, needs a key, lock-picking, breakable and so on), whether it answers, and where it stands to go ... |
| `Grid_ConstrainMove` | `game` 0054BF70 | 994 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L533) | Moves a point from one place toward another against the room's boxes (doors, crates): the result stops at the boxes' sides (radius 49.5) or, where floors lie above 50, slides along them cell by cell ... |
| `Zone_StepDoor` | `game` 00591160 | 1,041 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L799) | A door zone that someone steps into: works out the character's door action (open, locked, needs a key, lock- picking and so on), whether it is waiting at the door, where to stand to go through, and ... |

## Game: other characters

Characters the computer plays.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Npc67_WalkToSpot` | `game` 006A4B50 | 70 | [draft](../../src/game/other_characters/commands/npc_model_0x67_walk_f1.c#L42) | Walks the character to a fixed position of the scenario; within 20 units it turns, starts motion 0xD and advances its scenario sequence |

## Game: partner ai

The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `select_position_node_query_mode` | `single` 00825B80 | 70 | [draft](../../src/game/partner_ai/places_and_zones.c#L631) | The place (of the room's, for id unk1E2) at pos: by mode 2, 1 or (0) as the partner's state says |
| `estimate_actor_travel_units` | `single` 0082A420 | 155 | [draft](../../src/game/partner_ai/places_and_zones.c#L400) | How many frames motion takes the partner from `from` to `to`, by its speed for the motion's row (rows 0-6 also by unkB9B); half as many while gOptionsHalfRate |
| `choose_weighted_admitted_room_node` | `single` 008264F0 | 181 | [draft](../../src/game/partner_ai/places_and_zones.c#L149) | A place of room `room` to go to (not `not`; with check 1 only ones find\_single\_cross\_room\_link\_by\_triplet allows) that the partner can reach, picked at random by the places' weights; -1 none |
| `combine_char_specific_items` | `single` 00834A20 | 269 | [draft](../../src/game/partner_ai/using_items.c#L190) | The partner combines items its character knows how to: character 3's 0x195 (with D\_0083A248's, some only hurt or ...), character 4's 0x19A and pairs Item\_GetCombineKind rates, character 7's 0x12C ... |

## Game: player

The players' characters: moving, getting hurt, struggling free, pushing things.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `admit_item_action_24_and_put_away_hand` | `game` 00637740 | 52 | [draft](../../src/game/player/player_11.c#L126) | 4 words (2 with ItemSlot\_PutAway(s32 i), which clashes with the u8 prototype here): the masked slot and the loaded field swap v0/v1 in the compare |
| `advance_motion_with_temp_track_ids` | `game` 005A1AD0 | 59 | [draft](../../src/game/player/player_25_f1.c#L161) | Advances the actor's motion tracks by one tick and returns the result for the first track; a one-track set that fits the layout is advanced with temporary track ids that are put back afterwards |
| `Motion_IsLayoutCompatible` | `game` 005A1550 | 74 | [draft](../../src/game/player/player_25_f1.c#L125) | 1 word differs: after the first switch the original jumps to a shared return-0 with a nop, mine fills the delay slot with the return-0 load |
| `lookup_first_nonzero_motion_entry` | `game` 0055CEF0 | 87 | [draft](../../src/game/player/effect_release_copies_f1.c#L34) | Returns the first nonzero entry of an actor's motion variant list, or the entry read last |
| `interpolate_position_smooth` | `game` 00634420 | 87 | [draft](../../src/game/player/player_25_f1.c#L275) | Moves a point from one position toward another along a smooth curve: elapsed over total time picks the fraction along the line between them |
| `choose_step_3_or_4_by_chance_or_frames` | `game` 00558A60 | 94 | [draft](../../src/game/player/player_start_action_steps.c#L446) | Draft, 2 words off: the original leaves the delay slot of the 130 test empty |
| `initialize_custom_actor` | `game` 00637D30 | 104 | [draft](../../src/game/player/player_25_f1.c#L330) | Gives an NPC with a custom id its health, modifiers, size and speeds from the record of its id: the health is drawn at random from the record's band |
| `recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate` | `game` 0068BFA0 | 109 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: recompute near fixed position motion e state and stage second point |
| `apply_route_edge_auxiliary_value_and_serialize_type30_candidate` | `game` 0064F1D0 | 110 | [player_4.c](../../src/game/player/player_4.c) | Its name says: apply route edge auxiliary value and serialize type30 |
| `classify_rotated_side_offset_forward_probe_surface_bits_candidate` | `game` 00558260 | 118 | [player_4.c](../../src/game/player/player_4.c) | Its name says: classify rotated side offset forward probe surface bits |
| `func_00558440` | `game` 00558440 | 118 | [player_4.c](../../src/game/player/player_4.c) | Called by initialize\_numeric\_action27\_contact. Calls Grid\_ShortenSegment |
| `Char_GetStepTo` | `game` 00631F60 | 118 | [draft](../../src/game/player/player.c#L1407) | Gives the per-frame step from the actor's position to a target over a number of frames; a target more than 500 away is jumped to first |
| `send_local_player_actor_full_or_auxiliary_state_event_candidate` | `game` 0064CF50 | 124 | [player_3.c](../../src/game/player/player_3.c) | Its name says: send local player actor full or auxiliary state event |
| `Char_DoZoneAction` | `game` 0061D7A0 | 126 | [draft](../../src/game/player/movement/action_checks.c#L420) | Does the action of a door or zone the character asked for (doorPending, doorAction): starts the step that D\_006DD9B0 gives for it (while a status flag is set only some actions are allowed) |
| `Claim_SendChanges` | `game` 0064F8C0 | 129 | [draft](../../src/game/player/player_4.c#L843) | Once a frame: sends the marks' changes (and the queued 5-byte messages) to the others |
| `align_states8e_8f` | `game` 005FAD10 | 130 | [draft](../../src/game/player/push_and_scripted/push_and_scripted_tilt_and_turn.c#L263) | Walks to the door spot, then plays the motion for the alignment and starts the next state |
| `compose_related_actor_pair_node0d_pose_correction_from_timer_candidate` | `game` 006012C0 | 153 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: compose related actor pair node0d pose correction from timer |
| `Char_UpdateFace` | `game` 005E9390 | 155 | [draft](../../src/game/player/player.c#L1256) | Picks the face set for the character's look (costume, form or partner model), moves its hanging bones, then updates its eyes and links the face bones |
| `initialize_actor_animation_channel_in_selected_node_bank_candidate` | `game` 0055CB90 | 160 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Its name says: initialize actor animation channel in selected node bank |
| `func_0064A6F0` | `game` 0064A6F0 | 161 | [player_f1.c](../../src/game/player/player_f1.c) | Called by Msg\_LoadResources |
| `emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate` | `game` 006319F0 | 172 | [player.c](../../src/game/player/player.c) | Its name says: emit actor contact effect from random model node and related actor |
| `restore_pair_partner_class_then_play_descriptorbc_and_return_candidate` | `game` 005FCD50 | 173 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: restore pair partner class then play descriptorbc and return |
| `advance_face_motion_weights_and_apply_node_matrices_candidate` | `game` 0064AAC0 | 173 | [player_3.c](../../src/game/player/player_3.c) | Its name says: advance face motion weights and apply node matrices |
| `tick_secondary_three_fall_with_vertical_gravity_and_ground_snap_candidate` | `game` 005976D0 | 174 | [hurt.c](../../src/game/player/hurt/hurt.c) | Its name says: tick secondary three fall with vertical gravity and ground snap |
| `actor_action_one_state24_request_wait_and_motion_candidate` | `game` 0063E8D0 | 179 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one state24 request wait and motion |
| `func_006C5950` | `game` 006C5950 | 180 | [player_3.c](../../src/game/player/player_3.c) | Called by Actor\_PlaceFromRoomData |
| `admit_related_actor_and_update_shared_distance_bound_candidate` | `game` 00634C30 | 182 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Its name says: admit related actor and update shared distance bound |
| `MotEvent_Effect` | `game` 00565DA0 | 186 | [draft](../../src/game/player/motion_events/motion_events_footsteps_and_sounds.c#L154) | A hit or effect at a frame of the players' motion events |
| `initialize_actor_6cf0c0_alignment_material_and_status_candidate` | `game` 0069CE00 | 186 | [player_25_f1.c](../../src/game/player/player_25_f1.c) | Its name says: initialize actor 6cf0c0 alignment material and status |
| `play_action30_then_accelerate_model_track_offset_and_force_zero_health_terminal_state` | `game` 0055B160 | 189 | [player_action_30_descriptors.c](../../src/game/player/player_action_30_descriptors.c) | Its name says: play action30 then accelerate model track offset and force zero health terminal state |
| `evaluate_render_effect_child_transform_scalar_tracks_and_camera_adjustment` | `game` 00650AE0 | 191 | [player_f1.c](../../src/game/player/player_f1.c) | Its name says: evaluate render effect child transform scalar tracks and camera adjustment |
| `bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta` | `game` 0055C6A0 | 194 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Its name says: bind primary whole model motion with frame blend flags and initial root delta |
| `actor_action_one_state2e_motion_gate_and_bd0_handshake_candidate` | `game` 00640E80 | 195 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one state2e motion gate and bd0 handshake |
| `align_and_interpolate_ab9_pair_entry_motion_then_enter_state89_candidate` | `game` 005FA230 | 214 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: align and interpolate ab9 pair entry motion then enter state89 |
| `blend_six_face_matrix_banks_and_rebuild_basis_candidate` | `game` 0064AD80 | 217 | [player_3.c](../../src/game/player/player_3.c) | Its name says: blend six face matrix banks and rebuild basis |
| `initialize_actor_61c3e0_channels_surface_basis_and_saved_activation_candidate` | `game` 005EB300 | 221 | [player_3.c](../../src/game/player/player_3.c) | Its name says: initialize actor 61c3e0 channels surface basis and saved activation |
| `service_action_five_secondary_one_two_metric_and_extended_recovery_states` | `game` 00563AE0 | 225 | [struggle.c](../../src/game/player/struggle/struggle.c) | Its name says: service action five secondary one two metric and extended recovery states |
| `Char_PlaceHandItem` | `game` 006313A0 | 231 | [draft](../../src/game/player/player.c#L2844) | Puts the item in o's hand on bone bone (15: the left hand, mirrored): its matrix from the bone's, turned and moved as the weapon table says for the character |
| `func_005EA8B0` | `game` 005EA8B0 | 233 | [player.c](../../src/game/player/player.c) | Called by Enemy\_RunMotionEvents. Calls Enemy\_PlaySoundAtFrame |
| `transition_substates_0f_10_34_from_selector_gates_candidate` | `game` 0061E460 | 233 | [step_check_chains.c](../../src/game/player/movement/step_check_chains.c) | Its name says: transition substates 0f 10 34 from selector gates |
| `update_actor_6cf0c0_alignment_contacts_state_and_root_motion_candidate` | `game` 0069CA50 | 235 | [player_25_f1.c](../../src/game/player/player_25_f1.c) | Its name says: update actor 6cf0c0 alignment contacts state and root motion |
| `dispatch_actor_61c3e0_root_with_surface_modes_and_collision_admission_candidate` | `game` 005EAF10 | 252 | [player_3.c](../../src/game/player/player_3.c) | Its name says: dispatch actor 61c3e0 root with surface modes and collision admission |
| `func_005FED60` | `game` 005FED60 | 252 | [scripted_descriptor_plays.c](../../src/game/player/push_and_scripted/scripted_descriptor_plays.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `actor_action_one_states43_66_offset_motion2021_recovery_candidate` | `game` 006407B0 | 253 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one states43 66 offset motion2021 recovery |
| `create_traced_surface_mark_with_forward_and_downward_fallback_candidate` | `game` 005419D0 | 255 | [player_15.c](../../src/game/player/player_15.c) | Its name says: create traced surface mark with forward and downward fallback |
| `service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate` | `game` 005FC940 | 258 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Its name says: service partner statesa3 throughac with link phase and recovery |
| `Net_RecvFlagMsg` | `game` 0064C130 | 258 | [draft](../../src/game/player/player_action_one_steps.c#L1379) | A flag message from another player (online): 0 an event flag, 1 a flag word, 2 / 3 a mark taken or given back (the server's word on it when we're it, is\_session\_up), 4 several flag words' values, 5 ... |
| `actor_action_one_state3a_contact_bounded_root_compensation_candidate` | `game` 00646150 | 261 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one state3a contact bounded root compensation |
| `func_0063F820` | `game` 0063F820 | 264 | [player_3.c](../../src/game/player/player_3.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `Char_UpdateHangingBones` | `game` 005EA470 | 269 | [draft](../../src/game/player/player.c#L1152) | Cindy's hanging bones (kind 7 in her first costume): two pairs, each hung from two points on bones 0 and 2 toward the matching points on the other one, and kept out of the capsules between bones 0-1 ... |
| `func_00601530` | `game` 00601530 | 275 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Called by Player\_StepPairedAction. Calls Char\_GetLinked |
| `align_states13_47_and_interpolate_motion_offset_endpoint_candidate` | `game` 005FE8F0 | 283 | [scripted_descriptor_plays.c](../../src/game/player/push_and_scripted/scripted_descriptor_plays.c) | Its name says: align states13 47 and interpolate motion offset endpoint |
| `actor_action_one_states35_5e_63_height_cycles_and_exit_candidate` | `game` 00641A90 | 285 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one states35 5e 63 height cycles and exit |
| `actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate` | `game` 0063D300 | 290 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one state5f anchor motion and model root compensation |
| `tick_work_four_digit_flag_selected_code_confirmation_candidate` | `game` 00544BC0 | 291 | [recovery_prompt_f1.c](../../src/game/player/recovery_prompt_f1.c) | Its name says: tick work four digit flag selected code confirmation |
| `Npc_WalkRouteToNextRoom` | `game` 005F46A0 | 292 | [draft](../../src/game/player/commands/commands_f1.c#L34) | Walks an NPC to the endpoint of its route and on through the room transfer |
| `actor_action_one_state1a_align_motion204a_and_external_gate_candidate` | `game` 0063D7A0 | 299 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Its name says: actor action one state1a align motion204a and external gate |
| `func_00655B10` | `game` 00655B10 | 304 | [player_4.c](../../src/game/player/player_4.c) | Calls Enemy\_GetPlayerDistance, Enemy\_DecayKnockDown, GMutant\_NextStaggerMotion |
| `align_action30_offset_goal_wait_with_timeout_then_play_two_stage_exit_motion` | `game` 0055A440 | 307 | [player_action_30_descriptors.c](../../src/game/player/player_action_30_descriptors.c) | Its name says: align action30 offset goal wait with timeout then play two stage exit motion |
| `Char_TiltToGround` | `game` 00633D80 | 309 | [draft](../../src/game/player/player.c#L2143) | Tilts o to the ground under it (when 0x548 bit 0 is on; players and NPCs start it when 0xBA0 bit 3 is set): three floor heights around it give the slope, and the matrix is blended toward it by unkB90 ... |
| `tick_state12_target_alignment_and_three_descriptor_root_sequence_candidate` | `game` 0068F690 | 309 | [reaction_steps.c](../../src/game/player/reaction_steps.c) | Its name says: tick state12 target alignment and three descriptor root sequence |
| `evaluate_timeline_pose_as_single_key_or_quadratic_position_and_degree_angles` | `game` 005412D0 | 316 | [player_15.c](../../src/game/player/player_15.c) | Its name says: evaluate timeline pose as single key or quadratic position and degree angles |
| `Char_SlideToDoorSpot` | `game` 0063BCB0 | 319 | [draft](../../src/game/player/player.c#L5025) | (Char\_StepToDoorSpot's how 1, or when 0xBA0 & 0x80) Getting to a door's spot by sliding there: near enough (40) in 8 / 16 frames with the door's motion (0xF0), else walking the start motion's frames ... |
| `func_0069C4C0` | `game` 0069C4C0 | 319 | [player_3.c](../../src/game/player/player_3.c) | Called by dispatch\_relocation\_query. Calls Room\_RemoveFirstResource3200, Leechman\_IsRoomClosed, ItemSlot\_FindUnownedFlagged |
| `Char_StepNetPush` | `game` 00632DC0 | 321 | [draft](../../src/game/player/player.c#L2702) | (Online) another player's push (0xD80 a frame for 0xD90 frames, ending at 0xD74 facing 0xD8C), while standing or walking: 2 while it lasts, 1 on its last frame, 0 when there's none (out of those ... |
| `Char_GetTurnSpeed` | `game` 0062DBC0 | 330 | [draft](../../src/game/player/player.c#L3711) | How fast the character turns this frame (0x10000 a turn): by its action, condition and weapon, doubled at 30 fps; while aiming (0xBA0 & 0x2000) scaled by how far it has to turn |
| `actor_action_one_state67_align_wait_and_consume_root_distance_candidate` | `game` 00645C10 | 333 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one state67 align wait and consume root distance |
| `actor_action_two_secondary_resource_animation_candidate` | `game` 00646570 | 345 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action two secondary resource animation |
| `func_0063F060` | `game` 0063F060 | 347 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_SetStopStatus |
| `tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate` | `game` 00599D80 | 350 | [hurt.c](../../src/game/player/hurt/hurt.c) | Its name says: tick action four zero health motion then gauge dependent recovery or terminal state |
| `Coll_SphereCapsule` | `game` 005E9EE0 | 353 | [draft](../../src/game/player/player.c#L1041) | Whether a sphere at p of radius r touches capsule c; if so out is where p is pushed out to (c's radius from its axis, or from the end it is past) |
| `run_state60_flagged_motion_recovery_timer_and_directional_finish_candidate` | `game` 005FF150 | 376 | [scripted_descriptor_plays.c](../../src/game/player/push_and_scripted/scripted_descriptor_plays.c) | Its name says: run state60 flagged motion recovery timer and directional finish |
| `Char_StepDoor` | `game` 0063CAD0 | 376 | [draft](../../src/game/player/player.c#L4738) | Going through a door (Zone\_StepDoor set it up): (0) stands where it should, (1-3) Char\_StepToDoorSpot until (4) the door motion (D\_006E78F0 by unkAB9), (5) its root moves start, (6) until the door ... |
| `instantiate_table_driven_render_effect_or_delayed_effect_spawner` | `game` 00650200 | 382 | [player_vibration_f1.c](../../src/game/player/player_vibration_f1.c) | Its name says: instantiate table driven render effect or delayed effect spawner |
| `func_005595F0` | `game` 005595F0 | 383 | [player_7.c](../../src/game/player/player_7.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `Player_StepPairedAction` | `game` 005FBF80 | 395 | [draft](../../src/game/player/push_and_scripted/push_and_scripted_paired_f1.c#L29) | the original loads the constant 1 separately for each of the first two tests (registers differ from there on) Keeps two characters in a paired action together: ends it when the partner leaves, ... |
| `func_0063FED0` | `game` 0063FED0 | 428 | [player_3.c](../../src/game/player/player_3.c) | Calls Char\_TakeMotionChange, Player\_SetHealthClass, Char\_SaveStart |
| `Face_UpdateEyes` | `game` 005E9600 | 444 | [draft](../../src/game/player/player.c#L863) | Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its motion and drifting (0xE58), within its limits |
| `Actor_StepFall` | `game` 00597DD0 | 455 | [draft](../../src/game/player/hurt/hurt_f1.c#L36) | Runs a character's drop onto a surface: it looks at the floor under it to choose a fall, a landing or a sinking motion, plays it, and ends with the character knocked down |
| `func_005FD920` | `game` 005FD920 | 499 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `tick_secondary_three_ballistic_response_using_parameter_rows_two_and_three_candidate` | `game` 005990B0 | 517 | [hurt.c](../../src/game/player/hurt/hurt.c) | Its name says: tick secondary three ballistic response using parameter rows two and three |
| `Char_StepPickUp` | `game` 0063B470 | 526 | [draft](../../src/game/player/player.c#L4471) | Action 1/0x16: picking up item unkC7A (Char\_StartPickUp): (0-2) the motion for its height (or a carried one's), (3) until the frame it's taken, then asks for it (online: the server answers in unkB34, ... |
| `enter_reciprocal_actor_pair_control_with_alignment_and_dual_motion_candidate` | `game` 005FB660 | 581 | [play_visual_descriptors_f1.c](../../src/game/player/push_and_scripted/play_visual_descriptors_f1.c) | Its name says: enter reciprocal actor pair control with alignment and dual motion |
| `Char_StepToDoorSpot` | `game` 0063C1B0 | 583 | [draft](../../src/game/player/player.c#L4845) | Getting o to the spot (unkC34) and heading (unkC4C) before a door's motion (how: 0 walking, 1 ..., 2 / 3 other motions): turning on the spot if it's near (0xF2: in unk12 frames), else turning towards ... |
| `Char_SendUpdate` | `game` 0064C620 | 585 | [draft](../../src/game/player/player_action_30_descriptors.c#L560) | not matching: File 1: 553 instructions differ (original: 585), File 2: 722 instructions differ (original: 646) |
| `func_00596850` | `game` 00596850 | 687 | [hurt_die_without_motion.c](../../src/game/player/hurt/hurt_die_without_motion.c) | Called by actor\_action\_three\_secondary\_dispatch, hurt\_three\_forwards\_to\_ballistic, hurt\_three\_second\_forwards\_to\_ballistic. Calls Char\_TakeMotionChange, Char\_SaveStart, ... |
| `rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate` | `game` 006A3B60 | 711 | [draft](../../src/game/player/player_11.c#L491) | not matching: File 1: 510 instructions differ (original: 711), File 2: 539 instructions differ (original: 716) |
| `select_actor_numeric_locomotion_substate_from_target_delta_candidate` | `game` 006321D0 | 746 | [player.c](../../src/game/player/player.c) | Its name says: select actor numeric locomotion substate from target delta |
| `route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate` | `game` 005F61C0 | 762 | [commands.c](../../src/game/player/commands/commands.c) | Its name says: route reciprocal related actor control states98 througha1 b5 dd |
| `Char_UpdateHeadLook` | `game` 0062F9B0 | 905 | [draft](../../src/game/player/player.c#L337) | Where the head looks (mode, from the caller; forced to 0 while hurt (0xBA0 0x8038), and on motions with 0x211 bits 0x18 it is taken as already done): 0 back to the motion's own turn, 1 at the nearest ... |
| `actor_action_one_state40_explicit_resource_pair_transition_candidate` | `game` 00643B50 | 991 | [player_27_f1.c](../../src/game/player/player_27_f1.c) | Its name says: actor action one state40 explicit resource pair transition |
| `func_0064D140` | `game` 0064D140 | 1,159 | [player_3.c](../../src/game/player/player_3.c) | Calls Npc\_FindInUseByModel, Effect\_SpawnPlayerFollowers, get\_actor\_d90\_unsigned\_halfword |
| `actor_action_one_states38_3e_3f_resource_quantity_transition_candidate` | `game` 00642780 | 1,268 | [player_27_f1.c](../../src/game/player/player_27_f1.c) | Its name says: actor action one states38 3e 3f resource quantity transition |

## Game: rooms

Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `filter_collision_record_by_type_masks` | `game` 005E6050 | 97 | [draft](../../src/game/rooms/collision/collision.c#L169) | Whether triangle t counts: its kind (low byte) is one of the bits of want's low half, its flags (high half) meet want's, it isn't one of skip's kinds or flags nor switched off (gCollGrids.unk40[0]), ... |
| `Switch_StartFromZone` | `game` 00683A80 | 131 | [draft](../../src/game/rooms/rooms_route_cursor.c#L489) | Starts switch n (when the room has it) as its zone says |
| `classify_segment_plane_crossing` | `game` 005E55D0 | 133 | [draft](../../src/game/rooms/collision/collision.c#L539) | Where sweep s crosses the plane through p with normal n (out): 1 when it starts behind it and ends in front, 2 the other way round; 0 when it doesn't cross (or stays on it) |
| `sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate` | `game` 005CD130 | 143 | [rooms_route_search.c](../../src/game/rooms/rooms_route_search.c) | Its name says: sample route point with random xz jitter and endpoint result |
| `Coll_PushOutVector` | `game` 005E8180 | 163 | [draft](../../src/game/rooms/collision/collision.c#L747) | The push off wall touch i for sweep s, into out (1; 0 when there is none): a face's out along its normal from the touch, an edge's away from the edge point; either as far as the sphere's centre then ... |
| `set_door_slot_pose_from_first_key` | `game` 00682CC0 | 192 | [draft](../../src/game/rooms/door_slot_motion_f1.c#L275) | Sets a door slot's pose from the first segment of its curve at the slot's time, without stepping the slot: the model slot's matrix is turned, slid or lifted by the curve's value, as the slot's mode ... |
| `task_slide_door_slot_along_z` | `game` 006841A0 | 211 | [draft](../../src/game/rooms/door_slot_motion_f1.c#L121) | Slides the door's model along its own z by the curve of the character's motion group, asking for the curve's sounds as the frames pass; at the end the task lets go of the slot |
| `initialize_variant_e_actor_motion_flags_and_surface_state_candidate` | `game` 005B0060 | 233 | [rooms_2.c](../../src/game/rooms/rooms_2.c) | Its name says: initialize variant e actor motion flags and surface state |
| `Grid_IsPushPathFree` | `game` 0067D190 | 256 | [draft](../../src/game/rooms/objects/grid_counts_f1.c#L119) | same behaviour, 272 against 256 instructions: the early returns put the epilogue load in the branch delay slot, the slot address and id mask use other registers |
| `service_record_route_substates_waits_point_progress_and_pose_transitions` | `game` 005A07C0 | 257 | [rooms_2.c](../../src/game/rooms/rooms_2.c) | Its name says: service record route substates waits point progress and pose transitions |
| `start_door_slot_program_for_character` | `game` 00682FC0 | 257 | [draft](../../src/game/rooms/door_slot_motion_f1.c#L34) | Claims the slot of the door model for the character going through it and starts the program the character's door action asks for |
| `select_top_two_eligible_lights` | `game` 00680EF0 | 274 | [draft](../../src/game/rooms/lights/lights.c#L642) | The two strongest lights of the second set at p (of the group, or any with 0) become the characters' other two lights (Scene b[1], b[2]); kind 0 lights over D\_00239CE0 count 0.5, kind 4 1, kind 2 ... |
| `advance_record_route_work_phase_and_select_next_segment_candidate` | `game` 006A23D0 | 289 | [rooms_route_lists.c](../../src/game/rooms/rooms_route_lists.c) | Its name says: advance record route work phase and select next segment |
| `Switch_RunAnimation` | `game` 00682810 | 297 | [draft](../../src/game/rooms/rooms_route_cursor.c#L341) | Runs switch i's animation: its matrix is its model's, turned or moved by the keyframed value as its kind (unkA) says, once or twice a frame (gOptions.unkC) |
| `Lights_Init` | `game` 0067ED70 | 325 | [draft](../../src/game/rooms/lights/lights.c#L77) | 58 of 325 words differ: the same stores and values, but the compiler schedules the constant loads (0x4304, 0x6F9 as float) and the colour stores in a different order |
| `Coll_SweepSphereContacts` | `game` 005E63E0 | 427 | [draft](../../src/game/rooms/collision/collision.c#L401) | A sphere of radius r moving from from to to against the walls (the triangles of the four cells round to, then the objects' own) that filter\_collision\_record\_by\_type\_masks says count for want, skip ... |
| `LightKey_Interpolate` | `game` 00681820 | 473 | [draft](../../src/game/rooms/lights/lights_cutscene_and_orange_f1.c#L62) | Moves a cutscene light's work on by one frame: between its key and the next one (position by a curve, colours, radius and the last value in even steps), or fixed to the key when it is the last |
| `Coll_SphereVsTriangle` | `game` 005E6A90 | 507 | [draft](../../src/game/rooms/collision/collision.c#L624) | Whether sweep s touches triangle t (from its front): noted in D\_0070EE50 on (the plane at the sphere, or where the move crosses it; then the nearest point of an edge when that isn't in the triangle) |
| `Coll_ResolveHits` | `game` 005E7280 | 959 | [draft](../../src/game/rooms/collision/collision.c#L875) | Turns this frame's wall touches (D\_0070EE50 on) into one push for sweep s, added to push (no longer than D\_00239E70 of the move): faces each push; edges only when no face already covers them (the ... |

## Game: scripts

The scripts that run a room's events.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006D0840` | `game` 006D0840 | 141 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Called by func\_006D03B0, func\_006D11C0, func\_006D2160. Calls Enemy\_IsRunByThisMachine, Enemy\_CanTargetPlayer |
| `func_006D3B60` | `game` 006D3B60 | 155 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Called by func\_006D03B0, func\_006D1150. Calls or\_primary\_motion\_track\_flags\_82, func\_006D4380, func\_006D2B30 |
| `Script_RunForAllPlayers` | `game` 006CCEE0 | 179 | [draft](../../src/game/scripts/scripts_room_script_online.c#L129) | Runs the room script for thread t: thread 1 once per active player, from that player's room and with the event flags as they were before, then merges the flags each run set and cleared; any other ... |
| `ScriptOp_MoveEnemySetToPlayer` | `game` 006626A0 | 185 | [draft](../../src/game/scripts/script_ops_pair_flag_and_room_pick_f1.c#L75) | In scenario 0x1C, moves the type 0x1B enemy set named by the script op to the room a living player is in, unless two such sets already stand there, and marks the players that are out of game for that ... |
| `func_006CFD10` | `game` 006CFD10 | 197 | [scripts_give_partner_item_f1.c](../../src/game/scripts/scripts_give_partner_item_f1.c) | Called by Thanatos\_Update. Calls Enemy\_GetPlayerDistance, Enemy\_UpdatePlayerInterest, Thanatos\_TakeHitB |
| `render_registered_timer_digits_or_pulsing_status_glyph_candidate` | `game` 00589FB0 | 232 | [room_script_instructions.c](../../src/game/scripts/room_script_instructions.c) | Its name says: render registered timer digits or pulsing status glyph |
| `func_006D0D40` | `game` 006D0D40 | 260 | [scripts_11_f1.c](../../src/game/scripts/scripts_11_f1.c) | Calls Enemy\_PickTarget, Nav\_NeighbourToward, Actor\_AdvanceMotionTracks |
| `func_006D2160` | `game` 006D2160 | 269 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Calls Enemy\_IsInView, Actor\_ClearTrackRestartMarks, or\_primary\_motion\_track\_flags\_82 |
| `func_006D03B0` | `game` 006D03B0 | 289 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Calls Enemy\_PickTarget, or\_primary\_motion\_track\_flags\_82, Actor\_AdvanceMotionTracks |
| `func_006D25A0` | `game` 006D25A0 | 354 | [scripts_f1.c](../../src/game/scripts/scripts_f1.c) | Calls Enemy\_IsInView, Actor\_ClearTrackRestartMarks, or\_primary\_motion\_track\_flags\_82 |
| `func_006D2C90` | `game` 006D2C90 | 417 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Calls Actor\_AdvanceMotionTracks, Enemy\_PlayVariedSoundAtFrame, Actor\_ClearTrackRestartMarks |
| `func_006D1880` | `game` 006D1880 | 464 | [scripts_12_f1.c](../../src/game/scripts/scripts_12_f1.c) | Calls Actor\_AdvanceMotionTracks, Enemy\_PlayVariedSoundAtFrame, Enemy\_StepToWaypoint |

## Game: talk

Spoken lines and when they are said.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `SlotTask_TurnSlotMatrix` | `game` 00684600 | 201 | [draft](../../src/game/talk/speech/speech_5_f1.c#L192) | 11 words differ, all registers: the key pointer and the loop count have each other's saved register (s0 and s1) |
| `Speech_Update` | `game` 00687420 | 405 | [draft](../../src/game/talk/speech/speech.c#L1022) | Plays speech s on channel ch (0 ours, 1 the other's): fades in each line of its text, shows it letter by letter (some letters garbled when the speaker's unkDB8 is set), holds it, fades it out, and ... |

## Engine: drawing

Setting up the screen and sending things to be drawn, the in-game scene among them.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Camera_SetDefaults` | `submain` 00345480 | 103 | [draft](../../src/engine/drawing/ingame.c#L159) | The camera's defaults |
| `RoomItem_Draw` | `submain` 003424B0 | 140 | [draft](../../src/engine/drawing/ingame.c#L374) | Draws an item thing: its bones (into world matrices from the room's object model's poses), then its model part |
| `flPS2DmaInterrupt` | `main` 0018CC10 | 191 | [draft](../../src/engine/drawing/dmaq.c#L235) | The DMA-end interrupt of the queue's channel: once the packet just sent has finished, sends the next queued entry |
| `Backdrop_UpdateColour` | `main` 001BA180 | 240 | [draft](../../src/engine/drawing/fade.c#L430) | The backdrop's colour: blended toward the next kind-2 action's by the time between them |
| `func_00348880` | `submain` 00348880 | 326 | [ingame.c](../../src/engine/drawing/ingame.c) | Called by Shadow\_DrawQueued |
| `Model_DrawParts` | `submain` 003435F0 | 520 | [draft](../../src/engine/drawing/ingame.c#L458) | Draws a model: each shown part with its materials and render state, or queued for sorted drawing (anim's alpha and glow parts), the env-mapped ones with their matrix; extra(obj, part) after each |
| `Effect_Draw` | `submain` 00342740 | 570 | [draft](../../src/engine/drawing/ingame.c#L1926) | Draws an effect: its model part (from its def's model, by frame unless flag 0x4000) with its colour, texture scroll (0x200) and matrix: its own or the one it follows, facing the camera for 0x800 ... |
| `func_00347D60` | `submain` 00347D60 | 581 | [ingame.c](../../src/engine/drawing/ingame.c) | Called by draw\_drop\_shadow. Calls sceVu0MulMatrix, sceVu0ApplyMatrix, sceVu0InnerProduct |

## Engine: files and disc

Reading files from the disc and the hard drive.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `load_nbd_bundle_by_name` | `main` 001A9DA0 | 145 | [draft](../../src/engine/files_and_disc/nbd_loading.c#L352) | Loads the NBD bundle NAME.NBD (from the room archive with flag 0x10000, else from COMMON\ in ROMDATA.AFS), or with no name the bundle of entry id, then takes in its textures and model |

## Engine: models and animation

3D models and how they move.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `decode_motion_groups_20` | `main` 001D4880 | 157 | [draft](../../src/engine/models_and_animation/motionload.c#L92) | Reads a roster file's motion groups and builds the table of motion rows in a motion set |
| `load_door_skeleton_matrices` | `main` 001D5DE0 | 203 | [draft](../../src/engine/models_and_animation/motionload.c#L542) | The room's door models (textures 0x1800-0x1FFF): for each skeleton root (door), its first bone, a number from the first unnumbered bone's scale, its position, and the world and pose matrices of its ... |
| `load_room_effects` | `main` 001D3E40 | 233 | [draft](../../src/engine/models_and_animation/charload.c#L414) | Reads the room's effects file (e%03d%02d%02d.bin) into a RoomEffects block; prints "ROOM EFFECT OVER!!" when it is too big |
| `reconcile_enemy_asset_caches` | `main` 001D2DC0 | 268 | [draft](../../src/engine/models_and_animation/enemyload.c#L868) | Loads what the room's enemy groups need for the scenario and lets go of what they no longer do |
| `ConvertModelMeshAMO_NormalModel` | `main` 001A34C0 | 389 | [draft](../../src/engine/models_and_animation/chunk.c#L1519) | Convert a mesh without vertex weights: primitives as ConvertModelMeshAMO\_WeightModel's (no type), vertices of position, normal, colour and (when the mesh has UVs) UV: 0x24 bytes, or 0x1C without UVs ... |
| `ConvertModelMeshAMO_WeightModel` | `main` 001A3AE0 | 430 | [draft](../../src/engine/models_and_animation/chunk.c#L1369) | Convert a mesh with vertex weights: its primitives to a u16 list, its vertices to MeshVertex (colours to bytes, weights to 0-255 over at most 4 bones, the strongest last one taking what the rounding ... |
| `flPS2ConvClayData` | `main` 00189D60 | 1,043 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L421) | Build the group's packets: per material, a DMA chain of batches (UNPACK of a header and up to vp->bufSize bytes of vertices, then MSCNT), each vertex as the VU program wants it (position with the ADC ... |

## Engine: movies

Playing the movies (CRI Sofdec).

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `build_movie_sprite_packet` | `submain` 003490F0 | 174 | [draft](../../src/engine/movies/movie.c#L296) | The sprite packet: the picture at (x, y), w x h on screen |

## Engine: pictures and textures

Pictures, textures and video memory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `load_effect_movie` | `main` 001CF620 | 98 | [draft](../../src/engine/pictures_and_textures/ipu.c#L110) | Loads picture id's file (gEffectMovieFileFmt) into the work area and lays out the movie's buffers after it |

## Engine: sound

Sound effects and music.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `SdrSeReq` | `main` 001A67B0 | 72 | [draft](../../src/engine/sound/sdr.c#L264) | Queues a request to play sound key (bank &lt;&lt; 16 \| sound &lt;&lt; 8 \| ...); a negative volume, pan or pitch means the bank's own |
| `SdrSeChg` | `main` 001A69F0 | 78 | [draft](../../src/engine/sound/sdr.c#L324) | Queues a change of a playing sound's volume, pan or pitch (negative: leave it); returns 1 when none is given |
| `sending_req` | `main` 001A7A20 | 243 | [sdr.c](../../src/engine/sound/sdr.c) | Its name says: sending req |
| `merge_sound_bank_metadata` | `main` 001BCA40 | 938 | [draft](../../src/engine/sound/sebank.c#L1290) | Combines the headers of several sound banks into the single header of the merged bank |

## Engine: starting up

Starting the game, the options and running each frame.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_001AE160` | `main` 001AE160 | 76 | [draft](../../src/engine/starting_up/gameinit.c#L222) | 16 words off: the table D\_002167D0's address and the bit number swap a0 and a1 (the original keeps the table in a0 and the 0x23 byte in a1) |
| `refresh_spk_spm_resource_tables` | `main` 001D7320 | 222 | [draft](../../src/engine/starting_up/scenario.c#L501) | The room's speech data for the scene variant lookup\_scene\_auxiliary\_resource\_index picks: per character (and a shared one, slot 4) sp%02d%02d%02d.bin and spm...bin |
| `RoomEnemies_CollectKinds` | `main` 001B1E70 | 308 | [draft](../../src/engine/starting_up/gamework.c#L174) | The enemy kinds (and their models) the room's enemy sets have now, for the two enemy groups: the lists before are kept in prev\*, and D\_0023BD84/5 say the group's table changed |

## Engine: text

Fonts and writing text on the screen.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `append_gs_image_upload_dma_packet` | `main` 001B56E0 | 94 | [draft](../../src/engine/text/font.c#L103) | 94 of 94 words, 6 differ: the original sets nibbles = 8 before the first compare, ours in its delay slot GS packet: an image upload of w x h pixels from src to (dx, dy) in the buffer at dbp |
| `set_up_main_list_in_own_memory` | `main` 001B3DB0 | 159 | [draft](../../src/engine/text/font.c#L337) | 159 of 159 words, 28 differ: the two palette loop counters are in each other's registers and the packet size is scheduled differently Sets the main draw list up for font mode over the font file at ... |
| `draw_expanded_glyphs_with_shadow` | `main` 001B5C40 | 162 | [draft](../../src/engine/text/font.c#L1570) | 161 of 162 instructions: the character is kept in $a0 instead of $a1, and the registers around the lead-byte and call paths differ with it |

## Menus: character select

Character select: the lookups behind the select screen and the record pages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_0034D9C0` | `submain` 0034D9C0 | 385 | [scores_stats_and_restore.c](../../src/menus/character_select/scores_stats_and_restore.c) | Called by Results\_AddToSystemSave. Calls memset, are\_all\_items\_found, add\_found\_documents\_to\_save |
| `capture_game_state` | `submain` 0034E1C0 | 518 | [draft](../../src/menus/character_select/scores_stats_and_restore.c#L1397) | Puts the whole game state into gSuspendedGame: the flags, the rooms' entry states and timers, the records, the first three players, the room's things, the enemies, the items, the doors and ... |

## Menus: collection

The Collection menu, its list screens and unlock flags.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `build_purchased_movie_groups` | `demo` 00555390 | 193 | [draft](../../src/menus/collection/collection_f1.c#L5111) | Groups the unlocked entries of D\_0055BA50, and places the cursor on entry pick's line, four groups and four lines shown |
| `draw_collection_grid_of_sixteen` | `demo` 00555B30 | 473 | [draft](../../src/menus/collection/collection_f1.c#L5407) | The pictures list's page: sixteen cells (two rows of eight) from entry unk10, each with its picture (a lock until it is open), its number and its price, under the list's tabs, scroll bar and blinking ... |

## Menus: inventory map and files

The inventory screen, the item box, the map, the file reader and item messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `find_floor_of_room` | `game` 006A8860 | 66 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L563) | The floor of room at height y: the first whose parts include the room, among those of its group y is below the next one of; -1 if none |
| `draw_screen_tab_strip` | `game` 006AA100 | 66 | [draft](../../src/menus/inventory_map_and_files/item_cursor_and_tab_strip_f1.c#L164) | the chosen column Draws the item message window's three column backgrounds, then the chosen column's highlight, and updates the background's scrolling picture |
| `store_position_record` | `game` 006B9A20 | 76 | [draft](../../src/menus/inventory_map_and_files/item_message_files_f1.c#L342) | Puts a position record into the table of 64 position records: a type 5 record is stored as type 4, a used slot with the same id is replaced, and when the table is full the oldest record is dropped to ... |
| `mark_room_seen` | `game` 006AB300 | 89 | [draft](../../src/menus/inventory_map_and_files/files_and_map_3.c#L210) | Marks a room as admitted on the map (reloading the map first if it is loaded) and marks every entry of the door record groups that belong to the room |
| `load_files_screen_data` | `game` 006A5A30 | 92 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L160) | Loads the files screen's background (once, into VRAM) and the room's file texts after it, past the map in the map buffer: where they are, or 0 |
| `func_006AAE20` | `game` 006AAE20 | 103 | [draft](../../src/menus/inventory_map_and_files/files_and_map_f1.c#L294) | Queues the files screen's four background sprites (D\_006FFB70) after func\_006AAB60, unless D\_0048C00E is clear or this player's flag 0x1000 is set: the second with the picture for the virus level ... |
| `func_006AE0F0` | `game` 006AE0F0 | 159 | [item_notice_f1.c](../../src/menus/inventory_map_and_files/item_notice_f1.c) | Called by func\_006B1D00. Calls fill\_item\_cell\_text |
| `func_006ABD70` | `game` 006ABD70 | 165 | [menu_setup_and_item_actions.c](../../src/menus/inventory_map_and_files/menu_setup_and_item_actions.c) | Called by Msg\_ShowNext, GamePhase\_ChangeRoom. Calls load\_loading\_message, set\_window\_text\_en, set\_window\_text\_jp |
| `func_006AAB60` | `game` 006AAB60 | 175 | [files_and_map_f1.c](../../src/menus/inventory_map_and_files/files_and_map_f1.c) | Called by func\_006AAE20. Calls bounce\_spark\_in\_box |
| `gameplay_ui_update_dispatch` | `game` 006AC510 | 175 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L853) | Once a frame: the in-game menu (opened with its buttons when it is closed) |
| `append_background_sprite` | `game` 006A9E20 | 176 | [draft](../../src/menus/inventory_map_and_files/menu_sprite_packets_f1.c#L257) | Appends one sprite of the files background to its draw packet: the alpha mode, the texture upload and the textured quad, scaled to the screen width |
| `append_item_icon_sprite` | `game` 006A8FA0 | 192 | [draft](../../src/menus/inventory_map_and_files/item_icon_packets.c#L124) | Appends the draw packet of an item icon: the upload of its texture, then one textured sprite scaled to the screen width and placed from the icon's own position |
| `initialize_map_texture_three_palettes` | `game` 006A69F0 | 219 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L408) | Sets the map module up from the opened map: its tables, its palettes (the second colour lit in the two other copies) and its two draw packets after them in p |
| `append_map_tile_sprite_packet_from_cached_uv_and_draw_state_candidate` | `game` 006A9620 | 220 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Its name says: append map tile sprite packet from cached uv and draw state |
| `place_inventory_cursor` | `game` 006AEA40 | 268 | [draft](../../src/menus/inventory_map_and_files/item_cursor_and_tab_strip_f1.c#L47) | Works out where the item menu's cursor sits on screen for list entry `entry` of player `player` and stores it, with the entry's double-width flag, in one of the menu's two cursor records (`second` ... |
| `func_006B4470` | `game` 006B4470 | 306 | [item_screen_icons_f1.c](../../src/menus/inventory_map_and_files/item_screen_icons_f1.c) | Called by func\_006B5B60. Calls draw\_item\_icon\_entry, draw\_local\_extra\_storage\_icon |
| `func_006AD960` | `game` 006AD960 | 307 | [item_icon_packets.c](../../src/menus/inventory_map_and_files/item_icon_packets.c) | Called by update\_item\_page, func\_006AE420. Calls find\_npc\_model\_name\_index, fill\_item\_cell\_text, ItemSlot\_GetInfo |
| `init_files_background` | `game` 006A6140 | 311 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L201) | Sets the files screen's background up from its image file: 16 palettes after the image, two upload packets after them, and 32 sparks at random |
| `func_006AE420` | `game` 006AE420 | 314 | [item_message_files_f1.c](../../src/menus/inventory_map_and_files/item_message_files_f1.c) | Called by pickup\_confirmation\_ui\_service, GamePhase\_Playing, gameplay\_ui\_update\_dispatch. Calls close\_status\_menu, hide\_virus\_meter, load\_item\_message\_files |
| `func_006B5B60` | `game` 006B5B60 | 349 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by draw\_inventory\_screen. Calls draw\_ui\_sprites, func\_006B4470 |
| `func_006AA210` | `game` 006AA210 | 417 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by queue\_menu\_background. Calls append\_background\_sprite, write\_background\_scroll\_uv |
| `func_006B4C70` | `game` 006B4C70 | 431 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by draw\_inventory\_screen. Calls is\_item\_page\_ready, item\_shows\_count, is\_countable\_item |
| `func_006A7360` | `game` 006A7360 | 542 | [file_icon_upload.c](../../src/menus/inventory_map_and_files/file_icon_upload.c) | Called by func\_006B72D0. Calls Map\_IsLevelShown, set\_item\_icon\_color, test\_room\_seen |
| `func_006B38E0` | `game` 006B38E0 | 640 | [file_list_page.c](../../src/menus/inventory_map_and_files/file_list_page.c) | Called by gameplay\_ui\_update\_dispatch. Calls close\_status\_menu, center\_map\_view\_on\_player, register\_menu\_draw |
| `func_006A7D60` | `game` 006A7D60 | 668 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by func\_006B72D0. Calls test\_room\_seen, get\_or\_mark\_marker\_group |
| `func_006AFBE0` | `game` 006AFBE0 | 873 | [menu_sprite_packets_f1.c](../../src/menus/inventory_map_and_files/menu_sprite_packets_f1.c) | Called by func\_006B1D00. Calls run\_item\_confirm\_screen\_a, run\_item\_confirm\_screen\_b, run\_room\_item\_take\_request |
| `func_006B0A40` | `game` 006B0A40 | 1,157 | [file_list_page.c](../../src/menus/inventory_map_and_files/file_list_page.c) | Called by func\_006B1D00. Calls run\_item\_action\_handler, clear\_item\_message, move\_bounded\_byte\_cursor |
| `func_006B1D00` | `game` 006B1D00 | 1,213 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by update\_item\_page. Calls ItemSlot\_GetInfo, fill\_item\_cell\_text, end\_item\_selection |
| `func_006B72D0` | `game` 006B72D0 | 1,255 | [file_reader_page_f1.c](../../src/menus/inventory_map_and_files/file_reader_page_f1.c) | Called by draw\_menu\_page. Calls send\_item\_icon\_packets, project\_integer\_world\_xz, project\_player\_to\_map\_view |

## Menus: title screen

The title screen, the menus before a game, the demos.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `start_character_wheel_turn` | `demo` 00545350 | 119 | [draft](../../src/menus/title_screen/title.c#L3858) | Starts a turn of the character wheel (sub 0: to the right) |
| `draw_character_step` | `demo` 00546500 | 528 | [draft](../../src/menus/title_screen/title.c#L3921) | Draws the character screen (or the item list, sel 6) |
| `run_partner_step` | `demo` 00547340 | 619 | [draft](../../src/menus/title_screen/title.c#L4123) | The select screen's partner step (state 10): chooses whether the player gets partners (gBootInfo.partnerCount is 0 or 2), goes on to the difficulty step on confirm and back to the character step on ... |

## Online: connection

Talking to the online servers: the network connection itself.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `DeviceUpdateStatus` | `main` 001CB8D0 | 88 | [draft](../../src/online/connection/session_exit_f1.c#L36) | draft: 12 words differ at compiler 3.0b38 (28 at this file's 3.0.1); count is kept in s0 and the product id pointer in s4, the original has them the other way round |

## Online: game session, keeping players in step

Telling the other players of an online game what happens here, and acting on what they tell.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Char_PickPlayerToHelp` | `game` 0061F060 | 105 | [draft](../../src/online/game_session/keeping_players_in_step/online.c#L146) | Picks a player within 100 units that this player can help: one standing, walking or in motion kind 3 that is in danger or dying |
| `decode_inbound_actor_snapshot_events_and_apply_resolved_entity_updates_candidate` | `game` 00609590 | 4,152 | [enemy_message_send_f1.c](../../src/online/game_session/keeping_players_in_step/enemy_message_send_f1.c) | Its name says: decode inbound actor snapshot events and apply resolved entity updates |

## Online: lobby, chat

Chat.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `mask_dictionary_terms` | `netwk` 005A8BF0 | 117 | [draft](../../src/online/lobby/chat/chat_window.c#L227) | Scans the text for each word in the banned-word list and replaces every match that stands at the start of the text or between the listed separator characters with full-width asterisks |

## Online: lobby, keyboard

The on-screen and USB keyboards.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `palette_ng_sub` | `netwk` 00555860 | 116 | [draft](../../src/online/lobby/keyboard/palettes_and_boards.c#L52) | about 80 words off: the original keeps the switch value (andi v1) apart from the default value (andi t2) |
| `func_005A7660` | `netwk` 005A7660 | 389 | [other_keys_and_romaji.c](../../src/online/lobby/keyboard/other_keys_and_romaji.c) | Called by DispSoftkeyboard. Calls set\_font\_glyph\_sizes, strlen, sk\_letlenU |

## Online: lobby, menus

The lobby's menus and options.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `lookup_item_label` | `netwk` 00599D00 | 77 | [draft](../../src/online/lobby/menus/item_label.c#L20) | The label of item id: a fixed text from 10000 up, else the name found in the label file; 0 when the file is not loaded or has no such item |
| `Session_PickVariant` | `netwk` 00552C80 | 104 | [draft](../../src/online/lobby/menus/online_front_end_small.c#L7276) | Picks the next session variant into D\_002F88B6 for the selected slot list: with nothing chosen, D\_00306645 \* 16; at the list's last step, a random one of the chosen record's last ids; else a random ... |
| `draw_menu_page_lines` | `netwk` 005969D0 | 177 | [draft](../../src/online/lobby/menus/menu_page_lines.c#L14) | One line's place and look |
| `QuitMenu_ReadInput` | `netwk` 00566820 | 230 | [draft](../../src/online/lobby/menus/quit_input.c#L29) | Takes the confirm, cancel and direction input of the quit menu; a held direction repeats every 8th frame |

## Online: lobby, network settings

Setting up the network connection.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Net_disp_net_name` | `netwk` 0058D780 | 209 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Its name says: Net disp net name |
| `Yn_NetcnfMenuMove` | `netwk` 005C94F0 | 1,274 | [draft](../../src/online/lobby/network_settings/settings_menu_steps.c#L261) | One frame of the settings list screen |

## Online: lobby, rooms and floors

Choosing an area and a room, and waiting in it.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `RoomSearch_StepChoice` | `netwk` 005AD370 | 68 | [draft](../../src/online/lobby/rooms_and_floors/arealist.c#L59) | Moves the cursor of list n one place left or right, keeping it between its range's ends |
| `PlayerSlot_DrawDetails` | `netwk` 005D0330 | 226 | [draft](../../src/online/lobby/rooms_and_floors/game_start.c#L604) | Draws the selected player's name, id, ranks and counts at the slot's positions |

## Online: lobby, web pages

The small web browser that shows the lobby's pages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `upload_png_palette_with_clut_swizzle_and_binary_transparency` | `netwk` 005C5CE0 | 127 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: upload png palette with clut swizzle and binary transparency |
| `DlgPointer_Draw` | `netwk` 005733E0 | 500 | [bars_menu_and_pointer.c](../../src/online/lobby/web_pages/drawing/bars_menu_and_pointer.c) | Its name says: DlgPointer Draw |

## Online: secure web

Fetching secure web pages: the game's side of it. The rest of it is in libraries/.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `get_CA_size` | `nethttp` 00712830 | 9 | [draft](../../src/online/secure_web/lb_t.c#L17) | Returns the first entry of the CA size list |

## Libraries: engine

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `LSC_LockCrs` | `main` 0013D1D8 | 7 | [draft](../../libraries/cri/adx/lsc.c#L297) | Holds off other threads while a list is taken; crs is not used |
| `mwsfcre_CalcWorkCtrl` | `main` 0015BB50 | 7 | [draft](../../libraries/cri/sofdec/mwsfcre.c#L97) | Two fixed buffer sizes (0x4000 and 0x700 bytes); returns their sum |
| `SFXA_Destroy` | `main` 0017A490 | 10 | [draft](../../libraries/cri/sofdec/sfxa.c#L48) | Frees an alpha handle |
| `SFXZ_Destroy` | `main` 0017D540 | 10 | [draft](../../libraries/cri/sofdec/sfxz.c#L48) | Frees a depth handle |
| `iGetTimerSystemTime` | `main` 0011E4E0 | 19 | [draft](../../libraries/sony/libkernl/timer.c#L365) | Its name says: iGetTimerSystemTime |
| `sfxalp_SearchFreeHn` | `main` 0017A418 | 20 | [draft](../../libraries/cri/sofdec/sfxa_scan.c#L29) | The first free alpha handle, or 0 |
| `sfx_SearchFreeHn` | `main` 0017CDB8 | 20 | [draft](../../libraries/cri/sofdec/sfx.c#L45) | The first free handle, or 0 |
| `sfxzmv_SearchFreeHn` | `main` 0017D4E0 | 20 | [draft](../../libraries/cri/sofdec/sfxz_scan.c#L40) | The first free depth handle, or 0 |
| `mwPlyFxGetLumiPrm` | `main` 00161C20 | 28 | [draft](../../libraries/cri/sofdec/mwsfsfx_scan3.c#L44) | The luminance key of a movie's alpha: its two limits, and the key as 1 only when it is 1 |
| `GetTimerSystemTime` | `main` 0011E530 | 31 | [draft](../../libraries/sony/libkernl/timer.c#L373) | Its name says: GetTimerSystemTime |
| `sfxzmv_GetZfrmInf` | `main` 0017D7B0 | 32 | [draft](../../libraries/cri/sofdec/sfxz_scan2.c#L51) | The entry between tag and endtag in the depth frames' tag group, or none and size 0 when there is no group |
| `mwPlyExecSvrHndl` | `main` 00163E18 | 39 | [draft](../../libraries/cri/sofdec/mwsfsvr_0_mwPlyExecSvrHndl.c#L18) | Runs a player's server step, unless the player is not in use, already in a step, or the server is asked to stay out |
| `sceCdStandby` | `main` 00101A38 | 43 | [draft](../../libraries/sony/libcdvd/libcdvd_2.c#L42) | Its name says: sceCdStandby |
| `memcpy` | `main` 00107B50 | 44 | [libc_125660.c](../../libraries/open_source/newlib/libc_125660.c) | Its name says: memcpy |
| `sfxcnv_CnvAlphFulYcc420mbToArgb8888mb` | `main` 0017B6A0 | 48 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L95) | The macroblock frame with alpha in its lower half, to macroblock ARGB8888 |
| `sfxcnv_CnvOpeqYcc420plnToY84C44` | `main` 0017BD70 | 51 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L179) | Converts planar YCC to Y84C44: a luma buffer and a chroma buffer |
| `adxm_goto_svr_border` | `main` 0012A7A0 | 54 | [draft](../../libraries/cri/adx/adx_mps2_0_adxm_goto_svr_border.c#L45) | Its name says: adxm goto svr border |
| `sfxcnv_CnvYcc420plnToYuv422` | `main` 0017BAD8 | 59 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L135) | Converts a planar YCC frame to YUV422 |
| `sfxcnv_CnvYcc420plnToArgb8888` | `main` 0017A9A8 | 60 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L28) | Converts a planar YCC frame to ARGB8888 |
| `CFT_Ycc420mbToArgb8888mbUserTable` | `main` 0014F410 | 61 | [draft](../../libraries/cri/sofdec/cft.c#L649) | Macroblocks to ARGB8888 macroblocks (1024 bytes each) through a colour table |
| `sfxcnv_CnvYcc420plnToRgb888` | `main` 0017CA58 | 61 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L210) | Converts a planar YCC frame to RGB888 |
| `sfxcnv_CnvAlphFulYcc420mbToArgb8888` | `main` 0017B0A0 | 63 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L61) | The macroblock frame with alpha in its lower half, to linear ARGB8888 |
| `memmove` | `main` 00107C00 | 65 | [draft](../../libraries/open_source/newlib/newlib_2.c#L19) | Copies n bytes between areas that may overlap and returns dst |
| `Sofdec_latch_first_picture_offset` | `main` 0016EF70 | 66 | [draft](../../libraries/cri/sofdec/sfmpv_scan5.c#L291) | Records the start offset of the video: the time code of the current picture less the stream's start time |
| `CFT_Ycc420mbToArgb8888UserTable` | `main` 0014F528 | 71 | [draft](../../libraries/cri/sofdec/cft.c#L670) | Macroblocks to an ARGB8888 line image through a colour table |
| `_sceSifCmdIntrHdlr` | `main` 00116BC8 | 82 | [draft](../../libraries/sony/libkernl/_sceSifCmdIntrHdlr.c#L48) | Its name says:  sceSifCmdIntrHdlr |
| `InitTLB32MB` | `main` 0011CE10 | 125 | [draft](../../libraries/sony/libkernl/tlbfunc_8.c#L43) | Its name says: InitTLB32MB |
| `_SearchEntry` | `main` 00183E20 | 160 | [draft](../../libraries/sony/not_identified/func_002B8260_f1.c#L23) | Looks for a name among the n entries of a directory that starts at cluster cl; \*out gets the entry, \*pos its place |
| `basic_thread` | `main` 00181768 | 192 | [draft](../../libraries/sony/not_identified/func_002B5BA8_f1.c#L81) | Its name says: basic thread |
| `Sofdec_reserve_or_reuse_picture_record_and_prepare_reference_request_candidate` | `main` 0016EC58 | 198 | [sfmpv_scan9.c](../../libraries/cri/sofdec/sfmpv_scan9.c) | Its name says: Sofdec reserve or reuse picture record and prepare reference request |
| `mwPlyCreateSofdec` | `main` 0015C9C0 | 221 | [draft](../../libraries/cri/sofdec/mwsfcre_scan5.c#L48) | Creates a movie player: finds a free handle, builds its Sofdec decoder, stream joints, stream manager, command list, effects and tag handles, and returns it (null with the reason printed when any ... |
| `_sceFs_Rcv_Intr` | `main` 00117FA8 | 237 | [draft](../../libraries/sony/libkernl/_sceFs_Rcv_Intr.c#L31) | Its name says:  sceFs Rcv Intr |

## Libraries: online lobby

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `sceNetcnfifDataInit` | `netwk` 005CF028 | 29 | [draft](../../libraries/sony/netgui/func_002DAC60_f1.c#L13) | Its name says: sceNetcnfifDataInit |
| `shift_temp` | `netwk` 0059F360 | 68 | [draft](../../libraries/access/ask_kana_kanji/ime_nm.c#L1272) | Moves a record out of the temporary page that is being replaced into the new page's free space |
| `set_synref` | `netwk` 0059C160 | 71 | [draft](../../libraries/access/ask_kana_kanji/synref.c#L21) | Collects the dictionary record's entries into the reference list, without repeats and at most 32, keeping the longest reading length in \*longest |
| `func_0059BD30` | `netwk` 0059BD30 | 124 | [draft](../../libraries/access/ask_kana_kanji/synonym.c#L54) | Fills result with the synonyms of the first len bytes of key: 1 when there are some, 0 when there are none, 2 on a read error and -3 with no dictionary |
| `setu_end` | `netwk` 0059B9C0 | 131 | [draft](../../libraries/access/ask_kana_kanji/imef.c#L635) | MH1's setu\_end: a character code (a0) is tested against lists of codes, with the kind byte flag deciding the answer |
| `inflate_trees_dynamic` | `netwk` 005C4090 | 133 | [draft](../../libraries/open_source/zlib/inflate.c#L762) | inflate\_trees\_dynamic: the literal/length and distance trees of a dynamic block |
| `func_0059A980` | `netwk` 0059A980 | 182 | [draft](../../libraries/access/ask_kana_kanji/kana_reset.c#L96) | Clears the engine's state, work buffers and dictionary tables before it is set up |
| `sceNetcnfifLoadEntryAuto` | `netwk` 005CE390 | 241 | [draft](../../libraries/sony/libnetcnfif/copy_in_netwk/sceNetcnfifLoadEntryAuto.c#L27) | Its name says: sceNetcnfifLoadEntryAuto |
| `huft_build` | `netwk` 005C3A50 | 329 | [inflate.c](../../libraries/open_source/zlib/inflate.c) | Its name says: huft build |
| `func_0059FDA0` | `netwk` 0059FDA0 | 332 | [ime_nm.c](../../libraries/access/ask_kana_kanji/ime_nm.c) | Called by henkan. Calls is\_num, is\_alpha, is\_alphanum |

## Libraries: secure web library

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `parsei` | `nethttp` 006C83F0 | 310 | [draft](../../libraries/sony/libhttp/scehttpauth.c#L616) | Parses the parameters of an Authentication-Info header (nextnonce, cnonce, rspauth, qop, nc) |
| `SHA1_Update` | `nethttp` 00704F18 | 369 | [draft](../../libraries/rsa/sslc/crypto/sha/sha1dgst.c#L145) | Adds len bytes of data to the hash: fills the partial block first, hashes each whole 64-byte block through c->block, and keeps the rest for later |
| `read_response` | `nethttp` 006C1D88 | 974 | [draft](../../libraries/sony/libhttp/scehttp.c#L687) | Reads the response: the status line and headers, Connection and Keep-Alive, then the body with a known length, up to the close, or chunked (handing each chunk to chunk\_cb) |

Made by `tools/todo.py`.
