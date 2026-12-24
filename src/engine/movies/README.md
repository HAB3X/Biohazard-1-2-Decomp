# Movies

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **movies**

**This folder:** Playing the movies (CRI Sofdec).

Built into SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [movie.c](movie.c)

| Function | What it does |
|---|---|
| `Movie_ClearSlots` | Empties the 20 movie slots: each unused and numbered by its place |
| `Movie_FreeGsMemory` | Frees the screen-sized video memory block that movie frames and shadow drawing share |
| `Movie_SetFullScreenVram` | GS memory for a full-width 448-line picture |
| `Vram_DeleteAllTextures` | Drops the textures cached in GS memory |
| `alloc_movie_gs_memory` | GS memory for a w x h movie |
| `release_movie_gs_memory` | Frees the movies' GS memory when it is held (File 2 first waits for the DMA); with gOptions.unk0 set it takes the full-width picture memory again |
| `build_movie_upload_packet` | The upload packet: a w x h picture of psm to dbp, as 16x16 IMAGE transfers of 0x40 quadwords each, column by column (their source addresses are filled in per ... |
| `point_movie_upload_at_frame` | Points the upload packet's macroblock transfers at a frame |
| `GsXyz` | A GS vertex position: x, y (12.4) and z |
| `build_movie_sprite_packet` | The sprite packet: the picture at (x, y), w x h on screen |
| `rebuild_movie_packets` | (Re)builds the packets for the current picture size |
| `upload_and_draw_movie_frame` | Uploads frame (unless it's 0, or justDraw) and draws the picture |
| `draw_movie_frame` | Uploads movie frame `frame` and draws it at w x h, rebuilding the movie's packets first when the size changed |
| `redraw_movie_frame` | The same, but draws the last picture again without uploading a frame |
| `setup_movie_player_memory` | Clears the movie player's memory (2.9 to 5 MB) and lays out its work and upload areas for movie kind gOptionsMovieKind |
| `create_movie_player` | Creates the player for movies up to w x h |
| `Movie_PlayOpening` |  |
| `Movie_FindMessageMovieId` | The AFS file id of this scenario's message movie name (-1: none; scenario 6: 0) |
| `Movie_QueueContinue` | Queue the continue movie |
| `Movie_PlayMessageMovies` | Play the movies of the messages being shown ("&lt;text>_&lt;text>_&lt;speaker>"; kind 0x63: the continue movie); none found stops the player |
| `Movie_StopPlayback` | Tells the movie player to stop; the player stays loaded (Movie_Destroy removes it) |
| `Movie_Destroy` | Stops and destroys the player |
| `update_movie` | Every frame while a movie plays: shows its next frame and runs the player's state (counts frames that fail, and destroys the player after 300 of them or when ... |
| `Movie_GetState` | 2 when no movie is playing, else its Sofdec state |
| `Movie_IsRunning` | A movie is loaded and running |
| `Movie_PlayTitle` | The title movie (gOptionsLanguage picks the language): part 1, then part 2 five times, without looping |
| `Movie_StartMenuLoop` | The menu background: part 2 of the title movie, looping |
| `Movie_StopAndSilence` | Stops the movie, the streams and the DMA |
| `Movie_CreateTexture` | Creates the movie frame texture, w by h (the first argument is not used), and returns its handle |
| `Movie_StartSelectLoop` | The select screen's background movie, looping |
| `Movie_PlaySmallLoop` | The small movie (256 x 224), looping AFS file 5 of archive 2 |
| `Movie_EndAndLoadFont` | Ends the movie, then loads the font, starts the text list in mode 7 and sets the font control word to 1 |
| `Movie_StartOptionsLoop` | The options screen's movie (small), looping |
| `Movie_StopAndDestroy` | Stops and destroys the movie player: it only calls Movie_Destroy |
| `Movie_LoopFile` | A 512 x 128 movie, looping AFS file fid of archive 2 |
| `Movie_CreateFixedPlayer` | As create_movie_player with a fixed 3 Mbps player held (unk91) at the start; -1 when it can't be made |
| `Movie_PlayDemo` | An attract-mode movie: PS2demo01.sfd or PS2demo02.sfd by which |
| `Movie_PlayEnding` | Plays the ending movie once: PS2ending.sfd (D_0035BB58), or with english the 0x140-high PS2end2.sfd (D_0035BB68) |
| `Movie_PlayGameOver` | Plays the game over movie PS2youdead.sfd (D_0035BB78) once, not while slot 0xE runs |
| `Movie_PlayContinue` | The same for the continue movie PS2continue.sfd (D_0035BA50) |
| `write_movie_frame_to_texture` | Writes a frame into texture h (1 up) and drops it from VRAM |

### [movie_f2.c](movie_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `play_game_over_movie` | Plays the game-over movie (PS2youdead.sfd) once, full screen, with its sound (Died.adx) |
| `play_continue_movie` | Plays the continue movie (PS2continue.sfd) once, with its sound (continue.adx) |
| `play_survivor_movie` | Plays the survivor movie (PS2ys.sfd) once, full size, with its sound (Survive.adx) |
| `Movie_StartOpeningOnce` | Starts the opening movie (PS2opening.sfd) once, as the menu's movie (kind 2, a 512x368 player), with no loop: File 2's title and the collection's first scene ... |
| `play_title_movie` | Starts the title movie: PS2title1_jpn.sfd, then PS2title2_jpn.sfd five times, without looping |
| `Msg_InsertTwoHeaders` | Replaces the shown messages before first with two headers (0x1E, then 0x16 with first's speaker) and moves those after first up behind them |
| `Msg_InsertThreeHeaders` | The same with a third header: 0x1E, 0x16 (first's speaker) and 0x1E |
| `IsInGame` | 1 while a game is being played (gOptions.inGame) |
| `play_ending_movie` | Plays an ending movie once, full size: n picks PS2end02NN.sfd by number (9 after D_0024B044 is set), 0 the default PS2ending.sfd |

### [room_movie_tables_f1.c](room_movie_tables_f1.c)

**File 1 only.**

### [room_movie_tables_f2.c](room_movie_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
