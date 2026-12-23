/* BOTH GAMES | include > engine_memory_cards_decls.h */
#ifndef ENGINE_MEMORY_CARDS_DECLS_H
#define ENGINE_MEMORY_CARDS_DECLS_H

#include "common.h"

void close_card_sockets(void);
void Card_SetUpScreen(s32 mode, s32 kind);
s32 SaveScreen_Run(void);
void Card_SetUpScreenF2(s32 mode, s32 kind);
void scramble_save_image(u16 *s);
s32 unscramble_save_image(u16 *s);

#endif
