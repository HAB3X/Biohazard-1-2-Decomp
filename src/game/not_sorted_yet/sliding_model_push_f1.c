// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > not sorted yet > sliding_model_push_f1.c */
/* The sliding model (a big room part, run as an enemy, that slides back and forth along a track) pushing characters out
   of its way. The rest of it is in effects_pools_and_room_camera.c.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "hit_shapes.h"
#include "sliding_model.h"

/* The part of the sliding model's record that says where its solid floor rectangle is. */
typedef struct {
    u8 pad0[0x4C];
    f32 offset[3]; /* 0x4C: the rectangle's middle, from the model's place */
    f32 half[3];   /* 0x58: half its size each way */
} SlidingRectDef;

/* The sliding model as an enemy, with the pointer to that record. */
typedef struct {
    u8 pad0[0xC40];
    SlidingRectDef *rect; /* 0xC40 */
} SlidingModelView;

/* Pushes every registered character, NPC and enemy that touches the sliding model out of its floor rectangle, along the
   axis it is least far in on. A character's body is a circle at its shadow's point, or half way between the two points
   when its shape has two.
   When the game runs it: once a frame from SlidingModel_Update. In: t, the sliding model. Out: nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void SlidingModel_PushActorsOut(Thing *t) {
    ShadowDef def;
    f32 points[2][3];
    SlidingRectDef *rect = ((SlidingModelView *)t)->rect;
    f32 signX, signZ, radius, centreX, centreZ, halfX, halfZ;
    HitEntry *entry;
    DrawObjFull *o;
    s32 left;
    s32 used;

    left = D_0023BD94;
    centreX = t->pos[0] + rect->offset[0];
    centreZ = t->pos[2] + rect->offset[2];
    halfX = rect->half[0];
    halfZ = rect->half[2];
    if (left == 0) {
        return;
    }
    entry = D_00386650;
    do {
        if (entry->mask != 0 && (entry->kind & (HIT_KIND_CHARACTER | HIT_KIND_ENEMY)) != 0) {
            o = entry->obj;
            def = *(ShadowDef *)o->shadowDef;
            used = average_joint_points(o, (s8 *)def.bones1, (f32 (*)[3])&def.offsets1, points[0]);
            radius = def.size;
            if (radius > 0.0f && used != 0) {
                signZ = 1.0f;
                signX = signZ;
                if (def.kind == HIT_SHAPE_SPHERE) {
                    /* inX, inZ: how far into the rectangle the body is, each way (0: outside) */
                    f32 inX = points[0][0] - centreX;
                    f32 inZ;

                    if (inX < 0.0f) {
                        signX = -1.0f;
                        inX *= signX;
                    }
                    inX = (halfX + radius) - inX;
                    if (inX < 0.0f) {
                        inX = 0.0f;
                    }
                    inZ = points[0][2] - centreZ;
                    if (inZ < 0.0f) {
                        signZ = -1.0f;
                        inZ *= signZ;
                    }
                    inZ = (halfZ + radius) - inZ;
                    if (inZ < 0.0f) {
                        inZ = 0.0f;
                    }
                    if (inX > 0.0f && inZ > 0.0f) {
                        if (inZ > inX) {
                            o->pos[0] += inX * signX;
                        } else {
                            o->pos[2] += inZ * signZ;
                        }
                    }
                } else if (def.kind == HIT_SHAPE_CAPSULE) {
                    if (average_joint_points(o, (s8 *)def.bones2, (f32 (*)[3])&def.offsets2, points[1]) != 0) {
                        f32 inX;
                        f32 inZ;

                        points[0][0] = (points[0][0] + points[1][0]) / 2.0f;
                        points[0][2] = (points[0][2] + points[1][2]) / 2.0f;
                        inX = points[0][0] - centreX;
                        if (inX < 0.0f) {
                            signX = -1.0f;
                            inX *= signX;
                        }
                        inX = (halfX + radius) - inX;
                        if (inX < 0.0f) {
                            inX = 0.0f;
                        }
                        inZ = points[0][2] - centreZ;
                        if (inZ < 0.0f) {
                            signZ = -1.0f;
                            inZ *= signZ;
                        }
                        inZ = (halfZ + radius) - inZ;
                        if (inZ < 0.0f) {
                            inZ = 0.0f;
                        }
                        if (inX > 0.0f && inZ > 0.0f) {
                            if (inZ > inX) {
                                o->pos[0] += inX * signX;
                            } else {
                                o->pos[2] += inZ * signZ;
                            }
                        }
                    }
                }
            }
        }
        left--;
        entry++;
    } while (left != 0);
}
