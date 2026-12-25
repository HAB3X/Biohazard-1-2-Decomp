# Movies

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **movies**

**This folder:** Playing the movies (CRI Sofdec).

## How it works

- Plays the game's movies: the opening, the title, the demos left running on the title screen, the messages between rooms, game over, continue and the ending.
- The movies are Sofdec files (.sfd, CRI's movie format) in NETBIO02.DAT. Each frame the decoder gives a new picture, which is copied into graphics memory and drawn as one rectangle.
- The movie player takes 1.8 to 5 MB of memory, by the movie's kind. The online screens play a small looping movie at 256 by 224 pixels.
- The decoder's state is 0 stopped, 1 getting ready, 2 playing, 3 finished or 4 error.
- The names of two sound files played after game over and continue are not in the C yet. The decoder itself is in libraries/cri/sofdec.

Built into SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [movie.c](movie.c)

| Function | What it does |
|---|---|
| `Movie_ClearSlots` | Empties a table of 20 two-byte slots (D_0035C810): each one marked unused and numbered by its place |
| `Movie_FreeGsMemory` | Frees the screen-sized block of graphics memory that movie frames and shadow drawing share, if it is held |
| `Movie_SetFullScreenVram` | Takes a screen-sized block of graphics memory for the in-game pictures (drop shadows and the like), if none is held, and empties the 20 slots (Movie_ClearSlots) |
| `Vram_DeleteAllTextures` | Drops every texture kept in graphics memory |
| `alloc_movie_gs_memory` | Takes graphics memory for a w by h movie picture (4 bytes a pixel), giving back the block held before |
| `release_movie_gs_memory` | Gives back the movie's graphics memory when it is held |
| `build_movie_upload_packet` | Builds the packet that copies a w by h picture into graphics memory at dbp (the place in graphics memory, in the chip's 256-byte units; psm is its colour ... |
| `point_movie_upload_at_frame` | Points the upload packet's square copies at a new frame (src), square by square |
| `GsXyz` | Packs a screen point for the GS: x and y (in sixteenths of a pixel) and the depth z |
| `build_movie_sprite_packet` | Builds the packet that draws the movie picture as one rectangle at (x, y), w by h pixels on screen |
| `rebuild_movie_packets` | Builds the upload packet and the two drawing packets again for the current picture size |
| `upload_and_draw_movie_frame` | Copies frame into graphics memory (unless frame is 0 or justDraw is 1) and queues the picture to be drawn |
| `draw_movie_frame` | Copies movie frame into graphics memory and draws it at w by h |
| `redraw_movie_frame` | Draws the last movie picture again at w by h, with no new frame |
| `setup_movie_player_memory` | Clears the movie player's memory (1.8 to 5 MB, by the movie's kind) and lays out its parts: the decoder's work area, then the packets |
| `create_movie_player` | Makes the movie player for movies up to w by h pixels: the memory, the decoder's settings and the graphics memory |
| `Movie_PlayOpening` |  |
| `Movie_FindMessageMovieId` | Finds the message movie with this name for the current scenario and returns its file number in the movie archive; -1 when there is none, 0 in scenario 6 (End ... |
| `Movie_QueueContinue` | Adds the continue movie (PS2continue.sfd) to the player's list of movies to play |
| `Movie_PlayMessageMovies` | Plays the movies that go with the messages being shown, one after another |
| `Movie_StopPlayback` | Stops the movie |
| `Movie_Destroy` | Stops the movie, removes the player and gives back its graphics memory |
| `update_movie` | Runs every frame while a movie plays: shows its next frame and follows the decoder's state |
| `Movie_GetState` | Answers the movie decoder's state (0 stopped, 1 getting ready, 2 playing, 3 finished, 4 error); 2 when no movie is loaded or movies are off |
| `Movie_IsRunning` | Answers 1 while a movie is loaded and not stopped, else 0 |
| `Movie_PlayTitle` | Plays the title movie: part 1, then part 2 five times, without looping |
| `Movie_StartMenuLoop` | Plays the menus' background: part 2 of the title movie, looping |
| `Movie_StopAndSilence` | Gets the movie and the sound out of the way when the console is switched off (PowerOffThread runs it) |
| `Movie_CreateTexture` | Makes the texture the movie frames are written into, w by h (the first value is not used), and returns its handle |
| `Movie_StartSelectLoop` | Plays the select screen's background movie (PS2select.sfd), looping |
| `Movie_PlaySmallLoop` | Plays the online screens' background movie (file 5 of movie archive 2; its file name is not in the code) as the small movie (256 by 224 pixels), looping |
| `Movie_EndAndLoadFont` | Ends the movie, then loads font file 7, starts the text list and turns text drawing on |
| `Movie_StartOptionsLoop` | Plays the OPTIONS screen's background movie (PS2option.sfd), looping |
| `Movie_StopAndDestroy` | Stops and removes the movie player (it only calls Movie_Destroy) |
| `Movie_LoopFile` | Plays file fid of movie archive 2 at 512 by 128 pixels, looping |
| `Movie_CreateFixedPlayer` | The same as create_movie_player, with fixed settings (3 million bits a second), but with no event-scene check, and with the switch unk91 set to 1 at the start ... |
| `Movie_PlayDemo` | Plays a demo movie (the ones that run when the title is left alone): PS2demo01.sfd when which is 0, else PS2demo02.sfd |
| `Movie_PlayEnding` | Plays the ending movie once: PS2ending.sfd, or when english is set the English PS2end2.sfd (320 lines high) |
| `Movie_PlayGameOver` | Plays the game over movie (PS2youdead.sfd) once, then starts the sound file named in D_0035BB88 (its name is not in the C yet) on stream 1, paused, and clears ... |
| `Movie_PlayContinue` | Plays the continue movie (PS2continue.sfd) once, then starts the sound file named in D_0035BBA0 (its name is not in the C yet) on stream 1, paused, and clears ... |
| `copy_movie_frame_blocks` | Copies a movie frame (w by h pixels, stored as 16 by 16 squares) out of src into a plain picture at dst, row by row, for a texture |
| `write_movie_frame_to_texture` | Writes a movie frame into texture h (numbered from 1) and drops the texture's old copy from graphics memory so the new one is used |

### [movie_f2.c](movie_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `play_game_over_movie` | Plays the game-over movie (PS2youdead.sfd) once, with its sound (Died.adx) |
| `play_continue_movie` | Plays the continue movie (PS2continue.sfd) once, with its sound (continue.adx) |
| `play_survivor_movie` | Plays the survivor movie (PS2ys.sfd) once, full size, with its sound (Survive.adx) |
| `Movie_StartOpeningOnce` | Starts the opening movie (PS2opening.sfd) once, as the menu's movie (kind 2, a 512 by 368 player), with no loop |
| `play_title_movie` | Starts the title movie: PS2title1_jpn.sfd, then PS2title2_jpn.sfd five times, one after another, without looping |
| `Msg_InsertTwoHeaders` | Puts two header messages (text 30, 0x1E, then text 22, 0x16, with first's speaker; what the two texts say is not in the code) in front of the shown messages ... |
| `Msg_InsertThreeHeaders` | The same with a third header: text 30 (0x1E), text 22 (0x16, first's speaker) and text 30 with number 1 |
| `IsInGame` | Answers 1 while a game is being played (gOptions.inGame), else 0 |
| `Movie_PlayMessageMoviesF2` | File 2's Movie_PlayMessageMovies: queues the movie of every shown message and starts them one after another; you see the story movie |
| `play_ending_movie` | Plays an ending movie once, full size (512 by 448 pixels); you see the scenario's ending |

### [room_movie_tables_f1.c](room_movie_tables_f1.c)

**File 1 only.**

### [room_movie_tables_f2.c](room_movie_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
