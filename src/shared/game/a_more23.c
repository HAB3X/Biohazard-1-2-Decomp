/* GAME.BIN: camera cuts and small effect updates (gate functions). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "vu0.h"
#include "gamedecl.h"

u16 func_001ADEF0(s32 n);
s32 func_005436F0(void *p);
void func_00620530(Obj250L *p);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
f32 evaluate_float_time_pairs_linear_and_mark_end_candidate(void *keys, s32 frame, s32 count, s32 *end);
u8 sample_child_transform_into_matrix_work_candidate(Obj250L *p, void *part, s32 id);
u8 sample_child_transform_with_flags_and_actor_offsets_candidate(Obj250L *p, void *part, s16 id, s16 a);
void adjust_child_position_relative_to_camera_candidate(Obj250L *p, void *part, f32 dist);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *o, s32 act, s32 step);
void flmatGetTrans(f32 *out, const f32 *m);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
Obj250L *allocate_actor_owned_surface_effect_from_mode_table_candidate(s32 owner, s32 kind, f32 *pos);
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant);
void resolve_global_scene_track_header_and_relative_group_pointer(s32 unused, void **out, s32 n);
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, void *def, void *parts, s32 mask);
void update_delayed_sampled_effect_with_restart_release_or_hold_completion_modes(Obj250L *p);
f32 fractional_part_discarding_integer_component(f32 x);

extern u16 D_003065AA[];
extern u16 D_003065AC[];
extern u32 D_0048ADA0[];
extern Obj250L *D_0023BDDC;
extern u16 D_0023A794[4];
extern u16 D_0023A798[4];
extern f32 D_00239D44;
extern u8 D_00343030[];
extern u8 D_006D5A20[];
extern u8 D_006D5A30[];

f32 Key_Interpolate(void *keys, s32 frame, s32 n);
void initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(Obj250L *p, void *scratch);

/* One channel group of a camera chunk: the channels in the mask share these keys. */
typedef struct CutEntry {
    u32 unk0;
    u32 mask;           /* 0x04: bit (5 + channel) per channel */
    u32 keyCount;       /* 0x08 */
    u32 size;           /* 0x0C: bytes to the next entry */
    CutKey keys[1];     /* 0x10 */
} CutEntry;

/* A camera chunk: the entries follow at 0x24. */
typedef struct CutChunk {
    u8 unk0[0x1C];
    u32 entryCount;     /* 0x1C */
    u32 unk20;
} CutChunk;

typedef struct CurveRef {
    void *keys;
    s32 count;
} CurveRef;

typedef struct CurveMatrixOwner {
    u8 unk0[0x180];
    f32 matrix[16];     /* 0x180 */
} CurveMatrixOwner;

/* partIds and parts as one table. */
typedef struct EffectPartTable {
    s16 ids[16];
    void *parts[16];
} EffectPartTable;

/* The object whose texture is scrolled: the u and v offsets are at 0x228 and 0x22C. */
typedef struct UvOwner {
    u8 unk0[0x228];
    f32 u;              /* 0x228 */
    f32 v;              /* 0x22C */
} UvOwner;

/* Frame-by-frame sheet of a scrolled texture. */
typedef struct UvGrid {
    s16 col;            /* 0x00 */
    s16 row;            /* 0x02 */
    u8 unk4[6];
    s16 timer;          /* 0x0A: frames to the next cell */
    u8 unkC[4];
    s8 cols;            /* 0x10 */
    s8 rows;            /* 0x11 */
    s16 delay;          /* 0x12: frames before the first step */
    s16 interval;       /* 0x14: frames per cell */
} UvGrid;

static inline f32 Reciprocal(s32 n) {
    return 1.0f / n;
}

/* The scalars this follow effect animates. */
typedef struct FollowFxScalars {
    u8 unk0[0x214];
    f32 unk214;         /* 0x214 */
    u8 unk218[4];
    f32 unk21C;         /* 0x21C */
    u8 unk220[0x230 - 0x220];
    f32 unk230;         /* 0x230 */
} FollowFxScalars;

/* The two key clocks of the effect (looped). */
typedef struct FollowClocks {
    u8 unk0[6];
    s16 frameA;         /* 0x06 */
    s16 frameB;         /* 0x08 */
} FollowClocks;

/* A scene track's channel: where its keys are, how many, and what it drives. */
typedef struct TrackChannel {
    s32 keys;           /* 0x00: offset from the track data */
    s16 count;          /* 0x04 */
    s16 kind;           /* 0x06: 9 texture u offset, 10 texture v offset */
} TrackChannel;

