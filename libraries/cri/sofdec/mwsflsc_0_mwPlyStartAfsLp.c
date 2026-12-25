// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_mwPlyStartAfsLp.c */
/* CRI Sofdec player: looping a movie from an archive.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

void mwPlyStartSeamless(MwsfdPly *ply);
void mwPlySetLpFlg(MwsfdPly *ply, int loop);
void mwPlyEntryAfs(MwsfdPly *ply, int patid, int fid);
extern char D_00221FB0[];

/* Plays one movie from an AFS archive (one of the disc's big files that hold many smaller ones) over and over. In:
   the player; the archive's number; the file's number in it. An invalid player is reported as an error.
   Movie_StartSelectLoop, Movie_PlaySmallLoop and Movie_LoopFile call it to play a looping movie, such as the small
   256-by-224 one.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c mwPlyStartAfsLp
void mwPlyStartAfsLp(MwsfdPly *ply, int patid, int fid) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221FB0 /* "E1122632: mwPlyStartAfsLp: handle is invalid." */);
        return;
    }
    LSC_Stop(ply->lsc);
    mwPlyEntryAfs(ply, patid, fid);
    mwPlySetLpFlg(ply, 1);
    mwPlyStartSeamless(ply);
}
