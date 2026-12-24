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
| `Char_GoToDoorAndStartModelF2` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Char_GoToSpotThenPlayMotionF2` | The character goes to a spot, plays one animation there (with no shadow) and goes on to step 0x81 |
| `Char_EdgeSideways` | Normal action, step 0x82 and its twin: the character moves sideways, one way or the other, with no shadow |
| `Char_WalkToSpotThenPlayDoorEntry` | Starts a character's work at a door: it walks to the door's spot and plays the getting-into-place animation |
| `Char_EndInteractionAndWaitF2` | Ends a character's work at a door and holds its waiting animation (one for door type 0x18, one for the others) |
| `Char_EndInteractionAndHoldF2` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Char_PlayAtPushBoxF2` | The character plays one animation (D_0071DE98) at a thing in the room that can be pushed; if the thing is gone, it stands |
| `Char_PushBoxWithSoundF2` | The character plays a pushable thing's sound and the animation D_0071DEA0, sends "request 4" about the thing to the other players, then stands |
| `Char_SendPushRequestAndStandF2` | The character sends "request 4" about the pushable thing it is using, plays the animation D_0071DEA8, then stands |
| `Char_EndPushF2` | Ends a character's push of a thing in the room: the character is turned square to the room's grid and holds the animation D_0071DEB0; when the thing is gone it ... |

### [play_visual_descriptors_f1.c](play_visual_descriptors_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `play_visual34_descriptor16d` | Plays the motion D_006DC2C0 of action 0x34, then puts the actor back in action 1, standing (motion 0x2050) |
| `play_visual34_descriptor16e` | As play_visual34_descriptor16d, with the motion D_006DC2C8 |
| `initialize_visual31_and_loop` | Plays the motion D_006DC1D8 of action 0x31 and stays in it |

### [push_and_scripted.c](push_and_scripted.c)

