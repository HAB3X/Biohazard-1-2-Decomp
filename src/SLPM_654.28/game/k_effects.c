/* GAME.BIN (File 1): per-frame effect tasks. */

#include "common.h"
#include "gamedecl.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "model.h"

/* A falling-pose effect (a body part or an item that tumbles forward and lands). */
typedef struct FallingPose {
    u8 pad00;
    s8 visible;             /* 0x001 */
    u8 pad02[0x8 - 0x2];
    u8 step;                /* 0x008 */
    u8 pad09[0x28 - 0x9];
    s32 owner;              /* 0x028: the actor it came from */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x90 - 0x44];
    s16 angle[3];           /* 0x090 */
    u8 pad96[0xC4 - 0x96];
    f32 fallSpeed;          /* 0x0C4 */
    u8 padC8[0xD0 - 0xC8];
    f32 gravity;            /* 0x0D0 */
    u8 padD4[0x115 - 0xD4];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floorY;             /* 0x170 */
} FallingPose;

extern f32 D_00239D50;          /* the fall acceleration */
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void attach_contact_descriptor_from_three_banks_to_owner_packet(void *o, s32 a, s32 b);
void request_actor_bone_offset_child_resource64_with_callback580230_candidate(void *o);
void construct_actor_bone_offset_resource65_with_callback57fd50_candidate(void *o);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *o);
void request_spatial_actor_sound_bank12(s32 owner, s32 sound, s32 a);
void flmatInit(f32 *m);

/* Per-frame task of a falling-pose effect: the first step starts the fall (speed -2 and the floor height under it); the second
   moves it forward by 1.5 times its facing, drops it by the fall speed and, when it reaches the floor, lands it,
   marks it done, frees its pose work and plays the landing sound of its owner. */
void advance_forward_falling_pose_effect_and_request_owner_sound_on_floor_contact(FallingPose *e) {
    f32 rot[16];
    f32 moved[3];
    f32 forward[3];
    u8 kind;

    flmatInit(rot);
    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 1;
        e->fallSpeed = -2.0f;
        e->gravity = D_00239D50;
        e->floorY = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        attach_contact_descriptor_from_three_banks_to_owner_packet(e, 3, 1);
        request_actor_bone_offset_child_resource64_with_callback580230_candidate(e);
        construct_actor_bone_offset_resource65_with_callback57fd50_candidate(e);
        break;
    case 1:
        func_00340210(e->angle[0], e->angle[1], e->angle[2], rot);
        forward[0] = 0.0f;
        forward[1] = 0.0f;
        forward[2] = 1.0f;
        flvecApplyMat33(moved, forward, rot);
        e->pos[0] += (f32)(1.5 * moved[0]);
        e->pos[2] += (f32)(1.5 * moved[2]);
        e->pos[1] += e->fallSpeed;
        if (e->pos[1] > e->floorY) {
            e->fallSpeed += e->gravity;
            break;
        }
        e->step++;
        e->pos[1] = e->floorY;
        e->flags115 |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        request_spatial_actor_sound_bank12(e->owner, 7, 0);
        break;
    }
}

void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s16 rx, s16 ry, s16 rz, Mat44 *m);

/* The parts of a moving thing that the step uses. */
typedef struct {
    u8 pad0[8];
    u8 act[4];          /* 0x08 */
    u8 padC[0x38 - 0xC];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x50 - 0x44];
    f32 mtx[16];        /* 0x50 */
    s16 rot[3];         /* 0x90 */
    u8 pad96[0xD8 - 0x96];
    f32 velocity[3];    /* 0xD8 */
    f32 push[3];        /* 0xE4 */
} StepView;


Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void func_005BA250(Obj250L *fx);
void update_effect_with_random_yaw(Obj250L *e);


f32 flvecCalcDistance(const f32 *a, const f32 *b);
f32 flAbs(f32 x);
void flvecNormalize(f32 *v);


void flmatGetTrans(f32 *out, const f32 *m);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d, u8 *kind);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(Thing *t, s32 a, f32 *pos);

/* Plays the effect's start sound once, then casts a segment 30 units down from pos onto the floor; on the first hit it
   marks the effect and starts the splash child where the segment ended. */
void func_00547E10(Obj250L *e, f32 *pos) {
    s32 kind;
    Thing *actor = *(Thing **)e->unk28;
    Vec3 trans;
    Vec3 normal;
    Vec3 to;
    Vec3 from;
    Vec3 hit;

    if (e->unk10 == 0) {
        request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(actor, e->unk12, pos);
    }
    if (e->unk8[3] == 0) {
        flmatGetTrans(&trans.x, (f32 *)&e->unk50);
        to = *(Vec3 *)pos;
        from = *(Vec3 *)pos;
        to.y -= 30.0f;
        if (query_grid_b_first_list_with_triangle_segment_hit_candidate(&from.x, &to.x, &trans.x, &normal.x, 0, 0, (u8 *)&kind) != 0) {
            e->unk8[3] = 1;
            hit.x = pos[0];
            hit.y = 3.0f + trans.y;
            hit.z = pos[2];
            create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, &hit.x, 0xFFFF, 0x6A, 0, 0x1A193);
            e->unk8[2] = 1;
        }
    }
}

void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *fx, f32 a, f32 b, f32 c);
void update_sampled_effect_fade_out(Obj250L *e);
extern f32 D_00239CF0;
extern f32 D_00239D80;
extern f32 D_00239CCC;

/* The tint scale of a marker effect, which Obj250L does not name. */
typedef struct {
    u8 pad0[0xA8];
    f32 tint;               /* 0x0A8 */
} TintedEffect;


