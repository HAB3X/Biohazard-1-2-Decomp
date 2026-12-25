// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* BOTH GAMES | libraries > unidentified > func_00CEFEB0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/training_common/func_00CEFEB0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

M2C_UNK unload_host_file_list();
M2C_UNK unload_dvd_file_list();
extern s32 gFileSystem;


/* Lets go of the game's list of its files (where each file is). gFileSystem says where the files come from: 0 is a
   developer's computer linked to the console (the "host"), anything else the game disc (DVD); each has its own list
   to unload. Its own name is still its place in memory: the game's name is not known.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/training_common/func_00CEFEB0.c func_00CEFEB0
void func_001A83F0(void) {
    if (gFileSystem == 0) {
        unload_host_file_list();
        return;
    }
    unload_dvd_file_list();
}
