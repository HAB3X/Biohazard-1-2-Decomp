/* BOTH GAMES | include > game_setup_from_select_decls.h */
#ifndef GAME_SETUP_FROM_SELECT_DECLS_H
#define GAME_SETUP_FROM_SELECT_DECLS_H

#include "common.h"

/* Ten message strings (D_006D5F20's ids) copied out, at most 38 characters each. */
extern u16 D_006D5F20[10];
extern char *gPromptStrings[10];
#ifdef VERSION_F1_PAL
#define PROMPT_SIZE 64      /* its languages have longer prompts */
#else
#define PROMPT_SIZE 40
#endif
extern char D_0070E2B0[10][PROMPT_SIZE];

#endif
