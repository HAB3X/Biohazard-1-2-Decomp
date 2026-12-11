/* Loading motion files: a list of 20 groups {count, offset of count motion offsets}; each motion
   is decoded (plCreateMotionSetFromAAN) into a memory handle the first time and its offset slot is replaced
   by {-1, handle}. */
#include "common.h"
#include "options.h"
#include "game.h"
#include "motion.h"
#include "object.h"
#include "model.h"

extern char D_00238490[];
#ifdef VERSION_F2   /* File 2's name */
#define D_48C070 D_0048C070
#endif
extern u8 D_48C070[];
s32 sprintf(char *buf, const char *fmt, ...);

typedef struct {
    u32 count;
    s32 offs;           /* 0x04: offset of count motion offsets (-1: none) */
} MotionGroup;

typedef struct {
    u8 unk0[0x14];
    void *data;         /* 0x14 */
    u8 unk18[0x20 - 0x18];
} MotionTmp;

extern u8 *D_003065DC[];     /* (one pointer; an array so it is not gp-addressed) */
typedef struct {
    u16 index;
    u16 anim;
} MotionBase;
extern MotionBase D_00218E40[];
s32 clone_motion_data(MotionTmp *tmp);
void convert_raw_curve_set(MotionTmp *tmp, u8 *work, s32 *src);
s32 flReleaseMotionSetHandle(s32 handle);
void plCreateMotionSetFromAAN(MotionTmp *tmp, u8 *work, s32 *src);

void construct_sparse_motion_rows(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode);

extern MotionSet D_004B9AF0;
extern MotionSet D_004B7BA0;
void load_common_player_motion_once(void);
extern char D_00238350[];   /* "data\\rom\\motion\\player\\pc_000.bin" */
void release_motion_family0(void);
void clear_two_shared_motion_bank_cursors(void);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 sprintf(char *dst, const char *fmt, ...);
void load_scenario_motion_table(u8 room);
extern char D_00238380[];   /* "data\\rom\\motion\\player\\pc_%03d.bin" */
extern char D_002383B0[];   /* "data\\rom\\motion\\player\\pl%02d_pc_%03d.bin" */
extern DrawObjFull D_00476DD0[];
extern MotionSet D_004A8180[8];
extern char D_002383E0[];   /* "data\\rom\\motion\\rn%02d_tbl.bin" */
extern MotionSet D_004948D0;
void cmdring_push_byte(s32 a);
void clear_enemy_sound_state(void);
s32 load_enemy_sounds_step(u8 *types);
void rpc_call_sync_3arg(void *a, void *b, s32 c);
extern Mat44 D_00470BB0[];
extern Mat44 D_00474DC0[];
s32 plCreateInitMotionSetFromAHI(void *hdr, void *out, void *motion, s32 root);
s32 flCreateInitMotionSetHandle(u32 *hdr);
void handle_table64_add(s32 handle);
s32 record_get_count16(s32 h);
u8 *take_stack_block_190(void);
s32 func_00192F20(FlBone **bones, s32 skel);
void precompute_rooted_skeleton_matrices(Slot1468 *m, void *motion, Mat44 *world, Mat44 *pose);
void load_model_records_single(Slot1468 *m, void *motion);
void precompute_root_matrix_caches(Slot1468 *m, void *motion);
void build_root_palette_index_lists(Slot1468 *m, void *motion, s32 kind);
extern RoomObjModel D_0039A3D0;
s32 plAHIGetModelNum(void *p);
s32 plAHIGetTreeNum(void *f);
s32 plAHIGetTreeRootModel(void *f, u32 n);
s32 flReleaseInitMotionSetHandle(s32 handle);
void handle_table64_remove(s32 handle);
s32 func_00192D20(FlBone *bones, s32 skel);
void flmatInit(f32 *m);
void rebuild_node_matrices_unit_scale(FlBone *b, f32 *parent);

/* A character's body parts (one skeleton root each): for each, its root bone's id and the ids
   (unk174) of the bones it holds; kind 0 into D_00389750, else work memory. */
