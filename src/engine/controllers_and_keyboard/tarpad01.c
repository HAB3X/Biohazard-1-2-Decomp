/* BOTH GAMES | engine > controllers and keyboard > tarpad01.c */
/* The pad layer's shutdown (clears the pad work and ends the Sony pad libraries), the dead-zone setting of a
   pad, and clearing the pad work.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/tarpad01.c. */
#include "capcom/g_alias.h"
#include "capcom/types_4.h"
#include "engine_controllers_and_keyboard_decls.h"

void PADDeviceDestroy(void);


/* Clears the pad work and shuts the pad device down.
   Both games. */
// src: MH1 0x00194DF0
void tarPADDestroy(void) {
    ps2PADWorkClear();
    PADDeviceDestroy();
}

/* Stores the three dead-zone values of pad i (x, then y for the right stick and z for the left).
   Both games. */
// src: MH1 0x00194E30
void flPADConfigSetACRtoXX(s32 i, s16 a, s16 b, s16 c) {
    gPadDeadZones[i].x = a;
    gPadDeadZones[i].y = b;
    gPadDeadZones[i].z = c;
}

/* ps2PADWorkClear: PS2 controller work clear.
   Clears the pad work areas.
   Both games. */
// src: MH1 0x00194FA0
void ps2PADWorkClear(void) {
    flpad_ram_clear(gPadStates, sizeof(gPadStates));
    flpad_ram_clear(gPadRawData, sizeof(gPadRawData));
    flpad_ram_clear(ps2pad_backup, sizeof(ps2pad_backup));
    flpad_ram_clear(&ps2pad_clear, sizeof(ps2pad_clear));
}
