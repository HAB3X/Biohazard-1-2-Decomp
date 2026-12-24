/* BOTH GAMES | game > enemies > common > common.c */
/* What enemies share: how far and which way the players and partners (NPCs) are from an enemy, keeping a target, and
   the gamma hunter's frame and set-up (File 1).

   Once a frame the game works out, for every player and partner against every enemy, the distance, the direction and
   whether something hides one from the other. It keeps the answers in two tables, gPlayerRelations and gNpcRelations.
   Most functions here only read those tables. Angles are 16-bit: 0x10000 is a full turn.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "ver.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "enemy_splash.h"
#include "sce.h"
#include "game_enemies_types.h"
#include "caterpillar_init_f1.h"
#include "game_enemies_common_decls.h"
#include "game_enemies_common_file_types.h"


/* The first four bytes of every character and enemy. */
typedef struct {
    s8 active;
    s8 visible;
    u8 type;            /* 0x2: 0 a player, 1 an NPC */
    s8 index;           /* 0x3: in its pool */
} ActorHead;

extern CommonRelation gPlayerRelations[8][50];      /* players to things */
extern CommonRelation gNpcRelations[10][50];     /* NPCs to things */

/* Returns how far a player is from an enemy, from the table. 0 for no enemy.

   In: t, the enemy; p, the player's number.

   Games: Both games.
   Versions: Japanese. */
f32 Enemy_GetPlayerDistance(Thing *t, s8 p) {
    if (t == NULL) {
        return 0.0f;
    }
    return gPlayerRelations[p & 3][t->index].dist;
}

/* Returns how far a player is from an enemy, on the flat.

   In: t, the enemy; p, the player's number. Out: the distance; 0 for no enemy. Usually read from the table. An enemy
   with flag 0x40 (it flies or climbs) that is not at the player's height gets a fresh measure, sideways and forward
   only.

   Games: Both games.
   Versions: Japanese. */
f32 Enemy_MeasurePlayerDistance(Thing *t, s8 p) {
    f32 dx;
    f32 dz;

    if (t == NULL) {
        return 0.0f;
    }
    if ((t->enemyFlags & 0x40) && t->pos[1] != gPlayers[p].pos[1]) {
        dx = gPlayers[p].pos[0] - t->pos[0];
        dz = gPlayers[p].pos[2] - t->pos[2];
        return Math_SafeSqrt(dx * dx + dz * dz);
    }
    return gPlayerRelations[p & 3][t->index].dist;
}

/* Returns the direction from an enemy to a player, as a direction in the room (the table's angle, turned half a turn).
   0 for no enemy.

   Games: Both games.
   Versions: Japanese. */
u16 Enemy_GetBearingToPlayer(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return gPlayerRelations[p & 3][t->index].angle + 0x8000;
}

/* Returns the direction from an enemy to a player, counted from the way the enemy faces (0: straight ahead). 0 for no
   enemy.

   Games: Both games.
   Versions: Japanese. */
u16 Enemy_GetPlayerAngleFromFacing(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return gPlayerRelations[p & 3][t->index].angle + 0x8000 - t->rot[1];
}

/* Returns the table's own angle for a player and an enemy: the direction from the player to the enemy, the opposite of
   Enemy_GetBearingToPlayer. 0 for no enemy.

   Games: Both games.
   Versions: Japanese. */
u16 Enemy_GetRawPlayerAngle(Actor *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return gPlayerRelations[p & 3][t->index].angle;
}

/* Returns 1 when something hides a player from an enemy, 0 when not (from the table). 0 for no enemy.

   Games: Both games.
   Versions: Japanese. */
u8 Enemy_IsPlayerHidden(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return gPlayerRelations[p & 3][t->index].hidden;
}

/* Returns how far a partner (NPC) is from an enemy, from the table. 0 for no enemy.

   Games: Both games.
   Versions: Japanese. */
f32 Enemy_GetNpcDistance(Thing *t, s8 n) {
    if (t == NULL) {
        return 0.0f;
    }
    return gNpcRelations[n][t->index].dist;
}

/* Returns how far a partner (NPC) is from an enemy, on the flat: as Enemy_MeasurePlayerDistance does for a player.

   Games: Both games.
   Versions: Japanese. */
