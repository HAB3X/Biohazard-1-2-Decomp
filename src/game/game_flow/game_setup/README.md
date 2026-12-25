# Game setup

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **game setup**

**This folder:** Starting a game, loading and releasing models, messages.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [event_message_cues.c](event_message_cues.c)

| Function | What it does |
|---|---|
| `Msg_RunFrame` | Runs one frame of the event message (cutscene) shown as a scenario starts (GamePhase_ScenarioIntro calls it): shows the captions, room part changes and ... |
| `Identity_S32` | Returns its number unchanged |
| `Msg_StartDueCues` | Shows the next caption of the scenario-start message when the message clock reaches its time (Msg_RunFrame, once a frame): its lines appear for the caption's ... |
| `Msg_RunDueActions` | Does each action of the scenario-start message whose time has come, once (Msg_RunFrame, once a frame) |
| `MsgPlay_RunDueActions` | The same as Msg_RunDueActions for a message (cutscene) played in a room: timed by the message gMsgWorkPtr points to |
| `MsgPlay_StartDueCues` | The same as Msg_StartDueCues for a message (cutscene) played in a room: timed by the message gMsgWorkPtr points to, with the caption text read from the room's ... |
| `Msg_StartDueVibrations` | Starts the controller vibration of each vibration entry of the scenario-start message whose time has come, once (Msg_RunFrame, once a frame) |
| `MsgPlay_StartDueVibrations` | The same as Msg_StartDueVibrations for a message (cutscene) played in a room: timed by the message gMsgWorkPtr points to |
| `Msg_TickCue` | Counts the caption on screen down by one frame and clears it when its time runs out |

### [event_message_scene.c](event_message_scene.c)

| Function | What it does |
|---|---|
| `MsgPlay_UpdateActors` | Links the face and restarts the frame step of each of the 8 pool players and each NPC in use, so the characters of a message (cutscene) played in a room follow ... |
| `MsgPlay_GetModelNode` | Gives bone node of a message's entity, for an effect that sits on it (Msg_RunEffects): with flag set, from the model of thing idx (0x11A0 bytes each, ... |

### [event_message_scene_f2.c](event_message_scene_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Msg_MarkPlayerAcknowledged` | Online: marks in the table D_00755BA0 that a player has answered: the entry is found by the name "AA_BB" made from rec, and the player's bit is set in it (our ... |

Drafts that do not match the game yet: `MsgSet_LoadMoves`, `configure_scene_actor`.

### [event_message_scene_end.c](event_message_scene_end.c)

| Function | What it does |
|---|---|
| `MsgPlay_End` | Ends a played message: releases the models of its characters, gives the room and our player back to the scenario and clears the staging, the text queue and the ... |
| `Msg_MarkPlayerAcknowledged` | Marks a player's acknowledgement of the message that is up: our own player sets bit 0, any other the first free bit, but only when the record is the one being ... |

Drafts that do not match the game yet: `MsgSet_LoadMoves`, `configure_scene_actor`.

### [event_messages.c](event_messages.c)

