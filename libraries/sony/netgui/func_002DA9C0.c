// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DA9C0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA9C0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/m2c.h"

extern s32 ginit;
s32 sceNetcnfifFreeWorkarea(void);
void sce_sync(s32);


/* Ends the network settings library: asks the driver to free its work memory, waits for that answer (sce_sync mode
   0, which also deletes the request lock), and marks the library as not set up (ginit = 0), so the next request
   connects again. The connection itself is not closed here. yn_netcnf_exit calls it when the network settings are
   closed. Out: the answer to the freeing request. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifTerm.c sceNetcnfifTerm
s32 sceNetcnfifTerm(void) {
    s32 r = sceNetcnfifFreeWorkarea();

    sce_sync(0);
    ginit = 0;
    return r;
}
