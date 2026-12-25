// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_stmc_f2.c */
/* CRI ADX file streams: counting errors of the stream joint.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_stmc.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/adx_errs.h"

extern Sint32 adxstm_sj_internal_error_cnt;

/* Counts an error in a file reader's pipe (a pipe is CRI's holder for data on its way from one part to another). A
   developers' counter; the player sees nothing. The file reader's round (adxstmf_stat_exec) runs it when its pipe
   goes wrong.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_stmc.c adxstm_sj_internal_error
void adxstm_sj_internal_error(void) {
    adxstm_sj_internal_error_cnt += 1;
}
