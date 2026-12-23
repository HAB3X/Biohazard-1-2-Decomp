/* BOTH GAMES | include > front_prefs_decls.h */
#ifndef FRONT_PREFS_DECLS_H
#define FRONT_PREFS_DECLS_H

#include "common.h"

extern s32 gScreenWorkMem[];
void fade_screen_in(s32, s32);
void fade_screen_out(s32, s32);
s32 input_pressed(s32);
void create_modal_for_tagged_text(u8 kind, void *arg);
void Movie_PlaySmallLoop(void);
#ifndef VERSION_F2
extern char gBrowserStartUrl[], D_005F29D8[];
#endif

#endif
