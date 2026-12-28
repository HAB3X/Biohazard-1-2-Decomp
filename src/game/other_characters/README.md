# Other characters

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **other characters**

**This folder:** The characters the computer plays in a scenario, and the commands it gives them.

## How it works

- **In the game:** the survivors and story characters the computer runs in a scenario (NPCs), not the players and not the offline partners.
- **How:** an NPC is a 0x1170-byte record from the pool `gNpcPool`, placed from the 64 records of `gNpcRecords`. Each has a state (state 0 sets it up); its update runs that state once a frame. Commands tell it what to do (`commands/`), command steps carry them out (`command_steps/`), and scripted jobs come from the room's script (`scripted_jobs/`).
- **Data:** the people a scenario places come from its `rSSS.npc` file (from caprado's notes, not checked against our code; [FORMATS.md](../../../docs/FORMATS.md)).
- **Not worked out yet:** which person most NPC model numbers are (for example 0x0C, 0x26, 0x65, 0x67, 0xCB, 0xCE).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [command_steps/](command_steps) | The steps a computer-run character goes through to carry out each command | 40 |
| [commands/](commands) | What the computer-run characters are told to do, and the state each command is in | 103 |
| [scripted_jobs/](scripted_jobs) | Jobs a room's script gives the computer-run characters | 55 |

## Files here

### [npc_first_states_f2.c](npc_first_states_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc81_Init` | File 2: state 0 of NPC model 0x81 (its update is func_00713AC0), once, when it is placed |
| `Npc81_RunScript` | File 2: the scene of NPC model 0x81, every frame while it lives (from run_npc_commands_while_alive): the character stands until the story reaches a point, ... |

### [npc_follow_player_f2.c](npc_follow_player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_way` | Gives the character a way to go, from its first step, unless it is being moved by a script |
| `start_way` | Starts a way to go, from its first step |
| `Npc_WaitForCharacterWithin300` | An NPC goes to someone it is looking for, when they are near |

### [npc_run_room_steps_f2.c](npc_run_room_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_ShowInStep` | Shows an NPC, and has it begin its action afresh when `n` is a new step |
| `Npc_RunRoomStep` | Runs the step an NPC is in: following, waiting, being shown when an event flag is set, or leaving |

### [npc_send_action_f2.c](npc_send_action_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_SendActionToOthers` | Sends the others what NPC `o` does, unless its record says not to, and keeps the same in its record; what goes in depends on `kind`. Runs when ... |

### [npc_small_f2.c](npc_small_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A0A10` | File 2: state 2 of the first kind of NPC (its update is func_006A07D0), every frame while it lives: runs its own scene (func_006A0A90) and its turn in a ... |
| `func_00712D10` | File 2: runs the second kind of NPC for one frame: the step for its state, then the updates every such character gets (it moves its body with ... |
| `func_00713AC0` | File 2: runs the third kind of NPC for one frame: the step for its state, then the same updates every such character gets as func_00712D10 |
| `Npc81_AdvancePhase` | File 2: moves the scene of NPC model 0x81 on to its next phase, and clears the counters of the phase's own steps |

### [npc_states_f2.c](npc_states_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A08C0` | File 2: state 0 of the first kind of NPC (models 0x12, 0x66 and 0x6A; its update is func_006A07D0), once, when it is placed |
| `func_006A09C0` | State 5 of the first kind of NPC: it goes back to its saved place |
| `func_006A09D0` | State 6 of the first kind of NPC: it walks to the end of its route and into the next room |
| `func_006A09E0` | State 3 of the first kind of NPC (dying): waits to see whether it recovers or dies |
| `func_006A0A00` | State 4 of the first kind of NPC (dead): nothing to do |
| `Npc2F_WalkRoute` | State 6 of the second kind of NPC (model 0x2F): it walks to the end of its route and into the next room |
| `func_00712FC0` | State 3 of the second kind of NPC (dying): waits to see whether it recovers or dies |
| `func_00712FE0` | State 4 of the second kind of NPC (dead): nothing to do |
| `Npc_Hide` | File 2: takes an NPC out of the scene: its saved record is marked not placed (bit 0 of the record's byte 7 cleared), its way goes back to 0 (standing; ... |
| `func_00713CB0` | State 5 of the third kind of NPC: it goes back to its saved place |
| `func_00713CD0` | State 3 of the third kind of NPC (dying): waits to see whether it recovers or dies |
| `func_00713CF0` | State 4 of the third kind of NPC (dead): nothing to do |

### [npc_table_and_talk_f2.c](npc_table_and_talk_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_way` | Gives the character a way to go, from its first step, unless it is being moved by a script |
| `Npc_SetUpFromTable` | Sets up an extra character from its row: health, virus, speed, damage and size |
| `Npc_UpdateTalkAndLife` | Runs a character's conversation turn while it lives, starting the line its record gives it; when it is dying or dead, notes that and tells the others |
| `Talk_AnswerOrStart` | Answers who spoke to the character, or for a player starts the first line whose conditions are met |

### [npc_turn_then_act_f1.c](npc_turn_then_act_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Npc_TurnThenAct` | Way 3: the character turns to face the goal heading (in steps of 0x800, then 0x400; 0x10000 is a full turn), takes it as its facing, then waits for the local ... |

### [npc_turn_then_act_f2.c](npc_turn_then_act_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_step` | Starts a step of an action |
| `Npc_TurnThenAct` | Turns an NPC to a heading, waits for the action button, then lets it do its action |

### [npc_wait_for_flag_f2.c](npc_wait_for_flag_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_way` | Starts a way to go, from its first step |
| `Npc_WaitForFlagThenWalk` | Waits until the NPC's event flag is set, then walks to a spot, or does what its record says |

### [npc_walk_route_f2.c](npc_walk_route_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_WalkRouteToNextRoom` | Walks an NPC to the end of its way and on through the door to the next room |

### [npc_way_to_player_f2.c](npc_way_to_player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_way` | Gives the character a way to go, from its first step, unless it is being moved by a script |

### [other_characters_f2.c](other_characters_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_RunHandler` | Flashback (scenario 26; its place in the per-scenario list D_006D66F0): runs the step for a room job's kind, from Flashback's own list of jobs (D_00717830; ... |
| `func_00601D80` | File 2: the check of action 1's step 0x6D (row 109 of gActionOneStepChecks), every frame while a character is in that step: it waits, then sends the character ... |
| `func_006A07D0` | File 2: runs the first kind of NPC for one frame: the step for its state, then the updates every such character gets (it moves its body with ... |
| `func_006A09A0` | State 1 of the first kind of NPC: it is shown, goes to state 2 (alive), and takes its turn in the conversation |
| `func_006A09F0` | State 7 of the first kind of NPC: it only takes its turn in the conversation |
| `func_006A0A90` | File 2: the first kind of NPC's own step while it lives: sets its status bit 0x10000000 (its use is not known yet) and runs Npc_WaitForCharacterWithin300 (it ... |
| `func_00712E00` | File 2: state 0 of the second kind of NPC, once, when it is placed: sets mark 1 on its saved record (record byte flags2; what it stands for is not known yet), ... |
| `func_00712EB0` | File 2: state 1 of the second kind of NPC: it is shown and goes to state 2 (alive) |
| `func_00712FA0` | File 2: state 5 of the second kind of NPC: it goes back to its saved place, and nothing can hit it meanwhile |
| `func_00712FD0` | File 2: state 7 of the second kind of NPC: it only takes its turn in the conversation |
| `func_007131A0` | File 2: moves the second kind of NPC's scene on to its next step: adds one to its scene step (byte 0x1168) and clears the three bytes of the step's own progress |
| `func_007131C0` | File 2: a step of the second kind of NPC's scene (Npc_RunPhaseHandler, still in assembly, runs its steps every frame): it stands (way 0) and looks for the ... |
| `func_00713260` | File 2: a step of the second kind of NPC's scene (run every frame by Npc_RunPhaseHandler, still in assembly): it runs (way 2) to a set first point (2447, 0, ... |
| `func_007133F0` | File 2: a step of the second kind of NPC's scene (run every frame by Npc_RunPhaseHandler, still in assembly): it picks the next point of its route |
| `func_007134E0` | File 2: a step of the second kind of NPC's scene (run every frame by Npc_RunPhaseHandler, still in assembly): it runs (way 2) to the present point of its route ... |
| `func_007135B0` | File 2: a step of the second kind of NPC's scene (run every frame by Npc_RunPhaseHandler, still in assembly): it runs (way 2) to its last, set place (8160, ... |
| `Npc_EnterIdle` | Makes an NPC stand still (its pose state 0) |
| `func_00713C90` | File 2: state 1 of the third kind of NPC: it is shown, goes to state 2 (alive), and takes its turn in the conversation |
| `func_00713CC0` | File 2: state 6 of the third kind of NPC: walks the character along its route into the next room (Npc_WalkRouteToNextRoom: File 2's walk, as File 1's ... |
| `func_00713CE0` | State 7 of the third kind of NPC: it only takes its turn in the conversation |
| `func_00714160` | File 2: a job step for the Elimination scenarios (row 1 of the list jtbl_00750F80, which ScenarioTask_RunTypeHandlerB runs for Elimination 1 to 3): runs the ... |

### [other_characters_npc_update_f2.c](other_characters_npc_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00712FF0` | File 2: state 2 of the second kind of NPC (alive), every frame while it is in that state (from func_00712D10, the second kind's update) |

### [run_npc_commands_while_alive_f2.c](run_npc_commands_while_alive_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `run_npc_commands_while_alive` | File 2: state 2 of the third kind of NPC (alive), every frame while it is in that state (from func_00713AC0, the third kind's update) |

Made by `tools/signs.py`.
