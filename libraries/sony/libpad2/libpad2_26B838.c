// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B838.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B838.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libpad2_port.h"
extern int sceDbcGetDepNumber(int port);

/* Finds out which kind of controller is on a connection and remembers it, so the library knows how to read it. In:
   `port`, the connection. Out: the kind's number, or a negative number on failure.
   Runs the first time the game reads a controller after it is plugged in or opened (scePad2Read, scePad2GetState and
   scePad2GetButtonProfile call it).
   Name: from Sony's library names (Syphon Filter's decomp).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B838.c scePad2LinkDriver
int scePad2LinkDriver(int port) {
    int n = sceDbcGetDepNumber(port);
    if (n < 0) return n;
    pad2_info[port].kind = n;
    pad2_info[port].linked = 1;
    return n;
}
