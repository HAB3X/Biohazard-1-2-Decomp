/* FILE 1 ONLY | game > enemies > zombie > zombie_route_starts_f1.c */
/* Zombie (type 1), File 1 only: the first pieces of several steps: the patrol (Zombie_PatrolStart), walking up to
   something solid (Zombie_ApproachObstacleStart), walking to a mark, waiting at a door (Zombie_WaitAtDoor), walking
   out of a door and returning to the room.

   When the game runs them: each piece runs every frame the zombie is in it (most for one frame only, then the next
   piece); the "Runs" line of each says where. Times: a count set as N / gFrameStep is N 60ths of a second
   (gFrameStep is 2 in normal play, which runs 30 frames a second); a plain count lowered by 1 a frame counts 30 a
   second. Distances are game units. Door states (Switch_GetStatus) are listed in zombie_enemy45_f2.c's top comment.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "zombie_script_f1.h"
#include "thing.h"
#include "ver.h"
#include "vu0.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_zombie_decls.h"
#include "partner_ai.h"
#include "thanatos.h"
#include "game_enemies_zombie_file_types.h"
#include "enums/act_zombie.h"



extern B60 D_0071A054[];
extern S60 D_0071A06E[];

void create_three_model_works();
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
s32 Char_StartDoorOrPose(s32 mode, s32 a, Thing *t);

typedef struct {
    u8 pad0[0x38];
    Vec3 pos;
    u8 pad1[0xBAF - 0x44];
    u8 point;
    u8 pad1b[0xC44 - 0xBB0];
    Vec3 next;
    u8 pad2[0xC9B - 0xC50];
    s8 node;
    u8 pad2b[0xD58 - 0xC9C];
    s8 slot;
    u8 pad3[0xD6C - 0xD59];
    Vec3 goal;
} TableDestView;

s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
void Enemy_EndAction(Thing *t);


void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);

typedef struct {
    u8 pad[0xD62];
    s16 motion;
} RouteMotionView;
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s32 Coll_DoorLockAhead(Thing *t, Vec3 *a, s16 ang, Vec3 *c, Vec3 *b);
extern u8 gFrameStep;
void Actor_StartDoorModelProgram(void *t, u8 model);
typedef struct {
    u8 pad0[0xAD0];
    u8 link;
} LinkViewX;
extern B60 D_0071A073[];

void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_ResetColour(Thing *t);

/* Starts a File 1 zombie's patrol. A zombie that was already patrolling carries straight on (piece 2, in the same
   motion). Otherwise it takes its patrol motion from a table (D_006E5280, by its patrol style and a random column);
   motion 5 starts at once (piece 2), any other first walks in with motion 8 (piece 1). Its route goal is set to the
   first point of its route. You see it set off on its round.
   Runs once, as piece 0 of action 1, step 10 (Zombie_Patrol).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PatrolStart(Thing *t) {
    RouteMotionView *m = (RouteMotionView *)t;
    u16 v;

    if (t->prevAct[0] == 1 && t->prevAct[1] == 0xA) { /* already patrolling: carry straight on (piece 2) */
        t->act[2] = 2;
        Zombie_SetMotionBlend(t, m->motion, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    } else {
        /* its patrol motion from D_006E5280: the row its patrol style (its set's params[1]), the column a random 0 to
           7 that Zombie_SetWait put in timer0; kept at 0xD62 */
        v = D_006E5280[t->timer0 + t->params[1] * 8];
        m->motion = v;
        if ((s16)(s32)v == 5) { /* motion 5 starts at once (piece 2); any other walks in first (motion 8, piece 1) */
            t->act[2] = 2;
            Zombie_SetMotionBlend(t, m->motion, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            t->unkC37 = 0;
        } else {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            t->unkC37 = 1;
        }
    }
    Enemy_UpdateRouteGoal(t, 0, t->unkB9D); /* its first goal on its route (unkB9D: its route group) */
}

/* Starts a File 1 zombie walking up to a door ahead: it looks 150 units ahead, at 110 up; when a door in lock state
   1 is there, the spot 20 units back from it becomes its goal, it keeps the heading to the door and starts motion 5;
   otherwise it ends the action. You see it go up to the door.
   Runs once, as piece 0 of action 1, step 18 (Zombie_ApproachObstacle).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ApproachObstacleStart(Thing *t) {
    Vec3 c;
    Vec3 b;
    Vec3 a;

    t->act[2]++; /* on to the next piece */
    /* look 150 units ahead, 110 up: a door in lock state 1 there (Coll_DoorLockAhead answers a door's lock state)
       becomes its goal, 20 units back from the door's face, and the heading to it is kept in turnStep */
    a.y = 110.0f;
    a.z = 150.0f;
    a.x = 0.0f;
    if (Coll_DoorLockAhead(t, &a, t->rot[1], &c, &b) == 1) {
        Vec3_Scale(&b.x, &b.x, 20.0f);
        Vec3_Add(t->goalPos, &c.x, &b.x);
        t->turnStep = Geom_HeadingTo(t->pos, &c.x);
    } else {
        Enemy_EndAction(t);
        return;
    }
    Zombie_SetMotionBlend(t, 5, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 0; /* not in its walk 8 */
}

