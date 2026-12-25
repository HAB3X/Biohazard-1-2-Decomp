# Push and scripted

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **push and scripted**

**This folder:** Pushing objects, holding and releasing others, scripted walking.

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
| `Char_GoToDoorAndStartModelF2` | Steps 0x71 to 0x73 of action 1 (File 2's copy of Char_GoToDoorAndStartModel): the character goes to a door's spot, starts the door moving and plays the step's ... |
| `Char_GoToSpotThenPlayMotionF2` | Step 0x7F of action 1 (File 2's copy of Char_GoToSpotThenPlayMotion): the character walks to a set spot, plays one animation there (D_0071DD10) with no shadow, ... |
| `Char_EdgeSideways` | Steps 0x82 and 0x83 of action 1 (File 2's play_side_motion_and_classify_collision): the character moves sideways, one way or the other, with no shadow |
| `Char_WalkToSpotThenPlayDoorEntry` | Step 0x88 of action 1: a character's work at a door begins |
| `Char_EndInteractionAndWaitF2` | Step 0x89 of action 1 (File 2's copy of Char_EndInteractionAndWait): the character ends its work at a door and holds its waiting animation (one for door type ... |
| `Char_EndInteractionAndHoldF2` | Steps 0x90 and 0x91 of action 1 (File 2's copy of Char_EndInteractionAndHold): the character ends its work at a door and holds one animation for a minute (3600 ... |
| `Char_PlayAtPushBoxF2` | Step 0xAF of action 1 (File 2's copy of Char_PlayAtPushBox): at the heavy object it pushes, the character plays one animation (D_0071DE98) and keeps it ... |
| `Char_PushBoxWithSoundF2` | Step 0xB0 of action 1 (File 2's copy of Char_PushBoxWithSound): the character shoves the object it pushes |
| `Char_SendPushRequestAndStandF2` | Step 0xB1 of action 1 (File 2's copy of Char_SendPushRequestAndStand): the character sends "request 4" about the object it pushes, plays the animation ... |
| `Char_EndPushF2` | Step 0xB4 of action 1 (File 2's copy of Char_EndPush): the character ends its push of a heavy object |

### [play_visual_descriptors_f1.c](play_visual_descriptors_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `play_visual34_descriptor16d` | Step 0x96 of action 1 (File 1): the character plays the animation D_006DC2C0, then stands |
| `play_visual34_descriptor16e` | Step 0x97 of action 1 (File 1): as play_visual34_descriptor16d (step 0x96), with the animation D_006DC2C8 |
| `initialize_visual31_and_loop` | Step 0x81 of action 1 (File 1): the character plays the animation D_006DC1D8, with no shadow, and keeps playing it until another step takes over |

### [push_and_scripted.c](push_and_scripted.c)

| Function | What it does |
|---|---|
| `func_005F7770` | Does nothing and answers 0 ("no new action"): File 1's control check for step 0xB0 of action 1 (game_ptr_tables_f1.c) |
| `func_005F7780` | Does nothing and answers 0 ("no new action"): File 1's control check for step 0xB1 of action 1 |
| `roll_gauge_boost_or_reset` | File 1's control check for step 0xB6 of action 1 |
| `check_player_zones_and_idle_005F7CA0` | File 1's control check for step 0xB7 of action 1: for a player, tries a zone action or the push start (Char_CheckZonesAndIdle) |
| `check_player_zones_and_idle_005F7CE0` | As check_player_zones_and_idle_005F7CA0, as the control check for step 0x60 of action 1 |
| `check_player_zones_and_idle_005F7D20` | As check_player_zones_and_idle_005F7CA0, as the control check for step 0xB8 of action 1 |
| `func_005F7D60` | Does nothing and answers 0 ("no new action"): File 1's control check for step 0x61 of action 1 |
| `route_actor_by_stick` | The control check for step 0x11 of action 1 (hold_visual1e_secondary_descriptor's step), in both games' check tables |
| `check_player_zones_and_idle_005F7E80` | As check_player_zones_and_idle_005F7CA0, as the control check for step 0x3C of action 1 |
| `Kevin_CheckSpecialAction` | Kevin's own special action (action 2, step 0x14): its control check only tries a zone action or the push start for a player (Char_CheckZonesAndIdle) |
| `Mark_CheckSpecialAction` | Mark's own special action (action 2, step 0x15): the control check that lets the player turn while Mark holds it |
| `Jim_CheckSpecialAction` | Jim's own special action (action 2, step 0x16 in File 1): the control check that ends it |
| `step_held_release_to_five_or_action_2f` | George's own special action (action 2, step 0x17): the control check that ends it when the player lets go of the run or aim control |
| `David_CheckSpecialAction` | David's own special action (action 2, step 0x18): its control check only tries a zone action or the push start |
| `Alyssa_CheckSpecialAction` | Alyssa's own special action (action 2, step 0x19): its control check only tries a zone action or the push start |
| `Yoko_CheckSpecialAction` | Yoko's own special action (action 2, step 0x1A in File 1): the control check that ends it |
| `Cindy_CheckSpecialAction` | Cindy's own special action (action 2, step 0x1B): its control check only tries a zone action or the push start |
| `align_actor_then_play_descriptor2d3` | Step 0x6B of action 1: the character walks to a door's spot and works the door, then holds the next pose (step 0x70) |
| `play_resource_flagged_descriptor2d5` | Step 0x6C of action 1 (File 1): the character works a door with the item in hand hidden, then turns half round and goes on to step 0x6D. What the player sees: ... |
| `play_resource_release_descriptors2d7_26e` | Step 0x6E of action 1: the character shows the item in hand again, plays the door's closing animation, turns half round and stands |
| `snap_saved_target_and_loop_descriptor2d4` | Step 0x70 of action 1: the character stands at the door's spot, facing the door's way, and holds the pose D_006DC130 until something else changes its animation |
| `delay_resource_release` | Step 0xE0 of action 1: the character waits half a second (30 frames at 60 a second), shows the item in hand again, plays the animation D_006DC148 and stands |
| `Char_GoToDoorAndStartModel` | Steps 0x71 to 0x73 of action 1 (File 1): the character walks to a door's spot, starts the door moving and plays the step's animation, then stands |
| `steer_states77_78_79` | Steps 0x77 to 0x79 of action 1 (File 1): the character holds the moving animation D_006DC188, going straight on (0x77) or turning one way (0x78) or the other ... |
| `steer_states7a_7b_7c` | As steer_states77_78_79, for steps 0x7A to 0x7C of action 1 and the animation D_006DC190 (the turns go the other way round: 0x7B adds, 0x7C takes away) |
| `Char_GoToSpotThenPlayMotion` | Step 0x7F of action 1 (File 1): the character walks to a spot, plays the animation D_006DC1D0 with no shadow and goes on to step 0x81, which holds the pose |
| `play_descriptors39c_39e_clear_mask2` | Step 0x80 of action 1: the character plays two animations, D_006DC1F0 then D_006DC200, with no shadow, then stands |
| `play_side_motion_and_classify_collision` | Steps 0x82 and 0x83 of action 1 (File 1): the character edges sideways, with no shadow, until something stops it |
| `Char_EndInteractionAndWait` | Step 0x89 of action 1 (File 1): the character finishes its work at a door and holds a waiting pose |
| `clear_interaction_flags_play_ab9_pair` | Step 0x8A of action 1: the character lets go of the door it used (Door_ReleaseForPlayer), plays animation 2 of its waiting set (Char_EndInteractionAndWait) and ... |
| `loop_ab9_pair_descriptor_plus_three` | Step 0x8B of action 1: the character holds animation 3 of its waiting set (Char_EndInteractionAndWait) until something else changes its animation |
| `play_ab9_pair_descriptor_plus_four` | Step 0x8C of action 1: the character plays animation 4 of its waiting set (Char_EndInteractionAndWait) once, then stands |
| `func_005FABC0` | Step 0x8D of action 1: the character plays the animation D_0023AC48 once, then stands |
| `Char_EndInteractionAndHold` | Steps 0x90 and 0x91 of action 1 (File 1): the character finishes its work at a door and holds a pose for a minute (3600 frames at 60 a second), then goes on: ... |
| `Char_StepReleasePair` | Steps 0xA2, 0xB5 and 0xDD of action 1: the character plays the animation D_006DC2D8 once and stands |
| `Char_HoldAtGrid` | Step 0xAE of action 1: the character leans against a heavy object it can push (a room grid object in gRoomObjects, slot unkCB0), squared to the room's four ... |
| `Char_PlayAtPushBox` | Step 0xAF of action 1 (File 1): at the object it pushes, the character plays the animation D_006DC368 and then keeps it playing |
| `Char_PushBoxWithSound` | Step 0xB0 of action 1 (File 1): the character shoves the object it pushes |
| `Char_SendPushRequestAndStand` | Step 0xB1 of action 1 (File 1): as Char_PushBoxWithSound with no sound and the animation D_006DC378: it sends message 4 about the object, plays the animation ... |
| `Char_EndPush` | Step 0xB4 of action 1 (File 1): the character ends its push of a heavy object |
| `Char_GoToDoorAndTurnAround` | Step 0x64 of action 1: the character walks to a door's spot, plays the animation D_006DC390, turns half round with the animation D_006DC3A0 and goes on to step ... |
| `play_visual36_descriptors125_126` | Step 0xB6 of action 1: the character plays two animations one after the other (D_006DC3B0, then D_006DC3B8) and stands |
| `hold_visual1e_secondary_descriptor` | Step 0x11 of action 1: the character holds the pose D_006DC410 layered over the standing animation, until its control check (route_actor_by_stick) ends the ... |
| `Char_PlayBlowAndFollowUp` | Kevin's own special action (action 2, step 0x14 in File 1): a blow, with a second move when it hits |
| `Char_PlayMotionAndHoldGunLevel` | Mark's own special action (action 2, step 0x15 in File 1): Mark takes up a pose and holds it |
| `Char_PlayMotionAndUseUpItem` | David's own special action (action 2, step 0x18 in File 1): David plays the animation D_006DC4B0 and stands |
| `Char_LevelGunAndPlayShort` | Alyssa's own special action (action 2, step 0x19 in File 1): with her aim level she plays the animation D_006DC4D0 and stands |
| `Char_LevelGunAndPlay` | Cindy's own special action (action 2, step 0x1B in File 1): with her aim level she plays the animation D_0023AC50 and stands |
| `play_visual_42_then_return` | Step 0x3C of action 1 (File 1): the character plays the animation D_0023AC58 once at normal speed, then stands |
| `count_other_actors_in_motion_8` | Counts the other players who push the same heavy object as this character (motion kind 8, pushing, with the same object slot unkCB0) |
| `play_visual33_exit_descriptors` | Steps 0x92 to 0x95 of action 1: the animation that ends a character's work at a door, then it stands |

### [push_and_scripted_f1.c](push_and_scripted_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StartAction1Step` | Puts the character in action 1 at the given step, from its first piece, and remembers where it stands |
| `Grid_SettleSharedPusher` | File 1's control check for step 0xAF of action 1 (the character at an object it is about to push) |
| `Char_YieldSharedGrid` | File 1's control check for step 0xB2 of action 1 (pushing together) |
| `Char_JoinSharedGridPush` | File 1's control check for step 0xB4 of action 1 (ending a push) |

### [push_and_scripted_f2.c](push_and_scripted_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00604230` | Does nothing and answers 0 ("no new action"): File 2's control check for step 0xB0 of action 1 |
| `func_00604240` | Does nothing and answers 0 ("no new action"): File 2's control check for step 0xB1 of action 1 |
| `Player_RollCritChance` | File 2's control check for step 0xB6 of action 1 (File 1's roll_gauge_boost_or_reset) |
| `func_00604B80` | Does nothing and answers 0 ("no new action"): File 2's control check for step 0x61 of action 1 |
| `route_actor_by_stick` | File 2's copy of the control check for step 0x11 of action 1 (see push_and_scripted.c): it lets the player leave the held pose |
| `check_virus_gauge_full` | File 2's control check for step 0xBA of action 1: the player must wear a count down before the virus gauge fills |
| `Mark_CheckSpecialAction` | File 2's copy of Mark's own special action check (see push_and_scripted.c): in pieces 0xA and 0xB, left and right turn him 0x16C a frame (about 2 degrees; ... |
| `func_00605820` | Step 0x6D of action 1 (File 2's initialize_resource_flag): with the item in hand hidden, the character holds the animation D_0071DC78 at a door |
| `play_descriptor_2d6_with_task` | Step 0x6F of action 1: the character plays the animation D_006DC128 at a door while the door's model swings with it (door model task 3), then stands |
| `Char_SteerWhileTurningInPlace` | Steps 0x75 and 0x76 of action 1: in the special way of moving of steps 0x74 to 0x7E (the one step 0x63 leads into after a climb; what it looks like in the game ... |
| `steer_states77_78_79` | File 2's copy of steps 0x77 to 0x79 of action 1: in the same way of moving, the character holds the moving animation D_006DC188, going straight on (0x77) or ... |
| `steer_states7a_7b_7c` | As steer_states77_78_79, for steps 0x7A to 0x7C and the animation D_006DC190 (0x7B turns one way, 0x7C the other) |
| `play_descriptor_2dd_then_step_74` | Step 0x7D of action 1: the character plays the animation D_006DC198 once and goes back to the held pose of step 0x74 |
| `play_descriptor_2e1_then_return` | Step 0x7E of action 1: the character plays the animation D_006DC1A0 once and stands: the way out of steps 0x74 to 0x7E. Name: worked out from what it does |
| `play_descriptor2e3_turn_half_circle` | Step 0xDE of action 1: the character plays the animation D_006DC1C8, turns half round, starts the held animation D_006DC170 and goes back to step 0x74 |
| `play_visual37_descriptorf6` | Step 0xB7 of action 1: the character plays one animation at the game's animation speed and stands |
| `play_visual_42_then_return` | File 2's copy of step 0x3C of action 1: the character plays one animation once at normal speed, then stands |
| `func_0060F750` | Finds the player who leads a push of the same object as this character: status bit 0x20000000 (File 2's "leads the push" bit) and the same value at byte 0xCC0 |
| `func_0060F7C0` | Hands the character's enemy-pool entry (the slot at byte 0xB35 in gEnemySets) to func_007101B0, when the entry is in use and shown |

### [push_and_scripted_9_f2.c](push_and_scripted_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00604AC0` | File 2's control check for step 0xB7 of action 1: for a player, tries a zone action or the push start (Char_CheckZonesAndIdle) |
| `func_00604B00` | File 2's control check for step 0x60 of action 1: for a player, tries a zone action or the push start (Char_CheckZonesAndIdle) |
| `func_00604B40` | File 2's control check for step 0xB8 of action 1: for a player, tries a zone action or the push start (Char_CheckZonesAndIdle) |
| `func_00604CA0` | File 2's control check for step 0x3C of action 1: for a player, tries a zone action or the push start (Char_CheckZonesAndIdle) |
| `func_00604E00` | Kevin's own special action check (action 2, steps 0x14 and 0x1E, called by Char_CheckAimStep): it only tries a zone action or the push start for a player |
| `route_actor_phase2_3_request_release` | George's own special action check (action 2, steps 0x17 and 0x21, called by Char_CheckAimStep; File 2's copy of File 1's step_held_release_to_five_or_action_2f) |
| `func_00605130` | David's own special action check (action 2, steps 0x18 and 0x22, called by Char_CheckAimStep): it only tries a zone action or the push start for a player |
| `func_00605170` | Alyssa's own special action check (action 2, steps 0x19 and 0x23, called by Char_CheckAimStep): it only tries a zone action or the push start for a player |
| `func_00605220` | Cindy's own special action check (action 2, steps 0x1B and 0x25, called by Char_CheckAimStep): it only tries a zone action or the push start for a player |
| `Player_CheckConfirmAimRelease` | Yoko's own special action check for step 0x24 of action 2 (called by Char_CheckAimStep; for step 0x1A it calls Yoko_CheckSpecialAction instead) |
| `func_00606390` | Step 0x74 of action 1 (File 2's Char_PlayAction2DMotion): the held pose of the special way of moving of steps 0x74 to 0x7E (the one step 0x63 leads into after ... |

### [push_and_scripted_action_2d_f1.c](push_and_scripted_action_2d_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_PlayAction2DMotion` | Plays the animation D_006DC170 and keeps the character in it: nothing can hit it meanwhile |

### [push_and_scripted_drafts_f1.c](push_and_scripted_drafts_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `route_grid_slot_request_by_answer` | File 1's control check for step 0xAE of action 1 (leaning against a heavy object) |

### [push_and_scripted_paired_f1.c](push_and_scripted_paired_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `Player_StepPairedAction`.

### [push_and_scripted_play_motion.c](push_and_scripted_play_motion.c)

| Function | What it does |
|---|---|
| `Char_PlayMotionThenStep10` | George's own special action in File 1 (action 2, step 0x17; File 1's table D_006DF100 holds the eight characters' special actions at steps 0x14 to 0x1B) |
| `align_scripted_target_wait_then_move` | A character walks to a set spot and heading, waits there, then walks on a set distance and stands |
| `play_visual3f_motion2034_and_emit_sound` | Step 0xB8 of action 1 in both games: the character plays the animation D_006E77E0 names, with a sound at a set frame, then stands |

### [push_and_scripted_play_to_end_f2.c](push_and_scripted_play_to_end_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0060D7E0` | George's special action (File 2's action-2 step table f2_D_00720000, entries 0xD and 0x17): he plays the animation D_0071E010 through, and then goes on to ... |
| `func_0060E340` | The second form of Yoko's special action (File 2's action-2 step table f2_D_00720000, entry 0x1A; the first form, entry 0x10, is Char_StepTiltTurnF2): she ... |

### [push_and_scripted_tilt_and_turn.c](push_and_scripted_tilt_and_turn.c)

| Function | What it does |
|---|---|
| `Char_StepTilt` | Jim's own special action: he lies down flat, stays down while the player holds the run control, then gets up |
| `Char_StepTiltTurn` | Yoko's own special action in File 1: she tilts to the ground, turns half round (0x8000) and plays a second animation, then gets up |
| `Char_SteerWhileTurningInPlace` | Steps 0x75 and 0x76 of action 1 (File 1): in the special way of moving of steps 0x74 to 0x7E (the one step 0x63 leads into after a climb; what it looks like in ... |
| `align_states8e_8f` | Steps 0x8E and 0x8F of action 1 (File 1): the character walks to a door's spot, plays an animation there, then goes on to step 0x90 (from 0x8E) or 0x91 (from ... |

### [push_and_scripted_twins_f2.c](push_and_scripted_twins_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00607050` | Plays the looping animation D_0071DD18 and keeps the character in it: walls do not stop it, nothing can hit it, and it casts no shadow |

### [push_together_f1.c](push_together_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `count_helpers` | How many other characters push the same object with this one, in the same step |
| `Char_PushTogether` | A character pushes a heavy object in the room, together with whoever pushes it too |

### [scripted_descriptor_plays.c](scripted_descriptor_plays.c)

| Function | What it does |
|---|---|
| `play_descriptor_2dd_then_step_74` | Step 0x7D of action 1 (File 1): the character plays the animation D_006DC198, then goes back to step 0x74 (the holding pose of that special way of moving) |
| `play_descriptor_2e1_then_return` | Step 0x7E of action 1 (File 1): the character plays the animation D_006DC1A0, which ends that special way of moving, then stands in the normal action |
| `play_descriptor2e3_turn_half_circle` | Step 0xDE of action 1 (File 1): the character plays the animation D_006DC1C8, turns half round (0x8000), and goes back to step 0x74 of that special way of ... |
| `play_visual37_descriptorf6` | Step 0xB7 of action 1 (File 1): the character plays the animation D_006DC3C0 at the speed D_00239DDC (animation frames a game frame), then stands |
| `play_descriptor_2d6_with_task` | Step 0x6F of action 1 (File 1): the character plays the animation D_006DC128 while a door's model (doorModel) swings with it (Player_StartYawModelTask, kind ... |
| `initialize_resource_flag` | Step 0x6D of action 1 (File 1): the item in the character's hand is hidden, the character casts no shadow, and it plays the animation D_006DC138 and stays in ... |

Made by `tools/signs.py`.
