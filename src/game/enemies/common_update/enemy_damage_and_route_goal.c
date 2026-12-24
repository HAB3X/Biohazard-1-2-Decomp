/* BOTH GAMES | game > enemies > common update > enemy_damage_and_route_goal.c */
/* What every enemy shares: taking damage, setting its target by id, and finding its way along a route or straight
 * to its target. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy_update.h"
#include "crow_actions.h"
#include "game_rooms_collision_decls.h"
#include "alpha_hunter_actions.h"
#include "game_setup.h"
#include "enemy_messages_f2_externs.h"
#include "enemy.h"
#include "game.h"
#include "game_rooms_decls.h"

extern u8 gSetTimerByDifficulty[4][8][8];  /* per difficulty and kind: timers to pick from */
void Player_CountHit(DrawObjFull *p);
s32 Enemy_AddKnockDown(Thing *t);
u8 Nav_NeighbourToward(f32 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
void Zone_Trigger(f32 r, f32 *pos, Thing *t, s32 kind);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/enemy_hit_damage_f2.c. */
/* Takes the hit's damage off the enemy's health unless it cannot die. Returns 1 when that kills an enemy this machine
   runs (counted for the player who killed it; one another machine runs stays at 1 health), and 2 when its knock-down
   counter reaches the limit given; 0 otherwise.
   File 1 only. */
s32 Enemy_ApplyHitDamage(Thing *t, void *p, s16 lim) {
    s32 r = 0;
    s32 dead = 0;
    s16 hp = t->hp;

    if (hp != 0x7FFF && hp > 0) {
        t->hp = hp - FIELD(t, s16, 0x138);
        if (hp > 0 && t->hp <= 0) {
            dead = 1;
        }
    } else if (hp < 0) {
        dead = 1;
    }
    if (dead) {
        if (Enemy_IsRunByThisMachine(t)) {
            Player_CountHit(p);
            r = 1;
        } else {
            t->hp = 1;
        }
    }
    if (Enemy_IsRunByThisMachine(t) && t->hp > 0) {
        Enemy_AddKnockDown(t);
        if (t->knockDown >= lim) {
            r = 2;
        }
    }
    return r;
}

/* Makes a player or NPC the enemy's target from one id: bit 7 set is an NPC, otherwise a player.
   File 1 only. */
void Enemy_SetTargetById(Thing *t, u8 who) {
    t->targetIndex = who & ~0x80;
    if (who & 0x80) {
        t->targetIsNpc = 1;
        t->target = &gNpcPool[t->targetIndex % 10];
    } else {
        t->targetIsNpc = 0;
        t->target = &gPlayers[t->targetIndex & 3];
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/enemy_route_goal_f2.c. */
/* Moves the enemy along a route of the given group (any group when it is set to follow any): from the node at its feet
   when restarting, else on to the next node once it is within 50 units of the one it walks to, and tells the other
   players.
   File 1 only. */
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group) {
    s32 g;
    f32 dx;
    f32 dz;

    if (t->always != 0) {
        g = -1;
    } else {
        g = group;
    }
    if (restart == 0) {
        t->nextNode = flGetHierarchySI(t->pos, g);
        t->node = t->nextNode;
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, g, t->rot[1]);
        if (t->nextNode != 0xFF) {
            Enemy_SendChangedMessage(t, 0x38);
        }
    } else {
        dx = (t->goalPos)[0] - t->pos[0];
        dz = (t->goalPos)[2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            t->node = t->nextNode;
            t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, g, t->rot[1]);
            if (t->nextNode != 0xFF && t->scripted != 1) {
                Enemy_SendChangedMessage(t, 0x38);
            }
        }
    }
}

/* Keeps the enemy on its way to its target. Restarting plans a route at once. After that, every fourth frame it checks
   the line to the target: in sight, it walks straight at the target; blocked, it plans a route, and plans on each time
   it is within 50 units of the point it walks to. File 1 tells the other players of a new route; in File 2 a wall
   with flag 0x800 does not block type 45.
   Both games. */
