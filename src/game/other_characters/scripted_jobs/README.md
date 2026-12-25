# Scripted jobs

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [other characters](..) > **scripted jobs**

**This folder:** Scripted jobs of computer-run characters.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [scripted_jobs.c](scripted_jobs.c)

| Function | What it does |
|---|---|
| `Job_AdvanceNpcStep` | Moves a scripted non-player character on to the next phase of its scripted job (Npc_StepScriptedJob) and clears the phase's own step counters |
| `Npc_IsNearSpot` | Answers 1 when the non-player character is within 170 game units of spot i of its job (D_006FB650) |
| `refresh_script_target_cooldown_8` | Answers 1 when the non-player character has a player to follow |
| `Npc_GetFollowedPlayer` | Answers the player (1 to 8; 0 none) the non-player character follows |
| `Npc_LetGoOfPlayer` | Lets go of the followed player once the two are in different rooms |
| `motion_kind_bit_29_clear` | Answers whether bit 0x20000000 of player p's motion kind is clear; motionKind is one byte, so it always answers 1 |
| `Npc_StopFollowing` | Stops the non-player character following its player (telling the other players when it runs on this machine) and clears its "held" status bit |
| `Npc_WalkToPlayer` | One frame of a non-player character walking up to player p: it heads for where p stands, or, when a wall is in the way (or its part flag 1 at 0x16C is set), ... |
| `Npc_WalkTo` | One frame of a non-player character walking to point to: as Npc_WalkToPlayer, stopping within 50 game units |
| `Npc_FollowThroughDoor` | When the followed player goes through a door, makes the non-player character follow: to another room (when its model is loaded there and the rooms are ... |
| `Npc_FollowPlayer` | Every frame a non-player character follows its player: more than 300 game units away it stops following; at a door it follows through; more than 100 away it ... |
| `Npc_StepScriptedJob` | Every frame of a scripted non-player character that is alive (from step_command_by_life_status): runs the phase of its job, a fixed list of 16; each phase ... |
| `ScriptedNpc_Update` | Every frame of a scripted non-player character (Npc_PlaceFromScenario sets it as its update): runs the step for its state (0 reset, 1 start, 2 alive, 3 dying, ... |
| `reset_command_steps_and_mark_record` | State 0: marks the character's record (flag 1), resets all its steps and actions, shows it (unless held), starts phase 0 and goes on to state 1 |
| `Npc_RecordAllowsStep` | Answers whether the character's record lets it start in the network modes |
| `reset_command_steps_to_two_and_send` | State 1: resets the character's steps and goes on to state 2, shown; in the network modes only on the machine that runs it (Room_ActorIsOurs), which tells the ... |
| `set_no_hit_timer_and_restore_saved_pose` | State 5: makes the character impossible to hit (no-hit timer 0xFF) and restores its saved pose step by step |
| `Npc_StepRoomTransfer` | State 6: walks the character along its route into the next room (Npc_WalkRouteToNextRoom) |
| `step_wait_for_life_to_settle` | State 3: waits for the character's life to settle (Npc_WaitForLifeToSettle) |
| `step_conversation_turn_with_cycle` | State 7: runs the character's conversation turn with its cycle at 0x10A4 |
| `Npc_StepDead` | State 4, a dead character: does nothing |
| `step_command_by_life_status` | State 2: while the character is alive (Npc_GetLifeStatus 0) it runs its scripted job and conversation turn; status 1 moves it to state 3, anything else to ... |

### [scripted_jobs_f1.c](scripted_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `SetActorMode` | Unless the character is held (status bit 0x80000), puts it on way mode (its actions start again when the way changes) and shows it |
| `test_character_one_present_in_room` | Answers 1 when Mark is in the game, in the same room as the character and free (none of status bits 0x1F0) |
| `test_near_position_or_event_flag8` | Answers 1 when test_near_script_position passes, or when event flag 3 is set and event flag 0x11 is clear |
| `test_actor_signed_fcc_equals_zero` | Answers 1 when the character's scripted request has ended (scriptKind is 0) |
| `test_near_script_position` | Answers 1 when the character is within 100 game units of a fixed place (D_006FB678), or when bit 3 of D_0048AFEC is clear |
| `Npc_WalkToScriptPosition` | Walks the character towards the idx-th of three fixed places (D_006FB690), kept as its goal, on way 1 (unless it is held, status bit 0x80000) |
| `start_scripted_motion` | Turns the character to face kind's way (0: 0, 1: 0x4000, a quarter turn; 2: 0x9000, of the 0x10000-a-turn angle), plays way 0xD and tells the other players; ... |
| `finish_near_point_or_send_to_others` | Answers 1 when the step is done: within 250 game units of a fixed place (D_006FB6B8) it queues the character's message; else, while bit 3 of D_0048AFEC is ... |
| `Npc_StepFollowPlayer` | Makes the character follow a player (Npc_FollowPlayer) |

### [scripted_jobs_f2.c](scripted_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006F8330` | State 5 (File 1's set_no_hit_timer_and_restore_saved_pose): makes the character impossible to hit (no-hit timer 0xFF) and restores its saved pose step by step |
| `func_006F8340` | State 6 (File 1's Npc_StepRoomTransfer): walks the character along its route into the next room |
| `func_006F8350` | State 3 (File 1's step_wait_for_life_to_settle): waits for the character's life to settle |
| `func_006F8360` | State 7 (File 1's step_conversation_turn_with_cycle): runs the character's conversation turn |
| `func_006F8370` | State 4 (File 1's Npc_StepDead), a dead character: does nothing |
| `func_006F8730` | File 2's Job_AdvanceNpcStep: moves a scripted character on to the next phase of its job (unk1168) and clears the phase's step counters |
| `func_006F8750` | One phase of a File 2 scripted character's job (room 0x3F or 0x41, 63 or 65); nothing in our C names it yet (its phase table is still assembly) |
| `func_006F8AF0` | One phase of a File 2 scripted character's job (room 0x3F or 0x41, 63 or 65); nothing in our C names it yet (its phase table is still assembly) |
| `func_006F8C00` | One phase of a File 2 scripted character's job (room 0x3F or 0x41, 63 or 65); nothing in our C names it yet (its phase table is still assembly) |
| `func_006F8C80` | One phase of a File 2 scripted character's job (room 0x3F or 0x41, 63 or 65); nothing in our C names it yet (its phase table is still assembly) |
| `func_006F8D40` | One phase of a File 2 scripted character's job (room 0x3F or 0x41, 63 or 65); nothing in our C names it yet (its phase table is still assembly) |
| `Npc_WalkFixedRoute` | Until the global flag 0x10 is set, walks the actor along six fixed points, to the nearest one when its way is blocked, and on to action 0xD at the end; with ... |
| `func_006F91F0` | One phase of a File 2 scripted character's job (room 0x3F or 0x41, 63 or 65); nothing in our C names it yet (its phase table is still assembly) |
| `func_006F92F0` | One phase of a File 2 scripted character's job (room 0x3F or 0x41, 63 or 65); nothing in our C names it yet (its phase table is still assembly) |
| `func_006F93C0` | One phase of a File 2 scripted character's job (room 0x3F or 0x41, 63 or 65); nothing in our C names it yet (its phase table is still assembly) |
| `func_006F9940` | Answers whether bit 0x800 of the character's byte at 0x54B (its motion kind) is clear |

Drafts that do not match the game yet: `func_006F89F0`.

### [scripted_jobs_goal_checks_f1.c](scripted_jobs_goal_checks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc_IsAtScriptGoal` | Answers 1 when the character is within 20 game units of its script goal |
| `Npc_AtGoalOrFlag20000` | Answers 1 when test_near_script_position passes or event flag 0x11 is set |

### [scripted_jobs_walk_f2.c](scripted_jobs_walk_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006F80B0` | Runs every frame for a computer-run character: File 2's NPC pool (still in assembly) gives it as the update by NPC model, as File 1 does ScriptedNpc_Update |
| `func_006F8380` | State 2 of func_006F80B0, every frame: while the character lives it runs its job step (Npc_RunRoomStep) and its conversation turn |
| `func_006F8DE0` | Lets the character pass through walls for this frame (bit 0 of its move flags) |
| `Npc_LetGoOfPlayerF2` | Stops the character following its player (number unk103E - 1) once the two are in different rooms: it goes back to state 0 and follows no one |
| `refresh_script_target_cooldown_8` | On the machine that runs the character: looks for the player it should follow, at most once every 8 frames (about a quarter of a second) after a change, and ... |

Made by `tools/signs.py`.
