/* FILE 2 ONLY | include > effect_spawns_by_kind_f2.h */
#ifndef EFFECT_SPAWNS_BY_KIND_F2_H
#define EFFECT_SPAWNS_BY_KIND_F2_H

#include "common.h"
#include "vu0.h"
#include "actor_f2.h"
#include "effect.h"
#include "effect_table.h"
#include "scene.h"

/* A colour. */
typedef struct {
    f32 v[3];
} GlintTint;

extern u8 gRuleBits[];
extern u8 D_00717B70[];    /* by weapon kind less one: its casing, 0xFF for none */
extern u8 D_00717AB8[];    /* by casing: the effect's id */
extern Vec3 D_00717AD0[];  /* by casing: where it leaves the weapon */
extern s8 D_4912C8[];
extern u8 D_3B31F5[];     /* the room camera's special view, 0 off */
extern s8 D_3134E4[];    /* by player: the frames left of their pulse, -1 none (OwnerTimer_Task) */
extern s8 D_3134E8[];    /* by player: the pulse's colour */
extern Vec3 D_0072DB00[];    /* by colour: white, red, green, blue: how much brighter */

u16 random_number(s32 n);
void Vec3_Add();
s32 get_session_mode_byte();
Obj250L *Effect_AllocForId();
void Effect_UpdateThrownCasing();
void Actor_DrawByKind();
void Mtx_RotAngles();
s32 Mat_GetHeading();
void flSetRenderState();
void *memcpy(void *d, const void *s, u32 n);
Obj250L *Effect_Spawn();
void Effect_UpdateDelayed();
void Effect_SetTint(Obj250L *p, f32 r, f32 g, f32 b);

void Effect_SpawnAtBoneByKind(void *owner, Mat44 *m, s32 weapon);
void Effect_SpawnTintedGlintInTurn(Vec3 *at, s16 *turn, GlintTint *c);
void Char_SetPulseLight(ActorF2 *o);

#endif
