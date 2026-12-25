/* BOTH GAMES | include > nearness_lists.h */
#ifndef NEARNESS_LISTS_H
#define NEARNESS_LISTS_H

#include "common.h"
#include "object.h"
#include "npc.h"
#include "thing.h"

/* A model, as its bones are read here. */
typedef struct {
    u8 unk0[0x820];
    u8 *bones[128];         /* 0x820 */
} SkeletonModel;

/* Where a thing stands. */
typedef struct {
    u8 unk0[0x38];
    Vec3 pos;               /* 0x38 */
} PlacedThing;

extern DrawObjFull gPlayers[8];
extern Npc gNpcPool[10];
extern Thing gEnemyPool[50];

s32 is_session_offline(void);
f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2);
s16 Geom_HeadingTo(f32 *from, f32 *to);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 kind, s32 a, s32 *which);
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 kind, s32 skip);
void Rel_SortByDistance(f32 *dist, s32 n, u8 *ids);

#endif
