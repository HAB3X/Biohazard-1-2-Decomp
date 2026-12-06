/* NETAQ.BIN, File 1: sums the game's per-slot counters into one result record. */
#include "common.h"

typedef struct {
    u16 unk0;               /* 0x6D4 */
    u16 unk2;               /* 0x6D6 */
    u32 unk4[4][2];         /* 0x6D8 */
    u8 unk24[0x94 - 0x24];
    u8 unk94;               /* 0x768 */
    u8 unk95[3];
} AQSlotCounters;

/* the game's result data at D_00301D60: the fields used here, by offset */
typedef struct {
    u8 unk0[0x6CC];
    s32 unk6CC;
    s32 unk6D0;
    AQSlotCounters row[0x30];   /* 0x6D4 */
    u8 unk2354[0x2374 - 0x2354];
    u32 unk2374;
    u32 unk2378[4];
    u16 unk2388;
    u16 unk238A[5];
    u16 unk2394[4];
    u16 unk239C[9];
    u8 unk23AE[0x41B4 - 0x23AE];
    s32 unk41B4;
} AQResultData;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 unkC[0x1C - 0xC];
    u16 unk1C[16];
    u16 unk3C[16];
    u32 unk5C[16];
    u8 unk9C[16];
    u16 unkAC[5];
    u16 unkB6;
    u8 unkB8[9];
    u8 unkC1;
    u8 unkC2;
    u8 unkC3;
    u8 unkC4[4];
} AQResultRecord;

extern AQResultData D_301D60;
extern void func_34D120(int, void *);

#ifdef NON_MATCHING   /* 5 instructions differ: the last loop computes the row and output offsets in swapped temporaries */
/* Sums the game's per-slot counters into one result record (shares of each class, fastest times). */
void func_00822A30(AQResultRecord *out) {
    s32 b;
    s32 i;
    s32 j;
    s32 k;
    u32 min;
    AQResultData *d = &D_301D60;
    s32 sumA;
    u32 sumB;

    b = 0;
    sumA = 0;
    for (i = 0; i < 0x30; i++) {
        sumA += d->row[i].unk0;
        b += d->row[i].unk2;
    }
    sumB = 0;
    for (i = 0; i < 4; i++) {
        sumB += d->unk2378[i];
    }
    out->unk0 = d->unk6CC;
    out->unk4 = d->unk41B4;
    for (i = 0; i < 9; i++) {
        out->unkB8[i] = 0;
    }
    if (sumA != 0) {
        for (i = 0; i < 9; i++) {
            out->unkB8[i] = d->unk239C[i] * 0x64 / sumA;
        }
    }
    out->unk8 = d->unk6D0;
    out->unkC2 = 0;
    if (sumA != 0) {
        out->unkC2 = b * 0x64 / sumA;
    }
    func_34D120(0, out->unkC);
    out->unkC3 = 0;
    if (sumA != 0) {
        out->unkC3 = d->unk2374 / sumA;
    }
    out->unkB6 = d->unk2388;
    if (sumB != 0) {
        for (i = 0; i < 4; i++) {
            out->unkC4[i] = d->unk2378[i] * 0x64 / sumB;
        }
    }
    out->unkAC[0] = d->unk238A[0];
    out->unkAC[1] = d->unk238A[1];
    out->unkAC[2] = d->unk238A[2];
    out->unkAC[3] = d->unk238A[3];
    out->unkAC[4] = d->unk238A[4];
    for (i = 0; i < 16; i++) {
        min = 0;
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 2; k++) {
                if (d->row[i].unk4[j][k] != 0) {
                    if (min == 0) {
                        min = d->row[i].unk4[j][k];
                    } else if (d->row[i].unk4[j][k] < min) {
                        min = d->row[i].unk4[j][k];
                    }
                }
            }
        }
        out->unk5C[i] = min;
    }
    for (i = 0; i < 16; i++) {
        out->unk9C[i] = d->row[i].unk94;
    }
    for (i = 0; i < 16; i++) {
        out->unk1C[i] = d->row[i].unk0;
        out->unk3C[i] = d->row[i].unk2;
    }
}
#endif