/* A group of channels (the count is the byte at 7). */
typedef struct TrackGroup {
    s32 channels;       /* 0x00: offset from the track data */
    u8 unk4[3];
    u8 count;           /* 0x07 */
} TrackGroup;

/* A model's per-node matrices (pointers) from 0x820. */
typedef struct BoneModel {
    u8 unk0[0x820];
    f32 *node[128];     /* 0x820 */
} BoneModel;

/* A falling, spinning effect's own members. */
typedef struct SpinFx {
    u8 unk0[0x90];
    s16 unk90;          /* 0x90 */
    s16 unk92;          /* 0x92: heading */
    s16 unk94;          /* 0x94 */
    u8 unk96[4];
    s16 spin;           /* 0x9A: turn per frame */
    u8 unk9C[0xC0 - 0x9C];
    f32 vel[3];         /* 0xC0 */
    f32 acc[3];         /* 0xCC */
} SpinFx;

/* The previous position of the target an effect follows is kept at 0x70. */
typedef struct EffectFollow {
    u8 unk0[0x70];
    Vec3 lastPos;       /* 0x70 */
} EffectFollow;

/* Starts a message's camera cut from a chunk: each channel in an entry's mask (the first one set) gets the entry's keys, and the cut ends at the last time of channel 1. */
void install_camera_chunk_channels(u8 *data) {
    CutEntry *entry;
    u32 mask;
    u32 keyCount;
    u32 size;
    CutKey *keys;
    u32 i;
    u32 channel;
    u32 count;
    u32 n;

    D_0035FF60.time = 0.0f;
    D_0035FF60.on = 1;
    count = ((CutChunk *)data)->entryCount;
    data += 0x24;
    for (i = 0; i < 12; i++) {
        D_0035FF60.keys[i] = NULL;
    }
    for (n = 0; n < count; n++) {
        entry = (CutEntry *)data;
        mask = entry->mask;
        keys = entry->keys;
        keyCount = entry->keyCount;
        size = entry->size;
        for (channel = 0; channel < 12; channel++) {
            if (mask & (0x20 << channel)) {
                D_0035FF60.keys[channel] = keys;
                if (channel == 1) {
                    D_0035FF60.end = keys[keyCount - 1].time;
                }
                break;
            }
        }
        data += size & ~3;
    }
}

/* Sets the owner's matrix from six curves at a time (translation x y z, then rotation x y z); returns 1 once a curve has run out of keys. */
u8 evaluate_curve_matrix(CurveMatrixOwner *owner, CurveRef *curves, f32 time) {
    f32 v[6];
    s32 i;
    CurveRef *c;
    s32 frame;
    s32 end;

    end = 0;
    flmatInit(owner->matrix);
    frame = time;
    for (i = 0; i < 6; i++) {
        v[i] = 0.0f;
        c = &curves[i];
        if (c->keys != NULL && c->count != 0) {
            v[i] = evaluate_float_time_pairs_linear_and_mark_end_candidate(c->keys, frame, c->count, &end);
        }
    }
    flmatSetXYZ33(v[3], v[4], v[5], owner->matrix);
    flmatSetTrans(v[0], v[1], v[2], owner->matrix);
    return end;
}

/* In scene 2 room 0x23, a held request bit (0x20, 0x40 or 0x80) sends a free actor into action 0x12 with a matching sub-action; returns 1 when it did. */
s32 start_room23_mask_action(DrawObjFull *o) {
    if (D_003065AA[0] != 2 || D_003065AC[0] != 0x23) {
        return 0;
    }
    if (((u8 *)&o->unkBA0)[3] == 0) {
        if (o->act[1] != 0xF && o->act[1] < 0x12) {
            if ((D_0048ADA0[0] & 0x20) || (D_0048ADA0[0] & 0x40) || (D_0048ADA0[0] & 0x80)) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0x12);
                if (D_0048ADA0[0] & 0x20) {
                    o->act[3] = 0x85;
                } else if (D_0048ADA0[0] & 0x40) {
                    o->act[3] = 0x86;
                } else if (D_0048ADA0[0] & 0x80) {
                    o->act[3] = 0x87;
                }
                return 1;
            }
        }
    }
    return 0;
}

