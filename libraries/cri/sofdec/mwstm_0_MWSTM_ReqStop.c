// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_ReqStop.c */
/* CRI file systems: the debug output level of the disc and the host file system.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   Games: Both games. Versions: Japanese. */
#include "cri/dvci.h"
#include "cri/htci.h"

/* Sets how much the disc and the host file system print; the same code as DW4's MWSTM_ReqStop with two other calls.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_ReqStop
void set_htci_and_dvci_debug_level(int level) {
    htCiSetOutputDebugLevel(level);
    dvCiSetOutputDebugLevel(level);
}
