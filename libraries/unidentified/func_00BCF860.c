// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* BOTH GAMES | libraries > unidentified > func_00BCF860.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/edit/func_00BCF860.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

M2C_UNK ADXF_Stop(s32);
extern s32 gReadingFile;


/* If the value at gReadingFile is set, hands it to ADXF_Stop. What it stands for is not known.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/edit/func_00BCF860.c func_00BCF860
void func_001A8BA0(void) {
    if (gReadingFile != 0) {
        ADXF_Stop(gReadingFile);
    }
}
