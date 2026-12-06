/* GAME.BIN (both games) */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern Vec3 D_006FC280;
extern Vec3 D_006FC290;
extern Vec3 D_006FD210;
extern Vec3 D_006FD220;
s32 func_00346C50(f32 *a, f32 *b);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
void flQuatCnv(f32 *q, f32 *m);
void func_00340410(f32 *out, f32 *a, f32 *b);
void quaternion_xyzw_multiply_candidate(f32 *a, f32 *b, f32 *out);
void flvecApplyMat33_2(f32 *v, f32 *m);

typedef struct {
    u8 pad00[0x38];
    f32 pos[3];
    u8 pad44[VER(0xD00, 0xD18) - 0x44];
    f32 dir[4];
} AlignView;

s16 calculate_actor_6c_target_heading_in_selected_alignment_frame_candidate(AlignView *v, f32 *target) {
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_006FC280;
    Vec3 a = D_006FC290;
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    switch (FIELD(v, u8, VER(0xBA3, 0xBBB))) {
    case 0:
        r = func_00346C50(v->pos, target);
        break;
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(v->dir, &b.x, q0);
        flQuatCnv(q0, m);
        func_00340410(&rel.x, target, v->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    case 2:
        build_direction_pair_quaternion_from_normalized_sum_candidate(&a.x, v->dir, q2);
        build_direction_pair_quaternion_from_normalized_sum_candidate(v->dir, &b.x, q1);
        quaternion_xyzw_multiply_candidate(q2, q1, q0);
        flQuatCnv(q0, m);
        func_00340410(&rel.x, target, v->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    }
    return r;
}

s16 compute_actor_6d_target_heading_in_alignment_frame_candidate(AlignView *v, f32 *target) {
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_006FD210;
    Vec3 a = D_006FD220;
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    switch (FIELD(v, u8, VER(0xBA3, 0xBBB))) {
    case 0:
        r = func_00346C50(v->pos, target);
        break;
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(v->dir, &b.x, q0);
        flQuatCnv(q0, m);
        func_00340410(&rel.x, target, v->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    case 2:
        build_direction_pair_quaternion_from_normalized_sum_candidate(&a.x, v->dir, q2);
        build_direction_pair_quaternion_from_normalized_sum_candidate(v->dir, &b.x, q1);
        quaternion_xyzw_multiply_candidate(q2, q1, q0);
        flQuatCnv(q0, m);
        func_00340410(&rel.x, target, v->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    }
    return r;
}