| Function | What it does |
|---|---|
| `Msg_Queue` | Adds an event message (a scene or a text box a script asks for) to the queue of 16 that Msg_ShowNext reads; the queue wraps round |
| `Msg_GetSpeaker` | Turns a message's speaker code into the character the message is played for: 2 is our own character, 3 the character who holds the message's item (ours when ... |
| `Msg_ShowNext` | Starts the next event message from the queue, with the ones queued right after it (up to the first of kind 0) so they play as one scene |
| `Msg_StartCuePlayback` | Gets the scenario-start message ready to play, right after Msg_ShowNext (GamePhase_ScenarioIntro): clears the message work, loads its tables into the ... |
| `MsgFile_GetTables` | Finds the three tables Msg_LoadShown needs in a message file (cues, actions, vibrations) by stepping over the sections before them, and gives their counts and ... |
| `MsgFile_Append` | Adds a message file's three tables (src) to the ones gathered so far (acc), so several messages play as one: a table's closing entry (time 0xFFFF) is dropped ... |
| `Msg_LoadShown` | Loads the file of each message being shown (gGame.msgs; data/edit/eve/rSSS/dmAABBc.bin: SSS the scenario, c the speaker's letter), merges their tables and ... |
| `Msg_ClearQueue` | Empties the event message queue and clears the message work when a game is set up (Game_ClearAllSubsystems) |

### [event_messages_f2.c](event_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `StreamChannel0_Resume` | Turns sound stream channel 0 back to its level and resumes it |
| `StreamChannel0_Stop` | Stops sound stream channel 0 |
| `Msg_ClearQueue` | Empties the event message queue, clears the message work and the 128 bytes of D_00755BA0 (the online lookup table Msg_LoadAckFlags reads) when a game is set up ... |
| `func_005C25E0` | Does nothing; it fills slots 10 to 14 of File 2's per-frame message step table D_0071AC20 (File 1's Msg_RunEmptySlot) |
| `func_005C5670` | Does nothing |
| `Char_IsBusyForItem` | Says whether character o is too busy to use an item now: 1 busy, 0 free |

### [game_setup.c](game_setup.c)

| Function | What it does |
|---|---|
| `Game_ClearAllSubsystems` | Empties the game's data tables and clears every part of the game (characters, enemies, items, shots, sounds, zones, effects, tasks, jobs, lights, routes, the ... |
| `func_005BA2B0` | Resets everything for a new game: the model and motion stores, the scenario and room numbers, the game state, then all the parts of the game ... |
| `Scenario_SetFromBootInfo` | Sets the scenario the menus chose (from the boot information) and the room to 0 |
| `Scenario_LoadAllResources` | Loads everything a scenario needs before it starts, behind the loading picture: the players' voices, models, motions and weapon sounds, the room objects, the ... |
| `Loading_ShowStatusOnce` | Draws the loading picture once per load (gOptions.unk3E notes that it is up; the end of the load clears it) |
| `Effects_LoadTextureLists` | Loads the effect textures and the default textures (asset key 0x2500), compacting memory before and after, when a scenario loads |
| `Scenario_LoadPlayerAndRoomAssets` | When a scenario loads: gives each player a model slot, and online picks the room each player starts in from the game mode's table (D_006D8630); then loads the ... |
| `Room_ReloadResources` | Loads a room's resources when the players change room (for the scenario, room and variant numbers) and makes sure each player's model is in its slot |
| `Room_FinishLoading` | The last step of loading a room, before play starts in it: motions, enemies and their models, NPCs, then our player's entry (Player_RunPendingInteraction), the ... |
| `Room_ClearForLeaving` | When the players leave a room: hides them, saves the enemy sets and frees the models, then clears the shots, sounds, zones, effects, tasks, jobs, routes, the ... |

### [game_setup_from_select.c](game_setup_from_select.c)

| Function | What it does |
|---|---|
| `lookup_halfword_from_one_two_matching` | Answers room room's entry of the table of the first loaded set whose type is type (gWorldState.type and .area), or 0xFFFF when none matches |
| `Prompt_CachePromptStrings` | Copies the yes/no prompt words (Yes, No and the like) into their own slots, each cut to 38 characters, when a scenario loads; the questions show them later |
| `Prompt_ShowMessage` | Shows question msg in color, without the yes/no words |
| `Prompt_ShowMessageAndConfirm` | Shows question msg in color with the yes/no words under it |
| `Prompt_DrawLines` | Draws the first one or two of n text lines at x, y in color, the second 0x16 (22) pixels lower |
| `Prompt_StartChoice` | Starts a yes/no choice for job j with side side picked (0 yes, 1 no): the first 15 frames (half a second at 30 a second) take no answer, and the choice cursor ... |
| `Prompt_StepChoice` | Each frame of a yes/no choice: after its first 15 frames, left picks yes and right (or run) picks no, with a sound; confirm takes the answer, so the result ... |
| `set_first_matching_record2e_and_emit` | Sets the released byte of the first enemy set of group group with number sub to v and tells the other players |
| `display_two_cached_confirmation_strings` | Draws the yes and no words side by side at (392, 408) and (464, 408) on screen, in color |
| `Prompt_DrawBox` | Draws a box in color round w by h cells of 24 pixels at x, y |

### [game_start.c](game_start.c)

| Function | What it does |
|---|---|
| `Players_SetUpFromBootInfo` | Sets up the characters of a new game from what the player chose in the menus (gBootInfo): the scenario, the players' and then the computer-run partners' ... |
| `Game_InitSession` |  |
| `Scenario_LoadData` | Loads a scenario's data as it starts or a saved game resumes (GamePhase_Start, GamePhase_ScenarioIntro): the sound bank, the scenario's archives, the NPC set, ... |

### [load_characters_f2.c](load_characters_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scenario_LoadCharacterModels` | Loads the models of the characters and what they share: the players' motions, the scenario's own motions, effects, textures and object models |

### [model_loading.c](model_loading.c)

| Function | What it does |
|---|---|
| `CharModel_ReleaseSlotAssets` | Frees a character slot's model and its 8 asset keys (from slot \* 8 + 0x1000, or + 0x1100 for the second set tex), hides the character and empties its model ... |
| `CharModel_ReleaseMotionSet` | Frees the motion set (the character's animations) of character kind |
| `CharModel_LoadSlot` | Loads character obj's model into slot slot from single files: its asset keys from slot \* 8 + 0x1000, then the texture list and the model for its character and ... |
| `CharModel_LoadMotionsUnlessMsg` | Loads the character's motion set, if it is not loaded yet, unless a message (cutscene) is playing |
| `CharModel_EnsureSlot` | Makes sure slot slot holds character obj's model when a scenario starts or a room reloads: keeps it when the character and its form match what the slot holds, ... |
| `Room_LoadResourcesIfChanged` | When the room (or either of its two sub-numbers) differs from the one loaded: frees the old room models and asset keys 0x1800 to 0x1FFF, then loads the room's ... |
| `CharModel_ClearSlot` | Frees the model and the motion set held in a character slot and marks the slot empty |
| `Room_ReleaseEnemyModels` | When the room is left: frees the model of every enemy in the enemy list (only when called with a 1 and b 1 or -1), then empties the enemy pool and the motion ... |
| `Room_ReleaseModelsForChange` | When the room is left (Room_ClearForLeaving): frees the enemy models, then calls func_005BB110 with range 4 when a is 0 and 1 otherwise (what the two ranges ... |
| `Npc_LoadModelSlot` | Loads the model of NPC slot slot (its model and two options), compacting memory before and after |
| `Player_RunPendingInteraction` | At the end of a room's loading (Room_FinishLoading): starts our player's entry into the room, the door walk-in or lift start that was waiting (mode gGame.unk37 ... |

### [model_release.c](model_release.c)

| Function | What it does |
|---|---|
| `Room_ReleaseModels` | Frees the room's model and the object model, then assets 0x1800 to 0x1FFF, as the players leave a room (Room_ClearForLeaving) |
| `Npcs_ReleaseModels` | Frees the models of the 10 NPCs (and the models of what the held ones carry), assets 0x1600 to 0x17FF and the model caches, then packs memory |
| `func_005BB110` | Frees the cached models and textures of one group, then packs memory: mode 1 frees group flags 1, mode 4 flags 5, mode 2 flags 7 (modes 4 and 2 also free the ... |
| `Room_ReleaseSpecialModels` | Only when D_0023BB98 is 1: frees the room's model, the object model and the model at D_0039A3D0, assets 0x1800 to 0x1FFF, packs memory and marks the three ids ... |

### [scenario_load_f2.c](scenario_load_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scenario_LoadAllResources` | Loads everything a scenario needs while the loading screen shows: the players' weapon sounds and voices, models and motions, the item and room-object ... |

### [transition_players.c](transition_players.c)

| Function | What it does |
|---|---|
| `Players_RunTransition` | Poses the skeleton of each of the 8 pool players in use (sets its bones for drawing), once a frame while a message (cutscene) plays in a room ... |
| `Players_FinishFaces` | Finishes the head turn and the face of every visible player and NPC, once a frame while a message (cutscene) plays (GamePhase_PlayMessage); the player sees ... |

Made by `tools/signs.py`.
