// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_big_body_splashes_f2.c */
/* The splashes of a big body in water in File 2. */

#include "common.h"
#include "effect_big_body_splashes_f2.h"

/* Makes splashes where eleven bones of a big body go into the water, come out of it or move in it.
   File 2 only. */
void Effect_UpdateBigBodySplashes(Obj250L *e) {
    ActorF2 *o;
    BodySplashBone *d;
    BodySplashMarks *st = (BodySplashMarks *)e->partIds;
    Obj250L *x;
    s32 i;
    s32 fl;
    f32 dx;
    f32 dz;
    s16 r;
    f32 w;
    f32 top;
    f32 lo;
    f32 hi;
    u8 k;
    f32 p[3];
    f32 c[3];

    if (e->act[0] == 0) {
        if (!(D_0049010A[0] & 1)) {
            Effect_Free(e);
            return;
        }
        for (i = 0; i < 11; i++) {
            st->waitB[i] = 1;
        }
        e->act[0] = 1;
    }
    o = (ActorF2 *)e->target;
    if (o->room != D_3137BC[0] || o->drawn == 0) {
        return;
    }
    *(Vec3 *)p = *(Vec3 *)o->pos;
    p[1] += 200.0f;
    w = Coll_GetFloorHeight(p, &k, 0x81);
    if (k != 0x81) {
        return;
    }
    top = 3.0f + w;
    d = D_006D8478;
    for (i = 0; i < 11; i++, d++) {
        *(Vec3 *)p = *(Vec3 *)((WadingModel *)o->model)->world[d->bone]->m[3];
        fl = 0;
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
            if ((st->prev[i].y <= hi && !(p[1] <= hi)) || (!(st->prev[i].y < hi) && p[1] < hi)) {
                fl |= 2;
            } else if (fl & 4) {
                dx = p[0] - st->prev[i].x;
                dz = p[2] - st->prev[i].z;
                if (!(Math_SafeSqrt(dx * dx + dz * dz) < 8.0f)) {
                    fl |= 2;
                }
            }
        }
        st->prev[i] = *(Vec3 *)p;
        if (!(fl & 3)) {
            continue;
        }
        c[0] = p[0];
        c[1] = top;
        c[2] = p[2];
        r = random_number(1);
        if (fl & 1) {
            x = Effect_Spawn(NULL, c, D_006DE4B6[0], 0x36, 0, 0x1A193, Effect_UpdateSimple);
            if (x != NULL) {
                *(Vec3 *)x->velocity = d->size;
                x->unk92 = r;
                x->unk23E = 6;
                Effect_SetDefaultTint(x);
                st->waitA[i] = 10;
            }
        }
        if (fl & 2) {
            x = Effect_Spawn(NULL, c, D_006DE4B3[0], 0x33, 0, 0x1A193, Effect_UpdateSimple);
            if (x != NULL) {
                *(Vec3 *)x->velocity = d->size;
                x->unk23E = 4;
                Effect_SetDefaultTint(x);
                st->waitB[i] = 15;
            }
        }
    }
}
