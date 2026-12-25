/* BOTH GAMES | game > enemies > common update > enemy_damage_and_route_goal.c */
/* What every enemy shares: taking damage, setting its target from one number, finding its way along a route or
   straight to its target, finding the door its route of rooms leads through, and starting its set's timer.

   Games: Both games.
   Versions: Japanese. */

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
/* Takes a hit's damage off the enemy's health.

   When the game runs it: from each enemy type's hit answer.
   In: t, the enemy; p, the player who hit it; lim, the knock-down count at which it falls over. Out: 1 when this hit
   killed an enemy this machine runs (the kill is counted for the player); 2 when it is still alive and its knock-down
   count has reached lim; else 0.

   An enemy that cannot die (health 32767, the highest) loses nothing. An enemy whose health is already below 0 counts
   as killed again (answer 1). When another machine runs the enemy, a hit that would kill it leaves it at 1 health:
   the machine that runs it decides. Only the machine that runs it adds to its knock-down count.

   You see the enemy flinch, fall or die by what it answers.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in enemy_hit_damage_f2.c, which also tells the other players of the kill.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Makes a player or NPC the enemy's target from one number: a number of 128 or more is an NPC (the number less 128,
   0 to 9), a smaller one a player (0 to 3).

   Runs when a message or script names an enemy's target.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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
/* Keeps an enemy walking along a route of the given group (any group when it is set to follow any).

   With restart 0 it plans afresh: it starts from the route point at its feet, picks the next one toward its goal and
   sends it to the other players (message 56), even for an enemy a script moves. Otherwise, once it is within 50 game
   units of the point it walks to, it picks the next one and sends it too, except for an enemy a script moves.

   Runs every frame an enemy walks a route; you see it walk from point to point. Distances are game units.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in enemy_route_goal_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Keeps an enemy on its way to its target: straight at it when it can see it, else along a route round what is in the
   way.

   When the game runs it: every frame an enemy chases.
   In: t, the enemy; restart, 0 to plan afresh. Out: nothing (its goal point and route point change).

   Steps:
   - restart: plan a route at once, look again in 4 frames; File 1 sends the new point (message 56) unless a script
     moves the enemy;
   - every fourth frame: look along the line to the target, at 20 units up. It also sets off zones of kind 1 within
     50 units of the point 55 units in front of it. When a wall blocks the line (or a zone says so), plan a route if it
     was walking straight; when nothing blocks it, walk straight at the target. Walls of one kind (kind 2 in the
     collision data) never block the line;
   - on a route: once within 50 units of the point it walks to, plan on.

   You see the enemy come straight at you, or go round a wall. Distances are game units.
   Name: worked out from what it does.

   How the games differ: File 1 sends each new route point to the other players; File 2 does not. In File 2 walls with
   one more mark (0x800 in the collision data) do not block type 45, a File 2 zombie kind.

   Games: Both games.
   Versions: Japanese. */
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

void Route_RoomsEitherSide(EnemySet *rec, s8 *ring, s8 at, s8 *out);
s8 *EnemySet_FindRouteList(EnemySet *rec);
s32 Char_FindPosePlace(u8 id, DrawObjFull *o, Vec3 *out, s32 *frame, s32 flag);

#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* Finds the door an enemy's route of rooms takes out of the room it is in.

   In: o, the enemy. Out: 1 and the door, the animation frame and the place to go through it from, when the route leads
   out of this room; else 0 (no route, the route not at this room, or the route staying here).

   Code note (match:): the #pragma lines around it build it with the settings the original used (optimising level 4, for
   small size); any other setting adds one machine instruction. The game plays the same.

   Called when an enemy walking a route of rooms reaches its way out; you see it head for the door.
   Name: worked out from what it does.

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
    Route_RoomsEitherSide(rec, ring, ((RouteView *)rec)->routeIndex, (s8 *)&nodes);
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

/* Sets the timer of the enemy's set to one of eight values, picked at random from the row for the difficulty and the
   enemy type (gSetTimerByDifficulty).

   Runs when an enemy set starts waiting; the timer decides when its enemies come back. The timer counts down by one
   every 5 seconds of play.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy_StartSetTimerByDifficulty(Thing *t, u8 kind) {
    u8 r = random_number(1) & 7;

    gEnemySetTimer[t->set] = gSetTimerByDifficulty[gGameDifficulty[0] & 3][kind][r];
}
