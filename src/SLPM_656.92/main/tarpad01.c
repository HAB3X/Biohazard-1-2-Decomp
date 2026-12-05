/* File 2: two shutdown pairs that share the pad layer's shape: clear a module's work, then end its libraries. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/fl/tarpad01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/g_alias.h"
#include "mh1/types.h"

void PADDeviceDestroy(void);

void func_001D9040(void);

void ps2PADWorkClear(void);

void func_001BB190(void);

void ps2PADWorkClear(void);

void func_001BB190(void);

void func_001A5A60(void);

void func_001BBF40(void);

/* likely: tarPADDestroy (high; same body as File 1's tarPADDestroy) */
// src: MH1 0x00194DF0
void func_001A5A60(void) {
    ps2PADWorkClear();
    PADDeviceDestroy();
}

// src: MH1 0x00194DF0
void func_001BBF40(void) {
    func_001BB190();
    func_001D9040();
}
