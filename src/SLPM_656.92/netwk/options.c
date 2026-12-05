/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/options.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "cri.h"
#include "sce.h"
#include "options.h"
#include "game.h"
#include "object.h"
void Layout_Image(void);
void Layout_InputEnd(void);
void func_00556880(void);
void func_005573E0(void);
void func_00560860(void);
#define ADX_WORK(nch, ibuf) ((nch) * 0x40C0 + (((ibuf) + 0x800) / 0x800) * 0x800 + 0x24 + 0x40)
#include "object.h"

s32 func_005561F0(s32 unused);
s32 func_00556270(s32 unused);
s32 func_00560840(s32 unused);
s32 func_00580810(s32 unused);
s32 func_00580F80(s32 unused);

s32 func_005561F0(s32 unused) {
    func_00556880();
    return 0;
}

s32 func_00556270(s32 unused) {
    func_005573E0();
    return 0;
}

s32 func_00560840(s32 unused) {
    func_00560860();
    return 0;
}

s32 func_00580810(s32 unused) {
    Layout_Image();
    return 0;
}

s32 func_00580F80(s32 unused) {
    Layout_InputEnd();
    return 0;
}