void Enemy_UpdateChaseGoal(Thing *t, s32 restart) {
    s32 hit;
    f32 from[3];
    f32 to[3];
    f32 v[3];
    f32 off[3];
    Thing *p = t->target;
    u8 blocked;
    s32 ray;
    f32 dx;
    f32 dz;

    if (restart == 0) {
        t->lookTimer = 4;
        t->hasGoal = 0;
        t->nextNode = Nav_NextPoint(t->goalPos, p->pos, t->pos);
#ifdef VERSION_F2
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: File 2 still tests
           the new point here but does nothing with it either way. */
        if (t->nextNode != 0xFF) {
            return;
        }
#else
        if (t->nextNode == 0xFF) {
            return;
        }
        if (t->scripted == 1) {
            return;
        }
        Enemy_SendChangedMessage(t, 0x38);
#endif
        return;
    }
    if (--t->lookTimer <= 0) {
        t->lookTimer = 4;
        *(Vec3 *)from = *(Vec3 *)t->pos;
        *(Vec3 *)to = *(Vec3 *)p->pos;
        from[1] += 20.0f;
        to[1] += 20.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 55.0f;
        Actor_RotateVector(t, v, off);
        v[0] = t->pos[0] + off[0];
        v[1] = t->pos[1] + off[1];
        v[2] = t->pos[2] + off[2];
        t->unkC9C = 0;
        Zone_Trigger(50.0f, v, t, 1);
        blocked = 0;
        ray = Coll_IsBlockedOnGrid0(from, to, 0x20FFFF, 0, &hit);
        if (ray == 1) {
            if (get_collision_header_two_bits(hit) != 2) {
#ifdef VERSION_F2
                /* File 2: a wall with flag 0x800 does not block type 45. */
                if (t->kind != 0x2D || !(((u32)(hit & 0xFFFF0000) >> 16) & 0x800)) {
                    blocked = 1;
                }
#else
                blocked = 1;
#endif
            }
        }
        if (blocked || t->unkC9C) {
            if (t->hasGoal) {
                t->hasGoal = 0;
                t->nextNode = Nav_NextPoint(t->goalPos, p->pos, t->pos);
                if (t->nextNode == 0xFF) {
                    return;
                }
#ifndef VERSION_F2
                Enemy_SendChangedMessage(t, 0x38);
#endif
            }
        } else if (t->hasGoal == 0) {
            t->hasGoal = 1;
            t->goalPosVec = *(Vec3 *)p->pos;
        } else {
            t->goalPosVec = *(Vec3 *)p->pos;
        }
    }
    if (t->hasGoal == 0) {
        dx = (t->goalPos)[0] - t->pos[0];
        dz = (t->goalPos)[2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            t->nextNode = Nav_NextPoint(t->goalPos, p->pos, t->pos);
#ifdef VERSION_F2
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: as at the start,
               a test with nothing after it. */
            if (t->nextNode == 0xFF) {
                return;
            }
#else
            if (t->nextNode != 0xFF && t->scripted != 1) {
                Enemy_SendChangedMessage(t, 0x38);
            }
#endif
        }
    }
}

/* The member of an enemy set that enemy.h does not name yet: where on its route of rooms it is. */
typedef struct {
    u8 pad0[0x40];
    s8 routeIndex;
} RouteView;

/* The previous, current and next room along a route. */
typedef struct {
    s8 prev;
    s8 cur;
    s8 next;
} RouteTriple;

void build_previous_current_next_route_node(EnemySet *rec, s8 *ring, s8 at, s8 *out);
s8 *EnemySet_FindRouteList(EnemySet *rec);
s32 Char_FindPosePlace(u8 id, DrawObjFull *o, Vec3 *out, s32 *frame, s32 flag);

#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* When the enemy's route of rooms leads out of the room it is in, gives the door it takes, and the frame and place to
   go through it from, and returns 1; 0 otherwise.
   Written this way so it rebuilds the original exactly; the game plays the same. match: built as -O4,s; the lower
   level adds one instruction before the pose lookup. Both games.
   Games: Both games.
   Versions: Japanese. */
s32 Enemy_FindNextRouteDoorPose(DrawObjFull *o, s8 *edge, s16 *frame, Vec3 *pos) {
    EnemySet *rec = &gEnemySets[o->character];
    s8 *ring;
    s8 next;
    RouteTriple nodes;
    s32 poseFrame;
    Vec3 poseAt;

    ring = EnemySet_FindRouteList(rec);
    if (ring == 0) {
        return 0;
    }
    if (((RouteView *)rec)->routeIndex == 0xFF) {
        return 0;
    }
    build_previous_current_next_route_node(rec, ring, ((RouteView *)rec)->routeIndex, (s8 *)&nodes);
    if (nodes.cur != o->room) {
        return 0;
    }
    if (nodes.cur == nodes.next) {
        return 0;
    }
    if (Room_NextRoomOnRoute(nodes.next, nodes.cur, &next) < 0) {
        return 0;
    }
    if (Char_FindPosePlace(next, o, &poseAt, &poseFrame, 0) == 0) {
        return 0;
    }
    *edge = next;
    *frame = poseFrame;
    *pos = poseAt;
    return 1;
}
#pragma pop

/* Sets the timer of the enemy's set to one of eight values from the table of difficulty and enemy type, picked at
   random.
   Both games. */
void Enemy_StartSetTimerByDifficulty(Thing *t, u8 kind) {
    u8 r = random_number(1) & 7;

    gEnemySetTimer[t->set] = gSetTimerByDifficulty[gGameDifficulty[0] & 3][kind][r];
}
