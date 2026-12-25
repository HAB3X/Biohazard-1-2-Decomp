/* FILE 2 ONLY | game > enemies > zombie > zombie_obstacle_f2.c */
/* Zombie (type 1).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "thing.h"
#include "common.h"
#include "world_state.h"
#include "zonerec.h"
#include "reloc_record.h"
#include "enemy_set_routes.h"
#include "gamma_hunter_f1.h"
#include "shared_decls.h"
#include "game_enemies_types.h"
#include "game_enemies_zombie_types.h"
#include "gamma_hunter.h"
#include "game_enemies_zombie_decls.h"
#include "avatar_scene_f1_decls.h"

f32 Math_SafeSqrt(f32 x);

s32 probe_rotated_offset_against_grid(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);


typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0x38 - 0xB];
    V3 pos;
    u8 pad44[0xC55 - 0x44];
    u8 flag;
    u8 padC38[0xC60 - 0xC56];
    V3 route;
    u8 padC50[0xCB6 - 0xC6C];
    u8 prevNode;
    u8 node;
    u8 padC9C[0xD84 - 0xCB8];
    V3 dest;
} ObstacleRouteView;

/* Starts walking to the destination: the route point is the destination itself when the straight line is clear, else
   the next navigation point. */
void Zombie_GoAroundObstacleStart(Thing *t);



/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original leaves a second
   pointer in a1 when it calls flvecRotY, so this file declares it with one more argument and keeps its own
   declarations of the maths functions instead of including vu0.h. */
void flvecRotY(f32 angle, f32 *dst, f32 *src);


void Enemy_EnterAction(Thing *t, s32 act,
    s32 step);
void Enemy_StartAction1ByOnline(Thing *t);
s32 Enemy_TurnYawLimited(Actor *t, s32 error, s32 step);
extern Row60 D_0071A073[];

/* Where File 2 keeps the relocation try count. */
typedef struct {
    u8 pad0[0xD93];
    u8 tries; /* 0xD93 */
} EnemyF2Tries;

typedef struct {
    u8 pad0[0x10];
    s16 publishTimer;
    u8 pad12[0x115 - 0x12];
    u8 unk115;
    u8 pad116[0xAB8 - 0x116];
    u8 unkAB8;
    u8 unkAB9;
    u8 padABA[0xAC8 - 0xABA];
    s32 heading;
    u8 padACC[0xBB0 - 0xACC];
    u8 slot;
    u8 padB99[0xC9E - 0xBB1];
    s8 unkC82;
    u8 padC83[0xD60 - 0xC9F];
    f32 anchor[3];
} ObstaclePoseActor;


extern PlayerRow D_0071A054[];
void Char_StartDoorOrPose(u8 a, s32 b, Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);
s32 Switch_GetStatus(s32 id);

/* File 2 only. */
/* Action 1, step 17, piece 0: checks whether the straight way to its destination is blocked; if it is, it
   picks the next point on the way round, then starts walking.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_GoAroundObstacleStart(Thing *t) {
    ObstacleRouteView *v = (ObstacleRouteView *)t;
    s32 blocked;
    V3 hit;
    V3 normal;
    V3 off;
    V3 from;
    V3 to;
    f32 dx;
    f32 dz;
    s16 ang;

    v->step++;
    from = v->pos;
    to = v->dest;
    from.v[1] += 20.0f;
    to.v[1] += 20.0f;
    dx = to.v[0] - from.v[0];
    dz = to.v[2] - from.v[2];
    off.v[2] = Math_SafeSqrt(dx * dx + dz * dz);
    off.v[0] = 0.0f;
    off.v[1] = 20.0f;
    ang = Geom_HeadingTo(from.v, to.v);
    if (probe_rotated_offset_against_grid(t, off.v, ang, hit.v, normal.v) == 1 ||
        Coll_IsBlockedOnGrid0(from.v, to.v, 0x20FFFF, 0, &blocked) != 1) {
        v->route = v->dest;
    } else {
        v->prevNode = v->node;
        v->node = Nav_NextPoint(v->route.v, v->dest.v, v->pos.v);
    }
    Zombie_SetMotionBlend(t, 3, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    v->flag = 1;
}

/* Snaps the actor to a spot beside its target while its animation plays, then starts motion 0x2E.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StayBesideTarget(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_00726A90;

    flvecRotY(kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x2E, 0);
    }
}

/* Snaps the actor to a spot beside its target while its animation plays, then starts motion 0x2E.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StayBesideTargetB(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_00726AE0;

    flvecRotY(kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x2E, 0);
    }
}

/* Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1C.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnGrabSettle(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (!(t->layers[0].frame < 12.0f)) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x1C, 0);
    }
}

/* Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1A.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAttackSettle(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (!(t->layers[0].frame < 12.0f)) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x1A, 0);
    }
}

/* Steps the animation and turns the actor toward its saved facing, moving on when the turn is done.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAttackFace(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (Enemy_TurnYawLimited(&t->actor, (s16)(t->timer2 - t->rot[1]), 0x800) != 0) {
        t->act[2]++; /* on to the next piece */
    }
}

