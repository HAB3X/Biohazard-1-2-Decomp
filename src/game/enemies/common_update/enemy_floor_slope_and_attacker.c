// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > common update > enemy_floor_slope_and_attacker.c */
/* What every enemy shares: how it stands on a slope and its floor, turning, following a target a message asked for,
   finding who hit it, answering a hit, and moving all the enemies each frame.

   The function that moves every enemy settles each on its floor; Enemy_UpdateFloorAndSlope does it for the types
   that lean on slopes. Two functions find who hit an enemy and answer the hit.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "common_update.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"
#include "alpha_hunter_actions.h"
#include "game_enemies_decls.h"
#include "actor_motion_step.h"
#include "tentacle_tip.h"
#include "game_setup.h"
#include "game_enemies_common_update_file_types.h"
#include "enemy_messages_f2_externs.h"
#include "keeping_players_in_step_decls.h"
#include "enums/actor_type.h"



extern u16 D_0023AC80[2];       /* the slope's headings: across, then down */
extern Actor1F0View gShots[];
extern ActorC0View D_003E6A30[];
extern u8 D_006F7B20[];         /* per enemy type: seconds it holds on to who hit it */
void Char_MoveCollSphere(Thing *t);
void Char_FindFloor(Actor *t, f32 *p, s32 want);
void *Enemy_FindAttacker(Thing *t);
void Player_ClearFrameCounterD2C(DrawObjFull *o);
u16 Char_LookUpMotionVariant(Thing *t, u16 id);

