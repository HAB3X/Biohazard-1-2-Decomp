/* BOTH GAMES | include > effect_child_pose.h */
#ifndef EFFECT_CHILD_POSE_H
#define EFFECT_CHILD_POSE_H
/* What Effect_SamplePartPose works with (effects/pool: pool_f1.c in File 1, pool_create_child_f2.c in File 2): a
   child part's transform members, the pose the scene track gives it, and the effect's child origin. */

#include "common.h"
#include "effect.h"
#include "effect_parts.h"

/* The members of an effect's child part that effect.h does not name yet: its flags, the transform it is given and its
   two cleared words. */
typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0xC - 8];
    union {
        f32 origin[3];
        f32 colour[3];  /* 0x0C: red, green, blue */
    };
    u8 pad18[0x1C - 0x18];
    union {
        struct {
            s32 unk1C;
            s32 unk20;
        };
        s32 slide[2];   /* 0x1C: how far its picture has slid across and down; as whole numbers, to clear them */
    };
    f32 pos[3];
    PieceAngles rot;
    Vec3 scale;
} ChildXform;

/* The scale, translation and angles the scene track gives a piece. */
typedef struct {
    Vec3 trans;
    Vec3 scale;
    PieceAngles rot;
} SampledXform;

/* The child origin of a sampled effect at 0x208, which effect.h does not name yet. */
typedef struct {
    u8 pad0[0x208];
    f32 origin[3];
} ChildOriginView;

/* The scene effect's texture offsets (a larger record; only these are written). */
typedef struct TextureOffsets {
    u8 unk0[0x1C];
    f32 u;              /* 0x1C */
    f32 v;              /* 0x20 */
} TextureOffsets;

void Effect_SampleTrackPose(Obj250L *e, SampledXform *x, u16 group, s32 id);
void Effect_SampleTextureOffsets(Obj250L *p, TextureOffsets *uv, u16 track, s32 group);

#endif
