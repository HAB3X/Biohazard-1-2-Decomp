/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

extern s32 D_0024B4E4;
s32 load_resource_set(s32, s32);
s32 memset(s32, s32, s32);

void func_005C9770(void);

void func_005C9770(void) {
    s32 temp_v0;

    memset(D_0024B4E4, 0, 0x194);
    temp_v0 = D_0024B4E4;
    load_resource_set(temp_v0 + 0x110, temp_v0 + 0x150);
}
