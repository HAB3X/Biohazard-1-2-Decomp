/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/options.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "cri.h"
#include "sce.h"
#include "options.h"
#include "game.h"
#include "object.h"
void func_001B3800(void);
void func_001B3810(void);
void func_00566D90(void);
void func_005B3A50(void);
#define ADX_WORK(nch, ibuf) ((nch) * 0x40C0 + (((ibuf) + 0x800) / 0x800) * 0x800 + 0x24 + 0x40)
#include "object.h"

void func_005477A0(s32 sound);
void func_00547C30(s32 sound);
void func_00548710(s32 sound);
void func_00563A30(s32 sound);
void func_005BD9B0(s32 sound);
s32 func_0066FC30(s32 unused);
s32 func_00674190(s32 unused);
s32 func_00674360(s32 unused);
s32 func_00674380(s32 unused);

void func_005477A0(s32 sound) {
    func_00621540(sound);
    func_00620530(sound);
}

void func_00547C30(s32 sound) {
    func_00621540(sound);
    func_00620530(sound);
}

void func_00548710(s32 sound) {
    func_00621540(sound);
    func_00620530(sound);
}

void func_00563A30(s32 sound) {
    func_00621540(sound);
    func_00620530(sound);
}

void func_005BD9B0(s32 sound) {
    func_00621540(sound);
    func_00620530(sound);
}

s32 func_0066FC30(s32 unused) {
    func_005B3A50();
    return 0;
}

s32 func_00674190(s32 unused) {
    func_00566D90();
    return 0;
}

s32 func_00674360(s32 unused) {
    func_001B3800();
    return 0;
}

s32 func_00674380(s32 unused) {
    func_001B3810();
    return 0;
}
