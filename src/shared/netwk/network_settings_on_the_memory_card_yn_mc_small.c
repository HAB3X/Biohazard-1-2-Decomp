/* NETWK.BIN: short functions of the network settings on the memory card. */
#include "common.h"
#include "mh1/types.h"
#include "mh1/lbnet_proto.h"

int func_001B6EC0();
int func_001B6EA0();
int func_001B6ED0();
int func_001B6EB0();

void func_005D0E60(void) {
    func_001B6EC0();
}

void func_005D0E70(void) {
    func_001B6EC0();
}

void func_005D0E80(void) {
    func_001B6EA0();
}

void func_005D0E90(void) {
    func_001B6ED0();
}

void func_005D0EA0(void) {
    func_001B6EB0();
}

void eft26_e(void) {
    func_001B6EA0();
}

void func_005D0EC0(void) {
}

int func_005D10B0(void);

// src: MH1 0x005AD7E0 (the same code as cnLBS_LogoutLobbyServer, other symbols)
int func_005D0F80(int arg0) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg0);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_005D10B0();
        return slot;
    }
    return -1;
}
