/* BOTH GAMES | include > enemy_messages_f2_externs.h */
#ifndef ENEMY_MESSAGES_F2_EXTERNS_H
#define ENEMY_MESSAGES_F2_EXTERNS_H

#include "common.h"
#include "actor_f2.h"
#include "npc.h"

extern u8 D_0071A004[];
extern u8 D_0071A008[];
extern u8 D_00760609[];
extern u8 D_0076060A[];
extern u8 D_0071A00C[];
extern s16 D_0071A00E[];
extern u8 D_0076061A[];
extern u8 D_0076061B[];
extern u8 D_0076061C[];
extern u8 D_0076061D[];
void EnemySet_ApplyToEnemy();
extern Npc gNpcPool[];
typedef struct {
u8 pad0[4];
u8 act[4];
s16 half[2];
s16 more[4];
} ShortMsg;
extern ShortMsg gNetMsg;

#endif
