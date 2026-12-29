// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > enemies > common > enemy_run_knockbacks_f1.c */
/* How an enemy's body parts jolt back when it is hit, in File 1. File 2's copy is
   enemy_run_knockbacks_f2.c. */

#include "common.h"
#include "enemy_motion.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "knockback.h"
#include "enemy_run_knockbacks_f1_decls.h"

#pragma push
#pragma optimization_level 4 /* match: at the file's own level 3 the function is 26 instructions longer */
/* Runs an enemy's two knockbacks for a frame: a hit makes a body part jolt back, then ease straight again. defs holds
   each knockback's strength across and along (two angles) and how many frames it lasts. Many enemies' every-frame
   updates call it (Dog_Update, AlphaHunter_Update, GammaHunter_Update and others); the player sees the enemy reel from
   the shot.
   Each knockback's steps (state): KNOCK_OFF; KNOCK_WAIT, the short wait Knockback_StartRandomPair set; KNOCK_START,
   when the hit's direction is seen from the enemy's own facing, and the bigger of its two flat parts decides which way
   the part tips; KNOCK_EASE_BACK, back a little each frame until both angles are 0, which ends it. The frame that ends
   one returns at once, so the other knockback, if it comes after, waits a frame, and the part keeps its last turn
   until something else sets it. */
void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks) {
    f32 m[16];
    f32 v[3];
    f32 ax;
    f32 az;
    u8 i;
    s32 idx;
    s16 step;

    /* match: i is copied to idx in the test; copied in the loop's body, 23 instructions differ. */
    for (i = 0; (idx = i) < 2; i++) {
        switch (ks[i].state) {
        case KNOCK_WAIT:
            if (--ks[i].timer <= 0) {
                ks[i].state++;
            }
            break;
        case KNOCK_START:
            ks[i].state++;
            flmatInvert(m, t->mtx);
            flvecApplyMat33(v, t->hitDir, m);
            ax = flAbs(v[0]);
            az = flAbs(v[2]);
            ks[i].vx = defs[idx].x;
            ks[i].vz = defs[idx].z;
            if (!(ax <= az)) {
                ks[i].vx = v[0] * ks[i].vx;
                ks[i].vz = v[2] * ks[i].vz;
            } else {
                ks[i].vz = v[0] * ks[i].vz;
                ks[i].vx = v[2] * ks[i].vx;
            }
            ks[i].dx = -(ks[i].vx / defs[idx].frames);
            ks[i].dz = -(ks[i].vz / defs[idx].frames);
            step = gFrameStep;
            ks[i].dx /= step;
            ks[i].dz /= step;
            break;
        case KNOCK_EASE_BACK:
            if (ks[i].vx != 0) {
                ks[i].vx += ks[i].dx;
                if (ks[i].dx > 0) {
                    if (ks[i].vx > 0) {
                        ks[i].vx = 0;
                    }
                } else if (ks[i].dx < 0) {
                    if (ks[i].vx < 0) {
                        ks[i].vx = 0;
                    }
                }
            }
            if (ks[i].vz != 0) {
                ks[i].vz += ks[i].dz;
                if (ks[i].dz > 0) {
                    if (ks[i].vz > 0) {
                        ks[i].vz = 0;
                    }
                } else if (ks[i].dz < 0) {
                    if (ks[i].vz < 0) {
                        ks[i].vz = 0;
                    }
                }
            }
            if (ks[i].vx == 0 && ks[i].vz == 0) {
                ks[i].state = KNOCK_OFF;
                return;
            }
            break;
        case KNOCK_OFF:
            continue;
        }
        Model_SetPartRotation(t, ks[i].arg /* the body part */, &ks[i]);
    }
}
#pragma pop
