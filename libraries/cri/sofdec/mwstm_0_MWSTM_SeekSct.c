// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwstm_0_MWSTM_SeekSct.c */
/* CRI Sofdec file stream: moving its read position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

enum {
    MWSTM_SEEK_SET = 0,
    MWSTM_SEEK_CUR = 1,
    MWSTM_SEEK_END = 2
};

/* Moves a movie file reader's position, counted in 2,048-byte disc blocks, from the start (0), the present position (1)
   or the end of the file (2). Out: always 0. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwstm.c MWSTM_SeekSct
int MWSTM_SeekSct(AdxStmObj *stm, int ofst, int whence) {
    if (whence == MWSTM_SEEK_SET) {
        ADXSTM_Seek(stm, ofst);
    } else if (whence == MWSTM_SEEK_CUR) {
        ADXSTM_Seek(stm, ADXSTM_Tell(stm) + ofst);
    } else if (whence == MWSTM_SEEK_END) {
        ADXSTM_Seek(stm, (ADXSTM_GetFileLen(stm) + ADXSTM_SCT_LEN - 1) / ADXSTM_SCT_LEN + ofst);
    }
    return 0;
}
