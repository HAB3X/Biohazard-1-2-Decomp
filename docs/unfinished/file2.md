# File 2: functions that are left

1,219 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: camera

The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `RoomCam_ChooseAndUpdate` | `game` 00594F00 | 231 | [draft](../../src/game/camera/room_cameras.c#L559) | Once a frame: picks the camera (the one held by unk6, else the highest-priority one whose zone our player is in, keeping the current one among equals); a new camera waits up to 8 frames when it ranks ... |

## Game: combat

Hit shapes and damage.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `push_players_behind_wall` | `game` 006CE480 | 76 | [draft](../../src/game/combat/hit_shapes/push_walls.c#L81) | Holds the players back from the wall at actor wall->obj: a player with y below -870 is moved to 200 units before the actor's z when it has got past that point |
| `Actors_UpdatePushing` | `game` 006CBE40 | 89 | [the other game's C](../../src/game/combat/hit_shapes/actor_pushing.c#L49) | Runs once a frame, after every actor has registered itself: gives each registered actor its hit shape and shadow, pushes the actors that overlap apart, keeps the players behind the Queen Leech's wall ... |
| `func_006CE5B0` | `game` 006CE5B0 | 175 | [push_walls.c](../../src/game/combat/hit_shapes/push_walls.c) | Calls count\_frames\_in\_same\_cell, Enemy\_GetPlayerDistance, Enemy\_UpdatePlayerInterest |
| `find_segment_sphere_boundary_point_with_additional_admission_margin_candidate` | `game` 00549D50 | 186 | [hit_sphere_contacts.c](../../src/game/combat/hit_shapes/hit_sphere_contacts.c) | Its name says: find segment sphere boundary point with additional admission margin |
| `push_actor_pair_apart` | `game` 006CC460 | 245 | [the other game's C](../../src/game/combat/hit_shapes/actor_pushing.c#L223) | Pushes registered actors ki and kj apart by `push` (the move that takes ki out of kj), and adds what they moved to gHitPushes |
| `resolve_directed_angular_volume_contact_point_candidate` | `game` 006CDD10 | 274 | [overlap_tests.c](../../src/game/combat/hit_shapes/overlap_tests.c) | Its name says: resolve directed angular volume contact point |
| `resolve_body_overlap` | `game` 006CBFB0 | 297 | [draft](../../src/game/combat/hit_shapes/actor_pushing.c#L88) | Finds the registered actor of the kinds in `mask` that actor o (registered as entry i, with hit shape `shape`) overlaps most, and pushes the pair apart (push\_actor\_pair\_apart) when o is a character, ... |
| `Attacks_UpdateInProgress` | `game` 005AC1E0 | 445 | [draft](../../src/game/combat/attacks_in_progress.c#L106) | Once a frame: runs each attack's hit test, books its damage and ends the spent ones |
| `func_0054A040` | `game` 0054A040 | 449 | [hit_sphere_contacts.c](../../src/game/combat/hit_shapes/hit_sphere_contacts.c) | Called by func\_005AC8E0, func\_005AD410. Calls Coll\_IsBlockedOnGrid0, find\_segment\_sphere\_boundary\_point\_with\_additional\_admission\_margin\_candidate, Hit\_TestSegmentSphere |
| `test_capsule_capsule_overlap` | `game` 006CD060 | 692 | [draft](../../src/game/combat/hit_shapes/overlap_tests.c#L137) | Tests capsule A against capsule B (their radii added): returns 1 when they overlap, and writes in `push` the move that takes B out of A, as the draft below computes it |

## Game: effects

Smoke, sparks, blood and other effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006E7AA0` | `game` 006E7AA0 | 74 | [effect_release_and_spawn_jobs_f2.c](../../src/game/effects/effect_release_and_spawn_jobs_f2.c) | Calls Job\_Clear |
| `Effect_SamplePartPose` | `game` 006272B0 | 96 | [pool_create_child_f2.c](../../src/game/effects/pool/pool_create_child_f2.c) | As in the other game: Samples one child part's scale, translation and angles from the effect's scene track and places them in the part's transform; returns 1, or 0 when there is no part or no track id |
| `func_0068FD80` | `game` 0068FD80 | 104 | [effect_falling_and_delayed_spawn_f2.c](../../src/game/effects/effect_falling_and_delayed_spawn_f2.c) | Nothing known yet |
| `func_00563A60` | `game` 00563A60 | 122 | [effect_release_and_spawn_jobs_f2.c](../../src/game/effects/effect_release_and_spawn_jobs_f2.c) | Calls Effect\_AllocForId, Effect\_SelectVariant, Effect\_Free |
| `func_006E78B0` | `game` 006E78B0 | 123 | [effect_release_and_spawn_jobs_f2.c](../../src/game/effects/effect_release_and_spawn_jobs_f2.c) | Calls Zone\_Contains, EvFlag\_Clear |
| `func_006E63C0` | `game` 006E63C0 | 128 | [effect_falling_and_delayed_spawn_f2.c](../../src/game/effects/effect_falling_and_delayed_spawn_f2.c) | Calls Prompt\_StartChoice, Prompt\_ShowMessageAndConfirm, Prompt\_StepChoice |
| `func_006E72F0` | `game` 006E72F0 | 136 | [effect_release_and_spawn_jobs_f2.c](../../src/game/effects/effect_release_and_spawn_jobs_f2.c) | Calls Actor\_QueueReaction, Prompt\_StartChoice, Prompt\_ShowMessageAndConfirm |
| `func_006E75A0` | `game` 006E75A0 | 195 | [effect_release_and_spawn_jobs_f2.c](../../src/game/effects/effect_release_and_spawn_jobs_f2.c) | Calls Job\_Clear |
| `Eff_SampleChildTrack` | `game` 00627430 | 200 | [pool_create_child_f2.c](../../src/game/effects/pool/pool_create_child_f2.c) | As in the other game: Samples a child part's tracks and applies the parent effect's offset, angle, scale, and camera-offset flags |
| `sample_parent_bound_effect_then_hold_fade_and_emit_type1e_parent_particles` | `game` 00628200 | 213 | [effect_random_yaw_and_spinner_f2.c](../../src/game/effects/effect_random_yaw_and_spinner_f2.c) | Its name says: sample parent bound effect then hold fade and emit type1e parent particles |
| `Effect_SampleTrackPose` | `game` 005641B0 | 223 | [draft](../../src/game/effects/effect_part_track_readers_f2.c#L41) | Samples every channel of one part's tracks at the effect's frame into out: position and scale (the key's value over 16) and the three angles as 16-bit turns |
| `func_005B9E50` | `game` 005BE4A0 | 254 | [effect_on_floor_81_and_heights.c](../../src/game/effects/effect_on_floor_81_and_heights.c) | Calls Effect\_Free, Coll\_GetFloorHeight, Effect\_Spawn |
| `func_006E65C0` | `game` 006E65C0 | 280 | [effect_falling_and_delayed_spawn_f2.c](../../src/game/effects/effect_falling_and_delayed_spawn_f2.c) | Calls Actor\_QueueReaction, Camera\_ForceRoomCamera, Prompt\_StartChoice |
| `Effect_SpawnCharacterSplashes` | `game` 005BDFF0 | 298 | [draft](../../src/game/effects/effects.c#L177) | The splashes a character makes: for each of its bones in the table of splash bones (the effect's kind picks the set), one splash where the bone is in the water's band and one where it crosses the ... |

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Enemy45_IsStrongerHit` | `game` 005E9A70 | 19 | [draft](../../src/game/enemies/zombie/zombie_f2.c#L782) | Whether it is in action 3, step 0, after a hit of any kind but 0 (byte 0x140) |
| `Enemy_PickRandomWait` | `game` 006112B0 | 29 | [draft](../../src/game/enemies/targeting/targeting_angles.c#L33) | One of the eight waits in row of D\_006F7700 at random, in game frames (at least 1) |
| `Enemy_DecayInterest` | `game` 00613B60 | 35 | [draft](../../src/game/enemies/targeting/targeting_f2.c#L214) | Lowers how well t knows a player, NPC or enemy, by a step that shrinks as kind's divisor grows; it goes back to 0 when it leaves 0 to 0x1FFF. |
| `func_0069F6D0` | `game` 0069F6D0 | 50 | [caterpillar_saved_pose_f2.c](../../src/game/enemies/caterpillar/caterpillar_saved_pose_f2.c) | Called by func\_006985B0. Calls Effect\_SpawnAtFloorBelow |
| `func_00684070` | `game` 00684070 | 53 | [zombie_obstacle_f2.c](../../src/game/enemies/zombie/zombie_obstacle_f2.c) | Calls Actor\_AdvanceMotionTracks, Zombie\_SetMotionBlend, Switch\_GetStatus |
| `Zombie_ChooseStepByHomeDistance` | `game` 00684E60 | 53 | [zombie_door_f2.c](../../src/game/enemies/zombie/zombie_door_f2.c) | Its name says: Zombie ChooseStepByHomeDistance |
| `func_005B7A30` | `game` 005B7A30 | 56 | [crow_attack_steps_f2.c](../../src/game/enemies/crow/crow_attack_steps_f2.c) | Called by Crow\_AttackStep0, Crow\_AttackStep1. Calls S16\_ClampAbs, Actor\_AdvanceMotionTracks, Crow\_SetMotion |
| `advance_motion_with_temp_track_ids` | `game` 005A4090 | 59 | [motion_change.c](../../src/game/enemies/common/motion_change.c) | Its name says: advance motion with temp track ids |
| `func_005817F0` | `game` 005817F0 | 60 | [gamma_hunter_get_up_f2.c](../../src/game/enemies/gamma_hunter/gamma_hunter_get_up_f2.c) | Calls GammaHunter\_PlayMotion, Actor\_SetTrackRestartMarks, Enemy\_ForgetTargets |
| `func_00581BA0` | `game` 00581BA0 | 65 | [gamma_hunter_get_up_f2.c](../../src/game/enemies/gamma_hunter/gamma_hunter_get_up_f2.c) | Calls GammaHunter\_PlayMotion, Actor\_SetTrackRestartMarks, Enemy\_ForgetTargets |
| `Zombie_EnterHitReactionByKind` | `game` 00686E80 | 73 | [zombie_enemy45_f2.c](../../src/game/enemies/zombie/zombie_enemy45_f2.c) | As in the other game: Starts the hit reaction (action 3) after a hit, at the step that suits its kind and how hard it was hit; returns 1 for a hit on a kind 2 zombie, which also sets its mode |
| `Enemy45_AttackFirst` | `game` 005E6050 | 74 | [draft](../../src/game/enemies/zombie/zombie_f2.c#L354) | Action 2, step 1: attacks in motion 5, turning to its target between frames 6 and 16; then starts action 1, step 7 |
| `Enemy45_AttackSecond` | `game` 005E6320 | 74 | [draft](../../src/game/enemies/zombie/zombie_f2.c#L392) | Action 2, step 4: attacks in motion 8, turning to its target between frames 6 and 16; then starts action 1, step 2 |
| `func_00684220` | `game` 00684220 | 76 | [zombie_chase_f2.c](../../src/game/enemies/zombie/zombie_chase_f2.c) | Calls Actor\_AdvanceMotionTracks, Enemy\_EnterAction |
| `Enemy_RollWaitByDifficulty` | `game` 00611330 | 77 | [draft](../../src/game/enemies/targeting/targeting_interest_and_waits.c#L51) | One of kind's eight waits at random, by the difficulty (D\_006F7740, in seconds), scaled by the percentage the weapon that hit t has in D\_006F79E0, in game frames (at least 1) |
| `func_00688440` | `game` 00688440 | 77 | [zombie_pause_f2.c](../../src/game/enemies/zombie/zombie_pause_f2.c) | Called by func\_00674C50, func\_006829C0. Calls func\_00688580 |
| `func_006EC930` | `game` 006EC930 | 77 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_006EE0E0` | `game` 006EE0E0 | 77 | [enemy_place_messages_f2.c](../../src/game/enemies/common_update/enemy_place_messages_f2.c) | Called by func\_006E84A0. Calls Enemy\_FindActiveOfSet, Enemy\_CanSlideToSavedPose, Enemy\_StartSlideToSavedPose |
| `func_006EF3F0` | `game` 006EF3F0 | 80 | [enemy_place_messages_f2.c](../../src/game/enemies/common_update/enemy_place_messages_f2.c) | Called by func\_006E84A0. Calls Enemy\_FindActiveOfSet, Enemy\_CanSlideToSavedPose, Enemy\_StartSlideToSavedPose |
| `func_006EC7E0` | `game` 006EC7E0 | 82 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate, Enemy\_WritePlaceByteFullMsg40. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, Enemy\_PackInterest |
| `func_006ECBE0` | `game` 006ECBE0 | 82 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `Enemy_TurnTowardPosF2` | `game` 00613E30 | 85 | [targeting_f2.c](../../src/game/enemies/targeting/targeting_f2.c) | Its name says: Enemy TurnTowardPosF2 |
| `func_006EA510` | `game` 006EA510 | 85 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_006EBB20` | `game` 006EBB20 | 85 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_006EE5A0` | `game` 006EE5A0 | 85 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls func\_006F04C0 |
| `func_005B7C80` | `game` 005B7C80 | 87 | [crow_attack_steps_f2.c](../../src/game/enemies/crow/crow_attack_steps_f2.c) | Called by Crow\_AttackStep0, Crow\_AttackStep1. Calls Actor\_AdvanceMotionTracks, Enemy\_HasTouchedCharacter, Enemy\_TakeCachedTarget |
| `func_005BC090` | `game` 005BC090 | 88 | [tentacle_tip.c](../../src/game/enemies/tentacle_tip/tentacle_tip.c) | Calls Enemy\_GetScale, Epp\_LookUpRespawnPoint, Enemy\_SendChangedMessage |
| `func_006EB870` | `game` 006EB870 | 89 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_006ECA70` | `game` 006ECA70 | 89 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate, Enemy\_WritePlaceByteFullMsg41. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, Enemy\_PackInterest |
| `func_005B7B10` | `game` 005B7B10 | 90 | [crow_attack_steps_f2.c](../../src/game/enemies/crow/crow_attack_steps_f2.c) | Called by Crow\_AttackStep0, Crow\_AttackStep1. Calls Actor\_AdvanceMotionTracks, Crow\_SetMotion, Actor\_SetTrackRestartMarks |
| `func_0065A670` | `game` 0065A670 | 90 | [enemy_action_steps_f2.c](../../src/game/enemies/common/enemy_action_steps_f2.c) | Called by Enemy\_Update, Enemy\_UpdateClassA, Enemy\_UpdateClassB |
| `f2_func_005E7280` | `game` 005E7280 | 91 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Enemy\_ForgetTargets, Epp\_LookUpRespawnPoint, Enemy45\_SetStep |
| `func_006ED1C0` | `game` 006ED1C0 | 91 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, Enemy\_FindActiveOfSet, read\_low\_order\_integer\_bits |
| `func_005E94F0` | `game` 005E94F0 | 92 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Called by Enemy45\_Idle, Enemy45\_StandAndWatch, Enemy45\_WalkAfterTarget. Calls Enemy\_StartMotionOnTrackF2, Enemy\_StartMotionLayers, Actor\_AdvanceMotionTracks |
| `func_0062E560` | `game` 0062E560 | 96 | [scissortail_set_action.c](../../src/game/enemies/scissortail/scissortail_set_action.c) | Called by reroll\_actor\_step, Scissortail\_ReactToTarget, Scissortail\_SetAction. Calls Enemy\_RandomWaitFrames, Enemy\_RollWaitByDifficulty, func\_0062E370 |
| `func_00685690` | `game` 00685690 | 96 | [zombie_placed_grab.c](../../src/game/enemies/zombie/zombie_placed_grab.c) | Calls Zombie\_CanAttackTarget, Enemy\_Notices, Enemy\_EnterAction |
| `func_006EEEC0` | `game` 006EEEC0 | 96 | [enemy_place_messages_f2.c](../../src/game/enemies/common_update/enemy_place_messages_f2.c) | Called by func\_006E84A0. Calls Enemy\_FindActiveOfSet, Nav\_GetNodePos, Enemy\_CanSlideToSavedPose |
| `func_006EE700` | `game` 006EE700 | 99 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls Enemy\_FindActiveOfSet, Enemy\_UnpackInterestRows |
| `func_005E5A30` | `game` 005E5A30 | 100 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls flGetHierarchySI, Nav\_GetNodePos, Actor\_SetTrackRestartMarks |
| `func_00611B60` | `game` 00611B60 | 100 | [targeting_notices_f2.c](../../src/game/enemies/targeting/targeting_notices_f2.c) | Called by func\_0055B390. Calls Char\_IsOutOfGame, Char2\_IsInMotion41, Enemy\_MeasurePlayerDistance |
| `f2_func_00581A00` | `game` 00581A00 | 101 | [gamma_hunter_get_up_f2.c](../../src/game/enemies/gamma_hunter/gamma_hunter_get_up_f2.c) | Calls GammaHunter\_PlayMotion, Enemy\_ForgetTargets, Actor\_AdvanceMotionTracks |
| `func_00612FE0` | `game` 00612FE0 | 101 | [targeting_interest_and_waits.c](../../src/game/enemies/targeting/targeting_interest_and_waits.c) | Called by func\_00604870. Calls Enemy\_MeasureNpcDistance, Enemy\_DecayInterest, Char\_IsOutOfGame |
| `Zombie_ProbeAhead` | `game` 00683140 | 104 | [draft](../../src/game/enemies/zombie/zombie_thrown_off_f2.c#L480) | Probes the point 25 units ahead of the actor: by the interaction status read from the room masks it either advances the action to motion 0x34 or checks the probe result, hands over to the category ... |
| `func_00581D90` | `game` 00581D90 | 106 | [gamma_hunter_f2.c](../../src/game/enemies/gamma_hunter/gamma_hunter_f2.c) | Calls GammaHunter\_PlayMotion, Enemy\_ForgetTargets, Actor\_AdvanceMotionTracks |
| `func_005E51D0` | `game` 005E51D0 | 106 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Actor\_SetTrackRestartMarks, Enemy\_UpdateRouteGoal, Enemy45\_GoIdle |
| `func_00658DD0` | `game` 00658DD0 | 106 | [enemy_action_steps_f2.c](../../src/game/enemies/common/enemy_action_steps_f2.c) | Calls Npc\_MayInteractWith |
| `func_0067B430` | `game` 0067B430 | 106 | [zombie_placed_grab.c](../../src/game/enemies/zombie/zombie_placed_grab.c) | Calls Actor\_AdvanceMotionTracks, Enemy\_TakeCachedTarget, Enemy\_EnterAction |
| `func_005DC920` | `game` 005DC920 | 107 | [dog_wait_and_glide.c](../../src/game/enemies/dog/dog_wait_and_glide.c) | Calls Dog\_ChangeMotion, Sound\_StartFromBank, Actor\_AdvanceMotionTracks |
| `func_00613180` | `game` 00613180 | 107 | [targeting_interest_and_waits.c](../../src/game/enemies/targeting/targeting_interest_and_waits.c) | Called by func\_00604870. Calls Coll\_IsBlockedOnGrid0, Enemy\_IsInView |
| `func_0054CF20` | `game` 0054CF20 | 109 | [regis_licker_anchor_task.c](../../src/game/enemies/regis_licker/regis_licker_anchor_task.c) | Calls Task\_Free |
| `func_005DC3B0` | `game` 005DC3B0 | 109 | [dog_wait_and_glide.c](../../src/game/enemies/dog/dog_wait_and_glide.c) | Calls Dog\_ChangeMotion, Actor\_AdvanceMotionTracks, S16\_ClampAbs |
| `choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate` | `game` 005DE340 | 109 | [dog_update_f2.c](../../src/game/enemies/dog/dog_update_f2.c) | Its name says: choose actor 6055e0 next action with policy cached target and turn interposition |
| `func_005DB170` | `game` 005DB170 | 110 | [dog_idle_steps_f2.c](../../src/game/enemies/dog/dog_idle_steps_f2.c) | Calls Dog\_ChangeMotion, Actor\_SetTrackRestartMarks, Enemy\_UpdateRouteGoal |
| `func_00581630` | `game` 00581630 | 112 | [gamma_hunter_get_up_f2.c](../../src/game/enemies/gamma_hunter/gamma_hunter_get_up_f2.c) | Calls GammaHunter\_PlayMotion, Enemy\_ForgetTargets, Actor\_AdvanceMotionTracks |
| `func_00682BC0` | `game` 00682BC0 | 113 | [zombie_enemy45_f2.c](../../src/game/enemies/zombie/zombie_enemy45_f2.c) | Calls Actor\_RotateVector, Zone\_Trigger, Switch\_GetStatus |
| `func_0062B160` | `game` 0062B160 | 114 | [scissortail.c](../../src/game/enemies/scissortail/scissortail.c) | Calls Enemy\_SendChangedMessage, Effect\_StartPairAtPoint, Scissortail\_StartMotion |
| `func_005FB5D0` | `game` 005FB5D0 | 115 | [licker_revive_and_surfaces_f2.c](../../src/game/enemies/licker/licker_revive_and_surfaces_f2.c) | Calls Licker\_SetMotionF2, Enemy\_ForgetTargets, Actor\_AdvanceMotionTracks |
| `func_005FBA20` | `game` 005FBA20 | 115 | [licker_revive_and_surfaces_f2.c](../../src/game/enemies/licker/licker_revive_and_surfaces_f2.c) | Calls Licker\_SetMotionF2, Enemy\_ForgetTargets, Actor\_AdvanceMotionTracks |
| `func_005DBB40` | `game` 005DBB40 | 116 | [dog_idle_steps_f2.c](../../src/game/enemies/dog/dog_idle_steps_f2.c) | Calls Dog\_ChangeMotion, Actor\_AdvanceMotionTracks, Dog\_StartAction |
| `Dog_MoveByMotionStep` | `game` 005DEAF0 | 116 | [dog.c](../../src/game/enemies/dog/dog.c) | As in the other game: Moves the dog by what its motion moves it this frame, turned and scaled as the dog is |
| `func_005E8EF0` | `game` 005E8EF0 | 118 | [zombie_enemy45_f2.c](../../src/game/enemies/zombie/zombie_enemy45_f2.c) | Called by Enemy45\_StandAndWatch, Enemy45\_WalkAfterTargetBriefly, Zombie\_TurnAndRecoil. Calls Enemy\_IsRunByThisMachine, Enemy45\_SetStepTimers, Enemy45\_SetStep |
| `func_00582F70` | `game` 00582F70 | 119 | [gamma_hunter_resume_and_turn.c](../../src/game/enemies/gamma_hunter/gamma_hunter_resume_and_turn.c) | Called by func\_0057E750. Calls Coll\_GetFloorHeight |
| `func_006ECD30` | `game` 006ECD30 | 119 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate, Enemy\_WritePlaceFullMsg42. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, EnemySet\_ClearFollowFlag |
| `func_005BBE30` | `game` 005BBE30 | 120 | [shared_actions.c](../../src/game/enemies/tentacle_tip/shared_actions.c) | Calls Enemy\_GetScale, spawn\_linked\_effects\_72\_73\_74, Enemy\_SendChangedMessage |
| `func_005ECEB0` | `game` 005ECEB0 | 120 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Calls AlphaHunter\_ChangeMotionF2, Actor\_AdvanceMotionTracks, AlphaHunter\_ChangeAction |
| `func_00612E00` | `game` 00612E00 | 120 | [targeting_interest_and_waits.c](../../src/game/enemies/targeting/targeting_interest_and_waits.c) | Called by func\_00604870. Calls Char\_IsOutOfGame, Enemy\_MeasurePlayerDistance, Enemy\_DecayInterest |
| `func_0069C690` | `game` 0069C690 | 120 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Caterpillar\_TryCloseAttack, Caterpillar\_FindPlayerToCatch, Actor\_AdvanceMotionTracks |
| `func_006EC070` | `game` 006EC070 | 120 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_0062E370` | `game` 0062E370 | 121 | [scissortail_set_action.c](../../src/game/enemies/scissortail/scissortail_set_action.c) | Called by func\_0062E560 |
| `func_00697200` | `game` 00697200 | 122 | [placement_frame_f2.c](../../src/game/enemies/placement/placement_frame_f2.c) | Called by func\_00696610 |
| `Enemy_UpdateAll` | `game` 006973F0 | 122 | [draft](../../src/game/enemies/placement/placement.c#L473) | Runs every enemy of the room for one frame: its step function, its move and its hit, in list order |
| `func_0058B7E0` | `game` 0058B7E0 | 123 | [dog_update_f2.c](../../src/game/enemies/dog/dog_update_f2.c) | Calls Actor\_StartFollowEffect, func\_0058D640, func\_0058DA60 |
| `func_005E6450` | `game` 005E6450 | 123 | [zombie_enemy45_f2.c](../../src/game/enemies/zombie/zombie_enemy45_f2.c) | Calls Enemy\_TurnYawLimited, Actor\_AdvanceMotionTracks, Enemy45\_SetStep |
| `func_005E7090` | `game` 005E7090 | 123 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Actor\_SetTrackRestartMarks, move\_actor\_by\_rotated\_offset, Actor\_AdvanceMotionTracks |
| `func_005DB3C0` | `game` 005DB3C0 | 124 | [dog.c](../../src/game/enemies/dog/dog.c) | Calls Dog\_ChangeMotion, Actor\_SetTrackRestartMarks, Enemy\_UpdateChaseGoal |
| `func_006852F0` | `game` 006852F0 | 124 | [zombie_state.c](../../src/game/enemies/zombie/zombie_state.c) | Calls Enemy\_EnterAction, probe\_rotated\_offset\_against\_grid, Enemy\_IsPointWithinRange |
| `func_00663560` | `game` 00674640 | 125 | [low_detail_zombie.c](../../src/game/enemies/low_detail_zombie.c) | Called by Room\_UpdateDoorsAndSwitches |
| `func_0069C390` | `game` 0069C390 | 125 | [caterpillar_wait_and_hurt_f2.c](../../src/game/enemies/caterpillar/caterpillar_wait_and_hurt_f2.c) | Called by func\_0069B530 |
| `Licker_SetStepTimers` | `game` 005FCB30 | 126 | [the other game's C](../../src/game/enemies/licker/licker.c#L483) | Sets the timers a step starts with, then picks its variant |
| `func_0054D0E0` | `game` 0054D0E0 | 127 | [regis_licker_anchor_task.c](../../src/game/enemies/regis_licker/regis_licker_anchor_task.c) | Calls Task\_Free |
| `find_nearest_route_point_index_for_neighbor_filters_candidate` | `game` 005CE490 | 128 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Its name says: find nearest route point index for neighbor filters |
| `func_006EC2A0` | `game` 006EC2A0 | 128 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_0062AF50` | `game` 0062AF50 | 131 | [scissortail.c](../../src/game/enemies/scissortail/scissortail.c) | Calls Enemy\_SendChangedMessage, Scissortail\_StartMotion, Enemy\_ForgetTargets |
| `func_006AA550` | `game` 006AA550 | 131 | [giant_bee_f2.c](../../src/game/enemies/giant_bee/giant_bee_f2.c) | Called by func\_006A58C0. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `func_005DCD90` | `game` 005DCD90 | 136 | [dog_update_f2.c](../../src/game/enemies/dog/dog_update_f2.c) | Calls Enemy\_GetBearingToPlayer, Dog\_ChangeMotion, Dog\_StartJumpTimer |
| `func_0069DD90` | `game` 0069DD90 | 139 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Enemy\_RunHitReaction, or\_primary\_motion\_track\_flags\_82, Caterpillar\_SetMotion |
| `func_005B90B0` | `game` 005B90B0 | 141 | [crow.c](../../src/game/enemies/crow/crow.c) | Calls Enemy\_ForgetTargets, Crow\_SetMotion, Actor\_AdvanceMotionTracks |
| `func_0065A7E0` | `game` 0065A7E0 | 144 | [enemy_action_steps_f2.c](../../src/game/enemies/common/enemy_action_steps_f2.c) | Called by Enemy\_Revive. Calls Grid\_ShortenSegment, Quat\_AlignToAxis |
| `func_005DAD30` | `game` 005DAD30 | 148 | [dog_update_f2.c](../../src/game/enemies/dog/dog_update_f2.c) | Calls Dog\_StraightenUpperBody, Dog\_StartStepTimers, Dog\_StartSetupMotion |
| `func_00611900` | `game` 00611900 | 151 | [targeting_notices_f2.c](../../src/game/enemies/targeting/targeting_notices_f2.c) | Called by notice\_if\_run\_by\_this\_machine, Caterpillar\_FindPlayerToCatch, Caterpillar\_TryCloseAttack. Calls Char\_IsOutOfGame, Char2\_IsInMotion41, Enemy\_MeasurePlayerDistance |
| `func_006ECF10` | `game` 006ECF10 | 151 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_005E78B0` | `game` 005E78B0 | 152 | [zombie_enemy45_f2.c](../../src/game/enemies/zombie/zombie_enemy45_f2.c) | Calls Actor\_RotateVector, Zone\_Trigger, Enemy45\_SetStep |
| `func_005EA0E0` | `game` 005EA0E0 | 152 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Enemy\_UpdateTargetRelation, Enemy\_DecayKnockDown, AlphaHunter\_SetStepTimers |
| `func_006D3330` | `game` 006D3330 | 154 | [thanatos_walk_to_door.c](../../src/game/enemies/thanatos/thanatos_walk_to_door.c) | Calls Switch\_GetStatus, Thanatos\_SetMotion, Switch\_SetUpFromZone |
| `func_005E9800` | `game` 005E9800 | 156 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Called by Enemy45\_StandAndWatch, Enemy45\_WalkAfterTarget, Enemy45\_HurryAfterTarget. Calls Enemy\_IsRunByThisMachine, Enemy\_Notices, Enemy45\_SetStep |
| `func_005B9C70` | `game` 005B9C70 | 157 | [crow_attack_and_choose_f2.c](../../src/game/enemies/crow/crow_attack_and_choose_f2.c) | Called by func\_005B5760. Calls Enemy\_FindAttacker, Enemy\_BearingFromTarget, Player\_ClearFrameCounterD2C |
| `func_005FE700` | `game` 005FE700 | 157 | [licker_move_and_heading_f2.c](../../src/game/enemies/licker/licker_move_and_heading_f2.c) | Called by func\_005F8070. Calls Coll\_GetFloorHeight |
| `func_00580490` | `game` 00580490 | 158 | [grab_attack_steps.c](../../src/game/enemies/gamma_hunter/grab_attack_steps.c) | Calls GammaHunter\_PlayMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_00580840` | `game` 00580840 | 158 | [grab_attack_steps.c](../../src/game/enemies/gamma_hunter/grab_attack_steps.c) | Calls GammaHunter\_PlayMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_0054D2E0` | `game` 0054D2E0 | 159 | [regis_licker_anchor_task.c](../../src/game/enemies/regis_licker/regis_licker_anchor_task.c) | Calls Task\_Free |
| `func_005DE0C0` | `game` 005DE0C0 | 159 | [dog_update_f2.c](../../src/game/enemies/dog/dog_update_f2.c) | Called by choose\_actor\_6055e0\_next\_action\_with\_policy\_cached\_target\_and\_turn\_interposition\_candidate. Calls Enemy\_GetRawPlayerAngle, Npc\_MayInteractWith, test\_actor\_target\_floor\_bit\_clear |
| `func_005DDB90` | `game` 005DDB90 | 162 | [dog_wait_and_glide.c](../../src/game/enemies/dog/dog_wait_and_glide.c) | Calls Dog\_ChangeMotion, Enemy\_SendChangedMessage, Actor\_AdvanceMotionTracks |
| `func_005E9D30` | `game` 005E9D30 | 162 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Called by Zombie\_UpdateHeadLook |
| `func_0062FFD0` | `game` 0062FFD0 | 163 | [wall_probe.c](../../src/game/enemies/scissortail/wall_probe.c) | Called by func\_00629A80. Calls Coll\_GetFloorHeight |
| `func_005E57A0` | `game` 005E57A0 | 164 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Enemy\_PickTarget, Enemy\_FindNextRouteDoorPose, Enemy45\_SetStep |
| `func_006D54B0` | `game` 006D54B0 | 164 | [thanatos_count_apart_frames.c](../../src/game/enemies/thanatos/thanatos_count_apart_frames.c) | Called by func\_006CF660, func\_006D0A70, func\_006D16C0. Calls Enemy\_IsRunHere, Thanatos\_GetRoomFloorBand, flGetHierarchySI |
| `Dog_TakeHit` | `game` 005DE850 | 166 | [dog.c](../../src/game/enemies/dog/dog.c) | As in the other game: Applies incoming hit damage, sound, and enemy-set death state to the dog and selects its recoil, knockdown, or knockback slot response |
| `func_00583CA0` | `game` 00583CA0 | 167 | [regis_licker_update.c](../../src/game/enemies/regis_licker/regis_licker_update.c) | Calls RegisLicker\_SetStepTimers, RegisLicker\_StartFirstMotion |
| `func_005E9250` | `game` 005E9250 | 168 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Called by func\_005E4B60. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `func_00688580` | `game` 00688580 | 173 | [zombie_pause_f2.c](../../src/game/enemies/zombie/zombie_pause_f2.c) | Called by func\_00688440 |
| `GiantBee_SetStepTimers` | `game` 006AA290 | 174 | [draft](../../src/game/enemies/giant_bee/giant_bee_actions.c#L60) | Sets the wait (timer1) and the heading to keep that each step of action 1 starts with |
| `func_0069D500` | `game` 0069D500 | 175 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Caterpillar\_SetMotion, Actor\_AdvanceMotionTracks, Enemy\_TurnTowardPosF2 |
| `func_005EE6E0` | `game` 005EE6E0 | 176 | [alpha_hunter_event_flag_wait_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_event_flag_wait_f2.c) | Calls AlphaHunter\_SetMotion, Actor\_AdvanceMotionTracks, EvFlag\_PutAsOurs |
| `func_0069E4E0` | `game` 0069E4E0 | 177 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Called by func\_006985B0. Calls Caterpillar\_IsRoomOwner, Enemy\_FindAttacker, Enemy\_ApplyHitDamage |
| `TentacleTip_PickAttachNode` | `game` 005BCF40 | 178 | [the other game's C](../../src/game/enemies/tentacle_tip/shared_actions.c#L329) | Picks the nearest unoccupied gTentacleAttachNodes attachment node on t->target and claims it |
| `Zombie_WaitForEventThenLeave` | `game` 006807E0 | 179 | [draft](../../src/game/enemies/zombie/zombie.c#L918) | An enemy waiting for event flag 0xBB1 (in its own time, 0xBB2 tenths of a second): it idles (motion 0x58 from a random frame) until the flag is set, then starts motion 0x25 or 0x10 (or, in step 2, ... |
| `func_0069F110` | `game` 0069F110 | 179 | [caterpillar_wait_and_hurt_f2.c](../../src/game/enemies/caterpillar/caterpillar_wait_and_hurt_f2.c) | Called by func\_006985B0. Calls Caterpillar\_CanGoForPlayer, Model\_SetBoneAngles |
| `func_005FE090` | `game` 005FE090 | 181 | [licker_steps_f2.c](../../src/game/enemies/licker/licker_steps_f2.c) | Called by Licker\_WalkRouteStep, Licker\_ChaseWalkStep, Licker\_ChaseRunStep. Calls Grid\_ShortenSegment, Licker\_GetHeadingToPoint, S16\_ClampAbs |
| `func_0069CDF0` | `game` 0069CDF0 | 182 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Caterpillar\_SetMotion, Actor\_ClearTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_005E8020` | `game` 005E8020 | 185 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Actor\_SetTrackRestartMarks, Enemy\_TurnYawLimited, Actor\_AdvanceMotionTracks |
| `Enemy_PickBestPlayer` | `game` 00612410 | 185 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | As in the other game: Picks a player target in t->unkBB6 order, or locks onto a close unflagged player when unkC32 is 0 |
| `func_006EC4F0` | `game` 006EC4F0 | 186 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_005EA340` | `game` 005EA340 | 187 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls AlphaHunter\_ClearAim, AlphaHunter\_ChangeMotionF2, AlphaHunter\_SetStepTimers |
| `func_005EAFE0` | `game` 005EAFE0 | 187 | [alpha_hunter_steps_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_steps_f2.c) | Calls AlphaHunter\_ChangeMotionF2, Actor\_AdvanceMotionTracks, Coll\_GetFloorHeight |
| `f2_func_00584740` | `game` 00584740 | 189 | [regis_licker.c](../../src/game/enemies/regis_licker/regis_licker.c) | Calls RegisLicker\_StartMotion, Actor\_SetTrackRestartMarks, S16\_ClampAbs |
| `func_005B8C80` | `game` 005B8C80 | 189 | [crow_hurt_hide_and_move_f2.c](../../src/game/enemies/crow/crow_hurt_hide_and_move_f2.c) | Calls Crow\_SetMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_005EB2D0` | `game` 005EB2D0 | 189 | [alpha_hunter_steps_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_steps_f2.c) | Calls AlphaHunter\_ChangeMotionF2, Actor\_AdvanceMotionTracks, Coll\_GetFloorHeight |
| `func_005F1A50` | `game` 005F1A50 | 191 | [alpha_hunter_steps_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_steps_f2.c) | Called by AlphaHunter\_KnockedDownF2, AlphaHunter\_LieDownPosture2F2, AlphaHunter\_LieDownPosture1F2. Calls Char\_FindFloor |
| `Licker_KnockedOffSurfaceStep` | `game` 005FAD30 | 191 | [licker_start_and_recoil_f2.c](../../src/game/enemies/licker/licker_start_and_recoil_f2.c) | Its name says: Licker KnockedOffSurfaceStep |
| `func_00583150` | `game` 00583150 | 193 | [gamma_hunter_resume_and_turn.c](../../src/game/enemies/gamma_hunter/gamma_hunter_resume_and_turn.c) | Called by GammaHunter\_ChooseAction. Calls GammaHunter\_StartAction, test\_actor\_target\_floor\_bit\_clear, Coll\_IsBlockedOnGrid0 |
| `func_0067C850` | `game` 0067C850 | 195 | [zombie_chase_f2.c](../../src/game/enemies/zombie/zombie_chase_f2.c) | Calls Zombie\_SetMotionBlend, Actor\_AdvanceMotionTracks, Zombie\_IsDeadAndFlaggedB |
| `func_006A9040` | `game` 006A9040 | 195 | [giant_bee_f2.c](../../src/game/enemies/giant_bee/giant_bee_f2.c) | Calls GiantBee\_PlayMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_00674C50` | `game` 00674C50 | 197 | [low_detail_zombie.c](../../src/game/enemies/low_detail_zombie.c) | Calls Enemy\_UpdateTargetRelation, Enemy\_DecayKnockDown, Zombie\_ReactToHit |
| `Dog_PitchToSlope` | `game` 005DEF10 | 198 | [dog_f2.c](../../src/game/enemies/dog/dog_f2.c) | As in the other game: Pitches rot[0] to the floor's slope 60 units ahead while the dog moves |
| `func_00604870` | `game` 00612AE0 | 198 | [targeting_interest_and_waits.c](../../src/game/enemies/targeting/targeting_interest_and_waits.c) | Called by Enemy\_UpdatePlayerInterest. Calls func\_00612FE0, func\_00612E00, func\_00613180 |
| `func_005EC680` | `game` 005EC680 | 199 | [alpha_hunter_door_and_stagger.c](../../src/game/enemies/alpha_hunter/alpha_hunter_door_and_stagger.c) | Calls AlphaHunter\_ChangeMotionF2, Actor\_AdvanceMotionTracks, AlphaHunter\_ChangeAction |
| `func_0062FA30` | `game` 0062FA30 | 199 | [licker_steps_f2.c](../../src/game/enemies/licker/licker_steps_f2.c) | Called by Scissortail\_WalkRoute, Enemy\_FlyChaseA, Enemy\_FlyChaseB. Calls Grid\_ShortenSegment, heading\_to\_target\_aligned, S16\_ClampAbs |
| `func_006F04C0` | `game` 006F04C0 | 199 | [common_update.c](../../src/game/enemies/common_update/common_update.c) | Called by Enemy\_WriteRouteMsg59, Enemy\_WritePlaceActionMsg60, Enemy\_WriteTargetActionMsg87 |
| `configure_actor_motion_with_node_layout_admission_candidate` | `game` 005A3D70 | 200 | [motion_change.c](../../src/game/enemies/common/motion_change.c) | Its name says: configure actor motion with node layout admission |
| `func_0069E9E0` | `game` 0069E9E0 | 200 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Called by Caterpillar\_WaitThenAppear, Caterpillar\_WaitThenRaise, Caterpillar\_WaitBeforeNextMove. Calls Caterpillar\_IsRoomOwner, Caterpillar\_SetGoalToNearestNode, Caterpillar\_TryCloseAttack |
| `func_005DD0B0` | `game` 005DD0B0 | 204 | [dog_f2.c](../../src/game/enemies/dog/dog_f2.c) | Calls Dog\_ChangeMotion, Enemy\_ForgetTargets, Dog\_StartAction |
| `func_005E6D50` | `game` 005E6D50 | 205 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Actor\_SetTrackRestartMarks, Enemy\_TurnYawLimited, Actor\_AdvanceMotionTracks |
| `func_005FA7B0` | `game` 005FA7B0 | 211 | [licker_pounce.c](../../src/game/enemies/licker/licker_pounce.c) | Calls Licker\_SetMotionF2, Actor\_SetTrackRestartMarks, Licker\_GetFacingAngle |
| `func_00605140` | `game` 006137F0 | 211 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Called by Enemy\_ScoreTargetInView. Calls Enemy\_TableRowHasBits |
| `func_0069FB20` | `game` 0069FB20 | 212 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Called by func\_006985B0. Calls Model\_SetPartRotation |
| `func_006AF830` | `game` 006AF830 | 212 | [giant_spider.c](../../src/game/enemies/giant_spider/giant_spider.c) | Called by func\_006ACB10. Calls Enemy\_FindAttacker, Enemy\_GetPlayerAngleFromFacing, Player\_ClearFrameCounterD2C |
| `func_00580000` | `game` 00580000 | 214 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls GammaHunter\_PlayMotion, Grid\_ShortenSegment, Actor\_AdvanceMotionTracks |
| `func_0062EDA0` | `game` 0062EDA0 | 215 | [licker_steps_f2.c](../../src/game/enemies/licker/licker_steps_f2.c) | Called by func\_00629A80. Calls Grid\_ShortenSegment, Scissortail\_CheckSideWall, Licker\_BuildMatrixAndMoveB |
| `func_006B0F80` | `game` 006B0F80 | 217 | [giant_spider_f2.c](../../src/game/enemies/giant_spider/giant_spider_f2.c) | Called by func\_006ACB10. Calls Coll\_GetFloorHeight |
| `func_00683880` | `game` 00683880 | 219 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Actor\_StartFollowEffect, create\_three\_model\_works, read\_zone\_link\_endpoint |
| `func_0069B1C0` | `game` 0069B1C0 | 220 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Caterpillar\_SetMotion, Actor\_AdvanceMotionTracks, Actor\_ClearTrackRestartMarks |
| `Licker_ChangeSurfaceStep` | `game` 005F9A90 | 223 | [licker_jump_down.c](../../src/game/enemies/licker/licker_jump_down.c) | As in the other game: Action 1, step 15 (File 2: step 12) |
| `prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate` | `game` 005FEB20 | 225 | [licker_motion_and_heading_f2.c](../../src/game/enemies/licker/licker_motion_and_heading_f2.c) | Its name says: prepare actor 61c3e0 goal distance scale and pitch blended action |
| `func_005E68C0` | `game` 005E68C0 | 226 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Char\_FindPosePlace, Enemy45\_SetStep, Actor\_SetTrackRestartMarks |
| `func_005EBF50` | `game` 005EBF50 | 228 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Calls AlphaHunter\_GetTurnToTarget, AlphaHunter\_ChangeMotionF2, Actor\_AdvanceMotionTracks |
| `func_0057AA10` | `game` 0057F520 | 230 | [gamma_hunter_resume_and_turn.c](../../src/game/enemies/gamma_hunter/gamma_hunter_resume_and_turn.c) | Calls GammaHunter\_PlayMotion, Actor\_AdvanceMotionTracks, Actor\_SetTrackRestartMarks |
| `func_005DC570` | `game` 005DC570 | 233 | [dog_wait_and_glide.c](../../src/game/enemies/dog/dog_wait_and_glide.c) | Calls choose\_actor\_6055e0\_next\_action\_with\_policy\_cached\_target\_and\_turn\_interposition\_candidate, Dog\_ChangeMotion, Actor\_SetTrackRestartMarks |
| `TentacleTip_FollowAttachNode` | `game` 005BD210 | 234 | [tentacle_tip_choose_action.c](../../src/game/enemies/tentacle_tip/tentacle_tip_choose_action.c) | As in the other game: Positions and orients the tentacle tip at its claimed gTentacleAttachNodes bone or limb bone pair |
| `func_00687210` | `game` 00687210 | 234 | [zombie.c](../../src/game/enemies/zombie/zombie.c) | Called by Zombie\_FallAction, Zombie\_FallActionFromStart, func\_0067C850. Calls Zombie\_HasAltBody, Char\_FindFloor |
| `func_0057FC50` | `game` 0057FC50 | 236 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Calls Grid\_ShortenSegment, Coll\_GetFloorHeight, GammaHunter\_StartAction |
| `func_0062E6E0` | `game` 0062E6E0 | 236 | [scissortail_set_action.c](../../src/game/enemies/scissortail/scissortail_set_action.c) | Called by func\_00629A80. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `func_005FD4D0` | `game` 005FD4D0 | 238 | [licker_steps_f2.c](../../src/game/enemies/licker/licker_steps_f2.c) | Called by func\_005F8070. Calls Grid\_ShortenSegment, Licker\_BuildMatrixAndMove |
| `func_006825F0` | `game` 006825F0 | 242 | [zombie_enemy45_f2.c](../../src/game/enemies/zombie/zombie_enemy45_f2.c) | Calls Zombie\_SetMotion, Actor\_AdvanceMotionTracks, Effect\_SpawnGlint |
| `func_00659040` | `game` 0066A440 | 243 | [g_mutant_set_motion_f2.c](../../src/game/enemies/g_mutant/g_mutant_set_motion_f2.c) | Called by func\_00666FE0. Calls Model\_SetPartRotation |
| `func_0067D020` | `game` 0067D020 | 243 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls Enemy\_ForgetTargets, Zombie\_SetMotionBlend, Zombie\_SetMotion |
| `func_0067D4E0` | `game` 0067D4E0 | 244 | [zombie_steps.c](../../src/game/enemies/zombie/zombie_steps.c) | Calls Enemy\_ForgetTargets, Zombie\_SetMotionBlend, Zombie\_SetMotion |
| `func_005DB5B0` | `game` 005DB5B0 | 247 | [dog.c](../../src/game/enemies/dog/dog.c) | Calls Dog\_ChangeMotion, Actor\_SetTrackRestartMarks, Enemy\_UpdateChaseGoal |
| `func_005EFDC0` | `game` 005EFDC0 | 249 | [alpha_hunter_steps_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_steps_f2.c) | Called by func\_005EA0E0. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `func_00584340` | `game` 00584340 | 255 | [regis_licker.c](../../src/game/enemies/regis_licker/regis_licker.c) | Calls RegisLicker\_StartMotion, Actor\_SetTrackRestartMarks, Sound\_StartFromBank |
| `func_00698940` | `game` 00698940 | 258 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Enemy\_FindFirstPlayerInPlay, Caterpillar\_SetMotion |
| `GammaHunter_AlignToFloor` | `game` 00583460 | 261 | [the other game's C](../../src/game/enemies/gamma_hunter/actions.c#L93) | Pitches the gamma hunter to the floor under it while it is hurt or down (actions 3 and 4) out of the water: the floor height behind and in front gives the slope |
| `func_0069D0D0` | `game` 0069D0D0 | 265 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Caterpillar\_SetMotion, Actor\_AdvanceMotionTracks, Actor\_ClearTrackRestartMarks |
| `Zombie_SetWait` | `game` 00685AF0 | 280 | [draft](../../src/game/enemies/zombie/zombie_hit_and_wait.c#L264) | frames per game frame Sets an enemy's wait before its next move from its action and step: a fixed, random or difficulty-scaled number of frames (-1 when a downed fighter should not wait at all) |
| `func_005825D0` | `game` 005825D0 | 283 | [gamma_hunter.c](../../src/game/enemies/gamma_hunter/gamma_hunter.c) | Called by func\_0057E750. Calls Enemy\_FindAttacker, Enemy\_GetPlayerAngleFromFacing, Player\_ClearFrameCounterD2C |
| `func_0061C440` | `game` 0061C440 | 283 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `primary_three_state3_ballistic_response_away_from_bound_entity_candidate` | `game` 00580F10 | 290 | [shared_actions.c](../../src/game/enemies/gamma_hunter/shared_actions.c) | Its name says: primary three state3 ballistic response away from bound entity |
| `func_00699010` | `game` 00699010 | 290 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Caterpillar\_IsRoomOwner, Actor\_AdvanceMotionTracks, flGetHierarchySI |
| `func_0069B530` | `game` 0069B530 | 291 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Coll\_IsBlockedOnGrid0, Nav\_NextPoint, Caterpillar\_SetMotion |
| `func_005ED090` | `game` 005ED090 | 306 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Calls Enemy\_BearingFromTarget, AlphaHunter\_ChangeMotionF2, Actor\_AdvanceMotionTracks |
| `func_005FCD30` | `game` 005FCD30 | 311 | [licker.c](../../src/game/enemies/licker/licker.c) | Called by func\_005F8070. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `func_0061A2F0` | `game` 0061A2F0 | 314 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_005DBEC0` | `game` 005DBEC0 | 315 | [dog_wait_and_glide.c](../../src/game/enemies/dog/dog_wait_and_glide.c) | Calls Dog\_ChangeMotion, Sound\_StartFromBank, Actor\_AdvanceMotionTracks |
| `func_0061B760` | `game` 0061B760 | 328 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Enemy\_HasActionTwoFlag |
| `func_006CF0E0` | `game` 006CF0E0 | 335 | [thanatos_hide.c](../../src/game/enemies/thanatos/thanatos_hide.c) | Calls Enemy\_SendScenarioMessageOnce, Thanatos\_SetMotion, Actor\_ClearTrackRestartMarks |
| `select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate` | `game` 005DF250 | 358 | [dog_motion_and_actions.c](../../src/game/enemies/dog/dog_motion_and_actions.c) | Its name says: select target or fixed upper body turn and interpolation count |
| `func_005B71A0` | `game` 005B71A0 | 364 | [perch_and_landing.c](../../src/game/enemies/crow/perch_and_landing.c) | Calls Crow\_SetMotion, Actor\_SetTrackRestartMarks, flGetHierarchySI |
| `func_006F45C0` | `game` 006F45C0 | 364 | [fall_fade_wait_f2.c](../../src/game/enemies/common/fall_fade_wait_f2.c) | Calls Crow\_SetMotionCopyF2, Actor\_SetTrackRestartMarks, flGetHierarchySI |
| `func_00618BA0` | `game` 00618BA0 | 374 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `Placement_LoadEnemyList` | `game` 00695FB0 | 383 | [draft](../../src/game/enemies/placement/placement_enemy_list.c#L125) | Loads the scenario's list of enemies from the disc (e%03d.emd, or sgl\_e%03d.emd offline) and copies the enemies of this difficulty and game variant into the table of enemy sets, noting where each ... |
| `func_005B66F0` | `game` 005B66F0 | 391 | [crow_idle_and_take_off_f2.c](../../src/game/enemies/crow/crow_idle_and_take_off_f2.c) | Calls Actor\_AdvanceMotionTracks, Enemy\_PickTarget, Crow\_SetMotion |
| `func_0061E030` | `game` 0061E030 | 395 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `AlphaHunter_TryStartAttackF2` | `game` 005F1230 | 411 | [alpha_hunter_steps_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_steps_f2.c) | Its name says: AlphaHunter TryStartAttackF2 |
| `func_005E8310` | `game` 005E8310 | 415 | [zombie_f2.c](../../src/game/enemies/zombie/zombie_f2.c) | Calls read\_zone\_link\_endpoint, Char\_StartDoorOrPose, Char\_FindPosePlace |
| `func_0061F8B0` | `game` 0061F8B0 | 418 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00619C50` | `game` 00619C50 | 421 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00674FC0` | `game` 00674FC0 | 435 | [zombie_moves_and_grab_f2.c](../../src/game/enemies/zombie/zombie_moves_and_grab_f2.c) | Calls Zombie\_HasAltBody, Actor\_StartFollowEffect, Zombie\_SetMotion |
| `func_005EEB50` | `game` 005EEB50 | 441 | [alpha_hunter_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_f2.c) | Calls AlphaHunter\_ChangeMotionNoBlendF2, Char\_StartDoorOrPose, Switch\_GetStatus |
| `func_006994C0` | `game` 006994C0 | 451 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Caterpillar\_IsRoomOwner, Enemy\_IsInView, Enemy\_PickTarget |
| `func_00617530` | `game` 00617530 | 476 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0061A7E0` | `game` 0061A7E0 | 490 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0061BC80` | `game` 0061BC80 | 493 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00699BD0` | `game` 00699BD0 | 495 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Caterpillar\_TryCloseAttack, Caterpillar\_TryMoveAtTarget, Caterpillar\_FindPlayerToCatch |
| `func_0061AF90` | `game` 0061AF90 | 499 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_005FD890` | `game` 005FD890 | 510 | [licker_steps_f2.c](../../src/game/enemies/licker/licker_steps_f2.c) | Called by func\_005F8070. Calls Licker\_BuildMatrixAndMove, Grid\_ShortenSegment, Enemy\_ForgetTargets |
| `func_005EF370` | `game` 005EF370 | 512 | [alpha_hunter_steps_f2.c](../../src/game/enemies/alpha_hunter/alpha_hunter_steps_f2.c) | Calls AlphaHunter\_ChangeMotionNoBlendF2, read\_zone\_link\_endpoint, Char\_StartDoorOrPose |
| `func_0061E660` | `game` 0061E660 | 512 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00658830` | `game` 00669C30 | 515 | [g_mutant_set_motion_f2.c](../../src/game/enemies/g_mutant/g_mutant_set_motion_f2.c) | Called by func\_00666FE0 |
| `func_0069BB50` | `game` 0069BB50 | 526 | [caterpillar_wait_and_hurt_f2.c](../../src/game/enemies/caterpillar/caterpillar_wait_and_hurt_f2.c) | Calls Caterpillar\_IsRoomOwner, Enemy\_IsInView, Nav\_NeighbourToward |
| `func_0062F100` | `game` 0062F100 | 588 | [licker_steps_f2.c](../../src/game/enemies/licker/licker_steps_f2.c) | Called by func\_00629A80. Calls Licker\_BuildMatrixAndMoveB, Scissortail\_CheckSideWall, Grid\_ShortenSegment |
| `func_0069FE70` | `game` 0069FE70 | 598 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Called by func\_006985B0. Calls Char\_FindFloor, Actor\_RotateVector |
| `func_0061EE60` | `game` 0061EE60 | 660 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00619180` | `game` 00619180 | 689 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0069A390` | `game` 0069A390 | 694 | [caterpillar_f2.c](../../src/game/enemies/caterpillar/caterpillar_f2.c) | Calls Caterpillar\_WaitIfNotRoomOwner, Caterpillar\_ChooseMoveFromTable2, Actor\_AdvanceMotionTracks |
| `func_0061D4A0` | `game` 0061D4A0 | 737 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Enemy\_HasActionTwoFlag |
| `func_0061C8B0` | `game` 0061C8B0 | 762 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00696610` | `game` 00696610 | 763 | [placement_frame_f2.c](../../src/game/enemies/placement/placement_frame_f2.c) | Called by Placement\_SetUpRoomEnemies. Calls Enemy\_Alloc, Enemy\_SetUpFromSet, Enemy\_IsTypeAllowed |
| `func_00617CA0` | `game` 00617CA0 | 958 | [common_update_f2.c](../../src/game/enemies/common_update/common_update_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |

## Game: game flow

Starting a game, changing rooms, event flags, record points, the results.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `CharModel_ClearSlot` | `game` 005BFDB0 | 42 | [draft](../../src/game/game_flow/game_setup/model_loading.c#L191) | Releases the model and the motion set held in a character slot and marks the slot empty |
| `MsgSet_LoadMoves` | `game` 005C46A0 | 42 | [draft](../../src/game/game_flow/game_setup/event_message_scene_f2.c#L52) | Copies up to 15 (value, extra) entries of a character's list into the message set of the same slot and counts them |
| `func_005BEF00` | `game` 005BEF00 | 55 | [game_setup.c](../../src/game/game_flow/game_setup/game_setup.c) | Called by Scenario\_LoadAllResources. Calls CharModel\_EnsureSlot |
| `func_00543CE0` | `game` 00543CE0 | 56 | [event_flags.c](../../src/game/game_flow/flags_and_messages/event_flags.c) | Called by func\_0065CCD0. Calls start\_switch\_motion\_1d, start\_switch\_motion\_c |
| `func_005440F0` | `game` 005440F0 | 59 | [door_flags.c](../../src/game/game_flow/flags_and_messages/door_flags.c) | Called by func\_00598990 |
| `func_00579560` | `game` 00579560 | 74 | [game_setup_from_select.c](../../src/game/game_flow/game_setup/game_setup_from_select.c) | Calls Enemy\_MeasureTargetDistance, Enemy\_GetTargetAngle, Enemy\_DecayKnockDown |
| `Msg_RunSetMoves` | `game` 005C2780 | 84 | [draft](../../src/game/game_flow/messages/message_frame.c#L90) | Each frame of a message: runs the moves of the sets that are due now |
| `func_005CEB70` | `game` 005CEB70 | 92 | [game_task.c](../../src/game/game_flow/room_change/game_task.c) | Called by GameTask\_RunPhase. Calls Room\_ReloadResources, Room\_FinishLoading, GamePhase\_Enter |
| `configure_scene_actor` | `game` 005C4F30 | 98 | [draft](../../src/game/game_flow/game_setup/event_message_scene_f2.c#L92) | REWRITE \| 27 words off (97 vs 98) \| confidence high \| next: the original keeps the found index as an s8 in s4 and tests it again after the stores (dsll32/dsra32 pairs) |
| `func_00579690` | `game` 00579690 | 100 | [game_setup_from_select.c](../../src/game/game_flow/game_setup/game_setup_from_select.c) | Calls Enemy\_InitDifficultyTimer, func\_0057A730 |
| `Msg_StartDueCues` | `game` 005C3890 | 103 | [the other game's C](../../src/game/game_flow/game_setup/event_message_cues.c#L62) | Starts the next cue of the loaded messages once the message clock reaches its time: its caption lines are shown for the cue's duration |
| `func_005D1BA0` | `game` 005D1BA0 | 109 | [results_f2.c](../../src/game/game_flow/room_change/results_f2.c) | Called by func\_005D1D60, func\_005D2710, func\_005D2B60. Calls ScreenSprites\_Draw, draw\_menu\_backdrop\_and\_border |
| `func_005D2B60` | `game` 005D2B60 | 136 | [results_f2.c](../../src/game/game_flow/room_change/results_f2.c) | Called by ResultScreen\_Update. Calls ScreenSprites\_Draw, ResultScreen\_DrawCursor, ResultScreen\_DecodeLine |
| `func_005D37A0` | `game` 005D37A0 | 150 | [results_f2.c](../../src/game/game_flow/room_change/results_f2.c) | Called by func\_005D3A00. Calls ResultScreen\_Init, SaveNotice\_LoadPicture, SaveNotice\_Draw |
| `func_00543A60` | `game` 00543A60 | 158 | [event_flags.c](../../src/game/game_flow/flags_and_messages/event_flags.c) | Called by RoomSwitches\_BroadcastChanges, func\_0065CCD0, f2\_func\_006600E0. Calls Zone\_FindDoor, Effect\_StartNearMatrixTowardCamera, start\_switch\_motion\_1d |
| `func_005CEED0` | `game` 005CEED0 | 175 | [game_phase_playing.c](../../src/game/game_flow/room_change/game_phase_playing.c) | Called by GameTask\_RunPhase. Calls gameplay\_ui\_update\_dispatch, Game\_UpdateFrame, Msg\_IsUp |
| `func_005C0A40` | `game` 005C0A40 | 181 | [transition_players.c](../../src/game/game_flow/game_setup/transition_players.c) | Called by func\_005CF640. Calls Msg\_ShowNext, Msg\_ClearActors, Room\_ClearForLeaving |
| `func_005D3A00` | `game` 005D3A00 | 183 | [results_f2.c](../../src/game/game_flow/room_change/results_f2.c) | Called by GameTask\_RunPhase. Calls GamePhase\_Enter, SaveNotice\_LoadPicture, SaveNotice\_Draw |
| `func_005C2DA0` | `game` 005C2DA0 | 186 | [message_actors_f2.c](../../src/game/game_flow/messages/message_actors_f2.c) | Nothing known yet |
| `func_005C08C0` | `game` 005C50C0 | 205 | [message_load.c](../../src/game/game_flow/messages/message_load.c) | Called by Msg\_LoadEventFile |
| `func_005C1F60` | `game` 005C1F60 | 252 | [event_messages.c](../../src/game/game_flow/game_setup/event_messages.c) | Called by Msg\_PlayQueued. Calls prepare\_message\_demo\_stream\_f2, select\_demo\_streams\_for\_messages, StreamChannel0\_Resume |
| `func_005C10C0` | `game` 005C10C0 | 258 | [message_data.c](../../src/game/game_flow/messages/message_data.c) | Called by MsgPlay\_End, Msg\_PlayQueued. Calls Effect\_FreeAllInList, Msg\_ClearActors, Npcs\_ReleaseModels |
| `func_005CF640` | `game` 005CF640 | 264 | [game_phases.c](../../src/game/game_flow/room_change/game_phases.c) | Called by GameTask\_RunPhase. Calls Game\_UpdateFrame, Msg\_PlayQueued, MsgPlay\_UpdateActors |
| `func_005D2710` | `game` 005D2710 | 274 | [results_f2.c](../../src/game/game_flow/room_change/results_f2.c) | Called by ResultScreen\_Update. Calls ScreenSprites\_Draw, ResultScreen\_DrawCursor, Player\_GetVirusPercent |
| `Msg_ReserveCharacters` | `game` 005C48F0 | 308 | [draft](../../src/game/game_flow/messages/message_actors_f2.c#L174) | Draft (185 against 308 instructions): the original writes the free-character search out four times, where the two helpers here would become inline code, and reserves before configuring in one branch |
| `func_005D3D80` | `game` 005D3D80 | 329 | [game_phases_f2.c](../../src/game/game_flow/room_change/game_phases_f2.c) | Called by GameTask\_RunPhase. Calls Scenario\_SetFromBootInfo, Game\_InitSession, Scenario\_LoadData |
| `func_005BF950` | `game` 005C4160 | 336 | [event_messages.c](../../src/game/game_flow/game_setup/event_messages.c) | Called by Msg\_LoadResources. Calls Msg\_ReserveCharacters, Msg\_ReleasePlayerModels, Char\_SetFormAndCostume |
| `func_005CFFF0` | `game` 005CFFF0 | 427 | [screen_pictures.c](../../src/game/game_flow/room_change/screen_pictures.c) | Called by GameTask\_RunPhase. Calls GamePhase\_Enter, func\_005D06A0 |
| `func_005D06A0` | `game` 005D06A0 | 485 | [screen_pictures.c](../../src/game/game_flow/room_change/screen_pictures.c) | Called by func\_005CFFF0. Calls GamePhase\_Enter, ErrorPicture\_Load, ErrorPicture\_Draw |
| `func_005D1D60` | `game` 005D1D60 | 620 | [results_f2.c](../../src/game/game_flow/room_change/results_f2.c) | Called by ResultScreen\_Update. Calls ScreenSprites\_Draw, ResultScreen\_DrawPictureCursor, ResultScreen\_DrawCursor |
| `func_005D0FE0` | `game` 005D0FE0 | 705 | [results_f2.c](../../src/game/game_flow/room_change/results_f2.c) | Called by func\_005D37A0. Calls ResultScreen\_CountEntries |

## Game: items

Items in the room and in the inventory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `rebind_room_item_to_id` | `game` 00565350 | 33 | [room_items_f2.c](../../src/game/items/room_items/room_items_f2.c) | As in the other game: Points an item's thing at an item id: its update function and its bone matrices from the room's model |
| `func_0061FFC0` | `game` 0061FFC0 | 57 | [draft](../../src/game/items/items_f2.c#L90) | Handles an item pickup by the kind of the item (the half word at 0x3967D6 + 0x3C a row): kind 0x193 runs Actor\_EnterStepB6, kind 0xA0 also marks the local player, and the kinds 0x2CF4, 0x2B02 and ... |
| `func_00566280` | `game` 00566280 | 73 | [room_items.c](../../src/game/items/room_items/room_items.c) | Called by Item\_ReloadRoom. Calls Char\_GetItemRoom, ItemSlot\_New, Char\_AddItem |
| `func_00586650` | `game` 00586650 | 84 | [inventory_10_f2.c](../../src/game/items/inventory/inventory_10_f2.c) | Called by func\_0065DE20. Calls ItemSlot\_TypeInfo, ItemSlot\_SpendCount, func\_00584800 |
| `func_00567390` | `game` 00567390 | 98 | [item_can_take_f2.c](../../src/game/items/room_items/item_can_take_f2.c) | Calls test\_zone\_who\_matches, TimedText\_ShowMode0WithPriority, Item\_CanTake |
| `func_0057D270` | `game` 0057D270 | 100 | [items_f2.c](../../src/game/items/items_f2.c) | Called by func\_0054C600 |
| `func_00586DD0` | `game` 00586DD0 | 100 | [inventory_more_near_misses_f2.c](../../src/game/items/inventory/inventory_more_near_misses_f2.c) | Called by Item\_UseOnCharacter. Calls RoomItem\_CountInRoom, Char\_FindItemSlot, Item\_GetDropPoint |
| `func_005C5B60` | `game` 005C5B60 | 106 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Called by func\_005C6DD0. Calls Item\_UseOnCharacter, Char\_TouchZones, set\_item\_message |
| `func_00566E60` | `game` 00566E60 | 109 | [room_items_6_f2.c](../../src/game/items/room_items/room_items_6_f2.c) | Called by Items\_UpdateAll. Calls f2\_func\_0058AA70, func\_0058A920 |
| `func_005CA610` | `game` 005CA610 | 110 | [item_actions_f2.c](../../src/game/items/item_actions/item_actions_f2.c) | Called by Item\_CombineRoomAndHeld, Item\_PickUpFromRoom |
| `func_00567520` | `game` 00567520 | 120 | [item_can_take_f2.c](../../src/game/items/room_items/item_can_take_f2.c) | Called by func\_006900C0. Calls Npc\_FindByModel, ItemSlot\_PutAway, ItemActor\_UpdateGlint |
| `func_0057D080` | `game` 0057D080 | 122 | [items_f2.c](../../src/game/items/items_f2.c) | Called by func\_0054C600 |
| `func_0058B360` | `game` 0058B360 | 166 | [inventory_10_f2.c](../../src/game/items/inventory/inventory_10_f2.c) | Called by Item\_Combine |
| `sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate` | `game` 005C7F30 | 187 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Its name says: sequence selected resource disassociation request reply and action two five |
| `Item_CombineRoomAndHeld` | `game` 005C8BB0 | 196 | [draft](../../src/game/items/item_actions/item_actions_take_confirmed.c#L159) | Combines the room item `item` with the carried item `held`. `mode` 0 is our own character's request and 1 another player's |
| `func_005C6DD0` | `game` 005C6DD0 | 211 | [item_actions_4.c](../../src/game/items/item_actions/item_actions_4.c) | Called by func\_005C8220. Calls ItemSlot\_TestFlags, Char\_ItemActionBlocked, Char\_GetLinked |
| `swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate` | `game` 005C9280 | 249 | [item_actions_give_and_take.c](../../src/game/items/item_actions/item_actions_give_and_take.c) | Its name says: swap owned resource contents with peer claims and authority reporting |
| `func_005C8600` | `game` 005C8600 | 253 | [item_actions.c](../../src/game/items/item_actions/item_actions.c) | Called by func\_00641F50, func\_006441B0. Calls ItemPosition\_Record, Npc\_FindByModel, Item\_TakeConfirmed |
| `test_actor_inventory_resource_predicate_by_selector_candidate` | `game` 00589C10 | 320 | [inventory_flagged_item_positions.c](../../src/game/items/inventory/inventory_flagged_item_positions.c) | Its name says: test actor inventory resource predicate by selector |
| `consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate` | `game` 005C9CE0 | 323 | [item_actions_f2.c](../../src/game/items/item_actions/item_actions_f2.c) | Its name says: consume actor content one nine eight with parameterized instance paths |
| `func_005C79B0` | `game` 005C79B0 | 329 | [item_actions_pre_use.c](../../src/game/items/item_actions/item_actions_pre_use.c) | Calls Item\_GetCombineKind, Char\_SaveStart, Char\_SendUpdate |
| `func_005C9740` | `game` 005C9740 | 359 | [item_actions_f2.c](../../src/game/items/item_actions/item_actions_f2.c) | Called by Char\_StepUseItem, func\_0065DE20. Calls Char\_TakeOutItem, Char\_GetHeldWeaponKind, Char\_TidyItems |
| `func_005C72C0` | `game` 005C72C0 | 444 | [item_actions_pre_use.c](../../src/game/items/item_actions/item_actions_pre_use.c) | Called by Char\_StartCombineItems, func\_005C79B0. Calls ItemSlot\_GetInfo, ItemSlot\_TestFlags, Char\_ItemActionBlocked |

## Game: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Room_SettleAllActors` | `game` 005A9D20 | 18 | [item_follow_bone_basis.c](../../src/game/not_sorted_yet/item_follow_bone_basis.c) | Its name says: Room SettleAllActors |
| `func_00553F40` | `game` 00553F40 | 39 | [item_and_owner_effects.c](../../src/game/not_sorted_yet/item_and_owner_effects.c) | Called by Shot\_Update. Calls Effect\_LinkTurnedToActor, Shot\_HideAndFree |
| `func_00712C60` | `game` 00712C60 | 41 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Calls Job\_Clear, func\_005521C0 |
| `func_0070AC80` | `game` 0070AC80 | 48 | [enter_steps_and_enemy_frames_f2.c](../../src/game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c) | Called by func\_0070A2C0 |
| `func_00714B80` | `game` 00714B80 | 48 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Calls EvFlag\_PutAsOurs, func\_00715040 |
| `func_00714230` | `game` 00714230 | 55 | [collapse_and_room_sound_steps_f2.c](../../src/game/not_sorted_yet/collapse_and_room_sound_steps_f2.c) | Calls Actor\_QueueReaction |
| `func_0058FD90` | `game` 0058FD90 | 56 | [enter_steps_and_enemy_frames_f2.c](../../src/game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c) | Calls Claim\_RequestOrRelease, Actor\_QueueReaction |
| `func_00590440` | `game` 00590440 | 56 | [enemy_frames_and_small_tasks_f2.c](../../src/game/not_sorted_yet/enemy_frames_and_small_tasks_f2.c) | Calls Job\_WaitIfPlayerBusy, Actor\_QueueReaction, show\_obtained\_file |
| `func_006B3710` | `game` 006B3710 | 56 | [char_motion_and_held_item_f2.c](../../src/game/not_sorted_yet/char_motion_and_held_item_f2.c) | Called by func\_006B3030. Calls Coll\_IsBlockedOnGrid0 |
| `func_00713FD0` | `game` 00713FD0 | 56 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Called by render\_registered\_timer\_digits\_or\_pulsing\_status\_glyph\_candidate, func\_00713EE0. Calls Enemy\_IsInListedTypes |
| `func_005B3D10` | `game` 005B3D10 | 57 | [effect_starters_and_model_slot_raise_f2.c](../../src/game/not_sorted_yet/effect_starters_and_model_slot_raise_f2.c) | Called by MotEvent\_Effect. Calls Effect\_AllocForId |
| `func_005AF1F0` | `game` 005AF1F0 | 58 | [floor_effects_and_bone_points.c](../../src/game/not_sorted_yet/floor_effects_and_bone_points.c) | Called by dispatch\_actor\_contact\_effect\_type\_to\_bounded\_emission\_helpers\_candidate. Calls Effect\_AllocForId, Effect\_SelectVariant, Effect\_FindDefinition |
| `func_00713EE0` | `game` 00713EE0 | 59 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Calls Job\_Clear, PlayerFlag\_Put, func\_00713FD0 |
| `func_005511F0` | `game` 005511F0 | 62 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Called by Enemy\_StepOrDieByHealth. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ResetKindBAndEDelays |
| `func_005B0270` | `game` 005B0270 | 63 | [actor_bursts_and_glints.c](../../src/game/not_sorted_yet/actor_bursts_and_glints.c) | Called by func\_00561D90. Calls Effect\_Spawn |
| `func_00545300` | `game` 00545300 | 66 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by func\_00545060 |
| `func_005BD6C0` | `game` 005BD6C0 | 68 | [enter_steps_and_enemy_frames_f2.c](../../src/game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c) | Called by MotEvent\_Effect. Calls Effect\_AllocForId, Effect\_SelectVariant, Effect\_FindDefinition |
| `func_00712B50` | `game` 00712B50 | 68 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Calls Zone\_Contains |
| `func_0070B920` | `game` 0070B920 | 73 | [effect_starters_and_model_slot_raise_f2.c](../../src/game/not_sorted_yet/effect_starters_and_model_slot_raise_f2.c) | Calls Enemy\_UpdatePlayerInterest, Enemy\_PickTarget |
| `Motion_IsLayoutCompatible` | `game` 005A3B10 | 74 | [char_motion_and_held_item_f2.c](../../src/game/not_sorted_yet/char_motion_and_held_item_f2.c) | Its name says: Motion IsLayoutCompatible |
| `func_0070A140` | `game` 0070A140 | 75 | [fall_stand_and_motion_steps_f2.c](../../src/game/not_sorted_yet/fall_stand_and_motion_steps_f2.c) | Nothing known yet |
| `func_00590010` | `game` 00590010 | 76 | [enter_steps_and_enemy_frames_f2.c](../../src/game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c) | Called by func\_00590380. Calls Actor\_QueueReaction, Job\_IsOtherPlayerBusy, TimedText\_ShowMode0WithPriority |
| `Npc_WayStand` | `game` 005929D0 | 78 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1367) | Way 0 (standing about): after two frames, a character not busy with something (actions 3-5, 7) goes back to standing |
| `func_005BCAF0` | `game` 005BCAF0 | 79 | [motion_set9_and_room_records_f2.c](../../src/game/not_sorted_yet/motion_set9_and_room_records_f2.c) | Called by TentacleTip\_Update |
| `func_005A4AB0` | `game` 005A4AB0 | 80 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | Called by Char\_StartMotion. Calls or\_primary\_motion\_track\_flags\_82, Char\_StartMotionRef |
| `func_005A8F20` | `game` 005A8F20 | 83 | [room_counters_and_script_flags.c](../../src/game/not_sorted_yet/room_counters_and_script_flags.c) | Calls Light\_FreeSlot, Task\_Free, func\_0068E550 |
| `func_00712A00` | `game` 00712A00 | 83 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Calls Job\_Clear, func\_005521C0 |
| `func_005A7B90` | `game` 005A7B90 | 85 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Called by func\_00651A50. Calls Actor\_RunMotionEvents, Actor\_AdvanceTrackAndEvaluate, Actor\_BlendTracks |
| `TentacleTip_HandleHit` | `game` 005BC990 | 85 | [motion_set9_and_room_records_f2.c](../../src/game/not_sorted_yet/motion_set9_and_room_records_f2.c) | As in the other game: Answers a hit: takes the damage it was dealt and, when that kills the tip, marks its enemy set as dead, starts the step of action 4 that suits how it was hit and what it was ... |
| `func_005521C0` | `game` 005521C0 | 87 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Called by RoomItem\_BurnOut, EffectJob\_SpawnDelayedEffectsAtList, EffectJob\_SpawnEffectsAtList. Calls Shot\_Alloc, Sound\_StartFromBank |
| `select_hit_response_motion` | `game` 005A6EE0 | 89 | [draft](../../src/game/not_sorted_yet/prompt_jobs_and_helpers.c#L841) | 8 words: the original builds the two row addresses in other registers (a0/v1 swapped) and starts the loop counter with `andi s5,zero,0xFF` |
| `Eff_SpawnAtItemSlotOffset` | `game` 005B17A0 | 89 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | As in the other game: Spawns effect resId at room item slot's table offset rotated into world space |
| `func_005AA550` | `game` 005AA550 | 90 | [actor_bursts_and_glints.c](../../src/game/not_sorted_yet/actor_bursts_and_glints.c) | Calls RoomLight\_SetCurrent, Task\_Free |
| `Effect_InitSpinningParticle` | `game` 00563450 | 91 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | As in the other game: Sets up a spinning particle: random spin speeds, a delay of 5, and a random drift direction and push |
| `func_005A33A0` | `game` 005A33A0 | 92 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Called by func\_0059D250. Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `Shot_CreateSilent` | `game` 00552030 | 93 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | As in the other game: The same as Shot\_Create but it plays no sound for the new shot |
| `func_0070B4E0` | `game` 0070B4E0 | 93 | [effect_starters_and_model_slot_raise_f2.c](../../src/game/not_sorted_yet/effect_starters_and_model_slot_raise_f2.c) | Calls Enemy\_UpdateTargetRelation, Enemy\_SendChangedMessage, Char\_RotatedDisplacement |
| `func_006F1DD0` | `game` 006F1DD0 | 95 | [enter_steps_and_enemy_frames_f2.c](../../src/game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c) | Called by func\_006F0950. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `func_005AFE00` | `game` 005AFE00 | 98 | [actor_bursts_and_glints.c](../../src/game/not_sorted_yet/actor_bursts_and_glints.c) | Called by Zone\_RunPeriodicEffect. Calls Effect\_Spawn, Effect\_SetTint |
| `func_006B3580` | `game` 006B3580 | 98 | [char_motion_and_held_item_f2.c](../../src/game/not_sorted_yet/char_motion_and_held_item_f2.c) | Called by Enemy\_WaitForTarget. Calls Enemy\_IsRunByThisMachine, Coll\_IsBlockedOnGrid0 |
| `func_00550EC0` | `game` 00550EC0 | 99 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Calls EvFlag\_PutAsOurs |
| `Shot_Create` | `game` 00551EA0 | 100 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | As in the other game: Creates a shot for a character in the current room: it flies from the given matrix, position and angles for 180 frames |
| `func_00709660` | `game` 00709660 | 101 | [collapse_and_room_sound_steps_f2.c](../../src/game/not_sorted_yet/collapse_and_room_sound_steps_f2.c) | Calls func\_00709C60 |
| `func_0057B590` | `game` 0057B590 | 104 | [enemy_messages_knockback_and_motions.c](../../src/game/not_sorted_yet/enemy_messages_knockback_and_motions.c) | Called by func\_005DA620. Calls Enemy\_PickRoutePoint, encode\_float\_xyz, Enemy\_PublishNetMessage |
| `func_005B5760` | `game` 005B5760 | 104 | [enemy_frames_and_small_tasks_f2.c](../../src/game/not_sorted_yet/enemy_frames_and_small_tasks_f2.c) | Calls Enemy\_UpdateTargetRelation, Enemy\_DecayKnockDown, Crow\_StartStepTimersF2 |
| `func_0070A9D0` | `game` 0070A9D0 | 104 | [enemy_frames_and_small_tasks_f2.c](../../src/game/not_sorted_yet/enemy_frames_and_small_tasks_f2.c) | Calls start\_motion\_on\_all\_tracks\_set\_two, Enemy\_GetScale |
| `func_00714C40` | `game` 00714C40 | 104 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Calls Char\_StartDowned, Job\_Clear, EvFlag\_PutAsOurs |
| `CodeInput_EditDigits` | `game` 006DFD40 | 109 | [draft](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c#L1340) | Lets the player edit a four-digit code: up and down change the digit under the cursor (0 up to a limit, wrapping), left and right move the cursor, confirm moves on and cancel goes back to a step; ... |
| `func_006FA6E0` | `game` 006FA6E0 | 109 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Called by func\_006FA250, func\_006FCCF0. Calls CodeMenu\_UpdateDisplay, Prompt\_ShowMessage, Prompt\_DrawLines |
| `func_0057E750` | `game` 0057E750 | 110 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Calls Enemy\_MeasureTargetDistance, Enemy\_GetTargetAngle, Enemy\_DecayKnockDown |
| `func_00555740` | `game` 00555740 | 112 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, Char\_SaveStart, Char\_StepReadyWeapon |
| `func_005A7CF0` | `game` 005A7CF0 | 113 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Called by func\_00651A50. Calls Char\_GetMotionRef, func\_005A5000 |
| `Enemy_DripBlood` | `game` 005B0370 | 113 | [actor_bursts_and_glints.c](../../src/game/not_sorted_yet/actor_bursts_and_glints.c) | As in the other game: Counts down a signed byte timer on enemy o and spawns blood-drip effect 0x69 on one of its bones when negative |
| `func_005AAB90` | `game` 005AAB90 | 114 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Calls Task\_Free |
| `func_00544E90` | `game` 00544E90 | 116 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by func\_00545060, func\_005AF2E0. Calls Effect\_AllocForId, Effect\_SelectVariant, Effect\_FindDefinition |
| `func_00714DE0` | `game` 00714DE0 | 117 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, Job\_Clear |
| `func_0054C600` | `game` 0054C600 | 118 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Called by func\_0054A040, func\_0054A860, func\_0054ADF0. Calls Coll\_GetPairKind, Weapon\_RollBonus, Attack\_CalcEnemyDamage |
| `func_00561750` | `game` 00561750 | 124 | [character_steps_and_update_lists.c](../../src/game/not_sorted_yet/character_steps_and_update_lists.c) | Calls Effect\_Free |
| `Task_FlickerThenFadeLight` | `game` 005A90C0 | 124 | [enemy_frames_and_small_tasks_f2.c](../../src/game/not_sorted_yet/enemy_frames_and_small_tasks_f2.c) | As in the other game: The task of a flickering light (the one func\_005A7D30 and func\_005A7D70 pass on to): for 44 frames (22 at half rate) its red and green swing with a sine of the phase around ... |
| `func_005AB190` | `game` 005AB190 | 124 | [effect_drops_and_sound_tasks_f2.c](../../src/game/not_sorted_yet/effect_drops_and_sound_tasks_f2.c) | Calls Effect\_FindByKind, Task\_Free |
| `func_005E4B60` | `game` 005E4B60 | 124 | [enter_steps_and_enemy_frames_f2.c](../../src/game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c) | Calls Enemy\_UpdateTargetRelation, Enemy\_DecayKnockDown, Enemy45\_SetStepTimers |
| `func_00551360` | `game` 00551360 | 127 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Called by Enemy\_TickWaitAsRoomOwner, func\_005511F0. Calls Char\_IsOutOfGame |
| `func_00551560` | `game` 00551560 | 128 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Called by Enemy\_StepOrDieByHealth, Enemy\_TickWaitAsRoomOwner. Calls Coll\_GetFloorHeight, Shot\_Create |
| `func_005A92B0` | `game` 005A92B0 | 129 | [enemy_frames_and_small_tasks_f2.c](../../src/game/not_sorted_yet/enemy_frames_and_small_tasks_f2.c) | Calls Light\_FreeSlot, Task\_Free |
| `func_005B3430` | `game` 005B3430 | 129 | [actor_linked_effects_f2.c](../../src/game/not_sorted_yet/actor_linked_effects_f2.c) | Called by func\_005B2C80. Calls Effect\_AllocForId |
| `func_006E6F20` | `game` 006E6F20 | 132 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Calls EvFlag\_PutAsOurs, Effect\_SpawnWithCounter, Job\_Clear |
| `func_005A7530` | `game` 005A7530 | 133 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Called by Char\_StepAim, Char\_StepFire, Char\_StepAimMotion. Calls Actor\_RunMotionEvents, Actor\_AdvanceTrackAndEvaluate, Actor\_BlendTracks |
| `func_005AF2E0` | `game` 005AF2E0 | 138 | [floor_effects_and_bone_points.c](../../src/game/not_sorted_yet/floor_effects_and_bone_points.c) | Called by func\_00631EE0, func\_006B3030. Calls Effect\_SpawnStandard, Effect\_SetTint, func\_00544E90 |
| `func_005B29C0` | `game` 005B29C0 | 139 | [effect_drops_and_sound_tasks_f2.c](../../src/game/not_sorted_yet/effect_drops_and_sound_tasks_f2.c) | Called by Crow\_LandWhenOnFloor, Actor\_CheckSpecialFloor, func\_0055B680. Calls Effect\_Spawn, Coll\_GetFloorHeight, Effect\_SpawnSurfaceEffect |
| `func_00548800` | `game` 00548800 | 140 | [enemy_frames_and_small_tasks_f2.c](../../src/game/not_sorted_yet/enemy_frames_and_small_tasks_f2.c) | Calls start\_motion\_on\_all\_tracks\_set\_two, Actor\_SetTrackRestartMarks, func\_00548D70 |
| `func_0054B2B0` | `game` 0054B2B0 | 142 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Called by func\_0054A040, func\_0054A860, func\_0054ADF0 |
| `func_0059D250` | `game` 0059D250 | 142 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Calls ItemSlot\_PutAway, Char\_DropHeldItems, Char\_StepTerminalMotion |
| `Zone_SetFlagOnEntry` | `game` 0059A1E0 | 145 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L640) | A zone of kind 3 that a character steps into: sets an event flag or a player flag that the zone names, and optionally shows a message, for the characters it is meant for |
| `func_006DF670` | `game` 006DF670 | 145 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Calls Camera\_ForceRoomCamera, PlayerFlag\_Put, Actor\_QueueReaction |
| `tick_FB7_three_explicit_yaw_alignment_and_control_request_completion_candidate` | `game` 005930B0 | 146 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Its name says: tick FB7 three explicit yaw alignment and control request completion |
| `func_00598D10` | `game` 00598D10 | 147 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Called by func\_005AE690 |
| `func_00548B10` | `game` 00548B10 | 149 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Calls Enemy\_UpdatePlayerInterest, Actor\_PlayOrContinueMotion, Sound\_StartFromBank |
| `func_005A8590` | `game` 005A9AC0 | 152 | [item_follow_bone_basis.c](../../src/game/not_sorted_yet/item_follow_bone_basis.c) | Calls ItemActor\_New, Effect\_LinkRandomPairToActor |
| `func_005AAE20` | `game` 005AAE20 | 155 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Called by Task\_StartRoomSoundA, Task\_StartRoomSoundB, start\_room\_scenario\_sound. Calls Task\_Alloc |
| `func_00712790` | `game` 00712790 | 155 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Calls Prompt\_StartChoice, Prompt\_ShowMessageAndConfirm, Prompt\_StepChoice |
| `func_005A8A90` | `game` 005A8A90 | 156 | [room_switches_and_routes.c](../../src/game/not_sorted_yet/room_switches_and_routes.c) | Called by Room\_UpdateDoorsAndSwitches. Calls Door\_ReleaseForPlayer, Switch\_RunAnimation, restart\_switch\_curve\_from\_selector |
| `func_005AE690` | `game` 005AE690 | 158 | [character_contacts_update.c](../../src/game/not_sorted_yet/character_contacts_update.c) | Called by Zone\_Trigger. Calls Zone\_ItemAllows, func\_00598D10 |
| `func_0057E910` | `game` 0057E910 | 161 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Calls GammaHunter\_SetStepTimers, GammaHunter\_RestartMotion, Actor\_StartFollowEffect |
| `spawn_table_selected_actor_effect_and_position_notification_candidate` | `game` 005AFA00 | 167 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: spawn table selected actor effect and position notification |
| `func_00545060` | `game` 00545060 | 168 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Calls Effect\_ReleaseParts, Effect\_Free, Effect\_SamplePartPose |
| `Shot_FlyStraightThenReplace` | `game` 00553A30 | 170 | [pose_works_rise_and_fall.c](../../src/game/not_sorted_yet/pose_works_rise_and_fall.c) | Its name says: Shot FlyStraightThenReplace |
| `func_005B36D0` | `game` 005B36D0 | 170 | [actor_linked_effects_f2.c](../../src/game/not_sorted_yet/actor_linked_effects_f2.c) | Called by func\_0070A2C0, func\_0070CD70. Calls Effect\_Spawn |
| `func_0070B660` | `game` 0070B660 | 175 | [effect_starters_and_model_slot_raise_f2.c](../../src/game/not_sorted_yet/effect_starters_and_model_slot_raise_f2.c) | Calls EvFlag\_PutAsOurs, Enemy\_FindLinkedKinds, func\_0070FAC0 |
| `func_005AB380` | `game` 005AB380 | 177 | [effect_drops_and_sound_tasks_f2.c](../../src/game/not_sorted_yet/effect_drops_and_sound_tasks_f2.c) | Calls Effect\_FindByKind, Task\_Free |
| `func_005E4D50` | `game` 005E4D50 | 178 | [enter_steps_and_enemy_frames_f2.c](../../src/game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c) | Calls Zombie\_ResetHeadLook, Enemy45\_SetStepTimers, func\_005EA0B0 |
| `func_00548520` | `game` 00547EE0 | 179 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by Pose\_LaunchArc, tick\_upward\_falling\_pose\_work, Shot\_StepDropBelowFloor. Calls Coll\_GetFloorHeight, Effect\_SpawnStandard, Effect\_InitScaledAndTinted |
| `func_005B1210` | `game` 005B1210 | 180 | [camera_view_and_small_jobs.c](../../src/game/not_sorted_yet/camera_view_and_small_jobs.c) | Called by Task\_StartTableEffect, func\_005B14E0, func\_006E4290. Calls Effect\_Spawn, Coll\_GetFloorHeight |
| `spawn_actor_effect_c6_with_random_mode_count_candidate` | `game` 005AFF90 | 181 | [actor_bursts_and_glints.c](../../src/game/not_sorted_yet/actor_bursts_and_glints.c) | Its name says: spawn actor effect c6 with random mode count |
| `func_0058FA30` | `game` 0058FA30 | 182 | [enemy_frames_and_small_tasks_f2.c](../../src/game/not_sorted_yet/enemy_frames_and_small_tasks_f2.c) | Calls Job\_WaitIfPlayerBusy, Camera\_ForceRoomCamera, Actor\_QueueReaction |
| `func_0058E6A0` | `game` 0058E6A0 | 190 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Calls Claim\_RequestOrRelease, Actor\_QueueReaction, classify\_timed\_claim\_slot\_against\_local |
| `func_005B5900` | `game` 005B5900 | 192 | [enemy_frames_and_small_tasks_f2.c](../../src/game/not_sorted_yet/enemy_frames_and_small_tasks_f2.c) | Calls Char\_FindFloor, Coll\_GetFloorHeight, Crow\_SetMotion |
| `func_005A36D0` | `game` 005A36D0 | 193 | [collapse_and_room_sound_steps_f2.c](../../src/game/not_sorted_yet/collapse_and_room_sound_steps_f2.c) | Called by func\_005A39E0 |
| `Effect_UpdateModelWork` | `game` 005546E0 | 194 | [actor_model_works_and_particles.c](../../src/game/not_sorted_yet/actor_model_works_and_particles.c) | As in the other game: Steps one of the three model works create\_three\_model\_works makes |
| `func_005B0DC0` | `game` 005B0DC0 | 195 | [effect_drops_and_sound_tasks_f2.c](../../src/game/not_sorted_yet/effect_drops_and_sound_tasks_f2.c) | Called by func\_005B2C80, func\_006FBAE0. Calls Effect\_AllocForId, Effect\_SelectVariant |
| `func_005B06E0` | `game` 005B06E0 | 196 | [effect_drops_and_sound_tasks_f2.c](../../src/game/not_sorted_yet/effect_drops_and_sound_tasks_f2.c) | Called by dispatch\_actor\_contact\_effect\_type\_to\_bounded\_emission\_helpers\_candidate. Calls Effect\_SpawnStandard, Effect\_SetTint, Coll\_GetFloorHeight |
| `func_00556050` | `game` 00556050 | 198 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, Char\_SendUpdate, EvFlag\_PutAsOurs |
| `func_006FDE40` | `game` 006FDE40 | 202 | [collapse_and_room_sound_steps_f2.c](../../src/game/not_sorted_yet/collapse_and_room_sound_steps_f2.c) | Called by func\_00703AB0. Calls Enemy\_GetPlayerDistance, Enemy\_UpdatePlayerInterest, Enemy\_SpawnEffect80OnBody |
| `RoomCamera_UpdateOverride` | `game` 00594BD0 | 204 | [draft](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c#L761) | Once a frame, runs the room camera's special views: following a character who uses an item (kind 1) or goes through a door (kind 2), a timed forced camera (kinds 3 and 4) and a camera task with four ... |
| `Char_GetStrideFrame` | `game` 005A7EC0 | 204 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1630) | The frame a switch to motion (0x2003, 0x2005, 0x2010, 0x2013) starts on, keeping the stride's phase from the current one; else Char\_MapFrameToMotion's |
| `func_00547680` | `game` 00547040 | 207 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Calls Effect\_StepKeyedChannel |
| `func_00547AA0` | `game` 00547460 | 208 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Called by Effect\_StartWithNoMotion. Calls Effect\_SampleTrackPose, Eff\_SamplePieceChannels, Effect\_StartSplashOnFloorHit |
| `Enemy_RunKnockbacks` | `game` 0057C370 | 212 | [draft](../../src/game/not_sorted_yet/enemy_messages_knockback_and_motions.c#L245) | Runs an enemy's two knockbacks (a push that fades out), with their strengths in defs |
| `func_006328D0` | `game` 006328D0 | 216 | [character_common_work.c](../../src/game/not_sorted_yet/character_common_work.c) | Called by Char\_UpdateHeadLook, Player\_SetStickButtons |
| `func_005AB730` | `game` 005AB730 | 220 | [effect_drops_and_sound_tasks_f2.c](../../src/game/not_sorted_yet/effect_drops_and_sound_tasks_f2.c) | Calls Effect\_FindByKind, Task\_Free |
| `func_00598990` | `game` 00598990 | 221 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Calls set\_missing\_session\_flag, func\_005440F0 |
| `spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate` | `game` 005AF680 | 221 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Its name says: spawn contact style effect group with special resources and mutable position |
| `CollisionProxy_LoadRoomRecords` | `game` 005975C0 | 224 | [draft](../../src/game/not_sorted_yet/collision_proxies_f2.c#L67) | Builds one collision proxy for each record in the room's proxy list |
| `func_00714800` | `game` 00714800 | 224 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Calls Actor\_QueueReaction, Prompt\_ShowMessage, PlayerFlag\_Put |
| `collision_proxy_consume_query_or_destroy_inventory_content_and_publish_flag_candidate` | `game` 0059A430 | 226 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Its name says: collision proxy consume query or destroy inventory content and publish flag |
| `Char_WalkToSpotThenSlideWithMotion` | `game` 0054DBF0 | 228 | [effect_starters_and_model_slot_raise_f2.c](../../src/game/not_sorted_yet/effect_starters_and_model_slot_raise_f2.c) | Its name says: Char WalkToSpotThenSlideWithMotion |
| `func_005489B0` | `game` 00548370 | 229 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Called by Effect\_WaitThenShow. Calls Coll\_GetFloorHeight, play\_bank\_12\_sound\_when\_tagged, Effect\_Spawn |
| `solve_two_link_model_constraint` | `game` 005A5A20 | 239 | [draft](../../src/game/not_sorted_yet/model_bones_and_leg_chains.c#L143) | The chain's first bone: aims the two bones at the target (0xAC), bending at the middle by the cosine rule, or straight when it is out of reach; the up vector by mode (0 none, 1 in the parent's frame, ... |
| `spawn_table_counted_directional_type19_effect_burst_candidate` | `game` 005B09F0 | 241 | [effect_drops_and_sound_tasks_f2.c](../../src/game/not_sorted_yet/effect_drops_and_sound_tasks_f2.c) | Its name says: spawn table counted directional type19 effect burst |
| `create_type84_proxy` | `game` 0059C120 | 243 | [draft](../../src/game/not_sorted_yet/trigger_zones.c#L347) | For a door zone (kind 0), makes a zone of kind 0x84: the same box in the door model's frame, with its two corners nearest the model's plane pushed half its depth out and the other two four depths in |
| `func_0059A800` | `game` 0059A800 | 250 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Calls Map\_IsLevelShown, Map\_ShowLevel, install\_job |
| `Char_StartMotion` | `game` 005A4BF0 | 255 | [the other game's C](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c#L1395) | Starts motion id on a character from the start frame a, blending over b frames; some weapon, condition and character cases start a different motion first |
| `func_005B1910` | `game` 005B1910 | 259 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Called by ItemActor\_New, Item\_StartDelayedUpdate, ItemActor\_Create. Calls Effect\_Spawn |
| `func_006DF8C0` | `game` 006DF8C0 | 261 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Calls PlayerFlag\_Put, Actor\_QueueReaction, Camera\_ForceRoomCamera |
| `Zone_Trigger` | `game` 005AE270 | 264 | [draft](../../src/game/not_sorted_yet/collision_and_npc_movement.c#L1806) | Sets off the trigger zone that a character or enemy of the given kind steps into at a position (the first by its order number, within 200 units below to its bottom); r is the reach for the round zones |
| `dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate` | `game` 005AECD0 | 265 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Its name says: dispatch actor contact effect type to bounded emission helpers |
| `func_00690E30` | `game` 00690E30 | 266 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Called by Actor\_StartDoorModelProgram. Calls Room\_FindModelIndex, bind\_model\_slot\_to\_pose |
| `func_006FA250` | `game` 006FA250 | 266 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Calls Actor\_QueueReaction, Camera\_ForceRoomCamera, Prompt\_StartChoice |
| `query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate` | `game` 0054C1C0 | 271 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Its name says: query grid a radius contact with fixed two by two neighborhood |
| `func_005A7750` | `game` 005A7750 | 271 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Called by func\_00651A50. Calls Char\_GetMotionRef, Char\_GetMotionSet, initialize\_actor\_animation\_channel\_in\_selected\_node\_bank\_candidate |
| `func_005510C0` | `game` 00550110 | 272 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Called by Char\_FindPosePlace |
| `func_006DF220` | `game` 006DF220 | 275 | [not_sorted_yet.c](../../src/game/not_sorted_yet/not_sorted_yet.c) | Calls Camera\_ForceRoomCamera, Prompt\_StartChoice, Prompt\_ShowMessageAndConfirm |
| `func_005508A0` | `game` 0054F8F0 | 276 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Called by Char\_StartDoorOrPose, Switch\_PlaceById. Calls Actor\_QueueReaction |
| `func_005B22E0` | `game` 005B22E0 | 277 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | Called by dispatch\_actor\_contact\_effect\_type\_to\_bounded\_emission\_helpers\_candidate, emit\_actor\_contact\_effect\_from\_random\_model\_node\_and\_related\_actor\_candidate. Calls Effect\_Spawn, ... |
| `construct_two_link_constraint_frames` | `game` 005A5DE0 | 279 | [draft](../../src/game/not_sorted_yet/model_bones_and_leg_chains.c#L252) | (angle goes in f12 wherever it is listed; listed third, callers load it first, as the original does) |
| `func_0058E240` | `game` 0058E240 | 280 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Calls Actor\_QueueReaction, Claim\_RequestOrRelease, classify\_timed\_claim\_slot\_against\_local |
| `Zone_StartReactionOnTouch` | `game` 0059ABF0 | 294 | [draft](../../src/game/not_sorted_yet/hit_sweep_drafts_f2.c#L407) | Decides how a character that touches a room object's zone (kinds 2, 4, 5 and 6) reacts: a player on an object of kind 4 or 5 takes a ladder or door route with its action; any character in front of ... |
| `func_005534E0` | `game` 00552F50 | 299 | [pose_works_rise_and_fall.c](../../src/game/not_sorted_yet/pose_works_rise_and_fall.c) | Called by Shot\_Update. Calls Sound\_StartFromBank, Actor\_AddRotatedVelocity, Coll\_GetFloorHeight |
| `func_0054ADF0` | `game` 0054ADF0 | 301 | [collision_and_npc_movement.c](../../src/game/not_sorted_yet/collision_and_npc_movement.c) | Called by func\_005AD9E0. Calls Coll\_IsBlockedOnGrid0, resolve\_directed\_angular\_volume\_contact\_point\_candidate, Hit\_RollReactionFlag |
| `func_006B3030` | `game` 006B3030 | 305 | [enter_steps_and_enemy_frames_f2.c](../../src/game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c) | Calls Char\_IsAvailableToEnemy, Vec\_RotateByAngles, Effect\_StartThreeGroundEffects |
| `func_005A7050` | `game` 005A7050 | 311 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Called by Char\_StepAim, Char\_StepFire, Char\_StepAimMotion. Calls Char\_StartMotion, Char\_GetMotionSet, initialize\_actor\_animation\_channel\_in\_selected\_node\_bank\_candidate |
| `update_child_resource65_delay_follow_and_detach_work_candidate` | `game` 0054EBE0 | 312 | [bone_follow_effects_f2.c](../../src/game/not_sorted_yet/bone_follow_effects_f2.c) | Its name says: update child resource65 delay follow and detach work |
| `func_0054A860` | `game` 0054A860 | 314 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Called by Contact\_SweepTrackedPoint. Calls Math\_PointTowardIfInReach, find\_segment\_sphere\_boundary\_point\_with\_additional\_admission\_margin\_candidate, Hit\_RollReactionFlag |
| `func_00553460` | `game` 00553460 | 314 | [item_and_owner_effects.c](../../src/game/not_sorted_yet/item_and_owner_effects.c) | Called by Shot\_Update. Calls Coll\_GetFloorHeight, create\_shot, Light\_SpawnFollowFlash |
| `func_005AD9E0` | `game` 005AD9E0 | 315 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Called by Attacks\_UpdateInProgress. Calls Grid\_ShortenSegment, Grid\_FirstTriangleHit, Eff\_SpawnPlayerHitByFloor |
| `select_resource_use_action_from_quantity_class_template_and_character_flags` | `game` 00557160 | 326 | [weapon_load_and_gun_elevation.c](../../src/game/not_sorted_yet/weapon_load_and_gun_elevation.c) | Its name says: select resource use action from quantity class template and character flags |
| `func_005A5000` | `game` 005A5000 | 326 | [motions_shots_and_room_part_tasks.c](../../src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c) | Called by Char\_StartMotion, Char\_StartMotionRef, Char\_BlendTwoMotions. Calls Char\_UnpackMotionRef, Char\_OrMotionTrackEvents, Char\_GetMotionSet |
| `func_005A8320` | `game` 005A8320 | 326 | [char_motion_and_held_item_f2.c](../../src/game/not_sorted_yet/char_motion_and_held_item_f2.c) | Called by func\_00651A50. Calls Char\_GetMotionLoopFrame, Char\_GetMotionRef, Actor\_SetTrackRestartMarks |
| `func_0054E290` | `game` 0054E290 | 355 | [effect_starters_and_model_slot_raise_f2.c](../../src/game/not_sorted_yet/effect_starters_and_model_slot_raise_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `Char_StepReadyWeapon` | `game` 005551A0 | 359 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Its name says: Char StepReadyWeapon |
| `func_005AD410` | `game` 005AD410 | 371 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | Called by Attacks\_UpdateInProgress. Calls Grid\_ShortenSegment, Grid\_FirstTriangleHit, Eff\_SpawnPlayerHitByFloor |
| `func_005AC8E0` | `game` 005AC8E0 | 387 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Called by Attacks\_UpdateInProgress. Calls Grid\_ShortenSegment, Grid\_FirstTriangleHit, Eff\_SpawnPlayerHitByFloor |
| `func_0059CC00` | `game` 0059CC00 | 402 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Calls Char\_KillAndDropItems, Char\_StartStanding, Char\_StepGetUp |
| `SoundSource_BoxContainsPoint` | `game` 00545DB0 | 412 | [draft](../../src/game/not_sorted_yet/task_pool_room_sound_and_camera_control.c#L452) | Tells whether a point (10 units up) is inside a sound source's box (eight corners, tested face by face) |
| `func_00595EB0` | `game` 00595EB0 | 416 | [not_sorted_yet_f2.c](../../src/game/not_sorted_yet/not_sorted_yet_f2.c) | Called by RoomCam\_ChooseAndUpdate. Calls UnitNormalVectorCCW, Plane\_IsPointInFrontF2 |
| `func_007120E0` | `game` 007120E0 | 424 | [empty_job_slots_f2.c](../../src/game/not_sorted_yet/empty_job_slots_f2.c) | Calls Effect\_FindByKind, Actor\_QueueReaction, Camera\_ForceRoomCamera |
| `func_00550220` | `game` 0054F210 | 439 | [effects_npc_walk_and_room_cells_f2.c](../../src/game/not_sorted_yet/effects_npc_walk_and_room_cells_f2.c) | As in the other game: Starts character `a` walking through the door whose switch is `doorId`: picks its motion and the offset it starts from by the door's state and shape, and remembers where it began |
| `func_0070A2C0` | `game` 0070A2C0 | 449 | [enemy_frames_and_small_tasks_f2.c](../../src/game/not_sorted_yet/enemy_frames_and_small_tasks_f2.c) | Calls start\_motion\_on\_all\_tracks\_set\_two, Actor\_SetTrackRestartMarks, Sound\_StartFromBank |
| `func_005DFD50` | `game` 005DFD50 | 479 | [enter_steps_and_enemy_frames_f2.c](../../src/game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c) | Calls Enemy\_PlaySoundAtFrame, Actor\_PlayFootstepAtFrame, set\_flag\_or\_sound\_on\_frame\_crossing |
| `func_005B2C80` | `game` 005B2C80 | 491 | [actor_linked_effects_f2.c](../../src/game/not_sorted_yet/actor_linked_effects_f2.c) | Called by Effect\_SpawnFromRequest, func\_0055AD20, func\_006E3900. Calls Effect\_StartTurnedDelayed, Effect\_SpawnStandard, func\_005B3430 |
| `func_0059B180` | `game` 0059B180 | 583 | [motion_set9_and_room_records_f2.c](../../src/game/not_sorted_yet/motion_set9_and_room_records_f2.c) | Calls install\_job, Script\_CheckCharacterCondition, EvFlag\_PutAsOurs |
| `func_005F56B0` | `game` 005F56B0 | 748 | [effects_pools_and_room_camera.c](../../src/game/not_sorted_yet/effects_pools_and_room_camera.c) | Calls Enemy\_PlaySoundAtFrame, Actor\_StartBoneEffectOnFrame |
| `func_0059D490` | `game` 0059D490 | 956 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Called by Char\_ForwardSetModel, func\_0059CC00, f2\_func\_0059F8D0. Calls Char\_TakeMotionChange, Char\_SaveStart, emit\_actor\_contact\_effect\_from\_random\_model\_node\_and\_related\_actor\_candidate |
| `func_00599220` | `game` 00599220 | 966 | [item_use_and_interaction_jobs.c](../../src/game/not_sorted_yet/item_use_and_interaction_jobs.c) | Calls FlagWord\_SetTold, ItemMenu\_CloseStatus, RoomCamera\_SetOverride |
| `func_005979B0` | `game` 005979B0 | 1,016 | [trigger_zones.c](../../src/game/not_sorted_yet/trigger_zones.c) | Calls FlagWord\_SetTold, ItemMenu\_CloseStatus, RoomCamera\_SetOverride |

## Game: other characters

Characters the computer plays.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00712EB0` | `game` 00712EB0 | 60 | [other_characters_f2.c](../../src/game/other_characters/other_characters_f2.c) | Called by func\_00712D10. Calls Room\_ActorIsOurs, Npc\_SendActionToOthers, Npc\_StepConversationTurn |
| `func_006F89F0` | `game` 006F89F0 | 62 | [draft](../../src/game/other_characters/scripted_jobs/scripted_jobs_f2.c#L87) | Walks the actor to one of two fixed points (the second while in state 0x41) and holds state 1 while it is not frozen |
| `f2_func_006A48F0` | `game` 006A48F0 | 70 | [commands_f2.c](../../src/game/other_characters/commands/commands_f2.c) | Called by func\_006A4720 |
| `Npc67_WalkToSpot` | `game` 006B4800 | 70 | [draft](../../src/game/other_characters/commands/npc_model_0x67_walk_f2.c#L41) | Draft (59 against 70 instructions): the original copies the target vector with an 8-byte move and a word; a local array copied to the actor first would do the same |
| `func_00713080` | `game` 00713080 | 70 | [other_characters_npc_update_f2.c](../../src/game/other_characters/other_characters_npc_update_f2.c) | Called by func\_00712FF0. Calls Npc\_EnterIdle, Npc\_Hide, func\_007133F0 |
| `func_006FA100` | `game` 006FA100 | 73 | [scripted_jobs_walk_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_walk_f2.c) | Calls Effect\_Free |
| `func_006A0AB0` | `game` 006A0AB0 | 87 | [draft](../../src/game/other_characters/npc_states_f2.c#L88) | Step 0 enters state 9 and, when its remembered actor is near (under 300) and that actor's row flag 1 is clear, copies that actor's position and enters state 0xC with step 1; step 1 sends the ... |
| `func_006F87C0` | `game` 006F87C0 | 137 | [scripted_jobs_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_f2.c) | Called by func\_006F8410. Calls Npc\_GetFollowedPlayer, Npc\_LetGoOfPlayerF2, Char\_GetDistance |
| `func_006F9420` | `game` 006F9420 | 147 | [scripted_jobs_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_f2.c) | Called by func\_006F87C0. Calls Coll\_IsBlockedOnGrid0, Nav\_NearestNodeFacing, Nav\_GetNodePos |
| `func_006CA7A0` | `game` 006CA7A0 | 178 | [npc_models_0x65_0x67_f2.c](../../src/game/other_characters/commands/npc_models_0x65_0x67_f2.c) | Called by Npc65\_RunScenarioScript. Calls Npc\_WalkTo, Char\_GetDistance |
| `func_006F9E30` | `game` 006F9E30 | 178 | [scripted_jobs_walk_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_walk_f2.c) | Calls Effect\_Free, Effect\_Spawn |
| `func_006F8410` | `game` 006F8410 | 198 | [scripted_jobs_walk_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_walk_f2.c) | Called by func\_006F8380. Calls Npc\_SendActionToOthers, EvFlag\_PutAsOurs, func\_006F87C0 |
| `func_006F99C0` | `game` 006F99C0 | 198 | [scripted_jobs.c](../../src/game/other_characters/scripted_jobs/scripted_jobs.c) | Called by func\_006F87C0. Calls read\_zone\_link\_endpoint, Npc\_IsRecordModelLoaded, Room\_NodeNamesNeighbour |
| `func_006A58C0` | `game` 006A58C0 | 221 | [command_steps_f2.c](../../src/game/other_characters/command_steps/command_steps_f2.c) | Calls Enemy\_UpdateTargetRelation, Enemy\_DecayKnockDown, GiantBee\_SetStepTimers |
| `func_006F8DF0` | `game` 006F8DF0 | 254 | [scripted_jobs_walk_f2.c](../../src/game/other_characters/scripted_jobs/scripted_jobs_walk_f2.c) | Called by func\_006F8410. Calls Coll\_IsBlockedOnGrid0, Char\_GetDistance, Npc\_SendActionToOthers |

## Game: partner ai

The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `select_position_node_query_mode` | `single` 007EDC40 | 80 | [draft](../../src/game/partner_ai/places_and_zones.c#L631) | The place (of the room's, for id unk1E2) at pos: by mode 2, 1 or (0) as the partner's state says |
| `estimate_actor_travel_units` | `single` 007DA3E0 | 155 | [draft](../../src/game/partner_ai/places_and_zones.c#L400) | How many frames motion takes the partner from `from` to `to`, by its speed for the motion's row (rows 0-6 also by unkB9B); half as many while gOptionsHalfRate |
| `choose_weighted_admitted_room_node` | `single` 007D6410 | 181 | [draft](../../src/game/partner_ai/places_and_zones.c#L149) | A place of room `room` to go to (not `not`; with check 1 only ones find\_single\_cross\_room\_link\_by\_triplet allows) that the partner can reach, picked at random by the places' weights; -1 none |
| `combine_char_specific_items` | `single` 007E55A0 | 304 | [draft](../../src/game/partner_ai/using_items.c#L190) | The partner combines items its character knows how to: character 3's 0x195 (with D\_0083A248's, some only hurt or ...), character 4's 0x19A and pairs Item\_GetCombineKind rates, character 7's 0x12C ... |
| `func_007E74C0` | `single` 007E74C0 | 419 | [helping_the_player_f2.c](../../src/game/partner_ai/helping_the_player_f2.c) | Called by Partner\_ServiceInventoryEvents. Calls flatten\_single\_actor\_carried\_item\_ids, combine\_inventory\_pair, pick\_partner\_item\_for\_request |

## Game: player

The players' characters: moving, getting hurt, struggling free, pushing things.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00661020` | `game` 00661020 | 22 | [draft](../../src/game/player/player_near_misses_f2.c#L134) | Sets a bit in the byte row of the game state that the arguments name |
| `func_00710070` | `game` 00710070 | 23 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070C3B0, func\_0070C880, func\_0070DA60 |
| `func_007017F0` | `game` 007017F0 | 29 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_00700430, func\_00700D00. Calls Enemy\_IsInView |
| `func_007079F0` | `game` 007079F0 | 29 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_007062D0, func\_00706EC0. Calls Enemy\_IsInView |
| `func_00666F60` | `game` 00666F60 | 31 | [player_4.c](../../src/game/player/player_4.c) | Called by func\_00664A90. Calls Motion\_PassesFrame, Shot\_Create |
| `func_00709FE0` | `game` 00709FE0 | 45 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Nothing known yet |
| `func_00710D60` | `game` 00710D60 | 46 | [player_46_f2.c](../../src/game/player/player_46_f2.c) | Called by MotionEvents\_007102B0. Calls Motion\_PassesFrame, Effect\_StartScaledAndTinted |
| `func_0070F8F0` | `game` 0070F8F0 | 47 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_0070BB10, func\_0070BD50, func\_0070BF10 |
| `func_00708890` | `game` 00708890 | 48 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_00708430. Calls Player\_OwnsActorRoom, Enemy\_FindNextRouteDoorPose |
| `func_00708950` | `game` 00708950 | 48 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_00708550. Calls notice\_if\_run\_by\_this\_machine |
| `func_0070FDC0` | `game` 0070FDC0 | 48 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070CD70. Calls Enemy\_GetBearingToPlayer |
| `func_006F2740` | `game` 006F2740 | 49 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Called by EnemySet\_RunScenarioOp. Calls EnemySet\_InitRouteWorkPhase, func\_006F2270, func\_006B2460 |
| `func_0070D990` | `game` 0070D990 | 49 | [draft](../../src/game/player/player_20_f2.c#L126) | Unless Enemy\_CheckDeathOrHit reports the actor busy, remembers the actor's action and step, then (when it belongs to another room owner, is hurt or cannot continue) restarts it in action 1 with a ... |
| `f2_func_0065B660` | `game` 0065B660 | 50 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Nothing known yet |
| `admit_item_action_24_and_put_away_hand` | `game` 0063D220 | 52 | [draft](../../src/game/player/player_11.c#L126) | 4 words (2 with ItemSlot\_PutAway(s32 i), which clashes with the u8 prototype here): the masked slot and the loaded field swap v0/v1 in the compare |
| `func_006FC0F0` | `game` 006FC0F0 | 53 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Actor\_QueueReaction |
| `func_006FCFF0` | `game` 006FCFF0 | 53 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Job\_Clear, PlayerFlag\_Put |
| `func_006F7F80` | `game` 006F7F80 | 55 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Effect\_FindByKind, Task\_Free |
| `func_0065CA90` | `game` 0065CA90 | 56 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by func\_0065BE00, func\_0065C450. Calls Motion\_PassesFrame, Effect\_StartScaledAndTinted |
| `func_006F4E50` | `game` 006F4E50 | 56 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_006F4D40, func\_006F5500. Calls S16\_ClampAbs, Actor\_AdvanceMotionTracks, Crow\_SetMotionCopyF2 |
| `func_00702220` | `game` 00702220 | 56 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by Enemy\_UpdateBrain, func\_006FE8B0 |
| `func_007086A0` | `game` 007086A0 | 56 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by Npc\_UpdateBrainA, Enemy\_StepAction, func\_007046E0 |
| `func_00709C60` | `game` 00709C60 | 56 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by Actor\_PlayThenHide, func\_00709660, func\_00709870. Calls Actor\_StartTrackMotionSet2, Actor\_SetTrackRestartMarks, func\_00709D40 |
| `func_0055FB50` | `game` 0055FB50 | 59 | [player_3.c](../../src/game/player/player_3.c) | Called by Char\_StepShotEnd, func\_0064D5C0, func\_00650B80. Calls interpolate\_key\_pairs\_and\_mark\_end |
| `func_00661080` | `game` 00661080 | 59 | [player_near_misses_f2.c](../../src/game/player/player_near_misses_f2.c) | Called by func\_0065DE20 |
| `func_006FB9F0` | `game` 006FB9F0 | 59 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Job\_Clear |
| `func_006FD540` | `game` 006FD540 | 59 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Actor\_QueueReaction, Camera\_ForceRoomCamera, close\_status\_menu |
| `func_00701FE0` | `game` 00701FE0 | 59 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by Enemy\_PlayActionMotion, func\_006FE600, func\_006FE7E0. Calls func\_007020D0 |
| `func_0070F800` | `game` 0070F800 | 59 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_0070D230, func\_0070E070, func\_0070F340. Calls func\_0070E4B0 |
| `func_006FD630` | `game` 006FD630 | 60 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Actor\_QueueReaction, Camera\_ForceRoomCamera, close\_status\_menu |
| `func_00709D40` | `game` 00709D40 | 61 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_00709C60, func\_00709E40 |
| `func_00555E80` | `game` 00555E80 | 62 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, Char\_CheckReload, Char\_SaveStart |
| `func_00561E90` | `game` 00561E90 | 62 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Actor\_StartMotionIfNew, Actor\_AdvanceMotionTracks, func\_005625B0 |
| `func_0055B680` | `game` 0055B680 | 63 | [player_38_f2.c](../../src/game/player/player_38_f2.c) | Calls Sound\_StartFromBank, func\_005B29C0 |
| `func_007101B0` | `game` 007101B0 | 64 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0060F7C0. Calls func\_0070FAC0, func\_0070F800, func\_0070E4B0 |
| `func_006590F0` | `game` 006590F0 | 65 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_00659200. Calls ItemActor\_FindNearestToPos |
| `func_00562600` | `game` 00562600 | 66 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by Enemy\_Step, func\_00561A30, func\_005625B0. Calls Enemy\_RollWaitByDifficulty |
| `func_006FF6E0` | `game` 006FF6E0 | 66 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls notice\_if\_run\_by\_this\_machine, Actor\_AdvanceMotionTracks, func\_00701FE0 |
| `func_0056A450` | `game` 0056A450 | 67 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_00569650. Calls Enemy\_FindAttacker, Net\_ReportHit, Knockback\_StartRandomPair |
| `func_0057B240` | `game` 0057B240 | 67 | [player_interaction_checks_f2.c](../../src/game/player/player_interaction_checks_f2.c) | Called by Npc\_MayInteractWith. Calls Enemy\_GetPlayerAngleOrOverride, Enemy\_GetAngleToPlayerOrOverride |
| `func_00708780` | `game` 00708780 | 67 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by Npc\_UpdateBrainA, Npc\_UpdateBrainB, Enemy\_StepAction. Calls Player\_OwnsActorRoom, Enemy\_PickRandomWait |
| `f2_func_00556610` | `game` 00556610 | 68 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, Char\_SendUpdate, Char\_StepReadyWeapon |
| `func_006FEF60` | `game` 006FEF60 | 68 | [player_42_f2.c](../../src/game/player/player_42_f2.c) | Called by Enemy\_UpdateBrain, func\_006FE8B0. Calls notice\_if\_run\_by\_this\_machine, func\_00701F00 |
| `func_00704D90` | `game` 00704D90 | 68 | [player_42_f2.c](../../src/game/player/player_42_f2.c) | Called by Npc\_UpdateBrainA, Enemy\_StepAction, func\_007046E0. Calls Player\_OwnsActorRoom, notice\_if\_run\_by\_this\_machine |
| `func_00561C30` | `game` 00561C30 | 70 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Actor\_StartMotionIfNew, Actor\_AdvanceMotionTracks, func\_005625B0 |
| `func_00708430` | `game` 00708430 | 70 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by Enemy\_TurnAroundAndWait, Enemy\_PlayActionMotionB, Npc\_UpdateBrainB. Calls func\_00708890, func\_00708550 |
| `func_00557820` | `game` 00557820 | 72 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_00651A50 |
| `func_00569650` | `game` 00569650 | 72 | [struggle_f2.c](../../src/game/player/struggle/struggle_f2.c) | Calls Enemy\_MeasureTargetDistance, Enemy\_GetTargetAngle, Enemy\_SendChangedMessage |
| `func_0058DAC0` | `game` 0058DAC0 | 73 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_0058B640. Calls Coll\_GetFloorHeight |
| `func_006FCEC0` | `game` 006FCEC0 | 76 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Job\_Clear |
| `func_0070D540` | `game` 0070D540 | 76 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Enemy\_ForgetTargets, Enemy\_CheckDeathOrHit, func\_0070E6D0 |
| `func_0070E890` | `game` 0070E890 | 77 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by Enemy\_PlayThenFinish, Enemy\_SlideToSavedPos20C, func\_0070BA50. Calls Actor\_RunMotionEvents, advance\_track\_and\_extract\_motion, func\_0070E4B0 |
| `func_006FD400` | `game` 006FD400 | 79 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Actor\_QueueReaction, Camera\_ForceRoomCamera, close\_status\_menu |
| `func_0057A000` | `game` 0057A000 | 80 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Enemy\_ForgetTargets, Actor\_AdvanceMotionTracks, Enemy\_SetAction |
| `func_0058C710` | `game` 0058C710 | 80 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Char\_StartMotionIfNew, Actor\_SetTrackRestartMarks, Sound\_StartFromBank |
| `func_00654000` | `game` 00654000 | 80 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by Enemy\_WakeUp |
| `func_00702680` | `game` 00702680 | 80 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by Enemy\_FindDoorPlace, func\_00702650. Calls Actor\_RotateVector, Coll\_IsBlockedOnGrid0 |
| `func_00708B20` | `game` 00708B20 | 80 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by Enemy\_FindDoorPlaceB, func\_00708AF0. Calls Actor\_RotateVector, Coll\_IsBlockedOnGrid0 |
| `func_0070C740` | `game` 0070C740 | 80 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Sound\_StartFromBank, func\_0070E6D0, func\_0070E890 |
| `func_007020D0` | `game` 007020D0 | 82 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_00701FE0. Calls Enemy\_FindPlayerInSight, func\_00701F00 |
| `func_00708550` | `game` 00708550 | 82 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by func\_00708430. Calls Player\_OwnsActorRoom, func\_00708950 |
| `Scissortail_ReactToHit` | `game` 0062E1D0 | 84 | [draft](../../src/game/player/player_32_f2.c#L269) | Rolls a chance from the actor's health fraction (4, 8, 20 or 80 per cent); on success the actor starts action 1 step 9 or 4 (and phase 2 in two states), otherwise it picks a response to its target |
| `f2_func_00656CA0` | `game` 00656CA0 | 85 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Actor\_ChangeMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_0059F2C0` | `game` 0059F2C0 | 86 | [hurt_step_dead.c](../../src/game/player/hurt/hurt_step_dead.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `func_006FD0D0` | `game` 006FD0D0 | 86 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Actor\_QueueReaction, Prompt\_StartChoice, Prompt\_ShowMessageAndConfirm |
| `func_007002D0` | `game` 007002D0 | 86 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Nav\_NextPoint, Actor\_AdvanceMotionTracks, Enemy\_TurnTowardPosF2 |
| `interpolate_position_smooth` | `game` 00639B90 | 87 | [draft](../../src/game/player/player_32_f2.c#L449) | Moves from `from` toward `to` along the straight line by the fraction x / y of the distance, eased by a Hermite curve |
| `func_006F50A0` | `game` 006F50A0 | 87 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_006F4D40, func\_006F5500. Calls Actor\_AdvanceMotionTracks, Actor\_CheckSpecialFloor, Enemy\_HasTouchedCharacter |
| `f2_func_0055D6D0` | `game` 0055D6D0 | 88 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `func_0055F9D0` | `game` 0055F9D0 | 88 | [player_3.c](../../src/game/player/player_3.c) | Called by Char\_LookUpMotionVariant, Char\_LookUpMotionVariantEntry |
| `func_00639CF0` | `game` 00639CF0 | 88 | [draft](../../src/game/player/player_32_f2.c#L475) | The same movement with another Hermite curve (start slope 0, end slope 3) |
| `func_00660390` | `game` 00660390 | 88 | [player_4.c](../../src/game/player/player_4.c) | Called by run\_item\_confirm\_screen\_a, run\_item\_confirm\_screen\_b. Calls show\_item\_notice\_lines |
| `func_006FBEC0` | `game` 006FBEC0 | 88 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Job\_Clear |
| `func_0058D640` | `game` 0058D640 | 89 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by Enemy\_ResetToIdle, func\_0058B640, func\_0058B7E0 |
| `func_0070BF10` | `game` 0070BF10 | 89 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls Enemy\_ForgetTargets, S16\_ClampAbs, func\_0070E6D0 |
| `func_006F4F30` | `game` 006F4F30 | 90 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by func\_006F4D40, func\_006F5500. Calls Actor\_AdvanceMotionTracks, Crow\_SetMotionCopyF2, Actor\_SetTrackRestartMarks |
| `func_006F58A0` | `game` 006F58A0 | 91 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_006F55A0. Calls Actor\_GetPartPosition |
| `func_006F2270` | `game` 006F2270 | 93 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Called by func\_006F2740. Calls find\_signed\_byte, EnemySet\_SetByte40AndSend, build\_previous\_current\_next\_route\_node |
| `func_0070F1C0` | `game` 0070F1C0 | 93 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_0070B4E0. Calls EvFlag\_PutAsOurs, Net\_ReportHit, Enemy\_SendChangedMessage |
| `choose_step_3_or_4_by_chance_or_frames` | `game` 0055B8B0 | 94 | [draft](../../src/game/player/player_39_f2.c#L94) | Draft, 2 words off: the original leaves the delay slot of the 130 test empty |
| `func_00631D60` | `game` 00631D60 | 94 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by update\_held\_item. Calls apply\_owned\_resource\_quantity\_policy, Char\_TakeOutItem, Char\_GetHeldWeaponKind |
| `func_00700B80` | `game` 00700B80 | 94 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Actor\_AdvanceMotionTracks, read\_zone\_link\_endpoint, Npc\_PickRouteSpot |
| `func_0070FAC0` | `game` 0070FAC0 | 94 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070B660, func\_0070D230, func\_0070E070. Calls Enemy\_SendChangedMessage |
| `func_006F7A10` | `game` 006F7A10 | 96 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Effect\_FindByKind, Task\_Free |
| `func_0070FC40` | `game` 0070FC40 | 96 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by Enemy\_CheckDeathOrHit, func\_0070B660, func\_0070D540. Calls Enemy\_SendChangedMessage |
| `func_005D6DD0` | `game` 005D6DD0 | 97 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Actor\_ChangeMotionSlow, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_0070C880` | `game` 0070C880 | 97 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Sound\_StartFromBank, Enemy\_TakeCachedTarget, S16\_ClampAbs |
| `func_006E8D00` | `game` 006E8D00 | 98 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, Enemy\_PackInterest |
| `func_00710EB0` | `game` 00710EB0 | 98 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Job\_Clear |
| `func_0060EF00` | `game` 0060EF00 | 99 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `Enemy_PublishNetMessage` | `game` 006E7C90 | 99 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | As in the other game: Sends the message at gNetMsg to the other players, when the enemy is ours to run: with its owner-check flag set (unknown, see unknowns.tsv) we must own the enemy itself, else ... |
| `func_00706140` | `game` 00706140 | 99 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Nav\_NextPoint, Actor\_AdvanceMotionTracks, Enemy\_TurnTowardPosF2 |
| `func_0055DD90` | `game` 0055DD90 | 100 | [player_action_30_descriptors.c](../../src/game/player/player_action_30_descriptors.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `func_00606CB0` | `game` 00606CB0 | 100 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_0058C850` | `game` 0058C850 | 101 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls func\_0058D2D0, func\_0058D5F0 |
| `func_005A00B0` | `game` 005A00B0 | 101 | [hurt_die_from_attack_f2.c](../../src/game/player/hurt/hurt_die_from_attack_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `func_00607640` | `game` 00607640 | 102 | [push_and_scripted_twins_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_twins_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0062D180` | `game` 0062D180 | 103 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Scissortail\_StartMotion, Enemy\_ForgetTargets, Actor\_AdvanceMotionTracks |
| `func_0062D590` | `game` 0062D590 | 103 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls Epp\_LookUpRespawnPoint, Enemy\_SendChangedMessage, Scissortail\_SetAction |
| `func_00702300` | `game` 00702300 | 103 | [player_22_f2.c](../../src/game/player/player_22_f2.c) | Called by Enemy\_UpdateBrain, func\_006FE8B0, func\_006FF6E0. Calls Enemy\_PickRandomWait, func\_00701F00 |
| `func_005610A0` | `game` 005610A0 | 104 | [player_3.c](../../src/game/player/player_3.c) | Called by MotEvent\_Effect, func\_00631EE0. Calls Effect\_AllocForId, Mat\_GetHeading |
| `func_00709E40` | `game` 00709E40 | 104 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by Actor\_PlayThenHide, func\_00709870, func\_00709C00. Calls advance\_track\_and\_extract\_motion, Actor\_StartTrackMotionSet2, func\_00709D40 |
| `func_005DA470` | `game` 005DA470 | 105 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_005D5920, f2\_func\_005D6060, func\_005D6450. Calls Nav\_NextPoint, Enemy\_SendChangedMessage, S16\_ClampAbs |
| `func_0060ED50` | `game` 0060ED50 | 105 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `func_006E8950` | `game` 006E8950 | 105 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, Enemy\_PackInterest |
| `func_00711040` | `game` 00711040 | 106 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Actor\_QueueReaction, Claim\_RequestOrRelease, classify\_timed\_claim\_slot\_against\_local |
| `func_0065A100` | `game` 0065A100 | 107 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_00656530. Calls test\_actor\_target\_floor\_bit\_clear, Char\_CannotBeDisturbed |
| `func_0070BB10` | `game` 0070BB10 | 108 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Enemy\_UpdateRouteGoal, Enemy\_PickTarget, S16\_ClampAbs |
| `func_00607DE0` | `game` 00607DE0 | 109 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_006FCB30` | `game` 006FCB30 | 109 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Job\_Clear, resolve\_resource\_byte\_id\_table32 |
| `func_00562710` | `game` 00562710 | 111 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by Enemy\_Step. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `func_005D9EA0` | `game` 005D9EA0 | 111 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by Actor\_RunDash, func\_005D7170, func\_005D7540. Calls Coll\_IsBlockedOnGrid0 |
| `func_0057A520` | `game` 0057A520 | 112 | [player_38_f2.c](../../src/game/player/player_38_f2.c) | Called by func\_00579560. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `func_006634C0` | `game` 006634C0 | 112 | [player_npc_pool.c](../../src/game/player/player_npc_pool.c) | Called by func\_0066EF40. Calls Room\_RegisterActor |
| `func_0070BD50` | `game` 0070BD50 | 112 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls Enemy\_UpdateChaseGoal, S16\_ClampAbs, func\_0070E890 |
| `func_0070E6D0` | `game` 0070E6D0 | 112 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by Enemy\_PlayThenFinish, Enemy\_SlideToSavedPos20C, func\_0070BA50. Calls func\_0070E4B0 |
| `func_005D5340` | `game` 005D5340 | 113 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls Actor\_ChangeMotionSlow, Actor\_SetTrackRestartMarks, S16\_ClampAbs |
| `func_0063C500` | `game` 0063C500 | 113 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by Char\_StepShoved, Actor\_StepKnockdownByHitter, Char\_StepShoved2. Calls Char\_DropHeldItems, Char\_SaveStart, Char\_PickEndAction |
| `func_0070E9D0` | `game` 0070E9D0 | 113 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070B660. Calls func\_0070E4B0 |
| `func_00555AE0` | `game` 00555AE0 | 114 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, Char\_SaveStart, Char\_StepReadyWeapon |
| `func_00555CB0` | `game` 00555CB0 | 114 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, Char\_SaveStart, Char\_StepReadyWeapon |
| `func_006210D0` | `game` 006210D0 | 114 | [step_check_chains.c](../../src/game/player/movement/step_check_chains.c) | Calls Char\_CheckObstacle, check\_action\_button\_for\_local\_player, Char\_CheckZonesAndIdle |
| `f2_func_006600E0` | `game` 006600E0 | 114 | [player_4.c](../../src/game/player/player_4.c) | Called by func\_006B2B60. Calls func\_00543A60 |
| `func_006FCCF0` | `game` 006FCCF0 | 114 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Actor\_QueueReaction, CodeMenu\_UpdateDisplay, compare\_four\_task\_digit\_bytes\_code |
| `func_005699A0` | `game` 005699A0 | 115 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Actor\_PlayMotionOnAllTracks, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_00607140` | `game` 00607140 | 115 | [push_and_scripted_twins_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_twins_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `func_00569770` | `game` 00569770 | 117 | [struggle_f2.c](../../src/game/player/struggle/struggle_f2.c) | Calls Coll\_GetFloorHeight, start\_motion\_on\_all\_tracks\_set\_two, Actor\_SetTrackRestartMarks |
| `func_005D5590` | `game` 005D5590 | 117 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Actor\_ChangeMotionSlow, Nav\_NextPoint, Actor\_AdvanceMotionTracks |
| `func_005D95D0` | `game` 005D95D0 | 117 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_005D8C20, func\_005D8CF0. Calls Actor\_SetAction |
| `func_0063D2F0` | `game` 0063D2F0 | 117 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Char\_IsBusyForItem, Char\_SaveStart |
| `func_005563B0` | `game` 005563B0 | 118 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, Char\_StepReadyWeapon |
| `Char_GetStepTo` | `game` 00637970 | 118 | [draft](../../src/game/player/player.c#L1407) | Gives the per-frame step from the actor's position to a target over a number of frames; a target more than 500 away is jumped to first |
| `func_0070DE90` | `game` 0070DE90 | 118 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070B4E0, func\_0070B660, func\_0070D990. Calls Enemy\_RollWaitByDifficulty |
| `f2_func_005D6060` | `game` 005D6060 | 119 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls Actor\_ChangeMotionSlow, Actor\_SetTrackRestartMarks, Enemy\_SendChangedMessage |
| `func_0063D860` | `game` 0063D860 | 120 | [player.c](../../src/game/player/player.c) | Called by initialize\_or\_restore\_actor\_slot\_models |
| `f2_func_006578A0` | `game` 006578A0 | 120 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Actor\_ChangeMotion, Actor\_AdvanceMotionTracks, hand\_actor\_over\_to\_target |
| `f2_func_0065A2B0` | `game` 0065A2B0 | 120 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by f2\_func\_006567C0 |
| `func_006FE600` | `game` 006FE600 | 120 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Actor\_ClearTrackRestartMarks, Effect\_SpawnWithCounter, Actor\_AdvanceMotionTracks |
| `func_00622570` | `game` 00622570 | 121 | [step_check_chains_f2.c](../../src/game/player/movement/step_check_chains_f2.c) | Calls Char\_CheckNothingAfterCondition, Char\_CheckObstacle, check\_action\_button\_for\_local\_player |
| `func_006597A0` | `game` 006597A0 | 121 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Enemy\_ApplyHitDamage, Enemy\_StartReactionTimerAtStep, Knockback\_StartRandomPair |
| `func_00661900` | `game` 00661900 | 121 | [player_38_f2.c](../../src/game/player/player_38_f2.c) | Calls Effect\_ReleaseParts, Effect\_Free, func\_00661AF0 |
| `func_00701600` | `game` 00701600 | 121 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by Enemy\_LeaveByDoor, func\_00700B80 |
| `func_00707800` | `game` 00707800 | 121 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by Enemy\_LeaveByDoorB, func\_00706A10 |
| `func_0058BD70` | `game` 0058BD70 | 122 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Char\_StartMotionIfNew, Actor\_SetTrackRestartMarks, Enemy\_UpdateChaseGoal |
| `Npc_UpdateTalkAndLife` | `game` 005FFDF0 | 122 | [the other game's C](../../src/game/player/commands/commands.c#L43) | Runs an NPC's conversation turn while it lives; when it is dying or dead, notes that (state 3 or 4) and tells the others |
| `func_0070EFD0` | `game` 0070EFD0 | 122 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_0070D990, func\_0070DA60. Calls Char\_IsOutOfGame, Enemy\_GetPlayerDistance, func\_00710070 |
| `func_0070FE80` | `game` 0070FE80 | 122 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070CD70. Calls func\_00710070 |
| `func_00559050` | `game` 00559050 | 123 | [player_3.c](../../src/game/player/player_3.c) | Called by Char\_StepSideRoll, func\_00602610, func\_00607140. Calls Grid\_ShortenSegment |
| `func_006595B0` | `game` 006595B0 | 123 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Enemy\_ApplyHitDamage, Enemy\_StartReactionTimerAtStep, Knockback\_StartRandomPair |
| `func_00633540` | `game` 00633540 | 124 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Called by Player\_UpdateVirus, func\_005A23B0. Calls Char\_Heal, ItemMenu\_CloseStatus, Char\_DropHeldItems |
| `f2_func_00558E50` | `game` 00558E50 | 125 | [player_3.c](../../src/game/player/player_3.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `func_00558440` | `game` 00559240 | 126 | [player_3.c](../../src/game/player/player_3.c) | Called by initialize\_numeric\_action27\_contact. Calls Grid\_ShortenSegment |
| `func_00561A30` | `game` 00561A30 | 126 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Enemy\_StartIdleOrDeath, func\_00562600 |
| `func_00567D90` | `game` 00567D90 | 127 | [motion_events_by_kind_f2.c](../../src/game/player/struggle/motion_events_by_kind_f2.c) | Calls Char\_TakeMotionChange, Camera\_ToggleOverride, choose\_actor\_gauge\_flag |
| `func_00602610` | `game` 00602610 | 127 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_CheckNothingAfterStickFlick, Char\_LookUpMotionVariantEntry, Player\_ReduceMashCount |
| `func_00701870` | `game` 00701870 | 127 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Char\_StartDoorOrPose, Actor\_AdvanceMotionTracks, func\_00701F10 |
| `func_005D89C0` | `game` 005D89C0 | 128 | [player_20_f2.c](../../src/game/player/player_20_f2.c) | Calls Actor\_ChangeMotionSlow, Enemy\_ForgetTargets, Spots\_Get |
| `func_006E8B00` | `game` 006E8B00 | 128 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_006E90D0` | `game` 006E90D0 | 128 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, EnemySet\_ClearFollowFlag |
| `func_00607FA0` | `game` 00607FA0 | 129 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `Claim_SendChanges` | `game` 006607E0 | 129 | [draft](../../src/game/player/player_4.c#L843) | Once a frame: sends the marks' changes (and the queued 5-byte messages) to the others |
| `func_00556BE0` | `game` 00556BE0 | 131 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00554C20. Calls Char\_CheckZonesAndIdle, Char\_StepReadyWeapon |
| `func_0055BCC0` | `game` 0055BCC0 | 131 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_SaveStart, Player\_ReduceMashCount |
| `func_00659C90` | `game` 00659C90 | 131 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by func\_006541C0 |
| `func_0070C3B0` | `game` 0070C3B0 | 132 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls S16\_ClampAbs, Enemy\_CheckDeathOrHit, func\_0070E6D0 |
| `func_0058D7B0` | `game` 0058D7B0 | 133 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by func\_0058B640. Calls Enemy\_FindAttacker, Enemy\_GetPlayerAngleFromFacing, Player\_ClearFrameCounterD2C |
| `func_006E9580` | `game` 006E9580 | 133 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, EnemySet\_ClearFollowFlag |
| `func_00569C90` | `game` 00569C90 | 134 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Actor\_PlayMotionOnAllTracks, Sound\_StartFromBank, Actor\_AdvanceMotionTracks |
| `func_00634500` | `game` 00634500 | 134 | [player.c](../../src/game/player/player.c) | Called by Char\_TakePendingHit. Calls Char\_SaveStart |
| `func_006FABB0` | `game` 006FABB0 | 134 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Camera\_ForceRoomCamera, Actor\_QueueReaction, Prompt\_ShowMessage |
| `func_0056A5D0` | `game` 0056A5D0 | 135 | [player_f2.c](../../src/game/player/player_f2.c) | Called by func\_00569B70, func\_00569C90, func\_00569EB0. Calls Quat\_FromDirections |
| `Char_DoZoneAction` | `game` 00623C40 | 135 | [draft](../../src/game/player/movement/action_checks.c#L420) | Does the action of a door or zone the character asked for (doorPending, doorAction): starts the step that D\_006DD9B0 gives for it (while a status flag is set only some actions are allowed) |
| `f2_func_0065B2C0` | `game` 0065B2C0 | 135 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by f2\_func\_00656CA0. Calls Coll\_GetFloorHeight |
| `func_00638990` | `game` 00638990 | 136 | [player_f2.c](../../src/game/player/player_f2.c) | Called by Players\_Update. Calls Char\_SetUpPush, func\_00638BB0, func\_00637BE0 |
| `func_0065B0A0` | `game` 0065B0A0 | 136 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by func\_00654D70, func\_00655070, func\_006555E0. Calls Coll\_GetFloorHeight |
| `func_006FC910` | `game` 006FC910 | 136 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Actor\_QueueReaction, Camera\_ForceRoomCamera, Prompt\_StartChoice |
| `func_007043F0` | `game` 007043F0 | 136 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Actor\_ClearTrackRestartMarks, flGetHierarchySI, Nav\_GetNodePos |
| `func_0070E4B0` | `game` 0070E4B0 | 136 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070C2B0, func\_0070C3B0, func\_0070D230. Calls Actor\_StartMotionTrack, advance\_track\_and\_extract\_motion |
| `func_0063F970` | `game` 0063F970 | 137 | [player_model_slots.c](../../src/game/player/player_model_slots.c) | Called by Players\_ResetAllProgress |
| `func_0070C080` | `game` 0070C080 | 138 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls Enemy\_ForgetTargets, S16\_ClampAbs, func\_0070E6D0 |
| `func_006217B0` | `game` 006217B0 | 139 | [step_check_chains.c](../../src/game/player/movement/step_check_chains.c) | Calls Char\_CheckNothingAfterStickFlick, Char\_CheckNothingAfterCondition, Char\_CheckObstacle |
| `func_0060A420` | `game` 0060A420 | 140 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006F65F0` | `game` 006F65F0 | 141 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls Enemy\_ForgetTargets, Crow\_SetMotionCopyF2, Actor\_AdvanceMotionTracks |
| `func_00708FE0` | `game` 00708FE0 | 142 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_00703AB0. Calls Enemy\_RollWaitByDifficulty, Enemy\_FindAttacker, Enemy\_ApplyHitDamage |
| `func_0063FBF0` | `game` 0063FBF0 | 143 | [player_15.c](../../src/game/player/player_15.c) | Called by Char\_ResetForRoomChange. Calls ItemSlot\_ClearAllReservations, Grid\_ClearPushes, deactivate\_type\_four\_position\_records |
| `func_006E8E90` | `game` 006E8E90 | 143 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_006FB7B0` | `game` 006FB7B0 | 143 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Actor\_QueueReaction, Camera\_ForceRoomCamera, Prompt\_StartChoice |
| `func_0063A470` | `game` 0063A470 | 144 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Called by func\_0063A6B0, func\_0063A750. Calls Char\_IsInFrontOf |
| `Char_GuardBlockFrontHit` | `game` 0063CA10 | 146 | [the other game's C](../../src/game/player/player.c#L2020) | Mark (character 1) guarding, in motion kind 0x41 or motion 0x1049, blocks a hit from in front unless it is of strength 2: the hit comes along the line from the hitter to Mark (along the hitter's ... |
| `func_00702940` | `game` 00702940 | 146 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by func\_006FDE40. Calls Enemy\_RollWaitByDifficulty, Enemy\_FindAttacker, Enemy\_ApplyHitDamage |
| `func_005A04D0` | `game` 005A04D0 | 147 | [hurt.c](../../src/game/player/hurt/hurt.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `f2_func_005DA220` | `game` 005DA220 | 147 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by func\_005D5340. Calls Nav\_NextPoint, Enemy\_SendChangedMessage, Coll\_IsBlockedOnGrid0 |
| `func_006039C0` | `game` 006039C0 | 147 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_GetLinked, Char\_SaveStart, Char\_FindItemSlot |
| `func_006227C0` | `game` 006227C0 | 147 | [step_check_chains.c](../../src/game/player/movement/step_check_chains.c) | Calls Char\_CheckZonesAndIdle, turn\_actor\_yaw\_to\_stick\_heading, ItemSlot\_PutAway |
| `func_006FA960` | `game` 006FA960 | 147 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Actor\_QueueReaction, Camera\_ForceRoomCamera, Prompt\_StartChoice |
| `func_0060CA90` | `game` 0060CA90 | 148 | [push_and_scripted_play_motion.c](../../src/game/player/push_and_scripted/push_and_scripted_play_motion.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_0062D730` | `game` 0062D730 | 148 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls Scissortail\_StartMotion, Enemy\_SendChangedMessage, Enemy\_ForgetTargets |
| `func_006FADD0` | `game` 006FADD0 | 148 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Job\_Clear |
| `func_0059F420` | `game` 0059F420 | 149 | [hurt_step_dead.c](../../src/game/player/hurt/hurt_step_dead.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `func_006571B0` | `game` 006571B0 | 150 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Enemy\_GetBearingToPlayer, Actor\_ChangeMotion, Enemy\_ChangeAction |
| `func_00579D40` | `game` 00579D40 | 151 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Enemy\_SetAction, Actor\_SetTrackRestartMarks, create\_callback\_task |
| `func_0060A960` | `game` 0060A960 | 152 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0060EAF0` | `game` 0060EAF0 | 152 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_00654D70` | `game` 00654D70 | 152 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Actor\_ChangeMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `compose_related_actor_pair_node0d_pose_correction_from_timer_candidate` | `game` 0060F090 | 153 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Its name says: compose related actor pair node0d pose correction from timer |
| `func_0060B070` | `game` 0060B070 | 155 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0062DDA0` | `game` 0062DDA0 | 155 | [player_interaction_checks_f2.c](../../src/game/player/player_interaction_checks_f2.c) | Called by choose\_response\_action. Calls heading\_to\_target\_aligned |
| `func_0055B390` | `game` 0055B390 | 157 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Enemy\_IsRunByThisMachine, Enemy\_MeasurePlayerDistance, Char\_HoldingItem13 |
| `func_006F71B0` | `game` 006F71B0 | 157 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Called by func\_006F2B70. Calls Enemy\_FindAttacker, Enemy\_BearingFromTarget, Player\_ClearFrameCounterD2C |
| `func_00648D30` | `game` 00648D30 | 158 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `func_007111F0` | `game` 007111F0 | 158 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Camera\_ForceRoomCamera, Job\_Clear, Prompt\_StartChoice |
| `initialize_actor_animation_channel_in_selected_node_bank_candidate` | `game` 0055F660 | 161 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Its name says: initialize actor animation channel in selected node bank |
| `func_005D80E0` | `game` 005D80E0 | 161 | [player_20_f2.c](../../src/game/player/player_20_f2.c) | Calls Enemy\_SendChangedMessage, Actor\_SetAction, snap\_actor\_to\_nearest\_point |
| `func_00605590` | `game` 00605590 | 161 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0064A6F0` | `game` 00652D30 | 161 | [player_f2.c](../../src/game/player/player_f2.c) | Called by Msg\_LoadResources |
| `func_00656530` | `game` 00656530 | 162 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Actor\_ChangeMotion, Actor\_SetTrackRestartMarks, Sound\_StartFromBank |
| `func_00638BB0` | `game` 00638BB0 | 166 | [player_f2.c](../../src/game/player/player_f2.c) | Called by Char\_PeriodicSync, Char\_SendUpdate, func\_00638990 |
| `f2_func_00558440` | `game` 00558440 | 167 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_0057A1E0` | `game` 0057A1E0 | 167 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Actor\_AdvanceMotionTracks, func\_0057A6E0 |
| `func_0059FBD0` | `game` 0059FBD0 | 167 | [hurt.c](../../src/game/player/hurt/hurt.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `func_005D5DC0` | `game` 005D5DC0 | 167 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls Room\_ActorIsOurs, Actor\_ChangeMotionSlow, Enemy\_ForgetTargets |
| `func_005D7170` | `game` 005D7170 | 168 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Actor\_ChangeMotionSlow, Actor\_SetTrackRestartMarks, Sound\_StartFromBank |
| `func_005D7540` | `game` 005D7540 | 168 | [player_38_f2.c](../../src/game/player/player_38_f2.c) | Calls PlayerFlag\_Put, Actor\_ChangeMotionSlow, Actor\_SetTrackRestartMarks |
| `func_006E92D0` | `game` 006E92D0 | 169 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_006FD720` | `game` 006FD720 | 170 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls resolve\_resource\_byte\_id\_table32, bind\_model\_slot\_to\_pose, Model\_ClearSlotFlag |
| `func_005D8370` | `game` 005D8370 | 171 | [player_20_f2.c](../../src/game/player/player_20_f2.c) | Calls Enemy\_SetSpawnSpot, Enemy\_SendChangedMessage, EvFlag\_PutAsOurs |
| `func_006060E0` | `game` 006060E0 | 172 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006FC2D0` | `game` 006FC2D0 | 172 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls Job\_Clear, EvFlag\_PutAsOurs, func\_006FC580 |
| `func_00603C10` | `game` 00603C10 | 173 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_SaveStart, Char\_StartMotion, Actor\_SetTrackRestartMarks |
| `emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate` | `game` 00637370 | 173 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Its name says: emit actor contact effect from random model node and related actor |
| `advance_face_motion_weights_and_apply_node_matrices_candidate` | `game` 00653100 | 173 | [player_3.c](../../src/game/player/player_3.c) | Its name says: advance face motion weights and apply node matrices |
| `func_006E97A0` | `game` 006E97A0 | 173 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_005622F0` | `game` 005622F0 | 175 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Actor\_StartMotionIfNew, Actor\_AdvanceMotionTracks |
| `func_0059E750` | `game` 0059E750 | 175 | [hurt.c](../../src/game/player/hurt/hurt.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `func_00659200` | `game` 00659200 | 175 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Called by Enemy\_PickNextAction, hand\_actor\_over\_to\_target, Enemy\_ChangeAction. Calls func\_006590F0 |
| `send_local_player_actor_full_or_auxiliary_state_event_candidate` | `game` 0065DB60 | 175 | [player_3.c](../../src/game/player/player_3.c) | Its name says: send local player actor full or auxiliary state event |
| `func_00678B10` | `game` 00678B10 | 175 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Enemy\_FindNextRouteDoorPose, Enemy\_EnterAction, Zombie\_SetMotionBlend |
| `func_00604720` | `game` 00604720 | 176 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_SaveStart, Char\_StartMotion, Actor\_SetTrackRestartMarks |
| `func_005D8CF0` | `game` 005D8CF0 | 177 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by Enemy\_StepIdle, Enemy\_StepFollowRoute, Enemy\_WaitThenFinish. Calls Actor\_SetAction, Npc\_MayInteractWith, Enemy\_ChooseApproach |
| `func_006448B0` | `game` 006448B0 | 177 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_0058C9F0` | `game` 0058C9F0 | 179 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Char\_StartMotionIfNew, Sound\_StartFromBank, Actor\_AdvanceMotionTracks |
| `func_0063FE30` | `game` 0063FE30 | 179 | [player_15.c](../../src/game/player/player_15.c) | Called by Char\_ResetForRoomChange. Calls Char\_SaveStart, Char\_StartMotion, Actor\_SetTrackRestartMarks |
| `actor_action_one_state24_request_wait_and_motion_candidate` | `game` 006450E0 | 179 | [player_47_f2.c](../../src/game/player/player_47_f2.c) | Its name says: actor action one state24 request wait and motion |
| `func_005D6450` | `game` 005D6450 | 180 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Actor\_ChangeMotionSlow, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_0058CCC0` | `game` 0058CCC0 | 184 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Char\_StartMotionIfNew, Actor\_SetTrackRestartMarks, test\_actor\_target\_floor\_bit\_clear |
| `func_00655A30` | `game` 00655A30 | 186 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls ItemActor\_FindNearestToPos, hand\_actor\_over\_to\_target, Actor\_ChangeMotion |
| `Char_UpdateFace` | `game` 005F64A0 | 188 | [draft](../../src/game/player/player.c#L1256) | Picks the face set for the character's look (costume, form or partner model), moves its hanging bones, then updates its eyes and links the face bones |
| `func_00705080` | `game` 00705080 | 188 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Actor\_AdvanceMotionTracks, Enemy\_IsInView, Enemy\_AttackIsActive |
| `func_0055DA90` | `game` 0055DA90 | 189 | [player_action_30_descriptors.c](../../src/game/player/player_action_30_descriptors.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `func_0058BF60` | `game` 0058BF60 | 189 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Char\_StartMotionIfNew, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_006541C0` | `game` 006541C0 | 189 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Enemy\_UpdateTargetRelation, Enemy\_OnHit, Enemy\_SendChangedMessage |
| `func_00659990` | `game` 00659990 | 189 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Enemy\_ApplyHitDamage, Knockback\_StartRandomPair |
| `func_00634F40` | `game` 00634F40 | 190 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by Char\_UpdateHeadLook |
| `func_006F61C0` | `game` 006F61C0 | 190 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Crow\_SetMotionCopyF2, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_006F55A0` | `game` 006F55A0 | 191 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Enemy\_EnterActionStep, Crow\_SetMotionCopyF2, Actor\_SetTrackRestartMarks |
| `func_0070D230` | `game` 0070D230 | 193 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Enemy\_SendChangedMessage, spawn\_scaled\_effect\_by\_table, func\_0070E6D0 |
| `bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta` | `game` 0055F170 | 194 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Its name says: bind primary whole model motion with frame blend flags and initial root delta |
| `func_0060A650` | `game` 0060A650 | 194 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `Char_CheckActionButton` | `game` 00624020 | 194 | [the other game's C](../../src/game/player/movement/action_checks.c#L1330) | The confirm button's requests when the character may act: a reaction pending ends the checks; online, a request to a nearby character (Char\_PickPlayerToHelp); a zone action (Char\_DoZoneAction); a ... |
| `func_00647960` | `game` 00647960 | 194 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00609F20` | `game` 00609F20 | 195 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_GetLinked, Char\_ChangeHealthIfOurs, Char\_TakeMotionChange |
| `actor_action_one_state2e_motion_gate_and_bd0_handshake_candidate` | `game` 00647650 | 195 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Its name says: actor action one state2e motion gate and bd0 handshake |
| `func_006FF250` | `game` 006FF250 | 195 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Actor\_ClearTrackRestartMarks, Actor\_AdvanceMotionTracks, Enemy\_IsInView |
| `func_00708040` | `game` 00708040 | 195 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Enemy\_RunHitReaction, Player\_CountHit, EvFlag\_PutAsOurs |
| `func_00701BF0` | `game` 00701BF0 | 196 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Enemy\_RunHitReaction, Player\_CountHit, EvFlag\_PutAsOurs |
| `func_0070DA60` | `game` 0070DA60 | 196 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by Enemy\_PlayThenFinish, func\_0070BA50, func\_0070BB10. Calls Enemy\_CheckDeathOrHit, Enemy\_ChooseApproachStep, Npc\_MayInteractWith |
| `func_005D4540` | `game` 005D4540 | 197 | [action_step_starts.c](../../src/game/player/commands/action_step_starts.c) | Calls PlayerFlag\_Put, Enemy\_UpdateTargetRelation, Enemy\_DecayKnockDown |
| `func_0058D2D0` | `game` 0058D2D0 | 198 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by Enemy\_StepSubmerge, func\_0058BA50, func\_0058BB30. Calls Enemy\_ResetToIdle, Npc\_MayInteractWith, func\_0058D640 |
| `func_0063E650` | `game` 0063E650 | 200 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by nudge\_actor\_by\_surface\_offset. Calls GridRecord\_GetPosition, Dir\_ToBits |
| `func_0070D670` | `game` 0070D670 | 200 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Enemy\_SendChangedMessage, EvFlag\_PutAsOurs, func\_0070E890 |
| `MotEvent_Effect` | `game` 0056B150 | 202 | [draft](../../src/game/player/motion_events/motion_events_footsteps_and_sounds.c#L154) | A hit or effect at a frame of the players' motion events |
| `func_00607310` | `game` 00607310 | 203 | [push_and_scripted_twins_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_twins_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_00632420` | `game` 00632420 | 205 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by Char\_PickAimTarget |
| `func_005798A0` | `game` 005798A0 | 207 | [player_38_f2.c](../../src/game/player/player_38_f2.c) | Calls Char\_StartMotionOnTrack, Actor\_BlendTracks, Actor\_SetTrackRestartMarks |
| `func_00629A80` | `game` 00629A80 | 208 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Enemy\_MeasureTargetDistance, heading\_to\_target\_aligned, Enemy\_DecayKnockDown |
| `func_006F23F0` | `game` 006F23F0 | 209 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Called by func\_006F2740. Calls build\_previous\_current\_next\_route\_node, sample\_route\_point\_with\_random\_xz\_jitter\_and\_endpoint\_result\_candidate, EnemySet\_MoveAndTell |
| `func_00639F40` | `game` 00639F40 | 212 | [player.c](../../src/game/player/player.c) | Called by Players\_AfterUpdate, Actors\_UpdateInOurRoom. Calls Coll\_GetFloorHeight, Char\_SaveStart |
| `func_00647EA0` | `game` 00647EA0 | 212 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_0063BEF0` | `game` 0063BEF0 | 213 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_00617530, func\_00617CA0, func\_00618BA0. Calls Player\_StartVibration, show\_virus\_meter, Char\_ChangeHealthIfOurs |
| `func_0070CA10` | `game` 0070CA10 | 213 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls test\_actor\_target\_floor\_bit\_clear, Enemy\_CheckDeathOrHit, func\_0070DA60 |
| `func_00603ED0` | `game` 00603ED0 | 216 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_SaveStart, Char\_StartMotion, Actor\_SetTrackRestartMarks |
| `blend_six_face_matrix_banks_and_rebuild_basis_candidate` | `game` 006533C0 | 217 | [player_3.c](../../src/game/player/player_3.c) | Its name says: blend six face matrix banks and rebuild basis |
| `func_006985B0` | `game` 006985B0 | 218 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Enemy\_GetPlayerDistance, Enemy\_UpdatePlayerInterest, Caterpillar\_IsInPlay |
| `func_006FE8B0` | `game` 006FE8B0 | 218 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Enemy\_PickTarget, Nav\_NeighbourToward, Actor\_AdvanceMotionTracks |
| `func_007031F0` | `game` 007031F0 | 219 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_006FDE40. Calls Enemy\_IsHiddenFromPlayer, Coll\_IsBlockedOnGrid0, Model\_SetBoneAngles |
| `func_007092A0` | `game` 007092A0 | 219 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_00703AB0. Calls Enemy\_IsHiddenFromPlayer, Coll\_IsBlockedOnGrid0, Model\_SetBoneAngles |
| `func_005D6840` | `game` 005D6840 | 220 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Actor\_ChangeMotionSlow, Actor\_SetTrackRestartMarks, S16\_ClampAbs |
| `func_005A11B0` | `game` 005A11B0 | 221 | [hurt_die_from_attack_f2.c](../../src/game/player/hurt/hurt_die_from_attack_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_Get |
| `func_00705BD0` | `game` 00705BD0 | 221 | [player_near_misses_f2.c](../../src/game/player/player_near_misses_f2.c) | Calls Enemy\_IsRunByThisMachine, Enemy\_PickTarget, Enemy\_IsInView |
| `func_00709870` | `game` 00709870 | 221 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Motion\_PassesFrame, Effect\_StartScaledAndTinted, func\_00709C60 |
| `func_00658700` | `game` 00658700 | 222 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Enemy\_UpdatePlayerInterest, Enemy\_SendChangedMessage, Epp\_LookUpRespawnPoint |
| `service_action_five_secondary_one_two_metric_and_extended_recovery_states` | `game` 00568200 | 225 | [struggle_f2.c](../../src/game/player/struggle/struggle_f2.c) | Its name says: service action five secondary one two metric and extended recovery states |
| `probe_oriented_lateral_segment_and_admit_turn_on_height_or_missing_contact_candidate` | `game` 006304E0 | 225 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Its name says: probe oriented lateral segment and admit turn on height or missing contact |
| `func_006FFD50` | `game` 006FFD50 | 225 | [player_near_misses_f2.c](../../src/game/player/player_near_misses_f2.c) | Calls Sound\_StartFromBank, Actor\_AdvanceMotionTracks, Enemy\_PickTarget |
| `func_006FB080` | `game` 006FB080 | 226 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Actor\_HasItem, Actor\_QueueReaction, Camera\_ForceRoomCamera |
| `func_006FC580` | `game` 006FC580 | 226 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Called by func\_006FC2D0 |
| `func_007046E0` | `game` 007046E0 | 227 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Enemy\_PickTarget, Nav\_NeighbourToward, Actor\_AdvanceMotionTracks |
| `func_006516C0` | `game` 006516C0 | 228 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0065CCD0` | `game` 0065CCD0 | 228 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Calls EvFlag\_Set, EvFlag\_Clear, FlagWord\_Set |
| `func_00661AF0` | `game` 00661AF0 | 228 | [player_38_f2.c](../../src/game/player/player_38_f2.c) | Called by func\_00661900. Calls Effect\_SampleTrackPose, Key\_Interpolate, Effect\_SampleTextureOffsets |
| `func_005D8620` | `game` 005D8620 | 229 | [player_20_f2.c](../../src/game/player/player_20_f2.c) | Calls Enemy\_SetSpawnSpot, Enemy\_SendChangedMessage, EvFlag\_PutAsOurs |
| `func_0070EC30` | `game` 0070EC30 | 230 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_0070B4E0. Calls advance\_track\_and\_extract\_motion, Char\_IsOutOfGame, Enemy\_GetPlayerDistance |
| `func_006FB410` | `game` 006FB410 | 232 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Actor\_HasItem, Actor\_QueueReaction, Camera\_ForceRoomCamera |
| `func_005EA8B0` | `game` 005F7A10 | 233 | [player.c](../../src/game/player/player.c) | Calls Enemy\_PlaySoundAtFrame |
| `transition_substates_0f_10_34_from_selector_gates_candidate` | `game` 00624940 | 233 | [step_check_chains.c](../../src/game/player/movement/step_check_chains.c) | Its name says: transition substates 0f 10 34 from selector gates |
| `f2_func_0065ACF0` | `game` 0065ACF0 | 236 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Called by func\_006541C0. Calls Coll\_GetFloorHeight |
| `Players_AfterUpdate` | `game` 0063F040 | 238 | [draft](../../src/game/player/player_room_start.c#L533) | Once a frame, after the players' update: their motions, and the play record |
| `func_006FD9D0` | `game` 006FD9D0 | 239 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls bind\_model\_slot\_to\_pose |
| `func_005D99E0` | `game` 005D99E0 | 241 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_005D4540. Calls Enemy\_FindAttacker, Player\_ClearFrameCounterD2C, Enemy\_ApplyHitDamage |
| `func_005F8070` | `game` 005F8070 | 243 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Enemy\_MeasureTargetDistance, Licker\_GetHeadingToPoint, Enemy\_DecayKnockDown |
| `func_005F8440` | `game` 005F8440 | 243 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Licker\_ProbeSurfaces, Quat\_AlignToAxis, Licker\_ClearLookHistory |
| `func_00655070` | `game` 00655070 | 243 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Actor\_ChangeMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_007056D0` | `game` 007056D0 | 244 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Enemy\_PickTarget, Actor\_AdvanceMotionTracks, notice\_if\_run\_by\_this\_machine |
| `func_00638F60` | `game` 00638F60 | 245 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Called by Player\_Step |
| `func_006FBAE0` | `game` 006FBAE0 | 248 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Job\_Clear, create\_callback\_task, resolve\_resource\_byte\_id\_table32 |
| `func_006F7B90` | `game` 006F7B90 | 250 | [player_41_f2.c](../../src/game/player/player_41_f2.c) | Calls bind\_model\_slot\_to\_pose, Model\_ClearSlotFlag, Task\_Free |
| `func_005D8FC0` | `game` 005D8FC0 | 253 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_005D5920, f2\_func\_005D6060, func\_005D8CF0. Calls Npc\_MayInteractWith, Actor\_SetAction |
| `actor_action_one_states43_66_offset_motion2021_recovery_candidate` | `game` 00647090 | 253 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one states43 66 offset motion2021 recovery |
| `f2_func_0060DD80` | `game` 0060DD80 | 254 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0063DA40` | `game` 0063DA40 | 255 | [player.c](../../src/game/player/player.c) | Called by update\_options\_screen. Calls ItemSlot\_ClearReservations, Grid\_ResetPush, Char\_Heal |
| `func_00544990` | `game` 00544990 | 257 | [player_15.c](../../src/game/player/player_15.c) | Called by func\_0054A040. Calls trace\_contact\_surface, Grid\_FirstTriangleHit, Coll\_PutOnFloor |
| `Npc_FindWantedTarget` | `game` 00600040 | 258 | [the other game's C](../../src/game/player/commands/commands_npc_conversation.c#L138) | Finds what the NPC looks for (0xFCD's way, 0xFF6) into 0x1024: 0 the player numbered, 1 the character, 2 the NPC of that model, 3 the thing of that kind, 4/5 the nearest/farthest player in its room ... |
| `func_005F7600` | `game` 005F7600 | 259 | [player.c](../../src/game/player/player.c) | Called by Char\_UpdateFace. Calls hit\_cap\_pk, Coll\_SphereCapsule |
| `func_00631EE0` | `game` 00631EE0 | 259 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Called by update\_held\_item. Calls Player\_StartVibration, Light\_SpawnFlash, Weapon\_SelectMotionSet |
| `func_00636CB0` | `game` 00636CB0 | 259 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Called by consume\_actor\_content\_one\_nine\_eight\_with\_parameterized\_instance\_paths\_candidate. Calls Item\_GetWeaponKind |
| `actor_action_one_state3a_contact_bounded_root_compensation_candidate` | `game` 0064D1A0 | 261 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Its name says: actor action one state3a contact bounded root compensation |
| `func_00703AB0` | `game` 00703AB0 | 261 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Enemy\_GetPlayerDistance, Enemy\_UpdatePlayerInterest, Enemy\_DecayKnockDown |
| `func_00707A70` | `game` 00707A70 | 261 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Char\_StartDoorOrPose, Switch\_GetStatus, Actor\_ClearTrackRestartMarks |
| `func_0060E6C0` | `game` 0060E6C0 | 265 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_006FF7F0` | `game` 006FF7F0 | 265 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Enemy\_PickTarget, Actor\_AdvanceMotionTracks, notice\_if\_run\_by\_this\_machine |
| `f2_func_006567C0` | `game` 006567C0 | 266 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Actor\_ChangeMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_0062C280` | `game` 0062C280 | 268 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Scissortail\_StartMotion, Actor\_AdvanceMotionTracks, Actor\_SetTrackRestartMarks |
| `func_0070E070` | `game` 0070E070 | 269 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Called by func\_0070B4E0. Calls Enemy\_FindAttacker, Knockback\_StartRandomPair, Enemy\_ApplyHitDamage |
| `func_00646040` | `game` 00646040 | 271 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_006544C0` | `game` 006544C0 | 272 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Boss\_NearestMarkerLine, EvFlag\_PutAsOurs, Actor\_RestartMotion |
| `func_006FE190` | `game` 006FE190 | 273 | [player_30_f2.c](../../src/game/player/player_30_f2.c) | Calls Enemy\_FindFirstPlayerInPlay, Actor\_ClearTrackRestartMarks, func\_00701F10 |
| `func_006555E0` | `game` 006555E0 | 275 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls ItemActor\_FindNearestToPos, hand\_actor\_over\_to\_target, Actor\_ChangeMotion |
| `func_0060F300` | `game` 0060F300 | 276 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Called by func\_00608D70. Calls Char\_GetLinked |
| `func_00569EB0` | `game` 00569EB0 | 286 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Actor\_PlayMotionOnAllTracks, Actor\_SetTrackRestartMarks, create\_callback\_task |
| `func_00554C20` | `game` 00554C20 | 289 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate` | `game` 00643D20 | 290 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Its name says: actor action one state5f anchor motion and model root compensation |
| `func_0070CD70` | `game` 0070CD70 | 291 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Motion\_PassesFrame, func\_0070E6D0, func\_0070E890 |
| `func_00711470` | `game` 00711470 | 293 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Actor\_QueueReaction, Prompt\_StartChoice, update\_code\_menu\_glyphs |
| `func_005D5920` | `game` 005D5920 | 295 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls Actor\_ChangeMotionSlow, Actor\_SetTrackRestartMarks, Enemy\_SendChangedMessage |
| `func_0060ABC0` | `game` 0060ABC0 | 297 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_TakeMotionChange, or\_primary\_motion\_track\_flags\_82, Char\_StartMotionRef |
| `func_00706A10` | `game` 00706A10 | 297 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Switch\_GetStatus, Actor\_ClearTrackRestartMarks, Switch\_SetUpFromZone |
| `func_00629DC0` | `game` 00629DC0 | 298 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Scissortail\_ProbeNearestWall, Quat\_AlignToAxis, Coll\_GetFloorHeight |
| `func_0062BDD0` | `game` 0062BDD0 | 298 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Scissortail\_StartMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `Char_UpdateBleedPoison` | `game` 00633C30 | 298 | [the other game's C](../../src/game/player/player.c#L1490) | Bleeding (0xBA0 & 1: 1 damage every 20 frames) and poison (& 2: 5 every 60, for a random 40-150 seconds, then it wears off), while above 1 health; 0x18 cleared while alive |
| `func_006E84A0` | `game` 006E84A0 | 300 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Enemy\_ApplyKillCreditMsg4, Enemy\_ApplyHealthMsg8, Enemy\_ApplySetTimerMsg9 |
| `func_00561240` | `game` 00561240 | 301 | [player_3.c](../../src/game/player/player_3.c) | Calls Grid\_ShortenSegment, Grid\_FirstTriangleHit, Effect\_Free |
| `func_0070F340` | `game` 0070F340 | 302 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_0070B4E0. Calls advance\_track\_and\_extract\_motion, Enemy\_SendChangedMessage, func\_0070E4B0 |
| `func_00556720` | `game` 00556720 | 303 | [player_f2.c](../../src/game/player/player_f2.c) | Called by Char\_StepReadyWeapon, func\_00554C20, func\_00555740. Calls Char\_CheckZonesAndIdle, Char\_TakeOutItem, Char\_GetHeldWeaponKind |
| `func_00666FE0` | `game` 00666FE0 | 303 | [player_4.c](../../src/game/player/player_4.c) | Calls Enemy\_GetPlayerDistance, Enemy\_DecayKnockDown, GMutant\_NextStaggerMotion |
| `func_006441B0` | `game` 006441B0 | 305 | [player_action_one_steps.c](../../src/game/player/player_action_one_steps.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_00604250` | `game` 00604250 | 307 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_SaveStart, Char\_StartMotion, Actor\_SetTrackRestartMarks |
| `Char_TiltToGround` | `game` 00639500 | 309 | [draft](../../src/game/player/player.c#L2143) | Tilts o to the ground under it (when 0x548 bit 0 is on; players and NPCs start it when 0xBA0 bit 3 is set): three floor heights around it give the slope, and the matrix is blended toward it by unkB90 ... |
| `func_00703EF0` | `game` 00703EF0 | 310 | [player_26_f2.c](../../src/game/player/player_26_f2.c) | Calls Enemy\_FindFirstPlayerInPlay, Actor\_ClearTrackRestartMarks, func\_00708360 |
| `func_00600A70` | `game` 00600A70 | 313 | [commands_f2.c](../../src/game/player/commands/commands_f2.c) | Called by Npc67\_EndRoute, Npc65\_EndRoute, func\_006A09D0. Calls Char\_FindPosePlace, Npc\_QueueTransitionMessage, Npc\_SetAction |
| `func_0055CD70` | `game` 0055CD70 | 314 | [player_39_f2.c](../../src/game/player/player_39_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `evaluate_timeline_pose_as_single_key_or_quadratic_position_and_degree_angles` | `game` 005444A0 | 316 | [player_15.c](../../src/game/player/player_15.c) | Its name says: evaluate timeline pose as single key or quadratic position and degree angles |
| `f2_func_006482D0` | `game` 006482D0 | 318 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, or\_primary\_motion\_track\_flags\_82 |
| `func_006A3FA0` | `game` 006A3FA0 | 320 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0060C370` | `game` 0060C370 | 325 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Player\_SetHealthClass |
| `func_00662DC0` | `game` 00662DC0 | 325 | [player_3.c](../../src/game/player/player_3.c) | Called by Room\_FinishLoading. Calls Npc\_IsRecordModelLoaded, Npc\_NewFromModel, Room\_RegisterActor |
| `Char_GetTurnSpeed` | `game` 00632DA0 | 326 | [draft](../../src/game/player/player.c#L3711) | How fast the character turns this frame (0x10000 a turn): by its action, condition and weapon, doubled at 30 fps; while aiming (0xBA0 & 0x2000) scaled by how far it has to turn |
| `Char_CheckObstacle` | `game` 00623720 | 327 | [draft](../../src/game/player/movement/action_checks.c#L275) | Looks at what is ahead with Char\_ProbeAhead (55 ahead, 75 when the condition is danger, behind when backing away) |
| `func_0062B8A0` | `game` 0062B8A0 | 332 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Calls Scissortail\_StartMotion, Actor\_SetTrackRestartMarks, Sound\_StartFromBank |
| `func_006427B0` | `game` 006427B0 | 333 | [player.c](../../src/game/player/player.c) | Called by Char\_StepToDoorSpot. Calls Char\_StartMotion, Char\_GetMotionRef, Char\_UnpackMotionRef |
| `func_0064CC50` | `game` 0064CC50 | 340 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StepToDoorSpot |
| `func_00653900` | `game` 00653900 | 342 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls or\_primary\_motion\_track\_flags\_82, start\_motion\_on\_all\_tracks\_set\_two, Actor\_SetTrackRestartMarks |
| `func_0060BE10` | `game` 0060BE10 | 344 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Char\_IsAheadClear, Char\_SaveStart |
| `func_006487D0` | `game` 006487D0 | 344 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0063F060` | `game` 00645860 | 347 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_SetStopStatus |
| `func_005A23B0` | `game` 005A23B0 | 349 | [shove_copies_f2.c](../../src/game/player/hurt/shove_copies_f2.c) | Called by func\_0059D250. Calls Char\_TakeMotionChange, Char\_SaveStart, set\_head\_node\_height\_by\_mode |
| `func_0064D5C0` | `game` 0064D5C0 | 351 | [player_34_f2.c](../../src/game/player/player_34_f2.c) | Calls Char\_GetHeldWeaponKind, Char\_TakeMotionChange, Char\_SaveStart |
| `Coll_SphereCapsule` | `game` 005F7070 | 353 | [draft](../../src/game/player/player.c#L1041) | Whether a sphere at p of radius r touches capsule c; if so out is where p is pushed out to (c's radius from its axis, or from the end it is past) |
| `func_0060B880` | `game` 0060B880 | 353 | [push_and_scripted_f2.c](../../src/game/player/push_and_scripted/push_and_scripted_f2.c) | Calls Char\_TakeMotionChange, Grid\_AddStander, Char\_SaveStart |
| `Npc_SendActionToOthers` | `game` 00663D10 | 356 | [the other game's C](../../src/game/player/player_4.c#L1113) | Sends an NPC's state (kinds 0-7) to the other players, keeping its gNpcRecords record up to date |
| `func_005D4860` | `game` 005D4860 | 372 | [action_step_starts.c](../../src/game/player/commands/action_step_starts.c) | Calls EvFlag\_PutAsOurs, Enemy\_SendChangedMessage, Enemy\_RollStepTimer |
| `func_00702C10` | `game` 00702C10 | 373 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Called by func\_00701BF0. Calls Char\_FindFloor, Actor\_RotateVector |
| `Char_StepDoor` | `game` 006434F0 | 376 | [draft](../../src/game/player/player.c#L4738) | Going through a door (Zone\_StepDoor set it up): (0) stands where it should, (1-3) Char\_StepToDoorSpot until (4) the door motion (D\_006E78F0 by unkAB9), (5) its root moves start, (6) until the door ... |
| `Char_CheckTurn` | `game` 00622BE0 | 389 | [the other game's C](../../src/game/player/movement/action_checks.c#L541) | Starts a turn from the turn buttons (8 turns left, 4 right) with the entries of step set `set`. Standing: turns while a button is held |
| `func_0055BF00` | `game` 0055BF00 | 390 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006F3B10` | `game` 006F3B10 | 391 | [player_28_f2.c](../../src/game/player/player_28_f2.c) | Calls Actor\_AdvanceMotionTracks, Enemy\_PickTarget, Crow\_SetMotionCopyF2 |
| `func_00651A50` | `game` 00651A50 | 395 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `instantiate_table_driven_render_effect_or_delayed_effect_spawner` | `game` 00661170 | 396 | [player_near_misses_f2.c](../../src/game/player/player_near_misses_f2.c) | Its name says: instantiate table driven render effect or delayed effect spawner |
| `func_005CAB40` | `game` 005CAB40 | 403 | [player_action_30_descriptors.c](../../src/game/player/player_action_30_descriptors.c) | Called by func\_00694970. Calls TalkCond\_TimerRunning, TalkCond\_TimerValue, TalkCond\_HasItem |
| `func_006098B0` | `game` 006098B0 | 411 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_GetLinked, Char\_SaveStart, Char\_StartMotion |
| `construct_actor_state_message_by_opcode_and_update_snapshot_candidate` | `game` 006E7E20 | 414 | [player_36_f2.c](../../src/game/player/player_36_f2.c) | Its name says: construct actor state message by opcode and update snapshot |
| `func_00652080` | `game` 00652080 | 416 | [player_start_action_steps.c](../../src/game/player/player_start_action_steps.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006643E0` | `game` 006643E0 | 428 | [player_4.c](../../src/game/player/player_4.c) | Calls Char\_SetPushTo |
| `Face_UpdateEyes` | `game` 005F6790 | 444 | [draft](../../src/game/player/player.c#L863) | Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its motion and drifting (0xE58), within its limits |
| `func_00628FB0` | `game` 00628FB0 | 446 | [player_37_f2.c](../../src/game/player/player_37_f2.c) | Calls Light\_SpawnActionFlash, create\_orange\_light\_task, Eff\_SampleChildTrack |
| `func_0059EB90` | `game` 0059EB90 | 458 | [hurt_step_dead.c](../../src/game/player/hurt/hurt_step_dead.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, Coll\_GetFloorHeight |
| `func_007062D0` | `game` 007062D0 | 463 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Npc\_IsInSpecialMotion2, Enemy\_IsInView, Actor\_AdvanceMotionTracks |
| `func_00706EC0` | `game` 00706EC0 | 464 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Npc\_IsInSpecialMotion2, Enemy\_IsInView, Actor\_AdvanceMotionTracks |
| `func_00700430` | `game` 00700430 | 465 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Npc\_IsInSpecialMotion, Enemy\_IsInView, Actor\_AdvanceMotionTracks |
| `func_00646710` | `game` 00646710 | 466 | [player_3.c](../../src/game/player/player_3.c) | Calls Char\_TakeMotionChange, Player\_SetHealthClass, Char\_SaveStart |
| `func_00700D00` | `game` 00700D00 | 466 | [player_9_f2.c](../../src/game/player/player_9_f2.c) | Calls Npc\_IsInSpecialMotion, Enemy\_IsInView, Actor\_AdvanceMotionTracks |
| `func_00608D70` | `game` 00608D70 | 489 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_GetLinked, Char\_TakeMotionChange, Char\_SaveStart |
| `Char_StepToDoorSpot` | `game` 00642CF0 | 510 | [draft](../../src/game/player/player.c#L4845) | Getting o to the spot (unkC34) and heading (unkC4C) before a door's motion (how: 0 walking, 1 ..., 2 / 3 other motions): turning on the spot if it's near (0xF2: in unk12 frames), else turning towards ... |
| `func_005A0960` | `game` 005A0960 | 531 | [hurt_die_from_attack_f2.c](../../src/game/player/hurt/hurt_die_from_attack_f2.c) | Called by func\_0059CC00. Calls Char\_TakeMotionChange, Char\_SaveStart, emit\_actor\_contact\_effect\_from\_random\_model\_node\_and\_related\_actor\_candidate |
| `func_00641F50` | `game` 00641F50 | 533 | [player.c](../../src/game/player/player.c) | Calls clear\_answer\_and\_send\_item\_message, Char\_SaveStart, Char\_SendUpdate |
| `func_00608450` | `game` 00608450 | 582 | [push_and_scripted.c](../../src/game/player/push_and_scripted/push_and_scripted.c) | Calls Char\_GetLinked, Char\_TakeMotionChange, Char\_SaveStart |
| `Char_SendUpdate` | `game` 0065D140 | 646 | [draft](../../src/game/player/player_action_30_descriptors.c#L560) | not matching: File 1: 553 instructions differ (original: 585), File 2: 722 instructions differ (original: 646) |
| `rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate` | `game` 006B3800 | 716 | [draft](../../src/game/player/player_11.c#L491) | not matching: File 1: 510 instructions differ (original: 711), File 2: 539 instructions differ (original: 716) |
| `func_00637BE0` | `game` 00637BE0 | 858 | [player.c](../../src/game/player/player.c) | Called by func\_00638990. Calls Char\_SaveStart, Char\_StartMotion, Actor\_SetTrackRestartMarks |
| `Char_UpdateHeadLook` | `game` 00635270 | 883 | [draft](../../src/game/player/player.c#L337) | Where the head looks (mode, from the caller; forced to 0 while hurt (0xBA0 0x8038), and on motions with 0x211 bits 0x18 it is taken as already done): 0 back to the motion's own turn, 1 at the nearest ... |
| `func_00602AD0` | `game` 00602AD0 | 953 | [player_f2.c](../../src/game/player/player_f2.c) | Calls Char\_GetLinked, Char\_SaveStart, Char\_CheckObstacle |
| `func_0064A8A0` | `game` 0064A8A0 | 1,098 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0065DE20` | `game` 0065DE20 | 1,359 | [player_3.c](../../src/game/player/player_3.c) | Calls Npc\_FindInUseByModel, get\_actor\_d90\_unsigned\_halfword, Actor\_StartPushTo |
| `func_00649310` | `game` 00649310 | 1,378 | [player_32_f2.c](../../src/game/player/player_32_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00664A90` | `game` 00664A90 | 2,354 | [player_4.c](../../src/game/player/player_4.c) | Calls Enemy\_PickTarget, Enemy\_PlaySoundAtFrame, Enemy\_PlaySoundAtPointAtFrame |

## Game: rooms

Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Grid_BuildBlockedGrid` | `game` 00689E90 | 33 | [the other game's C](../../src/game/rooms/objects/objects.c#L303) | Once a frame: the grid the room's solid objects block, per floor |
| `func_0055AF60` | `game` 0055AF60 | 37 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, Job\_Clear |
| `func_00714410` | `game` 00714410 | 45 | [script_job_hooks_f2.c](../../src/game/rooms/script_job_hooks_f2.c) | Nothing known yet |
| `func_00713970` | `game` 00713970 | 51 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Called by func\_00713770 |
| `Grid_GetPos` | `game` 006889F0 | 57 | [the other game's C](../../src/game/rooms/objects/objects.c#L143) | Where slot s's thing stands: the room's origin plus its cells (50 units each), centred on what it takes up |
| `func_006B2B60` | `game` 006B2B60 | 67 | [enemy_set_routes_f2.c](../../src/game/rooms/enemy_set_routes_f2.c) | Called by func\_006B2460. Calls get\_enemy\_type\_route\_value, EnemySet\_RouteWaitValue, Route\_Word3BitSet |
| `func_00714650` | `game` 00714650 | 68 | [script_job_hooks_f2.c](../../src/game/rooms/script_job_hooks_f2.c) | Calls Job\_Clear, PlayerFlag\_Put |
| `f2_func_0068B150` | `game` 0068B150 | 72 | [grid_occupants_f2.c](../../src/game/rooms/objects/grid_occupants_f2.c) | Called by Char\_CheckObstacle, Char\_IsAheadClear, Players\_Update. Calls world\_position\_to\_grid\_cell, Grid\_FindOccupant, func\_0068B270 |
| `func_0070B170` | `game` 0070B170 | 77 | [enemy_set_routes_f2.c](../../src/game/rooms/enemy_set_routes_f2.c) | Calls Task\_Free, func\_005AAE20 |
| `Grid_GetPushStatus` | `game` 0068B920 | 83 | [draft](../../src/game/rooms/objects/objects_f2.c#L426) | Tells how a room object record can be used by the given actor: 1 when it is free or flagged 0x10, 2 to 6 by its flags, the side the actor faces and the slot tests, 0 when usable |
| `func_005598F0` | `game` 005598F0 | 93 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls Camera\_ForceRoomCamera, Prompt\_ShowMessage, Job\_Clear |
| `func_00559A70` | `game` 00559A70 | 93 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls Camera\_ForceRoomCamera, Prompt\_ShowMessage, Job\_Clear |
| `f2_func_00559DB0` | `game` 00559DB0 | 93 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls Camera\_ForceRoomCamera, Prompt\_ShowMessage, Job\_Clear |
| `func_00689620` | `game` 00689620 | 94 | [grid_footprint_f2.c](../../src/game/rooms/objects/grid_footprint_f2.c) | Called by func\_00688950. Calls Grid\_GetFootprintCorners, Zone\_Free, create\_active\_type81\_proxy |
| `func_005CDEB0` | `game` 005CDEB0 | 95 | [rooms_route_search.c](../../src/game/rooms/rooms_route_search.c) | Called by func\_006B2B60. Calls Route\_FindNodeList, search\_room\_route |
| `func_0068B700` | `game` 0068B700 | 95 | [objects_f2.c](../../src/game/rooms/objects/objects_f2.c) | Nothing known yet |
| `filter_collision_record_by_type_masks` | `game` 005F3070 | 96 | [draft](../../src/game/rooms/collision/collision.c#L169) | Whether triangle t counts: its kind (low byte) is one of the bits of want's low half, its flags (high half) meet want's, it isn't one of skip's kinds or flags nor switched off (gCollGrids.unk40[0]), ... |
| `func_007144D0` | `game` 007144D0 | 96 | [script_job_hooks_f2.c](../../src/game/rooms/script_job_hooks_f2.c) | Calls Effect\_SpawnStandard |
| `func_00559740` | `game` 00559740 | 106 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls Camera\_ForceRoomCamera, Actor\_QueueReaction, set\_control\_gate\_4bae8d |
| `f2_func_005F54D0` | `game` 005F54D0 | 110 | [collision.c](../../src/game/rooms/collision/collision.c) | Called by Grid\_AddCollision |
| `f2_func_00559BF0` | `game` 00559BF0 | 111 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls Camera\_ForceRoomCamera, Prompt\_ShowMessage, Job\_Clear |
| `func_0068C650` | `game` 0068C650 | 114 | [grid_occupants_f2.c](../../src/game/rooms/objects/grid_occupants_f2.c) | Called by Pos\_AdjustForFloorBand. Calls f2\_func\_0068B150 |
| `func_00559F30` | `game` 00559F30 | 117 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls Camera\_ForceRoomCamera, Actor\_QueueReaction, Prompt\_ShowMessage |
| `func_00713770` | `game` 00713770 | 127 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls bind\_model\_slot\_to\_pose, func\_00713970 |
| `Switch_StartFromZone` | `game` 00691910 | 131 | [draft](../../src/game/rooms/rooms_route_cursor.c#L489) | Starts switch n (when the room has it) as its zone says |
| `classify_segment_plane_crossing` | `game` 005F25F0 | 133 | [draft](../../src/game/rooms/collision/collision.c#L539) | Where sweep s crosses the plane through p with normal n (out): 1 when it starts behind it and ends in front, 2 the other way round; 0 when it doesn't cross (or stays on it) |
| `func_0055AD20` | `game` 0055AD20 | 141 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls EvFlag\_PutAsOurs, Job\_Clear, func\_005B2C80 |
| `sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate` | `game` 005CE240 | 143 | [rooms_route_search.c](../../src/game/rooms/rooms_route_search.c) | Its name says: sample route point with random xz jitter and endpoint result |
| `f2_func_0068A170` | `game` 0068A170 | 144 | [objects_f2.c](../../src/game/rooms/objects/objects_f2.c) | Called by func\_00689F20. Calls Grid\_UpdatePositionRecord, func\_0068C420 |
| `func_0055B000` | `game` 0055B000 | 145 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls Camera\_ForceRoomCamera, Actor\_QueueReaction, Prompt\_ShowMessage |
| `func_00689F20` | `game` 00689F20 | 146 | [objects_f2.c](../../src/game/rooms/objects/objects_f2.c) | Calls Grid\_GetFootprintCorners, send\_local\_player\_actor\_full\_or\_auxiliary\_state\_event\_candidate, Grid\_GetSideAreaQuads |
| `func_0068BF70` | `game` 0068BF70 | 157 | [world_position_to_grid_cell_f2.c](../../src/game/rooms/objects/world_position_to_grid_cell_f2.c) | Called by func\_006487D0. Calls Grid\_GetPos |
| `Coll_PushOutVector` | `game` 005F5160 | 163 | [draft](../../src/game/rooms/collision/collision.c#L747) | The push off wall touch i for sweep s, into out (1; 0 when there is none): a face's out along its normal from the touch, an edge's away from the edge point; either as far as the sphere's centre then ... |
| `func_0055AA30` | `game` 0055AA30 | 186 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls Prompt\_StartChoice, Prompt\_ShowMessageAndConfirm, Actor\_QueueReaction |
| `set_door_slot_pose_from_first_key` | `game` 00690B30 | 192 | [draft](../../src/game/rooms/door_slot_motion_f2.c#L39) | Sets a door slot's pose from the first segment of its curve at the slot's time, without stepping the slot: the model slot's matrix is turned, slid or lifted by the curve's value, as the slot's mode ... |
| `func_0070AE60` | `game` 0070AE60 | 194 | [enemy_set_routes_f2.c](../../src/game/rooms/enemy_set_routes_f2.c) | Calls bind\_model\_slot\_to\_pose, Model\_ClearSlotFlag, Task\_Free |
| `func_0055A110` | `game` 0055A110 | 214 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls Camera\_ForceRoomCamera, Prompt\_StartChoice, Prompt\_ShowMessageAndConfirm |
| `func_00689A90` | `game` 00689A90 | 254 | [objects_f2.c](../../src/game/rooms/objects/objects_f2.c) | Called by Grid\_IsSideFree. Calls RoomGrid\_Rebuild, world\_position\_to\_grid\_cell |
| `select_top_two_eligible_lights` | `game` 0068EB50 | 274 | [draft](../../src/game/rooms/lights/lights.c#L642) | The two strongest lights of the second set at p (of the group, or any with 0) become the characters' other two lights (Scene b[1], b[2]); kind 0 lights over D\_00239CE0 count 0.5, kind 4 1, kind 2 ... |
| `func_006900C0` | `game` 006900C0 | 279 | [lights.c](../../src/game/rooms/lights/lights.c) | Calls interpolate\_key\_pairs\_and\_mark\_end, func\_00567520 |
| `Switch_RunAnimation` | `game` 00690680 | 297 | [draft](../../src/game/rooms/rooms_route_cursor.c#L341) | Runs switch i's animation: its matrix is its model's, turned or moved by the keyframed value as its kind (unkA) says, once or twice a frame (gOptions.unkC) |
| `func_006B2460` | `game` 006B2460 | 297 | [rooms_route_lists.c](../../src/game/rooms/rooms_route_lists.c) | Called by run\_underbelly\_enemy\_set\_operation, run\_desperate\_times\_enemy\_set\_operation, func\_00545410. Calls EnemySet\_FindRouteList, test\_record\_byte44\_equals\_one, ... |
| `Lights_Init` | `game` 0068C820 | 341 | [draft](../../src/game/rooms/lights/lights.c#L77) | 58 of 325 words differ: the same stores and values, but the compiler schedules the constant loads (0x4304, 0x6F9 as float) and the colour stores in a different order |
| `func_0055A470` | `game` 0055A470 | 365 | [scenario_room_tasks_f2.c](../../src/game/rooms/scenario_room_tasks_f2.c) | Calls Actor\_QueueReaction, Prompt\_ShowMessage, PlayerFlag\_Put |
| `Grid_AddCollision` | `game` 0068A430 | 387 | [the other game's C](../../src/game/rooms/objects/objects.c#L231) | Slot s's box (its cells, at least 300 units high unless it has side areas) as collision walls; a side with something within 90 units in front of it is pushed out by that much |
| `Coll_SweepSphereContacts` | `game` 005F33D0 | 427 | [draft](../../src/game/rooms/collision/collision.c#L401) | A sphere of radius r moving from from to to against the walls (the triangles of the four cells round to, then the objects' own) that filter\_collision\_record\_by\_type\_masks says count for want, skip ... |
| `func_0068F4A0` | `game` 0068F4A0 | 451 | [lights_drafts_f2.c](../../src/game/rooms/lights/lights_drafts_f2.c) | Called by func\_005C1F60. Calls find\_floor\_with\_local\_scratch |
| `Coll_SphereVsTriangle` | `game` 005F3A80 | 507 | [draft](../../src/game/rooms/collision/collision.c#L624) | Whether sweep s touches triangle t (from its front): noted in D\_0070EE50 on (the plane at the sphere, or where the move crosses it; then the nearest point of an edge when that isn't in the triangle) |
| `Coll_ResolveHits` | `game` 005F4270 | 954 | [draft](../../src/game/rooms/collision/collision.c#L875) | Turns this frame's wall touches (D\_0070EE50 on) into one push for sweep s, added to push (no longer than D\_00239E70 of the move): faces each push; edges only when no face already covers them (the ... |

## Game: scripts

The scripts that run a room's events.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Script_SetPlayerRow` | `game` 0066E770 | 33 | [draft](../../src/game/scripts/scripts_f2.c#L484) | Script op: for each player whose byte at 0xBB0 equals the op's byte at +0, records the op's bytes at +4 and +8 in that player's row and, when the player's kind equals the local player, sets a flag |
| `Script_Update` | `game` 0066BD40 | 34 | [the other game's C](../../src/game/scripts/scripts_room_script_load.c#L247) | Each frame: the delayed flags, thread 0, Room\_ClearTextureAnimations, thread 1, then the zones of kind 11 |
| `Script_RemoveNpc` | `game` 0066EF90 | 38 | [draft](../../src/game/scripts/scripts_f2.c#L550) | Script op: finds the room entity table entry whose id equals the op's first word (remapped through gRoomNpcIds from 200 up) and unregisters it |
| `func_006D2460` | `game` 006D2460 | 38 | [tick_actor_follow_target_f2.c](../../src/game/scripts/tick_actor_follow_target_f2.c) | Called by func\_006D16C0, func\_006D1C90. Calls Char\_IsOutOfGame |
| `func_00671450` | `game` 00671450 | 44 | [draft](../../src/game/scripts/scripts_f2.c#L720) | Script op: copies one halfword into the table at D\_004776E0, taken from the table at D\_007253B0 for values below 100 or from the scenario block otherwise; always returns 0 |
| `func_006E4F50` | `game` 006E4F50 | 54 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls PlayerFlag\_Put, Job\_Clear |
| `func_006E4390` | `game` 006E4390 | 59 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Effect\_SpawnTurned5CAndBurst, Effect\_StartTurnedDelayed, Job\_Clear |
| `func_006E4290` | `game` 006E4290 | 63 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Effect\_SpawnWithCounter, Job\_Clear, func\_005B1210 |
| `Enemy_RecoverFromHit` | `game` 006DDEA0 | 68 | [the other game's C](../../src/game/scripts/scripts_enemy_motion_change.c#L26) | Thanatos\_ChooseNext for another kind (start point D\_006F4D2C's second); a kind that has lost 1000 hp since unkD4E staggers (action 2-4) instead of func\_006D3A80 |
| `func_0058F440` | `game` 0058F440 | 69 | [room_script_instructions.c](../../src/game/scripts/room_script_instructions.c) | Called by render\_registered\_timer\_digits\_or\_pulsing\_status\_glyph\_candidate |
| `func_0066B860` | `game` 0066B860 | 69 | [draft](../../src/game/scripts/scripts_f2.c#L185) | Copies the stage tables into D\_0048AC10: the list ended by 0xFF at +0x20, then three groups (two header halfwords and a list ended by 0xFF each) and three lists ended by 0xFFFF; finally fills the ... |
| `func_0058F560` | `game` 0058F560 | 74 | [room_script_instructions.c](../../src/game/scripts/room_script_instructions.c) | Called by render\_registered\_timer\_digits\_or\_pulsing\_status\_glyph\_candidate |
| `func_006D91C0` | `game` 006D91C0 | 77 | [scripts_room_script_online.c](../../src/game/scripts/scripts_room_script_online.c) | Nothing known yet |
| `func_006D46B0` | `game` 006D46B0 | 78 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls Enemy\_RunHitReaction, Player\_CountHit, Thanatos\_SetMotion |
| `func_0066B720` | `game` 0066B720 | 80 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls Room\_FillCellsByDifficulty, func\_0066B860 |
| `func_006D36F0` | `game` 006DDBE0 | 80 | [the other game's C](../../src/game/scripts/scripts_10.c#L25) | Starts motion `motion` from frame start, blending by blend, with each layer's motion bank as variation set has it (D\_007092A0[set]): Thanatos\_SetMotion's steps for another kind (func\_006D3800, the ... |
| `func_006D0CA0` | `game` 006D0CA0 | 93 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Called by func\_006D0A70. Calls Enemy\_IsRunHere, Enemy\_FindNextRouteDoorPose, Thanatos\_GetRoomFloorBand |
| `func_006E6180` | `game` 006E6180 | 98 | [room_script_instructions.c](../../src/game/scripts/room_script_instructions.c) | Calls Job\_Clear |
| `func_006DB550` | `game` 006DB550 | 101 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Actor\_AdvanceMotionTracks, Enemy\_RecoverFromHit, func\_006D36F0 |
| `func_00673FC0` | `game` 00673FC0 | 104 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls ItemSlot\_NewOwned, Char\_AddExtraItem |
| `func_006E1080` | `game` 006E1080 | 106 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls resolve\_resource\_byte\_id\_table32, create\_callback\_task, install\_job |
| `func_006D6AF0` | `game` 006D6AF0 | 111 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls Effect\_Spawn54AtOffset, Light\_SpawnFollowFlash, Sound\_StartFromBank |
| `func_006D3D60` | `game` 006D3D60 | 120 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Actor\_AdvanceMotionTracks, EvFlag\_PutAsOurs, Thanatos\_SetMotion |
| `func_006E4500` | `game` 006E4500 | 123 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Camera\_ForceRoomCamera, Actor\_QueueReaction, Prompt\_ShowMessage |
| `func_006DE5B0` | `game` 006DE5B0 | 131 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Called by func\_006D9E50. Calls Enemy\_RollWaitByDifficulty, Enemy\_FindAttacker, Player\_ClearFrameCounterD2C |
| `func_006DEF70` | `game` 006DEF70 | 133 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_006D0A70` | `game` 006D0A70 | 139 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Thanatos\_SetMotion, Actor\_AdvanceMotionTracks, Enemy\_IsRunHere |
| `func_006DAB90` | `game` 006DAB90 | 139 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Called by func\_006DA660, func\_006DB550, func\_006DC560. Calls Enemy\_CanTargetPlayerF2, func\_006DE5A0 |
| `func_006E07A0` | `game` 006E07A0 | 139 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, Camera\_ForceRoomCamera |
| `func_006DD9A0` | `game` 006DD9A0 | 141 | [scripts_6.c](../../src/game/scripts/scripts_6.c) | Calls Enemy\_RunHitReaction, Player\_CountHit, Actor\_AdvanceMotionTracks |
| `func_006E4050` | `game` 006E4050 | 143 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls create\_callback\_task, resolve\_resource\_byte\_id\_table32, PlayerFlag\_Put |
| `func_006E3900` | `game` 006E3900 | 145 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls EvFlag\_PutAsOurs, Job\_Clear, func\_005B2C80 |
| `func_006E59F0` | `game` 006E59F0 | 146 | [scripts_16_f2.c](../../src/game/scripts/scripts_16_f2.c) | Calls bind\_model\_slot\_to\_pose, Model\_ClearSlotFlag, Task\_Free |
| `func_006E09D0` | `game` 006E09D0 | 147 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Camera\_ForceRoomCamera, Actor\_QueueReaction, Prompt\_ShowMessage |
| `func_006E5780` | `game` 006E5780 | 154 | [scripts_16_f2.c](../../src/game/scripts/scripts_16_f2.c) | Calls bind\_model\_slot\_to\_pose, Model\_ClearSlotFlag, Task\_Free |
| `func_006D3B60` | `game` 006DE090 | 155 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Called by func\_006DA660, func\_006DB4C0. Calls or\_primary\_motion\_track\_flags\_82, func\_006D4380, func\_006D2B30 |
| `func_006E1230` | `game` 006E1230 | 159 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Camera\_ForceRoomCamera, Actor\_QueueReaction, Prompt\_ShowMessage |
| `func_006DA2D0` | `game` 006DA2D0 | 169 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls Enemy\_FindFirstPlayerInPlay, func\_006D36F0 |
| `Script_RunForAllPlayers` | `game` 006D6FE0 | 177 | [draft](../../src/game/scripts/scripts_room_script_online.c#L129) | Runs the room script for thread t: thread 1 once per active player, from that player's room and with the event flags as they were before, then merges the flags each run set and cleared; any other ... |
| `func_006C5950` | `game` 006D5F80 | 180 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Called by Actor\_PlaceFromRoomData |
| `func_006D38B0` | `game` 006D38B0 | 181 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls PlayerFlag\_Put, Char\_StartDoorOrPose, Switch\_GetStatus |
| `func_006E3600` | `game` 006E3600 | 189 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Actor\_QueueReaction, PlayerFlag\_Put, create\_callback\_task |
| `func_006D9E50` | `game` 006D9E50 | 205 | [scripts_14_f2.c](../../src/game/scripts/scripts_14_f2.c) | Called by func\_006CE5B0. Calls Enemy\_GetPlayerDistance, Enemy\_UpdatePlayerInterest, Enemy\_DecayKnockDown |
| `task_slide_door_slot_along_z` | `game` 00692020 | 210 | [draft](../../src/game/scripts/scripts_20_f2.c#L90) | REWRITE \| 150 words off (200 vs 210) \| confidence high \| next: the original copies the matrix with 8-byte moves from a pointer pair it advances; keep the key and cue pointers in saved registers |
| `func_006D1530` | `game` 006DB930 | 210 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Actor\_AdvanceMotionTracks, Effect\_SpawnWithCounter, Enemy\_RecoverFromHit |
| `func_006D2B90` | `game` 006D2B90 | 220 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls Thanatos\_SetMotion, Actor\_AdvanceMotionTracks, Actor\_ClearTrackRestartMarks |
| `func_006DFFC0` | `game` 006DFFC0 | 224 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Camera\_ForceRoomCamera, Prompt\_StartChoice, Prompt\_ShowMessageAndConfirm |
| `func_006D27E0` | `game` 006D27E0 | 233 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls Thanatos\_SetMotion, Actor\_AdvanceMotionTracks, Actor\_ClearTrackRestartMarks |
| `func_006CED00` | `game` 006CED00 | 236 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls Enemy\_FindFirstPlayerInPlay, Thanatos\_Hide, Thanatos\_SetMotion |
| `func_006D0E80` | `game` 006D0E80 | 238 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls Thanatos\_SetMotion, Actor\_ClearTrackRestartMarks, Enemy\_IsInView |
| `func_006E14B0` | `game` 006E14B0 | 242 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Camera\_ForceRoomCamera, Actor\_QueueReaction, create\_callback\_task |
| `func_006CFE00` | `game` 006CFE00 | 248 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls Enemy\_PickTarget, Nav\_NeighbourToward, Thanatos\_ChooseNext |
| `func_006E4B50` | `game` 006E4B50 | 253 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls EvFlag\_PutAsOurs, Job\_Clear, func\_005B2C80 |
| `func_006DB080` | `game` 006DB080 | 271 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls Enemy\_PickTarget, Nav\_NeighbourToward, Actor\_AdvanceMotionTracks |
| `func_006E0C20` | `game` 006E0C20 | 277 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Camera\_ForceRoomCamera, Prompt\_StartChoice, Prompt\_ShowMessageAndConfirm |
| `func_006E46F0` | `game` 006E46F0 | 277 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Camera\_ForceRoomCamera, Prompt\_StartChoice, Prompt\_ShowMessageAndConfirm |
| `func_006E0340` | `game` 006E0340 | 279 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Camera\_ForceRoomCamera, Prompt\_StartChoice, Prompt\_ShowMessageAndConfirm |
| `func_006DC560` | `game` 006DC560 | 281 | [scripts_18_f2.c](../../src/game/scripts/scripts_18_f2.c) | Calls Enemy\_IsInView, Actor\_ClearTrackRestartMarks, or\_primary\_motion\_track\_flags\_82 |
| `func_006E3B50` | `game` 006E3B50 | 320 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Camera\_ForceRoomCamera, Prompt\_StartChoice, Prompt\_ShowMessageAndConfirm |
| `func_006DA660` | `game` 006DA660 | 330 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Calls Enemy\_PickTarget, or\_primary\_motion\_track\_flags\_82, Actor\_AdvanceMotionTracks |
| `render_registered_timer_digits_or_pulsing_status_glyph_candidate` | `game` 0058EEE0 | 341 | [room_script_instructions.c](../../src/game/scripts/room_script_instructions.c) | Its name says: render registered timer digits or pulsing status glyph |
| `func_006DC9D0` | `game` 006DC9D0 | 349 | [scripts_18_f2.c](../../src/game/scripts/scripts_18_f2.c) | Calls Enemy\_IsInView, Actor\_ClearTrackRestartMarks, or\_primary\_motion\_track\_flags\_82 |
| `func_006D16C0` | `game` 006D16C0 | 370 | [tick_actor_follow_target_f2.c](../../src/game/scripts/tick_actor_follow_target_f2.c) | Calls Enemy\_IsInView, Thanatos\_SetMotion, Actor\_ClearTrackRestartMarks |
| `func_006D01E0` | `game` 006D01E0 | 403 | [scripts_11_f2.c](../../src/game/scripts/scripts_11_f2.c) | Calls Coll\_IsBlockedOnGrid0, Nav\_NextPoint, Thanatos\_ChooseNext |
| `func_006CF660` | `game` 006CF660 | 407 | [scripts_f2.c](../../src/game/scripts/scripts_f2.c) | Calls Enemy\_IsRunHere, Enemy\_PickTarget, Thanatos\_PickSpottedAction |
| `func_006DD160` | `game` 006DD160 | 418 | [scripts_2.c](../../src/game/scripts/scripts_2.c) | Calls Actor\_AdvanceMotionTracks, Enemy\_PlayVariedSoundAtFrame, Actor\_ClearTrackRestartMarks |
| `func_006D1880` | `game` 006DBC80 | 464 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls Actor\_AdvanceMotionTracks, Enemy\_PlayVariedSoundAtFrame, Enemy\_StepToWaypoint |
| `func_006D1C90` | `game` 006D1C90 | 497 | [tick_actor_follow_target_f2.c](../../src/game/scripts/tick_actor_follow_target_f2.c) | Calls Enemy\_IsInView, Thanatos\_SetMotion, Actor\_ClearTrackRestartMarks |
| `func_006E1880` | `game` 006E1880 | 1,887 | [scripts_12_f2.c](../../src/game/scripts/scripts_12_f2.c) | Calls resolve\_resource\_byte\_id\_table32, PlayerFlag\_Put, Actor\_QueueReaction |

## Game: sound

Sound effects.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006F0C50` | `game` 006F0C50 | 66 | [enemy_motion_sounds_f2.c](../../src/game/sound/enemy_motion_sounds_f2.c) | Calls Sound\_StartFromBank, Enemy\_HasTouchedCharacter |
| `func_006F0950` | `game` 006F0950 | 76 | [enemy_motion_sounds_f2.c](../../src/game/sound/enemy_motion_sounds_f2.c) | Calls Enemy\_UpdateTargetRelation, Enemy\_DecayKnockDown, Enemy\_ResetTimersForAction |
| `func_007159C0` | `game` 007159C0 | 84 | [sound.c](../../src/game/sound/sound.c) | Calls resolve\_resource\_byte\_id\_table32, bind\_model\_slot\_to\_pose |
| `func_006F2B70` | `game` 006F2B70 | 104 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls Enemy\_UpdateTargetRelation, Enemy\_DecayKnockDown, Enemy\_InitStepTimer |
| `func_006F0A80` | `game` 006F0A80 | 115 | [enemy_motion_sounds_f2.c](../../src/game/sound/enemy_motion_sounds_f2.c) | Calls Enemy\_PlayOrContinueMotion, Enemy\_IsPointWithinRange, Actor\_SetTrackRestartMarks |
| `func_00715760` | `game` 00715760 | 150 | [sound.c](../../src/game/sound/sound.c) | Calls bind\_model\_slot\_to\_pose, PlayerFlag\_Put, Model\_ClearSlotFlag |
| `func_0060FB40` | `game` 0060FB40 | 166 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls Char\_StartMotionOnTrack, Actor\_BlendTracks, Actor\_SetTrackRestartMarks |
| `func_006F0D60` | `game` 006F0D60 | 173 | [enemy_motion_sounds_f2.c](../../src/game/sound/enemy_motion_sounds_f2.c) | Calls Enemy\_PlayOrContinueMotion, Actor\_SetTrackRestartMarks, Actor\_AdvanceMotionTracks |
| `func_006F2D10` | `game` 006F2D10 | 193 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls Char\_FindFloor, Coll\_GetFloorHeight, Crow\_SetMotionCopyF2 |
| `func_006ACEC0` | `game` 006ACEC0 | 201 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls Spider\_TraceNearestWall, Quat\_AlignToAxis, Coll\_GetFloorHeight |
| `func_006ACB10` | `game` 006ACB10 | 236 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Calls Enemy\_MeasureTargetDistance, GiantSpider\_GetYawToPoint, Enemy\_DecayKnockDown |
| `func_006F1500` | `game` 006F1500 | 237 | [enemy_motion_sounds_f2.c](../../src/game/sound/enemy_motion_sounds_f2.c) | Calls flGetHierarchySI, Nav\_NeighbourToward, Enemy\_PlayOrContinueMotion |
| `func_00715040` | `game` 00715040 | 292 | [sound_f2.c](../../src/game/sound/sound_f2.c) | Called by func\_00714B80. Calls Char\_FindItemSlot, func\_006AC490 |
| `func_006F1020` | `game` 006F1020 | 312 | [enemy_motion_sounds_f2.c](../../src/game/sound/enemy_motion_sounds_f2.c) | Calls flGetHierarchySI, Nav\_GetNodePos, Coll\_IsBlockedOnGrid0 |
| `select_interaction_response_code_from_actor_policy_and_contact_candidate` | `game` 0057A8E0 | 475 | [enemy_motion_sounds_f2.c](../../src/game/sound/enemy_motion_sounds_f2.c) | Its name says: select interaction response code from actor policy and contact |

## Game: talk

Spoken lines and when they are said.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006932F0` | `game` 006932F0 | 58 | [speech_f2.c](../../src/game/talk/speech/speech_f2.c) | Called by Talk\_Update. Calls get\_open\_file\_page, func\_006BBCB0 |
| `func_00694970` | `game` 00694970 | 99 | [spk_text_and_history.c](../../src/game/talk/speech/spk_text_and_history.c) | Called by Talk\_ScanIdleEntries, func\_006937A0, func\_00694270. Calls Talk\_GetReplyLimit, func\_005CAB40, func\_00692990 |
| `func_00693D40` | `game` 00693D40 | 107 | [speech_2_f2.c](../../src/game/talk/speech/speech_2_f2.c) | Called by func\_006937A0, func\_00694270. Calls Talk\_GetReplyLimit, increment\_selected\_spk\_history\_counter, func\_00692990 |
| `func_00694530` | `game` 00694530 | 110 | [speech.c](../../src/game/talk/speech/speech.c) | Called by func\_006937A0. Calls Talk\_GetReplyLimit, func\_00692990, func\_00694970 |
| `func_00694270` | `game` 00694270 | 173 | [speech.c](../../src/game/talk/speech/speech.c) | Called by Talk\_AnswerLast. Calls func\_00692990, func\_00694970, func\_00693D40 |
| `func_00693EF0` | `game` 00693EF0 | 176 | [speech_2_f2.c](../../src/game/talk/speech/speech_2_f2.c) | Called by func\_006937A0. Calls Char\_GetDistance |
| `Talk_Update` | `game` 006933E0 | 203 | [the other game's C](../../src/game/talk/speech/speech.c#L156) | Each frame: our player (online: each) asks to talk or not (a computer partner by its unk1098), then the kind-3 entries, every character's talking, and the speeches |
| `func_006937A0` | `game` 006937A0 | 234 | [speech.c](../../src/game/talk/speech/speech.c) | Called by Talk\_Update. Calls get\_open\_file\_page, copy\_spk\_history\_key\_to\_pending, Talk\_AnswerLast |
| `func_00692E90` | `game` 00692E90 | 280 | [speech_f2.c](../../src/game/talk/speech/speech_f2.c) | Called by Talk\_AfterLine. Calls Char\_GetDistance, Speech\_Alloc, set\_or\_clear\_auxiliary\_spk\_bit |
| `Speech_Update` | `game` 00694DE0 | 395 | [draft](../../src/game/talk/speech/speech.c#L1022) | Plays speech s on channel ch (0 ours, 1 the other's): fades in each line of its text, shows it letter by letter (some letters garbled when the speaker's unkDB8 is set), holds it, fades it out, and ... |

## Game: weapons

Weapons and ammunition: a character aiming, firing, firing again and putting the weapon away.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006502D0` | `game` 006502D0 | 353 | [aiming_and_firing.c](../../src/game/weapons/aiming_and_firing.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_00650B80` | `game` 00650B80 | 450 | [aiming_and_firing.c](../../src/game/weapons/aiming_and_firing.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |
| `func_0064E5B0` | `game` 0064E5B0 | 602 | [aiming_and_firing.c](../../src/game/weapons/aiming_and_firing.c) | Calls Char\_TakeMotionChange, Char\_SaveStart, Char\_StartMotion |

## Engine: drawing

Setting up the screen and sending things to be drawn, the in-game scene among them.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Camera_SetDefaults` | `submain` 00348800 | 103 | [draft](../../src/engine/drawing/ingame.c#L159) | The camera's defaults |
| `flPS2DmaInterrupt` | `main` 0018CFF0 | 191 | [draft](../../src/engine/drawing/dmaq.c#L235) | The DMA-end interrupt of the queue's channel: once the packet just sent has finished, sends the next queued entry |
| `Backdrop_UpdateColour` | `main` 001BB350 | 239 | [draft](../../src/engine/drawing/fade.c#L430) | The backdrop's colour: blended toward the next kind-2 action's by the time between them |
| `func_00348880` | `submain` 0034BCD0 | 329 | [ingame.c](../../src/engine/drawing/ingame.c) | Called by Shadow\_DrawQueued |
| `Model_DrawParts` | `submain` 00346970 | 520 | [draft](../../src/engine/drawing/ingame.c#L458) | Draws a model: each shown part with its materials and render state, or queued for sorted drawing (anim's alpha and glow parts), the env-mapped ones with their matrix; extra(obj, part) after each |
| `Effect_Draw` | `submain` 00345AC0 | 570 | [draft](../../src/engine/drawing/ingame.c#L1926) | Draws an effect: its model part (from its def's model, by frame unless flag 0x4000) with its colour, texture scroll (0x200) and matrix: its own or the one it follows, facing the camera for 0x800 ... |
| `func_00347D60` | `submain` 0034B190 | 581 | [ingame.c](../../src/engine/drawing/ingame.c) | Called by draw\_drop\_shadow. Calls sceVu0MulMatrix, sceVu0ApplyMatrix, sceVu0InnerProduct |

## Engine: files and disc

Reading files from the disc and the hard drive.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `load_nbd_bundle_by_name` | `main` 001AA480 | 145 | [draft](../../src/engine/files_and_disc/nbd_loading.c#L352) | Loads the NBD bundle NAME.NBD (from the room archive with flag 0x10000, else from COMMON\ in ROMDATA.AFS), or with no name the bundle of entry id, then takes in its textures and model |

## Engine: maths

Angles, vectors and matrices.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00345770` | `submain` 00345770 | 188 | [geom_f2.c](../../src/engine/maths/geom_f2.c) | Called by Actor\_DrawByKindF2. Calls RoomModel\_FindRootF2, flmatInit, reset\_texture\_matrix |

## Engine: memory cards

Saving to and loading from memory cards.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_001C4810` | `main` 001C4810 | 545 | [save_screens.c](../../src/engine/memory_cards/save_screens.c) | Called by SaveScreen\_RunF2. Calls get\_session\_mode\_byte, McActSave0Set, start\_save\_of\_file\_n |

## Engine: models and animation

3D models and how they move.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `load_model_picture_sets` | `main` 001DA1F0 | 135 | [draft](../../src/engine/models_and_animation/motionload.c#L759) | Reads the model's picture sets from data (a count, then from 0x10 one 8-byte record a set: id, part, number of materials, offset of the colours): makes a copy of each listed material with the set's ... |
| `decode_motion_groups_20` | `main` 001D8490 | 187 | [draft](../../src/engine/models_and_animation/motionload.c#L92) | Reads a roster file's motion groups and builds the table of motion rows in a motion set |
| `load_door_skeleton_matrices` | `main` 001D9B70 | 203 | [draft](../../src/engine/models_and_animation/motionload.c#L542) | The room's door models (textures 0x1800-0x1FFF): for each skeleton root (door), its first bone, a number from the first unnumbered bone's scale, its position, and the world and pose matrices of its ... |
| `load_room_effects` | `main` 001D7A60 | 232 | [draft](../../src/engine/models_and_animation/charload.c#L414) | Reads the room's effects file (e%03d%02d%02d.bin) into a RoomEffects block; prints "ROOM EFFECT OVER!!" when it is too big |
| `reconcile_enemy_asset_caches` | `main` 001D6860 | 268 | [draft](../../src/engine/models_and_animation/enemyload.c#L868) | Loads what the room's enemy groups need for the scenario and lets go of what they no longer do |
| `ConvertModelMeshAMO_NormalModel` | `main` 001A3BB0 | 389 | [draft](../../src/engine/models_and_animation/chunk.c#L1519) | Convert a mesh without vertex weights: primitives as ConvertModelMeshAMO\_WeightModel's (no type), vertices of position, normal, colour and (when the mesh has UVs) UV: 0x24 bytes, or 0x1C without UVs ... |
| `ConvertModelMeshAMO_WeightModel` | `main` 001A41D0 | 430 | [draft](../../src/engine/models_and_animation/chunk.c#L1369) | Convert a mesh with vertex weights: its primitives to a u16 list, its vertices to MeshVertex (colours to bytes, weights to 0-255 over at most 4 bones, the strongest last one taking what the rounding ... |
| `flPS2ConvClayData` | `main` 0018A140 | 1,043 | [draft](../../src/engine/models_and_animation/mesh_packets.c#L421) | Build the group's packets: per material, a DMA chain of batches (UNPACK of a header and up to vp->bufSize bytes of vertices, then MSCNT), each vertex as the VU program wants it (position with the ADC ... |

## Engine: movies

Playing the movies (CRI Sofdec).

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `build_movie_sprite_packet` | `submain` 0034C5C0 | 174 | [draft](../../src/engine/movies/movie.c#L296) | The sprite packet: the picture at (x, y), w x h on screen |

## Engine: not sorted yet

Code whose place nobody has worked out yet.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `load_archive_pictures_to_memory` | `main` 001D6FE0 | 83 | [draft](../../src/engine/not_sorted_yet/own4_f2.c#L577) | 41 of 83 words differ: this file's compiler folds the second loop (3 steps) into one add |
| `f2_func_001B2B50` | `main` 001B2B50 | 203 | [own1_f2.c](../../src/engine/not_sorted_yet/own1_f2.c) | Called by func\_001B2B20 |
| `func_003512D0` | `submain` 003512D0 | 545 | [helpers_own1_f2.c](../../src/engine/not_sorted_yet/helpers_own1_f2.c) | Called by Results\_AddToSystemSave |
| `func_00351F10` | `submain` 00351F10 | 549 | [helpers_own1_f2.c](../../src/engine/not_sorted_yet/helpers_own1_f2.c) | Calls memset, memcpy |

## Engine: pictures and textures

Pictures, textures and video memory.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `load_effect_movie` | `main` 001D3170 | 98 | [draft](../../src/engine/pictures_and_textures/ipu.c#L110) | Loads picture id's file (gEffectMovieFileFmt) into the work area and lays out the movie's buffers after it |

## Engine: sound

Sound effects and music.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `SdrSeReq` | `main` 001A6E60 | 66 | [draft](../../src/engine/sound/sdr.c#L264) | Queues a request to play sound key (bank &lt;&lt; 16 \| sound &lt;&lt; 8 \| ...); a negative volume, pan or pitch means the bank's own |
| `SdrSeChg` | `main` 001A7070 | 72 | [draft](../../src/engine/sound/sdr.c#L324) | Queues a change of a playing sound's volume, pan or pitch (negative: leave it); returns 1 when none is given |
| `func_001A7F00` | `main` 001A7F00 | 236 | [draft](../../src/engine/sound/sdr.c#L584) | Pack one queued command; its opcode says how many bytes it takes |
| `merge_sound_bank_metadata` | `main` 001BE050 | 938 | [draft](../../src/engine/sound/sebank.c#L1290) | Combines the headers of several sound banks into the single header of the merged bank |

## Engine: starting up

Starting the game, the options and running each frame.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `refresh_spk_spm_resource_tables` | `main` 001DB2E0 | 263 | [draft](../../src/engine/starting_up/scenario.c#L501) | The room's speech data for the scene variant lookup\_scene\_auxiliary\_resource\_index picks: per character (and a shared one, slot 4) sp%02d%02d%02d.bin and spm...bin |

## Engine: text

Fonts and writing text on the screen.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `append_gs_image_upload_dma_packet` | `main` 001B6860 | 94 | [draft](../../src/engine/text/font.c#L103) | 94 of 94 words, 6 differ: the original sets nibbles = 8 before the first compare, ours in its delay slot GS packet: an image upload of w x h pixels from src to (dx, dy) in the buffer at dbp |
| `set_up_main_list_in_own_memory` | `main` 001B4A80 | 159 | [draft](../../src/engine/text/font.c#L337) | 159 of 159 words, 28 differ: the two palette loop counters are in each other's registers and the packet size is scheduled differently Sets the main draw list up for font mode over the font file at ... |
| `draw_expanded_glyphs_with_shadow` | `main` 001B6DC0 | 162 | [draft](../../src/engine/text/font.c#L1570) | 161 of 162 instructions: the character is kept in $a0 instead of $a1, and the registers around the lead-byte and call paths differ with it |

## Menus: collection

The Collection menu, its list screens and unlock flags.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `fill_wheel_pictures` | `demo` 0055B260 | 82 | [draft](../../src/menus/collection/lists_f2.c#L4578) | Fills the wheel's pictures, elements 9 on, from two entries before the picked one around to it, and the one in the middle (element 19); hides elements 0-8 |
| `func_0054C2F0` | `demo` 0054C2F0 | 167 | [draft](../../src/menus/collection/listscreen_f2.c#L1286) | Sorts the unlocked items of D\_00564FC0 into the seven groups (by D\_00567F00's group), keeping sel's item picked |
| `build_extra_item_lists` | `demo` 00552340 | 187 | [draft](../../src/menus/collection/lists_f2.c#L501) | Fills each file's second item list: for files 1 to 11 the opened ones of its own twenty messages (from id 0xA0), then for files 1 to 5 every opened message of the first 160 that the file's table ... |
| `func_0055DF80` | `demo` 0055DF80 | 227 | [draft](../../src/menus/collection/lists_f2.c#L3624) | The sound screen: its boxes (the picked line's lit), the two volume bars (lit up to each volume), the last two boxes, then the lines (mono or stereo, as sound says) |
| `func_00546870` | `demo` 00546870 | 335 | [collection_f2.c](../../src/menus/collection/collection_f2.c) | Called by CollectionPicture\_BuildPackets, CollectionPicture\_SetTint |
| `func_00562A20` | `demo` 00562A20 | 373 | [lists_f2.c](../../src/menus/collection/lists_f2.c) | Called by Records\_RunScreenF2. Calls request\_bank\_twelve\_sound\_by\_event, unregister\_render\_callback, register\_unique\_render\_callback\_up |
| `func_0054B2A0` | `demo` 0054B2A0 | 397 | [listscreen_f2.c](../../src/menus/collection/listscreen_f2.c) | Called by Shop\_DrawScreen. Calls draw\_collection\_layout\_spritesF2, Shop\_DrawTabs, Shop\_DrawScrollBar |

## Menus: in game

The map screen's code and File 2's code entry, from GAME.BIN, not yet sorted by screen.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006B4BC0` | `game` 006B4BC0 | 56 | [message_demo_streams.c](../../src/menus/in_game/message_demo_streams.c) | Called by Msg\_MarkPlayerAcknowledged, Msg\_LoadAckFlags |
| `func_006E6C00` | `game` 006E6C00 | 72 | [glyph_menus_f2.c](../../src/menus/in_game/glyph_menus_f2.c) | Calls resolve\_resource\_byte\_id\_table32, Job\_Clear, func\_0058EB60 |
| `func_006E6AA0` | `game` 006E6AA0 | 85 | [glyph_menus_f2.c](../../src/menus/in_game/glyph_menus_f2.c) | Calls Actor\_QueueReaction, Claim\_RequestOrRelease, classify\_timed\_claim\_slot\_against\_local |
| `func_00711C30` | `game` 00711C30 | 117 | [glyph_menus_f2.c](../../src/menus/in_game/glyph_menus_f2.c) | Calls PlayerFlag\_Put, EvFlag\_PutAsOurs, Job\_Clear |
| `func_006E6D20` | `game` 006E6D20 | 122 | [glyph_menus_f2.c](../../src/menus/in_game/glyph_menus_f2.c) | Calls send\_item\_operation\_if\_held, Claim\_RequestOrRelease, classify\_timed\_claim\_slot\_against\_local |
| `func_007119D0` | `game` 007119D0 | 150 | [glyph_menus_f2.c](../../src/menus/in_game/glyph_menus_f2.c) | Calls Script\_EnableZone1, Job\_Clear |
| `func_00711E10` | `game` 00711E10 | 173 | [glyph_menus_f2.c](../../src/menus/in_game/glyph_menus_f2.c) | Calls Actor\_QueueReaction, Claim\_RequestOrRelease, classify\_timed\_claim\_slot\_against\_local |

## Menus: inventory map and files

The inventory screen, the item box, the map, the file reader and item messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `f2_func_006B5330` | `game` 006B5330 | 23 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Nothing known yet |
| `load_item_message_files` | `game` 006BB0F0 | 25 | [map_screen_loading_f2.c](../../src/menus/inventory_map_and_files/map_screen_loading_f2.c) | As in the other game: Loads the map display's pictures and message table, with the map definition when which is 1 and the files screen's otherwise; -1 loads again whichever was loaded last |
| `func_006BACD0` | `game` 006BACD0 | 29 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Nothing known yet |
| `f2_func_006B5440` | `game` 006B5440 | 36 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Called by load\_screen\_data\_packs, start\_screen\_data\_load. Calls setup\_image\_packet\_buffers, setup\_file\_image\_packet\_buffers |
| `func_006B4FE0` | `game` 006B4FE0 | 47 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Nothing known yet |
| `func_006BCF00` | `game` 006BCF00 | 49 | [item_screen_actions_f2.c](../../src/menus/inventory_map_and_files/item_screen_actions_f2.c) | Called by Speech\_Update, show\_item\_notice\_lines |
| `func_006BB320` | `game` 006BB320 | 56 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by func\_006ABD70 |
| `load_door_records_f2` | `game` 006BAD50 | 62 | [draft](../../src/menus/inventory_map_and_files/map_screen_loading_f2.c#L132) | Copies the pack's door entry into the door buffer and indexes its records, as File 1's door reader does for the door%03d.dat file |
| `func_006BD110` | `game` 006BD110 | 64 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by rebuild\_menu\_player\_list. Calls Player\_GetHealthLevel, Player\_GetVirusLevel |
| `func_006C66A0` | `game` 006C66A0 | 65 | [file_screen_pages_f2.c](../../src/menus/inventory_map_and_files/file_screen_pages_f2.c) | Called by func\_006AE420. Calls decode\_message\_text\_range |
| `draw_screen_tab_strip` | `game` 006B9A00 | 66 | [draft](../../src/menus/inventory_map_and_files/item_screen_f2.c#L104) | Draws the strip of three tab pieces across the top of the item message window, then the piece of the current tab (D\_00723F9E) with its background scrolling |
| `func_006BE890` | `game` 006BE890 | 66 | [item_notices_f2.c](../../src/menus/inventory_map_and_files/item_notices_f2.c) | Called by func\_006B1D00. Calls ItemSlot\_GetInfo |
| `func_006BCD40` | `game` 006BCD40 | 76 | [item_notices_f2.c](../../src/menus/inventory_map_and_files/item_notices_f2.c) | Called by run\_item\_confirm\_screen\_a, run\_item\_confirm\_screen\_b. Calls find\_npc\_model\_name\_index, split\_text\_at\_tag |
| `store_position_record` | `game` 006C9570 | 76 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Its name says: store position record |
| `find_floor_of_room` | `game` 006B8130 | 78 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L563) | The floor of room at height y: the first whose parts include the room, among those of its group y is below the next one of; -1 if none |
| `list_room_map_parts` | `game` 006B73B0 | 80 | [the other game's C](../../src/menus/inventory_map_and_files/files_and_map.c#L521) | The map parts (byte 1 of each) of the floor room is on that belong to this scenario's variant of it, for the rooms with such parts |
| `rebuild_menu_player_list` | `game` 006BD210 | 87 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | As in the other game: Rebuilds the menu's player list: our player first, then the others who are shown, 0xFF for the rest |
| `mark_room_seen` | `game` 006BAF10 | 89 | [draft](../../src/menus/inventory_map_and_files/files_and_map_3.c#L210) | Marks a room as admitted on the map (reloading the map first if it is loaded) and marks every entry of the door record groups that belong to the room |
| `func_006C6520` | `game` 006C6520 | 94 | [file_screen_pages_f2.c](../../src/menus/inventory_map_and_files/file_screen_pages_f2.c) | Called by update\_file\_pages\_menu. Calls FlagBank\_Test, decode\_message\_text\_range |
| `func_006AAE20` | `game` 006BA710 | 101 | [item_screen_actions_f2.c](../../src/menus/inventory_map_and_files/item_screen_actions_f2.c) | Called by queue\_menu\_background. Calls append\_background\_sprite, func\_006BA450 |
| `func_006C6850` | `game` 006C6850 | 112 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by draw\_item\_screen\_item\_model. Calls ItemType\_GetScale, get\_content\_property\_signed\_half\_six, func\_00589890 |
| `func_006B4D50` | `game` 006B4D50 | 117 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Nothing known yet |
| `combine_selected_items` | `game` 006C2AC0 | 127 | [draft](../../src/menus/inventory_map_and_files/inventory_drawing_f2.c#L117) | Combines the item in \*slot with the one in the selected storage slot and reacts to Item\_Combine's answer: 0 they do not combine (error sound), 1 a result without losing either (notifies the other ... |
| `func_006B5120` | `game` 006B5120 | 132 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Calls spawn\_scaled\_effect\_by\_table, Light\_SpawnWhiteAt, Enemy\_FindAttacker |
| `setup_file_image_packet_buffers` | `game` 006B5740 | 135 | [draft](../../src/menus/inventory_map_and_files/map_screen_loading_f2.c#L352) | The same for the file screen's picture: its sizes, the halved palette alpha and the two packet lists; returns the first free address after the buffer, aligned to 64 bytes |
| `func_006CA2D0` | `game` 006CA2D0 | 148 | [item_screen_f2.c](../../src/menus/inventory_map_and_files/item_screen_f2.c) | Called by gameplay\_ui\_update\_dispatch. Calls hide\_virus\_meter, register\_menu\_draw, EnemySet\_StepCounter |
| `func_006BDB50` | `game` 006BDB50 | 157 | [item_notices_f2.c](../../src/menus/inventory_map_and_files/item_notices_f2.c) | Called by func\_006B1D00. Calls fill\_item\_cell\_text |
| `func_006ABD70` | `game` 006BB550 | 163 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Called by Msg\_ShowNext, GamePhase\_ChangeRoom. Calls select\_loading\_message\_pack, set\_window\_text\_jp, func\_006BB320 |
| `func_006BA450` | `game` 006BA450 | 173 | [item_screen_actions_f2.c](../../src/menus/inventory_map_and_files/item_screen_actions_f2.c) | Called by func\_006AAE20. Calls bounce\_spark\_in\_box |
| `append_background_sprite` | `game` 006B9720 | 176 | [files_and_map_2.c](../../src/menus/inventory_map_and_files/files_and_map_2.c) | Its name says: append background sprite |
| `func_006B5E40` | `game` 006B5E40 | 177 | [map_screen_loading_f2.c](../../src/menus/inventory_map_and_files/map_screen_loading_f2.c) | Called by load\_screen\_data\_packs, start\_screen\_data\_load, reload\_map\_if\_loaded. Calls Map\_IsLevelShown, find\_floor\_of\_room, copy\_up\_to\_sixteen\_map\_view\_identifier |
| `func_006C5F60` | `game` 006C5F60 | 183 | [menu_setup_and_item_actions.c](../../src/menus/inventory_map_and_files/menu_setup_and_item_actions.c) | Called by draw\_file\_reader\_page. Calls draw\_ui\_sprites |
| `append_item_icon_sprite` | `game` 006B88A0 | 192 | [draft](../../src/menus/inventory_map_and_files/item_icon_packets.c#L124) | Appends the draw packet of an item icon: the upload of its texture, then one textured sprite scaled to the screen width and placed from the icon's own position |
| `gameplay_ui_update_dispatch` | `game` 006BBDC0 | 192 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L853) | Once a frame: the in-game menu (opened with its buttons when it is closed) |
| `append_map_tile_sprite_packet_from_cached_uv_and_draw_state_candidate` | `game` 006B8F20 | 220 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Its name says: append map tile sprite packet from cached uv and draw state |
| `func_006B6110` | `game` 006B6110 | 224 | [map_screen_loading_f2.c](../../src/menus/inventory_map_and_files/map_screen_loading_f2.c) | Called by func\_006B5E40. Calls append\_palette\_uploads, append\_map\_psm4\_texture\_upload\_reference |
| `place_inventory_cursor` | `game` 006BE460 | 266 | [draft](../../src/menus/inventory_map_and_files/item_screen_f2.c#L259) | Works out where the item cursor of a player's slot sits on the item screen: the cell for the player's place among the other players in the room, then the cells laid two to a row (a full-width item ... |
| `func_006AE420` | `game` 006BDE70 | 302 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Called by gameplay\_ui\_update\_dispatch, show\_obtained\_file, func\_005C8600. Calls close\_status\_menu, hide\_virus\_meter, load\_item\_message\_files |
| `func_006C3FF0` | `game` 006C3FF0 | 304 | [map_screen_loading_f2.c](../../src/menus/inventory_map_and_files/map_screen_loading_f2.c) | Called by func\_006B5B60. Calls draw\_item\_icon\_entry, draw\_local\_extra\_storage\_icon |
| `func_006AD960` | `game` 006BD3C0 | 305 | [item_icon_packets.c](../../src/menus/inventory_map_and_files/item_icon_packets.c) | Called by update\_item\_page, func\_006AE420. Calls find\_npc\_model\_name\_index, fill\_item\_cell\_text, ItemSlot\_GetInfo |
| `init_files_background` | `game` 006B5960 | 309 | [draft](../../src/menus/inventory_map_and_files/files_and_map.c#L201) | Sets the files screen's background up from its image file: 16 palettes after the image, two upload packets after them, and 32 sparks at random |
| `func_006B5B60` | `game` 006C5750 | 347 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by draw\_inventory\_screen. Calls draw\_ui\_sprites, func\_006C3FF0 |
| `func_006AA210` | `game` 006B9B10 | 415 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by queue\_menu\_background. Calls append\_background\_sprite, write\_background\_scroll\_uv |
| `func_006B4C70` | `game` 006C47F0 | 431 | [files_and_map_3.c](../../src/menus/inventory_map_and_files/files_and_map_3.c) | Called by draw\_inventory\_screen. Calls is\_item\_page\_ready, item\_shows\_count, is\_countable\_item |
| `func_006B6B00` | `game` 006B6B00 | 553 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Called by func\_006B72D0. Calls Map\_IsLevelShown, set\_item\_icon\_color, scenario\_silences\_map\_close |
| `func_006C33A0` | `game` 006C33A0 | 686 | [file_list_page.c](../../src/menus/inventory_map_and_files/file_list_page.c) | Called by gameplay\_ui\_update\_dispatch. Calls close\_status\_menu, register\_menu\_draw, find\_npc\_floor |
| `func_006B74F0` | `game` 006B74F0 | 699 | [files_and_map_f2.c](../../src/menus/inventory_map_and_files/files_and_map_f2.c) | Called by func\_006B72D0. Calls test\_room\_seen, get\_or\_mark\_marker\_group |
| `update_item_screen` | `game` 006BF640 | 907 | [draft](../../src/menus/inventory_map_and_files/item_screen_control_f2.c#L99) | Per-frame control of the item screen over a character's own items |
| `update_item_box_screen` | `game` 006C0520 | 1,155 | [draft](../../src/menus/inventory_map_and_files/item_screen_control_f2.c#L441) | Per-frame control of the item box screen (the item screen opened over a storage box or a partner's items): its steps choose an action, move items between the carried slots and the box, ask for ... |
| `func_006B1D00` | `game` 006C17D0 | 1,209 | [files_and_map.c](../../src/menus/inventory_map_and_files/files_and_map.c) | Called by update\_item\_page. Calls ItemSlot\_GetInfo, fill\_item\_cell\_text, end\_item\_selection |
| `func_006B72D0` | `game` 006C6DD0 | 1,284 | [file_screen_pages_f2.c](../../src/menus/inventory_map_and_files/file_screen_pages_f2.c) | Called by draw\_menu\_page. Calls send\_item\_icon\_packets, project\_integer\_world\_xz, MapView\_ProjectPlayer |

## Menus: title screen

The title screen, the menus before a game, the demos.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Viewer_StepMotion` | `demo` 00549290 | 123 | [draft](../../src/menus/title_screen/objmot_f2.c#L1197) | Steps the viewer's motion by d (100 steps become one) to the next one o has; past either end twice, the motion is cleared |
| `func_00549650` | `demo` 00549650 | 222 | [objmot_f2.c](../../src/menus/title_screen/objmot_f2.c) | Called by Viewer\_Start. Calls flSetRenderState, memset |
| `func_00563450` | `demo` 00563450 | 273 | [title.c](../../src/menus/title_screen/title.c) | Called by func\_005638A0. Calls MenuText\_DrawList, set\_active\_font\_draw\_order, set\_active\_font\_palette\_index |
| `func_005638A0` | `demo` 005638A0 | 679 | [title.c](../../src/menus/title_screen/title.c) | Calls MenuText\_DrawList, get\_character\_log\_menu\_text, set\_active\_font\_draw\_order |

## Online: connection

Talking to the online servers: the network connection itself.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `DeviceUpdateStatus` | `main` 001CF420 | 88 | [netdev_load_selected_driver.c](../../src/online/connection/netdev_load_selected_driver.c) | Its name says: DeviceUpdateStatus |

## Online: disc check

Sony's online disc check: the steps that run and set it up. The rest of it is in libraries/.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006AF1D0` | `insdnas` 006AF1D0 | 80 | [draft](../../src/online/disc_check/inetdnas_f2.c#L70) | The same steps with func\_006C97E8 and func\_006CA128 |

## Online: game session

An online game while it runs: joining it, passing messages, who owns which item.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_007D4B30` | `netaq` 007D4B30 | 225 | [draft](../../src/online/game_session/aq_msg.c#L1074) | File 2's version of build\_play\_statistics (func\_007D4B30): fills the summary sent for the tally at gSystemSave |

## Online: game session, keeping players in step

Telling the other players of an online game what happens here, and acting on what they tell.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006ED460` | `game` 006ED460 | 66 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, Enemy\_FindActiveOfSet, read\_low\_order\_integer\_bits |
| `func_006EAA80` | `game` 006EAA80 | 80 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls Enemy\_FindActiveOfSet |
| `func_006EA910` | `game` 006EA910 | 90 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate |
| `func_006EAE40` | `game` 006EAE40 | 93 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls Enemy\_FindActiveOfSet, Enemy\_CanSlideToSavedPose, Enemy\_StartSlideToSavedPose |
| `func_006EA790` | `game` 006EA790 | 95 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls Enemy\_FindActiveOfSet, Nav\_GetNodePos, Enemy\_CanSlideToSavedPose |
| `func_006EEC40` | `game` 006EEC40 | 95 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls Enemy\_FindActiveOfSet, Enemy\_CanSlideToSavedPose, Enemy\_StartSlideToSavedPose |
| `func_006E9EE0` | `game` 006E9EE0 | 110 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, Enemy\_PackInterest |
| `func_006E9AD0` | `game` 006E9AD0 | 117 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by construct\_actor\_state\_message\_by\_opcode\_and\_update\_snapshot\_candidate. Calls encode\_float\_xyz, append\_low\_order\_integer\_bits, Enemy\_PackInterest |
| `Char_PickPlayerToHelp` | `game` 00625420 | 126 | [draft](../../src/online/game_session/keeping_players_in_step/online.c#L146) | Picks a player within 100 units that this player can help: one standing, walking or in motion kind 3 that is in danger or dying |
| `func_006EA0A0` | `game` 006EA0A0 | 133 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_006E9CB0` | `game` 006E9CB0 | 140 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls decode\_int\_xyz, read\_low\_order\_integer\_bits, Enemy\_FindActiveOfSet |
| `func_006EDC10` | `game` 006EDC10 | 140 | [enemy_messages_f2.c](../../src/online/game_session/keeping_players_in_step/enemy_messages_f2.c) | Called by func\_006E84A0. Calls Enemy\_FindActiveOfSet, Enemy\_UnpackInterestRows, Enemy\_CanSlideToSavedPose |

## Online: lobby, chat

Chat.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `mask_dictionary_terms` | `netwk` 005A3C50 | 117 | [draft](../../src/online/lobby/chat/chat_window.c#L227) | Scans the text for each word in the banned-word list and replaces every match that stands at the start of the text or between the listed separator characters with full-width asterisks |

## Online: lobby, keyboard

The on-screen and USB keyboards.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `palette_ng_sub` | `netwk` 00555080 | 112 | [draft](../../src/online/lobby/keyboard/palettes_and_boards.c#L52) | about 80 words off: the original keeps the switch value (andi v1) apart from the default value (andi t2) |
| `func_005A2680` | `netwk` 005A2680 | 392 | [other_keys_and_romaji.c](../../src/online/lobby/keyboard/other_keys_and_romaji.c) | Called by DispSoftkeyboard. Calls set\_font\_glyph\_sizes, strlen, sk\_letlenU |

## Online: lobby, menus

The lobby's menus and options.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `lookup_item_label` | `netwk` 005947C0 | 77 | [draft](../../src/online/lobby/menus/item_label.c#L20) | The label of item id: a fixed text from 10000 up, else the name found in the label file; 0 when the file is not loaded or has no such item |
| `draw_menu_page_lines` | `netwk` 005935D0 | 177 | [draft](../../src/online/lobby/menus/menu_page_lines.c#L14) | One line's place and look |
| `f2_func_0054DE90` | `netwk` 0054DE90 | 206 | [online_front_end_small.c](../../src/online/lobby/menus/online_front_end_small.c) | Called by LobbyLogin\_RunStep. Calls memset, memcpy, get\_session\_status\_code |
| `QuitMenu_ReadInput` | `netwk` 00566980 | 230 | [draft](../../src/online/lobby/menus/quit_input.c#L29) | Takes the confirm, cancel and direction input of the quit menu; a held direction repeats every 8th frame |
| `func_005CDE80` | `netwk` 005CDE80 | 559 | [screen_widgets_f2.c](../../src/online/lobby/menus/screen_widgets_f2.c) | Calls ui\_draw\_set\_size, ui\_draw\_set\_color, draw\_lobby\_text |

## Online: lobby, network settings

Setting up the network connection.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Net_disp_net_name` | `netwk` 0058D6A0 | 190 | [network_screens.c](../../src/online/lobby/network_settings/network_screens.c) | Its name says: Net disp net name |
| `Yn_NetcnfMenuMove` | `netwk` 005C0970 | 1,307 | [draft](../../src/online/lobby/network_settings/settings_menu_steps.c#L261) | One frame of the settings list screen |

## Online: lobby, rooms and floors

Choosing an area and a room, and waiting in it.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `RoomSlots_Build` | `netwk` 005D3B70 | 62 | [draft](../../src/online/lobby/rooms_and_floors/room_slots_f2.c#L105) | Opens the room screen's three slot widgets and then its two count widgets, once per visit |
| `RoomSearch_StepChoice` | `netwk` 005A8060 | 68 | [draft](../../src/online/lobby/rooms_and_floors/arealist.c#L59) | Moves the cursor of list n one place left or right, keeping it between its range's ends |
| `Room_StepMakeAndEnter` | `netwk` 005D1F00 | 144 | [draft](../../src/online/lobby/rooms_and_floors/room_entry_f2.c#L84) | File 2's steps for making and entering a room: sends the room's settings, enters it, waits for the answer, then asks for the match entry and the room's place |
| `PlayerSlot_DrawDetails` | `netwk` 005C7C20 | 226 | [draft](../../src/online/lobby/rooms_and_floors/game_start.c#L604) | Draws the selected player's name, id, ranks and counts at the slot's positions |

## Online: lobby, web pages

The small web browser that shows the lobby's pages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `upload_png_palette_with_clut_swizzle_and_binary_transparency` | `netwk` 005BDBA0 | 134 | [png_and_bmp.c](../../src/online/lobby/web_pages/pictures/png_and_bmp.c) | Its name says: upload png palette with clut swizzle and binary transparency |
| `DlgPointer_Draw` | `netwk` 00574480 | 500 | [bars_menu_and_pointer.c](../../src/online/lobby/web_pages/drawing/bars_menu_and_pointer.c) | Its name says: DlgPointer Draw |

## Online: secure web

Fetching secure web pages: the game's side of it. The rest of it is in libraries/.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `get_CA_size` | `nethttp` 00701830 | 9 | [draft](../../src/online/secure_web/lb_t.c#L17) | Returns the first entry of the CA size list |

## Libraries: disc check installer

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006AF5A8` | `insdnas` 006AF5A8 | 223 | [draft](../../libraries/open_source/newlib/copy_in_insdnas/pagealloc_f2.c#L191) | Hands out a block of the smallest power of two that holds size bytes, 16 at least |

## Libraries: engine

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `LSC_LockCrs` | `main` 0013D158 | 7 | [draft](../../libraries/cri/adx/lsc.c#L297) | Holds off other threads while a list is taken; crs is not used |
| `mwsfcre_CalcWorkCtrl` | `main` 0015BAD0 | 7 | [draft](../../libraries/cri/sofdec/mwsfcre.c#L97) | Two fixed buffer sizes (0x4000 and 0x700 bytes); returns their sum |
| `SFXA_Destroy` | `main` 0017A410 | 10 | [draft](../../libraries/cri/sofdec/sfxa.c#L48) | Frees an alpha handle |
| `SFXZ_Destroy` | `main` 0017D4C0 | 10 | [draft](../../libraries/cri/sofdec/sfxz.c#L48) | Frees a depth handle |
| `iGetTimerSystemTime` | `main` 0011E460 | 19 | [draft](../../libraries/sony/libkernl/timer.c#L365) | Its name says: iGetTimerSystemTime |
| `sfxalp_SearchFreeHn` | `main` 0017A398 | 20 | [draft](../../libraries/cri/sofdec/sfxa_f2.c#L21) | The first free alpha handle, or 0 |
| `sfx_SearchFreeHn` | `main` 0017CD38 | 20 | [draft](../../libraries/cri/sofdec/sfx.c#L45) | The first free handle, or 0 |
| `sfxzmv_SearchFreeHn` | `main` 0017D460 | 20 | [draft](../../libraries/cri/sofdec/sfxz_f2.c#L22) | The first free Z handle, or 0 |
| `mwPlyFxGetLumiPrm` | `main` 00161BA0 | 28 | [draft](../../libraries/cri/sofdec/mwsfsfx_scan3.c#L44) | The luminance key of a movie's alpha: its two limits, and the key as 1 only when it is 1 |
| `GetTimerSystemTime` | `main` 0011E4B0 | 31 | [draft](../../libraries/sony/libkernl/timer.c#L373) | Its name says: GetTimerSystemTime |
| `sfxzmv_GetZfrmInf` | `main` 0017D730 | 32 | [draft](../../libraries/cri/sofdec/sfxz_scan2.c#L51) | The entry between tag and endtag in the depth frames' tag group, or none and size 0 when there is no group |
| `mwPlyExecSvrHndl` | `main` 00163D98 | 39 | [draft](../../libraries/cri/sofdec/mwsfsvr_0_mwPlyExecSvrHndl.c#L18) | Runs a player's server step, unless the player is not in use, already in a step, or the server is asked to stay out |
| `sceCdStandby` | `main` 00101A58 | 43 | [draft](../../libraries/sony/libcdvd/libcdvd_2.c#L42) | Its name says: sceCdStandby |
| `memcpy` | `main` 00107AB8 | 44 | [libc_125660.c](../../libraries/open_source/newlib/libc_125660.c) | Its name says: memcpy |
| `sfxcnv_CnvAlphFulYcc420mbToArgb8888mb` | `main` 0017B620 | 48 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L95) | The macroblock frame with alpha in its lower half, to macroblock ARGB8888 |
| `sfxcnv_CnvOpeqYcc420plnToY84C44` | `main` 0017BCF0 | 51 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L179) | Converts planar YCC to Y84C44: a luma buffer and a chroma buffer |
| `adxm_goto_svr_border` | `main` 0012A720 | 54 | [draft](../../libraries/cri/adx/adx_mps2_0_adxm_goto_svr_border.c#L45) | Its name says: adxm goto svr border |
| `sfxcnv_CnvYcc420plnToYuv422` | `main` 0017BA58 | 59 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L135) | Converts a planar YCC frame to YUV422 |
| `sfxcnv_CnvYcc420plnToArgb8888` | `main` 0017A928 | 60 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L28) | Converts a planar YCC frame to ARGB8888 |
| `CFT_Ycc420mbToArgb8888mbUserTable` | `main` 0014F390 | 61 | [draft](../../libraries/cri/sofdec/cft.c#L649) | Macroblocks to ARGB8888 macroblocks (1024 bytes each) through a colour table |
| `sfxcnv_CnvYcc420plnToRgb888` | `main` 0017C9D8 | 61 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L210) | Converts a planar YCC frame to RGB888 |
| `sfxcnv_CnvAlphFulYcc420mbToArgb8888` | `main` 0017B020 | 63 | [draft](../../libraries/cri/sofdec/sfxcnv_convert.c#L61) | The macroblock frame with alpha in its lower half, to linear ARGB8888 |
| `memmove` | `main` 00107B68 | 65 | [draft](../../libraries/open_source/newlib/newlib_2.c#L19) | Copies n bytes between areas that may overlap and returns dst |
| `Sofdec_latch_first_picture_offset` | `main` 0016EEF0 | 66 | [draft](../../libraries/cri/sofdec/sfmpv_scan5.c#L291) | Records the start offset of the video: the time code of the current picture less the stream's start time |
| `CFT_Ycc420mbToArgb8888UserTable` | `main` 0014F4A8 | 71 | [draft](../../libraries/cri/sofdec/cft.c#L670) | Macroblocks to an ARGB8888 line image through a colour table |
| `_sceSifCmdIntrHdlr` | `main` 00116B48 | 82 | [draft](../../libraries/sony/libkernl/_sceSifCmdIntrHdlr.c#L48) | Its name says:  sceSifCmdIntrHdlr |
| `InitTLB32MB` | `main` 0011CD90 | 125 | [draft](../../libraries/sony/libkernl/tlbfunc_8.c#L43) | Its name says: InitTLB32MB |
| `func_001840A8` | `main` 001840A8 | 157 | [draft](../../libraries/sony/not_identified/func_002B8260_f2.c#L28) | Called by func\_00184320. Calls strcmp, strlen, func\_00182B88 |
| `Sofdec_reserve_or_reuse_picture_record_and_prepare_reference_request_candidate` | `main` 0016EBD8 | 198 | [sfmpv_scan9.c](../../libraries/cri/sofdec/sfmpv_scan9.c) | Its name says: Sofdec reserve or reuse picture record and prepare reference request |
| `mwPlyCreateSofdec` | `main` 0015C940 | 221 | [draft](../../libraries/cri/sofdec/mwsfcre_scan5.c#L48) | Creates a movie player: finds a free handle, builds its Sofdec decoder, stream joints, stream manager, command list, effects and tag handles, and returns it (null with the reason printed when any ... |
| `_sceFs_Rcv_Intr` | `main` 00117F28 | 237 | [draft](../../libraries/sony/libkernl/_sceFs_Rcv_Intr.c#L31) | Its name says:  sceFs Rcv Intr |
| `func_00184A48` | `main` 00184A48 | 307 | [draft](../../libraries/sony/libmc2/libmc2_own_f2.c#L1043) | Puts entry into the first unused place among a directory's entries (after the first skip of them), adding a cluster to the directory when it is full, and raises the count of its parent's entry; ... |

## Libraries: online lobby

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `sceNetcnfifDataInit` | `netwk` 005C6818 | 29 | [func_001A7420.c](../../libraries/sony/libkernl/copy_in_netwk/func_001A7420.c) | Its name says: sceNetcnfifDataInit |
| `shift_temp` | `netwk` 0059A090 | 68 | [draft](../../libraries/access/ask_kana_kanji/ime_nm.c#L1272) | Moves a record out of the temporary page that is being replaced into the new page's free space |
| `set_synref` | `netwk` 00596E90 | 71 | [draft](../../libraries/access/ask_kana_kanji/synref.c#L21) | Collects the dictionary record's entries into the reference list, without repeats and at most 32, keeping the longest reading length in \*longest |
| `func_0059BD30` | `netwk` 00596A60 | 124 | [draft](../../libraries/access/ask_kana_kanji/synonym.c#L54) | Fills result with the synonyms of the first len bytes of key: 1 when there are some, 0 when there are none, 2 on a read error and -3 with no dictionary |
| `setu_end` | `netwk` 005966F0 | 131 | [draft](../../libraries/access/ask_kana_kanji/imef.c#L635) | MH1's setu\_end: a character code (a0) is tested against lists of codes, with the kind byte flag deciding the answer |
| `inflate_trees_dynamic` | `netwk` 005BBEF0 | 133 | [draft](../../libraries/open_source/zlib/inflate.c#L762) | inflate\_trees\_dynamic: the literal/length and distance trees of a dynamic block |
| `func_0059A980` | `netwk` 005956B0 | 182 | [draft](../../libraries/access/ask_kana_kanji/kana_reset.c#L96) | Clears the engine's state, work buffers and dictionary tables before it is set up |
| `sceNetcnfifLoadEntryAuto` | `netwk` 005C5B80 | 241 | [draft](../../libraries/sony/libnetcnfif/copy_in_netwk/sceNetcnfifLoadEntryAuto.c#L27) | Its name says: sceNetcnfifLoadEntryAuto |
| `huft_build` | `netwk` 005BB8B0 | 329 | [inflate.c](../../libraries/open_source/zlib/inflate.c) | Its name says: huft build |
| `func_0059FDA0` | `netwk` 0059AAD0 | 332 | [ime_nm.c](../../libraries/access/ask_kana_kanji/ime_nm.c) | Called by henkan. Calls is\_num, is\_alpha, is\_alphanum |

## Libraries: secure web library

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `parsei` | `nethttp` 006B73F0 | 310 | [draft](../../libraries/sony/libhttp/scehttpauth.c#L616) | Parses the parameters of an Authentication-Info header (nextnonce, cnonce, rspauth, qop, nc) |
| `SHA1_Update` | `nethttp` 006F3F18 | 369 | [draft](../../libraries/rsa/sslc/crypto/sha/sha1dgst.c#L145) | Adds len bytes of data to the hash: fills the partial block first, hashes each whole 64-byte block through c->block, and keeps the rest for later |
| `read_response` | `nethttp` 006B0D88 | 974 | [draft](../../libraries/sony/libhttp/scehttp.c#L687) | Reads the response: the status line and headers, Connection and Keep-Alive, then the body with a known length, up to the close, or chunked (handing each chunk to chunk\_cb) |

Made by `tools/todo.py`.
