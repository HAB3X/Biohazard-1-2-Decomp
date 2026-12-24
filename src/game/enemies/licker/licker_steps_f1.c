/* FILE 1 ONLY | game > enemies > licker > licker_steps_f1.c */
/* Licker (type 0), File 1: the steps of walking a route, resting, pouncing, holding its target, being knocked off a
   surface,
   coming back from hiding and dropping in, then how it picks a response to its target and builds its pose each frame.
   Which function runs each step is listed in licker.c. */

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "actor_step.h"
#include "gamma_hunter_f1.h"
#include "actor_motion_step.h"
#include "game_enemies_licker_decls.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "gamma_hunter.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_licker.h"
#include "enums/scenario.h"
#include "game_enemies_licker_types.h"

/* The licker's own fields, which thing.h does not have yet. */

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

/* A scene relocation record: where an enemy comes back. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;

/* The bones of a model that object.h and model.h do not name yet. */

extern f32 D_00239E14;
extern u8 gFrameStep; /* frames per game frame */
extern SpeedRow gEnemySpeeds[];
extern EnemySet gEnemySets[];

void Quat_AlignToAxis(f32 *q, f32 *v, s8 mode);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
RelocRecord *Epp_LookUpRespawnPoint(u16 a, u16 b, u16 slot);
void Char_BounceHeadingOffWall(Actor *t, f32 *v);
void Licker_StartFall(Thing *t, f32 height, f32 speed);

void Quat_FromDirections(f32 *a, f32 *b, f32 *q);
void PointToPoint(f32 *out, f32 *a, f32 *b);
s32 get_first_room_owner(s32 room);
s16 Licker_GetFacingAngle(Thing *t);
s32 Licker_PickResponseAction(Thing *t);
void flQuatMul(f32 *a, f32 *b, f32 *out);
void Licker_SetMotion(Thing *t, s32 motion,
                                                                                     f32 start);
s16 S16_ClampAbs(s16 v, s16 limit);
void Licker_PickIdleStep(Thing *t);
void Task_CopyMatricesScaledByFrame();
void Licker_LeaveRestingPoseStep(Thing *t);
void Licker_ChangeAction(Thing *t, s32 act, s32 step);

/* Whether bit `bit` of a word is set (it only tests the bit). Written this way so it rebuilds the original exactly;
   the game plays the same. match: passing the table word through a parameter keeps the compiler's operand order of
   the bit test. File 1 only.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 IsBitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original reads each
   goal's depth through its own symbol, D_006DB674[i].z. */
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);

void Licker_SnapToSurface(Thing *t);
void Licker_RestoreStepMotion(Thing *t, s8 kind);

/* Action 1, step 15 (File 2: step 12). Moves to another surface: plays the transition motion (14 or 15 after motion
   10 or 11, else 8; 16, 17 or 9 from step 1), then goes back to the step it came from, held to the new surface (step 4
   snaps to it; step 5 swaps floor and wall; step 6 swaps wall and ceiling). It cannot be hit meanwhile.
   File 1 only. */
