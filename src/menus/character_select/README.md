# Character select

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **character select**

**This folder:** Character select: the lookups behind the select screen and the record pages.

## How it works

- The lookups behind the character select screen and the record pages.
- SUBMAIN.BIN's table D_00358EE8 pairs each scenario's place in the game's scenario lists with its number, both ways (docs/FORMATS.md, Scenario lists).
- After a game it adds the result to the system save's records (play time, tallies, virus percent, files found, score) and works out the score: the points, 10 for each file found and 500 for a clear, scaled by the difficulty and the partners.
- The scenario numbers are in docs/VALUES.md, Scenarios.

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
| `func_0034B080` | Finds a scenario's place in the title screen's scenario list (the order the scenario choice shows them) from its number, by the pairs of the list D_00358EE8 ... |
| `func_0034B0C0` | Finds the scenario number at a place in the title screen's scenario list, by the pairs of the list D_00358EE8 (place, number; 0xFF ends it) |
| `Results_AddToSystemSave` | Adds the finished game to the system save's records, when a scenario ends and the results screen starts: the play time, the tallies, the virus percent, the ... |
| `func_0034CA70` | Answers 0 only when this game cleared the scenario (D_00389696 set), it is scenario 4, and block 1 holds exactly one clear of it (this game was the first); ... |
| `Score_CalcTotal` | Works out the score shown after the offline results: the points, 10 for each file found, and 500 for a clear; scaled by the difficulty, by how many partners ... |
| `Score_CalcScenario` | Works out a scenario's score after a game: the points, 10 for each file found, and 500 for a clear; scaled by the difficulty, by how cleanly it was cleared ... |
| `get_slot_share_percents` | Turns this game's eight health tallies (gScoreRecords.slotTally: how long the player spent in each health state, such as fine, caution, danger, poison and ... |
| `Players_CountInPlay` | Counts the players still in the game, for a cleared scenario (0 when it was not cleared) |
| `func_0034D020` | A record block's survival rate in percent: its scenarios' clears over its games |
| `can_show_player` | Answers whether a player counts as still in the game (1 yes, 0 no), for the results screens: not when out of the game or marked gone by a status bit (0x80 in ... |
| `Plays` | How many games a record block holds: it adds up the games played (the first count) of its 48 scenario records |
| `PlaysShort` | How many games a record block holds, the same sum as Plays, used by func_0034D120 |
| `func_0034D120` | A record block's eight health tallies (unk1C88: how long the player spent in each health state) as percentages for the COLLECTION's BASIC DATA page: out[1] to ... |
| `func_0034D2B0` | How often each character was played in a record block, in percent of all its games (out[0] to out[7] the eight playable characters, out[8] the stand-in kind, a ... |
| `func_0034D3C0` | A record block's four attack tallies (unk1CAC: how often the player attacked with blunt weapons, firearms, bare hands and other weapons) as percentages of ... |
| `func_0034D4C0` | A record block's average virus percent per game (at most 100) |
| `Score_GetEventsFoundPercent` | How many of the scenario's events (the things to find and do, a bit each in gScoreRecords.found) were found this game, in percent of the scenario's count ... |
| `Stats_GetItemsFoundPercent` | How many of scenario n's items have ever been found, in percent; 0 when the scenario has no count yet (never played) |
| `are_all_items_found` | Answers 1 when every item of all five scenarios has been found; 0 otherwise, and also when a scenario has never been played (its count is 0) |
| `Score_GetTimeFactor` | The score's time factor for a cleared scenario: the faster the clear, the bigger it is |
| `Results_BuildGotList` | Fills the achievement list ("got list", D_0035D370: one byte per goal, 1 when it is reached, such as clearing a scenario at a difficulty or finding all of a ... |
| `add_found_documents_to_save` | Finds the documents (the COLLECTION's unlockable items) the achievement list opens, notes the ones new to the system save in D_003896A8 (one bit per kind, from ... |
| `restore_saved_players` | Takes the first part of the suspended game back when play resumes: the scenario, difficulty, random seed, room and time, the flags, gGame.unkC6, and the three ... |
| `restore_saved_world` | Takes the rest of the world back from the suspended game: the flags, the room states, the NPCs and other things, the enemies, the items lying about, what each ... |
| `SuspendedGame_Restore` | Takes the players back from the suspended game: their place, health, condition, virus, items and the rest; then the session's counters, the enemies' list, the ... |
| `capture_game_state` | Saves the whole game into gSuspendedGame, for the in-game menu's suspend: the scenario, difficulty, time and flags, the rooms' states and timers (a room timer ... |
| `Records_CopyLog` | Copies the game's record log (what happened, in order) into the online program's 2 KB area (D_008B4C40) for the results; D_0023C28C counts the entries |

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
