/* BOTH GAMES | engine > controllers and keyboard > flpad01.c */
/* The controllers ("pads"), as seen by Capcom's low-level library: Capcom's own base code, shared by its games,
   whose function names start with fl. This file switches the controllers on when the game starts
   (flPADInitialize), wipes the game's record of each controller, sets a controller's stick settings, and switches
   the controllers off (flPADDestroy).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/flpad01.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/g_alias.h"
#include "capcom/types_4.h"
#include "engine_controllers_and_keyboard_decls.h"

/* flPADInitialize: Capcom's low-level library, controller initialize.
   Switches the controllers on when the game starts, so the game can read the buttons. Out: 1 when the
   controllers started, 0 when they could not (the answer of tarPADInit, which does the work below this file).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018E570
s32 flPADInitialize(void) {
    /* Open the controller sockets and set every controller to "nothing pressed". */
    s32 ok = tarPADInit();

    /* Wipe the game's record of each controller (flpad_root), and point both of the game's ways of reaching that
       record at it. */
    flPADWorkClear();
    gPadInputPorts = flpad_root;
    gPadInputs = flpad_root;
    /* Give the first controller the standard stick settings. */
    flPADConfigSet(gDefaultPadConfig, 0);
    return ok;
}

/* flPADDestroy: Capcom's low-level library, controller destroy. Switches the controllers off: wipes the controllers'
   records and closes the link to them (tarPADDestroy). Runs just before the console restarts, when the player says yes
   to leaving the game (yn_scecom_reboot).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018E5E0
void flPADDestroy(void) {
    tarPADDestroy();
}

/* flPADWorkClear: wipes the game's record of each controller (flpad_root: the buttons held and pressed, the sticks and
   the controller's kind), so no old button press is left over (fl: Capcom's low-level library; PAD: controller). Runs
   once when the controllers start (flPADInitialize).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018E5F0
void flPADWorkClear(void) {
    flpad_ram_clear(flpad_root, sizeof(flpad_root));
}

/* flPADConfigSet: keeps a controller's settings and applies its three stick dead zones (how far a stick must move
   before it counts). The game runs it when the controllers start (flPADInitialize). In: cfg, the settings; i,
   which controller.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0018E630
void flPADConfigSet(PadCfg *cfg, s32 i) {
    /* Keep a copy of the settings, then hand the three dead zones on. */
    gPadConfigs[i] = *cfg;
    flPADConfigSetACRtoXX(i, gPadConfigs[i].a, gPadConfigs[i].b, gPadConfigs[i].c);
}
