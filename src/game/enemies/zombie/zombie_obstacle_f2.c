/* FILE 2 ONLY | game > enemies > zombie > zombie_obstacle_f2.c */
/* Zombie (type 1), File 2: going round an obstacle, staying beside a player after a grab, the turn-and-attack and
   turn-and-swipe pieces, its get-ups, coming back at a room's respawn point, and waiting in a doorway.

   When the game runs them: each piece runs every frame the zombie is in it; the "Runs" line of each says where.
   Times: a plain count lowered by 1 a frame counts 30 a second. Distances are game units; angles 0x10000 a full turn.
   The contact flag (bit 0 of contactFlags, parts[33]) off lets its blows touch a player; on, they touch no one.
   Door states (Switch_GetStatus) are listed in zombie_enemy45_f2.c's top comment.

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

s32 Coll_DoorLockAhead(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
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



/* Code note: flvecRotY is declared here with one more value than it takes (the original passes a second copy of the
   vector's address), so this file keeps its own declarations of the maths functions instead of vu0.h's, and the
   original rebuilds exactly. */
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

/* Starts a File 2 zombie walking (motion 3) round an obstacle to its destination. It heads straight for the
   destination when nothing blocks the line, or when what is in the way is a door in lock state 1 (Coll_DoorLockAhead
   answers a door's lock state; state 1 is one it can open); when a wall blocks it, it heads for the next route point
   on the way round. Then the next piece.
   Runs once, as piece 0 of action 1, step 17 (row 0 of D_00249D80, zombie_step_pairs_f2.c).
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

    v->step++; /* on to the next piece */
    /* the line from its feet to the destination, both raised 20 units */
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
    /* a door in lock state 1, or a clear line (0x20FFFF: the kinds of wall it tests): straight for it */
    if (Coll_DoorLockAhead(t, off.v, ang, hit.v, normal.v) == 1 ||
        Coll_IsBlockedOnGrid0(from.v, to.v, 0x20FFFF, 0, &blocked) != 1) {
        v->route = v->dest;
    } else {
        v->prevNode = v->node;
        v->node = Nav_NextPoint(v->route.v, v->dest.v, v->pos.v);
    }
    Zombie_SetMotionBlend(t, 3, 0); /* its walk */
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    v->flag = 1; /* unkC37: it is walking */
}

/* The end of a File 2 zombie's first kind of grab, after it let go: it is kept 14 units in front of the player
   (D_00726A90, turned the way it faces) while its let-go motion plays, then starts motion 0x2E and goes to piece 6
   (Zombie_ShakenOffStep). You see it stagger back from you.
   Runs every frame it is in action 2, step 0 (its first hold), piece 7.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StayBesideTarget(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_00726A90;

    flvecRotY(kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x2E, 0);
    }
}

/* The same as Zombie_StayBesideTarget for the second kind of grab: its own offset table (D_00726AE0, also 14 units
   in front of the player), then motion 0x2E and piece 6 (Zombie_SecondGrabRelease).
   Runs every frame it is in action 2, step 1 (Zombie_SecondGrab), piece 7.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StayBesideTargetB(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_00726AE0;

    flvecRotY(kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x2E, 0);
    }
}

/* In a File 2 zombie's half-turn grab, after it swings round: at frame 12 of its motion (0.4 seconds in) it starts
   its reach (motion 0x1C) and goes on to the next piece (Zombie_TurnGrabReach). You see it lunge for you.
   Runs every frame it is in action 2, step 6 (Zombie_HalfTurnGrab), piece 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnGrabSettle(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (!(t->layers[0].frame < 12.0f)) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x1C, 0);
    }
}

/* In a File 2 zombie's turn-and-attack, after it swings round: at frame 12 of its motion (0.4 seconds in) it starts
   its attack (motion 0x1A) and goes on to the next piece (Zombie_TurnAttackFace). You see it strike.
   Runs every frame it is in action 2, step 9 (Zombie_TurnAttack), piece 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAttackSettle(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (!(t->layers[0].frame < 12.0f)) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x1A, 0);
    }
}

/* In a File 2 zombie's turn-and-attack, as it strikes: it turns toward the target's heading kept in timer2 by
   Zombie_TurnAttackStart, at most 0x800 (1/32 of a turn) a frame; facing it, it goes on to the next piece.
   Runs every frame it is in action 2, step 9 (Zombie_TurnAttack), piece 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAttackFace(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (Enemy_TurnYawLimited(&t->actor, (s16)(t->timer2 - t->rot[1]), 0x800) != 0) {
        t->act[2]++; /* on to the next piece */
    }
}

/* The end of a File 2 zombie's turn-and-attack: when its motion ends its contact goes off and it goes back to moving
   about (Enemy_StartAction1ByOnline, still in assembly, picks the step).
   Runs every frame it is in action 2, step 9 (Zombie_TurnAttack), piece 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAttackEnd(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->parts[33] |= 1; /* contact off */
        Enemy_StartAction1ByOnline(t);
    }
}

/* In a File 2 zombie's turn-and-swipe, as it swipes: its motion plays at 1.5 times normal speed and it turns toward
   the target's heading kept in timer2, at most 0x800 (1/32 of a turn) a frame; facing it, the next piece.
   Runs every frame it is in action 2, step 12 (f2_func_0067C1A0), piece 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnToSavedFacingFast(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.5f); /* 1.5 times normal speed */
    if (Enemy_TurnYawLimited(&t->actor, (s16)(t->timer2 - t->rot[1]), 0x800) != 0) {
        t->act[2]++; /* on to the next piece */
    }
}

