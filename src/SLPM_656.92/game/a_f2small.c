/* GAME.BIN, File 2 only: first-half functions whose File 2 code has no File 1 twin under the same name: state setters,
   tail-call wrappers and small list searches. */

#include "common.h"
#include "object.h"
#include "effect.h"

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

extern u8 *D_00313814[];
extern u8 D_0071A075[];
extern u8 D_0048AC10[];
extern Obj250L *D_0024AF94;
extern u8 D_007530B2[];

void Char_SaveStart(DrawObjFull *o);
void func_00567520(void);
void func_005B1210(f32 a);
s32 Bone_InitTree(void *bones, s32 skel, s32 unused, s32 mode);
void Job_Clear(void *j);
void func_005521C0(void);
void initialize_each_bank_track_and_store_motion_selector_candidate(void *o, s32 sel, s32 motion);
void set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(void *h, s32 category, s32 phase);

void func_0054D5C0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD9);
    Char_SaveStart(o);
}

void func_0054D630(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDB);
    Char_SaveStart(o);
}

s32 resolve_resource_byte_id_table16_00550750(u8 id) {
    if (id >= 16) {
        return 0;
    }
    return (*(u8 **)(D_00313814[0] + 0x8000))[id];
}

void f2_func_005521B0(void) {
    func_005521C0();
}

void func_00601780(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6C);
    Char_SaveStart(o);
}

void func_006017F0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x70);
    Char_SaveStart(o);
}

void func_006019E0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x80);
    Char_SaveStart(o);
}

void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion) {
    initialize_each_bank_track_and_store_motion_selector_candidate(o, FIELD(o, s32, 0x51C), motion);
}

void func_0058E230(void *j) {
    Job_Clear(j);
}

void func_0058E9A0(void *h) {
    set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(h, 3, 7);
}

void func_0058E9B0(void *h) {
    set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(h, 4, 5);
}

void func_005BA1A0(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

void func_00552600(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
        break;
    }
}

void func_0055B780(DrawObjFull *o) {
    o->visible = 0;
    o->unk31[1] = 0xFF;
    D_0071A075[FIELD(o, u8, 0xBB0) * 96] |= 1;
}

void func_005677F0(Obj250L *p) {
    s16 t;

    p->unk1 = 0;
    t = p->unk10 - 1;
    p->unk10 = t;
    if (t == 0) {
        p->unk1 = 1;
        p->update = func_00567520;
    }
}

u16 func_0058B600(void) {
    u16 total = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        total += *(u16 *)(D_0048AC10 + 0x1318 + i * 2);
    }
    return total;
}

Obj250L *func_005ABAA0(u8 kind) {
    Obj250L *p;

    for (p = D_0024AF94; p != NULL; p = p->next) {
        if (p->unk30 == kind) {
            return p;
        }
    }
    return NULL;
}

void func_005B14E0(void) {
    func_005B1210(1.0f);
}

void func_005B9F80(DrawObjFull *o) {
    o->act[0] = 3;
    o->act[2] = 0;
    o->act[3] = 0;
    if (FIELD(o, u8, 0xBBD) != 0) {
        o->act[1] = 7;
    } else {
        o->act[1] = 6;
    }
}

s32 func_005DA920(u8 i) {
    if ((s32)i >= 0 && i < 0xC) {
        return *(s16 *)(D_007530B2 + i * 16);
    }
    return 0;
}

s32 func_00610380(void *bones, s32 skel) {
    return Bone_InitTree(bones, skel, 0, 2);
}
