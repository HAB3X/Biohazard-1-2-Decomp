/* BOTH GAMES | engine > controllers and keyboard > pad_port.c */
/* Closing the controller socket and ending Sony's libpad2 and libdbc.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/pad_port.c.
   Games: Both games.
   Versions: Japanese. */
/* The donor's names for symbols the game's lists name otherwise. */
#define gPadPort ps2slot
#define Pad_EndLibs PADDeviceDestroy

#include "capcom/common_9.h"
#include "capcom/image.h"
#include "capcom/padio.h"
#include "capcom/pad_2.h"
#include "capcom/texture.h"
#include "capcom/libm.h"
/* match: -O4 is the donor's setting for this file; not re-tried at another level in the review. */
#pragma optimization_level 4

extern PadPort gPadPort[];

/* Pad_EndLibs: stops listening to the controller. The game talks to the controller through two of Sony's code
   libraries, libpad2 (the controller itself) and libdbc (the link it runs over), and through a "socket", its open
   line to one controller port. This closes the line if one is open, then shuts both libraries down. Nothing in the
   code worked out so far calls it; by what it does, it belongs to shutting the game down.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0018B7B0
void Pad_EndLibs(void) {
    PadPort *padPort = (PadPort *)gPadPort;

    if (padPort->state != 0) {
        scePad2DeleteSocket(padPort->socket);
    }
    scePad2End();
    sceDbcEnd();
}