/* Update of an effect that samples its parts until its signed lifetime (counted down from unkE by 2) is below 0, then releases it; the first call picks a random heading when the effect's flag 0x80 is set. */
void update_effect_with_random_yaw(Obj250L *p) {
    EffectPartTable *table;
    void *part;
    s32 id;
    s32 i;

    if (p->unk8[0] == 0) {
        p->unk8[0]++;
        p->unk1 = 1;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
        if (p->unk23E & 0x80) {
            p->unk92 = func_001ADEF0(1);
            p->unk23E |= 2;
        }
    }
    if (p->unkE < 0) {
        release_render_work_child_matrix_records_candidate(p);
        func_00620530(p);
        return;
    }
    table = (EffectPartTable *)p->partIds;
    for (i = 0; i < p->nparts; i++) {
        id = table->ids[i];
        part = table->parts[i];
        p->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(p, part, id, p->unk23E);
    }
    p->unkE -= 2;
    p->unk10 += 2;
}

/* Update of an effect: on the first call it places itself at its offset, then its parts are sampled until unkE (counted down by 2) is below 0, when it is released; a part whose sample is not 0 is moved relative to the camera. */
void update_camera_adjusted_effect(Obj250L *p) {
    EffectPartTable *table;
    void *part;
    u8 r;
    s32 i;

    switch (p->unk8[0]) {
    case 0:
        p->unk8[0]++;
        p->unk1 = 1;
        p->flags |= 0x8000;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
    case 1:
        p->unkE -= 2;
        if (p->unkE < 0) {
            if (p->flags & 0x2000) {
                release_render_work_child_matrix_records_candidate(p);
            }
            func_00620530(p);
            break;
        }
        table = (EffectPartTable *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            part = table->parts[i];
            r = sample_child_transform_into_matrix_work_candidate(p, part, table->ids[i]);
            p->unkF4[i] = r;
            if (r != 0) {
                adjust_child_position_relative_to_camera_candidate(p, part, 15.0f);
            }
        }
        p->unk10 += 2;
        break;
    case 2:
        break;
    }
}

/* Update of an effect that follows the first live effect whose type matches D_0023A798[unk4]; plays sound 0x72 at the target's world position when the target crosses z = 0 going positive. */
void update_z_crossing_sound_effect(Obj250L *p) {
    Obj250L *target;
    f32 pos[3];

    switch (p->unk8[0]) {
    case 0:
        for (target = D_0023BDDC; target != NULL; target = target->next) {
            if (target->unk0 != 0 && target->unk30 == D_0023A798[p->unk4]) {
                break;
            }
        }
        if (target == NULL) {
            p->unk8[0] = 2;
            break;
        }
        p->target = target;
        p->unk8[0]++;
        ((EffectFollow *)p)->lastPos = *(Vec3 *)&target->pos;
    case 1:
        target = p->target;
        flmatGetTrans(pos, (f32 *)target->mtx);
        pos[0] += target->pos.x;
        pos[1] += target->pos.y;
        pos[2] += target->pos.z;
        if (target->pos.z > 0.0f && ((EffectFollow *)p)->lastPos.z <= 0.0f) {
            request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, 0x72);
        }
        ((EffectFollow *)p)->lastPos = target->pos;
        break;
    case 2:
        func_005436F0(p);
        break;
    }
}

/* Update of an effect that follows the first live effect whose type matches D_0023A794[unk4]; while the target is below height 0x45D it plays sound 0x2E or 0x2F (at random) at the target's world position every 60 frames. */
void update_periodic_sound_effect(Obj250L *p) {
    Obj250L *target;
    f32 pos[3];

    switch (p->unk8[0]) {
    case 0:
        for (target = D_0023BDDC; target != NULL; target = target->next) {
            if (target->unk0 != 0 && target->unk30 == D_0023A794[p->unk4]) {
                break;
            }
        }
        if (target == NULL) {
            p->unk8[0] = 2;
            break;
        }
        p->target = target;
        p->unkC = 0;
        p->unk8[0]++;
    case 1:
        target = p->target;
        flmatGetTrans(pos, (f32 *)target->mtx);
        pos[0] += target->pos.x;
        pos[1] += target->pos.y;
        pos[2] += target->pos.z;
        if (p->unkC == 0) {
            if (pos[1] < (f32)0x45D) {
                if (func_001ADEF0(1) & 1) {
                    request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, 0x2E);
                } else {
                    request_scenario_remapped_bank_two_sound_with_optional_position_candidate(pos, 0x2F);
                }
                p->unkC = 0x3C;
            }
        } else {
            p->unkC--;
        }
        break;
    case 2:
        func_005436F0(p);
        break;
    }
}

