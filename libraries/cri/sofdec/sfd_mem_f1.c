// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfd_mem_f1.c */
/* CRI Sofdec input from memory (SFMEM): its pause and stop steps. From Resident Evil 4's GameCube decomp
   (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4): its CRI C, recompiled for the PS2:
   src/lib/sfd_mem.c.
   The words these comments use are explained in libraries/README.md. */

#include "cri/cri_xpt.h"

/* The memory-input stage's "pause" step. The stage has nothing to pause. Out: always 0. Nothing calls this step of this
   stage: the library sends Standby, Start, Stop and Pause only to stage 7, the sound output.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: RE4CRI src/lib/sfd_mem.c SFMEM_Pause
Sint32 SFMEM_Pause(void)  {
	return 0;
}

/* The memory-input stage's "stop" step. The stage has nothing to stop. Out: always 0. Nothing calls this step of this
   stage: the library sends Standby, Start, Stop and Pause only to stage 7, the sound output.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: RE4CRI src/lib/sfd_mem.c SFMEM_Stop
Sint32 SFMEM_Stop(void)  {
	return 0;
}
