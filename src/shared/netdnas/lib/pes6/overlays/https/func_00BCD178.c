// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BA8FA8 func_006D9940
#define func_00BAB748 func_006DBC10
#define func_00BC0DC8 func_006F0D80
#define func_00BC5F68 func_006F5F20
#define func_00BCD1C8 func_006FD180
#define func_00BCF2A0 func_006FF258
#define func_00BDB660 func_0070B020
#include "pes6/m2c.h"

extern s32 func_00BA8FA8(void);
extern s32 func_00BAB748(void);
M2C_UNK func_00BC0DC8(s32);
s32 func_00BC5F68(M2C_UNK);
extern void func_00BCD1C8(void);
extern s32 func_00BCF2A0(void);
extern s32 func_00BDB660(void);

// src: PES6 src/overlays/https/func_00BCD178.c func_00BCD178
s32 func_006FD130(void) {
    func_00BCF2A0();
    func_00BCD1C8();
    func_00BAB748();
    func_00BA8FA8();
    func_00BC0DC8(func_00BC5F68(0));
    func_00BDB660();
    return 1;
}