typedef struct {
    u8 unk0[0x820];
    s16 nroots;         /* 0x820 */
    u8 unk822[2];
    u16 rootId[0x200];  /* 0x824 */
    s16 count[0x200];   /* 0xC24 */
    s16 bones[1][16];   /* 0x1024 */
} BodyParts;

extern u8 D_00389750[];
/* Per-door results of precompute_rooted_skeleton_matrices, inside the room work area. */
typedef struct {
    u8 unk0[3];
    u8 nroots;                /* 0x003 */
    u8 count[0x2B1C];         /* 0x004: numbered bones per door */
    u8 firstBone[0x18];       /* 0x2B20 */
    u8 scale[0x18];           /* 0x2B38 */
    f32 pos[8][3];            /* 0x2B50 */
} DoorWork;
extern DoorWork D_00470090;
void flmatGetTrans(f32 *out, FlBone *b);

#ifdef NON_MATCHING   /* not matching: register use or instruction order differ; same calls, offsets and constants */
/* Reads a roster file's motion groups and builds the table of motion rows in a motion set. */
void construct_sparse_motion_rows(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode) {
    MotionTmp tmp;
    u16 h;
    u16 *slot;
    u32 count;
    s32 *offs;
    s32 *m;
    u8 *work;
    u8 *end;
    u8 used;
    s32 index;
    s32 row;
    u16 anim;
    u16 grp;
    u16 k;
    u16 j;

    grp = 0;
    set->loaded = 1;
    index = D_00218E40[mode].index;
    anim = D_00218E40[mode].anim;
    end = base + g->offs;
    work = (u8 *)(((u32)D_003065DC[0] + size + 0x3F) & ~0x3F);
    for (; grp < 20; g++, grp++) {
        if ((u8 *)g >= end) {
            return;
        }
        count = g->count;
        if (count == 0) {
            continue;
        }
        row = grp * 100;
        offs = (s32 *)(base + g->offs);
        for (k = 0; k < count; k++) {
            j = k % set->per;
            if (j == 0) {
                used = 0;
            }
            if (offs[k] != -1) {
                m = (s32 *)(base + offs[k]);
                used = 1;
                if (m[0] == -1) {
                    set->anims[anim + j] = m[1];
                } else {
                    convert_raw_curve_set(&tmp, work, m);
                    h = clone_motion_data(&tmp);
                    slot = &set->anims[anim + j];
                    if (*slot != 0) {
                        flReleaseMotionSetHandle(*slot);
                    }
                    *slot = h;
                    m[0] = -1;
                    m[1] = h;
                }
                set->index[index + row + k / set->per] = anim;
            }
            if (j == set->per - 1) {
                if (used) {
                }
                anim += set->per;
            }
        }
    }
}
#endif

/* Motion file: {u16 count, u16 per, ...} then the groups at 8. */
// src: PAL-SERVER 0x001D09C0 GUESS (confidence: high)
void decode_roster_into_grid20(u16 *file, MotionSet *set, s32 size, u8 mode) {
    u8 per = file[2];

    set->count = file[0];
    set->per = per;
    construct_sparse_motion_rows((u8 *)file, set, (MotionGroup *)(file + 4), size, mode);
}

/* The player motion file: the player's groups at 8, the shared ones at 0xA8. */
// src: PAL-SERVER 0x001D0A50 GUESS (confidence: high)
#pragma push
#pragma opt_propagation off
void decode_dual_roster_grids20(s32 *file, s32 size, u8 mode) {
    s32 count = file[0];
    s32 per = file[1];
    MotionSet *g;

    g = &D_004B9AF0;
    g->count = (u16)count;
    g->per = (u16)per;
    construct_sparse_motion_rows((u8 *)file, g, (MotionGroup *)(file + 2), size, mode);
    g = &D_004B7BA0;
    g->count = (u16)count;
    g->per = (u16)per;
    construct_sparse_motion_rows((u8 *)file, g, (MotionGroup *)((u8 *)file + 0xA8), size, mode);
}
#pragma pop

/* The player motions (once). */
#ifdef VERSION_F2
extern char D_00247680[];
void f2_func_001B29F0(void);

