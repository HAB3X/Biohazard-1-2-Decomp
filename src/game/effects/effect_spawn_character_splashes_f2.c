// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawn_character_splashes_f2.c */
/* The splashes of a character that walks in water in File 2. */

#include "common.h"
#include "effect_spawn_character_splashes_f2.h"

/* Makes rings and splashes where the bones of a character touch the water, by which bones are in it and how far they
   moved.
   File 2 only. */
void Effect_SpawnCharacterSplashes(WaterEffect *e) {
    u8 kind;
    WetPoint p;
    WetPoint c;
    s32 n;
    WadingBody *o = e->who;
    WaterBone *d;
    WaterMarks *st = &e->st;
    Mat44 *m;
    Obj250L *x;
    s32 i;
    s32 fl;
    s16 r;
    f32 w;
    f32 top;
    f32 lo;
    f32 hi;

    if (o->active == 0 || o->visible == 0) {
        Effect_Free(e);
        return;
    }
    n = D_0071A7F0[e->set].n;
    if (e->act == 0) {
        if (!(D_0049010A[0] & 1)) {
            Effect_Free(e);
            return;
        }
        for (i = 0; i < n; i++) {
            st->waitB[i] = 1;
        }
        e->act = 1;
    }
    p = o->pos;
    ((f32 *)&p)[1] += 200.0f;
    w = Coll_GetFloorHeight(&p, &kind, 0x81);
    if (kind != 0x81) {
        return;
    }
    d = &D_0071A370[D_0071A7F0[e->set].first];
    top = 3.0f + w;
    for (i = 0; i < n; d++, i++) {
        m = o->model->bones[d->bone];
        fl = 0;
        p = *(WetPoint *)m->m[3];
        lo = w + d->lo;
        hi = w + d->hi;
        if (st->waitA[i] >= 0) {
            st->waitA[i]--;
        }
        if (!(((f32 *)&p)[1] < lo) && ((f32 *)&p)[1] <= hi) {
            fl = 4;
            if (st->waitA[i] < 0) {
                fl |= 1;
            }
        }
        if (st->waitB[i] >= 0) {
            st->waitB[i]--;
        }
        if (st->waitB[i] < 0) {
            if ((st->prev[i].y <= hi && !(((f32 *)&p)[1] <= hi)) || (!(st->prev[i].y < hi) && ((f32 *)&p)[1] < hi)) {
                fl |= 2;
            } else if (fl & 4) {
                f32 dx = p.x - st->prev[i].x;
                f32 dz = ((f32 *)&p)[2] - st->prev[i].z;
                if (!(Math_SafeSqrt(dx * dx + dz * dz) < 8.0f)) {
                    fl |= 2;
                }
            }
        }
        st->prev[i] = p;
        if (fl & 3) {
            c.x = p.x;
            ((f32 *)&c)[1] = top;
            ((f32 *)&c)[2] = ((f32 *)&p)[2];
            if (e->set == 1) {
                flvecApplyMat33(&p, &D_0071A790[i], m);
                c.x += p.x;
                ((f32 *)&c)[2] += ((f32 *)&p)[2];
            }
            r = random_number(1);
            if (fl & 1) {
                x = Effect_Spawn(0, &c, D_006DE4B6[0], 0x36, 0, 0x1A193, Effect_UpdateSimple);
                if (x != NULL) {
                    *(WetPoint *)x->velocity = d->vel;
                    x->unk92 = r;
                    x->unk23E = 6;
                    Effect_SetDefaultTint(x);
                    st->waitA[i] = 10;
                }
            }
            if (fl & 2) {
                x = Effect_Spawn(0, &c, D_006DE4B3[0], 0x33, 0, 0x1A193, Effect_UpdateSimple);
                if (x != NULL) {
                    *(WetPoint *)x->velocity = d->vel;
                    x->unk23E = 4;
                    Effect_SetDefaultTint(x);
                    st->waitB[i] = 15;
                }
            }
        }
    }
}
