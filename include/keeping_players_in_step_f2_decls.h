/* BOTH GAMES | include > keeping_players_in_step_f2_decls.h */
#ifndef KEEPING_PLAYERS_IN_STEP_F2_DECLS_H
#define KEEPING_PLAYERS_IN_STEP_F2_DECLS_H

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
void Char_ConsumeItemById(DrawObjFull *o, u16 item);

#endif
