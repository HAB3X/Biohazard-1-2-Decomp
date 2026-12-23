/* BOTH GAMES | engine > starting up > main.c */
/* The game's main(), called by crt0 (_start) after kernel setup. */
#include "sce.h"
#include "online_connection_decls.h"
#include "shared_decls.h"
#include "engine_starting_up_decls.h"
#include "capcom/net_tcp.h"
#include "game_sound_decls.h"

/* Sets the system up, then runs one frame step after another; while online it checks the connection every 32 frames.
   Both games. */
// src: MH1-SYM 0x0022FDD0
s32 main(s32 argc, char **argv) {
    if (argc > 0) {
        strcpy(cng_netAQ, argv[0]);
    }
    init_boot_graphics_and_image();
    while (1) {
        run_system_frame_step();
        if (!CpInetTcpConnected()) {
            continue;
        }
        if (gFrameCounter & 0x1F) {
            continue;
        }
        CpInetInterfaceProblem(*CurDevice, MyEtherInitMode == 1);
    }
}
