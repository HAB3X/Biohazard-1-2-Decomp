/* BOTH GAMES | engine > starting up > main.c */
/* Where the game begins: main, the function the console runs first once the program is in memory.
   Games: Both games.
   Versions: Japanese. */
#include "sce.h"
#include "online_connection_decls.h"
#include "shared_decls.h"
#include "engine_starting_up_decls.h"
#include "capcom/net_tcp.h"
#include "game_sound_decls.h"

/* Used by the US and PAL code below only. */
extern char gBootArguments[3][0x40];   /* the program's first three arguments */

/* main: the whole game, from switch-on to switch-off.

   What the player sees: everything. It sets the console up once, then draws one frame (one picture, 30 a second)
   after another for as long as the console is on.
   When the game runs it: once. The console's start-up code calls it and it never comes back.
   In: argc and argv, the words the console started the program with; the first is the program's own place on the
   disc. Out: nothing, because it never ends.
   Name: from Monster Hunter 1's symbols (mh1-xbox); every C program's first function has this name.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0022FDD0
s32 main(s32 argc, char **argv) {
#ifdef VERSION_F2_PAL
    s32 i;

    if (argc > 0) {
        for (i = 0; i < argc; i++) {
            if (i >= 3) {
                break;
            }
            strcpy(gBootArguments[i], argv[i]);
        }
    }
#else
    /* Keep the program's place on the disc in cng_netAQ (Capcom's own name for this text). No code worked out so far
       reads it back. */
    if (argc > 0) {
        strcpy(cng_netAQ, argv[0]);
    }
#endif
#ifndef VERSION_F2_PAL   /* its first frame step does this */
    /* Switch the picture on and show the first image. */
    init_boot_graphics_and_image();
#endif
    while (1) {
        /* One frame of the game: read the controllers, run everything, draw. */
        run_system_frame_step();
#ifndef VERSION_F1_PAL   /* PAL File 1 has no online game */
        /* Offline there is nothing more to do this frame. */
        if (!CpInetTcpConnected()) {
            continue;
        }
        /* Online: every 32nd frame (about once a second at 30 a second: whenever the frame count divides by 32), ask
           whether the network cable or the modem line has dropped. The answer is kept by CpInetInterfaceProblem for
           the online screens to show. The first value is the kind of network device in use. The second is 1 when the
           console got its address from the network by itself (mode 1), which needs a check of its own. */
        if (gFrameCounter & 0x1F) {
            continue;
        }
        CpInetInterfaceProblem(*CurDevice, MyEtherInitMode == 1);
#endif
    }
}
