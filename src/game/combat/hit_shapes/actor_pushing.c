// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > combat > hit shapes > actor_pushing.c */
/* Characters, NPCs and enemies pushing each other apart when they overlap.

   How it works. Every frame the actors that can be pushed register themselves (gPushEntries, gPushEntryCount of them):
   characters and NPCs as HIT_KIND_CHARACTER, enemies as HIT_KIND_ENEMY, each with a mask of the kinds it checks itself
   against. The frame's update (the first function below) then goes over them once:
     1. It clears how far each entry was pushed so far (gHitPushes).
     2. For each entry that has a hit shape it builds the shape (build_hit_shape) and moves the actor's blob shadow
        under it.
     3. When the entry has a mask, resolve_body_overlap finds the registered actor of those kinds that the shape
        overlaps most, and push_actor_pair_apart moves one of the two (or both) out of the other, by their weights
        (the weight function below).
     4. At the end it keeps the players behind the Queen Leech's wall (run_push_wall) and empties the registrations.
   The shape tests are in overlap_tests.c, the shapes themselves in hit_shape_building.c. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "ver.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "hit_shapes.h"
#include "libc/string_3.h"
#include "actor_step.h"
#include "enums/actor_type.h"

/* The eight weights of gPartnerWeights, copied as one value. */
typedef struct {
    u8 b[8];
} Bytes8;

/* Weights, by enemy type (the byte at the enemy's kind): one table for an offline game, one for an online game. */
extern u8 gEnemyWeightsOnline[];
extern u8 gEnemyWeightsOffline[];
/* Weights of the characters the computer plays as partners, by character number (Kevin 8, Mark 9, Jim 5, George 4,
   David 7, Alyssa 4, Yoko 3, Cindy 2). */
extern Bytes8 gPartnerWeights;

void PushEntries_Clear(void);

/* Runs once a frame, after every actor has registered itself: gives each registered actor its hit shape and shadow,
   pushes the actors that overlap apart, keeps the players behind the Queen Leech's wall and empties the registrations.
   In File 2 it first weighs each character and NPC anew: 80 while a scripted reaction holds it (unkBD0), 60 in action
   5, else its usual weight. */
void Actors_UpdatePushing(void) {
    HitShape shape;
    HitEntry *entry;
    s32 i;
    DrawObjFull *o;

    memset(gHitPushes, 0, gPushEntryCount * sizeof(HitPush));
    for (i = 0; i < gPushEntryCount; i++) {
        o = gPushEntries[i].obj;
#ifdef VERSION_F2
        switch (o->type) {
        case ACTOR_TYPE_PLAYER:
            o->hasTarget = 0;
            /* fallthrough */
        case ACTOR_TYPE_NPC:
            if (o->unkBD0 != 0) {
                o->weight = 80;
            } else if (o->act[0] == 5) {
                o->weight = 60;
            } else {
                o->weight = Actor_GetPushWeight(o);
            }
            break;
        }
#else
        if (o->type == ACTOR_TYPE_PLAYER) {
            o->hasTarget = 0;
        }
#endif
    }
    for (i = 0; i < gPushEntryCount; i++) {
        entry = &gPushEntries[i];
        o = entry->obj;
        if (o->shadowDef != 0 && ((ShadowDef *)o->shadowDef)->size > 0) {
            build_hit_shape(o, &shape, i);
            set_shadow_from_hit_shape(o, &shape);
            if (entry->mask != 0) {
                resolve_body_overlap(o, &shape, entry->mask, i);
            }
        }
    }
    run_push_wall();
    PushEntries_Clear();
}

/* match: the shape's middle read as a struct, so the compiler keeps the addresses of two of its members on the stack */
typedef struct {
    f32 v[3];
} Vec3Wrap;

typedef struct {
    u8 pad[0x28];
    Vec3Wrap mid; /* HitShape.middle */
} MidWrap;

/* Finds the registered actor of the kinds in `mask` that actor o (registered as entry i, with hit shape `shape`)
   overlaps most, and pushes the pair apart (push_actor_pair_apart) when o is a character, an NPC or an enemy. Returns 1
   when the exact test says the two overlap; when it does not, a character or an enemy has its pair counter
   (pairFrames) reset and the result is 0. A character or NPC only looks at the actors ahead of it. For any other kind
   of actor an overlap puts o back where it stood before this frame's move. Both actors are told they are touching
   (hasTarget and targetId, which the partners' thinking reads).
   Each pair of shapes is tested by what they are (`how`): sphere against sphere, capsule against sphere either way
   round, or capsule against capsule. */
