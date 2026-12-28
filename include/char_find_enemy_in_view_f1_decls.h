/* BOTH GAMES | include > char_find_enemy_in_view_f1_decls.h */
#ifndef CHAR_FIND_ENEMY_IN_VIEW_F1_DECLS_H
#define CHAR_FIND_ENEMY_IN_VIEW_F1_DECLS_H

#include "common.h"
#include "thing.h"

/* A model, as far as its bones. */
typedef struct {
    u8 pad[0x820];
    FlBone *bones[1];        /* 0x820 */
} ModelBones;

extern Thing gEnemyPool[50];
#endif
