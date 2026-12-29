/* FILE 1 ONLY | include > smoke_cloud_on_character_f1_decls.h */
#ifndef SMOKE_CLOUD_ON_CHARACTER_F1_DECLS_H
#define SMOKE_CLOUD_ON_CHARACTER_F1_DECLS_H

#include "common.h"
#include "thing.h"

/* Where the sparks of an enemy type are: the bone, and how many. */
typedef struct {
    s32 kind;           /* the enemy type (-1 ends the list) */
    s32 bone;
    s32 count;
} ShockEnemyPlace;

/* How big they are: the first number of each pair, in the order of the places. */
typedef struct {
    f32 size[6][2];
} ShockSizePairs;

extern ShockSizePairs D_006D7E60;
extern ShockEnemyPlace gShockedEnemies[];
void Effect_UpdateSimple(Obj250L *e);
void Effect_WaitThenStart(Obj250L *e);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void Light_SpawnBlueAt(f32 *pos);
u16 random_number(s32 n);
#endif