/* Steps a texture sheet by one frame: after an initial delay it moves one cell every interval frames, a column along u and a row along v, and starts again from the first cell. */
void advance_uv_grid(UvOwner *owner, UvGrid *grid) {
    s16 col;
    s16 row;

    if (grid->delay != 0) {
        grid->delay--;
        return;
    }
    if (grid->timer <= 0) {
        grid->timer = grid->interval;
        col = grid->col + 1;
        grid->col = col;
        if (col >= grid->cols) {
            owner->u = 0;
            grid->col = 0;
            row = grid->row + 1;
            grid->row = row;
            if (row >= grid->rows) {
                owner->v = 0.0f;
                grid->row = 0;
            } else {
                owner->v += Reciprocal(grid->rows);
            }
        } else {
            owner->u += Reciprocal(grid->cols);
        }
    }
    grid->timer--;
}

/* Update of a follow effect: for its first 600 frames a scalar rises from 0 to 75/256, then it eases to 128/256 over 200 frames and stays at 0.5; two other scalars follow looping key tables. Stage 2 ends the effect. */
void update_ramp_follow_effect(Obj250L *p, FollowClocks *clocks) {
    FollowFxScalars *fx = (FollowFxScalars *)p;
    s16 age;
    s16 life;

    switch (p->unk8[0]) {
    case 0:
        initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(p, clocks);
        p->flags |= 0x240;
        p->unkE = 600;
    case 1:
        life = p->unkE;
        age = p->unkC;
        if (age <= life - 1) {
            fx->unk214 = 75.0f * ((f32)age / (f32)(life - 1)) / 256.0f;
        } else if (age <= life + 200) {
            fx->unk214 = (75.0f + 53.0f * ((f32)(age - life) / 200.0f)) / 256.0f;
        } else {
            fx->unk214 = 0.5f;
        }
        if (p->unkC < 0x4B1) {
            p->unkC++;
        }
        fx->unk21C = Key_Interpolate(D_006D5A20, clocks->frameA, 4) / 100.0f;
        clocks->frameA++;
        if (clocks->frameA >= 0x37) {
            clocks->frameA = 0;
        }
        fx->unk230 = D_00239D44 * (Key_Interpolate(D_006D5A30, clocks->frameB, 5) / 100.0f);
        clocks->frameB++;
        if (clocks->frameB >= 0xB5) {
            clocks->frameB = 0;
        }
        break;
    case 2:
        p->unk8[0]++;
        p->unk1 = 0;
        break;
    case 3:
    default:
        func_00620530(p);
        break;
    }
}

/* Creates the effect of resource 1 at pos (following the matrix when one is given) with a variant number and starts its children. */
void create_delayed_sample_effect(Mat44 *basis, f32 *pos, u8 variant) {
    Obj250L *p;
    void *table[2];
    void *def;
    void *parts;

    if ((p = create_render_work_for_resolved_resource_candidate(1)) != NULL) {
        select_render_work_resource_variant_candidate(p, 1, -1);
        resolve_global_scene_track_header_and_relative_group_pointer((s32)p, table, (u16)p->unk206);
        def = table[0];
        parts = table[1];
        p->unk0 = 1;
        p->update = update_delayed_sampled_effect_with_restart_release_or_hold_completion_modes;
        p->unk4 = variant;
        p->draw = D_00343030;
        p->ofs[0] = pos[0];
        p->ofs[1] = pos[1];
        p->ofs[2] = pos[2];
        p->mtx = NULL;
        if (basis != NULL) {
            flmatCopy((f32 *)&p->unk50, (f32 *)basis);
            p->mtx = &p->unk50;
        }
        p->flags = 0x1A193;
        initialize_render_work_child_matrix_records_candidate(p, def, parts, -0xF);
    }
}

/* The scene effect's texture offsets (a larger record; only these are written). */
typedef struct TextureOffsets {
    u8 unk0[0x1C];
    f32 u;              /* 0x1C */
    f32 v;              /* 0x20 */
} TextureOffsets;

