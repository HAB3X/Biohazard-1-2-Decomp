// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define SFD_SetAudioCh SFD_SetVideoCh
#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"

void * MWSFD_GetAdxtHn__as_MWSFRNA_GetOutVol(MwsfdPly *ply) __asm__("MWSFRNA_GetOutVol");

void *MWSFD_GetAdxtHn__as_MWSFRNA_GetOutVol(MwsfdPly *ply);

extern char D_00221368[];

// src: DW4 src/cri/mwplyprm.c mwPlyGetAdxtHn
void *mwPlyGetAdxtHn(MwsfdPly *ply) __asm__("mwSfdGetOutVol");

void *mwPlyGetAdxtHn(MwsfdPly *ply)  {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_00221368 /* "E1122639: mwPlyGetAdxtHn: handle is invalid." */);
        return 0;
    }
    return MWSFD_GetAdxtHn__as_MWSFRNA_GetOutVol(ply);
}

extern char D_002210D8[];

extern char D_00221108[];

// src: DW4 src/cri/mwplyprm.c mwPlySetAudioCh
void mwPlySetAudioCh(MwsfdPly *ply, int ch) __asm__("mwPlySetVideoCh");

void mwPlySetAudioCh(MwsfdPly *ply, int ch)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002210D8 /* "E1122616 mwPlySetAudioCh: handle is invalid." */);
        return;
    }
    if (SFD_SetAudioCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error(D_00221108 /* "E10911A mwPlySetAudioCh: Invalid ch no." */);
        return; /* matching construct: manual — the explicit return makes this call a tail jump */
    }
}

void mwPlySetVideoCh(MwsfdPly *ply, int ch);

int MWSFD_IsEnableHndl(MwsfdPly *ply);

void *MWSFD_GetAdxtHn__as_MWSFRNA_GetOutVol(MwsfdPly *ply);

int mwSfdGetOutVol(MwsfdPly *ply);
