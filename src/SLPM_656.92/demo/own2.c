/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

extern f32 D_0024B098;
extern f32 D_0024B09C;
extern s32 D_00568710[];
s32 flSetRenderState(s32, s32);
s32 func_0019CD60(s32, s32 *);
s32 func_001AE290();
s32 func_001AE430(s32, s32);
s32 func_0054E6B0(f32, s32 *);
s32 rescache_lookup_current(s32);

void func_005442B0(void);

void func_005442B0(void) {
    s32 sp1C;

    sp1C = rescache_lookup_current(9);
    if (sp1C != 0) {
        func_001AE290();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        func_0019CD60(1, &sp1C);
        flSetRenderState(4, sp1C);
        func_001AE430(4, 5);
        func_0054E6B0(D_0024B098, D_00568710);
        func_0054E6B0(D_0024B09C, D_00568710);
    }
}