/* Says how the enemy stands on the slope of the floor under a point: 1 facing down it, 0 along it, -1 across it
   (0xFF); 0 off a floor of kind 1.
   Called when an enemy is put on its floor; slope-walking enemies lean to match.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s8 Enemy_ClassifySlopeFacing(Thing *t, f32 *p) {
    f32 v[3];
    f32 n[4];
    f32 m[16];
    u32 i;
    s32 d;
    u8 kind;
    u8 r = 0xFF;

    Coll_GetFloorHeight(p, &kind, 1);
    if (kind != 1) {
        return 0;
    }
    Coll_PutOnFloor(p, m, 0xFF);
    v[1] = 1.0f;
    v[0] = 0.0f;
    v[2] = 0.0f;
    flvecApplyMat33(n, v, m);
    if (n[0] == 0.0f) {
        n[0] = kTinyX;
    }
    d = (s16)flAbs((s16)(t->rot[1] - (s16)flConvertRtoS(flArcTan2(n[0], n[2])))) & 0xFFFF;
    for (i = 0; i < 2; i++) {
        if (d < D_0023AC80[i]) {
            break;
        }
    }
    switch (i) {
    case 0:
        r = 0xFF;
        break;
    case 1:
        r = 0;
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

/* Turns the enemy's heading by the given difference when that is within one step either way (returns 1), else by one
   step toward it (returns 0).
   Runs each frame an enemy turns; you see it swing round by up to one step a frame (angles: 0x10000 is a full turn).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
u8 Enemy_TurnBy(Actor *t, s16 diff, s16 step) {
    u8 r;

    if (diff <= step && diff >= -step) {
        t->rot[1] += diff;
        r = 1;
    } else {
        if (diff > 0) {
            t->rot[1] += step;
        } else {
            t->rot[1] -= step;
        }
        r = 0;
    }
    return r;
}

/* Finds the floor under the enemy and puts it on it, then classifies the slope at a point 18 game units ahead of it, 18
   behind it or at its middle, as the byte it is given says, and keeps the answer in that byte. A sloped answer sets
   the enemy's floor kind to 1; File 1 also sets it to 0 when the answer is flat, File 2 leaves it as it was.
   Runs every frame for zombies and types 41 and 45; you see them lean on slopes. Distances are game units.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_UpdateFloorAndSlope(Thing *t, s8 *s) {
    f32 p[3];
    f32 v[4];
    f32 w[3];
    u8 kind;

    Char_FindFloor(&t->actor, t->pos, 0xFF);
    if (t->floorKind == 1) {
        t->floorY = Coll_GetFloorHeight(t->pos, &kind, 1);
    }
    if (t->noFloor == 0) {
        t->pos[1] = t->floorY;
    }
    switch (s[1]) {
    case 0:
        v[2] = 18.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        Actor_RotateVector(t, v, w);
        p[0] = t->pos[0] + w[0];
        p[1] = t->pos[1];
        p[2] = t->pos[2] + w[2];
        break;
    case 1:
        *(Vec3 *)p = *(Vec3 *)t->pos;
        break;
    case -1:
        v[2] = -18.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        Actor_RotateVector(t, v, w);
        p[0] = t->pos[0] + w[0];
        p[1] = t->pos[1];
        p[2] = t->pos[2] + w[2];
        break;
    }
#ifdef VERSION_F2
    if ((s[1] = Enemy_ClassifySlopeFacing(t, p)) != 0) {
        t->floorKind = 1;
    }
#else
    if ((s[1] = Enemy_ClassifySlopeFacing(t, p)) == 0) {
        t->floorKind = 0;
    } else {
        t->floorKind = 1;
    }
#endif
}

/* When the set's follow flag is up, clears it and makes the player or NPC that the target number names the enemy's
   target, for as many seconds as the table gives for its type (none: 0). Returns whether it did.
   Runs from an enemy's update; you see it turn on that player.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Enemy_FollowPendingTarget(Thing *t) {
    s16 n;
    DrawObjFull *p;

    if (!(gEnemySets[t->set].dead & 0x20)) {
        return 0;
    }
    gEnemySets[t->set].dead &= ~0x20;
    n = D_006F7B20[t->kind];
    if (n == 0) {
        return 0;
    }
    Enemy_ForgetTargets(t);
    t->targetHoldFrames = n * (s16)(60 / gFrameStep);
    FIELD(t, s16, VER(0xC32, 0xC50)) = 300 / gFrameStep;
    t->enemyFlags |= 0x20;
    p = &gPlayers[t->targetIndex];
    if (p->type == ACTOR_TYPE_PLAYER) {
        t->target = &gPlayers[p->index];
        t->targetIsNpc = 0;
    } else {
        t->target = &gNpcPool[p->index];
        t->targetIsNpc = 1;
    }
    t->interest[(u8)t->targetIsNpc][t->targetIndex] = 0x1FFF;
    return 1;
}

/* Clears the follow flag of an enemy set.
   Called when a set's enemy has taken its new target.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void EnemySet_ClearFollowFlag(EnemySet *set) {
    set->dead &= ~0x20;
}

/* Returns the player, NPC, enemy or object that hit the enemy, named by the hit's kind and number (a player, an NPC,
   the enemy of a set, or an object of two pools); falls back to the hit before it. NULL when it is gone.
   Called when an enemy is hit.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void *Enemy_FindAttacker(Thing *t) {
    void *p = NULL;
    u8 i;

    switch (t->hitterOwnerType) {
    case 0:
        p = &gPlayers[t->hitterOwnerIndex];
        break;
    case 1:
        p = &gNpcPool[t->hitterOwnerIndex];
        break;
    case 2:
        for (i = 0; i < 50; i++) {
            if (gEnemyPool[i].active != 0 &&
                t->hitterOwnerIndex == gEnemyPool[i].set) {
                p = &gEnemyPool[i];
                break;
            }
        }
        break;
    case 9:
        if (gShots[t->hitterOwnerIndex].active != 0) {
            p = &gShots[t->hitterOwnerIndex];
        }
        break;
    case 5:
        if (D_003E6A30[t->hitterOwnerIndex].active != 0) {
            p = &D_003E6A30[t->hitterOwnerIndex];
        }
        break;
    default:
        switch (t->hitterType) {
        case 0:
            p = &gPlayers[t->hitterIndex];
            break;
        case 1:
            p = &gNpcPool[t->hitterIndex];
            break;
        case 2:
            for (i = 0; i < 50; i++) {
                if (gEnemyPool[i].active != 0 &&
                    t->hitterIndex == gEnemyPool[i].set) {
                    p = &gEnemyPool[i];
                    break;
                }
            }
            break;
        case 9:
            if (gShots[t->hitterIndex].active != 0) {
                p = &gShots[t->hitterIndex];
            }
            break;
        case 5:
            if (D_003E6A30[t->hitterIndex].active != 0) {
                p = &D_003E6A30[t->hitterIndex];
            }
            break;
        }
        break;
    }
    return p;
}

/* Answers a hit: remembers who or what hit the enemy, runs the handler for the kind of hit and clears the attacker's
   frame count.
   Runs when an enemy is hit; you see the hit's effect.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_RunHitReaction(Thing *t, s32 a) {
    void *p = Enemy_FindAttacker(t);

    t->attacker = p;
    ((void (*)(Thing *, u8))gHitEffects[t->hitKind])(t, a);
    Player_ClearFrameCounterD2C(p);
}

/* Moves every enemy, by what carries it or into the walls, then puts it on its floor. Enemy types 1, 41 and 45 find
   their floor with Enemy_UpdateFloorAndSlope.
   Runs every frame for all enemies; you see them stay on the ground.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_MoveAllOntoFloor(void) {
    Thing *t;
    u8 kind;

    for (t = gEnemyList; t != NULL; t = t->next) {
        if (t->moveFlags & 0x20) {
            t->pos[0] += t->carryMove[0];
            t->pos[1] += t->carryMove[1];
            t->pos[2] += t->carryMove[2];
        } else {
            Char_MoveCollSphere(t);
        }
        switch (t->kind) {
        case 1:
            Enemy_UpdateFloorAndSlope(t, (s8 *)t + VER(0xD44, 0xD5C));
            break;
        case 0x29:
            Enemy_UpdateFloorAndSlope(t, (s8 *)t + VER(0xD38, 0xD50));
            break;
        case 0x2D:
            Enemy_UpdateFloorAndSlope(t, (s8 *)t + VER(0xD24, 0xD3C));
            break;
        default:
            Char_FindFloor(&t->actor, t->pos, 0xFF);
            if (t->floorKind == 1) {
                t->floorY = Coll_GetFloorHeight(t->pos, &kind, 1);
            }
            if (t->noFloor == 0) {
                t->pos[1] = t->floorY;
            }
            break;
        }
    }
}

/* Picks at random one of the ids in a list (ended by 0xFFFF) out of the first 16 that a motion lookup accepts for the
   enemy; 0 when it accepts none.
   Called by enemy steps that play one of several animations.
   Name: from a community label, not checked against the game.
   Games: Both games.
   Versions: Japanese. */
s32 pick_random_available_motion(Thing *t, u16 *list) {
    u16 ok[16];
    s32 n = 0;

    while (*list != 0xFFFF && n < 16) {
        if (Char_LookUpMotionVariant(t, *list) != 0) {
            ok[n++] = *list;
        }
        list++;
    }
    if (n != 0) {
        n = ok[random_number(1) % n];
    }
    return n;
}

/* Counts frames for an enemy that this machine runs and returns 1 once a second, 0 otherwise.
   Called by enemy steps that do something once a second (60 frames).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Enemy_TickEverySecond(Thing *t) {
    u8 n;

    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    n = t->hasGoal + 1;
    t->hasGoal = n;
    if (n > 60 / gFrameStep) {
        t->hasGoal = 0;
        return 1;
    }
    return 0;
}
