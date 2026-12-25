// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B3A0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B3A0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libpad2_port.h"
extern int sceDbcDeleteSocket(int port);

/* Closes a controller connection. In: `port`, the connection's number. Out: 1 when closed, or the error from the
   controller-port library (libdbc).
   Called by Pad_EndLibs, scePad2End.
   Name: from Sony's library names (Syphon Filter's decomp).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B3A0.c scePad2DeleteSocket
int scePad2DeleteSocket(int port) {
    int r = sceDbcDeleteSocket(port);
    /* Closed: clear the library's record of it. */
    if (r >= 0) {
        int off = port * sizeof(Pad2Port);
        ((Pad2Port*)(off + (int)pad2_info))->open = 0;
        pad2_info[port].linked = 0;
        pad2_info[port].kind = 0;
        return 1;
    }
    return r;
}
