/* FILE 2 ONLY | include > effect_start_from_table_f2.h */
#ifndef EFFECT_START_FROM_TABLE_F2_H
#define EFFECT_START_FROM_TABLE_F2_H

#include "common.h"
#include "effect.h"
#include "effect_parts.h"
#include "effect_table.h"
#include "vu0.h"

extern EffectTableRow gEffectTable[];

Obj250L *Effect_AllocFromId();
u16 random_number();
/* match: declared here as the original's caller saw it. */
void bind_effect_resource_id_model_index(void *, u16, s16);
void Effect_UpdateTimedParts(Obj250L *e);
void Effect_DrawQueuedPart();
void tick_delayed_effect_spawner();
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
EffectPart *Effect_TakePart();
s16 IdList_IndexOf();
void Vec3_Add();

Obj250L *Effect_StartFromTable(s32 id, Mat44 *on, Vec3 *place, EffectTurn *turn);

#endif
