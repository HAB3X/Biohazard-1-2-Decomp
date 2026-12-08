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

/* Puts the actor in action 1, substate 0xD9 and saves its start state. */
void func_0054D5C0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD9);
    Char_SaveStart(o);
}

/* Puts the actor in action 1, substate 0xDB and saves its start state. */
void func_0054D630(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDB);
    Char_SaveStart(o);
}

/* Returns the byte at id of the 16-entry table, or 0 for an id above 15. */
s32 resolve_resource_byte_id_table16(u8 id) {
    if (id >= 16) {
        return 0;
    }
    return (*(u8 **)(D_00313814[0] + 0x8000))[id];
}

/* Calls func_005521C0. */
void f2_func_005521B0(void) {
    func_005521C0();
}

/* Puts the actor in action 1, substate 0x6C and saves its start state. */
void func_00601780(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6C);
    Char_SaveStart(o);
}

/* Puts the actor in action 1, substate 0x70 and saves its start state. */
void func_006017F0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x70);
    Char_SaveStart(o);
}

/* Puts the actor in action 1, substate 0x80 and saves its start state. */
void func_006019E0(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x80);
    Char_SaveStart(o);
}

/* Starts the motion on every track of the actor's bank. */
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion) {
    initialize_each_bank_track_and_store_motion_selector_candidate(o, FIELD(o, s32, 0x51C), motion);
}

/* Clears a job. */
void func_0058E230(void *j) {
    Job_Clear(j);
}

/* Sets the callback phase of the first matching owner in category 3 to 7. */
void func_0058E9A0(void *h) {
    set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(h, 3, 7);
}

/* Sets the callback phase of the first matching owner in category 4 to 5. */
void func_0058E9B0(void *h) {
    set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate(h, 4, 5);
}

/* Stores x, y and z in a vector. */
void func_005BA1A0(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* Shows the actor in its first action step. */
void func_00552600(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
        break;
    }
}

/* Hides the actor, resets a byte and flags its slot. */
void func_0055B780(DrawObjFull *o) {
    o->visible = 0;
    o->unk31[1] = 0xFF;
    D_0071A075[o->unkB98 * 96] |= 1;
}

/* Counts a timer down and, when it reaches zero, switches the entry to its next update routine. */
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

/* Returns the sum of four 16-bit counters. */
u16 func_0058B600(void) {
    u16 total = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        total += *(u16 *)(D_0048AC10 + 0x1318 + i * 2);
    }
    return total;
}

/* Finds the first record in a linked list with the given kind. */
Obj250L *func_005ABAA0(u8 kind) {
    Obj250L *p;

    for (p = D_0024AF94; p != NULL; p = p->next) {
        if (p->unk30 == kind) {
            return p;
        }
    }
    return NULL;
}

/* Calls func_005B1210 with 1.0. */
void func_005B14E0(void) {
    func_005B1210(1.0f);
}

/* Puts the actor in action 3 with substate 7 or 6, by a flag. */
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

/* Returns entry i (0 to 11) of a halfword table, or 0 when out of range. */
s32 func_005DA920(u8 i) {
    if ((s32)i >= 0 && i < 0xC) {
        return *(s16 *)(D_007530B2 + i * 16);
    }
    return 0;
}

/* Builds a bone tree from a skeleton, with scale type 2. */
s32 func_00610380(void *bones, s32 skel) {
    return Bone_InitTree(bones, skel, 0, 2);
}
