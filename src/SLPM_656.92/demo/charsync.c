/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/game/charsync.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#define M8(off) (*(u8 *)&m.data[(off) - 0x54])
#define M16(off) (*(s16 *)&m.data[(off) - 0x54])
#define M32(off) (*(s32 *)&m.data[(off) - 0x54])
#define MF(off) (*(f32 *)&m.data[(off) - 0x54])
s8 func_005499D0(u8 i);
s8 func_00549A20(u8 i);

s16 func_00549B10(u8 i);
s16 func_00549B40(u8 i);

/* The weapon kind of item slot i. */
s16 func_00549B10(u8 i) {
    return func_005499D0(i);
}

/* The weapon kind of item slot i. */
s16 func_00549B40(u8 i) {
    return func_00549A20(i);
}
