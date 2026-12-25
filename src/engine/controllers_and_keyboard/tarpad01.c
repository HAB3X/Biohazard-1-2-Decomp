/* BOTH GAMES | engine > controllers and keyboard > tarpad01.c */
/* The pad layer's shutdown (clears the pad work and ends the Sony pad libraries), the dead-zone setting of a
   pad, and clearing the pad work.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/tarpad01.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/g_alias.h"
#include "capcom/types_4.h"
#include "engine_controllers_and_keyboard_decls.h"

void PADDeviceDestroy(void);


/* tarPADDestroy: shuts the controllers down: wipes the record of each controller (ps2PADWorkClear) and closes the
   link to them that Sony's ready-made controller code keeps (PADDeviceDestroy). By what it does, it belongs to
   shutting the game down.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00194DF0
void tarPADDestroy(void) {
    ps2PADWorkClear();
    PADDeviceDestroy();
}

/* flPADConfigSetACRtoXX: sets a controller's "dead zones": how far a stick must be pushed before the game counts it
   as moved, so a worn stick that does not rest exactly at the centre does nothing. In: i, which controller; a, b and
   c, the three values (b is for the right stick, c for the left; a is kept and handed back with them, but the
   stick reading decompiled so far does not use it).
   Name: from Auto Modellista's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00194E30
void flPADConfigSetACRtoXX(s32 i, s16 a, s16 b, s16 c) {
    gPadDeadZones[i].x = a;
    gPadDeadZones[i].y = b;
    gPadDeadZones[i].z = c;
}

/* ps2PADWorkClear: wipes the record of each controller: its state, what was read this frame and last frame, and the
   "nothing pressed" pattern (a copy of how a controller reads with no button down, which a controller that is not
   connected or not ready is given, so the game sees no presses from it) (PAD: controller). Runs when the controllers
   start (tarPADInit) and stop (tarPADDestroy).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00194FA0
void ps2PADWorkClear(void) {
    flpad_ram_clear(gPadStates, sizeof(gPadStates));
    flpad_ram_clear(gPadRawData, sizeof(gPadRawData));
    flpad_ram_clear(ps2pad_backup, sizeof(ps2pad_backup));
    flpad_ram_clear(&ps2pad_clear, sizeof(ps2pad_clear));
}
