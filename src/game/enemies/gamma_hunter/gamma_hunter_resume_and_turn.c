/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter_resume_and_turn.c */
/* Gamma hunter (type 23), both games: restarting the motion it should be playing and the side-step turn.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "enemy_ai.h"
#include "alpha_hunter_actions.h"
#include "tentacle_tip.h"
#include "gamma_hunter_resume_and_turn_decls.h"
#include "enums/act_gamma_hunter.h"
#include "enums/floor_kind.h"


/* File 2's names for the same functions and data. */
#ifdef VERSION_F2
#define Enemy_StartMotion Enemy_StartMotionF2
#endif
void Enemy_StartMotion(DrawObjFull *o, s16 motion, f32 start,
                                                                              f32 blend);
void GammaHunter_PlayMotion(DrawObjFull *o, s32 motion,
                                                                                    f32 start);
void GammaHunter_StartAction(DrawObjFull *o, s32 a, s32 b);

/* Starts again the motion the gamma hunter should be playing for its action and step (a lying-down motion in action
   4, otherwise an idle one, the water one in water) and switches its motion tracks on.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_RestartMotion(DrawObjFull *o) {
    if (o->act[0] == 4) {
        switch (o->act[1]) {
        case 0:
            Enemy_StartMotion(o, 0x2C, 0.0f, 0.0f);
            break;
        case 3:
            Enemy_StartMotion(o, 0x2F, 0.0f, 0.0f);
            break;
        case 6:
            Enemy_StartMotion(o, 0x32, 0.0f, 0.0f);
            break;
        default:
            if (o->inWater != 0) {
                Enemy_StartMotion(o, 0x32, 0.0f, 0.0f);
            } else {
                Enemy_StartMotion(o, 0x2C, 0.0f, 0.0f);
            }
            break;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    if (o->inWater != 0) {
        Enemy_StartMotion(o, 3, 0.0f, 0.0f);
    } else {
        Enemy_StartMotion(o, 0, 0.0f, 0.0f);
    }
    Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
}

#ifdef VERSION_F2
/* Probes floor and water surfaces below the hunter and updates its water posture and collision sphere.
   Name: from a community label, not checked against the game.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_UpdateWaterFloor(Thing *t) {
    GammaHunterView *gh = (GammaHunterView *)t;
    Vec3 probe;
    u8 waterKind;

    if (t->act[0] != 0 && (t->act[0] != GAMMA_HUNTER_ACT_ATTACK || t->act[2] == 0)) {
        t->floorY = Coll_GetFloorHeight(t->pos, &t->floorKind, 0xFF);
        probe = *(Vec3 *)t->pos;
        probe.y += 500.0f;
        t->waterY = Coll_GetFloorHeight(&probe.x, &waterKind, 0x81);
        if (waterKind == 0x81 && t->floorKind == 3) {
            t->noFloor = 1; /* it is not put on the floor */
            t->inWater = 1;
            if (t->act[0] == GAMMA_HUNTER_ACT_MOVE && t->act[1] == 6) { /* File 2 has no swim step 7 */
                return;
            }
            if (t->act[0] == GAMMA_HUNTER_ACT_HURT && t->act[1] == 3) {
                return;
            }
            t->pos[1] = t->waterY - 135.0f;
            t->castsShadow = 0;
            t->pickup = 0x81;
        } else if ((waterKind != 0x81 && t->floorKind == 3) || t->floorKind == FLOOR_KIND_NONE) {
            t->noFloor = 1; /* it is not put on the floor */
            t->pos[1] = gh->savedFloorY;
        } else {
            t->inWater = 0;
            t->castsShadow = 1;
            t->pickup = 0;
        }
        t->postureQuat = *(ThingVec4 *)D_0023AB70[t->inWater];
        *(ThingVec4 *)t->sphere = t->postureQuat;
        *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
    }
}
#endif

