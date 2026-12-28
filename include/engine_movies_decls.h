/* BOTH GAMES | include > engine_movies_decls.h */
#ifndef ENGINE_MOVIES_DECLS_H
#define ENGINE_MOVIES_DECLS_H

#include "common.h"

void Movie_Destroy(void);
s32 Movie_FindMessageMovieId(const char *name);
void Movie_FreeGsMemory(void);
s32 Movie_GetState(void);
s32 Movie_IsRunning(void);
void Movie_PlayEnding(s32 english);
void Movie_PlayMessageMovies(void);
s32 Movie_QueueContinue(void);
void Movie_StartOptionsLoop(void);
void Movie_StartSelectLoop(void);
void Movie_StopAndDestroy(void);
void Movie_StopAndSilence(void);
void Movie_StopPlayback(void);
void Vram_DeleteAllTextures(void);
void create_movie_player(s16 w, s16 h);
void Movie_ClearSlots(void);
u32 Movie_CreateTexture(s32 unused, s32 w, s32 h);
void Movie_LoopFile(s32 fid);
s32 Movie_CreateFixedPlayer(s16 w, s16 h);
void Movie_PlayMessageMoviesF2(void);
void Movie_StartOpeningOnce(void);
void play_ending_movie(s32 n);
void update_movie(void);
s32 flPS2psAddQueue(u32 *pkt);
void flPS2_Mem_move64();

#endif
