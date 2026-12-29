/* FILE 1 ONLY | include > player_step_paired_action_f1_decls.h */
#ifndef PLAYER_STEP_PAIRED_ACTION_F1_DECLS_H
#define PLAYER_STEP_PAIRED_ACTION_F1_DECLS_H

#include "common.h"
#include "game.h"
#include "grabbed.h"
#include "npc.h"
#include "shoulder_partner.h"

extern f32 D_00239DDC;      /* how fast the slow ways of walking play */
void Char_ClearStart(DrawObjFull *o);
void Char_TurnWithPartner(DrawObjFull *o);

void Char_StepSupportPartner(DrawObjFull *o);

#endif
