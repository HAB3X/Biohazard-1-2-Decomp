// cc: ee-gcc2.96 -O2 -G0
/* insdnas: the same code as netdnas's dnas_glue.c, at insdnas's addresses. */

#include "pes6/types.h"

extern s32 func_006B0DD8(s32 a);
extern s32 func_006D7380(s32 a);
extern s32 sceSifRebootIop(const char *img);
extern s32 func_006D8C80;
extern s32 D_006E0A98;
extern s32 DeleteSema(s32 id);

void func_006B10B0(void) {
    func_006D8C80--;
    if (func_006D8C80 == 0) DeleteSema(D_006E0A98);
}

s32 func_006D6A78(const char *img) {
    s32 r = 0;
    if (func_006B0DD8((s32)img) >= 0) {
        if (func_006D7380((s32)img) == 1) r = sceSifRebootIop(img);
        func_006B10B0();
    }
    return r;
}