| Function | What it does |
|---|---|
| `func_005F7770` | Returns 0 |
| `func_005F7780` | Returns 0 |
| `roll_gauge_boost_or_reset` | In its third step an actor either gains 15 on its gauge (up to 100) and says line 0x16, or loses the gauge and says line 0x17, on a coin flip; returns 1 when ... |
| `check_player_zones_and_idle_005F7CA0` | A player's zone and idle checks; returns 1 when they started an action |
| `check_player_zones_and_idle_005F7CE0` | A player's zone and idle checks; returns 1 when they started an action |
| `check_player_zones_and_idle_005F7D20` | A player's zone and idle checks; returns 1 when they started an action |
| `func_005F7D60` | Returns 0 |
| `route_actor_by_stick` | Moves the character through phases 2 to 4: leaves phase 2 on button 0x80 or once the stick's y is above -0x40, ends phase 3 at frame 10 of the second motion, ... |
| `check_player_zones_and_idle_005F7E80` | A player's zone and idle checks; returns 1 when they started an action |
| `check_player_zones_and_idle_005F7EC0` | A player's zone and idle checks; returns 1 when they started an action |
| `steer_actor_yaw` | In phases 0xA and 0xB turns the character by the left and right buttons (bits 8 and 4) and ends the phase when a held button is released; returns 1 when the ... |
| `exit_phases_4_5_by_virus_gauge` | Ends a held action whose count reaches the character's limit or whose control is let go; in sub-step 5, below the limit, lets o walk off once the motion allows ... |
| `step_held_release_to_five_or_action_2f` | When control 0x10 or 0x440 is let go, ends the held action: from sub-step 2 with its closing motion, from sub-step 3 with step 0xF |
| `check_player_zones_and_idle_005F81F0` | A player's zone and idle checks; returns 1 when they started an action |
| `check_player_zones_and_idle_005F8230` | A player's zone and idle checks; returns 1 when they started an action |
| `end_step_four_when_input_bit_10_clear` | Written this way so it rebuilds the original exactly; the game plays the same |
| `check_player_zones_and_idle_005F82E0` | A player's zone and idle checks; returns 1 when they started an action |
| `align_actor_then_play_descriptor2d3` | Written this way so it rebuilds the original exactly; the game plays the same |
| `play_resource_flagged_descriptor2d5` | Plays motion D_006DC118 with the door's model moving along and the top flag of the item in hand's object set, then turns half round and goes on to step 0x6D. ... |
| `play_resource_release_descriptors2d7_26e` | Plays motion D_006DC120 with the door's model moving along and the top flag of the item in hand's object cleared, turns half round with motion D_006DC140 and ... |
| `snap_saved_target_and_loop_descriptor2d4` | Puts o at the door's spot and heading at once and holds motion D_006DC130 there |
| `delay_resource_release` | Waits 30 frames, then plays motion D_006DC148 with the top flag of the item in hand's object cleared and a sound at frame 16, and stands |
| `align_states71_72` | Written this way so it rebuilds the original exactly; the game plays the same |
| `steer_states77_78_79` | Steps 0x77 to 0x79 of action 1: holds the moving motion D_006DC188 going straight on (0x77) or turning one way or the other (0x78, 0x79); interrupted, it goes ... |
| `steer_states7a_7b_7c` | As steer_states77_78_79, for steps 0x7A to 0x7C and motion D_006DC190 |
| `align_then_play_descriptor399` | Goes to a spot, plays motion D_006DC1D0 without a shadow and goes on to step 0x81 |
| `play_descriptors39c_39e_clear_mask2` | Plays motions D_006DC1F0 and D_006DC200 without a shadow, then stands |
| `play_side_motion_and_classify_collision` | Moves sideways (step 0x82 to one side, others to the other) without a shadow; what the probe to that side finds stops the movement or sends o on to step 0x80 |
| `finish_interaction_then_loop_ab9_pair` | Ends an interaction and holds its waiting motion, one for door type 0x18 and one for the others |
| `clear_interaction_flags_play_ab9_pair` | Leaves the zone it was using, plays the second motion of finish_interaction_then_loop_ab9_pair's two sets and stands |
| `loop_ab9_pair_descriptor_plus_three` | Holds the third motion of the same two sets |
| `play_ab9_pair_descriptor_plus_four` | Plays the fourth motion of the same two sets, then stands |
| `func_005FABC0` | Plays motion D_0023AC48, then stands |
| `complete_interaction_and_wait_timed` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Char_StepReleasePair` | Releases a paired actor: plays the release motion and clears the hold flag on both characters |
| `Char_HoldAtGrid` | Turns o square to the grid and holds motion D_006DC360 at a room grid object; when the object is gone o stands |
| `Char_PlayMotionAtGrid` | Plays motion D_006DC368 at a room grid object; when the object is gone o stands |
| `Char_PushGridWithSound` | Plays the room grid object's sound and motion D_006DC370, sends request 4 about the object, then stands |
| `Char_SendGridRequest4AndPlay` | Sends request 4 about the room grid object o uses, plays motion D_006DC378, then stands |
| `Char_EndGridPush` | Ends o's push of a room grid object: turns o square to the grid and holds motion D_006DC388; when the object is gone o stands |
| `Char_GoToDoorAndTurnAround` | Written this way so it rebuilds the original exactly; the game plays the same |
| `play_visual36_descriptors125_126` | Plays motions D_006DC3B0 and D_006DC3B8 one after the other, then stands |
| `hold_visual1e_secondary_descriptor` | Holds motion D_006DC410 on top of the standing one until sub-step 0xFF, then plays D_006DC418 and stands; the standing motion is the unhurt one whatever its ... |
| `Char_PlayBlowAndFollowUp` | Plays the blow D_006DC428 and, when it hit something (0x116), the follow-up D_006DC430, then stands |
| `Char_PlayMotionAndHoldGunLevel` | Plays motion D_006DC440, then holds D_006DC448 with the gun level until sub-step 0xFF asks for the closing motion D_006DC450, and stands |
| `Char_PlayMotionAndUseUpItem` | Plays motion D_006DC4B0, uses up the carried item 0x198 at frame 16 and stands |
| `Char_LevelGunAndPlayShort` | As Char_LevelGunAndPlay, with motion D_006DC4D0 and 10 frames (24 in File 2; half at double speed) |
| `Char_LevelGunAndPlay` | Levels the gun and plays motion D_0023AC50, with 0x32 set to 60 frames (30 at double speed), then stands |
| `play_visual_42_then_return` | Plays motion D_0023AC58, then stands |
| `count_other_actors_in_motion_8` | Counts the other players whose action code (unk54F) is 8 and whose unkCB0 is this actor's |
| `play_visual33_exit_descriptors` | Plays the motion that ends an interaction (steps 0x92 to 0x95, another one when in danger), then stands; the first two also make a sound (kind 0 in File 1, 3 ... |

### [push_and_scripted_f1.c](push_and_scripted_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_StartAction1Step` | Starts action 1 with the given step |
| `Grid_SettleSharedPusher` | Settles who owns a room object several players push: an actor without an object restarts action 1 in motion 0x2050; one next to another pusher of the same ... |
| `Char_YieldSharedGrid` | Gives up a shared room object when another player holding the same one has a lower player number: an actor without an object restarts action 1 in motion ... |
| `Char_JoinSharedGridPush` | Joins a push of a shared room object: an actor without an object stands again in motion 0x2050, one whose flags word (0xF80) lacks bit 0 goes to step 0xB1 |

