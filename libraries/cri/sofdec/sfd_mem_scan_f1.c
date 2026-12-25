// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfd_mem_scan_f1.c */
/* From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4): its CRI C, recompiled for the PS2: src/lib/sfd_mem.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/cri_xpt.h"

/* The memory-input stage's "jump" step (to another place in the movie). The stage cannot jump, so nothing happens. Out:
   always 0. The decoder calls it through the stage's table of steps.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: RE4CRI src/lib/sfd_mem.c SFMEM_Seek
Sint32 SFMEM_Seek(void)  {
	return 0;
}
