// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE
/* From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4): its CRI C, recompiled for the PS2: src/lib/mwsfdrna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define MWSFRNA_GetOutPan func_0015FB48
#define SFD_GetOutPan SFD_GetPlyInf

#include "re4cri/cri_xpt.h"

typedef struct {
	Uint8 pad[0x40];
	void *sfd;
} MWPLY_OBJ;

extern Sint32 SFD_GetOutPan(void *sfd, Sint32 ch);
extern void SFD_SetOutPan(void *sfd, Sint32 ch, Sint32 pan);
extern Sint32 SFD_GetOutVol(void *sfd);
extern void SFD_SetOutVol(void *sfd, Sint32 vol);


// Pan of channel `ch` of the movie audio.
// src: RE4CRI src/lib/mwsfdrna.c MWSFRNA_GetOutPan
Sint32 MWSFRNA_GetOutPan(MWPLY_OBJ *mwply, Sint32 ch) {
	return SFD_GetOutPan(mwply->sfd, ch);
}

void MWSFRNA_SetOutPan(MWPLY_OBJ *mwply, Sint32 ch, Sint32 pan);

Sint32 MWSFRNA_GetOutVol(MWPLY_OBJ *mwply);

void MWSFRNA_SetOutVol(MWPLY_OBJ *mwply, Sint32 vol);
