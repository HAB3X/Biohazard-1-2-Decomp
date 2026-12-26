# Scripted jobs

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [other characters](..) > **scripted jobs**

**This folder:** Jobs a room's script gives the computer-run characters.

## How it works

- **In the game:** jobs the room's script gives to computer-run characters: for example following a player.
- **How:** the scripted NPCs are 0x1170-byte records from `gNpcPool`, placed from the 64 records of `gNpcRecords`; each frame their update runs their state, and `Npc_StepScriptedJob` runs the job's steps and tests (is the character at its goal, who is in the room).
- **Files:** File 2 has one character's scripted job in rooms 0x3F and 0x41 (63 and 65).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [npc_walk_to_room_spot_f2.c](npc_walk_to_room_spot_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_WalkToRoomSpot` | Walks to the spot of the room, one for room 0x41 and one for the others, for as long as a scripted action does not hold it |

### [scripted_jobs.c](scripted_jobs.c)

| Function | What it does |
|---|---|
| `Job_AdvanceNpcStep` | Moves a scripted non-player character on to the next phase of its scripted job (Npc_StepScriptedJob) and clears the phase's own step counters |
| `Npc_IsNearSpot` | Answers 1 when the computer-run character is within 170 game units of spot i of its job (three set places, given as across, height, along: (9470, 500, 13160), ... |
| `refresh_script_target_cooldown_8` | Answers 1 when the computer-run character has a player to follow, else 0 |
| `Npc_GetFollowedPlayer` | Answers which player the computer-run character follows (1 to 8: the place in the list of eight player records, which holds the four players and four spare; 0 ... |
| `Npc_LetGoOfPlayer` | Lets go of the followed player once the two are in different rooms: the character stands (way 0) and follows no one |
| `motion_kind_bit_29_clear` | Answers whether bit 0x20000000 of the followed player's motion kind is clear |
| `Npc_StopFollowing` | Stops the computer-run character following its player (telling the other players when it runs on this machine): it follows no one and its "held" status bit is ... |
| `Npc_WalkToPlayer` | One frame of a computer-run character walking up to player p |
| `Npc_WalkTo` | One frame of a computer-run character walking to the place to |
| `Npc_FollowThroughDoor` | When the followed player goes through a door, makes the computer-run character follow |
| `Npc_FollowPlayer` | Every frame a computer-run character follows its player: when the two are in different rooms it lets go (Npc_LetGoOfPlayer); more than 300 game units away it ... |
| `Npc_StepScriptedJob` | Every frame of a scripted computer-run character that is alive (from step_command_by_life_status): runs the phase of its job, a set list of 16; each phase ... |
| `ScriptedNpc_Update` | Every frame of a scripted computer-run character (Npc_PlaceFromScenario gives it this update when the scenario places it; which people get it is in the ... |
| `reset_command_steps_and_mark_record` | State 0 of a scripted computer-run character, once, when it is placed: sets mark 1 on its saved record (record byte flags2; what it stands for is not known ... |
| `Npc_RecordAllowsStep` | Answers whether the character's saved record lets reset_command_steps_to_two_and_send use the owner's check in the online modes where it counts ... |
| `reset_command_steps_to_two_and_send` | State 1 of a scripted computer-run character: resets its steps and moves it on to state 2, shown |
| `set_no_hit_timer_and_restore_saved_pose` | State 5: makes the character impossible to hit (no-hit timer 0xFF) and restores its saved pose step by step |
| `Npc_StepRoomTransfer` | State 6: walks the character along its route into the next room (Npc_WalkRouteToNextRoom) |
| `step_wait_for_life_to_settle` | State 3: waits for the character's life to settle (Npc_WaitForLifeToSettle) |
| `step_conversation_turn_with_cycle` | State 7 of a scripted computer-run character: runs its turn in a conversation (Npc_StepConversationTurn, with the character's conversation record, kept from ... |
| `Npc_StepDead` | State 4, a dead character: does nothing |
| `step_command_by_life_status` | State 2 of a scripted computer-run character, every frame: while it is well (Npc_GetLifeStatus answers 0) it runs its scripted job and its turn in a ... |

### [scripted_jobs_f1.c](scripted_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `SetActorMode` | Sets the character's way (how it moves) to mode and shows it, unless it is held (status bit 0x80000: a scripted action running); a new way starts its own step ... |
| `test_character_one_present_in_room` | Answers 1 when Mark (character 1; the "character one" of the name) is in the game, in the same room as the computer-run character, and up (not dying, dead or ... |
| `test_near_position_or_event_flag8` | Answers 1 when test_near_script_position passes, or when event flag 3 is set and event flag 0x11 is clear, else 0 |
| `test_actor_signed_fcc_equals_zero` | Answers 1 when the character's scripted move has ended (its scriptKind, byte 0xFCC, is back to 0), else 0 |
| `test_near_script_position` | Answers 1 when the character is within 100 game units of a set place ((9180, 500, 13060); D_006FB678), or when room 5's mark 8 is clear (bit 8 of room 5's ... |
| `Npc_WalkToScriptPosition` | Walks the character (way 1, unless it is held: status bit 0x80000, a scripted action running) toward the idx-th of three set places ((9510, 500, 12880), (8280, ... |
| `start_scripted_motion` | Turns the character to face kind's way (0: 0; 1: 0x4000, a quarter turn; 2: 0x9000, about 200 degrees; 0x10000 is a full turn) with way 0xD (turn to a given ... |
| `finish_near_point_or_send_to_others` | Answers 1 when this step of the job is done: within 250 game units of a set place ((8390, 500, 13020); D_006FB6B8) it queues the character's change message ... |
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
| `func_006F8730` | File 2's Job_AdvanceNpcStep: moves a scripted character on to the next phase of its job (its phase number, byte 0x1168) and clears the phase's own step counters |
| `func_006F8750` | File 2: one phase of the scripted character's job |
| `func_006F8AF0` | File 2: one phase of the scripted character's job, every frame |
| `func_006F8C00` | File 2: one phase of the scripted character's job, every frame: once its turn or motion has finished (byte 0xFE8 back to 0), it stands (way 0), starts an ... |
| `func_006F8C80` | File 2: one phase of the scripted character's job, every frame: counts its wait (timer0, frames at 30 a second) down; then sets event flag 0x5D, plays scripted ... |
| `func_006F8D40` | File 2: one phase of the scripted character's job, every frame: walls do not stop it (move flag 1) |
| `Npc_WalkFixedRoute` | Until the global flag 0x10 is set, walks the actor along six fixed points, to the nearest one when its way is blocked, and on to action 0xD at the end; with ... |
| `func_006F91F0` | File 2: one phase of the scripted character's job, every frame |
| `func_006F92F0` | File 2: one phase of the scripted character's job, every frame: the same wait for player flag 0x84 as func_006F91F0 (it sets the flag past 6300 game units ... |
| `func_006F93C0` | File 2: one phase of the scripted character's job, every frame: when the character is more than 40 game units from the place it was going to (its goal, kept ... |
| `func_006F9940` | File 2: answers whether bit 0x800 of a character's motion kind (the byte at 0x54B of its record) is clear; like File 1's motion_kind_bit_29_clear |

### [scripted_jobs_goal_checks_f1.c](scripted_jobs_goal_checks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc_IsAtScriptGoal` | Answers 1 when the character is within 20 game units of its script goal |
| `Npc_AtGoalOrFlag20000` | Answers 1 when test_near_script_position passes or event flag 0x11 is set (bit 0x20000 of the first word of the event flags: the "Flag20000" of the name), else ... |

### [scripted_jobs_walk_f2.c](scripted_jobs_walk_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006F80B0` | File 2: runs every frame for a scripted computer-run character, as File 1's ScriptedNpc_Update does (File 2's code that hands it out by NPC model is still in ... |
| `func_006F8380` | File 2: state 2 of func_006F80B0, every frame: while the character lives it runs its job's step (Npc_RunRoomStep, still in assembly: the table of the phases in ... |
| `func_006F8DE0` | File 2: lets the character pass through walls for this frame (move flag 1) |
| `Npc_LetGoOfPlayerF2` | File 2: stops the character following its player (the player number at byte 0x103E, from 1) once the two are in different rooms: its way goes back to 0 (it ... |
| `refresh_script_target_cooldown_8` | File 2: answers 1 while the character has a player to follow, else 0 |

Made by `tools/signs.py`.
