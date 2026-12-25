/* BOTH GAMES | game > enemies > gamma hunter > grab_attack_steps.c */
/* Gamma hunter (type 23): its two grab attacks (action 2, steps 3 and 5).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "enemy_update.h"
#include "regis_licker.h"
#include "enums/act_gamma_hunter.h"
#include "grab_attack_steps_decls.h"

#ifdef VERSION_F2
/* File 2 takes the target with its own routine. */
s32 Enemy_TakeCachedTarget(Thing *t);
#define Enemy_TakeTouchedAsTarget Enemy_TakeCachedTarget
#endif

/* Action 2, step 3: reaches for its target with one attack motion and its sound; when the motion ends it goes back
   to idling, and when the target answers the grab it takes the target and goes to action 2, step 4. File 2 also
   sets enemy flag 0x2000 when it takes the target.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_GrabAttackStep(Thing *o) {
    if (o->target != NULL) {
        o->noFloor = 1; /* it is not put on the floor */
        switch (o->act[2]) {
        case 0:
            o->act[2]++; /* on to the next piece */
            o->parts[33] &= 0xFE;
            GammaHunter_PlayMotion(o, 0x13, 0.0f);
            o->grabAnswer = 0;
            Sound_StartFromBank(o, 0x68, 1);
            break;
        case 1:
            if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
                GammaHunter_StartAction(o, 1, 3);
            } else if (o->grabAnswer == 1) {
                if (Enemy_TakeTouchedAsTarget(o)) {
#ifdef VERSION_F2
                    o->enemyFlags |= 0x2000;
#endif
                    GammaHunter_StartAction(o, 2, 4);
                }
            }
            break;
        }
        if (o->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
            o->timer0 = 0x168 / gFrameStep;
        }
    }
}

#ifdef VERSION_F2
/* Runs the 5-step standing grab-and-swallow sequence in motions 0x14..0x17.
   File 2 also sets status bit 0x2000.
   Games: File 2 only.
   Versions: Japanese. */
// src: BEHAVIOUR (action 2, step 4 standing swallow)
void GammaHunter_GrabSwallowFront(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
#ifdef VERSION_F2
    t->enemyFlags |= 0x2000; /* File 2 also sets status bit 0x2000 */
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x14, 0.0f);
        Actor_SetTrackRestartMarks((Enemy *)t); /* mark every animation layer to start over */
        ofs = D_006D6330;
        flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = target->pos[0] + ofs.x;
        t->pos[2] = target->pos[2] + ofs.z;
        t->timer1 = 4;
        break;
    case 1:
        if (t->grabAnswer == 6) {
            t->act[2] = 4;
            GammaHunter_PlayMotion(t, 0x17, 10.0f);
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            GammaHunter_PlayMotion(t, 0x16, 0.0f);
        } else if (Actor_AdvanceMotionTracks((Enemy *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            target->grabAnswer = 99;
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x15, 0.0f);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((Enemy *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((Enemy *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 1);
        }
        break;
    }
    if (t->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
        t->timer0 = 360 / gFrameStep;
    }
}
#endif

/* Action 2, step 5: the same grab as step 3 with another motion and sound; when the target answers it takes the
   target and goes to action 2, step 6. File 2 also sets enemy
   flag 0x2000 when it takes the target.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_GrabAttackOtherStep(Thing *o) {
    if (o->target != NULL) {
        o->noFloor = 1; /* it is not put on the floor */
        switch (o->act[2]) {
        case 0:
            o->act[2]++; /* on to the next piece */
            o->parts[33] &= 0xFE;
            GammaHunter_PlayMotion(o, 0x18, 0.0f);
            o->grabAnswer = 0;
            Sound_StartFromBank(o, 0x69, 1);
            break;
        case 1:
            if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
                GammaHunter_StartAction(o, 1, 3);
            } else if (o->grabAnswer == 1) {
                if (Enemy_TakeTouchedAsTarget(o)) {
#ifdef VERSION_F2
                    o->enemyFlags |= 0x2000;
#endif
                    GammaHunter_StartAction(o, 2, 6);
                }
            }
            break;
        }
        if (o->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
            o->timer0 = 0xB4 / gFrameStep;
        }
    }
}

#ifdef VERSION_F2
/* Runs the 5-step leaping grab-and-swallow sequence in motions 0x19..0x1C.
   File 2 also sets status bit 0x2000.
   Games: File 2 only.
   Versions: Japanese. */
// src: BEHAVIOUR (action 2, step 6 leaping swallow)
void GammaHunter_GrabSwallowJump(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    t->noFloor = 1; /* it is not put on the floor */
#ifdef VERSION_F2
    t->enemyFlags |= 0x2000; /* File 2 also sets status bit 0x2000 */
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x19, 0.0f);
        Actor_SetTrackRestartMarks((Enemy *)t); /* mark every animation layer to start over */
        ofs = D_006D6340;
        flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = target->pos[0] + ofs.x;
        t->pos[2] = target->pos[2] + ofs.z;
        t->timer1 = 4;
        break;
    case 1:
        if (t->grabAnswer == 6) {
            t->act[2] = 4;
            GammaHunter_PlayMotion(t, 0x1C, 10.0f);
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            GammaHunter_PlayMotion(t, 0x1B, 0.0f);
        } else if (Actor_AdvanceMotionTracks((Enemy *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2] = 2;
            target->grabAnswer = 99;
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x1A, 0.0f);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((Enemy *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((Enemy *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 7);
        }
        break;
    }
    if (t->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
        t->timer0 = 180 / gFrameStep;
    }
}
#endif
