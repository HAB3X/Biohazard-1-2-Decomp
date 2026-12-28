/* BOTH GAMES | include > actor_start_whole_model_motion_f1_decls.h */
#ifndef ACTOR_START_WHOLE_MODEL_MOTION_F1_DECLS_H
#define ACTOR_START_WHOLE_MODEL_MOTION_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "shared_types.h"

/* The root bone of a model's skeleton, as far as how far its motion moved it. */
typedef struct {
    u8 unk0[0x70];
    Vec3 delta;         /* 0x70 */
} MotionRoot;

/* A model's skeleton and its root bone. */
typedef struct {
    void *anim;
    MotionRoot *root;   /* 0x04 */
} ModelMotion;

/* An actor, as far as how its motion moves it. */
typedef struct {
    u8 unk0[0x4E4];
    Vec3 move;          /* 0x4E4: its motion's own move this frame (Actor.rootMove) */
    u8 unk4F0[0xC];
    Vec3 savedMove;     /* 0x4FC: a copy of move, kept as a blend starts */
    Vec3 delta;         /* 0x508: the root bone's move, taken off the bone */
} RootMotion;

s32 bind_motion_offsets_to_nodes(FlBone *root, s32 motion);
s32 sample_whole_node_tree_tail_adapter(FlBone *b, f32 frame);
void consume_model_root_translation_delta();
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b);

#endif
