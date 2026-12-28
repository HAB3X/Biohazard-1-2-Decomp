/* FILE 2 ONLY | include > effect_parts_and_fragments_f2.h */
#ifndef EFFECT_PARTS_AND_FRAGMENTS_F2_H
#define EFFECT_PARTS_AND_FRAGMENTS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "effect.h"
#include "effect_table.h"
#include "sound_with_effect_tasks_f2.h"

/* Where the five flares start, by a flare's number. */
typedef struct {
    Vec3 v[5];
} FivePoints;

/* What flares fall from, as far as its place. */
typedef struct {
    u8 unk0[0x1F0];
    Vec3 at;            /* 0x1F0 */
} FlareSource;

/* Which way a swinging effect must pass the point for the sound (SoundTask.act[3]). */
enum SwingPass {
    SWING_PASS_A_DOWN = 0,
    SWING_PASS_A_UP = 1,
    SWING_PASS_B_DOWN = 2,
    SWING_PASS_B_UP = 3
};

extern FivePoints D_00717BE0;    /* the flares' start points, from the place they fall from */

u16 random_number(s32 n);
void Vec3_Add();
void request_bank2_sound_remapped();
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
Obj250L *Effect_AllocForId();
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
s32 Effect_Free();
void Effect_ReleaseParts();
u8 Effect_PlacePartByTrack();
void Effect_UpdateTumblingFragment();
void Actor_DrawByKind();
Obj250L *Effect_FindByKind(u8 kind);
s32 Task_Free();

void Effect_UpdateTimedParts(Obj250L *e);
void Effect_UpdateFragmentShower(Obj250L *e);
void Effect_UpdateFallingFlare(Obj250L *e);

#endif
