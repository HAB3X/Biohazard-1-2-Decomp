/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/pad_port.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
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
extern u8 gPadStickDirBits[];

extern PadRaw gPadRaw[];
extern PadData gPadDataCur[];
extern PadData gPadData[];
extern PadButton gPadButtonMaps[][16];
extern PadLimits gPadLimits[];
extern u8 gPadPressIndex[16];

s32 Pad_ConvertData(s32 port);

void Pad_StickPolar(PadStick *stick, s16 deadZone);

u8 Pad_StickDirBits(PadStick *stick);

s32 Pad_StartLibs(void);

void Pad_OpenSocket(s32 port, s32 slot, PadPort *padPort);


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

extern PadData gPadDataNone;
extern PadButton gPadMapAnalog[16];
extern PadButton gPadMapDigital[16];

void Pad_ReadPort(s32 port);

s32 Pad_SetVibration(s32 port, s32 level, s32 frames);

extern PadButton gPadMapAnalog[16];
extern PadButton gPadMapDigital[16];
extern u8 gPadPressIndex[16];
extern PadLimits gPadDefaultLimits;
extern u8 gPadDpadFix[16];
extern u8 gPadStickDirBits[16];