/* The end of a File 2 zombie's turn-and-swipe: its motion plays at 1.5 times normal speed; when it ends its contact
   goes off and it goes back to moving about (Enemy_StartAction1ByOnline, still in assembly, picks the step).
   Runs every frame it is in action 2, step 12 (f2_func_0067C1A0), piece 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_FinishMotionFast(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.5f) > 0) {
        t->parts[33] |= 1; /* contact off */
        Enemy_StartAction1ByOnline(t);
    }
}

/* File 2's Zombie_GetUpNoBlend: a zombie gets up in its get-up motion 0x14, cutting straight to it (no blend from the
   motion before), and goes back to idling (action 1, step 0) when it ends. Its set's timer slot is freed (0xFF) and
   its knockDown byte cleared; on a slope its tilt (its two pushes, the turn of its front and back halves) eases
   back from frame 90 (3 seconds in). Nothing can hit it as it rises. You see it get up off the floor.
   Runs every frame it is in action 4 (down), step 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_GetUpNoBlendF2(Thing *t) {
    t->moveFlags = 4; /* nothing can hit it */
    switch (t->act[2]) {
    case 0: /* piece 0: start the get-up, free its set's timer slot */
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        Zombie_SetMotion(t, 0x14, 0);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        break;
    case 1: /* piece 1: rise; on a slope ease the tilt from frame 90 */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->posture = 0;
            Enemy_EnterAction(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].frame <= 90.0f)) {
            Zombie_DecayPushes(t);
        }
        break;
    }
}

/* A dead File 2 zombie that will come back waits, hidden (and walls do not stop it this frame), until its enemy
   set's timer slot is free (gEnemySetTimer 0xFF, the same test File 1's Zombie_Reappear calls "its slot is free").
   Then it looks up the room's respawn point for it (Epp_LookUpRespawnPoint, by room, the room's variant and its
   set's params[9]); when there is one it is alive again (its set's dead byte cleared), takes the point's door to come
   in by (set byte 0x43), place, heading and full health, its relocation tries go back to 0, and it comes back into
   the room (action 10) at the step the point gives. You later see it walk back in.
   Runs every frame it is in action 4, step 10 or 11 (Zombie_RunWaitStepA / B), piece 3.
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

/* File 2's Zombie_GetUpBlend: the same as Zombie_GetUpNoBlendF2, but the get-up motion 0x14 blends in from the motion
   before: the zombie rises, its set's timer slot is freed (0xFF), its knockDown byte cleared, its tilt on a slope
   eases back from frame 90 (3 seconds in), and it idles (action 1, step 0) when the motion ends. Nothing can hit it
   as it rises. You see it get up off the floor.
   Runs every frame it is in action 4 (down), step 12.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_GetUpBlendF2(Thing *t) {
    t->moveFlags = 4; /* nothing can hit it */
    switch (t->act[2]) {
    case 0: /* piece 0: start the get-up, free its set's timer slot */
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        Zombie_SetMotionBlend(t, 0x14, 0);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        break;
    case 1: /* piece 1: rise; on a slope ease the tilt from frame 90 */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->posture = 0;
            Enemy_EnterAction(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].frame <= 90.0f)) {
            Zombie_DecayPushes(t);
        }
        break;
    }
}

/* A File 2 zombie waits in a doorway it is coming in by: it is held at its door spot (the door's place and heading),
   its door request is cleared each frame, and every 60 frames (2 seconds) the other players are told where it is
   (event 0x22). When the door's way opens (door state 1 or 6) or it is a door it waits at (5), or a door request of
   kind 7 comes, its contact goes off and it starts motion 0x34 and goes on to the next piece. You see it stand in
   the doorway, then come in.
   Runs every frame it is in action 7, step 4 (Zombie_ComeInByDoor), piece 9.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitInDoorway(Thing *t) {
    ObstaclePoseActor *actor = (ObstaclePoseActor *)t;
    s32 status;
    s16 left;

    actor->unkC82 = 1; /* the byte at 0xC82 (not known yet) */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    actor->unkAB8 = 0; /* no door request (0xAB8 whether there is one, 0xAB9 its kind) */
    actor->unkAB9 = 0;
    Char_StartDoorOrPose(1, *(u8 *)&D_0071A054[actor->slot], t); /* its set's door: may set a door request */
    t->rot[1] = actor->heading;
    *(Vec3 *)t->pos = *(Vec3 *)actor->anchor; /* its door spot (0xD60) */
    if (actor->publishTimer >= 0x3D) { /* the count (timer at 0x10) is kept at 60 frames or less */
        actor->publishTimer = 0x3C;
    }
    left = actor->publishTimer - 1;
    actor->publishTimer = left;
    if (left <= 0) { /* every 60 frames, 2 seconds: (online) tell the others with event 0x22 */
        actor->publishTimer = 0x3C;
        Enemy_SendChangedMessage(t, 0x22);
    }
    status = Switch_GetStatus(
        *(u8 *)&D_0071A054[actor->slot]);
    if (status == 1 || status == 6 || status == 5) { /* open, or a door it waits at: go on */
        t->act[2]++; /* on to the next piece */
        actor->unk115 |= 1; /* contact off */
        Zombie_SetMotionBlend(t, 0x34, 0);
        return;
    }
    if (actor->unkAB8 != 0) { /* a door request came: kind 7 lets it go on */
        switch (actor->unkAB9) {
        case 7:
            t->act[2]++; /* on to the next piece */
            actor->unk115 |= 1; /* contact off */
            Zombie_SetMotionBlend(t, 0x34, 0);
            break;
        }
    }
}
