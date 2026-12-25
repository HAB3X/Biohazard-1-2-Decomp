/* FILE 2 ONLY | game > enemies > licker > licker_move_and_heading_f2.c */
/* Licker (type 0), File 2: the moving action's dispatcher, the two chase steps, the recoil, moving by the motion's own
   movement, snapping onto its surface, hiding in some rooms and finding which way it faces.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "actor_step.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_licker_decls.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#include "enums/act_licker.h"
#include "enums/scenario.h"
#include "licker_move_and_heading_f2_decls.h"

/* The licker's own fields, which thing.h does not have yet or has in another place for File 2. */
typedef struct {
    u8 thing[0xC0];
    Vec3 vel;                /* 0xC0: how far it moved this frame */
    u8 padCC[0xC60 - 0xCC];
    f32 route[3];            /* 0xC60: the route point it heads for: enemy.h's goalPos */
    u8 padC6C[0xD18 - 0xC6C];
    f32 normal[3];           /* 0xD18: the normal of the surface it holds on to */
    u8 padD0C[0xD30 - 0xD24];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to that surface */
    f32 unkD28;              /* 0xD40 */
} Licker;

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

extern SpeedRow gEnemySpeeds[];

s32 Geom_HeadingTo(const f32 *a, const f32 *b);
void Licker_SetMotionF2(Thing *t, s32 motion,
                                                                                     f32 start);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

void Licker_ChooseNextAction(Thing *t);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Enemy_UpdateChaseGoal(Thing *t, s32 restart);
void Licker_AfterHitStep(Thing *t);
void Licker_LeaveRestingPoseStep(Thing *t);

/* Returns v unchanged.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the identity wrapper keeps
   the compiler's operand order of the vertical and depth position adds. File 2 only.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Is event flag n set? (The word is read into a local first: that is the original's operand order.)
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 FlagTest(u32 *flags, s32 n) {
    u32 w = flags[n >> 5];

    return w & (1 << (n & 0x1F));
}

/* Action 1 (moving): looks for players and enemies (all round when it is on the ceiling), picks a target in steps 4
   to 11, shows the licker on a step's first frame and runs the step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_RunMovingAction(Thing *t) {
    f32 x;
    f32 y;
    s32 c;

    if (t->posture == 2) {
        y = 200.0f + ((Licker *)t)->unkD28;
        c = 0xFFFF;
    } else {
        y = t->unkBD0;
        c = t->sightAngle;
    }
    x = t->sightRange;
    Enemy_UpdatePlayerInterest(t, x, c, y, 0x10);
    if (t->act[1] >= 4 && t->act[1] <= 0xB) {
        Enemy_PickTarget(t, 250);
    }
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->parts[t->params[0]] = 0;
    }
    gLickerMoveSteps[t->act[1]](t);
    if ((t->act[1] >= 0 && t->act[1] <= 2) || t->act[1] == 0xA) {
        Enemy_DripBlood(t, &t->unkC37);
    }
}

/* Action 1, step 5. Chases its target (motion 6) along the route points, steering clear of edges and walls, until its
   wait is over or the target is within 130. Then picks the next action.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_ChaseWalkStep(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotionF2(t, 6, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->prevAct[0] != 1 || t->prevAct[1] != 5) {
            Enemy_UpdateChaseGoal(t, 0);
        } else {
            Enemy_UpdateChaseGoal(t, 1);
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            Licker_ChooseNextAction(t);
        } else if (t->targetDist < 130.0f) {
            Licker_ChooseNextAction(t);
        } else {
            if (Licker_SteerOffSurface(t) == 0) {
                t->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(t->pos, ((Licker *)t)->route) - t->rot[1], t->turnSpeed);
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 6. Chases its target (motion 7) along the route points, steering clear of edges and walls, until its
   wait is over or the target is within 130. Then picks the next action.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_ChaseRunStep(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotionF2(t, 7, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->prevAct[0] != 1 || t->prevAct[1] != 6) {
            Enemy_UpdateChaseGoal(t, 0);
        } else {
            Enemy_UpdateChaseGoal(t, 1);
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            Licker_ChooseNextAction(t);
        } else if (t->targetDist < 130.0f) {
            Licker_ChooseNextAction(t);
        } else {
            if (Licker_SteerOffSurface(t) == 0) {
                t->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(t->pos, ((Licker *)t)->route) - t->rot[1], t->turnSpeed2);
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].unk4); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 3, step 1. Plays the recoil (motion 0x22), then gets over the hit or goes down.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_RecoilStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotionF2(t, 0x22, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Licker_AfterHitStep(t);
        }
        break;
    }
}

/* Moves the licker by its motion's movement this frame, turned and scaled as the licker is, and tilted with the
   wall or ceiling it holds on to.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_ApplyMotionMovement(Thing *t) {
    Licker *licker = (Licker *)t;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    if (t->posture == 0) {
        flmatInit(rot);
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rot);
    } else if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && t->act[1] == 0xC) {
        flmatCopy(rot, t->mtx);
    } else if (t->posture == 1) {
        flmatInit(rot);
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rot);
        flQuatCnv(licker->tilt, quat);
        flmatMul33_2(rot, quat);
    } else if (t->posture == 2) {
        flmatInit(rot);
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rot);
        flQuatCnv(licker->tilt, quat);
        flmatMul33_2(rot, quat);
    }
    if (!(t->moveFlags & 8)) {
        flmatMakeScale(scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(rot, scale);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(&licker->vel.x, t->rootMove, rot);
    licker->vel.x *= t->moveScale;
    licker->vel.y *= t->moveScale;
    licker->vel.z *= t->moveScale;
    t->pos[0] += licker->vel.x;
    t->pos[1] = Identity_F32(t->pos[1] + licker->vel.y);
    t->pos[2] = Identity_F32(t->pos[2] + licker->vel.z);
}

/* Keeps the licker on its surface: looks 50 game units out from it and 100 into it and moves the licker onto the point
   hit, when that is a floor, wall or ceiling that it may hold on to.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_SnapToSurface(Thing *t) {
    Licker *licker = (Licker *)t;
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    f32 from[3];

    from[0] = t->pos[0] + 50.0f * licker->normal[0];
    from[1] = t->pos[1] + licker->normal[1];
    from[2] = t->pos[2] + 50.0f * licker->normal[2];
    to[0] = t->pos[0] - 100.0f * licker->normal[0];
    to[1] = t->pos[1] - licker->normal[1];
    to[2] = t->pos[2] - 100.0f * licker->normal[2];
    if (Grid_ShortenSegment(
            from, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        Vec3_Add(t->pos, hit, licker->normal);
        *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    }
}

/* Pitches rot[0] to match the floor slope ahead while walking on the ground.
   File 2 does it only in scenario 0xF.
   Games: File 2 only.
   Versions: Japanese. */
