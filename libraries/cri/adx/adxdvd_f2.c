// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxdvd_f2.c */
/* CRI ADX on the PS2: calls passed on to the disc file system.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define ADXPS2_IsExistFileDvd func_00130F80
#define ADXT_SetSrdRmodeSw func_00129DB0
#define adxt_srd_rmode_sw adxt_vsync_svr_flag
#include "cri/adx_ps2.h"
#include "cri/dvci.h"

/* Says whether a file is in the loaded table of disc files.
   No code in File 2 calls it.
   Name: from Digimon World 4's decomp (CRI's own name); File 2's symbol list has no name for it yet (File 1's copy is
   ADXPS2_IsExistFcacheDvd there).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_IsExistFileDvd
int ADXPS2_IsExistFileDvd(const char *fname) {
    return dvCiIsExistFcache(fname);
}

/* Chooses the layer of a two-layer disc that files are looked up on.
   No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SetDvdLayer
void ADXPS2_SetDvdLayer(unsigned int layer) {
    dvCiSetDvdLayer(layer);
}

/* Gives the layer of a two-layer disc that files are looked up on.
   No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_GetDvdLayer
int ADXPS2_GetDvdLayer(void) {
    return dvCiGetDvdLayer();
}

/* Moves the disc drive's head to a block ahead of time.
   No code in File 2 calls it.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SeekDvd
int ADXPS2_SeekDvd(int lsn) {
    return dvCiSetSeekPos(lsn);
}

/* Sets the switch ADXT_Init reads when the sound library starts: on (1), with the library's background jobs set up,
   the playing work, the file work and the main work run as three separate rounds; off, one round does all three.
   It is File 2's copy of ADXT_ConfigVsyncSvr (adxdvd.c).
   No code in File 2 calls it.
   Name: from Digimon World 4's decomp, whose ADXT_SetSrdRmodeSw has this code; Monster Hunter's symbol table calls this
   one ADXT_ConfigVsyncSvr, and File 2's symbol list has no name for it yet.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXT_SetSrdRmodeSw
void ADXT_SetSrdRmodeSw(int sw) {
    adxt_srd_rmode_sw = sw;
}
