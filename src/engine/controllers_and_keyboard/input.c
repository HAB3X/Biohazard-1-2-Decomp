// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | engine > controllers and keyboard > input.c */
/* Starting the controllers. The PlayStation 2 has two controller ports; a multitap (an adaptor for more controllers)
   gives a port several slots. The controller library (Sony's libpad2) reads one controller through a socket, its handle
   for that port and slot.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "libpad2.h"
#include "pad.h"
#include "engine_controllers_and_keyboard_decls.h"

/* Starts Sony's two controller libraries (sceDbcInit, then scePad2Init). Answers 1, or 0 when either fails. Runs when
   the controllers start (tarPADInit).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00195700
s32 PADDeviceInit(void) {
    if (sceDbcInit() != 1) {
        return 0;
    }
    return scePad2Init(0) == 1;
}

/* Opens a socket (Sony's name for an open line to one controller, which the game then reads it through) for the
   controller in one port (the socket on the console) and slot (0 unless a multitap adds more), keeps it in the port's
   record, and notes the record as opening (state 1). Runs when the controllers start (tarPADInit).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00195750
void PADPortOpen(s32 port, s32 slot, PadPort *pp) {
    scePad2SocketParam param;
    u8 socket;

    param.number = 0;
    param.port = port;
    param.slot = slot;
    param.flag = 2; /* Sony's socket-mode setting; the game always asks for 2 */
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
/* Answers a copy of the controller data it is given (a helper for tarPADInit).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline PadData pad_copy(PadData data) {
    return data;
}
/* Answers a copy of the dead-zone values it is given (a helper for tarPADInit). The dead zone is how far a stick must
   move before the game counts it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline PadVec vec_copy(PadVec value) {
    return value;
}

/* Starts the controllers when the game starts (flPADInitialize): Sony's controller libraries, every controller's data
   set to "nothing pressed", and the sockets (open lines to each controller). Which sockets open depends on a set-up
   number, gPadOpenMode. At -1 only the first slot of port 0 (the first controller socket) opens. At 0 every slot of
   port 0 opens, or the first slot of port 1 when port 0 has none. At any other number the first slot of port 0 opens,
   then every slot of the port that number names. Then each stick gets its dead zone (the push near the middle that
   counts as none) from a built-in list (D_00239F10). Answers 1, or 0 when the libraries fail to start.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 tarPADInit(void) {
    s32 i;
    PadPort *first;
    PadPort *slot0;
    PadInfo *info;

    if (PADDeviceInit() == 0) {
        return 0;
    }
    ps2PADWorkClear();
    /* The neutral state: no status, no buttons pressed. The controller sends each button as one on-off digit, 0 while
       the button is down, so all ones (0xFFFF) is nothing pressed. */
    ps2pad_clear.status = 0xFF;
    ps2pad_clear.buttons = 0xFFFF;
    ps2pad_backup[0] = pad_copy(ps2pad_clear);
    first = ps2slot;
    first->state = 0;
    first->tries = 0;
    first->port = 0;
    first->slot = 0;
    first->vibrate = 0;
    first->buffer = D_00292B80; /* the work memory Sony's library reads this controller into */
    /* Open the sockets by gPadOpenMode. */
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
    /* The sticks' dead zones, and the first controller's port and slot. */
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

/* Answers 1 when controller n is plugged in, else 0 (no status, or a type of 0 or 0x8000, which is none). Runs when the
   game gives the players their controllers (Players_AssignPads).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 is_pad_connected(s32 n) {
    if (gPadInputPorts[n].status == 0) {
        return 0;
    }
    if (gPadInputPorts[n].type == 0 || gPadInputPorts[n].type == 0x8000) {
        return 0;
    }
    return 1;
}