void Licker_ChangeSurfaceStep(Thing *t) {
    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        if (t->motion == 10) {
            Licker_SetMotion(t, 0xE, 0.0f);
        } else if (t->motion == 11) {
            Licker_SetMotion(t, 0xF, 0.0f);
        } else {
            Licker_SetMotion(t, 8, 0.0f);
        }
        break;
    case 1:
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        if (t->motion == 10) {
            Licker_SetMotion(t, 0x10, 0.0f);
        } else if (t->motion == 11) {
            Licker_SetMotion(t, 0x11, 0.0f);
        } else {
            Licker_SetMotion(t, 9, 0.0f);
        }
        break;
    case 2:
        t->act[2] = 5;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        ((Licker *)t)->unkD30 = t->motion;
        if (t->motion == 10) {
            Licker_SetMotion(t, 0xE, 0.0f);
        } else if (t->motion == 11) {
            Licker_SetMotion(t, 0xF, 0.0f);
        } else {
            Licker_SetMotion(t, 8, 0.0f);
        }
        break;
    case 3:
        t->act[2] = 6;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        if (t->motion == 10) {
            Licker_SetMotion(t, 0xE, 0.0f);
        } else if (t->motion == 11) {
            Licker_SetMotion(t, 0xF, 0.0f);
        } else {
            Licker_SetMotion(t, 8, 0.0f);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            Licker_RestoreStepMotion(t, t->act[1]);
            Quat_AlignToAxis(((Licker *)t)->tilt, ((Licker *)t)->normal,
                                                                          (s8)t->posture);
            Licker_SnapToSurface(t);
            t->tellOthers = 7;
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 0;
            } else {
                t->posture = 1;
            }
            Licker_RestoreStepMotion(t, t->act[1]);
            Quat_AlignToAxis(((Licker *)t)->tilt, ((Licker *)t)->normal,
                                                                          (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            Licker_RestoreStepMotion(t, t->act[1]);
            Quat_AlignToAxis(((Licker *)t)->tilt, ((Licker *)t)->normal,
                                                                          (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

/* Action 1, step 18. Walks its route (motion 7) toward the goal point numbered by act[3], turning toward each node
   and keeping to the goal point itself once the route runs out. Within 200 units (300 after 120 frames) it turns to
   face the goal and, once facing it, rests there (step 19). It picks an idle step when that event flag is down.
   File 1 only. */
void Licker_WalkToGoalStep(Thing *t) {
    f32 dist;
    f32 dx;
    f32 dz;
    s16 d;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 7, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->pickup = t->act[3];
        t->node = 0xFF;
        t->nextNode = Nav_NextPoint(t->goalPos, (f32 *)(D_006DBCB0 + (t->pickup - 0x85) * 12), t->pos);
        if (t->nextNode != 0xFF) {
            Enemy_SendChangedMessage(t, 0x38);
        }
        t->timer1 = 0;
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
        dx = D_006DB674[t->pickup].x - t->pos[0];
        dz = D_006DB67C[t->pickup][0] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if (dist < 200.0f || (dist < 300.0f && t->timer1 > 0x78)) {
            d = (s16)Geom_HeadingTo(t->pos, (f32 *)(D_006DBCB0 + (t->pickup - 0x85) * 12)) - t->rot[1];
            if (d < 0x800 && d > -0x800) {
                Licker_ChangeAction(t, 1, 0x13);
                t->act[3] = t->pickup;
            } else {
                t->rot[1] += S16_ClampAbs(d, t->turnSpeed2);
            }
            break;
        }
        if (t->nextNode != 0xFF && t->node != t->nextNode) {
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 50.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(t->goalPos, (f32 *)(D_006DBCB0 + (t->pickup - 0x85) * 12), t->pos);
                if (t->nextNode != 0xFF) {
                    Enemy_SendChangedMessage(t, 0x38);
                }
            }
        } else {
            *(Vec3 *)t->goalPos = D_006DB674[t->pickup];
            t->timer1++;
        }
        t->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(t->pos, t->goalPos) - t->rot[1], t->turnSpeed2);
        if (!IsBitSet(gWorldState.flagBanks[6][t->pickup >> 5], t->pickup & 0x1F)) {
            Licker_PickIdleStep(t);
        }
        break;
    case 10:
    case 11:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 19. Rests in its crouch (motion 4, or 5 on the ceiling) while the event flag it was given is up;
   when its wait is over it goes to step 20 one time in 2.
   File 1 only. */
void Licker_RestWhileFlagStep(Thing *t) {
    f32 start;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->prevAct[1] == 0x14) {
            start = 22.0f;
        } else {
            start = 0.0f;
        }
        switch (t->posture) {
        case 0:
        case 1:
            Licker_SetMotion(t, 4, start);
            break;
        case 2:
            Licker_SetMotion(t, 5, start);
            break;
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->pickup = t->act[3];
        return;
    case 1:
        if (--t->timer1 < 0) {
            if (gGame.playerNo == get_first_room_owner(t->room) && (random_number(1) & 1)) {
                Licker_ChangeAction(t, 1, 0x14);
                t->act[3] = t->pickup;
            } else {
                t->timer1 = 180 / gFrameStep;
            }
            if (!IsBitSet(gWorldState.flagBanks[6][t->pickup >> 5], t->pickup & 0x1F)) {
                Licker_PickIdleStep(t);
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        return;
    case 10:
        t->act[2] = 0;
        break;
    }
}

/* Written this way so it rebuilds the original exactly; the game plays the same. match: built as -O4,s; the lower
   level keeps the Mat44 address in another place */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* Action 2, step 3. Holds its target: plays motion 0x1D four times at most, stretched to the height between the
   two, until the target is free. Then it lets go with motion 0x1E and rests, or falls (action 3, step 4) when it
   has no health.
   File 1 only. */
void Licker_HoldTargetStep(Thing *t) {
    Licker *licker = (Licker *)t;
    DrawObjFull *target = t->target;
    Vec3 off = D_006DBCD8;
    void *task;
    f32 factor;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 0x1D, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 4;
        flvecRotY(&off.x, kTwoPi * (f32)(Licker_GetFacingAngle(t) & 0xFFFF) / 65536.0f);
        t->pos[0] = target->pos[0] + off.x;
        t->pos[2] = target->pos[2] + off.z;
        licker->unkD32 = 1;
        break;
    case 1:
        if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2]++; /* on to the next piece */
            Licker_SetMotion(t, 0x1E, 0.0f);
        } else if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                t->act[2]++; /* on to the next piece */
                target->unkB1C[2] = 0x63;
                Licker_SetMotion(t, 0x1E, 0.0f);
            }
        }
        if (t->layers[0].frame == 18.0f) {
            task = create_callback_task(t, Task_CopyMatricesScaledByFrame);
            if (task != NULL) {
                licker->unkD32 = 0;
                ((u8 *)task)[3] = 0x24;
            }
        }
        t->unkC40 =
            (((ModelBones *)t->model)->unk860->m[3][1] - ((ModelBones *)target->model)->unk870->m[3][1]) / 50.0f /
            t->scale[1];
        flmatScaleFactor33(((ModelBones *)t->model)->unk890 + 1, 1.0f, 1.0f, t->unkC40);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                Licker_ChangeAction(t, 1, 0xD);
                t->act[2] = 2;
            } else {
                Licker_ChangeAction(t, 3, 4);
            }
        }
        if (10.0f == t->layers[0].frame) {
            licker->unkD32 = 1;
        }
        factor = t->unkC40 - (t->unkC40 - 1.0f) / licker->unk1E8 * t->layers[0].frame;
        factor /= t->scale[2];
        flmatScaleFactor33(((ModelBones *)t->model)->unk890 + 1, 1.0f, 1.0f, factor);
        break;
    case 12:
        t->act[2] = 0;
        break;
    }
}
#pragma pop