/* Action 1, step 5: turns toward its target with a side-step motion (which one depends on water and on the side the
   target is on) until its wait ends or the target is nearly ahead, then returns to the step saved in act[3].
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_SideStepTurnStep(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        if (o->inWater != 0) {
            if (((Thing *)o)->targetAngle < 0) {
                GammaHunter_PlayMotion(o, 9, 0.0f);
            } else {
                GammaHunter_PlayMotion(o, 0xA, 0.0f);
            }
            ((Thing *)o)->turnStep = gFrameStep * 0xB6;
        } else {
            if (((Thing *)o)->targetAngle < 0) {
                GammaHunter_PlayMotion(o, 7, 0.0f);
            } else {
                GammaHunter_PlayMotion(o, 8, 0.0f);
            }
            ((Thing *)o)->turnStep = gFrameStep * 0xA3;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        if (--o->timer1 < 0 || (((Thing *)o)->targetAngle < 0x800 && ((Thing *)o)->targetAngle > -0x800)) {
            GammaHunter_StartAction(o, 1, o->act[3]);
        } else {
            o->rot[1] += S16_ClampAbs(((Thing *)o)->targetAngle, ((Thing *)o)->turnStep);
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, steps 6 and 7 (File 2: one of them): leaps. It crouches (motion 0xB, faster in scenario 0x29 room 8; File
   2: scenario 0x1B room 0xB),
   springs (motion 0xC) and falls ever faster once the motion has played, landing on its floor, or 135 below the
   water's surface when it swims (motion 0xE; 0xD on land). On land it goes to step 5 when water lies ahead of where
   it landed, deeper than its floor. Then it picks its next action.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_LeapStep(Thing *t) {
    GammaJumpView *v = (GammaJumpView *)t;
    f32 floor;
    u8 kind;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->unkC40 = 1.0f;
        GammaHunter_PlayMotion((Character *)t, 0xB, 0.0f);
        if (t->inWater) {
            if (gOptionsScenario[0] == VER(0x29, 0x1B) && gOptionsRoom[0] == VER(8, 0xB)) {
                t->unkC37 = t->act[3] + 4;
                t->unkC40 = kPointEight;
            } else {
                t->unkC37 = t->act[3] + 2;
            }
        } else {
            t->unkC37 = t->act[3];
        }
        t->collMask2 = VER(0x848, 0x48);
        t->timer2 = 0;
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks((Character *)t, t->unkC40) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion((Character *)t, 0xC, 0.0f);
        Actor_SetTrackRestartMarks((Character *)t); /* mark every animation layer to start over */
        t->accel[1] = gFrameStep;
        v->fallSpeed = 0.0f;
        break;
    case 3:
        Actor_AdvanceMotionTracks((Character *)t, t->unkC40); /* move the animation on by one frame */
        if (t->layers[0].frame == v->endFrame) {
            t->collMask2 = 0;
        }
        if (!(t->layers[0].frame <= v->endFrame)) {
            kind = t->floorKind;
            floor = t->floorY;
            if (t->inWater) {
                f32 w = t->waterY - 135.0f;

                if (kind == 0xFF) {
                    floor = w;
                } else {
                    floor = floor < w ? w : floor;
                }
            }
            v->fallSpeed -= t->accel[1];
            t->pos[1] += v->fallSpeed;
            if (!(floor < t->pos[1] + t->rootMove[1])) {
                t->act[2] = 4;
                t->pos[1] = floor;
                if (t->inWater) {
                    GammaHunter_PlayMotion((Character *)t, 0xE, 0.0f);
                } else {
                    GammaHunter_PlayMotion((Character *)t, 0xD, 0.0f);
                }
                if (!t->inWater) {
                    Vec3 p = D_006D6300;
                    f32 h;

                    flvecRotY(&p, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
                    Vec3_Add(&p.x, &p.x, t->pos);
                    h = Coll_GetFloorHeight(&p.x, &kind, 0x81);
                    if (kind == 0x81 && !(floor <= h)) {
                        t->act[2] = 5;
                    }
                }
            }
        } else if (!t->inWater && t->pos[1] < t->floorY) {
            t->noFloor = 0;
        }
        break;
    case 4:
        if (!t->inWater) {
            t->noFloor = 0;
        }
        if ((s8)Actor_AdvanceMotionTracks((Character *)t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    case 5:
        if (!t->inWater) {
            t->noFloor = 0;
        }
        if ((s8)Actor_AdvanceMotionTracks((Character *)t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        t->rootMove[2] = 0.0f;
        t->rootMove[0] = 0.0f;
        break;
    }
}
