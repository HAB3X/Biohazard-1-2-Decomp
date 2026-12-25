// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfdlib_2_f2.c */
/* CRI Sofdec library: ending its parts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/sfd_ob.h" /* Outbreak's layout */

/* Shuts the decoder's header part down (SFHDS_Finish). SFD_Finish calls it when the movie library shuts down.
   Name: from Digimon World 4's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdlib.c sfd_FinishModules
void sfd_FinishModules(void) {
    SFHDS_Finish();
}
