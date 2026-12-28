# Game setup

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **game setup**

**This folder:** Starting a game, loading and releasing models, messages.

## How it works

- **In the game:** what happens between choosing a scenario and seeing the first room, and each time players enter a room.
- **How:** a new game clears everything, then loads the scenario's data and the room's resources; models of the characters, NPCs, enemies and room are loaded and released (`model_loading.c`). Event messages (the scenes and text boxes the scripts ask for) wait in a queue and play in turn.
- **Data:** a room is picked by three numbers: the scenario, the room and the variant. The scenario's files: `rSSS.evb` scripts, `eNNN.emd` enemies, `rSSS.npc` people, `rSS.rtp` routes, `rSS.epp` respawn points, `doorSSS.dat` doors. The `.npc` file holds one 128-byte record per person with the room, the model, the place, the angle and the health (from caprado's notes, not checked against our code).
- **Read more:** [FORMATS.md](../../../../docs/FORMATS.md), "A room's files".

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [configure_scene_actor_f2.c](configure_scene_actor_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `configure_scene_actor` | Gets a character ready to act in a message (cutscene) |

### [event_message_cues.c](event_message_cues.c)

| Function | What it does |
|---|---|
| `Msg_RunFrame` | Runs one frame of the event message (cutscene) shown as a scenario starts (GamePhase_ScenarioIntro calls it): shows the captions, room part changes and ... |
| `Identity_S32` | Returns its number unchanged |
| `Msg_StartDueCues` | Shows the next caption of the scenario-start message when the message clock reaches its time (Msg_RunFrame, once a frame): its lines appear for the caption's ... |
| `Msg_RunDueActions` | Does each action of the scenario-start message whose time has come, once (Msg_RunFrame, once a frame) |
| `MsgPlay_RunDueActions` | The same as Msg_RunDueActions for a message (cutscene) played in a room: timed by the clock of the message being played (gMsgWorkPtr), though the count of ... |
| `MsgPlay_StartDueCues` | The same as Msg_StartDueCues for a message (cutscene) played in a room: timed by the clock of the message being played (gMsgWorkPtr), with the caption text ... |
| `Msg_StartDueVibrations` | Starts the controller vibration of each vibration entry of the scenario-start message whose time has come, once (Msg_RunFrame, once a frame) |
| `MsgPlay_StartDueVibrations` | The same as Msg_StartDueVibrations for a message (cutscene) played in a room: timed by the clock of the message being played (gMsgWorkPtr) |
| `Msg_TickCue` | Counts the caption on screen down by one frame and clears it when its time runs out |

### [event_message_scene.c](event_message_scene.c)

| Function | What it does |
|---|---|
| `MsgPlay_UpdateActors` | Each frame of a message (cutscene) played in a room, gets the characters ready to follow it: for each of the 8 characters of the message's own list ... |
| `MsgPlay_GetModelNode` | Gives bone node (one joint of a model's skeleton) of a character or object in a message, for an effect that sits on it (Msg_RunEffects), so you see the effect ... |

### [event_message_scene_f2.c](event_message_scene_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Msg_MarkPlayerAcknowledged` | Marks that a player has answered ("acknowledged") a message, when an item is handed over |

### [event_message_scene_end.c](event_message_scene_end.c)

| Function | What it does |
|---|---|
| `MsgPlay_End` | Ends a played message: releases the models of its characters, gives the room and our player back to the scenario and clears the staging, the text queue and the ... |
| `Msg_MarkPlayerAcknowledged` | Marks a player's acknowledgement of the message that is up: our own player sets bit 0, any other the first free bit, but only when the record is the one being ... |

### [event_messages.c](event_messages.c)

| Function | What it does |
|---|---|
| `Msg_Queue` | Adds an event message (a scene or a text box a script asks for) to the queue of 16 that Msg_ShowNext reads; the queue wraps round |
| `Msg_GetSpeaker` | Turns a message's speaker code into the character the message is played for: 2 is our own character, 3 the character who holds the message's item (ours when ... |
| `Msg_ShowNext` | Starts the next event message from the queue, with the ones queued right after it (up to the first of kind 0) so they play as one scene |
| `Msg_StartCuePlayback` | Gets the scenario-start message ready to play, right after Msg_ShowNext (GamePhase_ScenarioIntro): clears the message's working record (gMsgWork) and two marks ... |
| `MsgFile_GetTables` | Finds the three tables Msg_LoadShown needs in a message file (cues, actions, vibrations) by stepping over the other parts of the file before them (their ... |
| `MsgFile_Append` | Adds a message file's three tables (src) to the ones gathered so far (acc), so several messages play as one |
| `Msg_LoadShown` | Loads the file of each message being shown (gGame.msgs; data/edit/eve/rSSS/dmAABBc.bin: SSS the scenario, c the speaker's letter), merges their tables and ... |
| `Msg_ClearQueue` | Empties the event message queue and clears the message work when a game is set up (Game_ClearAllSubsystems) |

### [event_messages_f2.c](event_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `StreamChannel0_Resume` | Turns the first streamed sound (channel 0: sound played straight from the disc, such as music or speech) back to its level and lets it play on |
| `StreamChannel0_Stop` | Stops the first streamed sound (channel 0: sound played straight from the disc, such as music or speech) |
| `Msg_ClearQueue` | Empties the event message queue, clears the message's working record (gMsgWork) and File 2's 128-byte table of message answers (D_00755BA0, which ... |
| `func_005C25E0` | Does nothing; it fills slots 10 to 14 of File 2's list of jobs Msg_Play runs each frame of a cutscene (File 1's copy is Msg_RunEmptySlot) |
| `func_005C5670` | Does nothing |
| `Char_IsBusyForItem` | Says whether character o is too busy to use an item now: 1 busy, 0 free |

### [game_setup.c](game_setup.c)

| Function | What it does |
|---|---|
| `Game_ClearAllSubsystems` | Empties the game's data tables and clears every part of the game (characters, enemies, items, shots, sounds, zones, effects, tasks, jobs, lights, routes, the ... |
| `func_005BA2B0` | Resets everything for a new game: the lists of loaded models, motions (animations) and textures, the scenario and room numbers, the game record (gGame), then ... |
| `Scenario_SetFromBootInfo` | Sets the scenario the menus chose (from the boot information) and the room to 0 |
| `Scenario_LoadAllResources` | Loads everything a scenario needs before it starts, behind the loading picture: the players' voices, models, motions and weapon sounds, the room objects, the ... |
| `Loading_ShowStatusOnce` | Draws the loading picture once per load: a "loading picture is up" mark in the options record (gOptions.unk3E) is set here, and the end of the load clears it |
| `Effects_LoadTextureLists` | Loads the pictures (textures) that effects use and the game's default pictures (stored under the number 0x2500), when a scenario loads |
| `Scenario_LoadPlayerAndRoomAssets` | When a scenario loads: gives each player a model slot (and, when the game reads single files rather than archives, loads the character's data), and picks the ... |
| `Room_ReloadResources` | Loads a room's resources when the players change room (for the scenario, room and variant numbers) and makes sure each player's model is in its slot |
| `Room_FinishLoading` | The last step of loading a room, before play starts in it: motions, enemies and their models, NPCs, then our player's entry (Player_RunPendingInteraction), the ... |
| `Room_ClearForLeaving` | When the players leave a room: hides them, saves the enemy sets and frees the models, then clears the shots, sounds, zones, effects, tasks, jobs, routes, the ... |

### [game_setup_from_select.c](game_setup_from_select.c)

| Function | What it does |
|---|---|
| `lookup_halfword_from_one_two_matching` | Finds which route list an enemy set in room room uses |
| `Prompt_CachePromptStrings` | Copies the yes/no prompt words (Yes, No and the like) into their own slots, each cut to 38 characters, when a scenario loads; the questions show them later |
| `Prompt_ShowMessage` | Shows question msg in color, without the yes/no words |
| `Prompt_ShowMessageAndConfirm` | Shows question msg in color with the yes/no words under it |
| `Prompt_DrawLines` | Draws the first one or two of n text lines at x, y in color, the second 0x16 (22) pixels lower |
| `Prompt_StartChoice` | Starts a yes/no choice for job j with side side picked (0 yes, 1 no): the first 15 frames (half a second at 30 a second) take no answer |
| `Prompt_StepChoice` | Each frame of a yes/no choice: after its first 15 frames, left (menu bit 4, CTRL_MENU_LEFT) picks yes and right (bit 8) or the back button (bit 0x10) picks no, ... |
| `set_first_matching_record2e_and_emit` | Lets waiting enemies come in (v 1) or holds them (v 0): finds the first enemy set of group group with number sub, sets its "may start" mark (released, byte ... |
| `display_two_cached_confirmation_strings` | Draws the yes and no words side by side at (392, 408) and (464, 408) on screen, in color |
| `Prompt_DrawBox` | Draws a box in color round w by h cells of 24 pixels at x, y |

### [game_start.c](game_start.c)

| Function | What it does |
|---|---|
| `Players_SetUpFromBootInfo` | Sets up the characters of a new game from what the player chose in the menus (gBootInfo): the scenario, the players' and then the computer-run partners' ... |
| `Game_InitSession` |  |
| `Scenario_LoadData` | Loads a scenario's data as it starts or a saved game resumes (GamePhase_Start, GamePhase_ScenarioIntro): first func_001AB970 (not named yet) with the scenario ... |

### [load_characters_f2.c](load_characters_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scenario_LoadCharacterModels` | Loads the models of the characters and what they share: the players' motions, the scenario's own motions, effects, textures and object models |

### [message_set_moves.c](message_set_moves.c)

| Function | What it does |
|---|---|
| `MsgSet_LoadMoves` | Lists the face animations one character of a message (cutscene) needs, so the loader can read their files: copies up to 15 entries (cut number and face set) ... |
| `configure_scene_actor` | Gets a character ready to act in a message (cutscene) |

### [model_loading.c](model_loading.c)

| Function | What it does |
|---|---|
| `CharModel_ReleaseSlotAssets` | Frees a character slot's model and the 8 pieces the loader filed it under (its "asset keys": numbers that label loaded data, here 8 per slot starting at slot x ... |
| `CharModel_ReleaseMotionSet` | Frees the motion set (the character's animations) of character kind |
| `CharModel_LoadSlot` | Loads character obj's model into slot slot from single files: it files the loaded pieces under the slot's numbers (from slot x 8 + 0x1000; see ... |
| `CharModel_LoadMotionsUnlessMsg` | Loads the character's motion set, if it is not loaded yet, unless a message (cutscene) is playing |
| `CharModel_EnsureSlot` | Makes sure slot slot holds character obj's model when a scenario starts or a room reloads: keeps it when the character and its form (which of the character's ... |
| `Room_LoadResourcesIfChanged` | When the room to show differs from the one loaded: frees the old room models and the room's loaded pieces (those filed under the numbers 0x1800 to 0x1FFF), ... |
| `CharModel_ClearSlot` | Frees the model and the motion set held in a character slot and marks the slot empty |
| `Room_ReleaseEnemyModels` | When the room is left: frees the model of every enemy in the enemy list (only when called with a 1 and b 1 or -1; its one caller, Room_ReleaseModelsForChange, ... |
| `Room_ReleaseModelsForChange` | When the room is left (Room_ClearForLeaving): frees the enemy models, then clears the cached models and pictures: with a 0 the wider clear (func_005BB110 mode ... |
| `Npc_LoadModelSlot` | Loads the model of partner (NPC) slot slot: its model number and two more numbers the loaders take (a and b, not known yet) |
| `Player_RunPendingInteraction` | At the end of a room's loading (Room_FinishLoading): starts our player's entry into the room, the door walk-in or lift start that was waiting, through ... |

### [model_release.c](model_release.c)

| Function | What it does |
|---|---|
| `Room_ReleaseModels` | Frees the room's model and the model of its objects (D_004700F0 and D_0038E774), then the room's loaded pieces (those filed under the numbers 0x1800 to ... |
| `Npcs_ReleaseModels` | Frees the models of the 10 NPCs (and the models of what the held ones carry), assets 0x1600 to 0x17FF and the model caches, then packs memory |
| `func_005BB110` | Frees cached models and pictures (textures) by group, then packs memory: mode 1 frees group 1 (flags 1), mode 4 groups 1 and 4 (flags 5), mode 2 groups 1, 2 ... |
| `Room_ReleaseSpecialModels` | Only when the debug setting D_0023BB98 ("debug checks") is 1: frees the room's model, the model of its objects and one more model (D_0039A3D0), the room's ... |

### [msg_place_cast_f1.c](msg_place_cast_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Msg_PlaceCast` | Gets the cast of a message (cutscene) ready as it loads |

### [scenario_load_f2.c](scenario_load_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scenario_LoadAllResources` | Loads everything a scenario needs while the loading screen shows: the players' weapon sounds and voices, models and motions, the item and room-object ... |

### [transition_players.c](transition_players.c)

| Function | What it does |
|---|---|
| `Players_RunTransition` | Poses the skeleton (the set of joints, or bones, that moves a model) of each of the message's 8 characters in use, so they are drawn in this frame's pose: once ... |
| `Players_FinishFaces` | Finishes the head turn and the face of every visible player and NPC, once a frame while a message (cutscene) plays (GamePhase_PlayMessage); the player sees ... |

Made by `tools/signs.py`.
