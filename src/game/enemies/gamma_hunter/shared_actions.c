/* BOTH GAMES | game > enemies > gamma hunter > shared_actions.c */
/* Shared idle, target chase, and knockdown recovery actions for the gamma hunter (type 23).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "gamma_hunter.h"
#include "gamma_hunter_actions.h"
#include "enums/act_gamma_hunter.h"

/* Cycles between the gamma hunter's base idle motion and the alternate motion pair in D_006D62F0 until its loop count
   runs out or it picks a target.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_IdleCycle(Thing *t) {
    GammaMotionPair pair;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, 3, 0.0f);
        } else {
            GammaHunter_PlayMotion(t, 0, 0.0f);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                GammaHunter_StartMoving(t);
            } else {
                t->act[2]++; /* on to the next piece */
            }
        } else if (Enemy_PickTarget(t, 0xFA)) {
            GammaHunter_ChooseAction(t);
        }
        break;
    case 2:
        t->act[2] = 1;
        pair = D_006D62F0;
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, pair.m[1][t->act[3]],
                                                                                           0.0f);
        } else {
            GammaHunter_PlayMotion(t, pair.m[0][t->act[3]],
                                                                                           0.0f);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    }
}

/* Pursues the gamma hunter's target along route nodes in motion 6 (or 5 in water) until its timer expires, it closes
   within 120 game units, or its water flag changes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_ChaseTarget(Thing *t) {
    if (t->timer2 < 0x7FFF) {
        t->timer2++;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, 5, 0.0f);
        } else {
            GammaHunter_PlayMotion(t, 6, 0.0f);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 4) {
                Enemy_UpdateChaseGoal(t, 0);
            } else {
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            GammaHunter_ChooseAction(t);
        } else if (t->targetDist < 120.0f) {
            GammaHunter_ChooseAction(t);
        } else if ((t->motion == 6 && t->inWater != 0) || (t->motion == 5 && t->inWater == 0)) {
            t->act[2] = 0;
        } else if (gNavNodeCount > 0) {
            t->rot[1] += S16_ClampAbs(Geom_HeadingTo(t->pos, t->goalPos) - t->rot[1], t->turnSpeed2);
            Enemy_UpdateChaseGoal(t, 1);
            GammaHunter_CheckWaterEdge(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][1]);
        break;
    }
}

/* Chooses the knockdown motion by hit side and whether the hunter is in water. Past frame 30 it aligns
   the hunter to the floor. When the motion ends, it enters the down or dead step of action 4.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_FinishFall(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->inWater != 0) {
            if (t->hitWhere == 0) {
                GammaHunter_PlayMotion(t, 0x27, 0.0f);
            } else {
                GammaHunter_PlayMotion(t, 0x28, 0.0f);
            }
        } else {
            if (t->hitWhere == 0) {
                GammaHunter_PlayMotion(t, 0x25, 0.0f);
            } else {
                GammaHunter_PlayMotion(t, 0x26, 0.0f);
            }
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                if (t->inWater != 0) {
                    GammaHunter_StartAction(t, 4, 6);
                } else if (t->hitWhere == 0) {
                    GammaHunter_StartAction(t, 4, 0);
                } else {
                    GammaHunter_StartAction(t, 4, 3);
                }
            } else {
                if (t->inWater != 0) {
                    GammaHunter_StartAction(t, 4, 8);
                } else if (t->hitWhere == 0) {
                    GammaHunter_StartAction(t, 4, 2);
                } else {
                    GammaHunter_StartAction(t, 4, 5);
                }
            }
        } else if (t->motionTracks[0].frame > 30.0f) {
            GammaHunter_AlignToFloor(t, 1);
        }
        break;
    }
}

/* Glides the gamma hunter over 20 frames to slideEnd/slideHeading while matching land or water motion.
   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (action 0, network glide)
void GammaHunter_GlideToSavedSpot(Thing *t) {
    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->slideTime = 20;
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, 5, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else if (t->slideRun != 0) {
            GammaHunter_PlayMotion(t, 6, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            GammaHunter_PlayMotion(t, 4, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if ((t->motion == 4 || t->motion == 6) && t->inWater != 0) {
            GammaHunter_PlayMotion(t, 5, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else if (t->motion == 5 && t->inWater == 0) {
            if (t->slideRun != 0) {
                GammaHunter_PlayMotion(t, 6, 0.0f);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else {
                GammaHunter_PlayMotion(t, 4, 0.0f);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            }
        }
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            t->timer0 = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}

/* Written this way so it rebuilds the original exactly; the game plays the same. match: inline return keeps py/pz
   temporaries ordered identically to the retail register allocation. Both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline f32 Gamma_F32Val(f32 v) {
    return v;
}

/* Scales and rotates rootMove into vel for the active action/step and advances pos.
   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (root-motion step)
void GammaHunter_ApplyRootMotion(Thing *t) {
    f32 py;
    f32 pz;
    GammaScaleTable scaleTbl = D_006D6360;
    f32 rotMat[16];
    f32 scaleMat[16];

    flmatInit(rotMat);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rotMat);
    if (t->act[0] == GAMMA_HUNTER_ACT_MOVE && t->act[1] == 6) {
        flmatMakeScale(scaleMat, 1.0f, scaleTbl.s[t->unkC37][0], scaleTbl.s[t->unkC37][1]);
        flmatMul33_2(rotMat, scaleMat);
#ifndef VERSION_F2 /* File 2 does not stretch step 7 */
    } else if (t->act[0] == GAMMA_HUNTER_ACT_MOVE && t->act[1] == 7) {
        flmatMakeScale(scaleMat, 1.0f, 2.5f, 1.0f);
        flmatMul33_2(rotMat, scaleMat);
#endif
    } else if (t->act[0] == GAMMA_HUNTER_ACT_ATTACK && t->act[1] == 0) {
        flmatMakeScale(scaleMat, 1.0f, t->unkC40, 1.0f);
        flmatMul33_2(rotMat, scaleMat);
    } else if (!(t->moveFlags & 8)) {
        flmatMakeScale(scaleMat, t->scale[0], t->scale[1], t->scale[2]);
        flmatMul33_2(rotMat, scaleMat);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(t->vel, t->rootMove, rotMat);
    t->vel[0] *= t->moveScale;
    t->vel[1] *= t->moveScale;
    t->vel[2] *= t->moveScale;
    t->pos[0] += t->vel[0];
    py = Gamma_F32Val(t->pos[1]);
    t->pos[1] = py + t->vel[1];
    pz = Gamma_F32Val(t->pos[2]);
    t->pos[2] = pz + t->vel[2];
}
