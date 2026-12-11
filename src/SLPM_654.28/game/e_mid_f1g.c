/* GAME.BIN (File 1): delayed and sampled effect routines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

/* The members of a sampled effect that effect.h does not name yet: the table of its child's source object at 0x1F4, a heading at 0x9C and a child scale at 0xCC. */
typedef struct {
    u8 pad0[0x9C];
    s16 heading;
    u8 pad9E[0xCC - 0x9E];
    f32 childScale;
    u8 padD0[0x1F4 - 0xD0];
    u8 *source;
} SampleView;

/* The scale members of an effect's child part. */
typedef struct {
    u8 pad0[0x38];
    f32 scale[3];
} ChildScale;

/* The heading member of an effect's child part. */
typedef struct {
    u8 pad0[0x34];
    s16 heading;
} ChildHeading;

/* The members of a fading effect that effect.h does not name yet: the table of its child's source object at 0x1F4 and the fade level at 0x214. */
typedef struct {
    u8 pad0[0x1F4];
    u8 *source;
    u8 pad1F8[0x214 - 0x1F8];
    f32 fade;
} FadeEffectView;

/* The members of a spinning effect that effect.h does not name yet: its angles and spins, its velocity and acceleration, and its fade level. */
typedef struct {
    u8 pad0[0x90];
    s16 rot[3];
    u8 pad96[0x98 - 0x96];
    s16 spin[3];
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];
    f32 acc[3];
    u8 padD8[0x214 - 0xD8];
    f32 fade;
} SpinView;

void add_delta_clamped_to_channels(Obj250L *e, f32 delta);
void adjust_child_position_relative_to_camera_candidate(f32 range, Obj250L *e, void *part);
void build_render_work_matrix_from_short_angles_and_position_candidate(Obj250L *e);
void flvecApplyMat33_2(f32 *v, f32 *m);
u16 func_001ADEF0(s32 n);
s32 func_00620530(Obj250L *p);
f32 func_3400C0(s32 angle);
void func_340310(s32 x, s32 y, s32 z, f32 *m);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
s32 sample_child_transform_into_matrix_work_candidate(Obj250L *e, void *part, s32 id);
s32 sample_child_transform_with_flags_and_actor_offsets_candidate(Obj250L *e, void *part, s32 id, s32 flags);

/* The four angles of a piece. */
typedef struct {
    s16 x, y, z, w;
} PieceAngles;

/* The members of an effect's child part that effect.h does not name yet: its flags, the transform it is given and its two cleared words. */
typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0xC - 8];
    f32 origin[3];
    u8 pad18[0x1C - 0x18];
    s32 unk1C;
    s32 unk20;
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