/* Action 3, step 3. Is knocked off the wall or ceiling it holds on to: plays motion 0x24, is pushed away from the
   surface, falls and lands.
   File 1 only. */
#ifdef NON_MATCHING /* 192 instructions, not 191: the original loads 5.0 before it counts act[2] up */
void Licker_KnockedOffSurfaceStep(Thing *t) {
    Licker *licker = (Licker *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 0x24, 0.0f);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 8.0f)) {
            t->act[2]++; /* on to the next piece */
            *(s16 *)t->unkC = 16 / gFrameStep;
            Vec3_Scale(licker->fall, licker->normal, 5.0f * (f32)(u32)gFrameStep);
            licker->fall[1] = 0.0f;
            t->unkD0 = (f32)(u32)gFrameStep;
        }
        break;
    case 2:
        licker->fall[1] -= t->unkD0;
        Vec3_Add(t->pos, t->pos, licker->fall);
        if (--*(s16 *)t->unkC > 0) {
            licker->normal[1] -= D_00239CF0;
            flvecNormalize(licker->normal);
            Quat_AlignToAxis(licker->tilt, licker->normal, 1);
        } else if (*(s16 *)t->unkC == 0) {
            licker->fall[2] = 0;
            licker->fall[0] = 0;
            licker->normal[1] = -2.0f;
            flvecNormalize(licker->normal);
            Quat_AlignToAxis(licker->tilt, licker->normal, 1);
        }
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 1; /* it is not put on the floor */
            Licker_SetMotion(t, 0x25, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            t->unkC40 = t->pos[1] - (D_00239E80 + licker->floorY);
            if (t->unkC40 == 0.0f) {
                t->unkC40 = D_00239E14;
            }
            t->posture = 0;
            Char_BounceHeadingOffWall(&t->actor, licker->normal);
            Licker_StartFall(t, t->unkC40, -10.0f);
        }
        break;
    case 3:
        t->noFloor = 1; /* it is not put on the floor */
        licker->fall[1] -= t->unkD0;
        t->pos[1] += licker->fall[1];
        if (--t->timer1 < 0 || t->pos[1] <= D_00239E80 + licker->floorY) {
            Licker_ChangeAction(t, 4, 0);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}
