// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxstm_f2.c */
/* CRI ADX file streams: creating one on an open file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

extern int adxstmf_nrml_ofst;
extern int adxstmf_nrml_num;
extern AdxStmObj adxstmf_obj[ADXSTM_MAX_OBJ];

void ADXSTMF_SetupHandleMember(AdxStmObj *stm, CvFsHandle *fd, int fofst, int fsize, SfdSj *sj);

/* Takes a free file reader of the ordinary kind and sets it up. In: `fd`, an open file, or 0; `fofst`, `fsize`, the
   stretch; `sj`, the pipe. Out: the reader, or 0 when none is free.
   ADXSTM_Create calls it (ADXT_Create makes one file reader for each sound player).
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxstm.c ADXSTMF_CreateCvfs
AdxStmObj *ADXSTMF_CreateCvfs(CvFsHandle *fd, int fofst, int fsize, SfdSj *sj) {
    AdxStmObj *stm;
    int i;

    stm = 0;
    for (i = 0; i < adxstmf_nrml_num; i++) {
        stm = &adxstmf_obj[adxstmf_nrml_ofst + i];
        if (stm->used == 0) {
            break;
        }
    }
    if (i == adxstmf_nrml_num) {
        return 0;
    }
    ADXSTMF_SetupHandleMember(stm, fd, fofst, fsize, sj);
    return stm;
}
