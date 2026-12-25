# Room change

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **room change**

**This folder:** Changing rooms, and the results screen.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [game_phase_play_message_f1.c](game_phase_play_message_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GamePhase_PlayMessage` | Phase 4, a message (cutscene) plays in File 1: the screen fades to black, the message plays to its end, then the room loads again and play goes on (phase 2), ... |

### [game_phase_play_message_f2.c](game_phase_play_message_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GamePhase_PlayMessage` | Phase 4, a message that is played: fades out, collects the characters, runs the message until it ends, then reloads the room and goes back to phase 2 (or ... |

### [game_phase_playing.c](game_phase_playing.c)

| Function | What it does |
|---|---|
| `GamePhase_LeavePlay` | Tidies the screen as play stops for another phase (GamePhase_Playing calls it): closes the status menu, hides the virus meter, empties the message queue, stops ... |
| `Map_IsBlocked` | Says whether the map can be opened now: 1 when it is blocked, 0 when it can open |
| `Game_UpdateFrame` | Runs one frame of the game world while you play (GamePhase_Playing, GamePhase_PlayMessage): the room script, then every character, enemy, item, effect, sound ... |
| `Msg_IsUp` | Says whether a message (cutscene) is up: gGame.msgPlaying, not 0 while one plays |
| `PlayTime_Count` | Moves the play time clock (hours, minutes, seconds and 60ths of a second) on by one frame: 2 at half rate (30 frames a second, normal play), else 1 |
| `ScenarioEnd_Countdown` | Ends the scenario for us when our character is out (gGame.ownCharOut, set when it collapses or is gone): the screen and the two sound streams fade out, and 80 ... |

### [game_phase_playing_f1.c](game_phase_playing_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Game_IsScenarioEnding` | Says whether the scenario is ending: gGame.unkA6, set when our character is out (ScenarioEnd_Countdown) or the players asked to end it |

Drafts that do not match the game yet: `GamePhase_Playing`.

### [game_phase_playing_f2.c](game_phase_playing_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Map_OpenIfPadNotDualShock` | Opens the map when the controller in port 1 (port 0 to the code) is not a DualShock 2, outside online play (session mode 1) |
| `Map_UpdateOpenClose` | Opens or closes the map once a frame while you play offline (not session mode 1) and D_0024ADA8 is 0: the map stays open while gGame.unkC7[0] is 1 and is shut ... |
| `Game_IsScenarioEnding` | Says whether the scenario is ending: gGame.unkA6, set when our character is out (ScenarioEnd_Countdown) or the players asked to end it |

### [game_phase_resume_f2.c](game_phase_resume_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GamePhase_ResumeSuspendedGame` | Loads the room of the suspended game, puts back what was saved of it, fades in and goes on to phase 2 |

### [game_phase_scenario_intro_f1.c](game_phase_scenario_intro_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GamePhase_ScenarioIntro` | Phase 14, how a scenario begins in File 1: the player sees Outbreak's opening movie (offline only; button 0x8000 skips it), then the scenario's opening scenes ... |
| `IsMarkInGame` | Says whether Mark is one of the characters in this game: 1 yes, 0 no (online it reads the four players' roster) |
| `ScenarioIntro_StartMusic` | Starts the opening tune of the scenario's first scene on stream channel 1 (GamePhase_ScenarioIntro step 6): Outbreak picks by our character from one list when ... |

### [game_phase_scenario_intro_f2.c](game_phase_scenario_intro_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GamePhase_ScenarioIntro` | Loads the scenario, plays its intro and the messages of its start until they end or everyone skips them, then goes to phase 1 |

### [game_phase_show_results.c](game_phase_show_results.c)

| Function | What it does |
|---|---|
| `GamePhase_ShowResults` | Phase 13, the end of a scenario |

### [game_phases.c](game_phases.c)

| Function | What it does |
|---|---|
| `Room_Reload` | Loads the current room again after a message (cutscene) has played in it (GamePhase_PlayMessage): its work, resources, characters and camera, with the loading ... |
| `GamePhase_BeforeOnlineWait` | Phase 5, before an online game starts: clears gGame.unk29, opens the message screen, starts the in-game drawing and goes straight on to phase 7 (the wait for ... |
| `OnlineStart_SendPlayerInfo` | Tells the other players who we are as an online game starts: message 1 (8 bytes) with our player number and our character, costume and model |
| `OnlineStart_SendRandomSeed` | Sends the other players the game's random seed (message 0, its two low bytes), so every console has the same seed |
| `GamePhase_WaitForOnlinePlayers` | Phase 7, the start of an online game: the player waits while the consoles find each other |
| `GamePhase_WaitForExitRequest` | Phase 6: waits, once a frame, for D_0048BF89 (a request to leave); then sets D_0048BF8B, ends the session and goes to phase 12 (the scenario's end) |
| `GamePhase_ChangeRoom` | Phase 3, going through a door to the next room: the screen fades to black and the sound stops, the next room loads, then the screen fades back in and play goes ... |

### [game_phases_f1.c](game_phases_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GamePhase_ReturnToRoom` | Phase 8, back in the room (after a movie or a load): it reloads the room, puts the saved state back, finishes loading, sets the camera up, fades in from black ... |
| `Game_LoadItemMessagesAndMap` | Loads the item message lists and then the map file into the main load buffer, one after the other, each starting at a multiple of 64 bytes |
| `GamePhase_LeaveGame` | Phase 15, leaving the game after a scenario: it stops the fades, clears the screen and the game's tasks; online it loads the item messages and the map and goes ... |

### [game_phases_f2.c](game_phases_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Game_LoadMapAfterSpeech` | Loads the map file (func_1D6FE0) at the next multiple of 64 bytes after the speech data's block |
| `GamePhase_LeaveGame` | Phase 15, leaving the game after a scenario: it stops the fades, clears the screen and the game's tasks; online it loads the map and goes to the network ... |
| `ScenarioIntro_StartMusic` | Starts the opening music of End of the Road, Wild Things, Underbelly, Desperate Times and Flashback on stream channel 0, from a file named by the scenario's ... |

### [game_task.c](game_task.c)

| Function | What it does |
|---|---|
| `GameTask_RunPhase` | Runs the current game phase (gGame.state) once a frame for as long as a game is on: the phase decides what the player sees (playing, a door, a message, results ... |
| `GameTask_Run` | The game task, run once a frame from the start of a game to its end: on its first frame it sets the game up (GameTask_Init), then it runs the game phase every ... |
| `GamePhase_Enter` | Switches the game to phase state (see the list at the top of game_task.c) and starts it from step 0 with its counters and timer cleared |
| `GamePhase_Start` | Phase 0, the first frame of a game (GameTask_RunPhase) |
| `GamePhase_EnterRoom` | Phase 1, in one frame: loads the current room with the loading flag set, sets the camera, fades in from black and goes on to phase 2 (play) |
| `Players_RestoreRooms` | Gets the rooms ready to go back into after a message or as a scenario opens (GamePhase_PlayMessage, GamePhase_ScenarioIntro): clears the room's work and the ... |

### [game_task_f1.c](game_task_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GameTask_Init` | Sets the game up on the game task's first frame (GameTask_Run step 0), as a scenario starts: clears the two scene blocks, marks the game as in play, enters ... |
| `GameTask_Cleanup` | The game task's cleanup function, run when the task ends; it does nothing |

### [game_task_f2.c](game_task_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GameTask_Init` | Sets the game up on the game task's first frame (GameTask_Run step 0), as a scenario starts: clears the two scene blocks, marks the game as in play, enters ... |
| `GameTask_Cleanup` | The game task's cleanup function, run when the task ends; it does nothing |

### [result_screen_draw_event_list.c](result_screen_draw_event_list.c)

| Function | What it does |
|---|---|
| `ResultScreen_DrawEventList` | Draws a page of the results screen's events list once a frame while you look at it (ResultScreen_RunOnline calls it): the panels, arrows when there are events ... |
| `ResultScreen_DrawFrame` | Draws the results screen: its background and border, its sprites, two lines of text, and the name of the page |

### [result_screen_draw_stats_page.c](result_screen_draw_stats_page.c)

| Function | What it does |
|---|---|
| `ResultScreen_DrawStatsPage` | Draws the results screen's stats page once a frame while you look at it (ResultScreen_RunOnline calls it): the panels, fourteen headings, twelve numbers and ... |

### [results.c](results.c)

| Function | What it does |
|---|---|
| `ResultScreen_DecodeLine` | Decodes one line of one page of the results screen's event text (0x1000 bytes a page, 0x40 a line, each byte stored inverted) into the line buffer and returns ... |

### [results_f1.c](results_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `ErrorPicture_Release` | Frees the error picture (resource 0x4000) and packs memory |
| `ResultScreen_LoadPictures` | Loads the results screen's six pictures from result.tex into resources 0x2600 to 0x2605 and keeps their slots |
| `ResultScreen_Init` | Sets up the online results screen as it opens (step 1 of GamePhase_ShowResultsOnline): clears its work (0x540 bytes in the script buffer), loads the pictures, ... |
| `ResultScreen_DrawFrame` | Draws what every results page shares: the dark backdrop and border, the panels, the mark of the page you are on and the two lines of text at the top |
| `SaveNotice_ReleasePicture` | Frees resource 0x2600, the picture SaveNotice_Draw shows, and packs memory |
| `SaveNotice_Draw` | Draws the picture in resource 0x2600 full screen, once a frame while the save screen runs |
| `GamePhase_ShowResultsOnline` | Phase 13 in online play: the player sees the results screen (players, stats and events pages) until it closes, then the save picture fades in, the memory card ... |

### [results_f2.c](results_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ResultScreen_Init` | Sets up File 2's online results screen as it opens (step 1 of GamePhase_ShowResultsOnline): clears its work (0x540 bytes in the script buffer), reads ... |
| `ResultScreen_LoadPictures` | Loads the results screen's pictures from result.tex: the archive says how many pictures it holds, and each one is unpacked into resources 0x2600 up and its ... |
| `ResultScreen_Update` | Draws the results screen once a frame while it is open (ResultScreen_RunOnline calls it) |
| `ResultScreen_DrawNote` | Draws one of the new-fact notes, once a frame while it shows (ResultScreen_Update, mode 2): the backdrop and panels, then the note line by line, each line ... |
| `SaveNotice_Draw` | Draws the picture in resource 0x2600 full screen, once a frame while the save screen runs: results picture 0 (the results pictures are loaded first, so the ... |
| `GamePhase_ShowResultsOnline` | Phase 13 in File 2's online play: the player sees the results screen until it closes, then the save picture fades in, the memory card save screen runs, the ... |
| `ResultScreen_DecodeNote` | Reads the text of new-fact note n (0 to 16) for ResultScreen_DrawNote: each note is 0x100 bytes of newfact.dat with every byte inverted (a simple scramble); it ... |
| `ErrorPicture_Release` | Frees the error picture (resource 0x4000, written 16384) and packs memory |
| `SaveNotice_ReleasePicture` | Frees resource 0x2600 (written 9728), the picture SaveNotice_Draw shows, and packs memory, after the picture has faded out |

### [results_players_f1.c](results_players_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `ResultScreen_RunOnline` | Runs an online game's results screen, a step a call: 0 sets the work up (time, events, players) and starts the music; 1 runs the pages (players, stats, events) ... |
| `ResultScreen_DrawPlayersPage` | Draws the first page of an online game's results: our name, the share of events found, the time with its rank, the facts and the points, with a mark on a new ... |
| `ResultScreen_DrawPlayersDifficulty` | Draws the first page of an online game's results as ResultScreen_DrawPlayersPage does, with a row more for the mode and the difficulty |

### [results_players_f2.c](results_players_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ResultScreen_RunOnline` | Runs an online game's results screen, a step a call: 0 sets the work up (time, events, players) and starts the music and the drawing; 1 runs the pages ... |
| `ResultScreen_DrawPlayersDifficulty` | Draws the first page of an online game's results: our name, the mode and difficulty, the share of events found, the time with its rank, the facts and the ... |

### [results_sprites.c](results_sprites.c)

### [room_change.c](room_change.c)

| Function | What it does |
|---|---|
| `RoomChange_DrawSprites` | Draws n sprites of the results screen in colour color, once a frame while it shows (the cursor and picture-cursor draws in screen_pictures.c call it): a sprite ... |

### [screen_pictures.c](screen_pictures.c)

| Function | What it does |
|---|---|
| `ScreenSprites_Draw` | Draws n entries of a sprite table in one colour: a picture from the results textures, or a plain box when the entry's kind is not 0 |
| `NpcRecord_FindIndex` | Returns the index of an id in gNpcIdRecords, the list of custom NPC records (initialize_custom_actor reads it too; the single overlay has the same loop as ... |
| `ResultScreen_CountEntries` | Counts the first three entries that are set in the entry bits and whose state is not 2, into entryCount |
| `SaveNotice_LoadPicture` | Loads save.tm2 as resource 0x2600 unless that resource is already loaded (in session mode 1 the results pictures have taken it by then) |
| `ErrorPicture_Draw` | Draws the error picture when its texture (resource 0x4000) is loaded |
| `ResultScreen_DrawCursor` | Draws the results screen's cursor picture and its two sprites and steps the cursor's animation |
| `ResultScreen_DrawPictureCursor` | Draws a 32 by 32 picture of the picture table with the cursor's animation and steps it |
| `ErrorPicture_Load` | Loads the error picture (Error.tm2) as resource 0x4000 unless it is loaded already |

Made by `tools/signs.py`.
