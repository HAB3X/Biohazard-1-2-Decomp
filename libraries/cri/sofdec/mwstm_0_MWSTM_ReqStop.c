// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_ReqStop.c */
/* CRI file systems: the debug output level of the disc and the host file system.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/dvci.h"
#include "cri/htci.h"

/* Sets how much the disc device and the developer's-computer device print for developers.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_ReqStop (the same bytes as this function, under the donor's name)
void set_htci_and_dvci_debug_level(int level) {
    htCiSetOutputDebugLevel(level);
    dvCiSetOutputDebugLevel(level);
}
