# Messages

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **messages**

**This folder:** Messages (the cutscenes that play when players change rooms): loading, playing and their actors.

## How it works

- **In the game:** the cutscenes (the game calls them messages) that play when players change rooms or a script asks for one.
- **How:** getting one ready clears its actors and loads its room, models, motions and textures (`message_load.c`); a state machine then plays it from its stream start to its end or a skip (`message_play.c`). Each frame it moves the camera, the characters and models, the effects and the lights, each when its time comes (`message_frame.c`).
- **Data:** the room's messages are in `rSSS.bin`; a message's event file gives its captions, room changes and controller vibrations by time (see [FORMATS.md](../../../../docs/FORMATS.md)).
- **Not worked out yet:** which character each of a message's sets gets is still a draft (`message_actors_f1.c`, `_f2.c`).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [message_actors_f1.c](message_actors_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Msg_ApplyActorCommand` | Does one command of a message (cutscene) to one of its characters, at the command's time (Msg_RunSetMoves): 0 places and turns it (angles in degrees, turned ... |

### [message_actors_f2.c](message_actors_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Msg_ApplyActorCommand` | Does one command of a message (cutscene) to one of its characters, at the command's time (Msg_RunSetMoves): 0 places and turns it (angles in degrees, turned ... |
| `Msg_LoadAckFlags` | Online only: picks up which players have answered ("acknowledged") the message now playing |

### [message_attach_f1.c](message_attach_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Msg_AddFloat` | Adds an offset to a position's coordinate, for Msg_AttachActor |
| `Msg_AngleToRadians` | Turns an angle in 16-bit units (65536 a full turn) into radians (two pi a full turn) for Msg_AttachActor |
| `Msg_AttachActor` | Fixes a message's thing (a prop in a cutscene) to bone n of what it attaches to, a set's or another thing's model, so the prop moves with it |

### [message_characters.c](message_characters.c)

| Function | What it does |
|---|---|
| `Players_FindFreeSlot` | Finds a free place for a message's (cutscene's) character: the first of the message's 8 character places that is not in use, with its kind set to its place ... |
| `Msg_SetCharacterLists` | Starts a message's character lists afresh: fills both with 0x88 (the empty mark) and copies the n character ids (n numbers) the message names into the first |
| `Msg_TestLocalAck` | Says whether we have answered ("acknowledged") the message now playing (1 yes, 0 no): the first mark of our "answered" byte in the game record ... |

### [message_data.c](message_data.c)

| Function | What it does |
|---|---|
| `Msg_ReleaseForNext` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Msg_ReleaseRoomAndListChars` | Empties the room for a message (cutscene) and lists who takes part |
| `Msg_LoadEventFile` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Msg_FindCameraChunk` | Returns the address of record idx in the table D_0023BE88 of 32 length-prefixed records, or 0 |
| `Msg_AllSeenToEnd` | Returns 1 when every player has seen the message to its end (offline: when we have) |
| `Msg_RunNothing` | Does nothing; called when a message ends in a split-screen or network session |

### [message_frame.c](message_frame.c)

| Function | What it does |
|---|---|
| `Msg_RunSectionMoves` | Moves a message (cutscene) on to its next section and runs that section's camera moves |
| `Msg_RunSetMoves` | Runs the moves of a message's character sets (the characters it places): for each set, each of its 7 move lists hands the move whose time has come to ... |
| `Msg_RunActorMoves` | Runs the moves of a message's things (models it places, 0x11A0 bytes each): for each thing, each of its 7 move lists does the move whose time has come |
| `Msg_RunEffects` | Starts each effect of a message whose time has come, once: an id with its top mark (0x8000) on starts one of the room's effect sets; any other id starts that ... |
| `Msg_RunLightChanges` | Runs the light changes of a message: each light's two change lists hand the change whose time has come to that light (LightKey_Bind), so you see the room's ... |
| `Msg_RunCameraCuts` | Cuts the camera of a message: for each cut whose time has come, once, it finds the cut's camera path in the message data (Msg_FindCameraChunk) and starts the ... |
| `Msg_RunRoomLights` | Switches the room's lighting at the times a message sets: each entry whose time has come, once, sets the room light it names |
| `Msg_RunEmptySlot` | Does nothing; it fills empty slots of File 1's list of jobs Msg_Play runs each frame of a cutscene |

### [message_frame_steps_f2.c](message_frame_steps_f2.c)

**File 2 only.**

### [message_load.c](message_load.c)

| Function | What it does |
|---|---|
| `Msg_ClearActors` | Clears the message's work memory and its 8 actors |
| `Msg_LoadResources` | Loads the message's room, textures, motions and event file |
| `Msg_ReleasePlayerModels` | Releases the model slots of players 0 to 3 and the first motion family |
| `Msg_ClaimActorSlot` | Takes the first free one of the message's 16 things: sets its type to 10 and marks it taken |
| `Msg_ReadEventFile` | Reads a message's dm event file p: the room it plays in, then each table, as a count and the entries, pointing the message's table pointers at them |

### [message_pictures_and_loading_f2.c](message_pictures_and_loading_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LoadingText_Show` | Shows a text on the loading screen: by its two numbers in one kind of pack, by one number in the other |

### [message_play.c](message_play.c)

| Function | What it does |
|---|---|
| `Msg_ResumeStream` | File 1: resumes stream channel 1 (File 2's twin is StreamChannel0_Resume in event_messages_f2.c) |
| `Msg_StopStream` | File 1: stops stream channel 1 (File 2's twin is StreamChannel0_Stop in event_messages_f2.c) |
| `Msg_CheckSkipRequest` | Each frame of a message: START, pressed outside its first and last 32 frames, asks to skip the message |
| `Msg_Play` | Plays a message, one step per call: (0) starts the stream or movie, (1) waits for the stream, (2) waits for the movie to start, (3) runs each frame until the ... |
| `Msg_PlayQueued` | During a room change: plays the queued messages one after the other |
| `Msg_BeginNext` | Takes the next queued message: collects the players it is for (those in the room of its item's owner, or all), loads it and starts the fade |

### [message_room_release_f2.c](message_room_release_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Msg_ReleaseRoomAndListChars` | Lets go of the room's models, effects and motions, and lists the characters that take part in the message |

### [msg_place_cast_f2.c](msg_place_cast_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Msg_PlaceCast` | Gets the cast of a message (cutscene) ready as it loads |

### [msg_reserve_characters_f1.c](msg_reserve_characters_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Msg_SetCharacterLists` | Empties both character lists (filling them with 0x88), then copies n ids into the second |
| `Msg_IsCharacterReserved` | Returns 1 for 0xFF or an id that is in either of the two character lists |
| `Msg_AddReservedCharacter` | Adds a character id to the list gMsgTakenCharacters, without checking its size |
| `Msg_ReserveCharacters` | When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players) and records which ids are taken |

### [msg_reserve_characters_f2.c](msg_reserve_characters_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Msg_IsCharacterReserved` | Whether a character is taken: 0xFF, or in one of the two lists |
| `Msg_AddReservedCharacter` | Notes that a character is taken |
| `Msg_ReserveCharacters` | Finds a free place for each character a message needs: first those it names, then the ones it leaves open, from those nobody has taken |

### [receive_room_message_f2.c](receive_room_message_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Net_RecvRoomMessage` | Does what a message of another player says: 0 an event flag, 1 a flag of the room, 2 and 3 a claim taken or given back and the server's answer, 4 damage to ... |

Made by `tools/signs.py`.
