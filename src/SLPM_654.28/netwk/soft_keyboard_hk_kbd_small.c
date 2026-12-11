/* NETWK.BIN: small functions of the soft keyboard (hk, kbd). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;

int func_005542C0();

void func_005A6E50(void) {
    func_005542C0();
}

extern u8 D_005E7A70[];
extern u8 D_005E7B70[];
extern s16 D_005E8170[];
extern s16 D_005E8172[];
extern int D_0023C160;

/* Finds the entry of the reverse pattern table that matches the start of arg0 (arg1 bytes long); stores the longest partial match length in *arg2. */
u8 *match_raw_prefix_against_owned_reverse_pattern_table(u8 *arg0, int arg1, int *arg2);
#ifdef NON_MATCHING   /* 7 words differ: the pattern pointer and the table lower bound swap registers (t8/t4) in the scan loop */
u8 *match_raw_prefix_against_owned_reverse_pattern_table(u8 *arg0, int arg1, int *arg2) {
    int best = 1;
    u8 *p;
    u8 *lo;
    int c = *arg0;
    u8 idx;

    if (c < 0xA0) {
        *arg2 = 1;
        return 0;
    }
    idx = (c & 0xFF) - 0xA0;
    p = D_005E7B70 + D_005E8172[idx] * 4 - 4;
    lo = D_005E7B70 + D_005E8170[idx] * 4;
    for (; p >= lo; p -= 4) {        u8 *s = arg0 + 1;
        int m;
        int n = arg1 - 1;
        u8 *pat = D_005E7A70 + p[2];
        int len = 1;

        m = *pat++ - 1;

        for (;;) {
            if (m == 0) {
                if (best < len) best = len;
                *arg2 = best;
                return p;
            }
            if (n == 0) {
                if (D_0023C160 >= 3) return (u8 *)-1;
                break;
            }
            len++;
            if (*pat != *s) {
                if (best < len) best = len;
                break;
            }
            s++; pat++; n--; m--;
        }
    }
    *arg2 = best;
    return 0;
}
#endif

/* Adds to a transition rank for modifier classes (arg1) and special raw codes (arg0) in the given range (arg2). */
int adjust_transition_rank_for_modifier_classes_and_special_raw_codes(u8 code, int arg1, int arg2, int arg3);
#ifdef NON_MATCHING   /* 94 words against 83: the original masks arg1 once in the first branch's delay slot and shares it with every later test (v1); this version re-masks it and splits the paths differently */
int adjust_transition_rank_for_modifier_classes_and_special_raw_codes(u8 code, int arg1, int arg2, int arg3) {
    int range;
    int cls;

    if (code == 0xD && (arg1 & 0xFF) == 0) {
        range = arg2 & 0xFF;
        if (range > 0 && range < 0x18) {
            return arg3 + 3;
        }
        return arg3;
    }
    cls = arg1 & 0xFF;
    if (cls >= 4) {
        range = arg2 & 0xFF;
        if (cls < 7 && range > 0 && range < 0x18) {
            if (code == 0x8D || (code == 0x8E && cls == 6)) {
                return arg3 + 0xA;
            }
            if (code >= 0x8D) {
                return arg3;
            }
            return arg3 + 3;
        }
    }
    range = arg2 & 0xFF;
    if (cls == 8 && range >= 0x14 && range < 0x19) {
        if (code >= 0x80 && code < 0x8F) {
            return arg3 + 0xF;
        }
        if (code == 0x92 || code == 0x94 || code == 0xA0 || code == 0xA2 ||
            (u32)(code - 0xAE) < 2 || code == 0xB1 || code == 1) {
            return arg3 + 0xF;
        }
        if (code < 0xA) {
            return arg3 + 3;
        }
        if (code < 0xD) {
            return arg3 + 0xF;
        }
        return arg3 + 3;
    }
    return arg3;
}
#endif
