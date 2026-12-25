// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan4.c */
/* CRI Sofdec stream splitter: seeking, and how many streams were joined.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfmps_SetCustomPketLen(SfdPly *hn);
int sfmps_ReprocessHdr(SfdPly *hn, SfdMpsPrm *prm, SfdRecSys *rec);
SfdRecSys *sfmps_GetHd(SfdPly *hn);

/* The splitter's part of a jump (step 13 of its table): restores from the jump record the movie's header, the file's
   own headers, the first tracks' numbers and the starting times. With no jump record, or one not yet marked finished
   (valid), it does nothing. Out: 0, or an error.
   Runs from SFD_Seek, which nothing in either game calls.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_Seek
int SFMPS_Seek(SfdPly *hn) {
    SfdRecSys *rec = sfmps_GetHd(hn);
    SfdMpsPrm *prm;
    SfdTim *tim;
    int ret;

    if (rec == 0) {
        return 0;
    }
    if (rec->valid == 0) {
        return 0;
    }
    prm = hn->trn[1].hn.mps;
    SFHDS_ReprocessHdr(hn);
    sfmps_SetCustomPketLen(hn);
    tim = &hn->tim;
    ret = sfmps_ReprocessHdr(hn, prm, rec);
    if (ret == 0) {
        prm->firstVid = rec->stmidVid;
        prm->firstAud = rec->stmidAud;
        tim->baseTime = rec->scrBase;
        prm->startPts = rec->ptsMin;
    }
    return ret;
}

/* Gives how many files joined end to end the splitter has gone through so far (counted by sfmps_Concat).
   Runs while a movie plays (sfmps_GetHd, sfhds_GetHd).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games; File 2 also has its own copy in sfd_mps_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c SFMPS_GetConcatCnt
int SFMPS_GetConcatCnt(void *sfd) {
    SfdPly *hn = sfd;
    return hn->trn[1].hn.mps->concatCnt;
}
