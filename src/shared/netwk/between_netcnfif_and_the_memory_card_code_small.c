/* NETWK.BIN: short functions between the netcnfif library and the memory card code. */
#include "common.h"
#include "mh1/types.h"

int func_005D0110();

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void sceNetcnfifCheck(void) {
    sce_sync(1);
}

void func_005CFFB0();
void func_005D00D0();
void func_005D00E0();
void modeB_state0_enter();
void modeB_state2_timeout_tick();
void modeB_state3_exit_tick();
/* Runs the step byte 0xe of o selects. */
void modeB_scene_state_dispatch(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        modeB_state0_enter(o);
        break;
    case 1:
        func_005CFFB0(o);
        break;
    case 2:
        modeB_state2_timeout_tick(o);
        break;
    case 3:
        modeB_state3_exit_tick(o);
        break;
    case 4:
        func_005D00D0(o);
        break;
    case 5:
        func_005D00E0(o);
        break;
    }
}

void func_005D00D0(void) {
    func_005D0110();
}

void func_005D00E0(void) {
    func_005D0110();
}
