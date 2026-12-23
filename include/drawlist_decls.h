/* BOTH GAMES | include > drawlist_decls.h */
#ifndef DRAWLIST_DECLS_H
#define DRAWLIST_DECLS_H

#include "common.h"
#include "system.h"

s32 flPS2DmaAddQueue(u32 entry, DmaQueue *q);
void func_6AC010(void); /* GAME.BIN */
s32 flPS2DmaWait(void);
extern u8 *gDoubleByteForms; /* double-byte forms of the single-byte characters */

#endif
