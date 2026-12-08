/* GAME.BIN, File 2: functions between 0x5C0000 and 0x640000 that behave like the original but do not match yet. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"

extern u32 D_0048AD90[];
extern u32 D_0073C200[];
extern u8 D_004912BD[];

/* Per weapon, 0x44 bytes; flag 8 of the first word is tested by the actor code. */
typedef struct WeaponRow {
    u32 flags; /* 0x00 */
    u8 pad4[0x40];
} WeaponRow;
extern WeaponRow D_006E5940[];

/* A table of 16-bit scores, ten per row, from 0xC00. */
typedef struct ScoreTable {
    u8 pad0[0xC00];
    s16 value[16][10]; /* 0xC00 */
} ScoreTable;

#ifdef NON_MATCHING /* delay slot: the original sets the result to 0 in the delay slot of the first branch; 2 words off */
/* Tells whether the actor in action 2 has the flag its kind checks: byte 0xD00 for kind 0x1A, bit 0x2000 of 0xCB0 otherwise. */
s32 func_00614DD0(ActorD *a) {
    switch (a->act[0]) {
    case 2:
        switch (a->kind) {
        case 0x1A:
            return a->unkD00;
        default:
            return (a->unkCB0 & 0x2000) != 0;
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING /* branch layout: the range test leaves an extra b/nop in the original; 3 words off */
/* Hides the actor when the room is 0x15 to 0x17 and the room variant's bit is set in a 32-bit bitmap. */
void func_005E48F0(ActorD *a) {
    u16 room = D_00306590.unk1A;
    u16 idx;

    if (room >= 0x15 && room < 0x18) {
        idx = D_00306590.unk1C;
        if (D_0048AD90[idx >> 5] & (1 << (idx & 0x1F))) {
            a->visible = 0;
        }
    }
}
#endif

#ifdef NON_MATCHING /* registers: the constant 30 and the ternary result take other registers; 7 words off */
/* In step 0 sets the frame count at 0xCE5 to 30 and the actor's value at 0x12 to 15 or 30 by the 30-frames option. */
s32 func_006025C0(ActorD *a) {
    if (a->act[2] != 0) {
        return 0;
    }
    a->unkCE5 = 0x1E;
    a->unk12 = D_00306590.unkC ? 0xF : 0x1E;
    return 0;
}
#endif

#ifdef NON_MATCHING /* registers: address arithmetic is scheduled in another order; 26 words off */
/* Lowers the score at [row][col] by 0x9C4 divided by the divisor for `kind`, plus 1, and zeroes it when it leaves 0 to 0x1FFF. */
void func_00613B60(ScoreTable *t, s32 unused, u8 kind, u8 row, u8 col) {
    s16 *p = &t->value[row][col];

    *p -= (s16)(0x9C4 / D_0073C200[kind & 7] + 1);
    if (*p < 0 || *p >= 0x2000) {
        *p = 0;
    }
}
#endif

#ifdef NON_MATCHING /* delay slot: the original leaves the delay slots of the early branches empty; 18 words off */
/* For a player-kind actor, counts a point at 0xFCA up to 255 while its weapon has flag 8; otherwise copies the actor's
   byte at 0xC8C to 0xC8F, sets bit 0x20 of 0xD96 and records the kind in 0xDA6. */
void func_00631C50(ActorD *a) {
    u8 kind = a->kind;

    if (a->type == 0 && kind == D_004912BD[0]) {
        if (D_006E5940[a->unkCB8].flags & 8) {
            if (a->unkFCA < 0xFF) {
                a->unkFCA++;
            }
        } else {
            a->unkC8F = a->unkC8C;
            a->unkD96 |= 0x20;
            a->unkDA6 = kind;
        }
    }
}
#endif

#ifdef NON_MATCHING /* delay slot: the original sets the result to 0 in the delay slot of the branch past the switch; 2 words off */
/* Tells whether the actor in action 2 is in step 1, 0x32, or step 2 with flag 8 on its weapon. */
s32 func_00638E50(ActorD *a) {
    switch (a->act[0]) {
    case 2:
        switch (a->act[1]) {
        case 1:
        case 0x32:
            return 1;
        case 2:
            if (D_006E5940[a->unkCB8].flags & 8) {
                return 1;
            }
            break;
        }
    }
    return 0;
}
#endif
