// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -DXPT_TGT_EE
/* From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4): its CRI C, recompiled for the PS2: src/lib/sfd_mem.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "re4cri/cri_xpt.h"

// No seek support (0).
// src: RE4CRI src/lib/sfd_mem.c SFMEM_Seek
Sint32 SFMEM_Seek(void)  {
	return 0;
}
