# Flags and messages

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **flags and messages**

**This folder:** Event flags, and asking for a line of text.

## How it works

- **In the game:** the game's memory of what has happened (doors unlocked, switches pressed) and the short lines of text at the bottom of the screen, such as lock-pick messages.
- **How:** event flags are bits the scripts set and test (`event_flags.c`); rooms and doors have their own flag words (`door_flags.c`). A timed line of text is taken from the game's text file and shown at x 64, y 380 for a number of frames (`timed_text.c`).
- **Numbers:** each of 128 rooms has 24 countdowns (`gRoomCounters`, in frames). How far a lock-pick gets depends on the difficulty (`Lockpick_RollProgress`).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [door_flags.c](door_flags.c)

| Function | What it does |
|---|---|
| `FlagWord_Clear` | Clears the mark of one door or switch (bit, 0 to 15) in one of room row's six flag lists (col; the top of this file lists what each holds) |
| `FlagWord_Set` | Sets the mark of one door or switch (bit, 0 to 15) in one of room row's six flag lists (col) |
| `Door_SetLockedTold` | Locks from this side (on 1) or unlocks door bit of room row and tells the other players |
| `FlagWord_SetTold` | Sets the mark of one door or switch (bit) in flag list col of room row and tells the other players |
| `FlagWord_ClearTold` | Clears the mark of one door or switch (bit) in flag list col of room row and tells the other players (for example when a key unlocks a door) |
| `Door_ClearInUseTold` | Marks door number bit of room row as no longer in use (the in-use list, column 3) and tells the other players, when a character has gone through it |
| `Door_ReleaseForPlayer` | When character o leaves the door it stood at: for our own player (byte 3 of o is its player number), marks that door (byte 0xAD0, its door number) as no longer ... |
| `Actor_QueueReaction` | Queues reaction code for a character (a short reaction such as standing still for a question, or the end of a door walk): Char_StartReaction (player.c) runs ... |
| `Door_EndInteraction` | Ends a character's walk through an open door (gDoorOpen, byte 1 of its record, not 0): marks the door and the one it leads to as no longer in use (as ... |
| `Door_EndInteractionAdapter` | Calls Door_EndInteraction, nothing else: a second name the door-entry and push steps call when a door walk ends (the original has it as a function of its own, ... |
| `Actor_QueueDoorReaction` | When a character's door walk ends: queues reaction 0x12 (the after-door reaction) when its door is open (gDoorOpen not 0), else reaction 0x27 when that door is ... |
| `Switch_PlayByFlag` | Shows switch chan of the current room in the state its flag says (its mark in column 4, "switch is on"): the switch's "on" animation (0x1D) when it is on, its ... |
| `Door_SetLockedAndBindPose` | Locks from this side (on 1) or unlocks door bit of room room (column 2, the hand-worked lock; not told to the others) |
| `Door_ChooseSoundCode` | Answers which door sound to play: sound 0xB of the sound bank for sound slot 0, 0xD for slot 1, each 8 further on when model sel (the door's model number) is ... |
| `Lockpick_RollProgress` | How far one try of a lock-pick wears a lock down: a random number from 0 up to a limit from the table D_006E3850, picked by the difficulty, the lock's row ... |

### [event_flags.c](event_flags.c)

| Function | What it does |
|---|---|
| `EvFlag_Set` | Sets event flag n (one of the scenario's 512 event flags: a door opened, a scene seen, a puzzle solved) |
| `EvFlag_Clear` | Clears event flag n |
| `EvFlag_PutAsOurs` | Sets (on 1) or clears event flag id and tells the other players online that our player did it |
| `EvFlag_PutAsScenario` | Sets (on 1) or clears event flag id and tells the other players it came from the scenario, not from a player |
| `PlayerFlag_Set` | Sets flag n of a player |
| `PlayerFlag_Clear` | Clears flag n of a player (a mark of what that player has done or seen), in the same block PlayerFlag_Set uses |
| `PlayerFlag_Put` | Sets (on 1) or clears flag n of a player (a mark of what that player has done or seen) |
| `FlagBank_Test` | Answers 1 when flag n of the small bank of 128 once-only flags (D_0048AE10: the zones' and story items' flags) is set |
| `FlagBank_Set` | Sets flag n of the small bank of 128 once-only flags (D_0048AE10); a number of 128 or more is ignored |
| `Map_IsLevelShown` | Answers 1 when the map already shows floor n (only n's remainder after dividing by 16 counts, so it is one of 16 floors) |
| `Map_ShowLevel` | Makes the map show floor n (0 to 15), as when you find a floor map; a larger number is ignored |

### [model_pose_tasks.c](model_pose_tasks.c)

| Function | What it does |
|---|---|
| `Actor_StartDoorModelProgram` | Passes actor o and a door's model number on to the function that picks the model's program: the list of moves that swing or slide the door |
| `Player_StartYawModelTask` | For a player (type 0): starts a small job (a task: code the game runs each frame) that holds the door's model (model, its number in the room) in the job's own ... |
| `Player_StartZModelTask` | Like Player_StartYawModelTask, with the job that slides the model straight along its own forward line (a sliding door) as the player goes through |

### [room_counters_f1.c](room_counters_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `IsFlagged` | Answers not 0 when a room's flag list (set) has one of the marks in mask on |
| `RoomCounter_Decrease` | Counts counter slot of room room down by amount |

### [timed_text.c](timed_text.c)

| Function | What it does |
|---|---|
| `TimedText_Request` | Shows line text at the bottom of the screen, after delay frames and for life frames (at 30 a second): the lock-pick messages, item messages and the like |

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
