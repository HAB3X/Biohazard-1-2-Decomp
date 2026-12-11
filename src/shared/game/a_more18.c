/* GAME.BIN: small position, effect and content-table functions (run 14). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"

u16 func_001ADEF0(s32 n);
extern u8 D_006D7E00[];
void *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);

/* Every few ticks, creates effect 0x80 at a random offset from a random node of the actor. */
void periodically_spawn_effect80_near_random_actor_node_candidate(Thing *t) {
    f32 v[3];
    u8 **node;

    s32 n = (u8)(t->unkC39 + 1);

    t->unkC39 = n;
    if (((u16)func_001ADEF0(1) & 1) + 4 < n) {
        t->unkC39 = 0;
        node = (u8 **)((u8 *)t->model + 0x820);
        node = (u8 **)((u8 *)node + D_006D7E00[func_001ADEF0(1) % 10] * 4);
        v[0] = *(f32 *)(*node + 0x30) + ((s32)(func_001ADEF0(1) % 50) - 25.0f);
        v[1] = *(f32 *)(*node + 0x34) + ((s32)(func_001ADEF0(1) % 50) - 25.0f);
        v[2] = *(f32 *)(*node + 0x38) + ((s32)(func_001ADEF0(1) % 50) - 25.0f);
        create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, v, 0, 0x80, 0, 0x1A193);
    }
}

void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *o, u16 a);
void set_single_actor_action_and_clear_substates(DrawObjFull *o, u16 a);
void func_00623A10(void);
void *create_child_render_work_and_optional_parent_matrix_candidate(void *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_3404F0(f32 *out, f32 *a, f32 *b);
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 a, s32 b);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
void flmatInit(f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void flvecRotY(f32 angle, f32 *v);
extern f32 D_00239D30;
static inline f32 IdF32(f32 v) { return v; }

extern s8 D_006D8190[];
extern u16 D_003065AC[];
extern u16 D_003065AA[];
extern u32 D_0048ADD0[];

extern u8 D_0030659C[];
extern u8 D_0048BF93[];
extern f32 D_006E6C30[];
u16 func_001ADEF0(s32 n);

typedef struct ContentProps {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} ContentProps;

extern u8 D_00716510[600];
extern ContentProps D_00716100[];

/* Puts the actor at pos (its current and previous position), clears its motion delta and, for a player with a single-actor state (byte 0xFF0), resets that actor's goal and action. */
void set_actor_xyz_and_clear_delta(DrawObjFull *o, Vec3 *pos) {
    *(Vec3 *)o->unk38 = *pos;
    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    o->unk4E4[0] = 0;
    o->unk4E4[1] = 0;
    o->unk4E4[2] = 0;
    if (o->type == 0 && FIELD(o, u8, 0xFF0) != 0) {
        set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
        set_single_actor_action_and_clear_substates(o, 0);
    }
}

/* Creates the effect 0x54 render work at the offset ofs (the origin when it is NULL). */
void spawn_effect54_with_local_vector(void *m, f32 *ofs) {
    f32 v[3] = {0.0f, 0.0f, 0.0f};

    if (ofs != NULL) {
        *(Vec3 *)v = *(Vec3 *)ofs;
    }
    create_child_render_work_and_optional_parent_matrix_candidate(m, v, 0, 0x54, 0, 0x1A193, func_00623A10);
}

/* The floor height 3000 below the actor when a line to it is blocked (the point is looked up with the floor query), else -1.
   match: kind is declared before the vector (it sits at the top of the frame). */
f32 query_variant_e_support_below_actor(DrawObjFull *o) {
    u8 kind;
    f32 v[3];

    v[0] = 0;
    v[1] = -3000.0f;
    v[2] = 0;
    func_3404F0(v, v, o->unk38);
    if (Coll_IsLineBlocked(o->unk38, v, 0xFF, 0x81) == 1) {
        return Coll_GetFloorHeight(o->unk38, &kind, 0xFF);
    }
    return -1.0f;
}

/* 1 when the surface 200 above the actor is of type 0x81 and the actor is at or below its height. */
s32 test_actor_below_surface_type81_query(DrawObjFull *o) {
    f32 p[3];
    u8 kind;

    p[0] = o->unk38[0];
    p[1] = 200.0f + o->unk38[1];
    p[2] = o->unk38[2];
    p[1] = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        if (o->unk38[1] <= p[1]) {
            return 1;
        }
    }
    return 0;
}

/* A content value of the table at D_00716100, by content id (ids from 10000 up map to 500 + id % 100). Entry halfword 6 as a signed value over 100; 0 for ids out of range. */
f32 get_content_property_signed_half_six(u16 id) {
    f32 r = 0.0f;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = D_00716510[key];
        r = (f32)(s16)D_00716100[type].unk6 / 100.0f;
    }
    return r;
}

/* The same lookup with entry halfword 0 as an unsigned value over 100; 0.5 for ids out of range. */
f32 get_content_property_zero_scaled(u16 id) {
    f32 r = 0.5f;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = D_00716510[key];
        r = (f32)(u32)D_00716100[type].unk0 / 100.0f;
    }
    return r;
}

/* Adds the displacement at 0xCD8, turned by the actor's angles (0x90, 0xCE4, 0x94), to its position.
   match: IdF32 around the y and z components loads them before the position, like the original. */
void rotate_local_cD8_displacement(DrawObjFull *o) {
    Mat44 m;
    f32 v[3];

    flmatInit((f32 *)&m);
    func_00340310(o->unk90, FIELD(o, s16, 0xCE4), o->unk94, &m);
    flvecApplyMat33(v, (f32 *)((u8 *)o + 0xCD8), (f32 *)&m);
    o->unk38[0] = o->unk38[0] + v[0];
    o->unk38[1] += IdF32(v[1]);
    o->unk38[2] += IdF32(v[2]);
}

/* out = the actor's position plus the local offset turned by its yaw (0x92). */
void transform_local_offset_by_actor_yaw(DrawObjFull *o, f32 *out, f32 *local) {
    f32 v[3];

    *(Vec3 *)v = *(Vec3 *)local;
    flvecRotY(D_00239D30 * (f32)(s32)(u16)o->unk92 / 65536.0f, v);
    out[0] = o->unk38[0] + v[0];
    out[1] = o->unk38[1] + v[1];
    out[2] = o->unk38[2] + v[2];
}

/* Turns the effect on (bytes 1 and 8 set to 1) or off (0 and 2): off unless the scene id is 0x23, the global flag 0x40000 is clear and the room's table height (returned) is not 0. */
f32 set_room_gated_effect_visibility(void *o) {
    f32 h = D_006D8190[D_003065AC[0]];

    if (D_003065AA[0] != 0x23 || (D_0048ADD0[0] & 0x40000) || h == 0.0f) {
        FIELD(o, u8, 1) = 0;
        FIELD(o, u8, 8) = 2;
    } else {
        FIELD(o, u8, 1) = 1;
        FIELD(o, u8, 8) = 1;
    }
    return h;
}

/* On every 5th (D_0030659C set) or 10th tick of the global byte D_0048BF93: a per-category chance (D_006E6C30, percent) to return 10, else 0. */
u8 sample_actor_category_cdd_reduction_at_global_byte_cadence_candidate(DrawObjFull *o) {
    u8 r = 0;
    s32 period = D_0030659C[0] ? 5 : 10;

    if (D_0048BF93[0] % period == 0) {
        if ((f32)(func_001ADEF0(1) % 100) < D_006E6C30[o->unkB98]) {
            r = 10;
        }
    }
    return r;
}
