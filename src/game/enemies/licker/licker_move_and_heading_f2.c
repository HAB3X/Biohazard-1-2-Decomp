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
    f32 unkD28;              /* 0xD40: added to 200 for how near it senses someone from the ceiling (use not known
                                yet) */
} Licker;

/* A row of gEnemySpeeds: how fast its walking, running and third motion play (animation frames a game frame). */
typedef struct {
    f32 speed;
    f32 unk4;                /* the running speed */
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

/* Returns v unchanged. Licker_ApplyMotionMovement passes two sums through it.
   Code note: passing them through this helper makes the compiler add them in the same order as the original, so the
   rebuilt code is the same; the game plays the same.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Answers whether flag n is set in a bank of flags (yes/no marks the game keeps, 32 to a number).
   Licker_HideInFlaggedRooms uses it on the story's event flags. Code note: reading the number first keeps the
   original's order of work.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 FlagTest(u32 *flags, s32 n) {
    u32 w = flags[n >> 5];

    return w & (1 << (n & 0x1F));
}

/* Action 1 (moving about): runs every frame the licker is not attacking, hurt, down or hidden, and runs its step.
   You see it idle, walk, look round, chase or crawl, dripping blood while it idles, walks, looks round or crouches.
   First it updates how much each player interests it: on the ceiling it senses all round, within 200 game units plus
   unkD28; elsewhere within its sight angle. In steps 4 to 11 (turning, chasing, side-steps, crouching, jumping down)
   it also picks a target holding at least 250 interest. On a step's first frame it is drawn again at full colour.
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
    Enemy_UpdatePlayerInterest(t, x, c, y, 0x10); /* 0x10 (16) is passed on to the interest code (use not known yet) */
    if (t->act[1] >= 4 && t->act[1] <= 0xB) {
        Enemy_PickTarget(t, 250);
    }
    /* A step's first frame: drawn, at full colour and fully solid (red, green, blue and see-through 0xFF, the most),
       in case it was hidden or faded; the model part its room names (params[0]) is hidden (0; set-up shows every
       part with 1). */
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->parts[t->params[0]] = 0;
    }
    gLickerMoveSteps[t->act[1]](t); /* the step itself */
    /* Idle, route walk, look around (steps 0 to 2) and crouch and wait (step 10): it drips blood. */
    if ((t->act[1] >= 0 && t->act[1] <= 2) || t->act[1] == 0xA) {
        Enemy_DripBlood(t, &t->unkC37);
    }
}

/* Action 1 (moving about), step 5: the licker walks after its target. It runs every frame of the step; you see it
   crawl toward you in its walking motion (6). It heads for the next point of its chase route (points the game lays
   between it and the target), steering clear of edges and walls, until its time (timer1) runs out or the target is
   nearer than 130 game units. Then it picks its next move. Pieces 10 and 11 first stand it up from its resting crouch.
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
        /* A fresh chase starts a new route; one that carries on from this step keeps its route. */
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
            /* Licker_SteerOffSurface (File 2's copy of the steering round edges and walls) answers 0
               when it did not steer; then the licker turns toward its route point, at most turnSpeed a frame, and
               moves its route on. */
            if (Licker_SteerOffSurface(t) == 0) {
                t->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(t->pos, ((Licker *)t)->route) - t->rot[1], t->turnSpeed);
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        /* Play the animation on at its walking speed (its row of gEnemySpeeds); the animation moves it. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1 (moving about), step 6: the licker runs after its target. As the walking chase (step 5), with its running
   motion (7), its running turn speed (turnSpeed2) and its running speed.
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
            /* Not steered round an edge or wall (Licker_SteerOffSurface answers 0): turn toward the route point. */
            if (Licker_SteerOffSurface(t) == 0) {
                t->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(t->pos, ((Licker *)t)->route) - t->rot[1], t->turnSpeed2);
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        /* Play the animation on at its running speed (the second number of its gEnemySpeeds row). */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].unk4);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 3 (hurt), step 1: runs every frame of the step after a middling hit. You see the licker reel back (its
   recoil motion, 0x22), then it gets over the hit or goes down (Licker_AfterHitStep).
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Licker_AfterHitStep(t);
        }
        break;
    }
}

/* Moves the licker by the distance its animation moves it this frame (rootMove: each motion carries its own
   movement, as a crawl carries the body forward). That distance is in the licker's own directions, so the game turns
   it the way the licker faces and tilts it with the wall or ceiling it holds, then scales it to the licker's size and
   by moveScale (how much of the animation's movement it takes). Who calls it: not found in the decompiled code yet.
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
        /* While changing surface (step 12) it uses the turn it is drawn with as it is. */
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
    /* Scale it to the licker's width and length, unless this frame's moveFlags mark 8 says "unscaled". */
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

/* Keeps the licker stuck to its floor, wall or ceiling. It runs while it crawls along a surface or changes surface
   (Licker_FollowSurfaceEdge, Licker_ChangeSurfaceStep). It tests a line through its body along the surface's out
   direction: from 50 game units out to 100 in (only 1 unit up and down: the height part is not scaled). When the line
   meets a surface it may climb, it is put one unit off the point it met.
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
    /* kind holds yes/no marks of the surface met: mark 1 solid, mark 0x100000 climbable. */
    if (Grid_ShortenSegment(
            from, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        Vec3_Add(t->pos, hit, licker->normal);
        *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    }
}

/* Tilts the licker nose up or nose down (its pitch, rot[0]) to match the slope of the floor just ahead, so it crawls
   flat on stairs and ramps. File 2 does it only in Desperate Times (scenario 0xF). Who calls it: not found in the
   decompiled code yet. It looks 45 game units ahead (and 50 up) and finds the floor there. A step of more than 5 and
   less than 99 game units tilts it by the slope's angle; a flatter or steeper one leaves it level.
   Name: worked out from what it does (the "// src: BEHAVIOUR" tag below is the mark our naming check reads for that).
   Games: File 2 only.
   Versions: Japanese. */
// src: BEHAVIOUR (ground slope pitch)
void Licker_PitchToSlopeF2(Thing *t) {
    Vec3 base;
    Vec3 pt;
    Vec3 flat;
    Vec3 ahead;
    Vec3 ofs = D_006DBD50; /* where it looks: 45 game units ahead, 50 up */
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
        base.y = ((DrawObjFull *)t)->unk170; /* the floor height under it */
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

/* Hides the licker in the Showdown 1 to 3 scenarios (0x15 to 0x17) while the story's event flag (flag bank 6) whose
   number is the room's number is set. Who calls it: not found in the decompiled code yet.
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

/* Returns which way the licker faces, as a turn (0x10000 a full turn). Off the ceiling it is its heading (yaw: its
   turn left or right, rot[1]). On the ceiling, where it hangs upside down, the game turns the forward direction
   (0, 0, 1) by its heading and its tilt to the ceiling and returns that direction. File 1's copy is used while it
   holds a player (Licker_HoldTargetStep, Char_StepPairedGrab3); File 2's callers are not decompiled yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s16 Licker_GetFacingAngle(Thing *t) {
    Vec3 dir = D_006DBDA0; /* forward: 0, 0, 1 */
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
