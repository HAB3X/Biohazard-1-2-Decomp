/* BOTH GAMES | include > game_enemies_queen_leech_decls.h */
#ifndef GAME_ENEMIES_QUEEN_LEECH_DECLS_H
#define GAME_ENEMIES_QUEEN_LEECH_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 D_006FB920[][4];      /* action and step pairs to pick from */
u8 QueenLeech_FindNearestPlayer();
s32 QueenLeech_YieldToRoomOwner(Thing *t);
extern s16 gQueenLeechLoop;
extern void *D_0023AFF8[];      /* the shadow definitions */
extern void *D_0023B000[];      /* the hit shapes */
extern void *D_24A000[];        /* the same, in File 2 */

#endif