/* The texture offsets of a scene effect: the u and v channels of a track group, each key value over 4096 reduced to its fractional part. */
void sample_texture_offsets(Obj250L *p, TextureOffsets *uv, u16 track, s32 group) {
    u8 *data = *(u8 **)((u8 *)p->unk1F4 + 0x1C);
    TrackGroup *g;
    TrackChannel *c;
    u8 *keys;
    s32 i;

    g = (TrackGroup *)(data + *(s32 *)(data + track * 20 + 8));
    g = &g[group];
    c = (TrackChannel *)(data + g->channels);
    for (i = 0; i < g->count; i++, c++) {
        keys = data + c->keys;
        switch (c->kind) {
        case 9:
            uv->u = fractional_part_discarding_integer_component(Key_Interpolate(keys, p->unk10, c->count) / 4096.0f);
            break;
        case 10:
            uv->v = fractional_part_discarding_integer_component(Key_Interpolate(keys, p->unk10, c->count) / 4096.0f);
            break;
        }
    }
}

/* Puts a surface effect (dust, water splash) where a model node touches the floor: the node's position (moved by rot when given) dropped to the floor; mode 0 takes the 0x81 surface, 1 any surface but 0xFF; vel, when given, is the effect's velocity. */
void spawn_node_surface_effect(DrawObjFull *o, s32 node, f32 *rot, f32 *vel, s32 kind, s32 mode) {
    BoneModel *model = (BoneModel *)o->model;
    f32 pos[3];
    f32 off[3];
    u8 floor;
    Obj250L *effect;

    pos[0] = model->node[node][12];
    pos[1] = model->node[node][13];
    pos[2] = model->node[node][14];
    if (rot != NULL) {
        flvecApplyMat33(off, model->node[node], rot);
        pos[0] = pos[0] + off[0];
        pos[1] = pos[1] + off[1];
        pos[2] = pos[2] + off[2];
    }
    if (mode == 0) {
        pos[1] = Coll_GetFloorHeight(pos, &floor, 0x81);
    } else {
        pos[1] = Coll_GetFloorHeight(pos, &floor, 0xFF);
    }
    if (floor == 0x81 || (mode == 1 && floor != 0xFF)) {
        effect = allocate_actor_owned_surface_effect_from_mode_table_candidate(0, kind, pos);
        if (vel != NULL) {
            *(Vec3 *)effect->unkB4 = *(Vec3 *)vel;
            effect->unk23E |= 4;
        }
    }
}

/* Update of a falling, spinning effect: it waits a random 0 to 4 frames, then turns by a fixed random step while moving along its velocity and gravity; when its horizontal flight ends it gets a new random fall speed. */
void update_spinning_fall_effect(Obj250L *p) {
    SpinFx *fx = (SpinFx *)p;
    EffectPartTable *table;
    void *part;
    s32 id;
    s32 i;
    u8 left;

    switch (p->unk8[0]) {
    case 0:
        p->unk8[0]++;
        p->unk8[1] = func_001ADEF0(1) % 5;
        p->kind = 0x12;
        p->unk1 = 0;
        p->flags |= 0x8000;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
#ifdef VERSION_F2
        /* match: File 2 copies the three coordinates as a vector. */
        p->pos = *(Vec3 *)p->ofs;
#else
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
#endif
        fx->unk94 = 0;
        fx->unk90 = 0;
        fx->unk92 = func_001ADEF0(1);
        fx->spin = (func_001ADEF0(1) & 0xFFF) - 0x800;
    case 1:
        if (p->unk8[1] != 0) {
            p->unk8[1]--;
            break;
        }
        p->unk8[0] = 2;
        p->unk1 = 1;
    case 2:
        if (p->unkE < 0) {
            release_render_work_child_matrix_records_candidate(p);
            func_00620530(p);
            break;
        }
        fx->unk92 += fx->spin;
        p->ofs[1] += fx->vel[1];
        fx->vel[1] += fx->acc[1];
        if (p->unk8[3] != 0) {
            p->ofs[0] += fx->vel[0];
            fx->vel[0] += fx->acc[0];
            p->ofs[2] += fx->vel[2];
            fx->vel[2] += fx->acc[2];
            left = p->unk8[3] - 1;
            p->unk8[3] = left;
            if (left == 0) {
                fx->vel[1] = ((func_001ADEF0(1) & 0x3F) + 0x30) / -30.0f;
                fx->acc[1] = (func_001ADEF0(1) & 0x3F) / -300.0f;
            }
        }
        table = (EffectPartTable *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            id = table->ids[i];
            part = table->parts[i];
            p->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(p, part, id, 0xA);
        }
        p->unkE -= 2;
        p->unk10 += 2;
        break;
    }
}
