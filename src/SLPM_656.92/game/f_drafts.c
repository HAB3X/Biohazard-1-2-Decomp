/* File 2 near misses kept for later work. Build with -DNON_MATCHING to compile them. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "sce.h"

#ifdef NON_MATCHING

/* Sets up the two display packet buffers of the GS list. Same structure; the saved registers and constant registers differ (68 words by alignment). */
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

    g = &D_00720AA0;
    D_00767114[0] = 0x30;
    D_0076711C[0] = 0x81;
    D_00767120[0] = 0x900;
    D_00767154[0] = 0x28;
    D_00767124[0] = 2;
    D_00720AB8[0] = D_0076A6EC[0];
    D_0076712C[0] = (D_0076A6EC[0] + D_00767120[0] * D_0076711C[0] + 0x3F) & ~0x3F;
    if ((*(u8 *)0x49134C) == 2) {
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

#endif
