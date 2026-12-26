// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common > enemy_run_knockbacks_f2.c */
/* How the parts of File 2's enemies give way to a blow. */

#include "common.h"
#include "enemy_run_knockbacks_f2.h"

/* Runs the two knockbacks of an enemy: after a short wait the part tips away from the blow, then comes back over some
   frames.
   File 2 only. */
void Enemy_RunKnockbacks(KnockedEnemy *t, KnockbackDef *defs, KnockbackNow *ks) {
    f32 v[3];
    s16 *y;
    KnockbackNow *k;
    s32 n;
    u8 *st;
    f32 m[16];
    KnockbackDef *d;
    f32 az;
    f32 ax;
    u8 i;

    for (i = 0; (n = i) < 2; i++) {
        k = &ks[i];
        st = &k->state;
        if (*st == 0) {
            continue;
        }
        switch (*st) {
        case 1:
            if (--k->timer <= 0) {
                (*st)++;
            }
            break;
        case 2:
            (*st)++;
            flmatInvert(m, t->mtx);
            flvecApplyMat33(v, t->dir, m);
            ax = flAbs(v[0]);
            az = flAbs(v[2]);
            d = &defs[n];
            y = &k->v[1];
            k->v[0] = d->x;
            *y = d->z;
            if (ax > az) {
                k->v[0] = v[0] * k->v[0];
                *y = v[2] * *y;
            } else {
                *y = v[0] * *y;
                k->v[0] = v[2] * k->v[0];
            }
            k->d[0] = -(k->v[0] / d->frames);
            k->d[1] = -(*y / d->frames);
            k->d[0] /= (s16)gFrameStep;
            k->d[1] /= (s16)gFrameStep;
            break;
        case 3:
            if (k->v[0] != 0) {
                k->v[0] += k->d[0];
                if (k->d[0] > 0) {
                    if (k->v[0] > 0) {
                        k->v[0] = 0;
                    }
                } else if (k->d[0] < 0) {
                    if (k->v[0] < 0) {
                        k->v[0] = 0;
                    }
                }
            }
            y = &k->v[1];
            if (*y != 0) {
                *y += ks[i].d[1];
                if (ks[i].d[1] > 0) {
                    if (*y > 0) {
                        *y = 0;
                    }
                } else if (ks[i].d[1] < 0) {
                    if (*y < 0) {
                        *y = 0;
                    }
                }
            }
            if (k->v[0] == 0 && *y == 0) {
                ks[i].state = 0;
                return;
            }
            break;
        }
        Model_SetPartRotation(t, ks[i].part, &ks[i]);
    }
}