/* When the animation reaches its end, sets the actor's stop bit and picks its next action for the session mode.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAttackEnd(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->parts[33] |= 1;
        Enemy_StartAction1ByOnline(t);
    }
}

/* Steps the animation at 1.5 speed and turns the actor toward its saved facing, moving on when the turn is done.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnToSavedFacingFast(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.5f); /* move the animation on by one frame */
    if (Enemy_TurnYawLimited(&t->actor, (s16)(t->timer2 - t->rot[1]), 0x800) != 0) {
        t->act[2]++; /* on to the next piece */
    }
}

/* When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and picks its next action for
   the session mode.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_FinishMotionFast(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        Enemy_StartAction1ByOnline(t);
    }
}

/* File 2's Zombie_GetUpNoBlend: gets up in motion 0x14 without blending (its set's timer entry cleared to 0xFF) and
   goes back to idling (action 1, step 0); on a slope the pushes on it fade from frame 90.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_GetUpNoBlendF2(Thing *t) {
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        Zombie_SetMotion(t, 0x14, 0);
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->posture = 0;
            Enemy_EnterAction(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].frame <= 90.0f)) {
            Zombie_DecayPushes(t);
        }
        break;
    }
}

/* Flags the actor as relocating and hides it; when its roster row has no owner (0xFF) it looks up the room
   relocation record, restores position, heading and health from it and enters action 0xA with the record's state.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_RespawnAtRoomPoint(Thing *t) {
    RelocRecord *r;

    t->moveFlags |= 1; /* for this frame: walls do not stop it */
    t->visible = 0; /* not drawn */
    if (gEnemySetTimer[t->set] == 0xFF) {
        r = (RelocRecord *)Epp_LookUpRespawnPoint(t->room, gWorldState.roomVariant[t->room],
                t->params[9]);
        if (r != NULL) {
            gEnemySets[t->set].dead = 0;
            D_0071A073[t->set].v = r->unk1;
            t->pos[0] = r->pos[0];
            t->pos[1] = r->pos[1];
            t->pos[2] = r->pos[2];
            t->rot[1] = r->yaw;
            t->hp = t->maxHp;
            ((EnemyF2Tries *)t)->tries = 0;
            t->noFloor = 1; /* it is not put on the floor */
            Enemy_EnterAction(t, 0xA, r->state);
        }
    }
}

/* File 2's Zombie_GetUpBlend: gets up in motion 0x14 with blending (its set's timer entry cleared to 0xFF) and goes
   back to idling (action 1, step 0); on a slope the pushes on it fade from frame 90.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_GetUpBlendF2(Thing *t) {
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        Zombie_SetMotionBlend(t, 0x14, 0);
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->posture = 0;
            Enemy_EnterAction(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].frame <= 90.0f)) {
            Zombie_DecayPushes(t);
        }
        break;
    }
}

/* Holds the interaction pose, republishes the record every 60 frames and moves on when the interaction ends.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitInDoorway(Thing *t) {
    ObstaclePoseActor *actor = (ObstaclePoseActor *)t;
    s32 status;
    s16 left;

    actor->unkC82 = 1;
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    actor->unkAB8 = 0;
    actor->unkAB9 = 0;
    Char_StartDoorOrPose(1, *(u8 *)&D_0071A054[actor->slot], t);
    t->rot[1] = actor->heading;
    *(Vec3 *)t->pos = *(Vec3 *)actor->anchor;
    if (actor->publishTimer >= 0x3D) {
        actor->publishTimer = 0x3C;
    }
    left = actor->publishTimer - 1;
    actor->publishTimer = left;
    if (left <= 0) {
        actor->publishTimer = 0x3C;
        Enemy_SendChangedMessage(t, 0x22);
    }
    status = Switch_GetStatus(
        *(u8 *)&D_0071A054[actor->slot]);
    if (status == 1 || status == 6 || status == 5) {
        t->act[2]++; /* on to the next piece */
        actor->unk115 |= 1;
        Zombie_SetMotionBlend(t, 0x34, 0);
        return;
    }
    if (actor->unkAB8 != 0) {
        switch (actor->unkAB9) {
        case 7:
            t->act[2]++; /* on to the next piece */
            actor->unk115 |= 1;
            Zombie_SetMotionBlend(t, 0x34, 0);
            break;
        }
    }
}
