// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > enemies > scissortail > scissortail_follow_surface.c */
/* The scissortail going round the edges of the surface it clings to.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "gamedecl.h"
#include "scissortail.h"
#include "scissortail_follow_surface.h"

/* Whether it must stay on its surface, and the step of action 1 that turns onto another one. */
#ifdef VERSION_F2
#define MUST_NOT_TURN(t) ((t)->pickup & 2)
#define TURN_STEP 11
#else
#define MUST_NOT_TURN(t) ((t)->hasGoal == 1)
#define TURN_STEP 15
#endif

/* Remembers what the scissortail was doing and starts turning onto another surface, at the given piece.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline void start_surface_turn(Thing *t, s32 step) {
    ScissortailWork *v = (ScissortailWork *)t;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    v->savedMotion = t->motion;
    t->act[3] = t->act[1];
    t->act[1] = TURN_STEP;
    t->act[2] = step;
}

/* Follows the surface the scissortail clings to round a corner, or goes back to the last place that held it. When it
   meets the corner at a slant it turns by an eighth first, if there is room on that side.
   Both games. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: `goto align` as in
   GiantSpider_FollowSurfaceEdge: the probes share one end.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_FollowSurfaceEdge(Thing *t) {
    ScissortailWork *v = (ScissortailWork *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 away;
    Vec3 end;
    Vec3 innerEnd;
    Vec3 start;
    Vec3 innerStart;
    Vec3 step;
    Vec3 origin = {0};
    f32 matrix[16];
    f32 q[4];
    f32 length;
    f32 radius;
    f32 inset = 20.0f;
    s16 angle;
    s16 yaw;
    s16 turn;
    u8 side;

    if (MUST_NOT_TURN(t)) {
        return;
    }
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    radius = 101.0f * t->scale[2];
    end = *(Vec3 *)t->vel;
    Vec3_Scale(&step.x, &end.x, radius / length);
    end.x += step.x + (t->pos[0] + v->surfaceNormal[0]);
    end.y += step.y + (t->pos[1] + v->surfaceNormal[1]);
    end.z += step.z + (t->pos[2] + v->surfaceNormal[2]);
    if (end.y < v->floorY) {
        start_surface_turn(t, 2);
        yaw = Geom_HeadingTo(&origin.x, v->surfaceNormal);
        turn = yaw - t->rot[1];
        if (turn >= -0x1000 && turn <= 0x1000) {
            t->rot[1] = yaw;
            t->pos[1] = v->floorY + radius;
            Scissortail_BuildMatrixAndMove(t);
            t->tellOthers = 7;
            return;
        } else if (turn > -0x3000 && turn < -0x1000) {
            if (Scissortail_CheckSideWall(t, yaw, 0)) {
                return;
            }
            t->act[2] += 10;
            t->rot[1] = yaw + 0x2000;
            radius /= 1.4f;
            t->pos[1] = v->floorY + radius;
            Scissortail_BuildMatrixAndMove(t);
            t->tellOthers = 7;
            return;
        } else if (turn > 0x1000 && turn < 0x3000) {
            if (Scissortail_CheckSideWall(t, yaw, 1)) {
                return;
            }
            t->act[2] += 20;
            t->rot[1] = yaw - 0x2000;
            radius /= 1.4f;
            t->pos[1] = v->floorY + radius;
            Scissortail_BuildMatrixAndMove(t);
            t->tellOthers = 7;
            return;
        }
    }
    innerEnd.x = end.x - v->surfaceNormal[0] * inset;
    innerEnd.y = end.y - v->surfaceNormal[1] * inset;
    innerEnd.z = end.z - v->surfaceNormal[2] * inset;
    Vec3_Add(&start.x, t->prevPos, v->surfaceNormal);
    innerStart.x = start.x - v->surfaceNormal[0] * inset;
    innerStart.y = start.y - v->surfaceNormal[1] * inset;
    innerStart.z = start.z - v->surfaceNormal[2] * inset;

    if (Grid_ShortenSegment(&start.x, &end.x, &hit.x, &normal.x, -1, 0, &kind)) {
        if ((kind & 1) && (kind & 0x100000)) {
            start_surface_turn(t, 0);
            side = 2;
            goto align;
        }
    }
    if (Grid_ShortenSegment(&end.x, &innerEnd.x, &hit.x, &normal.x, -1, 0, &kind)) {
        if ((kind & 1) && (kind & 0x100000)) {
            side = 1;
            goto align;
        }
    }
    if (Grid_ShortenSegment(&innerEnd.x, &innerStart.x, &hit.x, &normal.x, -1, 0, &kind)) {
        if ((kind & 1) && (kind & 0x100000)) {
            start_surface_turn(t, 1);
            side = 3;
            goto align;
        }
    }
    *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
    Enemy_ForgetTargets(t);
    snap_actor_to_support((DrawObjFull *)t);
    Scissortail_SetAction(t, 1, 4);
    return;

align:
    if (side == 1) {
        Vec3_Sub(v->surfacePoint, &hit.x, &step.x);
        *(Vec3 *)v->surfaceNormal = normal;
        Quat_AlignToAxis(v->alignment, v->surfaceNormal, (s8)t->posture);
        return;
    }
    if (side == 2) {
        yaw = Geom_HeadingTo(&normal.x, &origin.x);
        away = normal;
        turn = yaw - t->rot[1];
        if (turn >= -0x1000 && turn <= 0x1000) {
            t->rot[1] = yaw;
            t->pos[0] = hit.x + away.x * radius;
            t->pos[2] = hit.z + away.z * radius;
        } else if (turn > -0x4000 && turn < -0x1000) {
            if (Scissortail_CannotStepSideways(
                    t, yaw, 0, &normal.x)) {
                return;
            }
            t->act[2] += 10;
            t->rot[1] = yaw + 0x2000;
            radius /= 1.4f;
            t->pos[0] = hit.x + away.x * radius;
            t->pos[2] = hit.z + away.z * radius;
        } else if (turn > 0x1000 && turn < 0x4000) {
            if (Scissortail_CannotStepSideways(
                    t, yaw, 1, &normal.x)) {
                return;
            }
            t->act[2] += 20;
            t->rot[1] = yaw - 0x2000;
            radius /= 1.4f;
            t->pos[0] = hit.x + away.x * radius;
            t->pos[2] = hit.z + away.z * radius;
        }
    } else if (side == 3) {
        yaw = Geom_HeadingTo(&origin.x, &normal.x);
        radius = 96.0f * t->scale[2];
        turn = yaw - t->rot[1];
        if (turn >= -0x1000 && turn <= 0x1000) {
            t->rot[1] = yaw;
            t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
            t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
        } else if (turn > -0x4000 && turn < -0x1000) {
            if (Scissortail_CannotStepSideways(
                    t, yaw, 2, &normal.x)) {
                return;
            }
            t->act[2] += 10;
            t->rot[1] = yaw + 0x2000;
            radius /= 1.4f;
            t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
            t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
        } else if (turn > 0x1000 && turn < 0x4000) {
            if (Scissortail_CannotStepSideways(
                    t, yaw, 3, &normal.x)) {
                return;
            }
            t->act[2] += 20;
            t->rot[1] = yaw - 0x2000;
            radius /= 1.4f;
            t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
            t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
        }
    }
    Scissortail_BuildMatrixAndMove(t);
    Quat_FromDirections(v->surfaceNormal, &normal.x, q);
    flQuatCnv(q, matrix);
    if (matrix[8] == 1.0f) {
        matrix[8] = kAlmostOne;
    }
    angle = (s16)(0.5f + 65536.0f * flArcSin(matrix[8]) / 6.2831855f);
    t->rot[1] += (s16)(angle & 0xFFFF);
    *(Vec3 *)v->surfacePoint = hit;
    *(Vec3 *)v->surfaceNormal = normal;
    t->tellOthers = 7;
}

#ifdef VERSION_F2
/* Turns the scissortail onto the wall it walks into: straight up it, or by an eighth to one side first when it meets
   the wall at a slant and that side has room.
   File 2 only. */
