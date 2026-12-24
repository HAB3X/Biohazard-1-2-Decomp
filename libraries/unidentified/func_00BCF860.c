// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* BOTH GAMES | libraries > unidentified > func_00BCF860.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/edit/func_00BCF860.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_003EAFC0 gReadingFile
#define func_002E4DF0 ADXF_Stop
#include "http/m2c.h"

M2C_UNK func_002E4DF0(s32);
extern s32 D_003EAFC0;


/* If the value at D_003EAFC0 is set, hands it to func_002E4DF0. What it stands for is not known.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/edit/func_00BCF860.c func_00BCF860
void func_001A8BA0(void) {
    if (D_003EAFC0 != 0) {
        func_002E4DF0(D_003EAFC0);
    }
}
