// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > effects > effect_spawn_character_splashes_f1.c */
/* The splashes a character or an enemy makes in water, in File 1. File 2's copy is
   effect_spawn_character_splashes_f2.c; a player's own are in effect_big_body_splashes.c. */

#include "common.h"
#include "effect_switches.h"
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
#include "ver.h"
#include "effect_spawn_character_splashes_f1_decls.h"


/* The splashes a character makes: for each of its bones in the table of splash bones (the effect's kind picks the
   set), one splash where the bone is in the water's band and one where it crosses the surface or moves along it,
   each with its own wait. */
void Effect_SpawnCharacterSplashes(Obj250L *e) {
    DrawObjFull *o = e->target;
#if defined(VERSION_F2) || defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    SplashBone *d;
    SplashState *st = (SplashState *)&e->partIds;
#else
    SplashState *st = (SplashState *)&e->partIds;
    SplashBone *d;
#endif
    Mat44 *m;
    Obj250L *x;
    s32 i;
    s32 fl;
    s16 r;
    f32 w;
    f32 top;
    f32 lo;
    f32 hi;
    u8 k;
    f32 p[3];
    f32 c[3];
    s32 n;

    if (o->active == 0 || o->visible == 0) {
        Effect_Free(e);
        return;
    }
    n = gSplashBoneSets[e->unk4][1];
    if (e->act[0] == 0) {
        if (!(D_0048AEAA[0] & 1)) {
            Effect_Free(e);
            return;
        }
        for (i = 0; i < n; i++) {
            st->waitB[i] = 1;
        }
        e->act[0] = 1;
    }
    *(Vec3 *)p = *(Vec3 *)o->pos;
    p[1] += 200.0f;
    w = Coll_GetFloorHeight(p, &k, 0x81);
    if (k != 0x81) {
        return;
    }
    d = &gSplashBones[gSplashBoneSets[e->unk4][0]];
    top = 3.0f + w;
    for (i = 0; i < n; d++, i++) {
        fl = 0;
        m = *(Mat44 **)((u8 *)o->model + d->bone * 4 + 0x820);
        *(Vec3 *)p = *(Vec3 *)m->m[3];
        lo = w + d->lo;
        hi = w + d->hi;
        if (st->waitA[i] >= 0) {
            st->waitA[i]--;
        }
        if (!(p[1] < lo) && p[1] <= hi) {
            fl = 4;
            if (st->waitA[i] < 0) {
                fl |= 1;
            }
        }
        if (st->waitB[i] >= 0) {
            st->waitB[i]--;
        }
        if (st->waitB[i] < 0) {
            if ((st->prev[i][1] <= hi && !(p[1] <= hi)) || (!(st->prev[i][1] < hi) && p[1] < hi)) {
                fl |= 2;
            } else if (fl & 4) {
                lo = p[0] - st->prev[i][0];
                hi = p[2] - st->prev[i][2];
                if (!(Math_SafeSqrt(lo * lo + hi * hi) < 8.0f)) {
                    fl |= 2;
                }
            }
        }
        *(Vec3 *)st->prev[i] = *(Vec3 *)p;
        if (!(fl & 3)) {
            continue;
        }
        c[0] = p[0];
        c[1] = top;
        c[2] = p[2];
        if (e->unk4 == 1) {
            flvecApplyMat33(p, D_006D8580[i], (f32 *)m);
            c[0] += p[0];
            c[2] += p[2];
        }
        r = random_number(1);
        if (fl & 1) {
            x = Effect_Spawn(NULL, c, gEffectMasks[0x36], 0x36, 0,
                EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
            if (x != NULL) {
                x->size = *(Vec3 *)d->size;
                x->rot[1] = r;
                x->placeFlags = EFFECT_PLACE_TURNED | EFFECT_PLACE_SCALED;
                Effect_SetDefaultTint(x);
                st->waitA[i] = 10;
            }
        }
        if (fl & 2) {
            x = Effect_Spawn(NULL, c, gEffectMasks[0x33], 0x33, 0,
                EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
            if (x != NULL) {
                x->size = *(Vec3 *)d->size;
                x->placeFlags = EFFECT_PLACE_SCALED;
                Effect_SetDefaultTint(x);
                st->waitB[i] = 15;
            }
        }
    }
}
