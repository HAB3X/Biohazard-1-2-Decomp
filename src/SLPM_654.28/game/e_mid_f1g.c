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
