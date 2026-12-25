// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_ReqStop.c */
/* CRI file systems: the debug output level of the disc and the host file system.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/dvci.h"
#include "cri/htci.h"

/* Sets how much CRI's two file devices print on a developer's debug screen (never seen by a player): the
   developer's-computer device (htCi, "host": files read from a PC over a cable) and the disc device (dvCi, "DVD").
   set_up_file_systems calls it once at start-up, with level 2. Digimon World 4's decomp has the same bytes under the
   name MWSTM_ReqStop, but this game's MWSTM_ReqStop is a different function (in mwstm_1.c); this one's two calls show
   what it does.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_ReqStop (the same bytes as this function, under the donor's name)
void set_htci_and_dvci_debug_level(int level) {
    htCiSetOutputDebugLevel(level);
    dvCiSetOutputDebugLevel(level);
}
