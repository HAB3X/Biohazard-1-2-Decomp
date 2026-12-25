// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > initsys_0___sce_eh_sema_id_get.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"

extern int __sce_eh_sema_id;

/* Gives the number of the lock that guards the C library's handling of program errors (the part that runs when C++
   code reports a fault). A lock lets only one job use something at a time.
   No code in either game calls it.
   Name: Sony's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/initsys.c __sce_eh_sema_id_get
int __sce_eh_sema_id_get(void)  {
    return __sce_eh_sema_id;
}
