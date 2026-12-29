// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_48_flight_steps_f2.c */
/* File 2's enemy type 48: how it flies through the room. */

#include "common.h"
#include "enemy_type_48_flight_steps_f2.h"

/* Moves it a step ahead, the way it faces; `step` is that step.
   File 2 only. */
static inline void FlyAhead(ActorF2 *o, Vec3 *step) {
    *step = D_0074E958;
    flvecRotY(step, 6.2831855f * (s32)(u16)o->rot[1] / 65536.0f);
    o->pos[0] += step->x;
    o->pos[2] += step->z;
}

/* Turns it more each frame; at 45 degrees it turns only as far as its next point, and chooses its next step.
   File 2 only. */
static inline void TurnWider(ActorF2 *o) {
    s32 d;

    if ((o->unk9A += 0x80) >= 0x2000) {
        o->unk9A = 0x2000;
        d = Geom_HeadingTo(o->pos, o->goalPos) - o->rot[1];
        if (d < 0) {
            d += 0x10000;
        }
        if (d - 0x100 >= o->unk9A) {
            d = o->unk9A;
        } else if (d + 0x100 < o->unk9A) {
            d += random_number(0x200) - 0x100;
            Enemy_ChooseStepNearPoint(o);
        } else {
            d = o->unk9A;
            Enemy_ChooseStepNearPoint(o);
        }
        o->rot[1] += (s16)d;
    } else {
        o->rot[1] += o->unk9A;
    }
}

/* Flies to a spot of the room, along the nav points while something is in between, and turns wider and wider at each.
   Runs as entry 1 of the table that Enemy_UpdateTouchSounds reads. */
void Enemy48_StepFlyToSpot(ActorF2 *o) {
    s32 hit;
    Vec3 from;
    Vec3 to;
    Vec3 step;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Nav_GetNodePos(&from, (u8)Nav_NearestNodeInGroup(o->pos, -1));
        to = D_0074E948;
        to.y += 50.0f;
        if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
            o->nextNode = Nav_NextPoint(o->goalPos, &D_0074E948.x, o->pos);
            o->timer0 = 0;
        } else {
            *(Vec3 *)o->goalPos = D_0074E948;
            o->timer0 = 1;
        }
        o->goalPos[1] += 50.0f;
        Enemy_PlayOrContinueMotion(o, 0);
        Actor_SetTrackRestartMarks(o);
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        Enemy_TurnTowardPoint(o, o->goalPos, 0x1000);
        FlyAhead(o, &step);
        if (o->pos[1] > o->goalPos[1] + 100.0f) {
            o->pos[1] -= 12.0f;
        } else if (o->pos[1] < o->goalPos[1]) {
            o->pos[1] += 12.0f;
        }
        if (o->pos[1] <= o->goalPos[1] + 100.0f && !(o->pos[1] < o->goalPos[1]) &&
            Enemy_IsPointWithinRange(o->goalPos, o->pos, 80.0f) != 0) {
            if (o->timer0 != 0) {
                Enemy_SwitchAction(o, 1, 0);
            } else {
                o->act[2]++;
                o->unk9A = 0x400;
            }
        }
        if (gEventFlags[2] & 0x200000) {
            Enemy_SwitchAction(o, 1, 2);
        }
        break;
    case 2:
        o->act[2]++;
        from = *(Vec3 *)o->goalPos;
        to = D_0074E948;
        to.y += 50.0f;
        if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
            o->nextNode = Nav_NextPoint(o->goalPos, &D_0074E948.x, &from.x);
            o->timer0 = 0;
        } else {
            *(Vec3 *)o->goalPos = D_0074E948;
            o->timer0 = 1;
        }
        o->goalPos[1] += 50.0f;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        TurnWider(o);
        FlyAhead(o, &step);
        break;
    }
}

/* Flies from nav point to nav point, and turns wider and wider at each.
   Runs as entry 2 of the table that Enemy_UpdateTouchSounds reads. */
void Enemy48_StepFlyRoute(ActorF2 *o) {
    Vec3 from;
    Vec3 step;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->nextNode = Nav_NearestNodeInGroup(o->pos, -1);
        o->node = o->nextNode;
        o->nextNode = Nav_NeighbourToward(o->goalPos, o->pos, o->node, 0, -1, o->rot[1]);
        o->goalPos[1] += 50.0f;
        Enemy_PlayOrContinueMotion(o, 0);
        Actor_SetTrackRestartMarks(o);
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        Enemy_TurnTowardPoint(o, o->goalPos, 0x1000);
        FlyAhead(o, &step);
        if (o->pos[1] > o->goalPos[1] + 100.0f) {
            o->pos[1] -= 12.0f;
        } else if (o->pos[1] < o->goalPos[1]) {
            o->pos[1] += 12.0f;
        }
        if (o->pos[1] <= o->goalPos[1] + 100.0f && !(o->pos[1] < o->goalPos[1]) &&
            Enemy_IsPointWithinRange(o->goalPos, o->pos, 80.0f) != 0) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        o->node = o->nextNode;
        from = *(Vec3 *)o->goalPos;
        o->nextNode = Nav_NeighbourToward(o->goalPos, &from.x, o->node, 0, -1, o->rot[1]);
        o->goalPos[1] += 50.0f;
        o->unk9A = 0x400;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        TurnWider(o);
        FlyAhead(o, &step);
        break;
    }
}

/* The place type 48 flies about, and how far it flies in a frame. */
Vec3 D_0074E948 = { 8204.0f, 0.0f, 4074.0f };
Vec3 D_0074E958 = { 0.0f, 0.0f, 30.0f };