### [push_and_scripted_f2.c](push_and_scripted_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00604230` | Returns 0 |
| `func_00604240` | Returns 0 |
| `Player_RollCritChance` | In step 3 a coin flip either raises the player's value at 0xBD4 by 10 (to at most 100) and shows text 0x16, or clears it and shows text 0x17 |
| `func_00604B80` | Returns 0 |
| `route_actor_by_stick` | Action-phase handler: phase 2 moves to phase 3 on flag 0x80 or when the stick value at 0xFB6 is above -0x40, phase 3 ends once the value at 0x204 reaches 10, ... |
| `check_virus_gauge_full` | Action-phase handler: a player whose virus count has reached the character's limit drops what they hold and goes to action 4 step 9 (returning 1) |
| `steer_actor_yaw` | Action-phase handler for steps 0xA and 0xB: turns the actor left or right by 364 units a frame (twice that with the option byte set) while the left or right ... |
| `func_00605820` | Action-state handler: marks the actor busy (status flags, byte 0x54B = 0x2B), starts the motion set entry at D_0071DC78 (phase 0 sets the state up and falls ... |
| `play_descriptor_2d6_with_task` | Plays the motion reference of descriptor 0x2D6 with the actor flags set and binds a callback task, waits for the animation and then returns to the base action ... |
| `Char_SteerWhileTurningInPlace` | Turns the actor by its turn speed, one way in step 0x75 and the other in step 0x76, while it holds motion 0x2DE; goes to action 1 step 0x74 when the motion set ... |
| `steer_states77_78_79` | Plays motion 0x2DE: step 0x77 without turning, steps 0x78 and 0x79 turning the actor one way or the other by its turn speed; goes to action 1 step 0x74 when ... |
| `steer_states7a_7b_7c` | Plays motion 0x2DF: step 0x7A without turning, steps 0x7B and 0x7C turning the actor one way or the other by its turn speed; goes to action 1 step 0x74 when ... |
| `play_descriptor_2dd_then_step_74` | Plays the motion reference of descriptor 0x2DD, waits for the animation and switches to action 1 step 0x74 |
| `play_descriptor_2e1_then_return` | Plays the motion reference of descriptor 0x2E1, waits for the animation and then returns to the base action with motion 0x2050 |
| `play_descriptor2e3_turn_half_circle` | Plays the motion reference of descriptor 0x2E3, then turns the actor half a circle and switches to action 1 step 0x74 |
| `play_visual37_descriptorf6` | Plays visual 0x37 at the global animation speed: starts its motion reference, waits for the animation and then returns to the base action with motion 0x2050 |
| `play_visual_42_then_return` | Plays visual 0x42 at unit rate: starts its motion reference, waits for the animation and then returns to the base action with motion 0x2050 |
| `func_0060F750` | The player with status flag 0x20000000 whose byte at 0xCC0 equals the given actor's; NULL when there is none |
| `func_0060F7C0` | Passes the pool entry of the actor's character to func_007101B0 when the entry is in use and shown |

### [push_and_scripted_9_f2.c](push_and_scripted_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00604AC0` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00604B00` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00604B40` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00604CA0` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00604E00` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `route_actor_phase2_3_request_release` | Ends a held action once button 0x10, or both buttons of 0x440, are let go: step 2 goes on to step 5 and tells the others, step 3 goes to action 2, substate 0xF |
| `func_00605130` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00605170` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00605220` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `Player_CheckConfirmAimRelease` | Ends a held action once button 0x20, or both buttons of 0x440, are let go: step 2 goes on to step 5 and tells the others, step 3 goes to action 2, substate 0x13 |
| `func_00606390` | Plays the looping motion of action 0x2D and ticks its animation |

### [push_and_scripted_action_2d_f1.c](push_and_scripted_action_2d_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Char_PlayAction2DMotion` | Plays the motion D_006DC170 of action 0x2D and stays in it |

### [push_and_scripted_drafts_f1.c](push_and_scripted_drafts_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `route_grid_slot_request_by_answer` | Decides, from the server's answer (online) or the number of other actors sharing the room object, whether the actor keeps pushing it or lets go |

### [push_and_scripted_paired_f1.c](push_and_scripted_paired_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `Player_StepPairedAction`.

### [push_and_scripted_play_motion.c](push_and_scripted_play_motion.c)

| Function | What it does |
|---|---|
| `Char_PlayMotionThenStep10` | Plays the motion D_006DC4A0 names and goes on to step 0x10 when it ends; entered at sub-step 5, it goes on to step 0xF at frame 40 |
| `align_scripted_target_wait_then_move` | Walks to a spot and heading, waits there for a set number of frames, then walks on for a set distance and stands |
| `play_visual3f_motion2034_and_emit_sound` | Plays the motion D_006E77E0 names, with sound 0x28 at the frame given for the character's motion set and condition, then stands |

### [push_and_scripted_play_to_end_f2.c](push_and_scripted_play_to_end_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0060D7E0` | Plays the motion D_0071E010 to its end and goes on to action 2, substate 0x10; from step 5 it goes to substate 0xF as soon as frame 40 is past |
| `func_0060E340` | Plays the motion D_0071E088 to its end and goes on to action 2, substate 0x14; from step 5 it goes to substate 0x13 as soon as frame 40 is past |

### [push_and_scripted_tilt_and_turn.c](push_and_scripted_tilt_and_turn.c)

| Function | What it does |
|---|---|
| `Char_StepTilt` | Tilts the character to the ground over the length of a motion, holds the pose, then tilts it back up |
| `Char_StepTiltTurn` | Tilts like Char_StepTilt, but turns the character half way round first and times the tilt against half the motion |
| `Char_SteerWhileTurningInPlace` | Steers the character left or right while it plays the turn-in-place motion |

Drafts that do not match the game yet: `align_states8e_8f`.

### [push_and_scripted_twins_f2.c](push_and_scripted_twins_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00607050` | Plays the looping motion of action 0x31 and ticks its animation |

### [push_together_f1.c](push_together_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `count_helpers` | How many others push the same object with this character |
| `Char_PushTogether` | Pushes an object of the room, together with whoever pushes it too: more hands push faster |

### [scripted_descriptor_plays.c](scripted_descriptor_plays.c)

| Function | What it does |
|---|---|
| `play_descriptor_2dd_then_step_74` | Plays the motion D_006DC198 of action 0x2D, then puts the actor in action 1, substate 0x74 |
| `play_descriptor_2e1_then_return` | Plays the motion D_006DC1A0 of action 0x2D, then puts the actor back in action 1, standing (motion 0x2050) |
| `play_descriptor2e3_turn_half_circle` | Plays the motion D_006DC1C8 of action 0x2D, then turns the actor half a circle and puts it in action 1, substate 0x74 |
| `play_visual37_descriptorf6` | Plays the motion D_006DC3C0 of action 0x37 at speed D_00239DDC, then puts the actor back in action 1, standing (motion 0x2050); a pending motion change puts it ... |
| `play_descriptor_2d6_with_task` | Plays the motion D_006DC128 of action 0x2B, with the task that holds the room model unkABB, then puts the actor back in action 1, standing (motion 0x2050) |
| `initialize_resource_flag` | Clears the top flag of the object in hand, then plays the motion D_006DC138 of action 0x2B and stays in it |

Made by `tools/signs.py`.