void Scissortail_TurnOntoWallAhead(Thing *t) {
    ScissortailWork *v = (ScissortailWork *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    Vec3 away;
    f32 length;
    f32 radius;
    s16 yaw;
    s16 turn;
    s8 way;

    if (t->pickup & 2) {
        return;
    }
    if (D_0071A069[t->set][0] != 0) {
        return;
    }
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    radius = 101.0f * t->scale[2];
    Vec3_Scale(&step.x, t->vel, radius / length);
    Vec3_Add(&end.x, &step.x, t->pos);
    if (Grid_ShortenSegment(t->pos, &end.x, &hit.x, &normal.x, -1, 0, &kind) == 0) {
        return;
    }
    if (!(kind & 1)) {
        return;
    }
    if (!(kind & 0x100000)) {
        return;
    }
    yaw = Geom_HeadingTo(&normal.x, &origin.x);
    turn = yaw - t->rot[1];
    away = normal;
    if (turn >= -0x1000 && turn <= 0x1000) {
        t->rot[1] = yaw;
        way = 0;
        t->pos[0] = hit.x + away.x * radius;
        t->pos[1] = hit.y + away.y * radius;
        t->pos[2] = hit.z + away.z * radius;
    } else if (turn > -0x3000 && turn < -0x1000) {
        if (Scissortail_CheckSideWall(t, yaw, 0) != 0) {
            return;
        }
        t->rot[1] = yaw + 0x2000;
        flvecRotY(&away.x, 0.785398185253143310546875f);
        way = 10;
        t->pos[0] = hit.x + away.x * radius;
        t->pos[1] = hit.y + away.y * radius;
        t->pos[2] = hit.z + away.z * radius;
    } else if (turn > 0x1000 && turn < 0x3000) {
        if (Scissortail_CheckSideWall(t, yaw, 1) != 0) {
            return;
        }
        t->rot[1] = yaw - 0x2000;
        flvecRotY(&away.x, 5.4977874755859375f);
        way = 20;
        t->pos[0] = hit.x + away.x * radius;
        t->pos[1] = hit.y + away.y * radius;
        t->pos[2] = hit.z + away.z * radius;
    } else {
        return;
    }
    start_surface_turn(t, way + 2);
    t->moveFlags |= 1;
    Scissortail_BuildMatrixAndMove(t);
    t->tellOthers = 7;
    *(Vec3 *)v->surfacePoint = hit;
    *(Vec3 *)v->surfaceNormal = normal;
}
#endif
