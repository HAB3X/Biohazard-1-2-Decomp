/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/game/objmot.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"
#define R(o) ((f32 *)(o)->unk4E4)

void func_00547B20(DrawObjFull *o);

/* Marks every motion layer of o (both copies, 0x1F0 and 0x370) to start over. */
void func_00547B20(DrawObjFull *o) {
    u32 i;

    for (i = 0; i < (u8)o->unk524; i++) {
        ((u8 *)o)[0x1F0 + i * 0x20] = 1;
        ((u8 *)o)[0x370 + i * 0x20] = 1;
    }
}
