#include "mh2/qnet.h"

/* File 2's QNet.state byte; the header struct sits 0x11 bytes before it. */
extern u8 D_00720BE4[];

s32 QuestNet_IsRunning(void) {
    return D_00720BE4[0] == QNET_STATE_RUN;
}
