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

/* Sets up the two display packet buffers of the GS list. Same length as the original; the order of the global reads and the loop's two registers differ (about 19 words by alignment). */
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
    D_00720AB8[0] = D_0076A6EC[0];
    D_0076712C[0] = (D_0076A6EC[0] + D_00767120[0] * D_0076711C[0] + 0x3F) & ~0x3F;
    mode = *(u8 *)0x49134C;
    D_00767154[0] = 0x28;
    if (mode == 2) {
        p = g->unk1C + 3;
        for (i = 0; i < (g->unk14 << 8); i++, p += 4) {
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
        }
    }
    step = (g->unk14 * 0x90 + 0x9F + g->unk44 * 0x120) & ~0x3F;
    q = buf;
    g->unk38 = val;
    g->unk3C = val + 0x20;
    for (j = 0; j < 2; j++) {
        u8 *e = q;
        g->unk20[j] = (s32)q;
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
        g->unk28[j] = func_006B8780(g, (s32)(e + 0x50), e);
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


/* Picks a target and one of two actions by distance, then runs func_00708F90. One word off: the original puts the argument of func_00708F90 in its delay slot. */
s32 func_00704D90(ActorF2 *a, s32 x, f32 y);
void func_007086A0(ActorF2 *a);
void func_00708780(ActorF2 *a);
void func_00708F90(ActorF2 *a);
extern void (*D_00750190[])(ActorF2 *);

/* Moves the actor toward its target when one is picked, otherwise runs the handler for its current phase. */
void func_00705F50(ActorF2 *a) {
    a->unkC4A = 0;
    if ((a->act[1] != 3 || a->act[1] != 6) && Thing_PickTarget(a, 0xFA) != 0) {
        if (func_00704D90(a, 0x8000, 150.0f) != 0) {
            func_00708780(a);
            return;
        }
        func_007086A0(a);
    } else {
        D_00750190[a->act[1]](a);
    }
    func_00708F90(a);
}

/* Resets an actor's action and state bytes and marks its slot record. One word off: the original leaves a nop in the delay slot before the final flag stores. */
typedef struct {
    u8 pad0[0x22];
    u16 flags2; /* 0x22 */
    u8 pad24[0x78 - 0x24];
} SlotRecord;
extern SlotRecord D_003614F0[];

/* Flags the actor's slot record, clears its counters and puts it in action 0. */
void func_00712E00(ActorF2 *a) {
    SlotRecord *r = &D_003614F0[a->unkFD1];

    r->flags2 |= 1;
    a->unkFEF = 0;
    a->unkFEE = 0;
    a->unkFED = 0;
    a->unkFEC = 0;
    a->act[0] = 0;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkFD4 = 0;
    a->unkFD3 = 0;
    a->unkFEB = 1;
    if (!(a->unkBB8 & 0x8000000)) {
        if (a->unkFD3 != 0) {
            a->act[0] = 0;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            a->unkFD4 = 0;
            a->unkFD3 = 0;
        }
        a->visible = 1;
        a->unk103E = 0;
    }
    a->unk1168 = 0;
}

/* Resets an actor's state bytes and vectors and calls func_006D4B20. One word off: the original keeps an `andi v1,v0,0xff` of the call's result. */
typedef struct {
    f32 v[4];
} Vec4F;
extern f32 **D_007350EC[];
extern s32 D_0074CAF0[];
void func_006D4A40(ActorF2 *a);

/* Resets the actor's counters, light vectors and a few flags to their start values. */
void func_006C4410(ActorF2 *a) {
    a->unkD81 = 0;
    a->unkD84 = 0;
    a->unkC4C = 0;
    func_006D4A40(a);
    a->unk1A8 = D_0074CAF0[0];
    a->unk1D8 = *(s32 *)0x24A320;
    *(Vec4F *)a->unkC8C = *(Vec4F *)D_007350EC[0][0];
    *(Vec4F *)a->unk1AC = *(Vec4F *)a->unkC8C;
    *(Vec4F *)a->unk1BC = *(Vec4F *)a->unk1AC;
    func_006D4B20(a);
}


/* Script op: sets bit args[4] in the byte row of D_0048BF60 for area args[0]. Parked, REG-ONLY, 15 words off: the row pointer is hoisted in the original. */
typedef struct {
    u8 area; /* 0x00 */
    u8 pad1[3];
    u8 bit; /* 0x04 */
} BitArgs;

/* Sets a bit in the byte row of the game state that the arguments name. */
void func_00661020(BitArgs *args) {
    s32 row = args->area - 1;
    u16 mask = 1 << args->bit;
    u8 *p;

    if (row < 0) {
        row = 0;
    }
    p = (u8 *)&D_0048BF60 + row;
    p[0xCE] &= ~mask;
    p[0xCE] |= mask;
}

/* Action handler: walks the actor along its heading at a speed scaled by D_24B1D0 and then plays motion 7. Parked, FLOAT-ORDER, 4 words off: unsigned conversion and constant order, one saved register too many. */
extern u8 D_24B1D0;
void func_006F7500(ActorF2 *a, s32 motion, f32 start);
void func_006F7030(ActorF2 *a, s32 act, s32 step);
void activate_actor_animation_track_banks(ActorF2 *a);
f32 func_003400C0(s16 angle);
f32 func_00340100(s16 angle);

/* Starts motion 0x12 and moves the actor along its heading, reversing at half the animation, then starts motion 7
   when it ends. */
void func_006F5C50(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkD18 = 1.5f * (u32)D_24B1D0;
        func_006F7500(a, 0x12, 0.0f);
        break;
    case 1:
        a->pos[0] += a->unkD18 * func_003400C0(((ActorAltF2 *)a)->unkD24);
        a->pos[2] += a->unkD18 * func_00340100(((ActorAltF2 *)a)->unkD24);
        if (!(a->unk1E4 < a->unk1E8 / 2.0f)) {
            a->unkD18 = -1.5f * (u32)D_24B1D0;
        }
        if ((s8)tick_actor_animation_tracks_candidate((DrawObjFull *)a, 1.0f) > 0) {
            func_006F7500(a, 7, 20.0f);
            activate_actor_animation_track_banks(a);
            func_006F7030(a, 1, 8);
        }
        break;
    }
}

#endif
