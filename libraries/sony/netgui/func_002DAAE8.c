// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DAAE8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DAAE8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#define dic_name D_006BA840
#include "http/m2c.h"

extern void sceSifSetRpcQueue(void *, int);
s32 GetThreadId();
M2C_UNK sceSifInitRpc(M2C_UNK);
M2C_UNK sceSifRegisterRpc(M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
M2C_UNK sceSifRpcLoop(M2C_UNK *);
extern char dic_name[];
extern char gsd[];
extern char gqd[];
extern char sce_callback[];


/* The whole life of the settings library's helper job: offers the service the driver calls for memory card files, then
   serves its requests for ever.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sce_callback_function.c sce_callback_function
void sce_callback_function(void) {
    sceSifInitRpc(0);
    sceSifSetRpcQueue(((void *)gqd), GetThreadId());
    sceSifRegisterRpc(((void *)gsd), 0x80001101, sce_callback, ((void *)dic_name), 0, 0, ((void *)gqd));
    sceSifRpcLoop(((void *)gqd));
}
