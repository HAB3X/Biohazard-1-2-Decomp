// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00174FF0.gcc.c */
/* CRI Sofdec player (MWPLY): the end of the supply, the volume and the pan.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00174FF0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfxcnv_MakeAlpFull SFD_SetOutPan
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfd_ob.h" /* Outbreak's layout */

/* Once a movie's file has been read to its end, tells the movie decoder that no more data is coming, so it can finish
   with what it has. In: `ply`, the player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00174FF0.gcc.c func_001750D8 (the same bytes as this function, under the donor's name)
void mwPlyChkSupply(MwsfdPly *ply) {
    void *sfd = ply->sfd;
    void *stm = ply->stm;

    if (stm != 0 && MWSTM_GetStat(stm) == ADXSTM_STAT_READEND) {
        SFD_TermSupply(sfd);
    }
}

/* Sets a movie player's sound volume.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00174FF0.gcc.c func_001753D8 (the same bytes as this function, under the donor's name)
void MWSFRNA_SetOutVol(MwsfdPly *ply, int vol) {
    SFD_SetOutVol(ply->sfd, vol);
}

/* Gives a movie player's sound volume.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00174FF0.gcc.c func_001753F0 (the same bytes as this function, under the donor's name)
int MWSFRNA_GetOutVol(MwsfdPly *ply) {
    return SFD_GetOutVol(ply->sfd);
}

/* Sets how far left or right one sound channel of a movie plays. In: `ply`, the player; `ch`, the channel; `pan`.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00174FF0.gcc.c func_00175408 (the same bytes as this function, under the donor's name)
void MWSFRNA_SetOutPan(MwsfdPly *ply, int ch, int pan) {
    sfxcnv_MakeAlpFull(ply->sfd, ch, pan);
}
