// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_1_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#define SFD_SetAudioCh SFD_SetVideoCh
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

void * MWSFD_GetAdxtHn__as_MWSFRNA_GetOutVol(MwsfdPly *ply) __asm__("MWSFRNA_GetOutVol");

extern char D_00221368[];

/* Gives the volume of a movie's sound. Its last step calls MWSFRNA_GetOutVol: the declaration near the top that ends
   in __asm__("MWSFRNA_GetOutVol") sends the donor's call there. The sound player counts the volume in tenths of a
   decibel: 0 is full volume, below 0 is quieter. 0 with an error report for an invalid player. It sits in the
   player's table of functions (mwsfd_if), but no code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetAdxtHn (the same bytes as this function, under the donor's name)
void *mwSfdGetOutVol(MwsfdPly *ply)  {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_00221368 /* "E1122606 mwSfdGetOutVol: handle is invalid." */);
        return 0;
    }
    return MWSFD_GetAdxtHn__as_MWSFRNA_GetOutVol(ply);
}

extern char D_002210D8[];

extern char D_00221108[];

/* Chooses which of a movie's picture tracks plays (a movie file can carry several). The #define at the top turns the
   donor's SFD_SetAudioCh call into SFD_SetVideoCh, so this picks the picture track, not the sound. An invalid player
   is reported as an error, as is a track number the movie does not have. No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetAudioCh (the same bytes as this function, under the donor's name)
void mwPlySetVideoCh(MwsfdPly *ply, int ch)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002210D8 /* "E2080601 mwPlySetVideoCh: handle is invalid." */);
        return;
    }
    if (SFD_SetAudioCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error(D_00221108 /* "E2080602 mwPlySetVideoCh: Invalid ch no." */);
        return; /* match: this return is needed for the bytes to match; it changes nothing the game does. */
    }
}
