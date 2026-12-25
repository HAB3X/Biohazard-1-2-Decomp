/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter_resume_and_turn.c */
/* Gamma hunter (type 23), both games: restarting the motion it should be playing and the side-step turn.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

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

/* Starts again the motion the gamma hunter should be playing for its action and step, and marks every animation layer
   to start over: in action 4 a lying motion (0x2C, 0x2F or 0x32 by step; 0x32 in water, 0x2C on land for the others),
   otherwise its idle (3 in water, 0 on land).
   Called by GammaHunter_Init when the hunter is set up as you enter its room; you see it already standing or lying.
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
/* Keeps the gamma hunter's height and its water state up to date: finds the floor under it and the water's surface
   above it, and when it stands in water it floats with its body 135 game units under the surface, casts no shadow and
   counts as in water.
   It also sets the size of its body for hits and collision (its collision sphere: the ball the game tests hits against)
   from D_0023AB70, one size on land and one in water.
   Runs every frame from the hunter's update, except in its start-up action and while an attack is past its first piece;
   you see it bob at the surface when it swims.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_UpdateWaterFloor(Thing *t) {
    GammaHunterView *gh = (GammaHunterView *)t;
    Vec3 probe;
    u8 waterKind;

    if (t->act[0] != 0 && (t->act[0] != GAMMA_HUNTER_ACT_ATTACK || t->act[2] == 0)) {
        /* The floor under it, and the water's surface (looked for from 500 game units up; 0x81 is water). */
        t->floorY = Coll_GetFloorHeight(t->pos, &t->floorKind, 0xFF);
        probe = *(Vec3 *)t->pos;
        probe.y += 500.0f;
        t->waterY = Coll_GetFloorHeight(&probe.x, &waterKind, 0x81);
        /* Water above a floor of kind 3 (a pool's bed): it swims. */
        if (waterKind == 0x81 && t->floorKind == 3) {
            t->noFloor = 1; /* it is not put on the floor */
            t->inWater = 1;
            if (t->act[0] == GAMMA_HUNTER_ACT_MOVE && t->act[1] == 6) { /* File 2 has no swim step 7 */
                return;
            }
            /* Being thrown back (action 3, step 3) moves it itself. */
            if (t->act[0] == GAMMA_HUNTER_ACT_HURT && t->act[1] == 3) {
                return;
            }
            /* Floats 135 game units below the surface, with no shadow; pickup 0x81 marks it as in water. */
            t->pos[1] = t->waterY - 135.0f;
            t->castsShadow = 0;
            t->pickup = 0x81;
        /* A pool bed with no water, or no floor at all: it keeps the height it saved. */
        } else if ((waterKind != 0x81 && t->floorKind == 3) || t->floorKind == FLOOR_KIND_NONE) {
            t->noFloor = 1; /* it is not put on the floor */
            t->pos[1] = gh->savedFloorY;
        } else {
            t->inWater = 0;
            t->castsShadow = 1;
            t->pickup = 0;
        }
        /* Its body size for hits and collision: one for land, one for water (D_0023AB70). */
        t->postureQuat = *(ThingVec4 *)D_0023AB70[t->inWater];
        *(ThingVec4 *)t->sphere = t->postureQuat;
        *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
    }
}
#endif

/* Action 1, step 5: the gamma hunter turns toward a close target that is well to its side, with a side-step motion (9 /
   0xA in water, 7 / 8 on land, by the side the target is on), until its wait ends or the target is nearly ahead (within
   0x800 either side, about 11 degrees; 0x10000 is a full turn). Then it carries on with the step
   GammaHunter_ChooseAction picked for it (kept in act[3]).
   It turns at most 0xB6 a 60th of a second in water (about 1 degree), 0xA3 on land.
   Runs every frame it is in action 1, step 5; you see it swing round to face you.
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

/* Action 1, steps 6 and 7 (File 2 has only step 6): the gamma hunter leaps into or out of the water.
   It crouches (motion 0xB), springs (motion 0xC) and, once the spring has played to its end frame, falls faster each
   frame (by gFrameStep, 2 game units a frame each frame in play) until it lands on its floor, or 135 game units under
   the water's surface when it swims (landing motion 0xE in water, 0xD on land). On land, when water lies ahead of where
   it landed (100 game units up, 78 ahead: D_006D6300) below its floor, it lands in piece 5, which holds it in place
   instead of letting its animation carry it on. Then it chooses its next action.
   How high it leaps: unkC37 picks a row of D_006D6360, the stretch of its animation's up and forward move
   (GammaHunter_ApplyRootMotion): rows 0 and 1 on land, 2 and 3 in water (1.8 or 1.55 times higher), 4 and 5 in one room
   (2.5 times higher). That room is scenario 0x29 (Decisions, Decisions) room 8 in File 1 and scenario 0x1B (Elimination
   3) room 0xB in File 2; there its crouch also plays at 0.8 speed, slower than normal.
   While it is in the air its collision mask is 0x848 (0x48 in File 2; the surfaces it ignores, not known yet), cleared
   at the spring's end frame.
   Runs every frame it is in action 1, step 6 or 7, started by GammaHunter_CheckWaterEdge; you see it jump into or out
   of the water.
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
        /* The speed its crouch plays at (1, or 0.8 in that room), and the row of its leap stretch. */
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
        /* Its collision mask while in the air. */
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
        /* Its pull down: 2 game units a frame faster each frame in play. */
        t->accel[1] = gFrameStep;
        v->fallSpeed = 0.0f;
        break;
    case 3:
        Actor_AdvanceMotionTracks((Character *)t, t->unkC40); /* move the animation on by one frame */
        if (t->layers[0].frame == v->endFrame) {
            t->collMask2 = 0;
        }
        /* Past the spring's end frame: fall until it reaches its floor (or 135 under the water's surface). */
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
                /* On land: water ahead of it lower than its floor lands it in piece 5. */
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
        /* Piece 5: its animation does not carry it forward. */
        t->rootMove[2] = 0.0f;
        t->rootMove[0] = 0.0f;
        break;
    }
}
