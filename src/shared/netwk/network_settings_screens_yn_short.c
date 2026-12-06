/* NETWK.BIN: the network settings screens' device selection. */
#include "common.h"
#include "mh1/types.h"

extern s32 CurDevice;
int DeviceSelectInitialize();
int DeviceRollbackDriver();
int DeviceUpdateStatus();
extern s32 D_0023C22C;
extern s32 D_0023C230;
int set_active_font_control_word_a0_candidate();
int func_001B5F30();

void sequence_native_network_interface_shutdown_helpers(void) {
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

int strcmp();

/* The state of the device with this name and vendor: 0 not present, 1 ready, 2 present but not ready. */
s32 func_005C8280(char *name, char *vendor) {
    s32 i;
    DEVW *d;

    for (i = 0; i < 35; i++) {
        d = &((DEVW *)DeviceWork)[i];
        if (d->state != -1 && strcmp(d->name, name) == 0 && strcmp(d->vendor, vendor) == 0) {
            if (d->state == 1) {
                return 1;
            }
            return 2;
        }
    }
    return 0;
}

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
    set_active_font_control_word_a0_candidate(1);
    return 0;
}
