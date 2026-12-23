/* BOTH GAMES | include > game_enemies_type_30_decls.h */
#ifndef GAME_ENEMIES_TYPE_30_DECLS_H
#define GAME_ENEMIES_TYPE_30_DECLS_H

#include "common.h"
#include "game_enemies_type_30_file_types.h"
#include "thing.h"
#include "enemy.h"

s32 Enemy30_OnHit(Enemy *t);

extern Vec3 D_006DADE0;
extern Vec3 D_006DADF0;
extern f32 kOnePointTwo;
extern void (*D_006DAD20[])(Thing *t);
extern void (*D_006DAD08[])(Thing *t);
void choose_approach_or_contact_step(Thing *t);
extern void (*D_006DACD0[])(Thing *t);
extern void (*D_006DACF8[])(Thing *t);
extern Vec3 D_006DAD60;
extern Bytes4 D_0023AB38;
extern void (*D_006DACB0[])(Thing *t);

#endif
