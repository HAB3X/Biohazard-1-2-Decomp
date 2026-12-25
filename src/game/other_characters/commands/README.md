# Commands

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [other characters](..) > **commands**

**This folder:** Command states of computer-run characters.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [commands.c](commands.c)

| Function | What it does |
|---|---|
| `Npc_AdvanceScriptPhase` | Moves a character's scripted scene on to its next phase and clears the phase's steps |
| `idle_then_advance_script_phase` | Phase 0 of a scene (Decisions, Decisions room 0x50, and File 2's func_006A4720): the character stands, and the scene moves on at once |

### [commands_f1.c](commands_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `NpcCE_Update` | Runs every frame for a computer-run character of NPC model 0xCE (the NPC pool gives it this update by model when the scenario places it): runs the step for its ... |
| `Npc_InitRoomRouteCommandStep1` | State 0 of NpcCE_Update: clears the character's script steps, action and way (its walk-and-motion program), goes to state 1 and, unless it is held (status bit ... |
| `NpcCE_Start` | State 1 of NpcCE_Update: goes to state 2, shows the character and steps its conversation turn |
| `NpcCE_RestorePose` | State 5 of NpcCE_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `NpcCE_WalkRoute` | State 6 of NpcCE_Update: walks the character's route to the next room (Npc_WalkRouteToNextRoom) |
| `NpcCE_WaitForLife` | State 3 of NpcCE_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `NpcCE_ConversationTurn` | State 7 of NpcCE_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `NpcCE_Dead` | State 4 of NpcCE_Update (dead): does nothing |
| `dispatch_room_one_two_script` | Every frame while the character lives (classify_command_admission_or_tick_room calls it): runs the step of its scripted scene for its room and phase |
| `wait_global400_then_advance` | Phase 1 of the room 2 scene, every frame: once event flag 0x2A is set, moves the scene on and saves the character's place; until then it stands (way 0) and is ... |
| `NpcCB_Update` | Runs every frame for a computer-run character of NPC model 0xCB (the NPC pool gives it this update by model when the scenario places it): runs the step for its ... |
| `initialize_room_route_command_reset` | State 0 of NpcCB_Update: clears the character's script steps, action and way (its walk-and-motion program), goes to state 1 and, unless it is held (status bit ... |
| `NpcCB_Start` | State 1 of NpcCB_Update: goes to state 2, shows the character and steps its conversation turn |
| `NpcCB_RestorePose` | State 5 of NpcCB_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `NpcCB_WalkRoute` | State 6 of NpcCB_Update: walks the character's route to the next room (Npc_WalkRouteToNextRoom) |
| `NpcCB_WaitForLife` | State 3 of NpcCB_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `NpcCB_ConversationTurn` | State 7 of NpcCB_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `NpcCB_Dead` | State 4 of NpcCB_Update (dead): does nothing |
| `Npc_StepRoomScriptInScenario29` | Every frame while the character lives (classify_command_admission_or_tick calls it): runs its scripted scene, only in Decisions, Decisions (scenario 41, 0x29) |
| `Npc_RunScenario29Job` | The Decisions, Decisions scene of a character, every frame |

### [commands_f2.c](commands_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A44C0` | Runs every frame for a computer-run character: File 2's NPC pool (still in assembly) gives it to a computer-run character as its update by NPC model |
| `func_006A45B0` | State 0 of func_006A44C0: clears the character's script steps, action and way (its walk-and-motion program), goes to state 1 and, unless it is held (status bit ... |
| `func_006A4630` | State 1 of func_006A44C0: goes to state 2, shows the character and steps its conversation turn |
| `func_006A46A0` | State 2 of func_006A44C0, every frame: while the character lives it runs its scene (func_006A4720) and its conversation turn |
| `func_006A4820` | Phase 1 of func_006A44C0's scene, every frame: the character walks to a fixed place (D_0073CBC8); within 20 game units of it the scene moves on |
| `func_006A4A10` | Runs every frame for a computer-run character: File 2's NPC pool (still in assembly) gives it to a computer-run character as its update by NPC model |
| `func_006A4B00` | State 0 of func_006A4A10: clears the character's script steps, action and way (its walk-and-motion program), goes to state 1 and, unless it is held (status bit ... |
| `func_006A4B80` | State 1 of func_006A4A10: goes to state 2, shows the character and steps its conversation turn |
| `func_006A4BD0` | State 7 of func_006A4A10: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `func_006A4BF0` | State 2 of func_006A4A10, every frame: while the character lives it runs its scene (f2_func_006A4C70) and its conversation turn |
| `func_006A4D80` | Phase 1 of func_006A4A10's scene, every frame: the character walks to a fixed place (D_0073CBD8); within 20 game units of it the scene moves on |
| `func_006A4E50` | Phase 2 of func_006A4A10's scene: the character is hidden and its saved record marked as not placed (bit 0 of byte 7), so it is gone from the game; then it ... |

### [commands_approach_and_relocate_f1.c](commands_approach_and_relocate_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `approach_fixed_exit_then_deactivate` | Phase 1 of the room 1 scene, every frame: the character walks to a fixed exit; within 50 game units (or at once when our player has status bit 0x10000) it is ... |
| `Npc_WalkInToWaitPoint` | Phase 0 of the room 2 scene, every frame: the character appears at the entry point and walks to the waiting point; within 50 game units it stands and goes to ... |
| `rotate_then_relocate_actor` | Phase 2 of the Decisions, Decisions room 0x50 scene: the character turns to 0x4000 (a quarter turn) (angles: 0x10000 is a full turn) on way 3; when that ends ... |

### [commands_approach_scenario29_f1.c](commands_approach_scenario29_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `approach_scenario29_fixed_position` | Phase 1 of the Decisions, Decisions room 0x50 scene, every frame: the character walks to a fixed place (D_006FBB58); within 50 game units the scene moves on |

### [commands_retry_f2.c](commands_retry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A4650` | State 5 of func_006A44C0: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `func_006A4660` | State 6 of func_006A44C0: walks the character's route into the next room (func_00600A70) |
| `func_006A4670` | State 3 of func_006A44C0: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `f2_func_006A4680` | State 7 of func_006A44C0: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `func_006A4690` | State 4 of func_006A44C0 (dead): does nothing |
| `func_006A4720` | The scene of func_006A44C0's character, every frame while it lives: runs the step for its phase: 0 wait, then move on (idle_then_advance_script_phase); 1 walk ... |
| `func_006A4BA0` | State 5 of func_006A4A10: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `func_006A4BB0` | State 6 of func_006A4A10: walks the character's route into the next room (func_00600A70) |
| `func_006A4BC0` | State 3 of func_006A4A10: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `func_006A4BE0` | State 4 of func_006A4A10 (dead): does nothing |
| `f2_func_006A4C70` | The scene of func_006A4A10's character, every frame while it lives: runs the step for its phase: 0 wait for event flag 0x2E (func_006A4CE0), 1 walk to a fixed ... |
| `func_006A4CE0` | Phase 0 of func_006A4A10's scene, every frame: the character stands until event flag 0x2E is set (bit 14 of the second event-flag word, D_0048FFF4), then the ... |

### [npc_model_0x67_phase.c](npc_model_0x67_phase.c)

| Function | What it does |
|---|---|
| `Npc67_AdvancePhase` | Moves NPC model 0x67's room 0x16 scene on to its next phase and clears the phase's steps |

### [npc_model_0x67_walk_f1.c](npc_model_0x67_walk_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `Npc67_WalkToSpot`.

### [npc_model_0x67_walk_f2.c](npc_model_0x67_walk_f2.c)

**File 2 only.**

Drafts that do not match the game yet: `set_resting_mode`, `Npc67_WalkToSpot`.

### [npc_models_0x65_0x67.c](npc_models_0x65_0x67.c)

| Function | What it does |
|---|---|
| `Npc67_Init` | State 0 of Npc67_Update: marks the character's saved record (bits 1 and 8), clears its script steps, action and way, goes to state 1 and, unless it is held, ... |
| `Npc65_Init` | State 0 of Npc65_Update: marks the character's saved record (bits 1 and 8), clears its script steps, action and way and goes to state 1 |
| `Npc67_FinishRoomScript` | Phase 2 of NPC model 0x67's room 0x16 scene: once its scripted request has ended, sets event flag 0x7A, moves the scene on and saves where it stands |
| `Npc67_SaveToRecord` | Saves the character's place, facing, room and phase in its saved record |

### [npc_models_0x65_0x67_f1.c](npc_models_0x65_0x67_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc67_Update` | Runs every frame for a computer-run character of NPC model 0x67 (the NPC pool gives it this update by model when the scenario places it): runs the step for its ... |
| `Npc67_Start` | State 1 of Npc67_Update: goes to state 2, shows the character and steps its conversation turn |
| `Npc67_UpdateNormal` | State 2 of Npc67_Update, every frame: while the character lives it runs its room script (Npc67_RunRoomScript) and its conversation turn |
| `Npc67_Hurt` | State 3 of Npc67_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `Npc67_RestoreSavedPose` | State 5 of Npc67_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `Npc67_EndRoute` | State 6 of Npc67_Update: walks the character's route into the next room (Npc_WalkRouteToNextRoom) |
| `Npc67_ConversationTurn` | State 7 of Npc67_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `Npc67_Dead` | State 4 of Npc67_Update: dead: does nothing |
| `Npc67_RunRoomScript` | Every frame while an NPC model 0x67 character lives: in room 0x16 it runs the step of its scene for its phase (0 wait for event flag 0x79, 1 walk to a spot, 2 ... |
| `Npc67_WaitForEventFlag` | Phase 0 of the room 0x16 scene: the character stands, then waits each frame until event flag 0x79 is set and moves the scene on |
| `Npc65_Update` | Runs every frame for a computer-run character of NPC model 0x65 (the NPC pool gives it this update by model when the scenario places it): runs the step for its ... |
| `Npc65_Start` | State 1 of Npc65_Update: goes to state 2, shows the character and steps its conversation turn |
| `Npc65_UpdateNormal` | State 2 of Npc65_Update, every frame: while the character lives it runs its scenario scene (Npc65_RunScenarioScript) and its conversation turn |
| `Npc65_Hurt` | State 3 of Npc65_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `Npc65_RestoreSavedPose` | State 5 of Npc65_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `Npc65_EndRoute` | State 6 of Npc65_Update: walks the character's route into the next room (Npc_WalkRouteToNextRoom) |
| `Npc65_ConversationTurn` | State 7 of Npc65_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `Npc65_Dead` | State 4 of Npc65_Update: dead: does nothing |
| `Npc65_RunScenarioScript` | Every frame while an NPC model 0x65 character lives: runs its scene (Npc65_RepeatRequest) only in The Hive (scenario 28) |
| `Npc65_RepeatRequest` | The Hive scene of an NPC model 0x65 character, every frame: plays scripted request 0x64D with way 8, starting it again each time it ends, and moves on once ... |

### [npc_models_0x65_0x67_f2.c](npc_models_0x65_0x67_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc67_Update` | Runs every frame for a computer-run character of NPC model 0x67 (the NPC pool gives it this update by model when the scenario places it): runs the step for its ... |
| `Npc67_Start` | State 1 of Npc67_Update: goes to state 2, shows the character and steps its conversation turn |
| `Npc67_UpdateNormal` | State 2 of Npc67_Update, every frame: while the character lives it runs its room script (Npc67_RunRoomScript) and its conversation turn |
| `Npc67_Hurt` | State 3 of Npc67_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `Npc67_RestoreSavedPose` | State 5 of Npc67_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `Npc67_EndRoute` | State 6 of Npc67_Update: walks the character's route into the next room (func_00600A70) |
| `Npc67_ConversationTurn` | State 7 of Npc67_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `Npc67_Dead` | State 4 of Npc67_Update: dead: does nothing |
| `Npc67_RunRoomScript` | Every frame while an NPC model 0x67 character lives: in room 0x16 it runs the step of its scene for its phase (0 wait for event flag 0x79, 1 walk to a spot, 2 ... |
| `Npc67_WaitForEventFlag` | Phase 0 of the room 0x16 scene: the character stands, then waits each frame until event flag 0x79 is set and moves the scene on |
| `Npc65_Update` | Runs every frame for a computer-run character of NPC model 0x65 (the NPC pool gives it this update by model when the scenario places it): runs the step for its ... |
| `Npc65_Start` | State 1 of Npc65_Update: goes to state 2, shows the character and steps its conversation turn |
| `Npc65_UpdateNormal` | State 2 of Npc65_Update, every frame: while the character lives it runs its scenario scene (Npc65_RunScenarioScript) and its conversation turn |
| `Npc65_Hurt` | State 3 of Npc65_Update: waits while a hurt character's health settles (Npc_WaitForLifeToSettle) |
| `Npc65_RestoreSavedPose` | State 5 of Npc65_Update: puts the character back in its saved pose (Npc_StepRestoreSavedPose) |
| `Npc65_EndRoute` | State 6 of Npc65_Update: walks the character's route into the next room (func_00600A70) |
| `Npc65_ConversationTurn` | State 7 of Npc65_Update: steps the character's turn in a conversation (Npc_StepConversationTurn) |
| `Npc65_Dead` | State 4 of Npc65_Update: dead: does nothing |
| `Npc65_RunScenarioScript` | Every frame while an NPC model 0x65 character lives: runs its scene (func_006CA7A0, still in assembly) only in Flashback (scenario 26) |

### [room2_route_commands_f1.c](room2_route_commands_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `classify_command_admission_or_tick_room` | State 2 of NpcCE_Update, every frame: while the character lives it runs its room 1 or room 2 scene (dispatch_room_one_two_script) and its conversation turn |
| `idle_until_global_bit_then_advance` | Phase 0 of the room 1 scene: the character stands until event flag 0x20 is set, then the scene moves on |
| `Npc_StepRoom2Route` | Phase 2 of the room 2 scene, every frame: the character appears at the route's start facing -0x4000 (a quarter turn) (angles: 0x10000 is a full turn), walks to ... |
| `save_actor_6d6de0_transform` | Saves the character's place, facing, room and phase in its saved record, so it is there again next time |
| `classify_command_admission_or_tick` | State 2 of NpcCB_Update, every frame: while the character lives it runs its Decisions, Decisions scene (Npc_StepRoomScriptInScenario29) and its conversation ... |

Made by `tools/signs.py`.
