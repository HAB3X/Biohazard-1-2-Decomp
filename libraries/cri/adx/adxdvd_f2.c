// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxdvd_f2.c */
/* CRI ADX on the PS2: calls passed on to the disc file system.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c.
   The words these comments use are explained in libraries/README.md. */
#define ADXPS2_IsExistFileDvd func_00130F80
#include "cri/adx_ps2.h"
#include "cri/dvci.h"

/* Says whether a file is in the loaded table of disc files.
   No code in File 2 calls it.
   Name: from Digimon World 4's decomp (CRI's own name); File 2's symbol list has no name for it yet (File 1's copy is
   ADXPS2_IsExistFcacheDvd there). */
// src: DW4 src/cri/adxdvd.c ADXPS2_IsExistFileDvd
int ADXPS2_IsExistFileDvd(const char *fname) {
    return dvCiIsExistFcache(fname);
}

/* Chooses the layer of a two-layer disc that files are looked up on.
   No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxdvd.c ADXPS2_SetDvdLayer
void ADXPS2_SetDvdLayer(unsigned int layer) {
    dvCiSetDvdLayer(layer);
}

/* Gives the layer of a two-layer disc that files are looked up on.
   No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxdvd.c ADXPS2_GetDvdLayer
int ADXPS2_GetDvdLayer(void) {
    return dvCiGetDvdLayer();
}

/* Moves the disc drive's head to a block ahead of time.
   No code in File 2 calls it.
   Name: from Digimon World 4's decomp (CRI's own name). */
// src: DW4 src/cri/adxdvd.c ADXPS2_SeekDvd
int ADXPS2_SeekDvd(int lsn) {
    return dvCiSetSeekPos(lsn);
}
