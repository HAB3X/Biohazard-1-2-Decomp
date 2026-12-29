// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_41_wander_and_stalk_f2.c */
/* File 2's enemy type 41: how it wanders, and how it goes after a target it has seen. */

#include "common.h"
#include "enemy_type_41_wander_and_stalk_f2.h"

/* Walks from nav point to nav point until its time is up; a target it notices is attacked when it is near.
   Runs as entry 0 of the table that Enemy41_RunMoveAction reads. */
void Enemy41_StepWander(ActorF2 *o) {
    Enemy41Counters *w = (Enemy41Counters *)o;

    if (o->unkD6B == 0 && Enemy_PickTarget(o, 250) != 0) {
        if (Enemy_NoticeBrainTargetA(o, 0x8000, 150.0f) != 0) {
            if (Enemy41_PickCloseAttack(o) != 0) {
                return;
            }
        } else {
            Enemy41_PickSpottedAction(o);
            return;
        }
    }
    switch (o->act[2]) {
    case 0xFF:
        o->nextNode = Nav_NeighbourToward(o->goalPos, o->pos, (s8)o->node, 0, o->routeGroup, o->rot[1]);
        if (o->motionId != D_0071A0C2[0].v) {
            Enemy41_StartMotion((Thing *)o, 5, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeeds[o->speedRow].speed);
        }
        o->act[2] = 1;
        o->act[3] = 0;
        w->unkD66 = 0;
        o->timer1 = D_0024A5A0[random_number(1) & 3];
        o->timer1 = o->timer1 / gFrameStep;
        o->tellOthers = 0x3B;
        return;
    case 0:
        o->act[2]++;
        w->unkD66 = 0;
        o->timer1 += (s16)(120 / gFrameStep);
        if (o->motionId != D_0071A0C2[0].v) {
            Enemy41_StartMotion((Thing *)o, 5, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeeds[o->speedRow].speed);
        }
        break;
    case 1:
        D_0024B2BC = o->goalPos[0] - o->pos[0];
        D_0024B2B8 = o->goalPos[2] - o->pos[2];
        D_0024B2B4 = Math_SafeSqrt(D_0024B2BC * D_0024B2BC + D_0024B2B8 * D_0024B2B8);
        if (D_0024B2B4 <= 40.0f) {
            o->node = o->nextNode;
            o->nextNode = Nav_NeighbourToward(o->goalPos, o->pos, (s8)o->node, 0, o->routeGroup, o->rot[1]);
            o->tellOthers = 0x44;
            if (Enemy_IsInView(o, o->goalPos, 0x5550) == 0) {
                o->act[0] = 1;
                o->act[1] = 1;
                o->act[2] = 0xFF;
                o->act[3] = 0;
            }
        }
        if (o->targetHidden != 0) {
            o->rot[1] += Enemy_TurnTowardPosF2(o, o->goalPos, o->turnSpeed, 0xE38, 0);
        } else {
            o->rot[1] += Enemy_TurnTowardPosF2(o, o->goalPos, o->turnSpeed, 0x6AA4, o->unkCA0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeeds[o->speedRow].speed);
        break;
    case 2:
        break;
    }
    if (--o->timer1 <= 0) {
        Enemy41_ChooseNext(o);
    }
}

/* Enemy41_StepWander for the second kind.
   Runs as entry 0 of the table that Enemy41_RunMoveActionB reads. */
void Enemy41_StepWanderB(ActorF2 *o) {
    ChaseFrames *c = (ChaseFrames *)o;
    u8 started;

    if (o->unkD6B == 0 && Enemy_PickTarget(o, 250) != 0) {
        if (Enemy_NoticeBrainTargetB(o, 0x8000, 150.0f) != 0) {
            Thanatos_PickAttackSecondCopy(o);
            return;
        }
        Enemy41_PickSpottedActionB(o);
        return;
    }
    switch (o->act[2]) {
    case 0xFF:
        o->nextNode = Nav_NeighbourToward(o->goalPos, o->pos, o->node, 0, o->routeGroup, o->rot[1]);
        if (o->motionId != D_0071A0B6[0]) {
            Enemy41_StartMotionB((Thing *)o, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeeds[o->speedRow].speed);
        }
        o->act[2] = 1;
        o->act[3] = 0;
        c->unkD66 = 0;
        o->timer1 = D_24A5D8[random_number(1) & 3];
        o->timer1 = o->timer1 / gFrameStep;
        o->tellOthers = 59;
        return;
    case 0:
        o->act[2]++;
        c->unkD66 = 0;
        o->timer1 += (s16)(120 / gFrameStep);
        if (o->motionId != 110) {
            Enemy41_StartMotionB((Thing *)o, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeeds[o->speedRow].speed);
        }
        break;
    case 1:
        started = 0;
        if (o->motionId != o->secondMotionId && !(((TrackBlend *)o)->blend < ((TrackBlend *)o)->full)) {
            Enemy41_StartMotionB((Thing *)o, 3, 0, o->motionFrame, 10.0f);
            started = 1;
        }
        D_0024B2E4 = o->goalPos[0] - o->pos[0];
        D_0024B2E0 = o->goalPos[2] - o->pos[2];
        D_0024B2DC = Math_SafeSqrt(D_0024B2E4 * D_0024B2E4 + D_0024B2E0 * D_0024B2E0);
        if (D_0024B2DC <= 40.0f) {
            o->node = o->nextNode;
            o->nextNode = Nav_NeighbourToward(o->goalPos, o->pos, o->node, 0, o->routeGroup, o->rot[1]);
            o->tellOthers = 68;
        }
        if (o->targetHidden != 0) {
            o->rot[1] += Enemy_TurnTowardPosF2(o, o->goalPos, o->turnSpeed, 0xE38, 0);
        } else {
            o->rot[1] += Enemy_TurnTowardPosF2(o, o->goalPos, o->turnSpeed, 0x6AA4, o->unkCA0);
        }
        if (started == 0) {
            Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeeds[o->speedRow].speed);
        }
        break;
    }
    if (--o->timer1 <= 0) {
        Enemy_ResetShapesAndDecide(o);
        return;
    }
}

