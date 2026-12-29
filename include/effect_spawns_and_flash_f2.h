/* FILE 2 ONLY | include > effect_spawns_and_flash_f2.h */
#ifndef EFFECT_SPAWNS_AND_FLASH_F2_H
#define EFFECT_SPAWNS_AND_FLASH_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "enemy_f2_steps.h"
#include "effect.h"
#include "effect_table.h"

/* A kind of fragment: its effect and which of its looks. */
typedef struct {
    u8 id;
    u8 look;
} FragmentKind;

/* The eight kinds a set rolls from. */
typedef struct {
    u8 kind[8];
} FragmentSet;

/* Three colours. */
typedef struct {
    ThreeSizes v[3];
} ThreeTints;

/* The task of a light that flickers and then fades (Light_SpawnActionFlash makes it). */
typedef struct {
    u8 unk0[8];
    u8 act[4];          /* 0x08 */
    u8 unkC[2];
    s16 flicker;        /* 0x0E: counts down, over and over */
    s16 fadeLeft;       /* 0x10: frames */
    s16 fadeTime;       /* 0x12 */
    u8 unk14[0x24 - 0x14];
    ActorF2 *who;       /* 0x24 */
    LightColour *light; /* 0x28 */
    u8 unk2C[0x80 - 0x2C];
    f32 from[3];        /* 0x80: the colour the fade starts at */
} FlickerThenFadeTask;

extern u8 gOptionsHalfRate[];
extern FragmentSet gFragmentSets[];
extern FragmentKind gFragmentLooks[];
extern u8 gEffectMasks[];

u16 random_number(s32 n);
void Vec3_Add();
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
Obj250L *Effect_AllocForId();
f32 Coll_GetFloorHeight();
void Actor_DrawByKind();
s32 Task_Free();
f32 func_343080(s8 a);
s32 Light_FreeSlot();
void Effect_StepFallAndFade();
void spawn_scaled_effect_by_table(f32 *, s32, f32);
Obj250L *Effect_SpawnStandard();
Obj250L *Effect_Spawn();
void Effect_UpdateStepSplashes();
void Effect_UpdateSimple();
Obj250L *Effect_SpawnSurfaceEffect();

void Effect_SpawnForEnemy(ActorF2 *o);
Obj250L *Effect_SpawnRolledFragment(Vec3 *at, s32 set);
void Task_FlickerLightThenFade(FlickerThenFadeTask *t);

#endif
