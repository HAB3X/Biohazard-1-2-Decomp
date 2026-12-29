// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > zombie_fall_on_back_or_front_f2.c */
/* File 2's zombie: falling over. */

#include "common.h"
#include "zombie_fall_on_back_or_front_f2.h"

/* After the fall it lies on that side, or, when it is dead and will come back elsewhere, starts to fade out (step 10 or
   11).
   File 2 only. */
static inline void Zombie_LieAfterFall(Thing *t) {
    if (t->posture == 2) {
        if (Zombie_IsDeadToRespawnB(t)) {
            Enemy_EnterAction(t, 4, 10);
        } else {
            Enemy_EnterAction(t, 4, 0);
        }
    } else {
        if (Zombie_IsDeadToRespawnB(t)) {
            Enemy_EnterAction(t, 4, 11);
        } else {
            Enemy_EnterAction(t, 4, 2);
        }
    }
}

/* Falls on its back or its front (motions 0xD and 0xE) with dust at three frames of the fall, then goes to the
   step of action 4 in which it lies, or fades out to come back.
   Runs as entry 4 of the table that Zombie_MarkSetAndRunStep reads. */
void Zombie_FallBySide(Thing *t) {
    FallFrames at;
    u16 i;
    u16 row;
    f32 before;

    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
        t->noHitTimer = 0xFF;
    }
    gEnemySets[t->set].dead &= ~8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->posture == 2) {
            Zombie_SetMotionBlend(t, 0xD, 0);
        } else {
            Zombie_SetMotionBlend(t, 0xE, 0);
        }
        break;
    case 1:
        before = t->layers[0].frame;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Zombie_LieAfterFall(t);
        } else {
            at = D_00726C00.f;
            row = (t->posture != 2) * 3;
            for (i = 0; i < 3; i++) {
                if (!(((f32 *)&at)[i + row] <= before) && ((f32 *)&at)[i + row] <= t->layers[0].frame) {
                    Effect_Spawn41AtBone((Actor *)t, 0xB, 5.0f);
                }
            }
            if (((ActorAltF2 *)t)->unkD5D != 0 && !(t->layers[0].frame <= 50.0f)) {
                Zombie_TiltBodyToFloor((ActorF2 *)t, (s8)(t->act[3] & 1), 0);
            }
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Zombie_LieAfterFall(t);
        }
        break;
    }
}
