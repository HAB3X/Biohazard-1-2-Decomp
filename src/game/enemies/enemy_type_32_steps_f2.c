// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_32_steps_f2.c */
/* File 2's enemy type 32: whether a wall is ahead, how it chases, turns to its route and walks to its spot, and what
   it does near its target. */

#include "common.h"
#include "enemy_type_32_steps_f2.h"

/* What is in its way within `far` units: 0 nothing, 1 a wall, 2 a wall it stands against, 3 something of the room
   (variant 4 only).
   File 2 only. */
/* match: Coll_IsBlockedOnGrid0 is not declared here, so that the call gives an int, which the original tests whole. */
s8 Enemy32_CheckWallAhead(ActorF2 *o, f32 far) {
    s32 hit;
    Vec3 ahead = D_0071C4C8;
    Vec3 back;
    s16 turn;

    ahead.z = far;
    flvecRotY(&ahead, D_002492E0 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
    Vec3_Add(&ahead, &ahead, o->pos);
    if (Coll_IsBlockedOnGrid0(o->pos, &ahead.x, 0x20FFFF, 0, &hit) != 0) {
        if (o->unk4 == 4 && (hit & 0xF0000000)) {
            return 3;
        }
        return 1;
    }
    if (o->act[0] == 2 && o->act[1] == 5) {
        return 0;
    }
    if (o->wallFlags & 1) {
        back = D_0071C4D8;
        flvecRotY(&back, D_002492E0 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        Vec3_Add(&back, &back, o->pos);
        turn = Geom_HeadingTo(&back.x, o->wallNormal) - o->rot[1];
        if (turn > -0x2000 && turn <= 0x1FFF) {
            return 2;
        }
    }
    return 0;
}

/* Runs after its target along the nav points until the step's time is up or it is within 600 units.
   File 2 only. */
void Enemy32_StepChase(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 3, 0.0f);
        Actor_SetTrackRestartMarks(o);
        o->unk9A = (gFrameStep << 14) / 154 / 2;
        if (gNavNodeCount > 0) {
            if (o->unkBFC != 1 || o->unkBFD != 4) {
                f2_func_005DA220(o, 0);
            } else {
                f2_func_005DA220(o, 1);
            }
        }
        break;
    case 1:
        if (--o->timer1 < 0 || o->targetDist < 600.0f) {
            func_005D8CF0(o);
        } else if (o->motionTracks > o->unk1EC) {
            if (gNavNodeCount > 0) {
                o->rot[1] += S16_ClampAbs(Geom_HeadingTo(o->pos, o->unkC60) - o->rot[1], o->unkBF8);
                f2_func_005DA220(o, 1);
            } else {
                o->rot[1] += S16_ClampAbs(o->unkBF4, o->unkBF8);
            }
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        break;
    }
}

/* Turns to the first point of its route, or to its target (variants 3 and 5), then goes on.
   File 2 only. */
void Enemy32_StepTurnToRoute(ActorF2 *o) {
    Vec3 to;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 4, 0.0f);
        if (o->unk4 == 3 || o->unk4 == 5) {
            o->act[2] = 2;
        } else {
            o->unk9A = 0x2000 / (154 / gFrameStep);
            o->unkBBB = 1;
            func_005DA710(o, &to);
            Nav_NextPoint(o->unkC60, &to, o->pos);
        }
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed) > 0) {
            func_005D8CF0(o);
        } else if (o->motionTracks < 156.0f) {
            o->rot[1] += S16_ClampAbs(Geom_HeadingTo(o->pos, o->unkC60) - o->rot[1], o->unk9A);
        }
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed) > 0) {
            func_005D8CF0(o);
        } else {
            o->rot[1] += S16_ClampAbs(o->unkBF4, o->unkBF6);
        }
        break;
    }
}

/* Chooses its next step by where the target is: over the edge, behind it or near; a flag of the scenario sends it away.
   File 2 only. */
void Enemy32_ChooseNearStep(ActorF2 *o) {
    ActorF2 *who = o->target;

    if (((gEventFlags[1] & 0x40000000) && !(gEventFlags[3] & 0x8000000)) ||
        ((gEventFlags[1] & 0x80000000) && !(gEventFlags[3] & 0x10000000))) {
        Actor_SetAction(o, 1, 0xE);
        return;
    }
    if (who->pos[1] >= 30.0f && who->pos[2] < 1200.0f && o->pos[0] > 1800.0f && o->pos[0] < 3900) {
        if (flAbs(o->pos[0] - who->pos[0]) > 200.0f) {
            Actor_SetAction(o, 1, 0x11);
            if (o->rot[1] <= 0x77FF && o->rot[1] > -0x7800) {
                o->act[2] = 10;
            }
        } else {
            Actor_SetAction(o, 1, 3);
        }
    } else if (o->unkBF4 < -0x2000 || o->unkBF4 > 0x2000) {
        Actor_SetAction(o, 1, 7);
    } else if (o->targetDist < 600.0f) {
        Actor_SetAction(o, 1, 3);
    } else {
        Actor_SetAction(o, 1, 4);
    }
}

/* Walks to its spot for at most 10 seconds and tells the others; a target in reach on the way is gone for.
   File 2 only. */
void Enemy32_StepWalkToSpot(ActorF2 *o) {
    f32 d;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 3, 0.0f);
        Actor_SetTrackRestartMarks(o);
        Enemy32_SteerAlongNav(o, &D_0071C490, 0);
        o->timer1 = 600 / gFrameStep;
        o->timer0 = 60 / gFrameStep;
        D_0071A069[o->set].v = 1;
        Enemy_SendChangedMessage(o, 0x34);
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        d = Enemy32_SteerAlongNav(o, &D_0071C490, 1);
        if (d < 200.0f) {
            if (gEventFlags[2] & 0x40000000) {
                Actor_SetAction(o, 1, 0xC);
            } else {
                Actor_SetAction(o, 1, 9);
            }
        } else if (d > 500.0f && --o->timer0 < 0 && Enemy_PickTarget(o, 0xFA) != 0) {
            func_005D8FC0(o);
        } else if (--o->timer1 < 0) {
            func_005D8C20(o);
        }
        break;
    }
}
