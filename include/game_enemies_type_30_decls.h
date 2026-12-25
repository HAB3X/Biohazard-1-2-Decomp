/* BOTH GAMES | include > game_enemies_type_30_decls.h */
#ifndef GAME_ENEMIES_TYPE_30_DECLS_H
#define GAME_ENEMIES_TYPE_30_DECLS_H

#include "common.h"
#include "game_enemies_type_30_file_types.h"
#include "thing.h"
#include "enemy.h"

s32 Enemy30_OnHit(Enemy *t);

extern Vec3 gEnemy30LieOffsetFar;
extern Vec3 gEnemy30LieOffsetNear;
extern f32 kOnePointTwo;
extern void (*gEnemy30DownSteps[])(Thing *t);
extern void (*gEnemy30HurtSteps[])(Thing *t);
void choose_approach_or_contact_step(Thing *t);
extern void (*gEnemy30MoveSteps[])(Thing *t);
extern void (*gEnemy30AttackSteps[])(Thing *t);
extern Vec3 gEnemy30ChaseOffset;
extern Bytes4 D_0023AB38;
extern void (*gEnemy30Actions[])(Thing *t);

#endif