f32 Enemy_MeasureNpcDistance(Thing *t, s8 n) {
    f32 dx;
    f32 dz;

    if (t == NULL) {
        return 0.0f;
    }
    if ((t->enemyFlags & 0x40) && t->pos[1] != gNpcPool[n].pos[1]) {
        dx = gNpcPool[n].pos[0] - t->pos[0];
        dz = gNpcPool[n].pos[2] - t->pos[2];
        return Math_SafeSqrt(dx * dx + dz * dz);
    }
    return gNpcRelations[n][t->index].dist;
}

/* Returns the direction from an enemy to a partner (NPC), counted from the way the enemy faces. 0 for no enemy.

   Games: Both games.
   Versions: Japanese. */
u16 Enemy_GetNpcAngleFromFacing(Thing *t, s8 n) {
    if (t == NULL) {
        return 0;
    }
    return gNpcRelations[n][t->index].angle + 0x8000 - t->rot[1];
}

/* Returns the direction from an enemy to a partner (NPC), counted from the way the enemy faces; an enemy with flag 0x80
   set gets its own kept target angle instead. 0 for no enemy.

   In: o, the enemy; k, the partner's number. (The name says "player", but the table read here, D_3844F4, is the
   partners' one.)

   Games: Both games.
   Versions: Japanese. */
u16 Enemy_GetAngleToPlayerOrOverride(Thing *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if ((o->enemyFlags & 0x80) != 0) {
        return o->targetAngle;
    }
    return D_3844F4[k][o->index * 4] + 0x8000 - o->rot[1];
}

/* Brings an enemy's distance and direction to its target up to date, from the tables.

   When the game runs it: once a frame from an enemy's update function.
   In: t, the enemy; target, a player (type 0) or partner (type 1); none: nothing happens. Out: nothing; last frame's
   distance is kept in prevTargetDist.

   Games: Both games.
   Versions: Japanese. */
void Enemy_UpdateTargetRelation(Thing *t, ActorHead *target) {
    if (target != NULL) {
        t->prevTargetDist = t->targetDist;
        if (target->type == 0) {
            t->targetDist = Enemy_GetPlayerDistance(t, target->index);
            t->targetAngle = Enemy_GetPlayerAngleFromFacing(t, target->index);
        } else if (target->type == 1) {
            t->targetDist = Enemy_GetNpcDistance(t, target->index);
            t->targetAngle = Enemy_GetNpcAngleFromFacing(t, target->index);
        }
    }
}

/* Returns an enemy's distance to its target, measured with Enemy_MeasurePlayerDistance or Enemy_MeasureNpcDistance.

   In: t, the enemy; target; none: the distance it already has. Out: the distance. The old one is kept in
   prevTargetDist; the caller stores the new one.

   Games: Both games.
   Versions: Japanese. */
f32 Enemy_MeasureTargetDistance(Thing *t, ActorHead *target) {
    f32 d = t->targetDist;

    if (target == NULL) {
        return d;
    }
    t->prevTargetDist = d;
    if (target->type == 0) {
        d = Enemy_MeasurePlayerDistance(t, target->index);
    } else if (target->type == 1) {
        d = Enemy_MeasureNpcDistance(t, target->index);
    }
    return d;
}

/* Returns the direction from an enemy to its target, counted from the way the enemy faces. No target: the angle it
   already has.

   Games: Both games.
   Versions: Japanese. */
s16 Enemy_GetTargetAngle(Thing *t, ActorHead *target) {
    s16 a = t->targetAngle;

    if (target == NULL) {
        return a;
    }
    if (target->type == 0) {
        a = Enemy_GetPlayerAngleFromFacing(t, target->index);
    } else if (target->type == 1) {
        a = Enemy_GetNpcAngleFromFacing(t, target->index);
    }
    return a;
}

/* Makes whoever an enemy has just touched its target, if that is a player or a partner.

   In: t, the enemy; t->found is who it touched. Out: 1 when the target was taken; 0 when not (the enemy's grab answer
   is then cleared).

   Games: File 1 only.
   Versions: Japanese. */
s32 Enemy_TakeCandidateTarget(Thing *t) {
    ActorHead *p = t->found;
    s32 ok = 0;

    if (p != NULL) {
        if (p->type == 0 || p->type == 1) {
            ok = 1;
        }
    }
    if (ok) {
        t->targetIndex = t->foundIndex;
        t->target = p;
    } else {
        t->grabAnswer = 0;
    }
    return ok;
}

/* Tells whether an enemy and its target both stand on floor whose number has bit 0 clear.

   In: t, the enemy. Out: 1 when both do; 0 when not, or when there is no enemy or no target.

   How the games differ: File 2 also wants the target's status flag 0x2000 clear.

   Games: Both games.
   Versions: Japanese. */
