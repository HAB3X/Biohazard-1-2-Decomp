/* FILE 1 ONLY | game > enemies > zombie > zombie_route_starts_f1.c */
/* Zombie (type 1), File 1 only: the first pieces of several steps: the patrol (Zombie_PatrolStart), walking up to
   something solid (Zombie_ApproachObstacleStart), walking to a mark, waiting at a door (Zombie_WaitAtDoor), walking
   out of a door and returning to the room.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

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
s32 probe_rotated_offset_against_grid(Thing *t, Vec3 *a, s16 ang, Vec3 *c, Vec3 *b);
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

/* Action 1, step 10, piece 0: picks its next motion from a table and starts it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_PatrolStart(Thing *t) {
    RouteMotionView *m = (RouteMotionView *)t;
    u16 v;

    if (t->prevAct[0] == 1 && t->prevAct[1] == 0xA) {
        t->act[2] = 2;
        Zombie_SetMotionBlend(t, m->motion, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    } else {
        v = D_006E5280[t->timer0 + t->params[1] * 8];
        m->motion = v;
        if ((s16)(s32)v == 5) {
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
    Enemy_UpdateRouteGoal(t, 0, t->unkB9D);
}

/* Action 1, step 18, piece 0: probes ahead; when it finds something solid it records that spot as its goal and
   turns toward it, otherwise it picks what to do next.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ApproachObstacleStart(Thing *t) {
    Vec3 c;
    Vec3 b;
    Vec3 a;

    t->act[2]++; /* on to the next piece */
    a.y = 110.0f;
    a.z = 150.0f;
    a.x = 0.0f;
    if (probe_rotated_offset_against_grid(t, &a, t->rot[1], &c, &b) == 1) {
        Vec3_Scale(&b.x, &b.x, 20.0f);
        Vec3_Add(t->goalPos, &c.x, &b.x);
        t->turnStep = Geom_HeadingTo(t->pos, &c.x);
    } else {
        Enemy_EndAction(t);
        return;
    }
    Zombie_SetMotionBlend(t, 5, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 0;
}

/* Takes the next point of the zombie's route table as its goal, checks the path and starts the walking motion.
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
    t->unkC37 = 1;
}

/* Action 7, waiting at a door: runs its motion and, by what the door is doing, starts the matching reaction.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitAtDoor(Thing *t) {
    t->moveFlags = 0xC;
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus((u8)t->doorId)) {
    case 1:
    case 6:
        t->act[2] = 3;
        FIELD(t, u8, 0xD7A) = 1;
        t->timer1 = 0x78 / gFrameStep;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Zombie_SetMotionBlend(t, 8, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Switch_SetUpFromZone(t, ((LinkViewX *)t)->link);
        break;
    case 4:
        t->act[2] = 5;
        FIELD(t, u8, 0xD7A) = 1;
        t->timer1 = 0x1E;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Actor_StartDoorModelProgram(t, (u8)t->doorModel);
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 5:
        break;
    }
}

/* Action 7: shows the zombie at its saved place and starts the walking motion for its slope.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkOutOfDoorStart(Thing *t) {
    s8 dir;

    t->act[2]++; /* on to the next piece */
    t->visible = 1; /* drawn */
    if (gEnemySets[t->set].dead & 8) {
        create_three_model_works(t, 3);
    }
    Char_StartDoorOrPose(2, (D_0071A054[t->set].v - 0x10) & 0xFF, t);
    t->rot[1] = t->standHeading;
    *(Vec3 *)t->pos = FIELD(t, Vec3, 0xABC);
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
    t->timer1 = D_006E56E0[D_0071A06E[t->set].v];
}

/* Hides the zombie, puts its colour back to opaque white, and after 10 frames starts action 7, step 6.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ReturnToRoomStart(Thing *t) {

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        t->visible = 0; /* not drawn */
        D_0071A054[t->set].v = D_0071A073[t->set].v;
        D_0071A06E[t->set].v = gEnemySets[t->set].startDelay % 8;
        t->timer1 = 0xA;
        Zombie_SetMotion(t, 0, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Enemy_ClearAndSendEvent(t, 1);
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            gEnemySets[t->set].scriptStep = 0;
        }
        Enemy_ResetColour(t);
        break;
    case 1:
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
