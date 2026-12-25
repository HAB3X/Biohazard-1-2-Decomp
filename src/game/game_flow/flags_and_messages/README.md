# Flags and messages

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **flags and messages**

**This folder:** Event flags, and asking for a line of text.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [door_flags.c](door_flags.c)

| Function | What it does |
|---|---|
| `FlagWord_Clear` | Clears bit bit (a door or switch number, 0 to 15) of column col of room row's flag words |
| `FlagWord_Set` | Sets bit bit of column col of room row's flag words |
| `Door_SetLockedTold` | Locks (on 1) or unlocks door bit of room row (its bit in column 2) and tells the other players |
| `FlagWord_SetTold` | Sets bit bit of column col of room row and tells the other players |
| `FlagWord_ClearTold` | Clears bit bit of column col of room row and tells the other players |
| `Door_ClearInUseTold` | Marks door bit of room row as no longer in use (column 3) and tells the other players, when a character has gone through it |
| `Door_ReleaseForPlayer` | When character o leaves the door it stood at (o->doorId): for our own player, marks that door and, for a kind-0 door zone, the door it leads to (zone bytes ... |
| `Actor_QueueReaction` | Queues reaction code for a character (a short reaction such as standing still for a question, or the end of a door walk): Char_StartReaction (player.c) runs ... |
| `Door_EndInteraction` | Ends a character's walk through a door that has a record: marks the door and the one it leads to as no longer in use (as Door_ReleaseForPlayer does), then ... |
| `Door_EndInteractionAdapter` | Calls Door_EndInteraction, nothing else |
| `Actor_QueueDoorReaction` | When a character's door walk ends: queues reaction 0x12 when its door has a record, else reaction 0x27 when that door is not open (column 0) |
| `Switch_PlayByFlag` | Plays switch chan of the current room as its flag says (bit chan of column 4): motion 0x1D when it is on, 0xC when it is off |
| `Door_SetLockedAndBindPose` | Locks (on 1) or unlocks door bit of room room (its bit in column 2; not told to the others) |
| `Door_ChooseSoundCode` | Answers the sound code of a door: 0xB for slot 0, 0xD for slot 1, plus 8 when the door's model kind (D_00472F10) is 1 |
| `Lockpick_RollProgress` | How far one try of a lock-pick wears a lock down: a random number from 0 up to the limit D_006E3850 gives for the difficulty, the row base and the kind of ... |

### [event_flags.c](event_flags.c)

| Function | What it does |
|---|---|
| `EvFlag_Set` | Sets event flag n (one of the scenario's 512 event flags: a door opened, a scene seen, a puzzle solved) |
| `EvFlag_Clear` | Clears event flag n |
| `EvFlag_PutAsOurs` | Sets (on 1) or clears event flag id and tells the other players online that our player did it |
| `EvFlag_PutAsScenario` | Sets (on 1) or clears event flag id and tells the other players it came from the scenario, not from a player |
| `PlayerFlag_Set` | Sets flag n of a player: offline in that player's own block of 512 flags, online always in block 0 (each machine keeps its own player's flags there) |
| `PlayerFlag_Clear` | Clears flag n of a player, in the same block PlayerFlag_Set uses |
| `PlayerFlag_Put` | Sets (on 1) or clears flag n of a player |
| `FlagBank_Test` | Answers 1 when flag n of the bank of 128 flags at D_0048AE10 is set (the zones' and story items' once-only flags) |
| `FlagBank_Set` | Sets flag n of the 128-flag bank D_0048AE10; a number of 128 or more is ignored |
| `Map_IsLevelShown` | Answers 1 when the map already shows floor n (its low 4 bits pick one of 16) |
| `Map_ShowLevel` | Makes the map show floor n (0 to 15), as when you find a floor map; a larger number is ignored |

### [model_pose_tasks.c](model_pose_tasks.c)

| Function | What it does |
|---|---|
| `Actor_StartDoorModelProgram` | Passes actor o and a door's model slot on to the function that picks the model's program (how the door model moves) |
| `Player_StartYawModelTask` | For a player (type 0): starts a task that ties model slot model to the task's own pose and keeps it with the player, so a door the player swings turns with them |
| `Player_StartZModelTask` | Like Player_StartYawModelTask, with the task that slides the model along its own z line (a sliding door) |

### [room_counters_f1.c](room_counters_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `IsFlagged` | Answers set & mask (not 0 when one of mask's bits is set) |
| `RoomCounter_Decrease` | Counts counter slot of room room down by amount frames |

### [timed_text.c](timed_text.c)

| Function | What it does |
|---|---|
| `TimedText_Request` | Shows line text of text kind mode at the bottom of the screen, after delay frames and for life frames: the lock-pick messages, item messages and the like |

### [timed_text_shortcuts.c](timed_text_shortcuts.c)

| Function | What it does |
|---|---|
| `TimedText_ShowMode2For60` | Shows line text of text kind 2 for 60 frames (2 seconds), at once, at priority 1; the action checks use it for short notes as you press the action button |
| `TimedText_ShowMode2Delayed` | Shows line text of text kind 2 after delay frames, for life frames, at priority 1; the door and shutter zones use it (a locked door's line) |
| `TimedText_ShowMode2WithPriority` | Shows line text of text kind 2 at once, for life frames, at priority prio; the item text tasks and the story-flag question use it |
| `TimedText_ShowMode0` | Shows line text of text kind 0 at once, for life frames, at priority 1; the code-entry menus and the prompt jobs use it |
| `TimedText_ShowMode0Delayed` | Shows line text of text kind 0 after delay frames, for life frames, at priority prio; the door zones use it |
| `TimedText_ShowMode0WithPriority` | Shows line text of text kind 0 at once, for life frames, at priority prio; taking an item from a zone and the interaction jobs use it |

Made by `tools/signs.py`.
