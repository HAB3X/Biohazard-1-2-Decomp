# Flags and messages

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **flags and messages**

**This folder:** Event flags, and asking for a line of text.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [door_flags.c](door_flags.c)

| Function | What it does |
|---|---|
| `FlagWord_Clear` | Clears bit `bit` of column `col` of the room's flag words |
| `FlagWord_Set` | Sets bit `bit` of column `col` of the room's flag words |
| `Door_SetLockedTold` | Sets (on) or clears door `bit`'s lock bit (column 2) in room `row` and tells the other players |
| `FlagWord_SetTold` | Sets bit `bit` of column `col` and tells the other players |
| `FlagWord_ClearTold` | Clears bit `bit` of column `col` and tells the other players |
| `Door_ClearInUseTold` | Clears the in-use bit (column 3) of door `bit` in room `row` and tells the other players |
| `Door_ReleaseForPlayer` | For character o leaving the door it stood at (o->doorId): when it is our player, clears the in-use bit of that door in the current room and, when the door's ... |
| `Actor_QueueReaction` | Queues reaction `code` for the actor: Char_StartReaction (player.c) runs the reaction table's function for it |
| `Door_EndInteraction` | Ends a character's interaction at a door when the door has a record: clears the in-use bits of the door and of the one it leads to (as Door_ReleaseForPlayer ... |
| `Door_EndInteractionAdapter` | Calls Door_EndInteraction and nothing else (the original has this one-line function between two others) |
| `Actor_QueueDoorReaction` | Queues reaction 0x12 when the actor's door has a record, otherwise 0x27 when the door is not open; does nothing when the actor's door action is 0x2A, 0x2B or ... |
| `Switch_PlayByFlag` | Plays switch `chan` of the room as its flag says (bit `chan` of column 4): animation 0x1D when it is set, 0xC when it is clear |
| `Door_SetLockedAndBindPose` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Door_ChooseSoundCode` | Returns the sound code for a door model slot (0: 0xB, 1: 0xD), plus 8 when the model's kind (D_00472F10) is 1 |
| `Lockpick_RollProgress` | How far one use of a lock-pick wears a lock down: a random number from 0 up to the limit that table D_006E3850 gives for the game's difficulty (the low 2 ... |

### [event_flags.c](event_flags.c)

| Function | What it does |
|---|---|
| `EvFlag_Set` | Sets event flag n |
| `EvFlag_Clear` | Clears event flag n |
| `EvFlag_PutAsOurs` | Sets (on) or clears an event flag and tells the other players it was our player who did |
| `EvFlag_PutAsScenario` | Sets (on) or clears an event flag and tells the other players it came from the scenario, not from a player |
| `PlayerFlag_Set` | Sets flag n in the flag block of a player (offline) or in block 0 (online) |
| `PlayerFlag_Clear` | Clears flag n in the flag block of a player (offline) or in block 0 (online) |
| `PlayerFlag_Put` | Sets (on) or clears flag n of a player |
| `FlagBank_Test` | Whether flag n of the 128-flag bank D_0048AE10 is set |
| `FlagBank_Set` | Sets flag n of the 128-flag bank D_0048AE10; a number of 128 or more is ignored |
| `Map_IsLevelShown` | Whether the map shows level n (the low 4 bits of n pick one of 16) |
| `Map_ShowLevel` | Makes the map show level n (0 to 15); a larger number is ignored |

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
| `TimedText_ShowMode2For60` | Shows line `text` of mode 2 for 60 frames at priority 1 |
| `TimedText_ShowMode2Delayed` | Shows line `text` of mode 2 for `life` frames after `delay` frames, at priority 1 |
| `TimedText_ShowMode2WithPriority` | Shows line `text` of mode 2 for `life` frames at priority `prio` |
| `TimedText_ShowMode0` | Shows line `text` of mode 0 for `life` frames at priority 1 |
| `TimedText_ShowMode0Delayed` | Shows line `text` of mode 0 after `delay` frames for `life` frames at priority `prio` |
| `TimedText_ShowMode0WithPriority` | Shows line `text` of mode 0 for `life` frames at priority `prio` |

Made by `tools/signs.py`.
