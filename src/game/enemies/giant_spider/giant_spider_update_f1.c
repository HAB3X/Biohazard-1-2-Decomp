/* FILE 1 ONLY | game > enemies > giant spider > giant_spider_update_f1.c */
/* The giant spider, File 1: its frame.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"
#include "enemy.h"
#include "game.h"
#include "options.h"
#include "vu0.h"
#include "giant_spider_update_f1_decls.h"
#include "enums/act_giant_spider.h"


/* Runs the giant spider for one frame.

   What the player sees: the spider walks on the floor, the walls or the ceiling, attacks, is knocked about or dies, by
   its action.
   When the game runs it: once a frame for each giant spider in the room.
   In: t, the spider. Its "posture" says where it clings: 0 floor, 1 wall, 2 ceiling. Out: nothing.
   Name: worked out from what it does.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_Update(Thing *t) {
    SpiderWork *sp = (SpiderWork *)t;
    Thing *target;
    s32 result;

    /* Keep the floor's height. On the first frame after set-up, note the ceiling's height; a ceiling spider starts
       there. */
    sp->floorY = t->floorY;
    if (t->prevAct[0] == 0 && t->act[0] != 0) {
        sp->ceiling = D_0047092C[0]; /* the room's ceiling height */
        if (t->posture == 2) {
            t->pos[1] = sp->ceiling;
        }
    }
    /* Keep last frame's place and turn, and start the frame's flags fresh. */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(SpiderRot4 *)t->prevRot = *(SpiderRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    /* How far and which way its target is. */
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, (ActorHead *)target);
        t->targetAngle = (s16)GiantSpider_GetYawToPoint(t, target->pos) - t->rot[1];
    }
    Enemy_DecayKnockDown(t); /* wear off the build-up toward a knock-down */
    /* Its rest after an attack (timer3) counts down. */
    if (t->timer3 > 0) {
        t->timer3--;
    }
    /* Hit this frame: answer it; (online) tell the other players. */
    if (t->hitPending != 0) {
        result = Spider_TakeHit(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                GiantSpider_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    /* A dead spider: partners ignore it. */
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture; /* last frame's posture (unkC29) */
    D_006FD0C0[t->act[0]](t); /* run the current action, from its action table */
    /* Move by what the animation says, unless the action asked not to. */
    if (t->skipRootMotion == 0) {
        GiantSpider_MoveByMotion(t);
    } else {
        memset(sp->vel, 0, sizeof(sp->vel));
    }
    /* On a wall nothing can hit it this frame. Its body sphere depends on whether it is on the floor. */
    if (t->posture == 1) {
        t->moveFlags |= 4; /* for this frame: nothing can hit it */
    }
    if (t->posture == 0) {
        *(Vec4f *)t->sphere = *(Vec4f *)D_0023B0F0[0]; /* its body size on the floor */
    } else {
        *(Vec4f *)t->sphere = *(Vec4f *)D_0023B0F4[0]; /* its body size on a wall or ceiling */
    }
    Spider_TiltToFloor(t); /* tilt its body to the floor's slope */
    Enemy_AddToHittableList(t); /* put it on this frame's list of things that can be hit */
    Enemy_RunKnockbacks(t, D_006FD148, sp->slots); /* shake from blows (D_006FD148: its knockback shapes) */
    if (t->posture != 0) {
        t->noFloor = 1; /* it is not put on the floor */
    }
    /* While it walks (action "move", steps 1 and 4): from the floor or ceiling, turn onto a wall it meets; on a wall,
       follow the edge of the surface. */
    if (t->act[0] == GIANT_SPIDER_ACT_MOVE && (t->act[1] == 1 || t->act[1] == 4) && t->act[2] != 0) {
        switch (t->posture) {
        case 0:
            GiantSpider_TurnOntoWall(t);
            break;
        case 1:
            GiantSpider_FollowSurfaceEdge(t);
            break;
        case 2:
            GiantSpider_TurnOntoWall(t);
            break;
        }
    }
    /* Never above the ceiling; on a wall, stay 100 game units inside the floor and the ceiling. */
    if (t->posture == 2 && !(t->pos[1] <= sp->ceiling)) {
        t->pos[1] = sp->ceiling;
    }
    if (t->act[1] != 7) {
        if (t->posture == 1) {
            f32 y;
            if (t->pos[1] < (y = 100.0f + sp->floorY)) {
                t->pos[1] = y;
            } else if (!(t->pos[1] <= (y = sp->ceiling - 100.0f))) {
                t->pos[1] = y;
            }
        }
        GiantSpider_ApplyMovement(t);
    }
    Enemy_SendChangedMessage(t, t->tellOthers); /* (online) tell the other players if the action changed */
    /* The test does nothing either way. */
    if (is_session_submode_1_or_2() == 1) {
        return;
    }
}
