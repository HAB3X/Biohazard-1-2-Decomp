// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common > enemy_run_knockbacks_f2.c */
/* How an enemy's body parts jolt back when it is hit, in File 2. File 1's copy is enemy_run_knockbacks_f1.c. */

#include "common.h"
#include "enemy_run_knockbacks_f2.h"

/* Runs an enemy's two knockbacks for a frame: a hit makes a body part jolt back, then ease straight again. defs holds
   each knockback's strength across and along (two angles) and how many frames it lasts. Many enemies' every-frame
   updates call it (Dog_Update, GammaHunter_Update and others); the player sees the enemy reel from
   the shot.
   Each knockback's steps (state): KNOCK_OFF; KNOCK_WAIT, the short wait Knockback_StartRandomPair set; KNOCK_START,
   when the hit's direction is seen from the enemy's own facing, and the bigger of its two flat parts decides which way
   the part tips; KNOCK_EASE_BACK, back a little each frame until both angles are 0, which ends it. The frame that ends
   one returns at once, so the other knockback, if it comes after, waits a frame, and the part keeps its last turn until
   something else sets it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks) {
    f32 v[3];
    s16 *vz;
    Knock *k;
    s32 n;
    u8 *state;
    f32 m[16];
    f32 az;
    f32 ax;
    u8 i;

    /* match: a copy of the counter (n), a pointer to the state and one to vz, and ks[i] written out where vz is eased
       back: the original keeps each apart. Without the copy the code is 5 instructions longer, without the pointer to
       vz 2 shorter, with k for ks[i] 3 shorter, and with k->state 6 instructions differ. */
    for (i = 0; (n = i) < 2; i++) {
        k = &ks[i];
        state = &k->state;
        if (*state == KNOCK_OFF) {
            continue;
        }
        switch (*state) {
        case KNOCK_WAIT:
            if (--k->timer <= 0) {
                (*state)++;
            }
            break;
        case KNOCK_START:
            (*state)++;
            flmatInvert(m, t->mtx);
            flvecApplyMat33(v, t->hitDir, m);
            ax = flAbs(v[0]);
            az = flAbs(v[2]);
            vz = &k->vz;
            k->vx = defs[n].x;
            *vz = defs[n].z;
            if (ax > az) {
                k->vx = v[0] * k->vx;
                *vz = v[2] * *vz;
            } else {
                *vz = v[0] * *vz;
                k->vx = v[2] * k->vx;
            }
            k->dx = -(k->vx / defs[n].frames);
            k->dz = -(*vz / defs[n].frames);
            k->dx /= (s16)gFrameStep;
            k->dz /= (s16)gFrameStep;
            break;
        case KNOCK_EASE_BACK:
            if (k->vx != 0) {
                k->vx += k->dx;
                if (k->dx > 0) {
                    if (k->vx > 0) {
                        k->vx = 0;
                    }
                } else if (k->dx < 0) {
                    if (k->vx < 0) {
                        k->vx = 0;
                    }
                }
            }
            vz = &k->vz;
            if (*vz != 0) {
                *vz += ks[i].dz;
                if (ks[i].dz > 0) {
                    if (*vz > 0) {
                        *vz = 0;
                    }
                } else if (ks[i].dz < 0) {
                    if (*vz < 0) {
                        *vz = 0;
                    }
                }
            }
            if (k->vx == 0 && *vz == 0) {
                ks[i].state = KNOCK_OFF;
                return;
            }
            break;
        }
        Model_SetPartRotation(t, ks[i].arg, &ks[i]);
    }
}
