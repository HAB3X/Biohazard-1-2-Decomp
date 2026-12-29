/* FILE 2 ONLY | include > contact_effects_and_flicker_f2.h */
#ifndef CONTACT_EFFECTS_AND_FLICKER_F2_H
#define CONTACT_EFFECTS_AND_FLICKER_F2_H

#include "common.h"
#include "options.h"
#include "enemy_f2_steps.h"
#include "effect.h"
#include "crow_feather.h"
#include "clearbytes.h"

/* A light, as far as its colour. */
typedef struct {
    u8 pad0[4];
    f32 color[4];
} FlickerLightColor;

/* The work of a task that makes a light flicker and fades it. */
typedef struct {
    u8 pad0[8];         /* 0x00 */
    u8 state;           /* 0x08 */
    u8 pad9[3];         /* 0x09 */
    s16 flickerTime;    /* 0x0C */
    s16 phase;          /* 0x0E */
    s16 fadeLeft;       /* 0x10 */
    s16 fadeTime;       /* 0x12 */
    u8 pad14[0x14];     /* 0x14 */
    FlickerLightColor *light; /* 0x28 */
    u8 pad2C[0x54];     /* 0x2C */
    f32 from[2];        /* 0x80 */
} FlickerFadeTask;

/* An effect, as far as its size and how it fades. */
typedef struct {
    u8 unk0[0xC];
    s16 timer0;         /* 0x0C */
    u8 unkE[4];
    s16 timer3;         /* 0x12 */
    u8 unk14[0x94];
    f32 unkA8;
    u8 unkAC[8];
    f32 scaleX;         /* 0xB4 */
    f32 scaleY;         /* 0xB8 */
    f32 scaleZ;         /* 0xBC */
    u8 unkC0[0x30];
    f32 fade;           /* 0xF0 */
    u8 unkF4[0x14A];
    s16 flags;          /* 0x23E */
} BlastEffect;

/* The crow, as far as its matrix and the way it flies (CrowWork.glideYaw). */
typedef struct {
    u8 unk0[0x50];
    Mat44 mtx;          /* 0x50 */
    u8 unk90[0xC94];
    s16 glideYaw;       /* 0xD24 */
} SpinSource;

extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern u8 D_491366[];
extern f32 D_00249198;
extern f32 D_00249154;
extern f32 D_0024915C;
extern f32 D_00249160;
extern Vec3 gFloorMarkOffset;
extern f32 D_0024918C;

s32 get_session_mode_byte(void);
u16 random_number(s32 n);
void request_bank2_sound_remapped();
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
f32 Coll_GetFloorHeight();
s32 Task_Free();
Obj250L *Effect_Spawn();
void Effect_UpdateSimple();
Obj250L *Effect_SpawnStandard();
void Effect_SpawnContact1();
void Effect_SpawnWeaponHit();
void Effect_SpawnBurst72To75();
void Effect_SpawnShockSparks();
void Effect_UpdateWithRandomPartAngle();
f32 func_343080(s8 a);
s32 Light_FreeSlot();
void Effect_UpdateThenFadeOut();
f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);
void Effect_UpdateFallingSpinner();

void Effect_SpawnContactByKind(ActorF2 *o, Mat44 *m, f32 *pos, s32 kind);
void Effect_SpawnWithFloorMark(f32 *pos, s32 turn, f32 size, s32 sound);
void Crow_SpawnFeathers(SpinSource *o, s32 kind);
void Task_FlickerThenFadeLight(FlickerFadeTask *task);

extern u8 gEffectMasks[];

#endif
