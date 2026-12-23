/* BOTH GAMES | include > push_and_scripted_f2_decls.h */
#ifndef PUSH_AND_SCRIPTED_F2_DECLS_H
#define PUSH_AND_SCRIPTED_F2_DECLS_H

#include "common.h"
#include "actord.h"

extern ActorD gPlayers[];
extern s32 gCharacterCount;
typedef struct PoolEntry {
    s8 active;
    s8 visible;
    u8 padding[0xDB0 - 2];
} PoolEntry;
extern PoolEntry gEnemyPool[];
void func_007101B0(PoolEntry *e, u8 id, s32 a, u8 b);

#endif
