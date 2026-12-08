#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

s32 Bone_InitTree(void *bones, s32 handle, s32 unused, s32 mode);
extern DrawObjFull D_00476DD0[];
extern s32 D_24AFCC;
void apply_three_signed_angles_to_selected_model_node_matrix40(Thing *t, u8 node, s16 *ang);
extern u8 D_00472F10[];
extern u8 *D_006FC680[];
void func_006634C0(s32 id, s32 a);
extern u8 D_0048BE80[];
void func_00678E60(Thing *t, s32 a, s32 b);
void activate_actor_animation_track_banks(Thing *t);
extern u8 D_00395720[][0x40];
s32 Thing_PickTarget(Thing *t, s32 a);
extern u8 D_00760669[];

/* Builds a bone tree from a skeleton, with scale type 1. */
s32 func_00610390(void *bones, s32 handle, s32 unused) {
    return Bone_InitTree(bones, handle, unused, 1);
}

/* match: opt_propagation off keeps the u8 zero as an andi of $zero */
#pragma push
#pragma opt_propagation off
void func_005E9C10(Thing *t) {
    u8 z = 0;
    FIELD(t, u8, 0xD40) = z;
    FIELD(t, s16, 0xD4A) = z;
    FIELD(t, s16, 0xD48) = z;
    FIELD(t, s16, 0xD46) = z;
    FIELD(t, s16, 0xD56) = z;
    FIELD(t, s16, 0xD54) = z;
    FIELD(t, s16, 0xD52) = z;
    FIELD(t, s16, 0xD50) = z;
    FIELD(t, s16, 0xD4E) = z;
    FIELD(t, s16, 0xD4C) = z;
}
#pragma pop

/* match: opt_propagation off keeps the u8 zero as an andi of $zero */
#pragma push
#pragma opt_propagation off
void func_00688410(Thing *t) {
    u8 z = 0;
    FIELD(t, u8, 0xD04) = z;
    FIELD(t, s16, 0xCF6) = z;
    FIELD(t, s16, 0xCF4) = z;
    FIELD(t, s16, 0xCF2) = z;
    FIELD(t, s16, 0xD02) = z;
    FIELD(t, s16, 0xD00) = z;
    FIELD(t, s16, 0xCFE) = z;
    FIELD(t, s16, 0xCFC) = z;
    FIELD(t, s16, 0xCFA) = z;
    FIELD(t, s16, 0xCF8) = z;
}
#pragma pop

/* Script command: sets a byte on every player's actor record; returns 0. */
s32 func_0066E6D0(u8 *p) {
    s32 i;
    u8 v = *p;
    s32 n = D_24AFCC;

    for (i = 0; i < n; i++) {
        FIELD((u8 *)D_00476DD0 + i * 0x1100, u8, 0x549) = v;
    }
    return 0;
}

/* Clears the actor's three angle pairs, or applies them to the node matrix of its model. */
void func_0069FA50(Thing *t) {
    if (FIELD(t, s8, 0xD69) == 0) {
        FIELD(t, s16, 0xD44) = 0;
        FIELD(t, s16, 0xD56) = 0;
        FIELD(t, s16, 0xD4C) = 0;
        FIELD(t, s16, 0xD5E) = 0;
    } else {
        apply_three_signed_angles_to_selected_model_node_matrix40(t, FIELD(t, u8, 0xD55), (s16 *)((u8 *)t + 0xD44));
    }
}

/* Combines a value with a table entry picked by the current scene and an index. */
u32 func_00543FD0(u8 a, u8 b) {
    return b | D_006FC680[(*(u16 *)0x3137BA)][D_00472F10[a]];
}

/* Script command: runs the action for the given id (ids of 200 and up go through a table); returns 0. */
s32 func_0066EF40(u32 *p) {
    u32 id = p[0];

    if (id >= 0xC8) {
        id = D_0048BE80[id] + 0xC8;
    }
    func_006634C0(id, p[1]);
    return 0;
}

/* Script command: clears four entries of a three-byte table; returns 0. */
s32 func_0066E940(void) {
    u32 i;
    u8 *e;

    for (i = 0; i < 4; i++) {
        e = (u8 *)&D_0048AC10 + i * 3 + 0x280;
        if (e[0] != 0) {
            e[0] = 0xFF;
        }
    }
    return 0;
}

/* Moves to the next phase, starts motion 0 and sets a state byte. */
void func_00683480(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 1;
}

/* Sets one of four bits in an active room slot. */
void func_0068AA40(u8 idx, u8 bit) {
    u8 *e = D_00395720[idx & 0x1F];

    if ((s8)e[0] != 0) {
        e[0x19] |= (u8)(1 << (bit & 3));
    }
}

/* Clears one of four bits in an active room slot. */
void func_0068AA90(u8 idx, u8 bit) {
    u8 *e = D_00395720[idx & 0x1F];

    if ((s8)e[0] != 0) {
        e[0x19] &= (u8)~(1 << (bit & 3));
    }
}

/* Returns 0 when the actor's slot is flagged, otherwise picks the actor's target. */
s32 func_00630940(Thing *t) {
    if (D_00760669[t->set * 0x60] != 0) {
        return 0;
    }
    return Thing_PickTarget(t, 0xFA);
}
