#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"
#include "script.h"

/* A record the slot-counting functions below read: active flag and three byte values, named by offset. */
typedef struct SlotGroup {
    s8 active; /* 0x00 */
    u8 pad01[0x19 - 0x01];
    u8 unk19; /* 0x19 */
    u8 pad1A[0x25 - 0x1A];
    s8 unk25; /* 0x25 */
    s8 unk26; /* 0x26 */
    u8 unk27; /* 0x27 */
} SlotGroup;

extern u8 D_0023AD18[];
extern s32 D_24AFCC;
extern u8 D_00476DD0[];
s16 func_00603480(u8 a, u8 b);

/* Does nothing for this kind except read the target and action bytes. */
static void func_006F1D00(ActorF2 *a) {
    if (a->target != NULL) {
        /* match: the unused read of the action byte is what the original leaf compiles to; volatile keeps it */
        (void)*(volatile u8 *)&a->act[2];
    }
}

/* Clears the actor's two counters at 0xC and 0xE, then in action 1 sets 0xE from func_00603480 (step 0) or to 90 (step 1) and runs func_006F1D00. */
void func_006F1D20(ActorF2 *a) {
    a->unkE = 0;
    a->unkC = 0;
    switch (a->act[0]) {
    case 1:
        switch (a->act[1]) {
        case 0:
            a->unkE = func_00603480(1, a->act[0]);
            break;
        case 1:
            a->unkE = 0x5A;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    func_006F1D00(a);
}

/* Does nothing for this kind except read the target and action bytes. */
static void func_006CB9F0(ActorF2 *a) {
    if (a->target != NULL) {
        /* match: the unused read of the action byte is what the original leaf compiles to; volatile keeps it */
        (void)*(volatile u8 *)&a->act[2];
    }
}

/* Same counter set-up as func_006F1D20, ending in func_006CB9F0. */
void func_006CBA10(ActorF2 *a) {
    a->unkE = 0;
    a->unkC = 0;
    switch (a->act[0]) {
    case 1:
        switch (a->act[1]) {
        case 0:
            a->unkE = func_00603480(1, a->act[0]);
            break;
        case 1:
            a->unkE = 0x5A;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    func_006CB9F0(a);
}

/* Resets the script VM's three pairs at 0x90 and its eight sound slots (0xA8, 0xC8 and the numbers at 0xE8) and clears four words at 0x4911A0 to 0x4911C8. */
void func_0066B670(void) {
    s32 i;
    s32 j;

    *(s32 *)0x4911B8 = 0;
    *(s32 *)0x4911C8 = 0;
    *(u8 **)0x4911A0 = D_0023AD18;
    *(u8 **)0x4911B0 = D_0023AD18;
    for (i = 0; i < 3; i++) {
        D_0048BE70.unk90[i][0] = 0;
        D_0048BE70.unk90[i][1] = 0;
    }
    *(u8 *)0x3137C8 = 1;
    for (j = 0; j < 8; j++) {
        *(s32 *)((u8 *)&D_0048BE70 + j * 4 + 0xC8) = 0;
        *(s16 *)((u8 *)&D_0048BE70 + j * 2 + 0xA8) = -1;
        *(u8 *)((u8 *)&D_0048BE70 + j + 0xE8) = j;
    }
}

/* Counts the slots set in the group's mask, a slot of kind 1 counting twice, and returns whether that count is at least its requirement at 0x25. */
s32 func_0068BCE0(SlotGroup *rec, s32 slot) {
    s32 i;
    s32 total = 0;
    u32 mask;

    if (rec == NULL || rec->active == 0) {
        return 0;
    }
    mask = rec->unk27 | (1 << (s8)slot);
    for (i = 0; i < D_24AFCC; i++) {
        if (mask & (1 << i)) {
            total += (D_00476DD0[i * 0x1100 + 0xBB0] == 1) ? 2 : 1;
        }
    }
    return total >= rec->unk25;
}

/* Counts the slots set in the group's mask (plus the given slot) and returns the count. */
s32 func_0068BDF0(SlotGroup *rec, s32 slot) {
    s32 i;
    s32 count = 0;
    u32 mask;

    if (rec == NULL || rec->active == 0) {
        return 0;
    }
    mask = rec->unk19 | (1 << (u8)slot);
    for (i = 0; i < D_24AFCC; i++) {
        if (mask & (1 << i)) {
            count++;
        }
    }
    return (s8)count;
}

/* Counts the slots set in the group's mask (plus the given slot) and returns whether the group's capacity at 0x26 is at least that count. */
s32 func_0068BD80(SlotGroup *rec, s32 slot) {
    s32 i;
    s32 count = 0;
    u32 mask;

    if (rec == NULL || rec->active == 0) {
        return 0;
    }
    mask = rec->unk27 | (1 << (s8)slot);
    for (i = 0; i < D_24AFCC; i++) {
        if (mask & (1 << i)) {
            count++;
        }
    }
    return rec->unk26 >= count;
}

