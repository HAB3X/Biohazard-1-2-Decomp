# Push and scripted

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **push and scripted**

**This folder:** Pushing objects, holding and releasing others, scripted walking.

## How it works

- **In the game:** pushing heavy objects, working doors, each character's own special action (such as Jim's lie-down and Yoko's turn-and-tilt), and walks the scripts play.
- **How:** these are steps of action 1 at doors and pushable objects: getting into place, the moves themselves, and ending them. Steps 0x74 to 0x7E are a special way of moving; some steps play one set animation and then hand on.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [align_wait_then_move_f2.c](align_wait_then_move_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_AlignWaitThenMoveF2` | A character walks to a set spot and heading, waits there, then walks on a set distance and stands |

### [char_step_being_revived_f1.c](char_step_being_revived_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StepBeingRevived` | Normal action, steps 0xA3 to 0xAC: a character on the ground is helped up by another |

### [char_step_tilt_turn_f2.c](char_step_tilt_turn_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Char_StepTiltTurnF2` | A character goes down flat, turns half round, and gets up |

### [door_entry_and_revive.c](door_entry_and_revive.c)

| Function | What it does |
|---|---|
| `Char_GoToDoorAndStartModelF2` | Steps 113 to 115 (0x71 to 0x73) of action 1, the door-working steps (File 2's copy of Char_GoToDoorAndStartModel): the character goes to a door's spot, starts ... |
| `Char_GoToSpotThenPlayMotionF2` | Step 127 (0x7F) of action 1 (File 2's copy of Char_GoToSpotThenPlayMotion): the character walks to a set spot, plays one animation there (the first of ... |
| `Char_EdgeSideways` | Steps 130 and 131 (0x82, 0x83) of action 1 (File 2's play_side_motion_and_classify_collision): the character, sitting against a wall, moves sideways, one way ... |
| `Char_WalkToSpotThenPlayDoorEntry` | Step 136 (0x88) of action 1: a character's work at a door begins |
| `Char_EndInteractionAndWaitF2` | Step 137 (0x89) of action 1 (File 2's copy of Char_EndInteractionAndWait): the character ends its work at a door and holds its waiting animation (from ... |
| `Char_EndInteractionAndHoldF2` | Steps 144 and 145 (0x90, 0x91) of action 1 (File 2's copy of Char_EndInteractionAndHold): the character ends its work at a door and holds one animation (entry ... |
| `Char_PlayAtPushBoxF2` | Step 175 (0xAF) of action 1 (File 2's copy of Char_PlayAtPushBox): at the heavy object it pushes, the character plays its push animation (D_0071DE98, this ... |
| `Char_PushBoxWithSoundF2` | Step 176 (0xB0) of action 1 (File 2's copy of Char_PushBoxWithSound): the character shoves the object it pushes |
| `Char_SendPushRequestAndStandF2` | Step 177 (0xB1) of action 1 (File 2's copy of Char_SendPushRequestAndStand): the character's last shove of the object it pushes |
| `Char_EndPushF2` | Step 180 (0xB4) of action 1 (File 2's copy of Char_EndPush): the character ends its push of a heavy object |

### [get_revived_f1.c](get_revived_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StepGetRevived` | Gets up after a partner's help: a dying character (status 8) becomes danger and, at 0 health, gets 10 to 19 back; the local player counts it in D_0038968C and ... |

### [pair_turn_bone_by_timer_f1.c](pair_turn_bone_by_timer_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Pair_TurnBoneByTimer` | In a paired action, bends node 13 of the character o as the pair's timer runs down |

### [play_visual_descriptors_f1.c](play_visual_descriptors_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `play_visual34_descriptor16d` | Step 150 (0x96) of action 1 (File 1): the character plays one animation (D_006DC2C0, this step's list: animation 0x16D; what it shows is not worked out yet, ... |
| `play_visual34_descriptor16e` | Step 151 (0x97) of action 1 (File 1): as play_visual34_descriptor16d (step 0x96), with the next animation in the list (D_006DC2C8: animation 0x16E; what it ... |
| `initialize_visual31_and_loop` | Step 129 (0x81) of action 1 (File 1): the character sits against a wall and keeps the sitting pose (D_006DC1D8, the second entry of the sitting list: animation ... |

### [player_step_paired_action_f1.c](player_step_paired_action_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StepSupportPartner` | Walks with a partner on the shoulder: plays both characters' motions together, by the way the pair walks |

### [push_and_scripted.c](push_and_scripted.c)

| Function | What it does |
|---|---|
| `func_005F7770` | File 1's control check (the test run each frame beside a step) for step 0xB0 of action 1, the shove of a heavy object (Char_PushBoxWithSound) |
| `func_005F7780` | File 1's control check (the test run each frame beside a step) for step 0xB1 of action 1, the last shove of a heavy object (Char_SendPushRequestAndStand) |
| `roll_gauge_boost_or_reset` | File 1's control check (the test run each frame beside a step) for step 182 (0xB6) of action 1 |
| `check_player_zones_and_idle_005F7CA0` | File 1's control check (the test run each frame beside a step) for step 0xB7 of action 1, an animation the character plays (play_visual37_descriptorf6) |
| `check_player_zones_and_idle_005F7CE0` | As check_player_zones_and_idle_005F7CA0, as the control check for step 0x60 of action 1 (falling down, lying and getting up): runs each frame of that step, and ... |
| `check_player_zones_and_idle_005F7D20` | As check_player_zones_and_idle_005F7CA0, as the control check for step 0xB8 of action 1 (an animation with a sound, play_visual3f_motion2034_and_emit_sound): ... |
| `func_005F7D60` | File 1's control check (the test run each frame beside a step) for step 0x61 of action 1, the walk to a spot, wait and walk on ... |
| `route_actor_by_stick` | The control check for step 0x11 of action 1 (hold_visual1e_secondary_descriptor's step), in both games' check tables |
| `check_player_zones_and_idle_005F7E80` | As check_player_zones_and_idle_005F7CA0, as the control check for step 0x3C of action 1 (an animation, then standing: play_visual_42_then_return): runs each ... |
| `Kevin_CheckSpecialAction` | The control check of Kevin's own special action (action 2, step 0x14), run each frame of it by Char_RunItemActionStep |
| `Mark_CheckSpecialAction` | Mark's own special action (action 2, step 0x15): the control check that lets the player turn while Mark holds it |
| `Jim_CheckSpecialAction` | Jim's own special action (action 2, step 0x16 in File 1): the control check that ends it |
| `step_held_release_to_five_or_action_2f` | George's own special action (action 2, step 0x17): the control check that ends it when the player lets go of the run or aim control |
| `David_CheckSpecialAction` | The control check of David's own special action (action 2, step 0x18), run each frame of it by Char_RunItemActionStep |
| `Alyssa_CheckSpecialAction` | The control check of Alyssa's own special action (action 2, step 0x19), run each frame of it by Char_RunItemActionStep |
| `Yoko_CheckSpecialAction` | Yoko's own special action (action 2, step 0x1A in File 1): the control check that ends it |
| `Cindy_CheckSpecialAction` | The control check of Cindy's own special action (action 2, step 0x1B), run each frame of it by Char_RunItemActionStep |
| `align_actor_then_play_descriptor2d3` | Step 0x6B of action 1: the character walks to a door's spot and works the door, then holds the next pose (step 0x70) |
| `play_resource_flagged_descriptor2d5` | Step 0x6C of action 1 (File 1): the character works a door with the item in hand hidden, then turns half round and goes on to step 0x6D. What the player sees: ... |
| `play_resource_release_descriptors2d7_26e` | Step 0x6E of action 1: the character shows the item in hand again, plays the door's closing animation, turns half round and stands |
| `snap_saved_target_and_loop_descriptor2d4` | Step 0x70 of action 1: the character stands at the door's spot, facing the door's way, and holds the pose D_006DC130 until something else changes its animation |
| `delay_resource_release` | Step 224 (0xE0) of action 1: after working a door, the character waits half a second (30 frames at 60 a second), shows the item in hand again, plays the ... |
| `Char_GoToDoorAndStartModel` | Steps 113 to 115 (0x71 to 0x73) of action 1, the door-working steps (File 1): the character walks to a door's spot, starts the door moving and plays the step's ... |
| `steer_states77_78_79` | Steps 119 to 121 (0x77 to 0x79) of action 1 (File 1): in the special way of moving of steps 0x74 to 0x7E (the one step 0x63 leads into after a climb), the ... |
| `steer_states7a_7b_7c` | Steps 122 to 124 (0x7A to 0x7C) of action 1 (File 1): as steer_states77_78_79, backing away in that special way of moving (D_006DC190, this step's list: ... |
| `Char_GoToSpotThenPlayMotion` | Step 127 (0x7F) of action 1 (File 1): the character walks to a spot, sits down against a wall there (D_006DC1D0, the sitting list's first animation 0x399) with ... |
| `play_descriptors39c_39e_clear_mask2` | Step 128 (0x80) of action 1: the character gets up from sitting against a wall: it plays two animations, D_006DC1F0 (animation 0x39C) then D_006DC200 ... |
| `play_side_motion_and_classify_collision` | Steps 130 and 131 (0x82, 0x83) of action 1 (File 1): sitting against a wall, the character edges sideways, with no shadow, until something stops it (animations ... |
| `Char_EndInteractionAndWait` | Step 137 (0x89) of action 1 (File 1): the character finishes its work at a door and holds a waiting pose |
| `clear_interaction_flags_play_ab9_pair` | Step 138 (0x8A) of action 1: the character lets go of the door it used (Door_ReleaseForPlayer), plays animation 2 of its waiting set (D_006DC220, the door-work ... |
| `loop_ab9_pair_descriptor_plus_three` | Step 139 (0x8B) of action 1: the character holds animation 3 of its waiting set (D_006DC220, the door-work animations; see Char_EndInteractionAndWait) until ... |
| `play_ab9_pair_descriptor_plus_four` | Step 140 (0x8C) of action 1: the character plays animation 4 of its waiting set (D_006DC220, the door-work animations; see Char_EndInteractionAndWait) once, ... |
| `func_005FABC0` | Step 141 (0x8D) of action 1: the character plays one animation (D_0023AC48: animation 0x164; what it shows is not worked out yet) once, then stands |
| `Char_EndInteractionAndHold` | Steps 144 and 145 (0x90, 0x91) of action 1 (File 1): the character finishes its work at a door and holds a pose (entry 1 or 6 of D_006DC270, the door-hold ... |
| `Char_StepReleasePair` | Steps 162, 181 and 221 (0xA2, 0xB5 and 0xDD) of action 1: the character plays one animation (D_006DC2D8, this step's list) once and stands |
| `Char_HoldAtGrid` | Step 0xAE of action 1: the character leans against a heavy object it can push (a room grid object in gRoomObjects, slot unkCB0, the byte at 0xCB0 that holds ... |
| `Char_PlayAtPushBox` | Step 175 (0xAF) of action 1 (File 1): at the object it pushes, the character plays its push animation (D_006DC368, this step's list) once, then keeps it ... |
| `Char_PushBoxWithSound` | Step 0xB0 of action 1 (File 1): the character shoves the object it pushes |
| `Char_SendPushRequestAndStand` | Step 177 (0xB1) of action 1 (File 1): the last shove |
| `Char_EndPush` | Step 180 (0xB4) of action 1 (File 1): the character ends its push of a heavy object |
| `Char_GoToDoorAndTurnAround` | Step 100 (0x64) of action 1: the character walks to a lift door's spot, steps in (D_006DC390, this step's list: animation 0x2E0), turns half round (D_006DC3A0: ... |
| `play_visual36_descriptors125_126` | Step 182 (0xB6) of action 1, the coin toss: the character plays two animations one after the other (D_006DC3B0: animations 0x125, then 0x126) and stands |
| `hold_visual1e_secondary_descriptor` | Step 17 (0x11) of action 1: the character holds a pose (D_006DC410, this step's list: animation 0x101) layered over the standing animation, until its control ... |
| `Char_PlayBlowAndFollowUp` | Kevin's own special action (action 2, step 0x14 in File 1): a blow, with a second move when it hits |
| `Char_PlayMotionAndHoldGunLevel` | Mark's own special action (action 2, step 0x15 in File 1): Mark takes up a pose and holds it |
| `Char_PlayMotionAndUseUpItem` | David's own special action (action 2, step 0x18 in File 1): David plays his special animation (D_006DC4B0, its list) and stands |
| `Char_LevelGunAndPlayShort` | Alyssa's own special action (action 2, step 0x19 in File 1): with her aim level she plays her special animation (D_006DC4D0, its list) and stands |
| `Char_LevelGunAndPlay` | Cindy's own special action (action 2, step 0x1B in File 1): with her aim level she plays her special animation (D_0023AC50: animation 0x12C) and stands |
| `play_visual_42_then_return` | Step 60 (0x3C) of action 1 (File 1): the character plays one animation (D_0023AC58: animation 0xE3; what it shows is not worked out yet) once at normal speed, ... |
| `count_other_actors_in_motion_8` | Counts the other players who push the same heavy object as this character: those whose motion kind (what others see them doing) is 8, pushing, and whose object ... |
| `play_visual33_exit_descriptors` | Steps 0x92 to 0x95 of action 1: the animation that ends a character's work at a door, then it stands |

### [push_and_scripted_f1.c](push_and_scripted_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StartAction1Step` | Puts the character in action 1 (normal moving about) at the given step, from its first piece, and remembers where it stands |
| `Grid_SettleSharedPusher` | File 1's control check for step 0xAF of action 1 (the character at an object it is about to push) |
| `Char_YieldSharedGrid` | File 1's control check for step 0xB2 of action 1 (pushing together) |
| `Char_JoinSharedGridPush` | File 1's control check for step 0xB4 of action 1 (ending a push) |

### [push_and_scripted_f2.c](push_and_scripted_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00604230` | File 2's control check (the test run each frame beside a step) for step 0xB0 of action 1, the shove of a heavy object (Char_PushBoxWithSoundF2) |
| `func_00604240` | File 2's control check (the test run each frame beside a step) for step 0xB1 of action 1, the last shove of a heavy object (Char_SendPushRequestAndStandF2) |
| `Player_RollCritChance` | File 2's control check for step 0xB6 of action 1 (File 1's roll_gauge_boost_or_reset) |
| `func_00604B80` | File 2's control check (the test run each frame beside a step) for step 0x61 of action 1, the walk to a spot, wait and walk on (Char_AlignWaitThenMoveF2) |
| `route_actor_by_stick` | File 2's copy of the control check for step 0x11 of action 1 (see push_and_scripted.c): it lets the player leave the held pose |
| `check_virus_gauge_full` | File 2's control check for step 0xBA of action 1: the player must press buttons fast enough to break free before the virus gauge fills |
| `Mark_CheckSpecialAction` | File 2's copy of Mark's own special action check (see push_and_scripted.c): in pieces 10 and 11 (0xA, 0xB) of his hold, left and right turn him 364 of the ... |
| `func_00605820` | Step 109 (0x6D) of action 1 (File 2's initialize_resource_flag): with the item in hand hidden, the character holds its pose at a door (D_0071DC78, this step's ... |
| `play_descriptor_2d6_with_task` | Step 111 (0x6F) of action 1: the character plays its door animation (D_006DC128, this step's list: animation 0x2D6) while the door's model swings with it ... |
| `Char_SteerWhileTurningInPlace` | Steps 0x75 and 0x76 of action 1: in the special way of moving of steps 0x74 to 0x7E (the one step 0x63 leads into after a climb; what it looks like is not ... |
| `steer_states77_78_79` | File 2's copy of steps 119 to 121 (0x77 to 0x79) of action 1: in the special way of moving of steps 0x74 to 0x7E (the one step 0x63 leads into after a climb), ... |
| `steer_states7a_7b_7c` | File 2's copy of steps 122 to 124 (0x7A to 0x7C) of action 1: as steer_states77_78_79, backing away in that special way of moving (D_006DC190, its animation ... |
| `play_descriptor_2dd_then_step_74` | Step 125 (0x7D) of action 1: in the special way of moving of steps 0x74 to 0x7E, the character plays one movement (D_006DC198, this step's list: animation ... |
| `play_descriptor_2e1_then_return` | Step 126 (0x7E) of action 1: the way out of the special way of moving of steps 0x74 to 0x7E: the character plays one movement (D_006DC1A0, this step's list: ... |
| `play_descriptor2e3_turn_half_circle` | Step 222 (0xDE) of action 1: in the special way of moving of steps 0x74 to 0x7E, the character turns about: it plays the turn (D_006DC1C8, this step's list: ... |
| `play_visual37_descriptorf6` | Step 183 (0xB7) of action 1: the character plays one animation (D_006DC3C0, this step's list: animation 0xF6; what it shows is not worked out yet) at a fixed ... |
| `play_visual_42_then_return` | File 2's copy of step 60 (0x3C) of action 1: the character plays one animation (D_0023AC58: animation 0xE3; what it shows is not worked out yet) once at normal ... |
| `func_0060F750` | Finds the player who leads a push of the same heavy object as this character: the one with mark 0x20000000 in its status (File 2's "leads the push" mark) and ... |
| `Char_HurtHoldingEnemy` | Hurts the enemy that has taken the character inside it, each time the player wins a round of the struggle: when the enemy (found through its place in the list ... |

### [push_and_scripted_9_f2.c](push_and_scripted_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00604AC0` | File 2's control check (the test run each frame beside a step) for step 0xB7 of action 1, an animation the character plays (play_visual37_descriptorf6) |
| `func_00604B00` | File 2's control check (the test run each frame beside a step) for step 0x60 of action 1 (falling down, lying and getting up) |
| `func_00604B40` | File 2's control check (the test run each frame beside a step) for step 0xB8 of action 1 (an animation with a sound, play_visual3f_motion2034_and_emit_sound) |
| `func_00604CA0` | File 2's control check (the test run each frame beside a step) for step 0x3C of action 1 (an animation, then standing: play_visual_42_then_return) |
| `func_00604E00` | The control check of Kevin's own special action (action 2, steps 0x14 and 0x1E), run each frame of it by File 2's action-2 step runner |
| `route_actor_phase2_3_request_release` | The control check of George's own special action (action 2, steps 0x17 and 0x21), run each frame of it by File 2's action-2 step runner; File 2's copy of File ... |
| `func_00605130` | The control check of David's own special action (action 2, steps 0x18 and 0x22), run each frame of it by File 2's action-2 step runner |
| `func_00605170` | The control check of Alyssa's own special action (action 2, steps 0x19 and 0x23), run each frame of it by File 2's action-2 step runner |
| `func_00605220` | The control check of Cindy's own special action (action 2, steps 0x1B and 0x25), run each frame of it by File 2's action-2 step runner |
| `Player_CheckConfirmAimRelease` | The control check of Yoko's own special action for step 0x24 of action 2, run each frame of it by File 2's action-2 step runner (for step 0x1A it runs ... |
| `func_00606390` | Step 116 (0x74) of action 1 (File 2's Char_PlayAction2DMotion): the held pose of the special way of moving of steps 0x74 to 0x7E, the one step 0x63 leads into ... |

### [push_and_scripted_action_2d_f1.c](push_and_scripted_action_2d_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_PlayAction2DMotion` | Step 116 (0x74) of action 1 (File 1): the held pose of the special way of moving of steps 0x74 to 0x7E, the one step 0x63 leads into after a climb (what the ... |

### [push_and_scripted_drafts_f1.c](push_and_scripted_drafts_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `route_grid_slot_request_by_answer` | File 1's control check for step 0xAE of action 1 (leaning against a heavy object) |

### [push_and_scripted_paired_f1.c](push_and_scripted_paired_f1.c)

**File 1 only.**

### [push_and_scripted_play_motion.c](push_and_scripted_play_motion.c)

| Function | What it does |
|---|---|
| `Char_PlayMotionThenStep10` | George's own special action in File 1 (action 2, step 0x17; File 1's list of action 2's steps, D_006DF100, holds the eight characters' special actions at steps ... |
| `align_scripted_target_wait_then_move` | A character walks to a set spot and heading, waits there, then walks on a set distance and stands |
| `play_visual3f_motion2034_and_emit_sound` | Step 184 (0xB8) of action 1 in both games: the character plays animation 0x2034 (the first entry of D_006E77E0, a short list of animation numbers; what it ... |

### [push_and_scripted_play_to_end_f2.c](push_and_scripted_play_to_end_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0060D7E0` | George's special action (File 2's action-2 step table f2_D_00720000, entries 0xD and 0x17, 13 and 23): he plays his special animation (D_0071E010, its list) ... |
| `func_0060E340` | The second form of Yoko's special action (File 2's action-2 step table f2_D_00720000, entry 0x1A; the first form, entry 0x10, is Char_StepTiltTurnF2): she ... |

### [push_and_scripted_tilt_and_turn.c](push_and_scripted_tilt_and_turn.c)

| Function | What it does |
|---|---|
| `Char_StepTilt` | Jim's own special action: he lies down flat, stays down while the player holds the run control, then gets up |
| `Char_StepTiltTurn` | Yoko's own special action in File 1: she tilts to the ground, turns half round (0x8000) and plays a second animation, then gets up |
| `Char_SteerWhileTurningInPlace` | Steps 117 and 118 (0x75, 0x76) of action 1 (File 1): in the special way of moving of steps 0x74 to 0x7E (the one step 0x63 leads into after a climb; what it ... |
| `align_states8e_8f` | Steps 0x8E and 0x8F of action 1 (File 1): the character walks to a door's spot, plays an animation there, then goes on to step 0x90 (from 0x8E) or 0x91 (from ... |

### [push_and_scripted_twins_f2.c](push_and_scripted_twins_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00607050` | Step 129 (0x81) of action 1 (File 2's copy of initialize_visual31_and_loop): the character sits against a wall and keeps the sitting pose (D_0071DD18, this ... |

### [push_together_f1.c](push_together_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `count_helpers` | How many other characters push the same object with this one (the same pushObject, the object's slot in gRoomObjects), in the same action and step (act[0], ... |
| `Char_PushTogether` | Step 178 (0xB2) of action 1: a character pushes a heavy object in the room, together with whoever pushes it too |

### [scripted_descriptor_plays.c](scripted_descriptor_plays.c)

| Function | What it does |
|---|---|
| `play_descriptor_2dd_then_step_74` | Step 125 (0x7D) of action 1 (File 1): in the special way of moving of steps 0x74 to 0x7E, the character plays one movement (D_006DC198, this step's list: ... |
| `play_descriptor_2e1_then_return` | Step 126 (0x7E) of action 1 (File 1): the way out of the special way of moving of steps 0x74 to 0x7E: the character plays one movement (D_006DC1A0, this step's ... |
| `play_descriptor2e3_turn_half_circle` | Step 222 (0xDE) of action 1 (File 1): in the special way of moving of steps 0x74 to 0x7E, the character turns about: it plays the turn (D_006DC1C8, this step's ... |
| `play_visual37_descriptorf6` | Step 183 (0xB7) of action 1 (File 1): the character plays one animation (D_006DC3C0, this step's list: animation 0xF6; what it shows is not worked out yet) at ... |
| `play_descriptor_2d6_with_task` | Step 111 (0x6F) of action 1 (File 1): the character plays its door animation (D_006DC128, this step's list: animation 0x2D6) while the door's model (doorModel) ... |
| `initialize_resource_flag` | Step 109 (0x6D) of action 1 (File 1): at a door, the item in the character's hand is hidden, the character casts no shadow, and it holds its pose (D_006DC138, ... |

### [turn_linked_push_f1.c](turn_linked_push_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Push_AddVec3` | Adds two vectors, for the paired push turn below |
| `Char_TurnLinkedPush` | Turns a character and its linked partner around their shared push pivot, for the paired push steps 0x98 to 0xA0 (two characters pushing one object together), ... |

Made by `tools/signs.py`.
