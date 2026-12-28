/* FILE 1 ONLY | game > enemies > zombie > zombie_walk_route_to_next_door_f1.c */
/* How a zombie of File 1 walks its route to the next door. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "zombie_walk_route_to_next_door_f1_decls.h"


/* Walks to the next door of its route: finds the door's pose (none, back to walking), then every 60 frames heads
   straight for it when nothing blocks the way or else to the next route point, entering action 7 on arrival
   (step 0x12 of action 1 when a probe 120 units ahead finds the way blocked); with a target it wanders instead.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkRouteToNextDoor(Thing *t) {
    RouteWalkView *v = (RouteWalkView *)t;
    Vec3 from;
    Vec3 to;
    s32 hit;
    f32 at[3];
    f32 normal[3];
    f32 off[3];
    f32 dx;
    f32 dz;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (!Enemy_FindNextRouteDoorPose((DrawObjFull *)t, &t->doorId, (s16 *)&t->standHeading, &v->door)) {
            Enemy_EnterAction(t, 1, 0);
            break;
        }
        v->dest = v->door;
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        t->unkC37 = 1;
        break;
    case 1:
        t->act[2]++;
        t->timer1 = 60;
        from = *(Vec3 *)t->pos;
        to = v->dest;
        from.y += 20.0f;
        to.y += 20.0f;
        if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
            t->nextNode = Nav_NextPoint(t->goalPos, &v->dest.x, t->pos);
            t->timer2 = 0;
        } else {
            t->goalPosVec = v->dest;
            t->timer2 = 1;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        Enemy_TurnTowardPoint(t, t->goalPos, t->turnSpeed);
        dx = t->goalPos[0] - t->pos[0];
        dz = t->goalPos[2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            if (t->timer2 != 0) {
                Enemy_EnterAction(t, 7, 0);
            } else {
                t->act[2] = 1;
            }
            break;
        }
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
            break;
        }
        if (--t->timer1 <= 0) {
            t->timer1 = 60;
            off[0] = 0.0f;
            off[1] = 110.0f;
            off[2] = 120.0f;
            if (Coll_DoorLockAhead(t, off, t->rot[1], at, normal) == 1) {
                Enemy_EnterAction(t, 1, 0x12);
            }
        }
        break;
    case 3:
        return;
    }
}
