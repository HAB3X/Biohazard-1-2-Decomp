// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > effects > effect_update_fog_flash_f1.c */
/* Flashes the room's ambient colour offset and pushes the fog planes outward over 10 frames, then eases both back to
   the room's light settings over 90 frames and frees the effect. */

#include "common.h"
#include "options.h"
#include "scene.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_pool.h"
#include "effect_update_fog_flash_f1_decls.h"


/* Flashes the room's ambient colour offset and pushes the fog planes outward over 10 frames, then eases both back to
   the room's light settings over 90 frames and frees the effect.
   File 1 only. */
void Effect_UpdateFogFlash(Obj250L *e) {
    FogFlashEff *fe = (FogFlashEff *)e;
    Scene *s = &gSceneLights;

    if (fe->fogNearSaved != gSceneLights.fogNear || fe->fogFarSaved != s->fogFar || e->act[0] == 0) {
        e->ofs[0] = s->fogNear;
        e->ofs[1] = s->fogFar;
    }
    switch (e->act[0]) {
    case 0:
        e->visible = 0;
        e->act[0] = 1;
        e->timer0 = 0;
        e->timer1 = 10;
        e->timer2 = 5;
        fe->step[0] = 6.0f;
        fe->step[1] = 6.0f;
        fe->step[2] = 4.0f;
        fe->cur[2] = 0.0f;
        fe->cur[1] = 0.0f;
        fe->cur[0] = 0.0f;
        s->offset0[3] = 0;
        s->offset0[2] = 0;
        s->offset0[1] = 0;
        s->offset0[0] = 0;
        break;
    case 1:
        if (--e->timer2 < 0) {
            e->act[0] = 2;
        }
        break;
    case 10:
        e->act[0] = 2;
        e->timer0 = 0;
        e->timer1 = 10;
        fe->step[0] = 6.0f;
        fe->step[1] = 6.0f;
        fe->step[2] = 4.0f;
        /* fallthrough */
    case 2:
        if (e->timer0++ < 10) {
            fe->cur[0] += fe->step[0];
            fe->cur[1] += fe->step[1];
            fe->cur[2] += fe->step[2];
            if (fe->cur[0] > 60.0f) {
                fe->cur[0] = 60.0f;
            }
            if (fe->cur[1] > 60.0f) {
                fe->cur[1] = 60.0f;
            }
            if (fe->cur[2] > 40.0f) {
                fe->cur[2] = 40.0f;
            }
            s->offset0[0] = (s32)fe->cur[0];
            s->offset0[1] = (s32)fe->cur[1];
            s->offset0[2] = (s32)fe->cur[2];
            {
                f32 t = e->timer1;
                e->timer1--;
                fe->fogStep[0] = (-10000.0f - s->fogNear) / t;
                fe->fogStep[1] = (10000.0f - s->fogFar) / t;
            }
            s->fogNear += fe->fogStep[0];
            s->fogFar += fe->fogStep[1];
            if (s->fogNear < -10000.0f) {
                s->fogNear = -10000.0f;
            }
            if (s->fogFar > 10000.0f) {
                s->fogFar = 10000.0f;
            }
        } else {
            e->act[0] = 3;
            e->timer0 = 90;
            e->timer1 = 0;
            fe->step[0] = 60.0f / 90.0f;
            fe->step[1] = 60.0f / 90.0f;
            fe->step[2] = 40.0f / 90.0f;
        }
        break;
    case 3:
        if (--e->timer0 < 0) {
            u8 old = gSceneLights.unk31D;
            gSceneLights.unk31D = -1;
            RoomLight_SetCurrent(old);
            gSceneLights.offset0[0] = 0;
            gSceneLights.offset0[1] = 0;
            gSceneLights.offset0[2] = 0;
            Effect_Free(e);
            return;
        }
        fe->cur[0] = (f32)e->timer0 * fe->step[0];
        fe->cur[1] = (f32)e->timer0 * fe->step[1];
        fe->cur[2] = (f32)e->timer0 * fe->step[2];
        s->offset0[0] = (s32)fe->cur[0];
        s->offset0[1] = (s32)fe->cur[1];
        s->offset0[2] = (s32)fe->cur[2];
        if (s->offset0[0] < 0) {
            s->offset0[0] = 0;
        }
        if (s->offset0[1] < 0) {
            s->offset0[1] = 0;
        }
        if (s->offset0[2] < 0) {
            s->offset0[2] = 0;
        }
        {
            f32 d = 1.0f + (f32)e->timer0;
            fe->fogStep[0] = (e->ofs[0] - s->fogNear) / d;
            fe->fogStep[1] = (e->ofs[1] - s->fogFar) / d;
        }
        s->fogNear += fe->fogStep[0];
        s->fogFar += fe->fogStep[1];
        if (s->fogNear > e->ofs[0]) {
            s->fogNear = e->ofs[0];
        }
        if (s->fogFar < e->ofs[1]) {
            s->fogFar = e->ofs[1];
        }
        break;
    }
    fe->fogNearSaved = s->fogNear;
    fe->fogFarSaved = s->fogFar;
}
