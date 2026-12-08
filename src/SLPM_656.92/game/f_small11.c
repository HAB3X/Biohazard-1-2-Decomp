#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"

typedef struct {
    u8 pad0[0x16];
    s8 unk16; /* 0x16 */
    s8 unk17; /* 0x17 */
    u8 pad18[5];
    s8 unk1D; /* 0x1D */
    u8 pad1E;
    s8 unk1F; /* 0x1F */
} GridRect;

typedef struct {
    s16 id; /* 0x00 */
    s8 kind; /* 0x02 */
} TalkRef;

typedef struct {
    u8 pad0[0xE4];
    s32 key[32]; /* 0xE4 */
} TalkTable;

typedef struct {
    s16 id; /* 0x00 */
    s16 unk2; /* 0x02 */
} PoolSlot;

typedef struct {
    u8 padBC0[0xDC0];
    s32 unkDC0; /* 0xDC0 */
    s32 unkDC4; /* 0xDC4 */
    s32 unkDC8; /* 0xDC8 */
    s16 unkDCC; /* 0xDCC */
    s16 unkDCE; /* 0xDCE */
    u8 unkDD0; /* 0xDD0 */
    u8 unkDD1; /* 0xDD1 */
    s16 unkDD2; /* 0xDD2 */
    u8 unkDD4; /* 0xDD4 */
    u8 unkDD5; /* 0xDD5 */
    u8 unkDD6; /* 0xDD6 */
    u8 unkDD7; /* 0xDD7 */
} ActorTalkF2;

typedef struct {
    s32 packed; /* 0x00: a base flag in the low byte and a random span in the high byte */
    s32 want; /* 0x04 */
} FlagRandOp;

extern u8 D_0048BF7D[];
extern u32 D_24AFCC;
extern u8 D_00476DD0[];
extern RoomObjRec D_00395720[];
extern s32 D_007195A4[];
extern u8 D_007194C0[];
extern PoolSlot D_00717B20[];
extern s32 D_24B1C8;
extern s32 D_24B1C4;
extern s32 D_0048BEE8[];
#define SCRIPT_CUR (*(u8 *)0x491291)
extern u8 D_0048AE10[];
u16 func_001ADEF0(s32 n);
void *memset(void *p, s32 c, u32 n);
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
TalkRef *func_00692990(s32 who, s32 i, s32 alt);
void func_00694970(ActorF2 *a, TalkRef *t);
void choose_speech_history_key(s32 id);
void zero_scene_auxiliary_sixteen_record_pool(void);
void Script_SkipFalseIf(void);
s8 func_0068B420(GridRect *r);
s8 f2_func_0068B4E0(GridRect *r);
s8 func_0068B590(GridRect *r);
s8 func_0068B650(GridRect *r);
void func_00689A90(void);

/* Script op: for a non-zero argument it continues when some player is out of the game and skips the false branch otherwise; for zero it continues when every player is in the game and skips the branch otherwise; returns 2 when it skipped, else 0. */
s32 func_00672E50(s32 *op) {
    s32 i;
    s32 any;

    any = *op;
    D_0048BEE8[SCRIPT_CUR]++;
    if (any != 0) {
        for (i = 0; i < (s32)D_24AFCC; i++) {
            if (Char_IsOutOfGame((ActorF2 *)(D_00476DD0 + i * 0x1100), 0) != 0) {
                Script_SkipFalseIf();
                return 2;
            }
        }
        return 0;
    }
    for (i = 0; i < (s32)D_24AFCC; i++) {
        if (Char_IsOutOfGame((ActorF2 *)(D_00476DD0 + i * 0x1100), 0) != 0) {
            return 0;
        }
    }
    Script_SkipFalseIf();
    return 2;
}

