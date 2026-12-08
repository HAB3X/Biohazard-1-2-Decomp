#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

#define CUR (*(u8 *)0x491291)
extern u32 D_0048BEE8[];
s8 func_0058AC30(u8 a, u16 b);
void Script_SkipFalseIf(void);
extern u8 D_47C8E0[];
extern s8 D_397B23[];
extern u8 D_396E12[];
extern u32 D_396E30[];
extern u8 D_47C8E8[];
extern u32 D_24AFCC;
extern DrawObjFull D_00476DD0[];

/* Script condition: skips the following block when the test of two arguments fails (or holds, if negated); returns
   2 when it skips. */
s32 func_006741B0(u8 *args) {
    u8 a = args[0];
    u16 b = *(u16 *)(args + 4);
    s32 neg = *(s32 *)(args + 8);
    s8 n;

    D_0048BEE8[CUR] = D_0048BEE8[CUR] + 1;
    n = func_0058AC30(a, b);
    if (neg != 0) {
        if (n <= 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (n > 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: skips the following block on the result of a random test, optionally negated; returns 2 when
   it skips. */
s32 func_0066C340(s32 *args) {
    s32 n = args[0];
    s32 neg = args[1];

    D_0048BEE8[CUR] = D_0048BEE8[CUR] + 1;
    if (neg != 0) {
        if ((func_001ADEF0(n) & 1) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (func_001ADEF0(n) & 1) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: skips the following block unless the local player's kind equals the given kind (or does, if
   negated); returns 2 when it skips. */
s32 Scr_IfOurKind(u32 *args) {
    u8 kind = *(u8 *)&args[0];
    s32 v = args[1];

    D_0048BEE8[CUR] = D_0048BEE8[CUR] + 1;
    if (v != 0) {
        if (kind != D_47C8E0[(*(u8 *)0x4912BD) * 0x1100]) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (kind == D_47C8E0[(*(u8 *)0x4912BD) * 0x1100]) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: skips the following block unless the slot's entry has the given kind and is not flagged. */
s32 func_00670100(s8 *args) {
    s32 x;
    s32 a = args[0];
    s8 k = args[4];

    D_0048BEE8[CUR] = D_0048BEE8[CUR] + 1;
    x = D_397B23[a * 4];
    if (x < 0) {
        Script_SkipFalseIf();
        return 2;
    }
    if (k != D_396E12[x * 64] || (*(u32 *)((u8 *)D_396E30 + x * 64) & 2)) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Script condition: skips the following block by whether a slot's entry is valid and not flagged, optionally
   negated. */
s32 func_006701C0(s8 *args) {
    s32 x;
    s32 a = args[0];
    u8 neg = args[4];

    D_0048BEE8[CUR] = D_0048BEE8[CUR] + 1;
    x = D_397B23[a * 4];
    if (neg != 0) {
        if ((s8)x < 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((s8)x >= 0 && !(*(u32 *)((u8 *)D_396E30 + (s8)x * 64) & 2)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: skips the following block by whether the local player's flag 0x20 is set, optionally negated. */
s32 func_006736A0(s32 *args) {
    s32 v = args[0];

    D_0048BEE8[CUR] = D_0048BEE8[CUR] + 1;
    if (v != 0) {
        if (!(*(u32 *)(D_47C8E8 + (*(u8 *)0x4912BD) * 0x1100) & 0x20)) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (*(u32 *)(D_47C8E8 + (*(u8 *)0x4912BD) * 0x1100) & 0x20) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: skips the following block unless a character of the given kind is (or is not) in the game;
   returns 2 when it skips. */
s32 Scr_IfKindInGame(u8 *args) {
    u8 kind = args[0];
    u32 i;
    u8 want = args[4];
    u8 found = 0;

    D_0048BEE8[CUR] = D_0048BEE8[CUR] + 1;
    for (i = 0; i < D_24AFCC; i++) {
        if (kind == *((u8 *)D_00476DD0 + i * 0x1100 + 0xBB0)) {
            found = 1;
            break;
        }
    }
    if ((want == 1 && found == 0) || (want == 0 && found == 1)) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}
