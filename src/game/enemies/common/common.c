/* BOTH GAMES | game > enemies > common > common.c */
/* What enemies share: how far and in which direction the players and NPCs are from an enemy (from the relation
   tables), keeping a target, and the walkable-floor test. */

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


/* The start every character shares. */
typedef struct {
    s8 active;
    s8 visible;
    u8 type;            /* 0x2: 0 a player, 1 an NPC */
    s8 index;           /* 0x3: in its pool */
} ActorHead;

extern CommonRelation gPlayerRelations[8][50];      /* players to things */
extern CommonRelation gNpcRelations[10][50];     /* NPCs to things */

/* How far player p is from t.
   Both games. */
f32 Enemy_GetPlayerDistance(Thing *t, s8 p) {
    if (t == NULL) {
        return 0.0f;
    }
    return gPlayerRelations[p & 3][t->index].dist;
}

/* How far player p is from t: measured afresh when t's flag 0x40 is set and the player is not
   at t's height, else from the relation table.
   Both games. */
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

/* Which way player p lies from t, as a world direction (the table's angle turned half a circle).
   Both games. */
u16 Enemy_GetBearingToPlayer(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return gPlayerRelations[p & 3][t->index].angle + 0x8000;
}

/* Which way player p is from t, relative to its heading.
   Both games. */
u16 Enemy_GetPlayerAngleFromFacing(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return gPlayerRelations[p & 3][t->index].angle + 0x8000 - t->rot[1];
}

/* The raw angle in the relation table for player p and t: it points from player p to t, the opposite of
   Enemy_GetBearingToPlayer.
   Both games. */
u16 Enemy_GetRawPlayerAngle(Actor *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return gPlayerRelations[p & 3][t->index].angle;
}

/* Whether player p is hidden from t.
   Both games. */
u8 Enemy_IsPlayerHidden(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return gPlayerRelations[p & 3][t->index].hidden;
}

/* How far NPC n is from t.
   Both games. */
f32 Enemy_GetNpcDistance(Thing *t, s8 n) {
    if (t == NULL) {
        return 0.0f;
    }
    return gNpcRelations[n][t->index].dist;
}

/* The same for NPC n.
   Both games. */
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

/* Which way NPC n is from t, relative to its heading.
   Both games. */
u16 Enemy_GetNpcAngleFromFacing(Thing *t, s8 n) {
    if (t == NULL) {
        return 0;
    }
    return gNpcRelations[n][t->index].angle + 0x8000 - t->rot[1];
}

/* Returns the direction of player k from the thing, relative to its heading and turned half a circle, from the table of
   directions; its own target direction while flag 0x80 is set, 0 for no thing.
   Both games. */
u16 Enemy_GetAngleToPlayerOrOverride(Thing *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if ((o->enemyFlags & 0x80) != 0) {
        return o->targetAngle;
    }
    return D_3844F4[k][o->index * 4] + 0x8000 - o->rot[1];
}

/* Updates t's distance (keeping last frame's) and direction to target.
   Both games. */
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

/* t's distance to target, measured (Enemy_MeasurePlayerDistance / Enemy_MeasureNpcDistance); keeps last frame's.
   Both games. */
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

/* target's direction relative to t's heading.
   Both games. */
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

/* Takes t's candidate target when it is a player or an NPC;
   otherwise clears its answer. Returns whether it did.
   File 1 only. */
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

/* Whether t and its target both stand on floors whose id has bit 0 clear; File 2 also wants the target's status bit
   0x2000 clear.
   Both games. */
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

/* Runs a gamma hunter (type 23) for one frame: refreshes target distance and angle, reacts to hits, steps its action,
   applies root movement, queues it for drawing and syncs action changes online.
   File 1 only. */
void GammaHunter_Update(Thing *t) {
    HunterView *v = (HunterView *)t;
    ActorHead *target;
    s32 result;

    v->savedPrevY = t->prevPos[1];
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(HunterRot4 *)t->prevRot = *(HunterRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Enemy_GetTargetAngle(t, target);
    }
    Enemy_DecayKnockDown(t);
    if (t->timer0 > 0) {
        t->timer0--;
    }
    if (t->hitPending != 0) {
        result = GammaHunter_TakeHit(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                GammaHunter_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    GammaHunter_UpdateWaterFloor(t);
    D_006D6230[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        GammaHunter_ApplyRootMotion(t);
    } else {
        memset(t->vel, 0, sizeof(t->vel));
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006D62D8, v->hitSlots);
    Enemy_SendChangedMessage(t, t->tellOthers);
    if (is_session_submode_1_or_2() == 1) { /* match: the compare stays with nothing left to skip */
        return;
    }
}

/* Sets up a gamma hunter's collision spheres, shadow, turn speeds and initial or dead pose.
   File 1 only. */
void GammaHunter_Init(Thing *t) {
    HunterView *v = (HunterView *)t;

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->shadowDef = D_0023AB68[0];
    t->hitShape = D_0023AB6C[0];
    t->postureQuat = *D_0023AB70[0];
    *(Vec4f *)t->sphere = t->postureQuat;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->enemyFlags |= 0x40;
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 5;
    t->lookBone = 0x11;
    v->unkCE8 = 0;
    v->unkCFC = 0;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->turnSpeed = 0xB6;
    t->turnSpeed2 = 0x16C;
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
