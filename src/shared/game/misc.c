/* GAME.BIN: small functions of several systems, not grouped yet. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[9];
    u8 unk9;
    u8 unkA[2];
    s16 unkC;
    u8 unkE[0xC0 - 0xE];
    s32 unkC0;
    u8 unkC4[8];
    s32 unkCC;
    u8 unkD0[8];
    s32 unkD8;
    u8 unkDC[0x14];
    s32 unkF0;
} Unk575440;

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk5C7F90a;
typedef struct {
    u8 unk0[0x54F];
    u8 unk54F;
} Unk5C7F90b;
typedef struct {
    u8 unk0[0x51C];
    s32 unk51C;
} Unk55CB70;

extern void initialize_actor_animation_channel_in_selected_node_bank_candidate(Unk55CB70 *p, s32 a, s32 b, s32 c, s32 d);
void flmatRotZXY33(f32 *m, f32 rx, f32 ry, f32 rz);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
u32 flConvertRtoS(f32 rad);
u8 Char_FindItemSlot(void *o, s32 id);      /* inventory.c takes a u16; this caller passes id on as it is */

/* Sets a vector's x, y and z. */
// src: MH1 0x001207D0
void SetVector(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Resets an actor's fields for a sliding wait phase. */
void initialize_sliding_wait_phase(Unk575440 *p) {
    p->unk9 = 1;
    p->unkC0 = 0;
    p->unkCC = 0;
    p->unkF0 = 0;
    p->unkD8 = 0;
    p->unkC = 0;
}

/* Script condition: tests whether one record's byte equals another's. */
s32 condition_compare_actor_motion_action(Unk5C7F90a *a, Unk5C7F90b *b) {
    return a->unk4 == b->unk54F;
}

/* Starts an animation channel on the actor's bank with the given values. */
void initialize_animation_channel(Unk55CB70 *p, s32 a, s32 b, s32 c) {
    initialize_actor_animation_channel_in_selected_node_bank_candidate(p, p->unk51C, a, b, c);
}

/* The rotation matrix for three angles (0x10000 a turn). */
void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = turn65536_units_to_radians_single_wrap((u16)rx);
    f32 y = turn65536_units_to_radians_single_wrap((u16)ry);
    f32 z = turn65536_units_to_radians_single_wrap((u16)rz);

    flmatRotZXY33(m, x, y, z);
}

/* The heading (0x10000 a turn) that matrix m turns the y axis to, seen from above. */
u16 calculate_turn16_xz_bearing_transformed(f32 *m) {
    f32 v[3];
    f32 out[3];

    v[1] = 1.0f;
    v[0] = 0.0f;
    v[2] = 0.0f;
    flvecApplyMat33(out, v, m);
    return flConvertRtoS(atan2_float_tail_adapter(out[2], out[0]));
}

/* Whether o's unkCC2 is 1 or 5. */
s32 test_cached_primary_state_is_one_or_five_candidate(void *o) {
    if (FIELD(o, u8, VER(0xCC2, 0xCDA)) == 1) {
        return 1;
    }
    return FIELD(o, u8, VER(0xCC2, 0xCDA)) == 5;
}

/* Whether o holds item id (Char_FindItemSlot finds a slot). */
s32 test_inventory_resource_ID_low_byte(void *o, s32 id) {
    return Char_FindItemSlot(o, id) != 0;
}
