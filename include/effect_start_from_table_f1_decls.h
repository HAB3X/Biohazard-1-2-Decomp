/* FILE 1 ONLY | include > effect_start_from_table_f1_decls.h */
#ifndef EFFECT_START_FROM_TABLE_F1_DECLS_H
#define EFFECT_START_FROM_TABLE_F1_DECLS_H

#include "common.h"
#include "effect.h"
#include "effect_parts.h"
#include "effect_table.h"

extern EffectTableRow gEffectTable[];

void tick_follow_effect(Obj250L *e);
void Effect_DrawQueuedPart(Obj250L *e);
void tick_delayed_effect_spawner(Obj250L *e);
void Effect_TickFacingCamera(Obj250L *e);
void *allocate_render_work(s16 id);
void bind_effect_resource_id_model_index(Obj250L *e, u16 id, s16 variant);
u16 random_number(s32 which);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
EffectPart *Effect_TakePart(void);
s16 IdList_IndexOf(s16 id);
void Vec3_Add(f32 *out, f32 *base, f32 *ofs);

s32 Effect_StartFromTable(s32 id, Mat44 *on, Vec3 *place, EffectTurn *turn);

#endif
