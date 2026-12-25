// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_route_goal_f2.c */
/* File 2's version of the function that picks an enemy's route goal, which also checks that the enemy is not scripted
   before it tells the other players (File 1's is in enemy_damage_and_route_goal.c).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "crow_actions.h"
u8 Nav_NeighbourToward(u8 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);

/* Keeps an enemy walking along a route of the given group (any group when it is set to follow any). A route is a
   chain of points (route points) laid out in the room for enemies to walk between.

   With restart 0 it plans afresh from the route point at its feet; otherwise, once it is within 50 game units of the
   point it walks to, it picks the next one. Each new point is sent to the other players (message 56), except for an
   enemy a script moves.

   Runs every frame an enemy walks a route (the alpha hunter, the giant spider, the leechman, the licker and others);
   you see it walk from point to point.
   Name: worked out from what it does.

   How the games differ: File 1's copy also sends the first point of a fresh plan for an enemy a script moves.
   Games: File 2 only.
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
        t->nextNode = Nav_NeighbourToward((u8 *)((s32)t + 0xC60), t->pos, t->node, 0, g, t->rot[1]);
        if (t->nextNode != 0xFF && t->scripted != 1) {
            Enemy_SendChangedMessage(t, 0x38);
        }
    } else {
        dx = FIELD(t, f32, 0xC60) - t->pos[0];
        dz = FIELD(t, f32, 0xC68) - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            t->node = t->nextNode;
            t->nextNode = Nav_NeighbourToward((u8 *)((s32)t + 0xC60), t->pos, t->node, 0, g, t->rot[1]);
            if (t->nextNode != 0xFF && t->scripted != 1) {
                Enemy_SendChangedMessage(t, 0x38);
            }
        }
    }
}
