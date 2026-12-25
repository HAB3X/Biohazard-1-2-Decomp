// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B1F0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B1F0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/types_7.h"
#define F_(b, o, T) (*(T*)((char*)(b) + (o)))
#pragma mpwc_relax on

extern unsigned int pad2_started[4];

#include "sdk/libpad2_port.h"

/* Starts the controller library. The game calls it once at start-up, before it opens any controller. In: `mode` is not
   used. Out: 1.
   Name: from Sony's library names (Syphon Filter's decomp).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B1F0.c scePad2Init
int scePad2Init(int mode)  {
    char *var_a0;

    /* Mark the library started (pad2_started = 1), and clear its records of all 16 possible controller
       connections. */
    (*(int*)pad2_started) = 1;
    var_a0 = (char *)pad2_info;
    do {
        ((Pad2Port *)var_a0)->open = 0;
        ((Pad2Port *)var_a0)->linked = 0;
        ((Pad2Port *)var_a0)->lastCount = 0;
        ((Pad2Port *)var_a0)->kind = 0;
        var_a0 += sizeof(Pad2Port);
    } while ((int) var_a0 < (int) ((char *)pad2_info + sizeof(pad2_info)));
    return 1;
}
