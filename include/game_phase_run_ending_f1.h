/* FILE 1 ONLY | include > game_phase_run_ending_f1.h */
#ifndef GAME_PHASE_RUN_ENDING_F1_H
#define GAME_PHASE_RUN_ENDING_F1_H

/* What the end of a scenario calls in File 1. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "boot_info.h"
#include "gamedecl.h"
#include "room_change_decls.h"
#include "engine_starting_up_decls.h"
#include "shared_decls.h"

extern u32 gCtrl[];               /* the pads: what was pressed this frame */
extern s8 D_0048C029[];         /* gGame.unk_C8[1]: below 0 when the line is down */
extern char D_0070A7D0[];       /* the ending's two sound files */
extern char D_0070A7F0[];

void GamePhase_RunEnding(void);
void GamePhase_RunEndingOnline(void);
void ErrorPicture_Load(void);
void ErrorPicture_Draw(void);
void ErrorPicture_Release(void);
void Effect_ReleaseMovie(void);
void LevelFade_Stop(void);
void Letterbox_Start(s32 a, s32 b);
void Fade_ResetAll(void);
s32 Movie_GetState(void);
s32 Movie_IsRunning(void);
void Movie_Destroy(void);
void func_0034A480(s32 part);   /* plays part 0 or 1 of the ending film */
void func_0034A600(void);       /* plays the film for being dead */
void func_0034A6F0(void);       /* plays the film for going on */
void func_008244F0(s32 a);
s32 restore_channel_level_and_unpause(s32 a);
s32 query_stream_channel_start_ready(s32 a);
void conditionally_release_stream_start_wait(s32 a);

#ifdef VERSION_F1_US
s32 count_pending_send_bytes(void);     /* in the US discs' own code */
#endif

#ifdef VERSION_F1_PAL
/* SLES_515.89's main program: the subtitles of the second ending film. The Japanese disc has none. */
void prepare_captions(void);            /* 0x1B6380: clears the subtitle work and picks the chosen language's lines */
void start_captions(void);              /* 0x1B63F0: called when the film starts */
void run_captions(void);                /* 0x1B6400: once a frame while the film runs */
void draw_queued_messages(void);
void register_unique_render_callback_up(void (*f)(void));
void unregister_render_callback(void (*f)(void));
void clear_message_queue(void);
s32 func_0034B080(s32 x);
#endif

#endif
