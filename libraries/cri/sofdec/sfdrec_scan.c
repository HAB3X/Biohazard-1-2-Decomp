// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_scan.c */
/* CRI Sofdec seeking (SFSEE): the size and the length of a movie played to the end.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfsee_GetInSjReadTot(SfdPly *hn);
int sfsee_UpdateEByteRate(SfdPly *hn);

/* Learns a movie's size and length by playing it to the end, when they are not known any other way, and works the data
   rate out again from them. It does nothing while setting "skip the end mark" is on (SFCON_IsEndcodeSkip: movies joined
   one after another, where an end mark is not the real end).
   The size learnt is the place the data began (0, or the jump's start place when a jump was asked for; -3 is CRI's mark
   for "no jump") plus the bytes the input has read. The length learnt is the movie clock's total time.
   Runs from SFSEE_ExecServer, only for a movie with a jump record; neither game gives one.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_ExecFinAnaly
void sfsee_ExecFinAnaly(SfdPly *hn) {
    SfdTimeRec *tot = &hn->tim.tot;
    SfdRecSub *seek = &hn->see.sub;
    SfdRec *record = hn->see.rec;
    int changed;
    int start;
    int total;

    if (SFCON_IsEndcodeSkip(hn) == 0) {
        changed = 0;
        /* Step 1. The size: where the data began plus what has been read. */
        if (record->learntSize <= 0) {
            start = 0;
            if (seek->time != -3) {
                start = record->seekpos;
            }
            if (start >= 0) {
                total = sfsee_GetInSjReadTot(hn);
                if (total != -1) {
                    changed = 1;
                    record->learntSize = start + total;
                }
            }
        }
        /* Step 2. The length: the movie clock's total time. */
        if (record->learntTime <= 0 && tot->time > 0) {
            record->learntTime = tot->time;
            changed = 1;
            record->learntUnit = tot->unit;
        }
        /* Step 3. Work the rate out again when either changed. */
        if (changed) {
            sfsee_UpdateEByteRate(hn);
        }
    }
}