#ifndef VERSION_F2 /* File 2 has its own in resolve_body_overlap_f2.c */
u8 resolve_body_overlap(DrawObjFull *o, HitShape *shape, u16 mask, s8 i) {
    f32 end1[3];
    f32 end2[3];
    f32 centre[3];
    f32 push[3];
    f32 toCentre[3];
    HitShape otherShape;
    DrawObjFull *hit;
    s32 k;
    s32 best;
    s32 bestHow;
    u8 overlap = 0;
    f32 dist;
    f32 reach;
    f32 most;
    f32 gap;

    best = -1;
    bestHow = best;
    most = kEpsilon;
    for (k = 0; k < gPushEntryCount; k++) {
        DrawObjFull *other;
        ShadowDef *def;
        s32 how;

        if (!(mask & gPushEntries[k].kind)) {
            continue;
        }
        other = gPushEntries[k].obj;
        if (other == o) {
            continue;
        }
        def = (ShadowDef *)other->shadowDef;
        if (def == NULL || def->size <= 0) {
            continue;
        }
        how = PAIR_CAPSULE_SPHERE;
        if (((ShadowDef *)o->shadowDef)->kind == HIT_SHAPE_SPHERE) {
            how = PAIR_SPHERE_SPHERE;
        }
        if (def->kind == HIT_SHAPE_SPHERE) {
            get_shape_point(other, centre, def->bones1[0], def->bones1[1], def->offsets1[0], def->offsets1[1]);
            reach = shape->boundRadius + def->size;
            dist = flvecCalcDistance(centre, shape->middle);
        } else if (def->kind == HIT_SHAPE_CAPSULE) {
            get_shape_point(other, end1, def->bones1[0], def->bones1[1], def->offsets1[0], def->offsets1[1]);
            get_shape_point(other, end2, def->bones2[0], def->bones2[1], def->offsets2[0], def->offsets2[1]);
            centre[0] = 0.5f * (end1[0] + end2[0]);
            centre[1] = 0.5f * (end1[1] + end2[1]);
            centre[2] = 0.5f * (end1[2] + end2[2]);
            reach = shape->boundRadius + (def->size + flvecCalcDistance(end1, centre));
            dist = flvecCalcDistance(centre, shape->middle);
            how |= PAIR_SPHERE_CAPSULE;
        }
        gap = reach - dist;
        if (gap <= most) {
            continue;
        }
        if (gPushEntries[i].kind == HIT_KIND_CHARACTER) {
            toCentre[0] = centre[0] - shape->middle[0];
            toCentre[1] = centre[1] - ((MidWrap *)shape)->mid.v[1];
            toCentre[2] = centre[2] - ((MidWrap *)shape)->mid.v[2];
            if (flvecInnerProduct(o->forward, toCentre) < 0.0f) {
                continue;
            }
        }
        most = gap;
        bestHow = how;
        best = k;
    }
    if (best < 0) {
        return 0;
    }
    hit = gPushEntries[best].obj;
    build_hit_shape(hit, &otherShape, best);
    memset(push, 0, sizeof(push));
    switch (bestHow) {
    case PAIR_SPHERE_SPHERE:
        overlap = test_sphere_overlap(shape->radius, otherShape.radius, shape->middle, otherShape.middle, push);
        break;
    case PAIR_CAPSULE_SPHERE:
        overlap = test_capsule_sphere_overlap(shape, otherShape.middle, push, otherShape.radius);
        break;
    case PAIR_SPHERE_CAPSULE:
        overlap = test_capsule_sphere_overlap(&otherShape, shape->middle, push, shape->radius);
        Vec3_Scale(push, push, -1.0f);
        break;
    case PAIR_CAPSULE_CAPSULE:
        overlap = test_capsule_capsule_overlap(&otherShape, shape, push);
        break;
    }
    if (overlap) {
        if (o->type == ACTOR_TYPE_PLAYER) {
            o->hasTarget = 1;
            o->targetId = (s32)hit;
        }
        if (hit->type == ACTOR_TYPE_PLAYER) {
            hit->hasTarget = 1;
            hit->targetId = (s32)o;
        }
    }
    if (gPushEntries[i].kind == HIT_KIND_CHARACTER || gPushEntries[i].kind == HIT_KIND_ENEMY) {
        if (overlap) {
            push_actor_pair_apart(i, best, push);
        } else {
            o->pairFrames = 0;
        }
    } else if (overlap) {
        o->pos[0] = o->prevPos[0];
        o->pos[2] = o->prevPos[2];
    }
    return overlap;
}
#endif

