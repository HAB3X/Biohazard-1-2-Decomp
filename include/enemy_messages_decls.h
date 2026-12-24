/* BOTH GAMES | include > enemy_messages_decls.h */
#ifndef ENEMY_MESSAGES_DECLS_H
#define ENEMY_MESSAGES_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 gEnemyMessageLengths[];

s32 read_zone_link_endpoint(u8 a, u8 *b, u8 *c, u8 *d);


/* match: the original callers here read a signed byte back (zombie.c's copy is written as void). */
s8 Enemy_PickRoutePoint(f32 *pos, s8 to, s8 from);

#endif