/* Loads the common player motion file the first time it is needed. */
void load_common_player_motion_once(void) {
    char name[0x80];
    u8 *buf;

    if (D_0048BF60.unk3F == 0) {
        release_motion_family0();
        buf = D_003065DC[0];
        sprintf(name, D_00247680, D_00306590.unk1A);
        decode_dual_roster_grids20((s32 *)buf, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 0);
        f2_func_001B29F0();
        D_0048BF60.unk3F = 1;
    }
}
#else
/* Loads the common player motion file the first time it is needed. */
void load_common_player_motion_once(void) {
    char name[0x80];
    u8 *buf;

    if (D_0048BF60.unk3F == 0) {
        release_motion_family0();
        buf = D_003065DC[0];
        sprintf(name, D_00238350);
        decode_dual_roster_grids20((s32 *)buf, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 0);
        clear_two_shared_motion_bank_cursors();
        D_0048BF60.unk3F = 1;
    }
}
#endif

/* A player motion set: the shared one, then each character's own. */
#ifdef VERSION_F2
extern char D_002476B0[];

/* File 2 loads only the character set's own motions. */
void load_character_motion_banks(u16 id) {
    char name[0x80];
    u8 *buf;

    if (id != 0) {
        buf = D_003065DC[0];
        sprintf(name, D_002476B0, id);
        decode_dual_roster_grids20((s32 *)buf, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 1);
    }
}
#else
/* Loads the motion banks of one character id from its file and installs them in the character's slots. */
void load_character_motion_banks(u16 id) {
    char name[0x80];
    s32 size;
    u8 *buf = (u8 *)D_00306590.unk4C;
    s32 i;
    char *n;
    u8 *kind;
    DrawObjFull *obj;

    sprintf(name, D_00238380, id);
    n = name;
    size = gfx_decode_image_dispatch(n, buf, 0x20001, 0);
    decode_dual_roster_grids20((s32 *)buf, size, 1);
    for (i = 0; i < 8; i++) {
        obj = &D_00476DD0[i];
        if (obj->active != 0) {
            kind = &obj->unkB98;
            sprintf(name, D_002383B0, *kind);
            size = gfx_decode_image_dispatch(n, buf, 0x20001, size);
            decode_roster_into_grid20((u16 *)buf, &D_004A8180[*kind], size, 1);
        }
    }
}
#endif

/* The room's motions. */
void load_scenario_motion_table(u8 room) {
    char name[0x80];
    u8 *buf = D_003065DC[0];

    sprintf(name, D_002383E0, room);
    decode_roster_into_grid20((u16 *)buf, &D_004948D0, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 2);
}

/* Builds a motion set from a raw animation curve file. */
void convert_raw_curve_set(MotionTmp *tmp, u8 *work, s32 *src) {
    plCreateMotionSetFromAAN(tmp, work, src);
}

/* Loads the code of the room's enemy types. */
// src: PAL-SERVER 0x001D3130 GUESS (confidence: medium)
void stream_decode_loop(u8 *types) {
    u8 *buf = (u8 *)D_00306590.unk4C;
    s32 r;

    cmdring_push_byte(0xC);
    clear_enemy_sound_state();
    while (!(r = load_enemy_sounds_step(types))) {
    }
    if (r >= 0) {
        rpc_call_sync_3arg(buf, (u8 *)D_00306590.unk4C + 0x4000, 0xC);
    }
}

/* The skeleton of a motion file's root 0. */
s32 pack_raw_model_forest(void *hdr, void *out, void *motion, s32 root) {
    return plCreateInitMotionSetFromAHI(hdr, out, motion, root);
}

/* The model's skeleton from its motion file (kept in memory of its own), and a 0x190-byte block
   per bone for it. */
