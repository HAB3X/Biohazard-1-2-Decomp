// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_UpdateEByteRate.c */
/* CRI Sofdec seeking (SFSEE): the byte rate.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

/* Works out the data rate used for jumping, from the best source there is: the rate the game gave; or the file size
   divided by the length; or the rate read from the file; or the size and length learnt by playing the movie through.
   Out: the rate.
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. the gotos; with the call written in both places the function comes out longer.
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
                size = record->default_value;
            }
            if (time <= 0) {
                time = record->default_divisor;
                unit = record->default_scale;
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
