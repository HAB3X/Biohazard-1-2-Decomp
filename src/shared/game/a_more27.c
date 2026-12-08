/* GAME.BIN: enemy target binding and contact surfaces (gate functions). */

#include "common.h"
#include "ver.h"
#include "object.h"

u16 func_001ADEF0(s32 n);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(DrawObjFull *t);
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
void func_006050D0(DrawObjFull *o);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d, u8 *kind);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void flmatMakeLookAt(Mat44 *m, const f32 *eye, const f32 *at, const f32 *up);

/* Reads the value through a call so the original's operand order comes out (see the match note below). */
static inline s32 IdS32(s32 x) {
    return x;
}

extern u8 D_0071A075[];
extern u8 D_003E8230[][0x1170];
extern u8 D_006F7B20[];
extern u8 D_0023BF7C;
extern DrawObjFull D_00476DD0[];

/* The members of an enemy that object.h does not name yet. */
typedef struct BindView {
    u8 unk0[0x11C];
    DrawObjFull *cached;    /* 0x11C: the target it remembers */
    u8 unk120[0xBF8 - 0x120];
    s16 hold[22];           /* 0xBF8: per target class (20 bytes), per slot */
    u8 unkC24;
    u8 unkC25;              /* 0xC25: the target's class (0 player, 1 enemy) */
    u8 unkC26;              /* 0xC26: the target's kind */
    u8 unkC27[9];
    s16 unkC30;             /* 0xC30 */
    s16 unkC32;             /* 0xC32 */
    u8 unkC34[0xC94 - 0xC34];
    u32 unkC94;             /* 0xC94 */
} BindView;

/* An enemy with a remembered target in its room locks onto it with a chance of chance/32 per call: it aims at it, sets its contact flag, starts the hold timers and returns 1.
   match: the hold slot's address goes through IdS32 so the product with 20 is added to the object pointer last, as the original does. */
s32 bind_cached_target(DrawObjFull *o, u8 chance) {
    BindView *v = (BindView *)o;
    DrawObjFull *target;

    if (!(u8)test_actor_room_owner_authority_when_session_submode_requires_it_candidate(o)) {
        return 0;
    }
    if (v->unkC94 & 0x20) {
        return 0;
    }
    if (o->unkB9C == 1) {
        return 0;
    }
    if ((func_001ADEF0(1) & 0x1F) >= chance) {
        return 0;
    }
    target = v->cached;
    if (target->unk1E2 != o->unk1E2) {
        return 0;
    }
    if (target->type != 0 && target->type != 1) {
        return 0;
    }
    if (target->active == 0) {
        return 0;
    }
    if (Char_IsOutOfGame(target, 0)) {
        return 0;
    }
    if (test_actor_category_two_substate_forty_one_candidate(target)) {
        return 0;
    }
    if (target->unkBA0 & 8) {
        return 0;
    }
    o->unk24 = (s32)target;
    v->unkC94 |= 0x20;
    D_0071A075[o->unkB98 * 0x60] |= 0x20;
    func_006050D0(o);
    v->unkC26 = target->kind;
    if (target->type == 0) {
        o->unk24 = (s32)&D_00476DD0[target->unk6];
        v->unkC25 = 0;
    } else {
        o->unk24 = (s32)D_003E8230[target->unk6];
        v->unkC25 = 1;
    }
    *(s16 *)((v->unkC26 << 1) + (v->unkC25 * 20 + IdS32((s32)o)) + 0xBF8) = 0x1FFF;
    v->unkC30 = (s16)D_006F7B20[o->kind] * (s16)(60 / D_0023BF7C);
    v->unkC32 = 300 / D_0023BF7C;
    return 1;
}

/* Traces the segment from from to to through the first collision grid and then the second one; hit receives the nearest contact and basis a matrix standing on the surface there (grid B contacts, and grid A ones unless flagged 2). Returns 0 for no contact, 1 for grid A, 2 for grid B. */
u8 trace_contact_surface(f32 *from, f32 *to, f32 *hit, Mat44 *basis) {
    u8 kindB;
    s32 kindA;
    f32 normalA[3];
    f32 normalB[3];
    f32 start[3];
    f32 dir[3];
    f32 up[3];
    u8 result;
    s32 mask;

    result = 0;
    mask = 0x2FFFF;
    *(Vec3 *)start = *(Vec3 *)to;
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(from, start, hit, normalA, mask, 0, &kindA) == 1) {
        result = 1;
        *(Vec3 *)start = *(Vec3 *)hit;
    }
    if (query_grid_b_first_list_with_triangle_segment_hit_candidate(from, start, hit, normalB, 0, 0, &kindB) == 1) {
        result = 2;
        *(Vec3 *)start = *(Vec3 *)hit;
    }
    switch (result) {
    case 1:
        if (!(kindA & 2)) {
            func_003404F0(dir, hit, normalA);
            up[0] = 0.0f;
            up[1] = 1.0f;
            up[2] = 0.0f;
            flmatMakeLookAt(basis, dir, hit, up);
            basis->m[3][0] = basis->m[3][1] = basis->m[3][2] = 0.0f;
        }
        break;
    case 2:
        func_003404F0(dir, hit, normalB);
        up[0] = 0.0f;
        up[1] = 0.0f;
        up[2] = 1.0f;
        flmatMakeLookAt(basis, dir, hit, up);
        basis->m[3][0] = basis->m[3][1] = basis->m[3][2] = 0.0f;
        break;
    }
    return result;
}
