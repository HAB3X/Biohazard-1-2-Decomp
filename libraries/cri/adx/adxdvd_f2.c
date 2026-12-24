// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxdvd_f2.c */
/* CRI ADX on the PS2: calls passed on to the disc file system.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define ADXPS2_GetDvdLayer func_00130FB0
#define ADXPS2_IsExistFileDvd func_00130F80
#define ADXPS2_SeekDvd func_00130FC8
#define ADXPS2_SetDvdLayer func_00130F98
#define ADXT_SetSrdRmodeSw func_00129DB0
#define adxt_srd_rmode_sw adxt_vsync_svr_flag
#define dvCiGetDvdLayer func_00139D38
#include "cri/adx_ps2.h"
#include "cri/dvci.h"

/* Says whether a file is in the loaded table of disc files.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_IsExistFileDvd
int ADXPS2_IsExistFileDvd(const char *fname) {
    return dvCiIsExistFcache(fname);
}

/* Chooses the layer of a two-layer disc that files are looked up on.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SetDvdLayer
void ADXPS2_SetDvdLayer(unsigned int layer) {
    dvCiSetDvdLayer(layer);
}

/* Gives the layer of a two-layer disc that files are looked up on.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_GetDvdLayer
int ADXPS2_GetDvdLayer(void) {
    return dvCiGetDvdLayer();
}

/* Moves the disc drive's head to a block ahead of time.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SeekDvd
int ADXPS2_SeekDvd(int lsn) {
    return dvCiSetSeekPos(lsn);
}

/* Stores a read-mode switch for the disc reader.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxdvd.c ADXT_SetSrdRmodeSw
void ADXT_SetSrdRmodeSw(int sw) {
    adxt_srd_rmode_sw = sw;
}
