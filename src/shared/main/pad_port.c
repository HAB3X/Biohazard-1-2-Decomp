/* Closing the controller socket and ending Sony's libpad2 and libdbc.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/pad_port.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define gPadPort ps2slot
#define Pad_EndLibs PADDeviceDestroy

#include "mh2/common.h"
#include "mh2/image.h"
#include "mh2/padio.h"
#include "mh2/pad.h"
#include "mh2/texture.h"
#include "mh2/libm.h"
#pragma optimization_level 4

extern PadPort gPadPort[];

/* Closes the socket, then libpad2 and libdbc. */
// src: MH2 0x0018B7B0
void Pad_EndLibs(void) {
    PadPort *padPort = (PadPort *)gPadPort;

    if (padPort->state != 0) {
        scePad2DeleteSocket(padPort->socket);
    }
    scePad2End();
    sceDbcEnd();
}
