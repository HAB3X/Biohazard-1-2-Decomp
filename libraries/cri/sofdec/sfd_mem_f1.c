// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfd_mem_f1.c */
/* From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4): its CRI C, recompiled for the PS2: src/lib/sfd_mem.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/cri_xpt.h"

/* The memory-input stage's "pause" step. The stage has nothing to pause. Out: always 0. The decoder calls it through
   the stage's table of steps when a movie is paused or carries on.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: RE4CRI src/lib/sfd_mem.c SFMEM_Pause
Sint32 SFMEM_Pause(void)  {
	return 0;
}

/* The memory-input stage's "stop" step. The stage has nothing to stop. Out: always 0. The decoder calls it through the
   stage's table of steps when a movie stops.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: RE4CRI src/lib/sfd_mem.c SFMEM_Stop
Sint32 SFMEM_Stop(void)  {
	return 0;
}