// src: PAL-SERVER 0x001D1D90 GUESS (confidence: high)
void load_model_archive(Slot1468 *m, void *motion) {
    u32 hdr[4];
    s32 i;
    u32 *blocks = m->unk0;

    pack_raw_model_forest(hdr, (void *)(D_00306590.unk4C + 0x200000), motion, 0);
    m->unk80C = flCreateInitMotionSetHandle(hdr);
    handle_table64_add(m->unk80C);
    m->nblocks = record_get_count16(m->unk80C);
    for (i = 0; i < m->nblocks; i++) {
        *blocks++ = (u32)take_stack_block_190();
    }
    func_00192F20((FlBone **)m->unk0, m->unk80C);
}

/* Blocks for the model's second set too. */
// src: PAL-SERVER 0x001D2900 GUESS (confidence: high)
void finalize_model_archive(Slot1468 *m) {
    s32 i;
    u32 *blocks = m->unk4;

    if (blocks != NULL) {
        for (i = 0; i < m->nblocks; i++) {
            *blocks++ = (u32)take_stack_block_190();
        }
        func_00192F20((FlBone **)m->unk4, m->unk80C);
    }
}

/* Set a model's motion up by its texture id range: characters (0x1800-, 0x2000-, 0x2100-,
   0x2400-), things 0x2A00-, others the plain way. */
// src: PAL-SERVER 0x001CCD50 GUESS (confidence: high)
void model_load_dispatch_by_id(s32 id, Slot1468 *m, void *motion) {
    if (id >= 0x2000 && id < 0x2100) {
        build_root_palette_index_lists(m, motion, 0);
        return;
    }
    if (id >= 0x2400 && id < 0x2500) {
        build_root_palette_index_lists(m, motion, 1);
        return;
    }
    if (id >= 0x2A00 && id < 0x3000) {
        precompute_root_matrix_caches(m, motion);
        return;
    }
    if (id >= 0x1800 && id < 0x2000) {
        precompute_rooted_skeleton_matrices(m, motion, D_00470BB0, D_00474DC0);
        return;
    }
    if (id >= 0x2100 && id < 0x2400) {
        load_model_records_single(m, motion);
        return;
    }
    load_model_archive(m, motion);
    if (m->unk4 != NULL && m->unk81C != 1) {
        finalize_model_archive(m);
    }
}

/* The room objects' bones (a skeleton root each): for each, its root bone's id and the world and
   bind-pose matrices of the bones under it. */
void precompute_root_matrix_caches(Slot1468 *m, void *motion) {
    u16 first[0x61];
    u32 hdr[4];
    f32 ident[4][4];
    u16 k;
    FlBone *b;
    FlBone *buf;
    u16 r;

    m->nblocks = plAHIGetModelNum(motion);
    D_0039A3D0.nroots = plAHIGetTreeNum(motion);
    for (r = 0; r < D_0039A3D0.nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
    }
    first[r] = m->nblocks;
    buf = (FlBone *)(D_00306590.unk4C + 0x200000);
    flmatInit((f32 *)ident);
    for (r = 0; r < D_0039A3D0.nroots; r++) {
        pack_raw_model_forest(hdr, buf, motion, r);
        m->unk80C = flCreateInitMotionSetHandle(hdr);
        handle_table64_add(m->unk80C);
        func_00192D20(buf, m->unk80C);
        rebuild_node_matrices_unit_scale(buf, (f32 *)ident);
        D_0039A3D0.count[r] = 0;
        b = buf;
        for (k = first[r]; k < first[r + 1]; k++, b++) {
            if (k == first[r]) {
                D_0039A3D0.rootId[r] = b->layer;
            } else {
                D_0039A3D0.world[r][D_0039A3D0.count[r]] = *(Mat44 *)b->world;
                D_0039A3D0.pose[r][D_0039A3D0.count[r]] = *(Mat44 *)b->pose;
                D_0039A3D0.count[r]++;
            }
        }
        flReleaseInitMotionSetHandle(m->unk80C);
        handle_table64_remove(m->unk80C);
        m->unk80C = 0;
    }
}