/* Starts a scripted File 1 zombie walking to its mark: the point its script's mark list gives (gZombieMarks, for the
   current stage unkD58 and point) becomes its goal; it heads straight there, or for the next route point when a
   wall is in the way, and starts walking (motion 8). With no script stage (unkD58 below 0) it ends the action. You
   see it walk to a set place.
   Runs once, as piece 0 of action 1, step 21 (Zombie_WalkToMark).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkToMarkStart(Thing *t) {
    TableDestView *v = (TableDestView *)t;
    ZombieMark *r;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++; /* on to the next piece */
    if (v->slot < 0) {
        Enemy_EndAction(t);
        return;
    }
    r = gZombieMarks[v->slot];
    v->goal.x = r[v->point].x;
    v->goal.y = r[v->point].y;
    v->goal.z = r[v->point].z;
    /* a wall between it and the mark (on a line 20 units up; 0x20FFFF: the kinds of wall it tests): head for the
       next route point on the way round, else straight for the mark */
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    Zombie_SetMotionBlend(t, 8, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 1; /* in its walk 8 */
}

/* A File 1 zombie stands at a door and checks it each frame. The way open (door state 1 or 6): it walks through
   (motion 8, piece 3) for 2 seconds while the door's switch moves (Switch_SetUpFromZone). An ordinary door (4): the
   door opens and it stands a second (motion 0, piece 5). A door it waits at (5): it keeps waiting. Any other state
   (shut) changes nothing. Nothing can hit it once it goes on. You see it wait at the door, then go through.
   Runs every frame it is in action 7, step 0 (Zombie_GoThroughDoor), piece 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitAtDoor(Thing *t) {
    t->moveFlags = 0xC; /* nothing hits it, its motion moves it */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus((u8)t->doorId)) {
    case 1: /* the way is open: walk through (piece 3) for 2 seconds as the door's switch moves */
    case 6:
        t->act[2] = 3;
        FIELD(t, u8, 0xD7A) = 1; /* the byte at 0xD7A (not known yet) */
        t->timer1 = 0x78 / gFrameStep;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Switch_SetUpFromZone(t, ((LinkViewX *)t)->link);
        break;
    case 4: /* an ordinary door: it opens (the door model moves) while the zombie stands a second (piece 5) */
        t->act[2] = 5;
        FIELD(t, u8, 0xD7A) = 1;
        t->timer1 = 0x1E;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Actor_StartDoorModelProgram(t, (u8)t->doorModel);
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 5: /* a door it waits at: try again next frame */
        break;
    }
}

/* Starts a File 1 zombie walking out of a door into the room: it is drawn (its model tinted again if its set says
   so), the door opens, it is put on the door's spot facing in, and it walks in the motion for the slope it stands on
   (0xC uphill, 0xE downhill, 8 flat, noted at 0xD7C) for one of eight walk-out times. Then the next piece. You see
   it come out of the doorway.
   Runs once, as piece 0 of action 7, step 5 (Zombie_WalkOutOfDoor).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkOutOfDoorStart(Thing *t) {
    s8 dir;

    t->act[2]++; /* on to the next piece */
    t->visible = 1; /* drawn */
    if (gEnemySets[t->set].dead & 8) { /* its set's tint mark: tint its model as when it was hit */
        create_three_model_works(t, 3);
    }
    /* the door opens; door numbers 0x10 and up are doors to other rooms, so less 0x10 is that door's number */
    Char_StartDoorOrPose(2, (D_0071A054[t->set].v - 0x10) & 0xFF, t);
    t->rot[1] = t->standHeading;
    *(Vec3 *)t->pos = FIELD(t, Vec3, 0xABC); /* the door's spot (standPos) */
    /* the walk for the slope it stands on, noted at 0xD7C: 1 uphill (motion 0xC), 2 downhill (0xE), 0 flat (8) */
    dir = t->unkD45;
    if (dir == 1) {
        FIELD(t, u8, 0xD7C) = 1;
        Zombie_SetMotionBlend(t, 0xC, 0);
    } else if (dir == -1) {
        FIELD(t, u8, 0xD7C) = 2;
        Zombie_SetMotionBlend(t, 0xE, 0);
    } else {
        FIELD(t, u8, 0xD7C) = 0;
        Zombie_SetMotionBlend(t, 8, 0);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->timer1 = D_006E56E0[D_0071A06E[t->set].v]; /* one of eight walk-out times, by its set's halfword at 0x3E */
}

/* The start of a File 1 zombie's return to a room. Piece 0: hidden, it takes its set's door to come in by and a
   walk-in time, comes back into play with its colour reset (the other players are told, event 0x1E), and a scripted
   zombie (kind 1) starts its script again from the top. Piece 1: after 10 frames (a third of a second), still hidden,
   it comes in by the door linked to its room (action 7, step 6, Zombie_ComeInLinkedDoor). Nothing can hit it.
   Runs every frame it is in action 10 (coming back), step 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ReturnToRoomStart(Thing *t) {

    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0: /* piece 0: hidden; its door and walk-in time from its set; back in play, the others told */
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        t->visible = 0; /* not drawn */
        D_0071A054[t->set].v = D_0071A073[t->set].v; /* its door (set byte 0x24) from byte 0x43 */
        D_0071A06E[t->set].v = gEnemySets[t->set].startDelay % 8; /* its walk-in time row (0 to 7) */
        t->timer1 = 0xA; /* 10 frames, a third of a second */
        Zombie_SetMotion(t, 0, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Enemy_ClearAndSendEvent(t, 1); /* no longer hidden; goal at the node it stands in; event 0x1E to the others */
        if (t->unk4 == 1) { /* a scripted zombie starts its script again from the top */
            t->unkD58 = 0;
            gEnemySets[t->set].scriptStep = 0;
        }
        Enemy_ResetColour(t);
        break;
    case 1: /* piece 1: still hidden, wait, then come in by the linked door (action 7, step 6) */
        t->visible = 0; /* not drawn */
        if (--t->timer1 <= 0) {
            t->act[0] = ZOMBIE_ACT_USE_DOOR;
            t->act[1] = 6;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
