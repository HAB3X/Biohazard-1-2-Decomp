/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

extern s32 D_0024B538;
extern s32 D_0024B53C;
extern s8 D_0024B540;
extern s8 D_0024B541;
extern s32 D_0024B544;
extern s32 D_008B4C40[];
s32 func_1C17D0(s32);
extern s32 lbShop[];
s32 memset(s32 *, s32, s32);

void func_007D4EC0(s8 arg0, s8 arg1);
void func_007D4ED0(s8 *arg0, s8 *arg1);
void func_007D66D0(s32 arg0);
void func_007D67E0(void);

void func_007D4EC0(s8 arg0, s8 arg1) {
    D_0024B540 = arg0;
    D_0024B541 = arg1;
}

void func_007D4ED0(s8 *arg0, s8 *arg1) {
    *arg0 = D_0024B540 - 1;
    *arg1 = D_0024B541 - 1;
}

void func_007D66D0(s32 arg0) {
    s32 var_a0;

    var_a0 = (s32) (arg0 & 0xF000) >> 0xC;
    if ((u32) var_a0 >= 8U) {
        var_a0 = 0;
    }
    func_1C17D0(var_a0);
}

void func_007D67E0(void) {
    memset(lbShop, 0, 0x90);
    D_0024B53C = 0;
    D_0024B538 = 0;
    memset(D_008B4C40, 0, 0x800);
    D_0024B544 = 0;
    D_0024B540 = 0;
    D_0024B541 = 0;
}
