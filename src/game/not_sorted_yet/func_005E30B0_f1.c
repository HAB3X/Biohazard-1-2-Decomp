/* FILE 1 ONLY | game > not sorted yet > func_005E30B0_f1.c */
/* File 1's alpha hunter: the step that puts it back to its start, and its answer to a hit.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "alpha_hunter_actions.h"
#include "game_not_sorted_yet_f1_decls.h"
#include "func_005E30B0_f1_decls.h"
#include "enums/actor_type.h"

/* The two-byte value at 0x3E of an enemy set.
   match: (kept this way to rebuild the original exactly) it is reached through a name of its own; reached as a part
   of EnemySet, the game's code would come out in another order. */
typedef struct {
    s16 v;
    u8 pad2[0x5E];
} EnemySetHalf3E;
extern EnemySetHalf3E D_0071A06E[];
void Nav_GetNodePos(f32 *route, u8 node);

/* A step that puts an alpha hunter back to its start, hidden. Every frame of the step: walls do not stop it, nothing
   can hit it, players and partners do not aim at it, and it is not put on the floor. On its first frame only: it is
   hidden, stands, its enemy set's entry place goes back to the one it started with (set byte 0x43 into byte 0x24),
   the set's byte 0x3E gets its start delay's last three bits (0 to 7), it plays its first animation with no blend, it
   is placed at the route point nearest to it, the other players are told (event 0x1E), its colour goes back to plain
   white, and it moves on to action 7, step 3. No caller or table naming it was found in File 1's code (File 2's copy
   is in enemies/alpha_hunter/alpha_hunter_f2.c).
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the first-frame test is written as a switch whose
   default returns; the game plays the same.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_ResetStep(Thing *t) {
    t->moveFlags = 5; /* this frame: walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* marks 1 and 0x200: players' and partners' aim skips it; mark 8 (not known yet) */
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        t->visible = 0; /* not drawn */
        gEnemySets[t->set].unk23[1] = gEnemySets[t->set].unk43[0];
        D_0071A06E[t->set].v = gEnemySets[t->set].startDelay % 8;
        AlphaHunter_ChangeMotionNoBlend(t, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0; /* (what this byte does is not known yet) */
        Nav_GetNodePos(t->goalPos, flGetHierarchySI(t->pos, -1)); /* the route point nearest to it */
        Enemy_SendChangedMessage(t, 0x1E);
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->act[0] = 7;
        t->act[1] = 3;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
}

/* Answers a hit on the alpha hunter. AlphaHunter_Update calls it every frame the alpha hunter has a hit to answer;
   the player sees it flinch, reel, fall or die. It always answers 1.
   Its steps:
   - notes the attacker; if the alpha hunter was holding someone (its grab answer is 1), it lets go and tells a
     player or NPC attacker it is free (their grab answer becomes 6);
   - works out which side the hit came from (front or back); when it was playing animation 0x1C and that animation
     has passed frame 18, it first turns round (half a turn) and the side flips;
   - plays the hit's effect and takes the damage off (Enemy_ApplyHitDamage; the knock-down count of 1000 is never
     reached, so the answer is 1 for a kill, else 0);
   - picks its reaction by its action: hurt (action 2) gives a strong hurt on a kill, else a hurt; already reeling
     (action 3) gives a knockback (a body part jolts back) or a strong hurt; down (action 4) gives a fall, a hurt or a
     knockback by how it lies and how hard the hit was; any other action gives a strong hurt on a kill, else a hurt;
   - on a kill it starts its set's timer (with step 4 when its set respawns, 2 when it was lying, else 0) and marks its
     enemy set dead.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 AlphaHunter_TakeHit(Thing *t) {
    Thing *src;
    s32 resp;
    s16 ang;
    u8 sub;

    src = Enemy_FindAttacker(t);
    t->partner = src;
    /* it was holding someone: let go, and tell a player or NPC attacker they are free */
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (src != NULL && (src->type == ACTOR_TYPE_PLAYER || src->type == ACTOR_TYPE_NPC)) {
            src->grabAnswer = 6;
        }
    }
    /* the side the hit came from: 0 front, 1 back */
    if (src != NULL) {
        ang = Geom_HeadingTo(t->pos, src->pos);
        t->hitWhere = (u32)(ang - t->rot[1] + 0x4000) >> 15;
        /* late in animation 0x1C: turn round first, so the other side was hit */
        if (t->motion == 0x1C && !(t->motionTracks[0].frame < 18.0f)) {
            t->rot[1] += (s16)0x8000;
            t->hitWhere ^= 1;
            flmatInit33((f32 *)((FlBone **)((Slot1468 *)t->model)->blockTable)[1]->local);
        }
    } else {
        t->hitWhere = 0;
    }
    gHitEffects[t->hitKind](t, 0x16); /* the hit's effect (blood, sparks), by the kind of hit */
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)src);
    }
    /* the damage: 1 a kill; 2 (the knock-down count reached 1000) is taken as 0 */
    resp = (u8)Enemy_ApplyHitDamage(t, src, 1000);
    if (resp == 2) {
        resp = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    /* the reaction, by what it was doing */
    if (t->act[0] == 2) {
        if (resp != 0) {
            AlphaHunter_StartStrongHurt(t);
        } else {
            AlphaHunter_StartHurt(t);
        }
    } else if (t->act[0] == 3) {
        if (AlphaHunter_IsInStrongHurt(t)) {
            Knockback_StartRandomPair(D_0023AB40, (struct Knock *)gHunterWork);
        } else if (resp != 0) {
            AlphaHunter_StartStrongHurt(t);
        } else {
            Knockback_StartRandomPair(D_0023AB40, (struct Knock *)gHunterWork);
        }
    } else if (t->act[0] == 4) {
        if (AlphaHunter_IsDead(t)) {
            if ((u8)resp == 1) {
                AlphaHunter_StartDown(t);
            } else {
                Knockback_StartRandomPair(D_0023AB40, (struct Knock *)gHunterWork);
            }
        } else if (AlphaHunter_IsGettingUpLate(t)) {
            if (resp != 0) {
                AlphaHunter_StartStrongHurt(t);
            } else if (t->hitStrength == 1 || t->hitStrength == 2) {
                AlphaHunter_StartHurt(t);
            } else {
                Knockback_StartRandomPair(D_0023AB40, (struct Knock *)gHunterWork);
            }
        } else if (resp != 0) {
            AlphaHunter_StartDown(t);
        } else if (t->hitStrength == 2) {
            AlphaHunter_StartDown(t);
        } else {
            Knockback_StartRandomPair(D_0023AB40, (struct Knock *)gHunterWork);
        }
    } else if (resp != 0) {
        AlphaHunter_StartStrongHurt(t);
    } else {
        AlphaHunter_StartHurt(t);
    }
    /* a kill: start the set's timer and mark the set dead */
    if ((u8)resp == 1) {
        if (gEnemySets[t->set].respawn == 1) {
            sub = 4;
        } else if (t->posture == 1) {
            sub = 2;
        } else {
            sub = 0;
        }
        Enemy_StartReactionTimerAtStep(t, sub);
        gEnemySets[t->set].dead = 1;
    }
    return 1;
}
