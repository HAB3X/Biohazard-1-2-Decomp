/* BOTH GAMES | game > enemies > gamma hunter > shared_actions.c */
/* Shared idle, target chase, and knockdown recovery actions for the gamma hunter (type 23).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "gamma_hunter.h"
#include "gamma_hunter_actions.h"
#include "enums/act_gamma_hunter.h"

/* Action 1, step 0: the gamma hunter waits in place. It plays its idle motion (0 on land, 3 in water); each time the
   motion loops it uses up one of its loops (1 or 2, set by GammaHunter_SetStepTimers) and plays one extra idle from
   D_006D62F0 (motion 1 or 2 on land, by the variant in act[3]; 3 in water), then moves about once the loops are used
   up. A target with an interest of at least 250 (0xFA, out of 8191) makes it choose an action.
   Runs every frame it is in action 1, step 0; you see it stand and look about.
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

/* Action 1, step 4: the gamma hunter chases its target, running (motion 6) or swimming (motion 5), until its wait ends
   or it is within 120 game units of the target (then it chooses an action), or it steps into or out of the water (it
   starts the step again with the right motion).
   In a room with a route it follows route points toward the target (a fresh route when it has just come from another
   step, 0; carrying on, 1) and checks for the water's edge; otherwise it turns straight at the target. It turns at most
   turnSpeed2 a frame (its turn speed on a route, in the game's angle units: 0x10000 a full turn). timer2 counts the
   frames it has chased, up to 32767 (0x7FFF).
   Runs every frame it is in action 1, step 4; you see it come after you.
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

/* Action 3, step 2: the gamma hunter falls over after a big hit. Its fall motion depends on where it was hit (hitWhere
   0 in front, 1 behind) and on water: 0x25 / 0x26 on land, 0x27 / 0x28 in water. After animation frame 30 it tilts to
   the floor's slope. When the motion ends: alive, it lies down (action 4: step 0 hit in front, 3 behind, 6 in water);
   dead, it dies (step 2 in front, 5 behind, 8 in water).
   Runs every frame it is in action 3, step 2; you see it topple.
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

/* Action 1, step 8 (File 2: step 7): online, when another player's machine sends where this gamma hunter really is, it
   glides there over 20 frames (two thirds of a second), swimming, running or walking as fits, then takes on the action,
   step and timers it was sent. Walls do not stop it and nothing can hit it while it glides (moveFlags 5).
   Runs every frame it is in that step; you see it slide smoothly to where the other machine has it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (action 0, network glide)
void GammaHunter_GlideToSavedSpot(Thing *t) {
    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* The move and turn it was sent, split into 20 equal frame steps. */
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
        /* Swims when it comes into water, walks or runs when it comes out. */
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
        /* Arrived: exactly at the sent place and heading, with the sent action and timers. */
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

/* Hands back the number it is given; it does nothing in the game. Code note: GammaHunter_ApplyRootMotion calls it so
   its steps come in the original's order and it rebuilds exactly.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline f32 Gamma_F32Val(f32 v) {
    return v;
}

/* Moves the gamma hunter as far as its animation moves it this frame (root motion: the move built into each animation),
   turned to its heading and tilt, and stretched by what it is doing: the leap (action 1, step 6) by its row of
   D_006D6360 (see GammaHunter_LeapStep); File 1's leap step 7, 2.5 times upward; the leap attack (action 2, step 0)
   upward by its reach (leapStretch); anything else by its size, unless moveFlags 8 is on this frame (cleared here). The
   move is then multiplied by moveScale (its speed factor) and added to its place.
   Called by GammaHunter_Update every frame; you see its feet stay on the ground as it walks and its leaps reach as far
   as they should.
   Name: worked out from what it does (first given by a fan's label list).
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
        flmatMakeScale(scaleMat, 1.0f, t->leapStretch, 1.0f);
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