#endif

/* Action 5, step 1. Stays hidden after it died, with its health back, until its set's timer has run out. Then it
   comes back: at the room's place for it (step 3) or 400 above the floor it died on (step 2).
   File 1 only. */
void Licker_ReturnFromHidingStep(Thing *t) {
    Licker *licker = (Licker *)t;
    RelocRecord *record;
    s8 step;

    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->color[3] = t->color[0] = t->color[1] = t->color[2] = 0xFF;
        t->hp = t->maxHp;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        Enemy_StartReactionTimer(t);
        break;
    case 1:
        if (gEnemySetTimer[t->set] == 0xFF) {
            record = Epp_LookUpRespawnPoint(
                t->room, licker->unkB99, t->params[9]);
            if (record != NULL) {
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
                Licker_ChangeAction(t, 5, 3);
            } else {
                t->pos[1] = 400.0f + licker->floorY;
                Licker_ChangeAction(t, 5, 2);
            }
            step = t->act[1] + 1;
            t->unkC2B = step;
            gEnemySets[t->set].hiddenStep = step;
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    }
}

/* Action 5, step 2. Drops in from the ceiling, its motion stretched to the length of the fall, lands and goes to
   action 1.
   File 1 only. */
void Licker_DropInStep(Thing *t) {
    Licker *licker = (Licker *)t;
    f32 height;

    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->posture = 2;
        Licker_SetMotion(t, 0x13, 0.0f);
        height = t->pos[1] - licker->floorY;
        t->unkC40 = height;
        if (height == 0.0f) {
            t->unkC40 = D_00239E14;
        }
        Licker_StartFall(t, t->unkC40, 0.0f);
        t->timer1 *= gFrameStep;
        break;
    case 1:
        t->noFloor = 1; /* it is not put on the floor */
        licker->fall[1] -= t->unkD0;
        t->pos[1] += licker->fall[1];
        if (Actor_AdvanceMotionTracks(t, 20.0f / (f32)t->timer1) > 0) {
            t->act[2]++; /* on to the next piece */
            t->posture = 0;
            Char_BounceHeadingOffWall(&t->actor, licker->normal);
            t->pos[1] = licker->floorY;
            Licker_SetMotion(t, 0x14, 0.0f);
        }
        if (t->pos[1] < licker->floorY) {
            t->pos[1] = licker->floorY;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            Licker_ChangeAction(t, 1, 0);
        }
        break;
    }
}

/* Builds the licker's matrix from its rotation (and the tilt of the wall or ceiling it holds), moves it by its own
   movement and the outside push stored for this frame, and clears both. In one room of scenario 2 it keeps a
   ceiling licker below a set limit.
   File 1 only. */
