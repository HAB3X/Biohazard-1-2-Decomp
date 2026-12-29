// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfd_mem_scan_f1.c */
/* CRI Sofdec input from memory (SFMEM): its jump step. From Resident Evil 4's GameCube decomp (adonis-singh/re4, used
   at the owner's word, PERMISSIONS.md round 4): its CRI C, recompiled for the PS2: src/lib/sfd_mem.c.
   The words these comments use are explained in libraries/README.md. */

#include "cri/cri_xpt.h"

/* The memory-input stage's "jump" step (to another place in the movie). The stage cannot jump, so nothing happens. Out:
   always 0. The decoder calls it through the stage's table of steps.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: RE4CRI src/lib/sfd_mem.c SFMEM_Seek
Sint32 SFMEM_Seek(void)  {
	return 0;
}
