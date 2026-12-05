// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -DXPT_TGT_EE
/* From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4): its CRI C, recompiled for the PS2: src/lib/sfd_mem.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "re4cri/cri_xpt.h"

// Nothing to do.
// src: RE4CRI src/lib/sfd_mem.c SFMEM_Pause
Sint32 SFMEM_Pause(void)  {
	return 0;
}

// Nothing to do.
// src: RE4CRI src/lib/sfd_mem.c SFMEM_Stop
Sint32 SFMEM_Stop(void)  {
	return 0;
}
