// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > combat > hit shapes > resolve_body_overlap_f2.c */
/* How File 2 keeps the bodies of characters and enemies apart. File 1's copy is in actor_pushing.c, which says how the
   pushing works. */

#include "common.h"
#include "resolve_body_overlap_f2.h"

/* Finds the registered actor of the kinds in `mask` that actor o (registered as entry i, with hit shape `shape`)
   overlaps most, and pushes the two apart when o is a character, an NPC or an enemy; any other actor is put back where
   it stood before this frame's move. A character or an NPC only looks at the actors ahead of it. A player's character
   on either side is told whom it touches (hasTarget and targetId). Returns 1 when they touch. */
u8 resolve_body_overlap(DrawObjFull *o, HitShape *shape, u16 mask, s8 i) {
    Vec3 end1;
    Vec3 end2;
    Vec3 centre;
    Vec3 push;
    Vec3 to;
    HitShape otherShape;
    s32 k;
    s32 how;
    s32 bestHow;
    s32 best;
    u8 hit;
    ShadowDef *def;
    DrawObjFull *other;
    f32 dist;
    f32 reach;
    f32 most;
    f32 gap;

    hit = 0;
    best = -1;
    bestHow = best;
    most = kEpsilon;
    for (k = 0; k < gPushEntryCount; k++) {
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
            get_shape_point(other, &centre.x, def->bones1[0], def->bones1[1], def->offsets1[0], def->offsets1[1]);
            reach = shape->boundRadius + (f32)def->size;
            dist = flvecCalcDistance(&centre.x, shape->middle);
        } else if (def->kind == HIT_SHAPE_CAPSULE) {
            get_shape_point(other, &end1.x, def->bones1[0], def->bones1[1], def->offsets1[0], def->offsets1[1]);
            get_shape_point(other, &end2.x, def->bones2[0], def->bones2[1], def->offsets2[0], def->offsets2[1]);
            centre.x = 0.5f * (end1.x + end2.x);
            centre.y = 0.5f * (end1.y + end2.y);
            centre.z = 0.5f * (end1.z + end2.z);
            reach = shape->boundRadius + ((f32)def->size + flvecCalcDistance(&end1.x, &centre.x));
            dist = flvecCalcDistance(&centre.x, shape->middle);
            how |= PAIR_SPHERE_CAPSULE;
        }
        gap = reach - dist;
        if (gap <= most) {
            continue;
        }
        if (gPushEntries[i].kind == HIT_KIND_CHARACTER) {
            to.x = centre.x - shape->middle[0];
            /* match: y and z go through arrays of numbers; as to.y and to.z the function is six instructions shorter.
               */
            ((f32 *)&to)[1] = ((f32 *)&centre)[1] - ((f32 *)&shape->middle)[1];
            ((f32 *)&to)[2] = ((f32 *)&centre)[2] - ((f32 *)&shape->middle)[2];
            if (flvecInnerProduct(o->forward, &to.x) < 0.0f) {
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
    other = gPushEntries[best].obj;
    build_hit_shape(other, &otherShape, best);
    memset(&push, 0, 12);
    switch (bestHow) {
    case PAIR_SPHERE_SPHERE:
        hit = test_sphere_overlap(shape->middle, otherShape.middle, shape->radius, otherShape.radius, &push.x);
        break;
    case PAIR_CAPSULE_SPHERE:
        hit = test_capsule_sphere_overlap(shape, otherShape.middle, &push.x, otherShape.radius);
        break;
    case PAIR_SPHERE_CAPSULE:
        hit = test_capsule_sphere_overlap(&otherShape, shape->middle, &push.x, shape->radius);
        Vec3_Scale(&push.x, &push.x, -1.0f);
        break;
    case PAIR_CAPSULE_CAPSULE:
        hit = test_capsule_capsule_overlap(&otherShape, shape, &push.x);
        break;
    }
    if (hit) {
        if (o->type == ACTOR_TYPE_PLAYER) {
            o->hasTarget = 1;
            o->targetId = (s32)other;
        }
        if (other->type == ACTOR_TYPE_PLAYER) {
            other->hasTarget = 1;
            other->targetId = (s32)o;
        }
    }
    if (gPushEntries[i].kind == HIT_KIND_CHARACTER || gPushEntries[i].kind == HIT_KIND_ENEMY) {
        if (hit) {
            push_actor_pair_apart(i, best, &push.x);
        } else {
            o->pairFrames = 0;
        }
    } else if (hit) {
        o->pos[0] = o->prevPos[0];
        o->pos[2] = o->prevPos[2];
    }
    return hit;
}
