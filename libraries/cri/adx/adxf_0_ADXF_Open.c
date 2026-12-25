// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_Open.c */
/* CRI ADXF: opening a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxf.h"

void adxf_SetCmdHstry(int id, int kind, int prm0, int prm1, int prm2);
AdxfHandle *adxf_CreateAdxFs(void);
int adxf_SetFileInfoEx(AdxfHandle *adxf, const char *fname, void *dir);

/* Opens a file by name through the sound library. In: `fname`, `dir`, the file. Out: the open-file record, or 0 when
   no record is free or the file is not found. The call is noted before and after in the history for developers.
   The game opens files with it when it loads program parts and memory card icons (read_whole_file_polled,
   read_card_icon_asset, load_network_card_icon_asset).
   Name: from the game's own text ("illigal parameter fname=null.(ADXF_Open)").
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_Open
AdxfHandle *ADXF_Open(const char *fname, void *dir) {
    AdxfHandle *adxf;
    adxf_SetCmdHstry(1, 0, (int)fname, (int)dir, -1);
    adxf = adxf_CreateAdxFs();
    if (adxf != 0) {
        if (adxf_SetFileInfoEx(adxf, fname, dir) < 0) {
            ADXF_Close(adxf);
            adxf = 0;
        }
    }
    adxf_SetCmdHstry(1, 1, (int)fname, (int)dir, -1);
    return adxf;
}
