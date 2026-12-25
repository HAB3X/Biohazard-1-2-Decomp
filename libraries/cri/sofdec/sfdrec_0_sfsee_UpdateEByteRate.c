// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_UpdateEByteRate.c */
/* CRI Sofdec seeking (SFSEE): the byte rate.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

/* Works out the data rate (bytes a second) used for jumping, from the best source there is: the rate the game gave; or
   the file size divided by the length; or the rate read from the file; or the size and length learnt by playing the
   movie to its end. Out: the rate.
   Code note: the two jumps (goto) to the one store at the end are needed; with the store written in both places the
   function comes out longer than the game's.
   Runs whenever a size, length or rate goes into the jump record; nothing in either game gives one.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_UpdateEByteRate
int sfsee_UpdateEByteRate(SfdPly *hn) {
    SfdRec *record = hn->see.rec;
    int rate = record->byterate;
    int size;
    int unit;
    int time;

    if (rate <= 0) {
        size = record->fsize;
        time = record->tottime;
        unit = record->tunit;
        if (size <= 0 || time <= 0) {
            rate = record->time;
            if (rate > 0) {
                goto store;
            }
            if (size <= 0) {
                size = record->learntSize;
            }
            if (time <= 0) {
                time = record->learntTime;
                unit = record->learntUnit;
            }
            if (size <= 0 || time <= 0) {
                goto store;
            }
        }
        rate = UTY_MulDiv(size, unit, time);
    }
store:
    record->derived = rate;
    return rate;
}
