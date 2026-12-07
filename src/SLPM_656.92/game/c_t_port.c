#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"

typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} ObjLayer;
typedef struct {
    u8 first;           /* 0x0: its first layer */
    u8 nlayers;         /* 0x1 */
    u8 kind;            /* 0x2: 0 and 2 by frame/100 and frame%100; 1 through an index */
    u8 pad3;
    u16 ids[1];         /* 0x4 */
} MotionSet;
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;        /* 0x70 */
} AnimRoot;
typedef struct {
    void *anim;
    AnimRoot *root;     /* 0x4 */
} ObjAnim;
#define R(o) ((f32 *)(o)->unk4E4)
void flCalcTransVelocity(f32 from, f32 to, f32 *out, AnimRoot *root);
void flSetMotionEx(void *anim, s32 id, u16 layer);
void func_00192BD0(void *anim, f32 frame, u16 layer);
void copy_track_specific_model_node_transforms_to_secondary_bank_candidate(DrawObjFull *o, u16 layer);
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a);
u8 blend_actor_animation_track_and_root_motion_candidate_0055C190(DrawObjFull *o, u16 layer);
void *memset(void *p, s32 c, u32 n);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);

/* File 2's copy of configure_actor_animation_track_candidate (src/shared/game/objmot.c has File 1's): the same start of a
   motion on one layer, but the motion index table's entry is masked with 0x7FFF and the end has no fix-up of the loop
   length (unkC).
   match: the layer's address and the index-table read are written as byte-address sums (so the operands join in the
   original's order), as in File 1's version. */
s32 configure_actor_animation_track_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend) {
    ObjLayer *l = (ObjLayer *)((s32)o + ((u32)layer << 5) + 0x1E4);
    ObjAnim *a = *(ObjAnim **)o->model;
    f32 speed;
    f32 scale;
    u32 id;

    if (motion & 0x4000) {
        return 1;
    }
    if (motion >= 2000) {
        return 1;
    }
    switch (ms->kind) {
    case 0:
    case 2:
        id = ms->ids[(layer - ms->first) + (motion / 100 * 200 + motion % 100 * ms->nlayers)];
        break;
    case 1:
        id = ms->ids[(*(u16 *)((u8 *)ms + 0xFA4 + (motion & 0x7FFF) * 2) & 0x7FFF) + layer];
        if (id == 0 && layer == 2) {
            find_and_clear_animation_track_links(a->anim, layer);
            memset(l, 0, sizeof(ObjLayer));
            return 1;
        }
        break;
    }
    if (id == 0) {
        return 1;
    }
    l->motion = motion;
    l->start = start;
    if (D_00306590.unkC) {
        speed = 2.0f;
    } else {
        speed = 1.0f;
    }
    blend /= speed;
    l->blendFrames = blend;
    l->flags &= ~8;
    l->flags &= ~0x10;
    if (blend != 0.0f) {
        if (blend < 0.0f) {
            l->flags |= 0x10;
            blend = flAbs(blend);
            l->blendFrames = blend;
        }
        l->flags |= 8;
        l->blendStep = 1.0f / (1.0f + blend);
        l->blendPos = 0.0f;
        copy_track_specific_model_node_transforms_to_secondary_bank_candidate(o, layer);
        if (layer == 0) {
            *(Vec3f *)&R(o)[6] = *(Vec3f *)&R(o)[0];
        }
    }
    id = (u16)id;
    flSetMotionEx(a->anim, id, layer);
    func_00192BD0(a->anim, start, layer);
    if (layer == 0) {
        if (start < speed) {
            R(o)[9] = 0.0f;
            R(o)[10] = 0.0f;
            R(o)[11] = 0.0f;
            consume_model_root_translation_delta(o, a);
        } else {
            switch (o->type) {
            case 0:
            case 1:
                scale = o->unkBA8;
                break;
            default:
                scale = 1.0f;
            }
            flCalcTransVelocity(start - speed * scale, start, R(o), a->root);
            *(Vec3f *)&R(o)[9] = a->root->delta;
            a->root->delta.x = 0.0f;
            a->root->delta.y = 0.0f;
            a->root->delta.z = 0.0f;
        }
        *(Vec3f *)&R(o)[3] = *(Vec3f *)&R(o)[0];
    }
    blend_actor_animation_track_and_root_motion_candidate_0055C190(o, layer);
    l->unk4 = flGetMotionSetTime(id);
    l->unkC = flGetMotionSetLoopInfo(id, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
    if ((s32)l->unk4 % 2 != 0) {
        l->unk4 -= 1.0f;
    }
    return 0;
}