void Licker_BuildMatrixAndMove(Thing *t) {
    Licker *licker = (Licker *)t;
    f32 move[3];
    f32 rot[16];
    f32 limit;
    f32 *mtx = t->mtx;

    flmatInit(mtx);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)mtx);
    if (t->posture != 0) {
        flQuatCnv(licker->tilt, rot);
        flmatMul33_2(mtx, rot);
    }
    flvecApplyMat33(move, licker->move, mtx);
    t->pos[0] += move[0] + licker->push[0];
    t->pos[1] += move[1] + licker->push[1];
    t->pos[2] += move[2] + licker->push[2];
    licker->move[2] = 0;
    licker->move[1] = 0;
    licker->move[0] = 0;
    licker->push[2] = 0.0f;
    licker->push[1] = 0.0f;
    licker->push[0] = 0.0f;
    if (gOptions.scenario == SCENARIO_HELLFIRE && gOptions.room == 0x1B && t->posture == 2) {
        limit = (f32)0x2D78;
        if (!(t->pos[2] <= limit)) {
            t->pos[2] = limit;
        }
    }
    mtx[12] = t->pos[0];
    mtx[13] = t->pos[1];
    mtx[14] = t->pos[2];
}

/* Goes back to the motion of the given step after the licker has changed to another surface.
   File 1 only. */
void Licker_RestoreStepMotion(Thing *t, s8 kind) {
    switch (kind) {
    case 1:
    case 5:
        Licker_SetMotion(t, 6, 0.0f);
        break;
    case 6:
    case 11:
    case 17:
        Licker_SetMotion(t, 7, 0.0f);
        break;
    case 7:
    case 9:
    case 12:
        if (t->motion == 14 || t->motion == 16) {
            Licker_SetMotion(t, 0xA, 0.0f);
        } else if (t->motion == 15 || t->motion == 17) {
            Licker_SetMotion(t, 0xB, 0.0f);
        }
        break;
    default:
        switch (t->posture) {
        case 0:
            Licker_SetMotion(t, 0, 0.0f);
            break;
        case 1:
            Licker_SetMotion(t, 0, 0.0f);
            break;
        case 2:
            Licker_SetMotion(t, 1, 0.0f);
            break;
        }
        break;
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Returns the heading from the licker to a point, as seen on the surface it holds on to.
   File 1 only. */
s16 Licker_GetHeadingToPoint(Thing *t, f32 *target) {
    Licker *licker = (Licker *)t;
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_006DBD80;
    Vec3 a = D_006DBD90;
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    switch (t->posture) {
    case 0:
        r = Geom_HeadingTo(t->pos, target);
        break;
    case 1:
        Quat_FromDirections(licker->normal, &b.x, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = Geom_HeadingTo(&origin.x, &rel.x);
        break;
    case 2:
        Quat_FromDirections(&a.x, licker->normal, q2);
        Quat_FromDirections(licker->normal, &b.x, q1);
        flQuatMul(q2, q1, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = Geom_HeadingTo(&origin.x, &rel.x);
        break;
    }
    return r;
}

/* The licker picks its next action toward its target unless scenario 2 sends it elsewhere first, idling when the
   target interests it too little and turning to face it first when it is well to the side.
   File 1 only. */
void Licker_ReactToTarget(Thing *t) {
    s8 pick;

    if (Licker_StartEventAction(t) != 0) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        Licker_PickIdleStep(t);
        return;
    }
    pick = Licker_PickResponseAction(t);
    if (pick < 0) {
        return;
    }
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && (pick == 1 || pick == 3) &&
        (t->targetAngle < -0x800 || t->targetAngle > 0x800)) {
        t->act[3] = t->act[1];
        t->act[1] = 4;
    }
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && t->act[1] != 2 && t->act[1] != 13 &&
        (t->motion == 4 || t->motion == 5)) {
        t->act[2] = 10;
    } else if (t->act[0] == LICKER_ACT_RUN_ATTACK_ACTION && (t->act[1] == 1 || t->act[1] == 2) && t->motion != 4 &&
               t->motion != 5) {
        t->act[2] = 12;
    }
    Licker_SetStepTimers(t);
    t->tellOthers = 7;
}
