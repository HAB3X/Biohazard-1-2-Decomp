# Commands

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [other characters](..) > **commands**

**This folder:** What the computer-run characters are told to do, and the state each command is in.

## How it works

- **In the game:** what the computer-run characters are told to do in their scenes, such as walking from room 1 to room 2.
- **How:** each kind of NPC has an update with its own states; a command starts a scene, and the scene's steps walk the character, wait, and move it on to the next room.
- **Not worked out yet:** which people NPC models 0xCE, 0xCB, 0x65 and 0x67 are.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [commands.c](commands.c)

| Function | What it does |
|---|---|
| `Npc_AdvanceScriptPhase` | Moves a character's scene on to its next phase and clears the phase's steps |
| `idle_then_advance_script_phase` | Phase 0 of a scene (File 1's Decisions, Decisions room 0x50 scene of NPC model 0xCB, and File 2's func_006A4720): the character stands (way 0) and is shown, ... |

### [commands_f1.c](commands_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `NpcCE_Update` | Runs every frame for a computer-run character of NPC model 0xCE (206; which person it is is not known yet; the NPC code gives it this update by its model when ... |
| `Npc_InitRoomRouteCommandStep1` | State 0 of NpcCE_Update: clears the character's scene steps, actions and way (back to 0, standing) and moves it on to state 1 (start); unless it is held ... |
| `NpcCE_Start` | State 1 of NpcCE_Update: goes to state 2, shows the character and steps its conversation turn |
| `NpcCE_RestorePose` | State 5 of NpcCE_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `NpcCE_WalkRoute` | State 6 of NpcCE_Update: walks the character's route to the next room (Npc_WalkRouteToNextRoom) |
| `NpcCE_WaitForLife` | State 3 of NpcCE_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `NpcCE_ConversationTurn` | State 7 of NpcCE_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `NpcCE_Dead` | State 4 of NpcCE_Update (dead): does nothing |
| `dispatch_room_one_two_script` | Every frame while an NPC model 0xCE character lives (classify_command_admission_or_tick_room calls it): runs the step of its scene for its room and phase |
| `wait_global400_then_advance` | Phase 1 of the room 2 scene (NPC model 0xCE), every frame: once event flag 0x2A is set (bit 0x400 of word 0x61 of the flags, the "global400" in the name), the ... |
| `NpcCB_Update` | Runs every frame for a computer-run character of NPC model 0xCB (203; which person it is is not known yet; the NPC code gives it this update by its model when ... |
| `initialize_room_route_command_reset` | State 0 of NpcCB_Update (it resets the character): clears its scene steps, actions and way (back to 0, standing) and moves it on to state 1 (start); unless it ... |
| `NpcCB_Start` | State 1 of NpcCB_Update (NPC model 0xCB; "CB" in the name is that model number): moves it on to state 2, shows the character and steps its conversation turn |
| `NpcCB_RestorePose` | State 5 of NpcCB_Update (NPC model 0xCB; "CB" in the name is that model number): puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `NpcCB_WalkRoute` | State 6 of NpcCB_Update (NPC model 0xCB; "CB" in the name is that model number): walks the character along its route to the next room (Npc_WalkRouteToNextRoom) |
| `NpcCB_WaitForLife` | State 3 of NpcCB_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `NpcCB_ConversationTurn` | State 7 of NpcCB_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `NpcCB_Dead` | State 4 of NpcCB_Update (dead): does nothing |
| `Npc_StepRoomScriptInScenario29` | Every frame while an NPC model 0xCB character lives (classify_command_admission_or_tick calls it): runs its scene, only in Decisions, Decisions (scenario 41, ... |
| `Npc_RunScenario29Job` | The Decisions, Decisions scene of an NPC model 0xCB character, every frame ("29" in the name is scenario 41 in hex) |

### [commands_f2.c](commands_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A44C0` | File 2: runs every frame for a computer-run character with a scene like File 1's NPC model 0xCB in Decisions, Decisions (stand, walk to a place, then turn and ... |
| `func_006A45B0` | File 2: state 0 of func_006A44C0: clears the character's scene steps, actions and way (back to 0, standing) and moves it on to state 1 (start); unless it is ... |
| `func_006A4630` | State 1 of func_006A44C0: goes to state 2, shows the character and steps its conversation turn |
| `func_006A46A0` | State 2 of func_006A44C0, every frame: while the character lives it runs its scene (func_006A4720) and its conversation turn |
| `func_006A4820` | File 2: phase 1 of func_006A44C0's scene, every frame: the character walks (way 1) to a set place (2910, 0, 4200 in game units: across, height, along; ... |
| `func_006A4A10` | File 2: runs every frame for a computer-run character with a scene of its own (f2_func_006A4C70: wait for event flag 0x2E, walk to a place, then leave the game) |
| `func_006A4B00` | File 2: state 0 of func_006A4A10: clears the character's scene steps, actions and way (back to 0, standing) and moves it on to state 1 (start); unless it is ... |
| `func_006A4B80` | State 1 of func_006A4A10: goes to state 2, shows the character and steps its conversation turn |
| `func_006A4BD0` | State 7 of func_006A4A10: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `func_006A4BF0` | State 2 of func_006A4A10, every frame: while the character lives it runs its scene (f2_func_006A4C70) and its conversation turn |
| `func_006A4D80` | File 2: phase 1 of func_006A4A10's scene, every frame: the character walks (way 1) to a set place (2447, 0, 500 in game units: across, height, along; ... |
| `func_006A4E50` | File 2: phase 2 of func_006A4A10's scene: the character leaves the game |

### [commands_approach_and_relocate_f1.c](commands_approach_and_relocate_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `approach_fixed_exit_then_deactivate` | Phase 1 of the room 1 scene (NPC model 0xCE), every frame: the character walks (way 1) to a set exit (5327, -3700, 9195) |
| `Npc_WalkInToWaitPoint` | Phase 0 of the room 2 scene (NPC model 0xCE), every frame: the character appears at the room's entry (4695, -3600, 8844) facing -0x4000 and walks (way 1) to ... |
| `rotate_then_relocate_actor` | Phase 2 of the Decisions, Decisions room 0x50 scene (NPC model 0xCB): the character turns to face 0x4000 (a quarter turn; 0x10000 is a full turn; way 3) and ... |

### [commands_approach_scenario29_f1.c](commands_approach_scenario29_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `approach_scenario29_fixed_position` | Phase 1 of the Decisions, Decisions room 0x50 scene (NPC model 0xCB), every frame: the character walks (way 1, unless it is held: status bit 0x80000, a ... |

### [commands_retry_f2.c](commands_retry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A4650` | State 5 of func_006A44C0: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `func_006A4660` | File 2: state 6 of func_006A44C0: walks the character along its route into the next room (Npc_WalkRouteToNextRoom: File 2's walk, as File 1's ... |
| `func_006A4670` | State 3 of func_006A44C0: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `f2_func_006A4680` | State 7 of func_006A44C0: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `func_006A4690` | State 4 of func_006A44C0 (dead): does nothing |
| `func_006A4720` | File 2: the scene of func_006A44C0's character, every frame while it lives: runs the step for its phase: 0 stand, then move on ... |
| `func_006A4BA0` | State 5 of func_006A4A10: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `func_006A4BB0` | File 2: state 6 of func_006A4A10: walks the character along its route into the next room (Npc_WalkRouteToNextRoom: File 2's walk, as File 1's ... |
| `func_006A4BC0` | State 3 of func_006A4A10: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `func_006A4BE0` | State 4 of func_006A4A10 (dead): does nothing |
| `f2_func_006A4C70` | The scene of func_006A4A10's character, every frame while it lives: runs the step for its phase: 0 wait for event flag 0x2E (func_006A4CE0), 1 walk to a fixed ... |
| `func_006A4CE0` | File 2: phase 0 of func_006A4A10's scene, every frame: the character stands (way 0) until event flag 0x2E is set, then the scene moves on to phase 1 (it walks ... |

### [npc_model_0x67_phase.c](npc_model_0x67_phase.c)

| Function | What it does |
|---|---|
| `Npc67_AdvancePhase` | Moves NPC model 0x67's room 0x16 scene on to its next phase and clears the phase's steps |

### [npc_model_0x67_walk_f1.c](npc_model_0x67_walk_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `Npc67_WalkToSpot`.

### [npc_models_0x65_0x67.c](npc_models_0x65_0x67.c)

| Function | What it does |
|---|---|
| `Npc67_Init` | State 0 of Npc67_Update, once, when the character is placed: sets marks 1 and 8 on its saved record (record byte 0x22; what they stand for is not known yet), ... |
| `Npc65_Init` | State 0 of Npc65_Update, once, when the character is placed: sets marks 1 and 8 on its saved record (record byte 0x22; what they stand for is not known yet), ... |
| `Npc67_FinishRoomScript` | Phase 2 of NPC model 0x67's room 0x16 scene: once its turn has ended (the way has set scriptKind back to 0), sets event flag 0x7A, moves the scene on and saves ... |
| `Npc67_SaveToRecord` | Saves the character's place, facing, room and phase in its saved record |

### [npc_models_0x65_0x67_f1.c](npc_models_0x65_0x67_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc67_Update` | File 1: runs every frame for a computer-run character of NPC model 0x67 (103; which person it is is not known yet; the NPC code gives it this update by its ... |
| `Npc67_Start` | State 1 of Npc67_Update: goes to state 2, shows the character and steps its conversation turn |
| `Npc67_UpdateNormal` | State 2 of Npc67_Update, every frame: while the character lives it runs its room script (Npc67_RunRoomScript) and its conversation turn |
| `Npc67_Hurt` | State 3 of Npc67_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `Npc67_RestoreSavedPose` | State 5 of Npc67_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `Npc67_EndRoute` | State 6 of Npc67_Update: walks the character's route into the next room (Npc_WalkRouteToNextRoom) |
| `Npc67_ConversationTurn` | State 7 of Npc67_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `Npc67_Dead` | State 4 of Npc67_Update: dead: does nothing |
| `Npc67_RunRoomScript` | File 1: every frame while an NPC model 0x67 character lives: in room 0x16 (room 22) it runs the step of its scene for its phase (0 wait for event flag 0x79, ... |
| `Npc67_WaitForEventFlag` | File 1: phase 0 of NPC model 0x67's room 0x16 scene: the character stands (way 0), then waits each frame until event flag 0x79 is set (the room's script sets ... |
| `Npc65_Update` | File 1: runs every frame for a computer-run character of NPC model 0x65 (101; which person it is is not known yet; the NPC code gives it this update by its ... |
| `Npc65_Start` | State 1 of Npc65_Update: goes to state 2, shows the character and steps its conversation turn |
| `Npc65_UpdateNormal` | State 2 of Npc65_Update, every frame: while the character lives it runs its scenario scene (Npc65_RunScenarioScript) and its conversation turn |
| `Npc65_Hurt` | State 3 of Npc65_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `Npc65_RestoreSavedPose` | State 5 of Npc65_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `Npc65_EndRoute` | State 6 of Npc65_Update: walks the character's route into the next room (Npc_WalkRouteToNextRoom) |
| `Npc65_ConversationTurn` | State 7 of Npc65_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `Npc65_Dead` | State 4 of Npc65_Update: dead: does nothing |
| `Npc65_RunScenarioScript` | Every frame while an NPC model 0x65 character lives: runs its scene (Npc65_RepeatRequest) only in The Hive (scenario 28) |
| `Npc65_RepeatRequest` | File 1: The Hive scene of an NPC model 0x65 character, every frame: plays scripted motion 0x64D (way 8; what it looks like is not known yet), starting it again ... |

### [npc_models_0x65_0x67_f2.c](npc_models_0x65_0x67_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc67_Update` | File 2: runs every frame for a computer-run character of NPC model 0x67 (103; which person it is is not known yet; the NPC code gives it this update by its ... |
| `Npc67_Start` | State 1 of Npc67_Update: goes to state 2, shows the character and steps its conversation turn |
| `Npc67_UpdateNormal` | State 2 of Npc67_Update, every frame: while the character lives it runs its room script (Npc67_RunRoomScript) and its conversation turn |
| `Npc67_Hurt` | State 3 of Npc67_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `Npc67_RestoreSavedPose` | State 5 of Npc67_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `Npc67_EndRoute` | File 2: state 6 of Npc67_Update: walks the character along its route into the next room (Npc_WalkRouteToNextRoom: File 2's walk, as File 1's ... |
| `Npc67_ConversationTurn` | State 7 of Npc67_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `Npc67_Dead` | State 4 of Npc67_Update: dead: does nothing |
| `Npc67_RunRoomScript` | File 2: every frame while an NPC model 0x67 character lives: in room 0x16 (room 22) it runs the step of its scene for its phase (0 wait for event flag 0x79, ... |
| `Npc67_AdvancePhase` | File 2: moves NPC model 0x67's room 0x16 scene on to its next phase and clears the phase's steps |
| `Npc67_WaitForEventFlag` | File 2: phase 0 of NPC model 0x67's room 0x16 scene: the character stands (way 0), then waits each frame until event flag 0x79 is set (the room's script sets ... |
| `Npc67_WalkToSpot` | File 2: phase 1 of NPC model 0x67's room 0x16 scene, every frame: the character walks to a set place |
| `Npc67_FinishRoomScript` | File 2: phase 2 of NPC model 0x67's room 0x16 scene: once its turn has ended (the way has set byte 0xFE8 back to 0), sets event flag 0x7A, moves the scene on ... |
| `Npc65_Update` | File 2: runs every frame for a computer-run character of NPC model 0x65 (101; which person it is is not known yet; the NPC code gives it this update by its ... |
| `Npc65_Start` | State 1 of Npc65_Update: goes to state 2, shows the character and steps its conversation turn |
| `Npc65_UpdateNormal` | State 2 of Npc65_Update, every frame: while the character lives it runs its scenario scene (Npc65_RunScenarioScript) and its conversation turn |
| `Npc65_Hurt` | State 3 of Npc65_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `Npc65_RestoreSavedPose` | State 5 of Npc65_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `Npc65_EndRoute` | File 2: state 6 of Npc65_Update: walks the character along its route into the next room (Npc_WalkRouteToNextRoom: File 2's walk, as File 1's ... |
| `Npc65_ConversationTurn` | State 7 of Npc65_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `Npc65_Dead` | State 4 of Npc65_Update: dead: does nothing |
| `Npc65_RunScenarioScript` | File 2: every frame while an NPC model 0x65 character lives: runs its scene only in Flashback (scenario 26) |

### [room2_route_commands_f1.c](room2_route_commands_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `classify_command_admission_or_tick_room` | State 2 of NpcCE_Update (NPC model 0xCE), every frame: while the character lives it runs its room 1 or room 2 scene (dispatch_room_one_two_script) and its ... |
| `idle_until_global_bit_then_advance` | Phase 0 of NPC model 0xCE's room 1 scene: the character stands (way 0, unless it is held: a scripted action running), then waits each frame until event flag ... |
| `Npc_StepRoom2Route` | Phase 2 of NPC model 0xCE's room 2 scene, every frame: the character appears at the route's start (4432, -3600, 8749; D_006FBB48) facing -0x4000 (a quarter ... |
| `save_actor_6d6de0_transform` | Saves an NPC model 0xCE character's place, facing, room and scene phase in its saved record |
| `classify_command_admission_or_tick` | State 2 of NpcCB_Update (NPC model 0xCB), every frame: while the character lives it runs its Decisions, Decisions scene (Npc_StepRoomScriptInScenario29) and ... |

Made by `tools/signs.py`.
