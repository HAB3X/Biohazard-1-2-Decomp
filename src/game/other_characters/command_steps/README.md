# Command steps

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [other characters](..) > **command steps**

**This folder:** Steps of the commands of computer-run characters.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [command_steps.c](command_steps.c)

| Function | What it does |
|---|---|
| `reset_steps_and_set_action_one` | State 0 of Npc26_Update (and File 2's func_006A54C0): clears the character's script steps, action and way and goes to state 1 |

### [command_steps_f1.c](command_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc0C_Update` | Runs every frame for a computer-run character of NPC model 0x0C (the NPC pool gives it this update by model when the scenario places it): runs the step for its ... |
| `initialize_room_route_reset` | State 0 of Npc0C_Update: clears the character's script steps, action and way (its walk-and-motion program), goes to state 1 and, unless it is held (status bit ... |
| `Npc_SetCommandStep2` | State 1 of Npc0C_Update: goes to state 2 (its scripted steps) and shows the character |
| `func_00692210` | State 5 of Npc0C_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `func_00692220` | State 6 of Npc0C_Update: walks the character's route to the next room (Npc_WalkRouteToNextRoom) |
| `func_00692230` | State 3 of Npc0C_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `Npc0C_ConversationTurn` | State 7 of Npc0C_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `func_00692250` | State 4 of Npc0C_Update (dead): does nothing |
| `advance_demo_room_script_phase` | Moves a character's scripted scene on to its next phase and clears the phase's steps |
| `start_motion_six_then_wait_fcc` | Phase 1 of the room 8 scene (dispatch_room8_four_demo_phases): starts the character's way 6, shows it and forces room camera 7; then, once its request has ... |
| `Npc_StepRoom8DemoTalk` | Phase 2 of the room 8 scene, every frame: the character plays its scripted requests 0x64A (three times, turned to 0x271C, 55 degrees of the 0x10000-a-turn ... |
| `Npc_StepRoom8DemoExit` | Phase 3 of the room 8 scene: the character turns 0x58E4 (125 degrees of the 0x10000-a-turn angle), walks off and sets event flag 3, and the forced camera is ... |
| `Npc_StepRoom11Patrol` | The room 11 scene, every frame: the character walks back and forth along three points (gRoom11PatrolPoints) |
| `Npc26_Update` | Runs every frame for a computer-run character of NPC model 0x26, 0x79, 0x7C or 0x84 (the NPC pool gives it this update by model): runs the step for its state, ... |
| `Npc26_Start` | State 1 of Npc26_Update: goes to state 2, shows the character and steps its conversation turn |
| `func_00692ED0` | State 5 of Npc26_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `func_00692EE0` | State 6 of Npc26_Update: walks the character's route to the next room (Npc_WalkRouteToNextRoom) |
| `func_00692EF0` | State 3 of Npc26_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `Npc26_ConversationTurn` | State 7 of Npc26_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `func_00692F10` | State 4 of Npc26_Update (dead): does nothing |
| `admit_actor_6c_command_sequence` | Starts the character's command phase in the scenarios that use it: Outbreak (1), Hellfire (2) and The Hive (28), and in Below Freezing Point (35) only for NPC ... |

### [command_steps_f2.c](command_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A54C0` | Runs every frame for a computer-run character: File 2's NPC pool (still in assembly) gives it as the update by NPC model, as File 1 does Npc26_Update |
| `func_006A55F0` | State 1 of func_006A54C0: goes to state 2, shows the character and steps its conversation turn |
| `func_006A5640` | State 7 of func_006A54C0: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `func_006A5660` | State 2 of func_006A54C0, every frame: while the character lives it runs its scene (admit_actor_6c_command_sequence) and its conversation turn |
| `admit_actor_6c_command_sequence` | Every frame while the character lives: runs its scene (Npc_HoldCommandPhaseMove) in the scenarios that use it: Outbreak (1), Hellfire (2) and The Hive (28), ... |
| `request_command_phase_move` | Starts scripted request 0x64D: the character takes way 8 (its actions start again when it was on another way) unless it is held (status bit 0x8000000), and the ... |
| `Npc_HoldCommandPhaseMove` | The scene of admit_actor_6c_command_sequence, every frame: plays scripted request 0x64D, starting it again each time it ends |
| `GiantBee_Init` | Sets up a giant bee when the room places it (the first entry of the giant bee's step table): its hit sphere and collision, its floor height, its first action ... |

### [command_steps_small_f2.c](command_steps_small_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A5610` | State 5 of func_006A54C0: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `func_006A5620` | State 6 of func_006A54C0: walks the character's route into the next room (func_00600A70) |
| `func_006A5630` | State 3 of func_006A54C0: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `func_006A5650` | State 4 of func_006A54C0 (dead): does nothing |

### [room8_command_steps_f1.c](room8_command_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `classify_command_admission_or_tick_room8` | State 2 of Npc0C_Update, every frame: while the character lives it runs its room 8 or room 11 scene (dispatch_room8_four_demo_phases) and its conversation turn |
| `dispatch_room8_four_demo_phases` | Every frame while the character lives: in room 8 runs the step of its scene for its phase (0 wait hidden for event flag 2, 1 its first way and camera, 2 the ... |
| `gate_actor_6c_command_adapter` | State 2 of Npc26_Update, every frame: while the character lives it runs its scene (admit_actor_6c_command_sequence) and its conversation turn |

### [start_command.c](start_command.c)

| Function | What it does |
|---|---|
| `request_6c_command` | Starts scripted request 0x64D: the character takes way 8 (its actions start again when it was on another way) unless it is held, and the request is marked as ... |
| `initialize_actor_6c_command_phase` | The scene of admit_actor_6c_command_sequence, every frame: plays scripted request 0x64D, starting it again each time it ends |

### [wait_global4_then_resolve_target_enqueue_f1.c](wait_global4_then_resolve_target_enqueue_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `wait_global4_then_resolve_target_enqueue` | Phase 0 of the room 8 scene, every frame: the character stays hidden until event flag 2 is set; then it is put at its door place (Switch_PlaceById) and its ... |

Made by `tools/signs.py`.
