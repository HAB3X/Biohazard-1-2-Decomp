/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/game/charmot.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "motion.h"
#include "model.h"
#include "gamedecl.h"

#define LAYER(o, i) (((MotLayers2 *)(o))->l[i])

s32 func_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void func_001B71C0(DrawObjFull *o, s32 se);

/* Sound base (or one of the n from it). */
void func_0056AD50(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (func_00543460(o, 1, frame, speed)) {
        if (n != 0) {
            func_001B71C0(o, (u16)base + (u16)func_001ADEF0(1) % (u16)n);
        } else {
            func_001B71C0(o, (u16)base);
        }
    }
}
