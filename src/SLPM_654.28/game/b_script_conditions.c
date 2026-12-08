/* GAME.BIN (File 1 only): script condition ops that test a bit bank */

#include "common.h"
#include "script.h"

extern u8 D_0048AE10[];

typedef struct {
    u16 bits;
    u8 pad2[10];
} BitRec;

extern BitRec D_0048AFB4[];

void Script_SkipFalseIf(void);

/* Script condition: skips the following block unless a bit of the byte flag bank is set (or clear, if negated);
   returns 2 when it skips. */
s32 script_op_condition_byte_flag_bank(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk78[(u8)D_0048BE70.cur]++;
    if (v != 0) {
        if ((D_0048AE10[n >> 3] & (1 << (n & 7))) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (D_0048AE10[n >> 3] & (1 << (n & 7))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: skips the following block unless a bit of a table entry is set (or clear, if negated); returns
   2 when it skips. */
s32 script_op_condition_strided_plus4(u32 *args) {
    s32 n = args[0];
    s32 bit = args[1];
    s32 v = args[2];
    s32 bits;

    D_0048BE70.unk78[(u8)D_0048BE70.cur]++;
    if (v != 0) {
        bits = D_0048AFB4[n].bits;
        if ((bits & (1 << bit)) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        bits = D_0048AFB4[n].bits;
        if (bits & (1 << bit)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}
