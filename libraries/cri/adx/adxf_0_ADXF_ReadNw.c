// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_ReadNw.c */
/* CRI ADXF: reading into an aligned buffer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxf.h"
#include "cri/adxerrs.h"

extern char D_0021BCA0[];

/* Starts reading blocks of an open file into memory and returns at once. The memory must start on a 64-byte
   boundary. In: `adxf`, the file; `nsct`, how many blocks; `buf`. Out: as ADXF_ReadNw32; -3 for memory not on a
   boundary.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_ReadNw
int ADXF_ReadNw(AdxfHandle *adxf, int nsct, void *buf) {
    if ((unsigned int)buf & 0x3F) {
        ADXERR_CallErrFunc1(D_0021BCA0 /* "E0120401:'buf' isn't 64byte alignment.(ADXF_ReadNw)" */);
        return -3;
    }
    return ADXF_ReadNw32(adxf, nsct, buf);
}
