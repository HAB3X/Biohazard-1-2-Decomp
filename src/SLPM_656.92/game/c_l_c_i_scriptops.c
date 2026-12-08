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
extern u16 D_0048AFB0[][6];
s32 func_0066FFF0(u32 *args);
s32 f2_func_0066C3E0(u32 *args);

/* Script condition: skips the following block unless a bit of a flag word is set (or clear, if negated); returns 2
   when it skips. */
s32 func_0066FFF0(u32 *args) {
    s32 row = args[0];
    s32 bit = args[1];
    s32 v = args[2];
    u16 *w;

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        w = &D_0048AFB0[row][0];
        if (!(*w & (1 << bit))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        w = &D_0048AFB0[row][0];
        if (*w & (1 << bit)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script command: moves the script's counter to its next entry and loads its program position. */
s32 f2_func_0066C3E0(u32 *args) {
    D_0048BE70.entry[CUR]++;
    D_0048BE70.pc[CUR] = D_0048BE70.base[CUR][D_0048BE70.entry[CUR]];
    return 1;
}
