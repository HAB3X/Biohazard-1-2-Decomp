/* File 2 near misses kept for later work. Build with -DNON_MATCHING to compile them. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "sce.h"
#include "actorf2.h"

#ifdef NON_MATCHING

/* Sets up the two display packet buffers of the GS list. Same structure; the constant registers and the order of the global reads differ (55 words by alignment). */
typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x14 - 8];
    s32 unk14;
    s32 unk18;
    u8 *unk1C;
    s32 unk20[2];
    s32 unk28[2];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u8 pad48[0x50 - 0x48];
    s32 unk50;
    u8 pad54[4];
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
} GsBuf;

extern GsBuf D_00720AA0;
extern s32 D_00720AB8[];
extern s32 D_00767114[];
extern s32 D_0076711C[];
extern s32 D_00767120[];
extern s32 D_00767124[];
extern s32 D_0076712C[];
extern s32 D_00767154[];
extern s32 D_0076A6EC[];
s32 func_006B8780(GsBuf *g, s32 a, void *b);
s32 func_006B54D0(s32 u0, u8 *buf, s32 u2, s32 val) {
    s32 i;
    u8 *p;
    u8 c;
    s32 step;
    GsBuf *g;
    s32 j;
    u8 *q;
    u8 mode;

    g = &D_00720AA0;
    D_00767114[0] = 0x30;
    D_0076711C[0] = 0x81;
    D_00767120[0] = 0x900;
    D_00767124[0] = 2;
    D_00767154[0] = 0x28;
    D_00720AB8[0] = D_0076A6EC[0];
    mode = *(u8 *)0x49134C;
    D_0076712C[0] = (D_0076A6EC[0] + D_00767120[0] * D_0076711C[0] + 0x3F) & ~0x3F;
    if (mode == 2) {
        p = g->unk1C + 3;
        for (i = 0; i < (g->unk14 << 8); i++) {
            c = *p;
            if (c != 0) {
                if (c == 0xFF) {
                    *p = 0x80;
                } else {
                    *p = c >> 1;
                    if (*p == 0) {
                        *p = 1;
                    }
                }
            }
            p += 4;
        }
    }
    q = buf;
    g->unk38 = val;
    g->unk3C = val + 0x20;
    step = (g->unk14 * 0x90 + 0x9F + g->unk44 * 0x120) & ~0x3F;
    for (j = 0; j < 2; j++) {
        u8 *e = q;
        s32 *slot = &g->unk20[j];

        slot[0] = (s32)q;
        q += step;
        *(s32 *)(e + 0) = 0x10000004;
        *(s32 *)(e + 4) = 0;
        *(s32 *)(e + 8) = 0;
        *(s32 *)(e + 12) = 0x51000004;
        *(s64 *)(e + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(e + 0x18) = 0xE;
        *(s64 *)(e + 0x20) = 0x3000F;
        *(s64 *)(e + 0x28) = 0x47;
        *(s64 *)(e + 0x30) = 0x44;
        *(s64 *)(e + 0x38) = 0x42;
        *(s64 *)(e + 0x40) = 5;
        *(s64 *)(e + 0x48) = 8;
        slot[2] = func_006B8780(g, (s32)(e + 0x50), e);
    }
    g->unk30 = 0;
    g->unk34 = g->unk28[0];
    g->unk40 = (s32)q - g->unk18;
    g->unk50 = g->unk4;
    g->unk58 = 0;
    g->unk5C = 0;
    g->unk60 = -2;
    g->unk64 = 0;
    g->unk68 = 0x80808080;
    return ((s32)q + 0x3F) & ~0x3F;
}

/* The use-item step of an action, one word long: the original leaves a nop in the delay slot before the selected-player test. */
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
ItemInfo *ItemSlot_GetInfo(s32 i);
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, u8 holder);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* The use-item step of an action: uses the held item when the motion reaches its event frame, then waits for the motion to end. */
void func_00648FB0(DrawObjFull *o, ItemSlot *item, s32 nextState) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, FIELD(o, f32, 0x20C), 1.0f)) {
        switch (Char_UseItem(o, 0, item->index, *(u8 *)(FIELD(o, u8, 0xC93) + (s32)o + 0xC94), 1)) {
        case 3:
            o->act[3] = 0xFF;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->unkBA8);
    if (FIELD(o, s8, 0x211) & 0x40) {
        if (item->unk24 == ItemSlot_GetInfo(item->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextState;
        } else if (o->kind == (*(u8 *)0x4912BD) && !(FIELD(o, u32, 0xF90) & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = nextState;
        }
    }
}


extern u8 D_0048AFB2[];
extern ActorF2 *D_24B2C4;
extern void (*D_00750340[])(ActorF2 *);
void func_001AF000(s32 cmd, u8 *data, s32 a, s32 size);
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
void func_0070AB80(ActorF2 *a);

/* Sends the 5-byte message (id, 8, local player, 0, local player) with command 6. 3 words off: the stores to the message are scheduled differently. */
void func_00660FD0(u8 id) {
    u8 msg[5];
    u8 me;

    msg[1] = 8;
    me = *(u8 *)0x4912BD;
    msg[0] = id;
    msg[3] = 0;
    msg[2] = me;
    msg[4] = me;
    func_001AF000(6, msg, 0, 4);
}

/* Script op: sets bit args[0] in the 12-byte row of D_0048AFB2 for the current area. 7 words off: the shift amount is in a0 here and in a2 in the original. */
s32 func_0066DB80(s32 *args) {
    s32 bit = args[0];
    u16 *flags = (u16 *)(D_0048AFB2 + *(u16 *)0x3137BC * 12);

    *flags |= (u16)(1 << bit);
    return 0;
}

/* Returns 1 when the player record in D_24B2C4 is in play and not busy, or the actor's byte at 0xC4A when that record's type is not 0 or 1. 2 words off: the original has a second epilogue. func_0069AF10, func_00705B40 and func_006D2500 are the same function with another gp pointer. */
u8 func_006FFCC0(ActorF2 *a) {
    if (D_24B2C4->type != 1 && D_24B2C4->type != 0) {
        return a->unkC4A;
    }
    if (Char_IsOutOfGame(D_24B2C4, 0) == 0 && !(D_24B2C4->unkBB8 & 0x400) && D_24B2C4->unk54B != 0xA && !(D_24B2C4->unkBB8 & 8)) {
        return 1;
    }
    return 0;
}

/* Saves the actor's previous position and rotation, then runs its action handler. 8 words off: the original loads all four rotation halves before storing any. */
void func_0070A0A0(ActorF2 *a) {
    a->unk546 = 0x17;
    a->unk32 = 0xFF;
    a->unkBBD = 1;
    a->prevPos[0] = a->pos[0];
    a->prevPos[1] = a->pos[1];
    a->prevPos[2] = a->pos[2];
    a->prevRot[0] = a->rot[0];
    a->prevRot[1] = a->rot[1];
    a->prevRot[2] = a->rot[2];
    a->prevRot[3] = a->unk96;
    D_00750340[a->act[0]](a);
    func_0070AB80(a);
}

#endif
