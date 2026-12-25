// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_0_MWSFD_Free.c */
/* CRI Sofdec player, creation: giving memory back, and a new player's conditions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout of the player handle */

int mwsfcre_DecMallocCnt(MwsfdPly *ply);
void mwsfcre_OrgFree(MwsfdPly *ply, void *ptr);
void mwsfcre_UsrFree(void *ptr);

/* Gives one block of a movie player's memory back, to its work area or to the game's function, and counts it out.
   mwsfcre_AllFree calls it for each block when a movie player is removed.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c MWSFD_Free
void MWSFD_Free(MwsfdPly *ply, void *ptr) {
    if (ply->pool.base != 0) {
        mwsfcre_OrgFree(ply, ptr);
    } else {
        mwsfcre_UsrFree(ptr);
    }
    mwsfcre_DecMallocCnt(ply);
}

/* Gives a new movie player's decoder its starting settings. In: `ply`, `cprm`; `dispCycle`, `dispLatency`, the
   game's display rhythm (how often and how late it shows pictures). Settings 42, 44 and 45, three timing allowances,
   get dispCycle times dispLatency in thousandths. Setting 15 (what the pictures keep time with) gets 2, the sound.
   Settings 0, 1, 8, 14, 23, 28 and 51, and picture-decoder setting 5 ("adjust Y16"), get fixed values; what CRI's
   numbered settings 0, 1, 8, 14, 23, 28 and 51 do is not known yet. mwPlyCreateSofdec calls it when the game makes a
   movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c MWSFCRE_SetCondSfd
void MWSFCRE_SetCondSfd(MwsfdPly *ply, MwsfdCreInf *cprm, int dispCycle, int dispLatency) {
    void *sfd = ply->sfd;
    double exact;
    int nearest;

    SFD_SetCond(sfd, 8, 0);
    SFD_SetCond(sfd, 1, 1);
    SFD_SetCond(sfd, 0, 0);
    SFD_SetCond(sfd, 23, 4);
    exact = dispCycle * dispLatency * 1000 + 0.5;
    nearest = (int)exact;
    nearest = (nearest > exact) ? nearest - 1 : nearest;
    SFD_SetCond(sfd, 45, nearest);
    SFD_SetCond(sfd, 44, nearest);
    SFD_SetCond(sfd, 42, nearest);
    SFD_SetCond(sfd, 15, 2);
    SFD_SetCond(sfd, 51, 0);
    SFD_SetCond(sfd, 14, 0);
    SFD_SetCond(sfd, 28, 0);
    SFD_SetMpvCond(sfd, 5, 0);
}
