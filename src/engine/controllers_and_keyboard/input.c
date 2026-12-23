// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | engine > controllers and keyboard > input.c */
/* Controllers. */
#include "common.h"
#include "libpad2.h"
#include "pad.h"
#include "engine_controllers_and_keyboard_decls.h"

/* PADDeviceInit: controller device set up.
   Starts the controller libraries; returns 0 when either fails.
   Both games. */
// src: MH1 0x00195700
s32 PADDeviceInit(void) {
    if (sceDbcInit() != 1) {
        return 0;
    }
    return scePad2Init(0) == 1;
}

/* PADPortOpen: controller port open.
   Opens a pad socket on the given port and slot.
   Both games. */
// src: MH1 0x00195750
void PADPortOpen(s32 port, s32 slot, PadPort *pp) {
    scePad2SocketParam param;
    u8 socket;

    param.number = 0;
    param.port = port;
    param.slot = slot;
    param.flag = 2;
    socket = scePad2CreateSocket(&param, pp->buffer);
    pp->socket = socket;
    if (socket >= 0) {
        pp->state = 1;
        pp->tries = 0;
        pp->port = port;
        pp->slot = slot;
    }
}

/* match: the neutral state and the dead-zone value are passed by value, which gives the original's stack
   copies; propagation is off so the slot pointers stay in registers. */
#pragma push
#pragma opt_propagation off
/* pad_copy: controller copy.
   Returns a copy of the pad data.
   Both games. */
static inline PadData pad_copy(PadData data) {
    return data;
}
/* Returns a copy of the dead-zone values.
   Both games. */
static inline PadVec vec_copy(PadVec value) {
    return value;
}

/* Starts the pad system and sets every pad's data to the neutral state; returns 0 on failure. Opens the pad sockets
   by gPadOpenMode: -1 port 0 slot 0 only; 0 every slot of port 0 (port 1 when there are none); otherwise port 0 slot 0,
   then the slots of port gPadOpenMode.
   Both games. */
s32 tarPADInit(void) {
    s32 i;
    PadPort *first;
    PadPort *slot0;
    PadInfo *info;

    if (PADDeviceInit() == 0) {
        return 0;
    }
    ps2PADWorkClear();
    ps2pad_clear.status = 0xFF;
    ps2pad_clear.buttons = 0xFFFF;
    ps2pad_backup[0] = pad_copy(ps2pad_clear);
    first = ps2slot;
    first->state = 0;
    first->tries = 0;
    first->port = 0;
    first->slot = 0;
    first->vibrate = 0;
    first->buffer = D_00292B80;
    if (gPadOpenMode == -1) {
        PADPortOpen(0, 0, &ps2slot[0]);
    } else if (gPadOpenMode == 0) {
        for (i = 0; i < gPadSlotsPerPort; i++) {
            PADPortOpen(gPadOpenMode, i, &ps2slot[i]);
        }
        if (i <= 0) {
            PADPortOpen(1, 0, &ps2slot[i]);
        }
    } else {
        PADPortOpen(0, 0, &ps2slot[0]);
        for (i = 0; i < gPadSlotsPerPort; i++) {
            PADPortOpen(gPadOpenMode, i, &ps2slot[i + 1]);
        }
    }
    gPadDeadZones[0] = vec_copy(D_00239F10);
    info = gPadStates;
    slot0 = ps2slot;
    info->port = slot0->port;
    info->slot = slot0->slot;
    gPort0FixedAnalog = 0;
    gFixedAnalogSwitch = 0;
    return 1;
}
#pragma pop

/* is_pad_connected: is controller connected.
   Pad n is connected (type 0x8000: none).
   Both games. */
s32 is_pad_connected(s32 n) {
    if (gPadInputPorts[n].status == 0) {
        return 0;
    }
    if (gPadInputPorts[n].type == 0 || gPadInputPorts[n].type == 0x8000) {
        return 0;
    }
    return 1;
}
