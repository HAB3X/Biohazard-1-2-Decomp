/* NETWK.BIN: the network settings screens' device selection. */
#include "common.h"
#include "mh1/types.h"

extern s32 CurDevice;
int DeviceSelectInitialize();
int DeviceRollbackDriver();
int DeviceUpdateStatus();
extern s32 D_0023C22C;
extern s32 D_0023C230;
int func_001B4350();
int func_001B5F30();

void func_005C8190(void) {
    if (CurDevice != 0) {
        DeviceRollbackDriver();
    }
    DeviceSelectInitialize();
    DeviceUpdateStatus();
}

extern u8 DeviceWork[];
int DeviceLoadDriver2();
int DeviceLoadDriver();
typedef struct DEVW {
    s32 state;
    u8 _pad04[0x10];
    char *name;
    char *vendor;
} DEVW;

// src: MH1 0x00A07600 (the code of yn_hard_select_set)
s32 func_005C8350(s32 n) {
    s32 cur;
    DEVW *d;

    d = &((DEVW *)DeviceWork)[n];
    cur = CurDevice;
    if (cur != 0) {
        return -(cur != (s32)d);
    }
    if (d->state != 1) {
        return -2;
    }
    CurDevice = (s32)d;
    DeviceLoadDriver(cur, d);
    DeviceLoadDriver2();
    return 1;
}

s32 func_005C8890(s32 arg0) {
    D_0023C22C = arg0;
    D_0023C230 = 0;
    func_001B5F30();
    func_001B4350(1);
    return 0;
}
