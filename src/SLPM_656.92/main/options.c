/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/options.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "cri.h"
#include "sce.h"
#include "options.h"
#include "game.h"
#include "object.h"
void func_001330E8(void);
#define ADX_WORK(nch, ibuf) ((nch) * 0x40C0 + (((ibuf) + 0x800) / 0x800) * 0x800 + 0x24 + 0x40)
void func_007D3980(u8 player, s32 a, s32 b);
void func_007D3B40(u8 player, s32 a, s32 b);
void func_007D3170(u8 player, s32 a, s32 b);
void func_007D3430(u8 player, s32 a, s32 b);
#include "object.h"

s32 func_001AF500(void);
s32 func_001ADDB0(s32 unused);
void func_001AF800(u8 player);
void func_001AF900(u8 player);

s32 func_001ADDB0(s32 unused) {
    func_001330E8();
    return 0;
}

/* A player is in the room now. */
void func_001AF800(u8 player) {
    switch (func_001AF500()) {
    case 0:
        func_007D3980(player, 0, 0);
        break;
    case 1:
        func_007D3170(player, 0, 0);
        break;
    case 2:
    case 3:
        break;
    }
}

/* A player is in the room now. */
void func_001AF900(u8 player) {
    switch (func_001AF500()) {
    case 0:
        func_007D3B40(player, 0, 0);
        break;
    case 1:
        func_007D3430(player, 0, 0);
        break;
    case 2:
    case 3:
        break;
    }
}