extern u8 D_003062E0[];
void flmatInvert(f32 *out, const f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void sample_scene_track_group_into_piece_scale_translation_and_angle_channels(Obj250L *e, SampledXform *x, u16 group, s32 id);
void sample_piece_type_eleven_channels_as_one_minus_value_over_sixteen(Obj250L *e, void *part);

/* Samples one child part's scale, translation and angles from the effect's scene track and places them in the part's transform; returns 1, or 0 when there is no part or no track id. */
s32 sample_child_transform_into_matrix_work_candidate(Obj250L *e, void *part, s32 id) {
    ChildXform *p = part;
    SampledXform x;
    Vec3 out;
    f32 inv[16];

    if (id != 0) {
        if (p != 0) {
            x.trans.x = x.trans.y = x.trans.z = 0.0f;
            x.scale.x = x.scale.y = x.scale.z = 1.0f;
            x.rot.x = x.rot.y = x.rot.z = 0;
            sample_scene_track_group_into_piece_scale_translation_and_angle_channels(e, &x, e->unk206, id - 1);
            sample_piece_type_eleven_channels_as_one_minus_value_over_sixteen(e, p);
            if (e->mtx != 0) {
                flvecApplyMat33((f32 *)&out, (f32 *)&x.trans, (f32 *)e->mtx);
            } else {
                out = x.trans;
            }
            if (p->flags & 0x80000) {
                flmatInvert(inv, (f32 *)D_003062E0);
                flvecApplyMat33_2((f32 *)&out, inv);
            }
            p->pos[0] = e->ofs[0] + out.x;
            p->pos[1] = e->ofs[1] + out.y;
            p->pos[2] = e->ofs[2] + out.z;
            p->rot = x.rot;
            p->scale = x.scale;
            p->origin[0] = ((ChildOriginView *)e)->origin[0];
            p->origin[1] = ((ChildOriginView *)e)->origin[1];
            p->origin[2] = ((ChildOriginView *)e)->origin[2];
            p->unk20 = 0;
            p->unk1C = 0;
            return 1;
        }
    }
    return 0;
}

/* A delayed effect that samples the transform of each of its child parts every frame: waits out its delay, then runs until its timer ends, when it restarts, holds or releases itself by its completion mode. */
void update_sampled_effect(Obj250L *e) {
    u8 *base;
    s32 i;

    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->unk1 = 0;
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)(((SampleView *)e)->source + 0x18);
    case 1:
        switch (e->unk8[1]) {
        case 0:
            if (--e->unkC >= 0) {
                return;
            }
            e->unk1 = 1;
            e->unk8[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
        case 1:
            e->unkE -= 2;
            base = (u8 *)e + 0x114;
            if (e->unkE < 0) {
                if (e->unk1FF == 2) {
                    e->unk8[1]++;
                } else {
                    e->unk8[0] = 0;
                    e->unk8[1] = 0;
                    if (e->unk1FF == 1) {
                        if (e->flags & 0x2000) {
                            release_render_work_child_matrix_records_candidate(e);
                        }
                        func_00620530(e);
                    } else {
                        e->unkE = e->unk240;
                        e->unk10 = 0;
                    }
                }
                return;
            }
            for (i = 0; i < e->nparts; i++) {
                e->unkF4[i] = sample_child_transform_into_matrix_work_candidate(e, *(void **)(base + i * 4 + 0x20), *(s16 *)(base + i * 2));
            }
            e->unk10 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

/* A delayed effect that scales each of its child parts by one random value and keeps the part in front of the camera while it samples them every frame; releases itself when its timer ends. */
void update_sampled_effect_random_scale(Obj250L *e) {
    SampleView *v = (SampleView *)e;
    ChildScale *part;
    u8 *base;
    s32 i;

    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->unk1 = 0;
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)(v->source + 0x18);
    case 1:
        switch (e->unk8[1]) {
        case 0:
            if (--e->unkC >= 0) {
                return;
            }
            e->unk1 = 1;
            e->unk8[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
            v->heading = (func_001ADEF0(1) & 0xF) << 12;
            v->childScale = func_3400C0((s16)((func_001ADEF0(1) & 0xF) << 12)) / 2.0f;
        case 1:
            e->unkE -= 2;
            base = (u8 *)e + 0x114;
            if (e->unkE < 0) {
                if (e->flags & 0x2000) {
                    release_render_work_child_matrix_records_candidate(e);
                }
                func_00620530(e);
                return;
            }
            for (i = 0; i < e->nparts; i++) {
                part = *(ChildScale **)(base + i * 4 + 0x20);
                if (sample_child_transform_into_matrix_work_candidate(e, part, *(s16 *)(base + i * 2)) != 0) {
                    part->scale[0] = part->scale[1] = part->scale[2] = v->childScale;
                    adjust_child_position_relative_to_camera_candidate(45.0f, e, part);
                    e->unkF4[i] = 1;
                } else {
                    e->unkF4[i] = 0;
                }
            }
            e->unk10 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

/* A delayed effect that gives its second child part a random heading while it samples the parts every frame; at the end of its timer it restarts, holds or releases itself by its completion mode. */
void update_sampled_effect_random_heading(Obj250L *e) {
    SampleView *v = (SampleView *)e;
    ChildHeading *part;
    u8 *base;
    s32 i;

    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->unk1 = 0;
        e->unk1F8 = *(s32 *)(v->source + 0x18);
    case 1:
        switch (e->unk8[1]) {
        case 0:
            if (--e->unkC >= 0) {
                return;
            }
            e->unk1 = 1;
            e->unk8[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
            v->heading = (func_001ADEF0(1) & 0xF) << 12;
        case 1:
            e->unkE -= 2;
            base = (u8 *)e + 0x114;
            if (e->unkE < 0) {
                if (e->unk1FF == 2) {
                    e->unk8[1]++;
                } else {
                    e->unk8[0] = 0;
                    e->unk8[1] = 0;
                    if (e->unk1FF == 1) {
                        if (e->flags & 0x2000) {
                            release_render_work_child_matrix_records_candidate(e);
                        }
                        func_00620530(e);
                    } else {
                        e->unkE = e->unk240;
                        e->unk10 = 0;
                    }
                }
                return;
            }
            for (i = 0; i < e->nparts; i++) {
                part = *(ChildHeading **)(base + i * 4 + 0x20);
                if (sample_child_transform_into_matrix_work_candidate(e, part, *(s16 *)(base + i * 2)) != 0) {
                    if (i == 1) {
                        part->heading = v->heading;
                    }
                    e->unkF4[i] = 1;
                } else {
                    e->unkF4[i] = 0;
                }
            }
            e->unk10 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

/* A delayed effect that samples its child parts while it holds, then waits and fades the child scalars down before it releases itself. */
void update_sampled_effect_fade_out(Obj250L *e) {
    FadeEffectView *v = (FadeEffectView *)e;
    u8 *base;
    s32 i;

    switch (e->unk8[0]) {
    case 0:
        if (--e->unkC >= 0) {
            break;
        }
        e->unk8[0]++;
        e->unk1 = 1;
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)(v->source + 0x18);
        e->pos.x = e->ofs[0];
        e->pos.y = e->ofs[1];
        e->pos.z = e->ofs[2];
        if (e->unk23E & 0x80) {
            e->unk92 = func_001ADEF0(1);
            e->unk23E |= 2;
        }
    case 1:
        base = (u8 *)e + 0x114;
        if (e->unkE < 0) {
            e->unk8[0] = 2;
            break;
        }
        for (i = 0; i < e->nparts; i++) {
            e->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(e, *(void **)(base + i * 4 + 0x20), *(s16 *)(base + i * 2), e->unk23E);
        }
        e->unkE -= 2;
        e->unk10 += 2;
        break;
    case 2:
        if (--e->unk12 < 0) {
            e->unk8[0] = 3;
        }
        break;
    case 3:
        v->fade -= e->unkF0;
        if (v->fade < 0.0f) {
            if (e->flags & 0x2000) {
                release_render_work_child_matrix_records_candidate(e);
            }
            func_00620530(e);
            break;
        }
        add_delta_clamped_to_channels(e, -e->unkF0);
        break;
    }
}

/* A delayed effect that starts spinning in a random direction once its delay is over and moves under its acceleration, until it has faded out or run for too long. */
void update_spinning_effect(Obj250L *e) {
    SpinView *v = (SpinView *)e;
    f32 m[16];

    if (e->unk8[0] == 0) {
        if (--e->unkC < 0) {
            e->unk1 = 1;
            e->unk8[0] = 1;
            func_340310(0, func_001ADEF0(1) & 0xFFFF, 0, m);
            flvecApplyMat33_2(v->vel, m);
            flvecApplyMat33_2(v->acc, m);
            v->rot[0] = v->spin[1] = func_001ADEF0(1);
            v->rot[1] = v->spin[2] = func_001ADEF0(1);
            v->rot[2] = v->spin[0] = func_001ADEF0(1);
            build_render_work_matrix_from_short_angles_and_position_candidate(e);
            return;
        }
        e->unk1 = 0;
        return;
    }
    v->rot[0] += v->spin[0];
    v->rot[1] += v->spin[1];
    v->rot[2] += v->spin[2];
    e->pos.x += v->vel[0];
    e->pos.y += v->vel[1];
    e->pos.z += v->vel[2];
    v->vel[0] += v->acc[0];
    v->vel[1] += v->acc[1];
    v->vel[2] += v->acc[2];
    build_render_work_matrix_from_short_angles_and_position_candidate(e);
    if (--e->unk12 < 0) {
        v->fade -= e->unkF0;
        if (v->fade < 0.0f || e->unk12 < -1000) {
            release_render_work_child_matrix_records_candidate(e);
            func_00620530(e);
        }
    }
}

/* The members of an effect that effect.h does not name yet: the matrix of its parent at 0x1F0. */
typedef struct {
    u8 pad0[0x1F0];
    f32 *parent;
} ParentView;

/* The members of an effect's child part used to place it: position at 0x24, angles at 0x30, scale at 0x38. */
typedef struct {
    u8 pad0[0x24];
    f32 pos[3];
    s16 rot[3];
    u8 pad36[0x38 - 0x36];
    f32 scale[3];
} ChildPlace;

extern f32 D_3062E0[];
void add_matrix_translation_xyz(f32 *m, f32 x, f32 y, f32 z);
void compose_basis_diagonal_scale_from_vector(f32 *m, f32 *s);
void flmatGetTrans(f32 *out, const f32 *m);
void func_340210(s32 x, s32 y, s32 z, f32 *m);
void func_340290(s32 x, s32 y, s32 z, f32 *m);

/* Builds the matrix of an effect's child part from its scale, angles and position, turned by its parent's matrix or the camera's, and moved by the parent's position. */
void compose_child_matrix_from_parent_camera_flags_and_pose_candidate(Obj250L *e, ChildPlace *part, s32 flags, f32 *out) {
    f32 m[16];
    f32 t[3];
    ParentView *v = (ParentView *)e;

    t[2] = 0.0f;
    t[1] = 0.0f;
    t[0] = 0.0f;
    if (flags & 0x800) {
        flmatInvert(m, D_3062E0);
        if (v->parent != NULL) {
            flmatGetTrans(t, v->parent);
        }
    } else if (v->parent == NULL) {
        flmatInit(m);
    } else {
        flmatCopy(m, v->parent);
        flmatGetTrans(t, m);
    }
    flmatInit(out);
    compose_basis_diagonal_scale_from_vector(out, part->scale);
    if (((u8 *)e)[3] == 0x12) {
        func_340290(part->rot[0], part->rot[1], part->rot[2], out);
    } else {
        func_340210(part->rot[0], part->rot[1], part->rot[2], out);
    }
    flmatMul33_2(out, m);
    add_matrix_translation_xyz(out, part->pos[0], part->pos[1], part->pos[2]);
    add_matrix_translation_xyz(out, t[0], t[1], t[2]);
}
