// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxstm_scan4.c */
/* CRI ADX file streams (ADXSTM): the position and the end.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Sets the next block a file reader will read, kept within its stretch. Out: the position.
   The sound player and the file code call it to jump in a file, such as back to a loop's start (adxt_start_stm,
   adxt_eos_entry, ADXSTMF_ExecHndl, adxf_read_sj32 and others).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_Seek
int ADXSTM_Seek(AdxStmObj *stm, int pos) {
    int size = stm->fsize;

    stm->curpos = pos;
    if (size < pos * 2048) {
        stm->curpos = size / 2048 + (size - size / 2048 * 2048 > 0);
    }
    return stm->curpos;
}

/* Sets the block at which a file reader calls its "end" function. A negative number puts it at the end of the
   stretch.
   The sound player sets it when a sound starts and near a loop's end (adxt_start_stm, adxt_eos_entry,
   adxt_stat_decinfo); file reads and movie streams use it too.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetEos
void ADXSTM_SetEos(AdxStmObj *stm, int eos) {
    int size;

    if (eos >= 0) {
        stm->eos = eos;
        return;
    }
    /* the sectors of the file, rounded up */
    size = stm->fsize;
    stm->eos = size / 2048 + (size - size / 2048 * 2048 > 0);
}
