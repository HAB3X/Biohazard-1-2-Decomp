/* FILE 1 ONLY | include > enemy_show_hit_effect_f1_decls.h */
#ifndef ENEMY_SHOW_HIT_EFFECT_F1_DECLS_H
#define ENEMY_SHOW_HIT_EFFECT_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 part;
    s8 offset;
} HitPointF1;

extern HitPointF1 gQueenLeechHitPoints[][4];
extern HitPointF1 gGMutantHitPoints[][4];
extern HitPointF1 gThanatosHitPoints[][4];
extern HitPointF1 gEnemyHitPoints[][3][4];
#endif
