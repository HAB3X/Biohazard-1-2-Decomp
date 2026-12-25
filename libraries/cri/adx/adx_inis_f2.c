// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* FILE 2 ONLY | libraries > cri > adx > adx_inis_f2.c */
/* CRI ADX: the work of its main thread.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_inis.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/lsc_2.h"

/* The main round in the form the round list wants: does one round for the file-queue readers. Out: 0.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_inis.c adxt_exec_main_thrd
Sint32 adxt_exec_main_thrd(void* object) {
    LSC_ExecServer();
    return 0;
}