#ifdef NON_MATCHING /* 3 words fewer than the original: the loop bound first[r + 1] and the start first[r] are addressed from separate register copies of r there, so the row/count/first pointers are set up in another order */
/* Builds, for each body part of a character, its root bone id and the list of bone ids it holds. */
void build_root_palette_index_lists(Slot1468 *m, void *motion, s32 kind) {
    u16 k;
    FlBone *buf;
    u16 r;
    BodyParts *bp;
    u16 first[0x208];
    FlBone *b;
    u32 hdr[4];

    if (kind == 0) {
        bp = (BodyParts *)D_00389750;
    } else {
        bp = (BodyParts *)((u32)D_003065DC[0] + 0x2FF000);
    }
    m->nblocks = plAHIGetModelNum(motion);
    bp->nroots = plAHIGetTreeNum(motion);
    for (r = 0; r < bp->nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
    }
    first[r] = m->nblocks;
    buf = (FlBone *)((u32)D_003065DC[0] + 0x200000);
    for (r = 0; r < bp->nroots; r++) {
        pack_raw_model_forest(hdr, buf, motion, r);
        m->unk80C = flCreateInitMotionSetHandle(hdr);
        handle_table64_add(m->unk80C);
        func_00192D20(buf, m->unk80C);
        bp->count[r] = 0;
        for (k = first[r], b = buf; k < first[r + 1]; k++, b++) {
            if (k == first[r]) {
                bp->rootId[r] = b->layer;
            } else if (b->unk174 >= 0) {
                bp->bones[r][bp->count[r]++] = b->unk174;
            }
        }
        flReleaseInitMotionSetHandle(m->unk80C);
        handle_table64_remove(m->unk80C);
        m->unk80C = 0;
    }
}
#endif

/* The room's door models (textures 0x1800-0x1FFF): for each skeleton root (door), its first
   bone, a number from the first unnumbered bone's scale, its position, and the world and pose
   matrices of its numbered bones (unk174) into world/pose. */
#ifdef NON_MATCHING /* not matching: 204 vs 203 instructions. The frame is 0x10 smaller (the spilled world and pose
   pointers sit 4 bytes apart instead of in 0x10-spaced slots below ident), and the address of first[r + 1] is
   not kept in its own register next to first[r]'s, so the two bound loops read first[] at other offsets */
void precompute_rooted_skeleton_matrices(Slot1468 *m, void *motion, Mat44 *world, Mat44 *pose) {

    u16 first[0x20];
    u32 hdr[4];
    f32 ident[4][4];
    u16 r;
    u16 k;
    FlBone *buf;
    FlBone *b;

    m->nblocks = plAHIGetModelNum(motion);
    D_00470090.nroots = plAHIGetTreeNum(motion);
    for (r = 0; r < D_00470090.nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
        D_00470090.firstBone[r] = first[r] - r * 2;
    }
    first[r] = m->nblocks;
    buf = (FlBone *)(D_00306590.unk4C + 0x200000);
    flmatInit((f32 *)ident);
    for (r = 0; r < D_00470090.nroots; r++) {
        pack_raw_model_forest(hdr, buf, motion, r);
        m->unk80C = flCreateInitMotionSetHandle(hdr);
        handle_table64_add(m->unk80C);
        func_00192D20(buf, m->unk80C);
        for (b = buf + 1, k = first[r] + 1; k < first[r + 1]; k++, b++) {
            if (b->unk174 < 0) {
                D_00470090.scale[r] = (u32)b->bind[0][0];
                break;
            }
        }
        rebuild_node_matrices_unit_scale(buf, (f32 *)ident);
        D_00470090.count[r] = 0;
        for (k = first[r], b = buf; k < first[r + 1]; k++, b++) {
            if (k == first[r]) {
                flmatGetTrans(D_00470090.pos[r], b);
            }
            if (b->unk174 >= 0) {
                world[b->unk174] = *(Mat44 *)b->world;
                pose[b->unk174] = *(Mat44 *)b->pose;
                D_00470090.count[r]++;
            }
        }
        flReleaseInitMotionSetHandle(m->unk80C);
        handle_table64_remove(m->unk80C);
        m->unk80C = 0;
    }
}
#endif

/* Models 0x2100-0x23FF: the world matrices of root 0's numbered bones (unk174) into
   Options.unk68. */
