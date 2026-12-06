// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"

#define CUR (*(u8 *)0x491291)
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
extern u32 D_0048AD90[];
extern u32 D_0048ADD0[];
extern u16 D_0048AFB4[][6];
extern Unk3AEF50 D_003AEF50[];
s8 ItemPlace_IsTaken(s16 a);
s32 Scr_IfFlagAB(u32 *args);
static inline u32 FlagTest(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}
s32 Scr_Sleep(u32 *args);
s32 Scr_ReleaseCamera(u32 *args);
s32 Scr_LoopStart(u32 *args);
s32 Scr_IfItemTaken(u32 *args);
s32 Scr_NextRoutineAndYield(u32 *args);
s32 Scr_IfCamera(u32 *args);
s32 script_op_condition_sequence_state_four_candidate(u32 *args);
s32 script_op_condition_session_mode_zero_or_one(u32 *args);
s32 Scr_IfEventFlag(u32 *args);
s32 Scr_IfFlagB(u32 *args);
s32 script_op_condition_strided_halfword_bank_base(u32 *args);
s32 Scr_IfFlagAB(u32 *args);

s32 Scr_Sleep(u32 *args) {
    D_0048BE70.wait[CUR] = args[0];
    return 0;
}

s32 Scr_ReleaseCamera(u32 *args) {
    u8 cur = D_003AEF50[0].cur;

    if (cur == *(u8 *)args) {
        D_003AEF50[0].unk6 = 0;
        D_003AEF50[cur].unk34 = 0;
    }
    return 0;
}

s32 Scr_LoopStart(u32 *args) {
    D_0048BE70.loop[CUR] = D_0048BE70.pc[CUR] + SCRIPT_LEN(*D_0048BE70.pc[CUR]);
    return 0;
}

s32 Scr_IfItemTaken(u32 *args) {
    s16 a = *(s16 *)args;

    D_0048BE70.unk78[CUR]++;
    if (ItemPlace_IsTaken(a) == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

s32 Scr_NextRoutineAndYield(u32 *args) {
    D_0048BE70.entry[CUR]++;
    D_0048BE70.pc[CUR] = D_0048BE70.base[CUR][D_0048BE70.entry[CUR]];
    return 1;
}

s32 Scr_IfCamera(u32 *args) {
    s32 a = args[0];
    s32 b = args[1];

    D_0048BE70.unk78[CUR]++;
    if ((D_003AEF50[0].unk3 == a && b == 1) || (D_003AEF50[0].unk3 != a && b == 0)) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}

s32 script_op_condition_sequence_state_four_candidate(u32 *args) {
    s32 v = args[0];

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if (D_003AEF50[0].unk25 == 4) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (D_003AEF50[0].unk25 != 4) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

s32 script_op_condition_session_mode_zero_or_one(u32 *args) {
    s32 r;

    D_0048BE70.unk78[CUR]++;
    r = 2;
    switch (args[0]) {
    case 0:
        if (is_idle() == 1) {
            r = 0;
        }
        break;
    case 1:
        if (is_idle() == 0) {
            r = 0;
        }
        break;
    }
    if (r != 0) {
        Script_SkipFalseIf();
    }
    return r;
}

s32 Scr_IfEventFlag(u32 *args) {
    u32 n = args[0];
    s8 v = args[1];
    u32 *w;

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        w = &D_0048AD90[n >> 5];
        if (!(*w & (1 << (n & 0x1F)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        w = &D_0048AD90[n >> 5];
        if (*w & (1 << (n & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

s32 Scr_IfFlagB(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];
    u32 *w;

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        w = &D_0048ADD0[n >> 5];
        if (!(*w & (1 << (n & 0x1F)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        w = &D_0048ADD0[n >> 5];
        if (*w & (1 << (n & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

s32 script_op_condition_strided_halfword_bank_base(u32 *args) {
    s32 row = args[0];
    s32 bit = args[1];
    s32 v = args[2];
    u16 *w;

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        w = &D_0048AFB4[row][0];
        if (!(*w & (1 << bit))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        w = &D_0048AFB4[row][0];
        if (*w & (1 << bit)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

s32 Scr_IfFlagAB(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if (FlagTest(D_0048AD90, n)) {
            if (FlagTest(D_0048ADD0, n)) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (FlagTest(D_0048AD90, n) && !FlagTest(D_0048ADD0, n)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}