/* Script op: tests the flag number given by the low byte plus a random part limited by the high byte against the wanted setting at +4, and skips the false branch (returning 2) when they differ; otherwise returns 0. */
s32 func_0066D8C0(FlagRandOp *op) {
    s32 packed;
    s32 roll;
    s32 want;
    u32 flag;

    packed = op->packed;
    roll = func_001ADEF0(0) & 0xFFFF;
    want = op->want;
    flag = (packed & 0xFF) + (((u32)(packed & 0xFF000000) >> 24) & roll);
    D_0048BEE8[SCRIPT_CUR]++;
    if (want != 0) {
        if (!(D_0048AE10[flag >> 3] & (1 << (flag & 7)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else if (D_0048AE10[flag >> 3] & (1 << (flag & 7))) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Looks through the 3000 talk entries of the local player's character kind and, for each real one of kind 3, passes it to func_00694970 and chooses its speech history key. */
void func_006946F0(void) {
    TalkRef *t;
    s32 i;

    D_007195A4[0] = -1;
    i = 0;
    do {
        t = func_00692990(((ActorF2 *)(D_00476DD0 + D_0048BF7D[0] * 0x1100))->kind, i, 0);
        if (t != NULL && t->id >= 0 && t->kind == 3) {
            func_00694970((ActorF2 *)(D_00476DD0 + D_0048BF7D[0] * 0x1100), t);
            if (*(s32 *)(D_007194C0 + t->kind * 4 + 0xC4) != 0) {
                choose_speech_history_key(*(s32 *)(D_007194C0 + t->kind * 4 + 0xC4));
            }
        }
        i++;
    } while (i < 0xBB8);
}

/* Tests the grid edge next to a room object in the direction the mask picks (1, 2, 4 or 8 of the sides the object allows) and returns that test's result; 0 when the object is not in use, is flagged 0x10, has a player bit set or has no value at 0x25. */
s8 func_0068B2E0(s32 id, s32 sides) {
    s8 free;
    RoomObjRec *r;
    s32 mask;

    free = 0;
    r = &D_00395720[(u8)id & 0x1F];
    if (r->used == 0 || (mask = sides & 0xFF) == 0) {
        return 0;
    }
    if (r->flags & 0x10) {
        return 0;
    }
    if (r->unk19 != 0) {
        return 0;
    }
    if (r->unk25 <= 0) {
        return 0;
    }
    func_00689A90();
    switch (r->unk18 & mask) {
    case 1:
        free = func_0068B590((GridRect *)r);
        break;
    case 2:
        free = func_0068B420((GridRect *)r);
        break;
    case 4:
        free = func_0068B650((GridRect *)r);
        break;
    case 8:
        free = f2_func_0068B4E0((GridRect *)r);
        break;
    }
    return free;
}

/* Resets the talk state: clears the talk table, the auxiliary record pool, marks the 32 speech history keys and the 1000 pool slots unused, zeroes both counters and clears the talk members of every actor. */
void func_00692AA0(void) {
    s32 i;
    u32 count;
    u32 j;
    ActorTalkF2 *a;

    memset(D_007194C0, 0, 0xA3C);
    zero_scene_auxiliary_sixteen_record_pool();
    for (i = 31; i >= 0; i--) {
        ((TalkTable *)D_007194C0)->key[i] = -1;
    }
    for (i = 0; i < 1000; i++) {
        D_00717B20[i].id = -1;
        D_00717B20[i].unk2 = 0;
    }
    count = D_24AFCC;
    D_24B1C8 = 0;
    D_24B1C4 = 0;
    for (j = 0; j < count; j++) {
        a = (ActorTalkF2 *)(D_00476DD0 + j * 0x1100);
        a->unkDC4 = 0;
        a->unkDC8 = 0;
        a->unkDCC = 0;
        a->unkDCE = 0;
        a->unkDD0 = 0;
        a->unkDD1 = 0;
        a->unkDD2 = 0;
        a->unkDD4 = 0;
        a->unkDD5 = 0;
        a->unkDD6 = 0;
        a->unkDD7 = 0;
        a->unkDC0 = 0;
    }
}

/* Resets the talk state: clears the auxiliary record pool, marks the 32 speech history keys and the 1000 pool slots unused, zeroes both counters and clears the talk members of every actor. */
void func_00692B90(void) {
    s32 i;
    u32 count;
    u32 j;
    ActorTalkF2 *a;

    zero_scene_auxiliary_sixteen_record_pool();
    for (i = 31; i >= 0; i--) {
        ((TalkTable *)D_007194C0)->key[i] = -1;
    }
    for (i = 0; i < 1000; i++) {
        D_00717B20[i].id = -1;
        D_00717B20[i].unk2 = 0;
    }
    count = D_24AFCC;
    D_24B1C8 = 0;
    D_24B1C4 = 0;
    for (j = 0; j < count; j++) {
        a = (ActorTalkF2 *)(D_00476DD0 + j * 0x1100);
        a->unkDC4 = 0;
        a->unkDC8 = 0;
        a->unkDCC = 0;
        a->unkDCE = 0;
        a->unkDD0 = 0;
        a->unkDD1 = 0;
        a->unkDD2 = 0;
        a->unkDD4 = 0;
        a->unkDD5 = 0;
        a->unkDD6 = 0;
        a->unkDD7 = 0;
        a->unkDC0 = 0;
    }
}
