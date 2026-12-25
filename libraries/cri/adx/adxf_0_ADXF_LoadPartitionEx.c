// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_LoadPartitionEx.c */
/* CRI ADXF: loading an archive list and waiting for it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define ADXF_LoadPartitionNw begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero
#include "cri/cri_adxf.h"
#include "cri/adx_ps2.h"

void adxf_wait_1ms(void);

/* Loads an AFS archive's table of contents and waits until it is in, running the library's rounds meanwhile. The
   game calls it once for each archive before using sounds from it. In: `ptid`, the number to load it under; `fname`,
   `dir`, the archive's file; `ptinfo`, memory for the table. Out: 0, or a negative number on failure.
   ADXF_LoadPartition passes its work on to it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionEx
int ADXF_LoadPartitionEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo) {
    int result = ADXF_LoadPartitionNw(ptid, fname, dir, ptinfo);
    int status;
    if (result < 0) {
        return result;
    }
    for (;;) {
        status = ADXF_GetPtStat(ptid);
        if (status == 3) {
            result = 0;
            break;
        }
        if (status == 4) {
            result = -1;
            break;
        }
        ADXM_ExecMain();
        adxf_wait_1ms();
    }
    return result;
}
