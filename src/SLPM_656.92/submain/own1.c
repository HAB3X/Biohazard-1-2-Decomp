/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

extern s32 D_0024B044;
s32 clr_eft_work();
s32 func_001AEC40(s32 *);
s32 func_001B3920();
extern s32 func_00341AF0[];
extern s32 func_00344CB0[];
s32 func_00345480();
s32 func_003478E0();
s32 func_0034AC40();
s32 func_0034DBC0(s32);
s32 func_0034DCB0(s32);
s32 func_1D30E0();

void func_00344AE0(void);
void func_00344BC0(void);
void func_00344C40(void);
void func_0034DC50(s32 arg0);

void func_00344AE0(void) {
    func_1D30E0();
}

void func_00344BC0(void) {
    clr_eft_work();
    func_003478E0();
    func_0034AC40();
    func_001AEC40(func_00344CB0);
    func_001B3920();
    func_00345480();
}

void func_00344C40(void) {
    clr_eft_work();
    func_003478E0();
    func_0034AC40();
    func_001AEC40(func_00341AF0);
    func_001B3920();
}

void func_0034DC50(s32 arg0) {
    if (arg0 == 9) {
        D_0024B044 = 1;
    } else {
        D_0024B044 = 0;
    }
    if (arg0 != 0) {
        func_0034DBC0(arg0 - 1);
    }
    func_0034DCB0(arg0);
}
