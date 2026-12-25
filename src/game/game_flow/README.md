# Game flow

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **game flow**

**This folder:** Starting a game, changing rooms, event flags, record points, the results.

## How it works

- **In the game:** a scenario from start to end: starting it, changing rooms, doors, event flags, the record of what you did, the results screen.
- **How:** the game runs in phases; `room_change/game_task.c` runs the phase in `gGame.state` once a frame. Phase 3 takes players through a door to the next room, 5 and 7 start an online game, 13 is the end of a scenario.
- **Here:** what happens when someone steps up to a door (`door_zones.c`), and the record of the play: a scenario's scoring events (things you can do once for points) and a log of what happened and when (`records.c`).

Built into GAME.BIN, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [flags_and_messages/](flags_and_messages) | Event flags, and asking for a line of text | 38 |
| [game_setup/](game_setup) | Starting a game, loading and releasing models, messages | 70 |
| [messages/](messages) | Messages (the cutscenes that play when players change rooms): loading, playing and their actors | 37 |
| [room_change/](room_change) | Changing rooms, and the results screen | 75 |

## Files here

### [door_zones.c](door_zones.c)

| Function | What it does |
|---|---|
| `has_bit` | Answers not 0 when one of the room's door flag lists (w) has door number bit's mark on |
| `Zone_OnDoorTouched` | Decides what happens when someone steps up to a door that has no other side (one that does not lead to another room) |
| `Zone_StepDoor` | Decides what happens when someone steps up to a door between two rooms |

### [play_phase_f2.c](play_phase_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GamePhase_RunPlay` | Runs a frame of play: the game, or only the menus over it; goes to the status phase, or leaves play when the scenario ends, a message is up or the game is left |

### [record_log.c](record_log.c)

| Function | What it does |
|---|---|
| `clear_record_log` | Empties the log of the play (the list of what happened that the results screen shows): every entry is cleared and put back among the free ones, and the "thrown ... |
| `Records_ClearForScenario` | Starts a scenario's record afresh, and counts the scenario's scoring events |

### [records.c](records.c)

| Function | What it does |
|---|---|
| `TestBit` | Answers not 0 when flag i is on in a list of on/off flags kept 32 to a word: the same test as BIT, done another way (it first finds the word that holds flag i) |
| `test_event_condition` | Tells whether one condition of a scoring event holds now |
| `alloc_record_node` | Takes a free log entry, cleared, and adds it at the end of the log |
| `drop_low_level_records` | Makes room in a full log by throwing out its least important entries |
| `log_event_record` | Logs that scoring event "id" happened, with the time played so far, at the top level of importance (9) |
| `Log_EventRecordWithValues` | Logs something that happened in play (a pick-up, a death, a revival) with two values and the room it happened in |
| `award_scenario_event` | Awards a scoring event: marks it done and adds its points to the score |
| `func_0034B260` | Once a frame: awards every event of the scenario's first table whose two conditions both hold now |
| `trigger_scenario_event` | Awards the events of the scenario's second table that wait for one happening |
| `release_record_node` | Takes an entry out of the log and puts it back among the free ones |

Made by `tools/signs.py`.
