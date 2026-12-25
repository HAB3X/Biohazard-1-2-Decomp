# Command steps

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [other characters](..) > **command steps**

**This folder:** The steps a computer-run character goes through to carry out each command.

## How it works

- **In the game:** the steps a computer-run character goes through to carry out each command, such as the scenes in rooms 8 and 11 of File 1.
- **How:** state 0 sets the character up (`command_steps.c`, both games); later states run its scene phase by phase. One scene plays scripted motion 0x64D over and over (`start_command.c`).
- **Not worked out yet:** which people NPC models 0x0C and 0x26 are.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [command_steps.c](command_steps.c)

| Function | What it does |
|---|---|
| `reset_steps_and_set_action_one` | State 0 of Npc26_Update (File 1) and of File 2's func_006A54C0: clears the character's scene steps, its actions and its way (back to 0, standing) and moves it ... |

### [command_steps_f1.c](command_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc0C_Update` | Runs every frame for a computer-run character of NPC model 0x0C (12; which person it is is not known yet; the NPC code gives it this update by its model when ... |
| `initialize_room_route_reset` | State 0 of Npc0C_Update: clears the character's scene steps, actions and way (back to 0, standing) and moves it on to state 1 (start); unless it is held ... |
| `Npc_SetCommandStep2` | State 1 of Npc0C_Update: goes to state 2 (its scripted steps) and shows the character |
| `func_00692210` | State 5 of Npc0C_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `func_00692220` | State 6 of Npc0C_Update: walks the character's route to the next room (Npc_WalkRouteToNextRoom) |
| `func_00692230` | State 3 of Npc0C_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `Npc0C_ConversationTurn` | State 7 of Npc0C_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `func_00692250` | State 4 of Npc0C_Update (dead): does nothing |
| `advance_demo_room_script_phase` | Moves a character's scripted scene on to its next phase and clears the phase's steps |
| `start_motion_six_then_wait_fcc` | Phase 1 of the room 8 scene: the character starts way 6 (using a zone of the room), is shown, and the room is seen from camera 7 |
| `Npc_StepRoom8DemoTalk` | Phase 2 of the room 8 scene, every frame: the character plays scripted motions while six lines of speech show |
| `Npc_StepRoom8DemoExit` | Phase 3 of the room 8 scene: the character turns 0x58E4 (125 degrees; 0x10000 is a full turn) and turns to face 0x8000, half a turn (way 3), event flag 3 is ... |
| `Npc_StepRoom11Patrol` | The room 11 scene, every frame: the character walks back and forth along three points (gRoom11PatrolPoints) |
| `Npc26_Update` | Runs every frame for a computer-run character of NPC model 0x26, 0x79, 0x7C or 0x84 (38, 121, 124 or 132; which people they are is not known yet; the NPC code ... |
| `Npc26_Start` | State 1 of Npc26_Update: goes to state 2, shows the character and steps its conversation turn |
| `func_00692ED0` | State 5 of Npc26_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `func_00692EE0` | State 6 of Npc26_Update: walks the character's route to the next room (Npc_WalkRouteToNextRoom) |
| `func_00692EF0` | State 3 of Npc26_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `Npc26_ConversationTurn` | State 7 of Npc26_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `func_00692F10` | State 4 of Npc26_Update (dead): does nothing |
| `admit_actor_6c_command_sequence` | Starts the scene of a model-0x26 kind of character (initialize_actor_6c_command_phase) in the scenarios that have it: Outbreak (1), Hellfire (2) and The Hive ... |

### [command_steps_f2.c](command_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A54C0` | File 2: runs every frame for a computer-run character of the same kind as File 1's Npc26_Update (NPC models 0x26, 0x79, 0x7C, 0x84 in File 1; File 2's code ... |
| `func_006A55F0` | State 1 of func_006A54C0: goes to state 2, shows the character and steps its conversation turn |
| `func_006A5640` | State 7 of func_006A54C0: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `func_006A5660` | State 2 of func_006A54C0, every frame: while the character lives it runs its scene (admit_actor_6c_command_sequence) and its conversation turn |
| `admit_actor_6c_command_sequence` | File 2: every frame while the character lives, runs its scene (Npc_HoldCommandPhaseMove: a scripted motion played over and over) in the scenarios that have it: ... |
| `request_command_phase_move` | File 2: starts scripted motion 0x64D (what it looks like is not known yet): the character takes way 8 (play a scripted motion; its actions start again when it ... |
| `Npc_HoldCommandPhaseMove` | File 2: the scene of admit_actor_6c_command_sequence, every frame while the character lives: plays scripted motion 0x64D, starting it again each time it ends |
| `GiantBee_Init` | File 2: sets up a giant bee when the room places it (the first entry of the giant bee's list of steps) |

### [command_steps_small_f2.c](command_steps_small_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A5610` | State 5 of func_006A54C0: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `func_006A5620` | File 2: state 6 of func_006A54C0: walks the character along its route into the next room (func_00600A70, still in assembly: File 2's walk, as File 1's ... |
| `func_006A5630` | State 3 of func_006A54C0: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `func_006A5650` | State 4 of func_006A54C0 (dead): does nothing |

### [room8_command_steps_f1.c](room8_command_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `classify_command_admission_or_tick_room8` | State 2 of Npc0C_Update (NPC model 0x0C), every frame: while the character lives it runs its room 8 or room 11 scene (dispatch_room8_four_demo_phases) and its ... |
| `dispatch_room8_four_demo_phases` | Every frame while the character lives: in room 8 runs the step of its scene for its phase (0 wait hidden for event flag 2, 1 its first way and camera, 2 the ... |
| `gate_actor_6c_command_adapter` | State 2 of Npc26_Update (NPC models 0x26, 0x79, 0x7C, 0x84), every frame: while the character lives it runs its scene (admit_actor_6c_command_sequence: a ... |

### [start_command.c](start_command.c)

| Function | What it does |
|---|---|
| `request_6c_command` | Starts scripted motion 0x64D (what it looks like is not known yet): the character takes way 8 (play a scripted motion; its actions start again when it was on ... |
| `initialize_actor_6c_command_phase` | The scene of admit_actor_6c_command_sequence, every frame while the character lives: plays scripted motion 0x64D, starting it again each time it ends |

### [wait_global4_then_resolve_target_enqueue_f1.c](wait_global4_then_resolve_target_enqueue_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `wait_global4_then_resolve_target_enqueue` | Phase 0 of the room 8 scene, every frame: the character waits, hidden, until event flag 2 is set (bit 4 of the first word of the event flags; the "global4" in ... |

Made by `tools/signs.py`.
