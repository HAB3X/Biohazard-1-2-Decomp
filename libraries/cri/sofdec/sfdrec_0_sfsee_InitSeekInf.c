// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_InitSeekInf.c */
/* CRI Sofdec seeking (SFSEE): clearing a record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */

void sfsee_InitHeadInf(SfdRec *rec);

/* Clears a jump record: nothing read, no size, length or rate known, no table, no place. The two lengths start at -8
   (CRI's mark for "not known"), each with a unit of 1. "Has pictures" and "has sound" start at -1 ("not known yet").
   The place where the next data begins starts at -1 ("none").
   Runs from SFD_InitSeek, which nothing in either game calls.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_InitSeekInf
void sfsee_InitSeekInf(SfdRec *rec) {
    UTY_MemsetDword(rec, 0, sizeof(SfdRec) / 4);
    sfsee_InitHeadInf(rec);
    rec->derived = 0;
    rec->learntSize = 0;
    rec->learntTime = -8;
    rec->learntUnit = 1;
    rec->hasVideo = -1;
    rec->hasAudio = -1;
    rec->posTable = 0;
    rec->fsize = 0;
    rec->tottime = -8;
    rec->tunit = 1;
    rec->byterate = 0;
    rec->seekpos = -1;
}