// src: BEHAVIOUR (ground slope pitch)
void Licker_PitchToSlopeF2(Thing *t) {
    Vec3 base;
    Vec3 pt;
    Vec3 flat;
    Vec3 ahead;
    Vec3 ofs = D_006DBD50;
    u8 kind;
    f32 diff;
    f32 horiz;
    f32 hyp;
    f32 angle;

#ifdef VERSION_F2
    if (gOptions.scenario != SCENARIO_DESPERATE_TIMES) { /* File 2 pitches it only in scenario 0xF */
        return;
    }
#endif
    if (t->noFloor == 1) {
        return;
    }
    if (t->posture != 0) {
        t->rot[0] = 0;
        return;
    }
    flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    Vec3_Add(&ahead.x, &ofs.x, t->pos);
    ahead.y = Coll_GetFloorHeight(&ahead.x, &kind, 0xFF);
    if (kind == 0xFF) {
        return;
    }
    if (ahead.y > t->pos[1]) {
        diff = ahead.y - t->pos[1];
    } else {
        diff = t->pos[1] - ahead.y;
    }
    if (diff > 5.0f && diff < 99.0f) {
        pt = ahead;
        base.x = t->pos[0];
        base.y = ((DrawObjFull *)t)->unk170;
        base.z = t->pos[2];
    } else {
        t->rot[0] = 0;
        return;
    }
    flat.x = pt.x;
    flat.y = base.y;
    flat.z = pt.z;
    horiz = flvecCalcDistance(&base.x, &flat.x);
    hyp = flvecCalcDistance(&base.x, &pt.x);
    if (hyp == 0.0f) {
        hyp = kTinyX;
    }
    angle = flArcCos(horiz / hyp);
    if (base.y <= pt.y) {
        t->rot[0] = -(s16)(u16)(s16)(s32)(0.5f + 65536.0f * angle / kTwoPi);
    } else {
        t->rot[0] = (s16)(s32)(0.5f + 65536.0f * angle / kTwoPi);
    }
}

/* Hides the licker in scenarios 0x15 to 0x17 while the event flag with the number of the room we see is set.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_HideInFlaggedRooms(Thing *t) {
    u16 room = gOptions.scenario;

    if (room < SCENARIO_SHOWDOWN_1 || room > SCENARIO_SHOWDOWN_3) {
        return;
    }
    if (FlagTest(gWorldState.flagBanks[6], gOptions.room)) {
        t->visible = 0; /* not drawn */
    }
}

/* Returns which way it faces: its yaw, or on the ceiling a fixed direction turned by its yaw and its tilt.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s16 Licker_GetFacingAngle(Thing *t) {
    Vec3 dir = D_006DBDA0;
    Vec3 target = {0.0f, 0.0f, 0.0f};
    Mat44 mat;

    switch (t->posture) {
    case 2:
        flvecRotY((f32 *)&dir, kWheelTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        flQuatCnv(((Licker *)t)->tilt, (f32 *)&mat);
        flvecApplyMat33_2((f32 *)&dir, (f32 *)&mat);
        return Geom_HeadingTo((f32 *)&target, (f32 *)&dir);
    }
    return t->rot[1];
}