/* Walks to its target, along the nav points while something is between them, and attacks in reach. After 60 frames far
   from it, or 90 near it, it changes to another action.
   Runs as entry 0 of the table that Enemy_RunWithTarget reads. */
void Enemy41_StepStalk(ActorF2 *o) {
    StalkFrames *w = (StalkFrames *)o;
    TrackBlend *v = (TrackBlend *)o;

    if ((u8)Enemy_PickTarget(o, 250) == 0) {
        Enemy41_ChooseNext(o);
        return;
    }
    switch (o->act[2]) {
    case 0xFF:
        o->tellOthers = 64;
    case 0:
        o->act[2] = 1;
        w->unkD66 = 0;
        w->unkD62 = 0;
        w->unkD64 = 0;
        if (D_0071A0C2[0].v != o->motionId) {
            Enemy41_StartMotion((Thing *)o, 5, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeeds[o->speedRow].speed);
        if (o->motionId != o->secondMotionId && !(v->blend < v->full)) {
            Enemy41_StartMotion((Thing *)o, 5, 0, o->motionFrame, 10.0f);
        }
        if (Enemy41_IsRunHere(o) != 0 && Enemy_NoticesIfRunHere((Thing *)o, gEnemy41Target, 0x8000, 14, 200.0f)) {
            Enemy41_PickCloseAttack(o);
            return;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        if (Enemy41_MayKeepTarget(o)) {
            o->act[2] = 0;
        }
        return;
    }
    if (Actor_IsLineBlocked(o, gEnemy41Target)) {
        D_0024B2BC = o->goalPos[0] - o->pos[0];
        D_0024B2B8 = o->goalPos[2] - o->pos[2];
        D_0024B2B4 = Math_SafeSqrt(D_0024B2BC * D_0024B2BC + D_0024B2B8 * D_0024B2B8);
        if (o->unkD6E != 0) {
            if (--o->timer1 <= 0) {
                D_0024B2B4 = 0.0f;
            }
        } else {
            D_0024B2B4 = 0.0f;
        }
        if (D_0024B2B4 <= 40.0f) {
            o->node = o->nextNode;
            o->nextNode = Nav_NextPoint(o->goalPos, gEnemy41Target->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD6E = 1;
    } else {
        o->unkD6E = 0;
        o->goalPos[0] = gEnemy41Target->pos[0];
        o->goalPos[2] = gEnemy41Target->pos[2];
    }
    if (o->targetHidden != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->goalPos, o->turnSpeed2, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->goalPos, o->turnSpeed, 0x6AA4, o->unkCA0);
    }
    if (Enemy41_ShouldDropTarget(o) != 0 && o->targetDist < 130.0f &&
        Enemy_IsInView((Actor *)o, gEnemy41Target->pos, 0x5550) != 0) {
        o->act[2] = 2;
        Enemy41_StartMotion((Thing *)o, 0, 0, 0.0f, 10.0f);
        return;
    }
    if ((u8)Enemy41_IsRunHere(o) == 0) {
        return;
    }
    if (!(o->targetDist < 300.0f)) {
        w->unkD62++;
        w->unkD64 = 0;
        if (w->unkD62 >= 60) {
            o->act[0] = 6;
            o->act[1] = 1;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        }
    } else {
        w->unkD64++;
        w->unkD62 = 0;
        if (w->unkD64 >= 90) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        }
    }
}

/* Enemy41_StepStalk for the second kind, which only counts the frames far from its target.
   Runs as entry 0 of the table that Enemy41_RunAction6 reads. */
void Enemy41_StepStalkB(ActorF2 *o) {
    StalkFrames *w = (StalkFrames *)o;
    TrackBlend *v = (TrackBlend *)o;

    if ((u8)Enemy_PickTarget(o, 250) == 0) {
        Enemy_ResetShapesAndDecide(o);
        return;
    }
    switch (o->act[2]) {
    case 0xFF:
        o->tellOthers = 64;
    case 0:
        o->act[2] = 1;
        w->unkD66 = 0;
        if (D_0071A0BC[0].v != o->motionId) {
            Enemy41_StartMotionB((Thing *)o, 4, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeeds[o->speedRow].speed);
        if (o->motionId != o->secondMotionId && !(v->blend < v->full)) {
            Enemy41_StartMotionB((Thing *)o, 4, 0, o->motionFrame, 10.0f);
        }
        if (Enemy_NoticesIfRunHere((Thing *)o, gEnemy41TargetB, 0x4718, 14, 100.0f)) {
            Thanatos_PickAttackSecondCopy(o);
            return;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        if (Enemy41_MayKeepTargetB(o)) {
            o->act[2] = 0;
        }
        return;
    }
    if (Actor_IsLineBlockedB(o, gEnemy41TargetB)) {
        D_0024B2E4 = o->goalPos[0] - o->pos[0];
        D_0024B2E0 = o->goalPos[2] - o->pos[2];
        D_0024B2DC = Math_SafeSqrt(D_0024B2E4 * D_0024B2E4 + D_0024B2E0 * D_0024B2E0);
        if (o->unkD6E != 0) {
            if (--o->timer1 <= 0) {
                D_0024B2DC = 0.0f;
            }
        } else {
            D_0024B2DC = 0.0f;
        }
        if (D_0024B2DC <= 40.0f) {
            o->node = o->nextNode;
            o->nextNode = Nav_NextPoint(o->goalPos, gEnemy41TargetB->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD6E = 1;
    } else {
        o->unkD6E = 0;
        o->goalPos[0] = gEnemy41TargetB->pos[0];
        o->goalPos[2] = gEnemy41TargetB->pos[2];
    }
    if (o->targetHidden != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->goalPos, o->turnSpeed2, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->goalPos, o->turnSpeed, 0x6AA4, o->unkCA0);
    }
    if (Enemy41_ShouldDropTargetB(o) != 0 && o->targetDist < 100.0f &&
        Enemy_IsInView((Actor *)o, gEnemy41TargetB->pos, 0x5550) != 0) {
        o->act[2] = 2;
        Enemy41_StartMotionB((Thing *)o, 0, 0, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    if (Player_OwnsActorRoom(o) != 0) {
        if (!(o->targetDist < 300.0f)) {
            w->unkD62++;
            if (w->unkD62 >= 60) {
                o->act[0] = 6;
                o->act[1] = 1;
                o->act[2] = 0xFF;
                o->act[3] = 0;
            }
        }
    } else {
        w->unkD62 = 0;
    }
}