s8 test_actor_target_floor_bit_clear(Thing *t) {
    DrawObjFull *target = t->target; /* @bug: reads t->target before t is checked for NULL (never NULL in practice) */

    if (t == NULL || target == NULL) {
        return 0;
    }
    if (t->floorId & 1) {
        return 0;
    }
#ifdef VERSION_F2
    if (target->floorId & 1) {
        return 0;
    }
    return !(target->status & 0x2000);
#else
    return !(target->floorId & 1);
#endif
}

#ifdef VERSION_F1

/* The gamma hunter's own part of its work area: its two "shake from a blow" slots and two bytes laid over them, then
   the height it had two frames ago. */
typedef struct {
    u8 pad0[0xCD8];
    union {
        Knock hitSlots[2]; /* 0xCD8 */
        struct {
            u8 padCD8[0x10];
            u8 unkCE8;     /* 0xCE8 */
            u8 padCE9[0x13];
            u8 unkCFC;     /* 0xCFC */
        };
    };
    f32 savedPrevY;        /* 0xD00 */
} HunterView;

/* Runs a gamma hunter (enemy type 23) for one frame.

   What the player sees: the hunter stalks, leaps, is knocked about or dies, by its action.
   When the game runs it: once a frame for each gamma hunter in the room.
   In: t, the hunter. Out: nothing.

   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_Update(Thing *t) {
    HunterView *v = (HunterView *)t;
    ActorHead *target;
    s32 result;

    /* Keep last frame's place and turn, and start the frame's flags fresh. */
    v->savedPrevY = t->prevPos[1];
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(HunterRot4 *)t->prevRot = *(HunterRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    /* How far and which way its target is. */
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Enemy_GetTargetAngle(t, target);
    }
    Enemy_DecayKnockDown(t); /* wear off the build-up toward a knock-down */
    if (t->timer0 > 0) {
        t->timer0--;
    }
    /* Hit this frame: answer it; (online) tell the other players. */
    if (t->hitPending != 0) {
        result = GammaHunter_TakeHit(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                GammaHunter_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    /* A dead hunter: partners ignore it. */
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    GammaHunter_UpdateWaterFloor(t); /* is it in water? */
    D_006D6230[t->act[0]](t); /* run the current action */
    /* Move by what the animation says, unless the action asked not to. */
    if (t->skipRootMotion == 0) {
        GammaHunter_ApplyRootMotion(t);
    } else {
        memset(t->vel, 0, sizeof(t->vel));
    }
    Enemy_AddToHittableList(t); /* put it on this frame's list of things that can be hit */
    Enemy_RunKnockbacks(t, D_006D62D8, v->hitSlots); /* shake from blows */
    Enemy_SendChangedMessage(t, t->tellOthers); /* (online) tell the other players if the action changed */
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the compare stays with
       nothing left to skip. */
    if (is_session_submode_1_or_2() == 1) {
        return;
    }
}

/* Action 0: sets a gamma hunter up.

   When the game runs it: on the hunter's first frame in the room.
   In: t, the hunter. Out: nothing; it starts in action 1 with full health, or, if the room's record says it is dead,
   lying dead (action 4) in the pose it died in.

   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_Init(Thing *t) {
    HunterView *v = (HunterView *)t;

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    /* Its shadow, hit shapes and body sphere. */
    t->shadowDef = D_0023AB68[0];
    t->hitShape = D_0023AB6C[0];
    t->postureQuat = *D_0023AB70[0];
    *(Vec4f *)t->sphere = t->postureQuat;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->enemyFlags |= 0x40; /* flag 0x40: distances to it are measured afresh when it is not at the other's height */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 5;
    t->lookBone = 0x11;
    v->unkCE8 = 0;
    v->unkCFC = 0;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->turnSpeed = 0xB6; /* how fast it turns */
    t->turnSpeed2 = 0x16C;
    /* Dead already: the lying step it died in. A step other than 0, 3 or 6 becomes 0 in water and 6 on land. */
    if (gEnemySets[t->set].dead & 3) {
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 5;
        t->act[3] = 0;
        if (t->act[1] != 0 && t->act[1] != 3 && t->act[1] != 6) {
            if (t->inWater != 0) {
                t->act[1] = 0;
            } else {
                t->act[1] = 6;
            }
        }
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        GammaHunter_SetStepTimers(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
    GammaHunter_RestartMotion((DrawObjFull *)t);
    Actor_StartFollowEffect(t, 2);
}
#endif