/* Pushes registered actors ki and kj apart by `push` (the move that takes ki out of kj), and adds what they moved to
   gHitPushes. The lighter actor (by the weight function below) moves all the way. When the weights are equal, the one
   that has moved this frame moves all the way, or both move half when both have or neither has. Online, each pair is
   only pushed for a limited time (two seconds: 60 frames at 30 a second, 120 at 60; both actors count it in
   pairFrames).
   Runs when resolve_body_overlap calls it.
   Name: from a fan's label list. */
void push_actor_pair_apart(s8 ki, s8 kj, f32 *push) {
    DrawObjFull *a;
    DrawObjFull *b;
    s32 i = ki;
    s32 j = kj;
    f32 movedA;
    f32 movedB;
    f32 half[3];

    a = gPushEntries[i].obj;
    b = gPushEntries[j].obj;

    if (is_session_submode_1_or_2() == 1) {
        if (a->pairFrames < (s16)(gOptionsHalfRate[0] != 0 ? 60 : 120)) {
            a->pairFrames++;
            b->pairFrames++;
#ifdef VERSION_F2
        } else if (is_session_offline() == 0) {
#else
        } else {
#endif
            return;
        }
    }
    if ((u8)a->weight < (u8)b->weight) {
        a->pos[0] += push[0];
        a->pos[2] += push[2];
        gHitPushes[i].x += push[0];
        gHitPushes[i].z += push[2];
    } else if ((u8)b->weight < (u8)a->weight) {
        b->pos[0] -= push[0];
        b->pos[2] -= push[2];
        gHitPushes[j].x -= push[0];
        gHitPushes[j].z -= push[2];
    } else {
        movedA = flvecCalcDistance(a->pos, a->prevPos);
        movedB = flvecCalcDistance(b->pos, b->prevPos);
        if ((movedA == 0.0f && movedB == 0.0f) || (movedA != 0.0f && movedB != 0.0f)) {
            Vec3_Scale(half, push, 0.5f);
            a->pos[0] += half[0];
            a->pos[2] += half[2];
            gHitPushes[i].x += half[0];
            gHitPushes[i].z += half[2];
            b->pos[0] -= half[0];
            b->pos[2] -= half[2];
            gHitPushes[j].x -= half[0];
            gHitPushes[j].z -= half[2];
        } else if (movedA == 0.0f) {
            b->pos[0] -= push[0];
            b->pos[2] -= push[2];
            gHitPushes[j].x -= push[0];
            gHitPushes[j].z -= push[2];
        } else if (movedB == 0.0f) {
            a->pos[0] += push[0];
            a->pos[2] += push[2];
            gHitPushes[i].x += push[0];
            gHitPushes[i].z += push[2];
        }
    }
}

/* Gives how heavy an actor is: of two overlapping actors the lighter is pushed away. Human players weigh 10, so they
   push the computer's partners aside; a partner weighs what its character does (gPartnerWeights), an NPC 30 in File 1
   and 90 in File 2, and an enemy what its type does (gEnemyWeightsOffline offline, gEnemyWeightsOnline online).
   Both games. */
u8 Actor_GetPushWeight(void *actor) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* match: SLES_515.89 needs the weight declared before the copy of the table */
    DrawObjFull *obj = actor;
    u8 weight = 0;
    Bytes8 partnerWeights = gPartnerWeights;
#else
    DrawObjFull *obj = actor;
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the table is copied into
       a local first, as the original does */
    Bytes8 partnerWeights = gPartnerWeights;
    u8 weight = 0;
#endif

    switch (obj->type) {
    case ACTOR_TYPE_PLAYER:
        if (obj->isNpc == 0) {
            weight = 10;
        } else {
            weight = partnerWeights.b[obj->character];
        }
        break;
    case ACTOR_TYPE_NPC:
        weight = VER(30, 90);
        break;
    case ACTOR_TYPE_ENEMY:
        if (is_session_offline() == 1) {
            weight = gEnemyWeightsOffline[obj->kind];
        } else {
            weight = gEnemyWeightsOnline[obj->kind];
        }
        break;
    }
    return weight;
}
