// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > effects > effect_spawn_burst_forward.c */
/* A handful of pieces that fly one way. */

#include "common.h"
#include "effect.h"
#include "effect_spawn_burst_forward.h"
#include "enums/scenario.h"

/* Puts a handful of pieces about a spot. Row `how` of the table says how many and which. Those of row 5 fly off in
   direction `dir`, except in the scenario Outbreak; the others only keep the direction. */
void Effect_SpawnBurstForward(Vec3 *at, s32 dir, s32 how) {
    Vec3 unused;
    Mat44 m;
    f32 up;
    f32 side;
    ForwardPiece *e;
    s32 id;
    s32 kind;
    s32 n;
    u32 thrown;
    s32 look;
    ForwardBurst *row;

    ClearBytes(&unused, 12);
    thrown = gOptions.scenario != SCENARIO_OUTBREAK;
    row = &gForwardBursts[how];
    id = row->effect;
    n = random_number(1);
    n = gForwardBursts[how].count + (n & gForwardBursts[how].more);
    flmatInit(&m);
    Mtx_RotAngles(0, (s16)dir, 0, &m);
    kind = (u16)id;
    do {
        if ((e = (void *)Effect_AllocForId(kind)) != NULL) {
            Effect_SelectVariant(e, id, 0);
            e->active = 1;
            e->visible = 0;
            e->kind = 0x19;
            e->update = Effect_RunFragmentStep;
            e->draw = Actor_DrawByKind;
            e->kind = 0x19;
            e->unk5 = thrown;
            e->flags = 0x8193;
            e->unk1F4 = gEffectData;
            e->home = *at;
            e->unk1F0 = 0;
            e->noHit = how;
            e->dir = (s16)dir;
            if (how == 5) {
                up = (f32)(random_number(1) % 201) - 70.0f;
            } else {
                up = (f32)(random_number(1) % 101) - 50.0f;
            }
            side = (f32)(random_number(1) % 101) - 50.0f;
            e->pos[1] = e->home.y + up;
            look = gForwardBursts[how].looks[random_number(1) & 7];
            if (thrown == 0) {
                e->pos[0] = e->home.x;
                e->pos[2] = e->home.z + side;
                e->unk30 = e->look = look;
            } else {
                e->pos[0] = e->home.x + side;
                e->pos[2] = e->home.z;
                e->unk30 = e->look = 0;
                e->scale[0] = e->scale[1] = e->scale[2] = (f32)(u32)look / 10.0f;
                if (how == 5) {
                    e->vx = (f32)(random_number(1) & 7);
                    if (side < 0.0f) {
                        e->vx = -e->vx;
                    }
                    e->vy = (f32)(random_number(1) & 3);
                    e->vz = 1.0f + (f32)(random_number(1) & 0xF);
                    flvecApplyMat33_2(&e->vx, &m);
                }
            }
        }
    } while (--n != 0);
    if (how == 4) {
        Effect_SpawnStandard(NULL, at, 0, 0x2D, 0, EFFECT_FLAGS_STANDARD);
    }
}
