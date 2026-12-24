# Character select

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **character select**

**This folder:** Character select: the lookups behind the select screen and the record pages.

Built into SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

See also:

- [src/menus/title_screen](../title_screen): the offline select screen is in title.c
- [src/online/lobby/rooms_and_floors](../../online/lobby/rooms_and_floors): choosing a character online

## Files here

### [chardata_path_tables_f2.c](chardata_path_tables_f2.c)

**File 2 only.**

### [custom_actor_tables_f1.c](custom_actor_tables_f1.c)

**File 1 only.**

### [enemy_type_tables_f1.c](enemy_type_tables_f1.c)

**File 1 only.**

### [enemy_type_tables_f2.c](enemy_type_tables_f2.c)

**File 2 only.**

### [held_curve_tables_f1.c](held_curve_tables_f1.c)

**File 1 only.**

### [held_curve_tables_f2.c](held_curve_tables_f2.c)

**File 2 only.**

### [npc_asset_tables_f1.c](npc_asset_tables_f1.c)

**File 1 only.**

### [npc_asset_tables_f2.c](npc_asset_tables_f2.c)

**File 2 only.**

### [scores_stats_and_restore.c](scores_stats_and_restore.c)

| Function | What it does |
|---|---|
| `func_0034B080` | Finds a scenario's place in the scenario list from its number, by the pairs in D_00358EE8 (place, number) |
| `func_0034B0C0` | Finds the scenario number at a place in the scenario list, by the pairs in D_00358EE8 (place, number) |
| `Results_AddToSystemSave` | Adds the finished game to the system save's records, when a scenario ends: the play time, the tallies, the virus percent, the files found, the score, and for ... |
| `func_0034CA70` | Answers 0 only when the scenario was cleared (D_00389696), it is scenario 4, and block 1 holds exactly one clear of it (this was the first); else 1 |
| `Score_CalcTotal` | Works out the score shown after the offline results: the points, 10 for each file found, and 500 for a clear; scaled by the difficulty, by how many partners ... |
| `Score_CalcScenario` | Works out a scenario's score after a game: the points, 10 for each file found, and 500 for a clear; scaled by the difficulty, by how cleanly it was cleared and ... |
| `get_slot_share_percents` | Turns this game's eight tallies (gScoreRecords.slotTally) into percentages for the results: out[1] to out[7] get each one's share; out[0] gets what is left of ... |
| `Players_CountInPlay` | Counts the players still in the game, for a cleared scenario (0 when it was not cleared) |
| `func_0034D020` | A record block's clear rate in percent: its scenarios' clears over its games |
| `can_show_player` | Answers whether a player counts as still in the game: not when out of the game or marked by status bit 0x80 (File 2: 0x20), unless flag 0x20000000 keeps them in |
| `Plays` | How many games a record block holds (the first count of its 48 scenario records) |
| `PlaysShort` | As Plays, counted as func_0034D120 counts them |
| `func_0034D120` | A record block's eight tallies (unk1C88) as percentages for the record pages: out[1] to out[7] each one's share; out[0] what is left of 100 |
| `func_0034D2B0` | How often each of the nine characters was played in a record block, in percent of all its games (out[0] to out[8]) |
| `func_0034D3C0` | A record block's four tallies (unk1CAC) as percentages of their sum, for the record pages |
| `func_0034D4C0` | A record block's average virus percent per game (at most 100), for the record pages |
| `Score_GetEventsFoundPercent` | How many of the scenario's things to find were found this game, in percent (100 when it has none) |
| `Stats_GetItemsFoundPercent` | How many of scenario n's items have ever been found, in percent |
| `are_all_items_found` | Answers 1 when every item of all five scenarios has been found |
| `Score_GetTimeFactor` | The score's time factor for a cleared scenario: the faster the clear, the bigger it is |
| `Results_BuildGotList` | Fills the got list (D_0035D370) at the end of a game, from the system save: one byte per achievement, 1 when it is reached |
| `add_found_documents_to_save` | Finds the documents the got list opens, notes in D_003896A8 the ones new to the system save (for the "new" message), and adds them to the save |
| `restore_saved_players` | Takes the first part of the suspended game back when play resumes: the scenario, difficulty, random seed, room and time, the flags, and the three players' ... |
| `restore_saved_world` | Takes the rest of the world back from the suspended game: the flags, the room states, the NPCs and other things, the enemies, the items lying about, what each ... |
| `SuspendedGame_Restore` | Takes the players back from the suspended game: their place, health, condition, virus, items and the rest; then the session's counters, the enemies' registry, ... |
| `capture_game_state` | Saves the whole game into gSuspendedGame, for the in-game menu's suspend: the scenario, difficulty, time and flags, the rooms' states and timers, the records, ... |
| `Records_CopyLog` | Copies the game's record log (what happened, in order) into D_008B4C40 for the results; D_0023C28C counts the entries |

### [submain_const_tables_f1.c](submain_const_tables_f1.c)

**File 1 only.**

### [submain_const_tables_f2.c](submain_const_tables_f2.c)

**File 2 only.**

### [submain_extra_tables_f1.c](submain_extra_tables_f1.c)

**File 1 only.**

### [submain_extra_tables_f2.c](submain_extra_tables_f2.c)

**File 2 only.**

### [submain_ptr_tables_f1.c](submain_ptr_tables_f1.c)

**File 1 only.**

### [submain_ptr_tables_f2.c](submain_ptr_tables_f2.c)

**File 2 only.**

### [submain_table_data_f1.c](submain_table_data_f1.c)

**File 1 only.**

### [submain_table_data_f2.c](submain_table_data_f2.c)

**File 2 only.**

### [time_band_tables_f2.c](time_band_tables_f2.c)

**File 2 only.**

### [unlock_step_tables_f1.c](unlock_step_tables_f1.c)

**File 1 only.**

### [unlock_step_tables_f2.c](unlock_step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