// src: PAL-SERVER 0x001D2170 GUESS (confidence: high)
void load_model_records_single(Slot1468 *m, void *motion) {
    u32 hdr[4];
    f32 ident[4][4];
    s32 i;
    s32 n;
    FlBone *b;
    Mat44 *out;

    out = (Mat44 *)D_00306590.unk68;
    n = plAHIGetModelNum(motion);
    b = (FlBone *)(D_00306590.unk4C + 0x200000);

    flmatInit((f32 *)ident);
    pack_raw_model_forest(hdr, b, motion, 0);
    m->unk80C = flCreateInitMotionSetHandle(hdr);
    handle_table64_add(m->unk80C);
    func_00192D20(b, m->unk80C);
    rebuild_node_matrices_unit_scale(b, (f32 *)ident);
    for (i = 0; i < n; i++, b++) {
        if (b->unk174 >= 0) {
            out[b->unk174] = *(Mat44 *)b->world;
        }
    }
    flReleaseInitMotionSetHandle(m->unk80C);
    handle_table64_remove(m->unk80C);
    m->unk80C = 0;
}

/* Another motion file layout: up to 8 groups {count, offset of count motion offsets}; group k's
   motions go to anims[base + k * stride + i]. */
#ifdef NON_MATCHING /* 8 words differ: the stack slots of the hoisted k * stride and of slot swap (0xA0/0xB0), and the old-handle load before flReleaseMotionSetHandle uses a0 where the original uses v1 with a masking andi in the delay slot */
// src: PAL-SERVER 0x001D0510 GUESS (confidence: medium)
void decode_member_grid_8row(u8 *file, MotionSet *set, s32 stride, MotionGroup *g, s32 size, s32 base) {
    MotionTmp tmp;
    s32 *offs;
    u8 *end;
    u8 *work;
    u16 h;
    u16 *slot;
    u32 count;
    s32 *m;
    u16 k;
    u16 i;

    end = (u8 *)(g->offs + (u32)file);
    work = (u8 *)(((u32)D_003065DC[0] + size + 0x3F) & ~0x3F);
    for (k = 0; k < 8; k++, g++) {
        if ((u8 *)g >= end) {
            return;
        }
        count = g->count;
        if (count == 0) {
            continue;
        }
        offs = (s32 *)(g->offs + (u32)file);
        for (i = 0; i < count; i++) {
            if (offs[i] == -1) {
                continue;
            }
            m = (s32 *)(file + offs[i]);
            if (m[0] == -1) {
                set->anims[i + k * stride + base] = m[1];
            } else {
                convert_raw_curve_set(&tmp, work, m);
                h = clone_motion_data(&tmp);
                slot = &set->anims[i + k * stride + base];
                if (*slot != 0) {
                    flReleaseMotionSetHandle(*slot);
                }
                *slot = h;
                m[0] = -1;
                m[1] = h;
            }
        }
    }
}
#endif

/* That file: {u16 count, u16 per, ...}, the groups at 8. */
// src: PAL-SERVER 0x001D09E0 GUESS (confidence: high)
void decode_roster_into_grid8(u16 *file, MotionSet *set, s32 size, s32 stride, s32 base) {
    u8 per = file[2];
    u8 count = file[0];

    set->count = count;
    set->per = per;
    set->loaded = 0;
    decode_member_grid_8row((u8 *)file, set, stride, (MotionGroup *)(file + 4), size, base);
}

/* Empty function. */
void func_001D5100(void) {
}

/* Empty function. */
void func_001D50F0(void) {
}

/* Reads the file D_00238490 names for (a, b) into the work buffer and decodes it into D_48C070. */
void load_demo_bg_motion(s32 a, s32 b) {
    char name[0x80];
    u8 *buf = (u8 *)D_003065DC[0];
    s32 n;

    sprintf(name, D_00238490, a, b);
    n = gfx_decode_image_dispatch(name, buf, 1, 0);
    if (n > 0) {
        decode_roster_into_grid8((u16 *)buf, (MotionSet *)D_48C070, n, 0xC8, 0);
    }
}
