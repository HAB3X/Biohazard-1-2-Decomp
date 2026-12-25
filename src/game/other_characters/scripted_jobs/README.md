# Scripted jobs

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [other characters](..) > **scripted jobs**

**This folder:** Scripted jobs of computer-run characters.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [scripted_jobs.c](scripted_jobs.c)

| Function | What it does |
|---|---|
| `Job_AdvanceNpcStep` | Starts NPC n's next step: unkFD0 cleared, the step count up |
| `Npc_IsNearSpot` | Whether the NPC is within 170 of spot i |
| `refresh_script_target_cooldown_8` | Whether it has a player to follow: online only for its owner (Room_ActorIsOurs), it looks (Npc_FindWantedTarget) every 8 frames and takes the one found |
| `Npc_GetFollowedPlayer` | The player it follows (0x1020, 1-based; 0 none): while held (0xBA0 & 0x80000) the one holding it (0xC66), else it lets go of one that's down (0xBA0 & 0x1E0) ... |
| `Npc_LetGoOfPlayer` | Lets go of its player once they're in different rooms; always 1 |
| `motion_kind_bit_29_clear` | Always 1 (a byte tested against 0x20000000) |
| `Npc_StopFollowing` | Stops following (telling the others if it's ours) and isn't held any more |
| `Npc_WalkToPlayer` | Walking up to player p: aims at where they stand (or, past a wall or with the 0x78th part flag, Nav_NextPoint's way round), and stops within 100 or blocked |
| `Npc_WalkTo` | Walking to `to`: as Npc_WalkToPlayer, stopping within 50 |
| `Npc_FollowThroughDoor` | Follows the tracked player into a door or room transition, or walks to the nearer side of the doorway |
| `Npc_FollowPlayer` | Following its player (0x1020): stays put near (100), walks up (Npc_WalkToPlayer) further away, and gives up past 300 |
| `Npc_StepScriptedJob` | An NPC's scripted job (0x1150): each step calls Job_AdvanceNpcStep once it's done |
| `ScriptedNpc_Update` | The per-frame update of a scripted NPC: the step of its current state (0 to 7), then its reduced player step, its queued message and what it tells the other ... |
| `reset_command_steps_and_mark_record` | State 0: its record marked, everything reset, then state 1 (shown unless it is gone) |
| `Npc_RecordAllowsStep` | Whether the NPC's record lets it go on in the network modes: File 2 waits until the record's byte 3 is clear |
| `reset_command_steps_to_two_and_send` | State 1: on to state 2 (in the network modes once Room_ActorIsOurs allows it) |
| `set_no_hit_timer_and_restore_saved_pose` | Sets the NPC's no-hit timer to 0xFF, then restores its saved pose step by step |
| `Npc_StepRoomTransfer` | Runs the NPC's route-endpoint and room-transfer sequence |
| `step_wait_for_life_to_settle` | Waits for the NPC's life to settle |
| `step_conversation_turn_with_cycle` | Turns the NPC through its conversation cycle stored at offset 0x10A4 |
| `Npc_StepDead` | State 4, which step_command_by_life_status picks for a dead NPC: does nothing |
| `step_command_by_life_status` | State 2: alive (Npc_GetLifeStatus 0), or on to state 3 (1) or 4 (dead) |

### [scripted_jobs_f1.c](scripted_jobs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `SetActorMode` | Unless the actor is held, moves it to a mode (restarting its actions if the mode changes) and shows it |
| `test_character_one_present_in_room` | Tells whether an active player of kind 1 is in the same room as the actor and has none of the flags 0x1F0 |
| `test_near_position_or_event_flag8` | 1 when the script position test passes, or when bit 3 of gWorldState.flagBanks[6] is set and bit 17 is clear |
| `test_actor_signed_fcc_equals_zero` | Tells whether the NPC's byte at 0xFCC is zero |
| `test_near_script_position` | Tells whether the actor is within 100 units of the fixed script position or script flag bit 3 is clear |
| `Npc_WalkToScriptPosition` | Walks the actor to the idx-th of three fixed script positions (D_006FB690), kept as its goal at 0x1124; unless flag 0x80000 is set it also shows the actor and, ... |
| `start_scripted_motion` | Starts an actor's scripted motion: turns it as the kind says, puts it in mode 0xD and queues the publication; once the publication is done it puts the actor ... |
| `finish_near_point_or_send_to_others` | Within 250 units of the fixed script position: queues the publication mode and finishes; otherwise, unless bit 3 of D_0048AFEC is set, publishes the actor ... |
| `Npc_StepFollowPlayer` | Calls Npc_FollowPlayer with its arguments |

### [scripted_jobs_f2.c](scripted_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006F8330` | Sets unk32 to 0xFF and steps its saved-position restore sequence |
| `func_006F8340` | State 6 of an NPC: steps its walk to the end of its route and into the next room |
| `func_006F8350` | State 3 of an NPC (dying): looks for a change of its command |
| `func_006F8360` | Steps the NPC's conversation turn (Npc_StepConversationTurn) |
| `func_006F8370` | Empty function |
| `func_006F8730` | Clears the actor's transition bytes and counts one more transition |
| `func_006F8750` | In states 0x3F and 0x41 the actor starts a new transition and sends it; state 0x41 also sets flag 0x4000 |
| `func_006F8AF0` | Within 20 units of its goal the actor sends a new transition (state 0xD when it is in state 0x41), or sends the exit transition 0xA while state 0x3F and global ... |
| `func_006F8C00` | Once the actor's first pose has finished it returns to state 0 and sends a new transition |
| `func_006F8C80` | Counts the timer down; when it runs out, sets event flag 0x5D, starts pose 0x65C in state 8 and sends a new transition |
| `func_006F8D40` | Starts pose 0x654 in state 8 at a fixed spot while the first pose is not running |
| `Npc_WalkFixedRoute` | Until the global flag 0x10 is set, walks the actor along six fixed points, to the nearest one when its way is blocked, and on to action 0xD at the end; with ... |
| `func_006F91F0` | Waits for the global flag 0x10 (set once the actor passes z 6300), then plays its scripted step 0xAD and sends a new transition 0xA |
| `func_006F92F0` | The same wait for global flag 0x10 without the transition: it returns the actor to state 0 |
| `func_006F93C0` | Starts a fresh transition and sends it when the actor is more than 40 units from the point it saved |
| `func_006F9940` | Returns 1 |

Drafts that do not match the game yet: `func_006F89F0`.

### [scripted_jobs_goal_checks_f1.c](scripted_jobs_goal_checks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc_IsAtScriptGoal` | Tells whether the actor is within 20 units of its script goal (0x1124) |
| `Npc_AtGoalOrFlag20000` | Tells whether the actor has reached its script position or global flag 0x20000 is set |

### [scripted_jobs_walk_f2.c](scripted_jobs_walk_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006F80B0` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `func_006F8380` | While the NPC is well, runs its own step and its conversation turn; otherwise sets its state (3 hurt, 4 dead, with event flag 0x50 and its health cleared) and ... |
| `func_006F8DE0` | Sets bit 0 of the actor's flags at 0x546 |
| `Npc_LetGoOfPlayerF2` | Has the NPC stop following player unk103E - 1 (state 0) once the two are in different rooms; returns 1 |
| `refresh_script_target_cooldown_8` | Looks for the player the NPC follows, at most once in eight frames after a change; returns whether it has one |

Made by `tools/signs.py`.
