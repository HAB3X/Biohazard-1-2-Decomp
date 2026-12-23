/* BOTH GAMES | engine > controllers and keyboard > flpad01.c */
/* Capcom's fl pad layer: starting the pads with the default analog setting (flPADInitialize), clearing the
   game's per-pad input records, setting a pad's configuration, and the shutdown (flPADDestroy).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/flpad01.c. */
#include "capcom/g_alias.h"
#include "capcom/types_4.h"
#include "engine_controllers_and_keyboard_decls.h"

/* flPADInitialize: Capcom's low-level library, controller initialize.
   Starts the pads and gives the game an empty input record per pad, with the default dead zones.
   Both games. */
// src: MH1 0x0018E570
s32 flPADInitialize(void) {
    s32 ok = tarPADInit();

    flPADWorkClear();
    gPadInputPorts = flpad_root;
    D_0023BABC = flpad_root;
    flPADConfigSet(gDefaultPadConfig, 0);
    return ok;
}

/* flPADDestroy: Capcom's low-level library, controller destroy.
   Shuts the pad system down.
   Both games. */
// src: MH1 0x0018E5E0
void flPADDestroy(void) {
    tarPADDestroy();
}

/* flPADWorkClear: Capcom's low-level library, controller work clear.
   Clears the game's per-pad input records (flpad_root).
   Both games. */
// src: MH1 0x0018E5F0
void flPADWorkClear(void) {
    flpad_ram_clear(flpad_root, sizeof(flpad_root));
}

/* Stores the configuration of pad i and applies its three dead-zone values.
   Both games. */
// src: MH1 0x0018E630
void flPADConfigSet(PadCfg *cfg, s32 i) {
    gPadConfigs[i] = *cfg;
    flPADConfigSetACRtoXX(i, gPadConfigs[i].a, gPadConfigs[i].b, gPadConfigs[i].c);
}
