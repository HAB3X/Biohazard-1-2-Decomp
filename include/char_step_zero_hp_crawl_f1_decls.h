/* FILE 1 ONLY | include > char_step_zero_hp_crawl_f1_decls.h */
#ifndef CHAR_STEP_ZERO_HP_CRAWL_F1_DECLS_H
#define CHAR_STEP_ZERO_HP_CRAWL_F1_DECLS_H

#include "common.h"
#include "grabbed.h"
#include "hurt_terminal_step.h"

void Player_StartVibration(DrawObjFull *o, s32 a);
f32 Player_GetVirusPercent(void);
void Char_EnterDownOrDead(DrawObjFull *o, u8 sub);

void Char_StepCollapse(DrawObjFull *o);

#endif
