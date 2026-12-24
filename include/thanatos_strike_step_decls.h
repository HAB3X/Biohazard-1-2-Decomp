/* BOTH GAMES | include > thanatos_strike_step_decls.h */
#ifndef THANATOS_STRIKE_STEP_DECLS_H
#define THANATOS_STRIKE_STEP_DECLS_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "enemy_ai.h"
#include "game_enemies_thanatos_decls.h"
#include "enums/act_thanatos.h"
#include "thanatos_attack_f1_decls.h"

s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);
extern u8 *gThanatosTarget;

#endif
