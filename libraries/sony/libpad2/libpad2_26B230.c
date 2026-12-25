// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B230.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B230.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libpad2_port.h"
extern int pad2_started;
extern int scePad2DeleteSocket(int i);

/* Shuts the controller library down, closing every controller connection still open. Out: 1 when done, or the error
   from a connection that would not close.
   Called by Pad_EndLibs.
   Name: from Sony's library names (Syphon Filter's decomp).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B230.c scePad2End
int scePad2End(void) {
    int i;
    /* Mark the library stopped, then close each open connection. */
    pad2_started = 0;
    for (i = 0; i < 16; i++) {
        if (pad2_info[i].open) {
            int r = scePad2DeleteSocket(i);
            if (r < 0) return r;
        }
    }
    return 1;
}
