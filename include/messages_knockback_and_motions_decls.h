/* BOTH GAMES | include > messages_knockback_and_motions_decls.h */
#ifndef MESSAGES_KNOCKBACK_AND_MOTIONS_DECLS_H
#define MESSAGES_KNOCKBACK_AND_MOTIONS_DECLS_H

#include "common.h"

extern u8 D_006F7617[][64]; /* per difficulty: the timer an enemy set starts with */
void Enemy_WriteMessage(Thing *t, s32 kind, u8 *done);

#endif
