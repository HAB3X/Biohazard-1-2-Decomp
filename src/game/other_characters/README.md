# Other characters

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **other characters**

**This folder:** Characters the computer plays.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [command_steps/](command_steps) | Steps of the commands of computer-run characters | 40 |
| [commands/](commands) | Command states of computer-run characters | 99 |
| [scripted_jobs/](scripted_jobs) | Scripted jobs of computer-run characters | 54 |

## Files here

### [npc_first_states_f2.c](npc_first_states_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00713BB0` | State 0 of the third kind of NPC: sets it up |
| `func_00713D80` | The third kind of NPC waits for a signal, plays one scene, and is then hidden |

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
| `Npc_SendActionToOthers` | Sends the others what NPC `o` does, unless its record says not to, and keeps the same in its record; what goes in depends on `kind` |

### [npc_small_f2.c](npc_small_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A0A10` | State 2 of the first kind of NPC: alive |
| `func_00712D10` | Runs the second kind of NPC for one frame: the function for its state, then the parts every NPC shares (its reduced character step, any queued scene message, ... |
| `func_00713AC0` | Runs the third kind of NPC for one frame: the function for its state, then the parts every NPC shares |
| `func_00713EA0` | Moves the third kind of NPC on to its next step: adds one to its step counter (0x1168) and clears three of its step bytes |

### [npc_states_f2.c](npc_states_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A08C0` | State 0 of the first kind of NPC: sets it up |
| `func_006A09C0` | State 5 of the first kind of NPC: it goes back to its saved place |
| `func_006A09D0` | State 6 of the first kind of NPC: it walks to the end of its route and into the next room |
| `func_006A09E0` | State 3 of the first kind of NPC (dying): waits to see whether it recovers or dies |
| `func_006A0A00` | State 4 of the first kind of NPC (dead): nothing to do |
| `func_00712FB0` | State 6 of the second kind of NPC: it walks to the end of its route and into the next room |
| `func_00712FC0` | State 3 of the second kind of NPC (dying): waits to see whether it recovers or dies |
| `func_00712FE0` | State 4 of the second kind of NPC (dead): nothing to do |
| `Npc_Hide` | Takes an NPC out of the scene: its record says "not placed", it goes back to state 0, and it is not drawn |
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

### [npc_way_to_player_f2.c](npc_way_to_player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_way` | Gives the character a way to go, from its first step, unless it is being moved by a script |

### [other_characters_f2.c](other_characters_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_RunHandler` | Runs the function for a job's kind |
| `func_00601D80` | Waits for a character to finish with something, then sends it to step 0x6E of the normal action |
| `func_006A07D0` | Runs the first kind of NPC for one frame: the function for its state, then the parts every NPC shares (its reduced character step, any queued scene message, ... |
| `func_006A09A0` | State 1 of the first kind of NPC: it is shown, goes to state 2 (alive), and takes its turn in the conversation |
| `func_006A09F0` | State 7 of the first kind of NPC: it only takes its turn in the conversation |
| `func_006A0A90` | The first kind of NPC's own step while alive: sets status flag 0x10000000 and runs Npc_WaitForCharacterWithin300 (going to the one it is looking for) |
| `func_00712E00` | State 0 of the second kind of NPC: sets it up |
| `func_00712EB0` | State 1 of the second kind of NPC: it is shown and goes to state 2 (alive) |
| `func_00712FA0` | State 5 of the second kind of NPC: it goes back to its saved place; nothing can hit it meanwhile |
| `func_00712FD0` | State 7 of the second kind of NPC: it only takes its turn in the conversation |
| `func_007131A0` | Moves the second kind of NPC on to its next step: adds one to its step counter (0x1168) and clears three of its step bytes |
| `func_007131C0` | The second kind of NPC stands and waits for the player it is looking for (within 800 units) |
| `func_00713260` | The second kind of NPC walks to a fixed first point (D_00750E90) |
| `func_007133F0` | The second kind of NPC picks the next point of its route |
| `func_007134E0` | The second kind of NPC walks to the present point of its route |
| `func_007135B0` | The second kind of NPC walks to its last, fixed point (D_00750EB8) |
| `Npc_EnterIdle` | Makes an NPC stand still (its pose state 0) |
| `func_00713C90` | State 1 of the third kind of NPC: it is shown, goes to state 2 (alive), and takes its turn in the conversation |
| `func_00713CC0` | State 6 of the third kind of NPC: it walks to the end of its route and into the next room (func_00600A70) |
| `func_00713CE0` | State 7 of the third kind of NPC: it only takes its turn in the conversation |
| `func_00714160` | Runs one frame of a job that has steps: the function for its step, from the table D_00750FA0 |

### [other_characters_npc_update_f2.c](other_characters_npc_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00712FF0` | State 2 of the second kind of NPC: alive |

### [run_npc_commands_while_alive_f2.c](run_npc_commands_while_alive_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `run_npc_commands_while_alive` | State 2 of the third kind of NPC: alive |

Made by `tools/signs.py`.
