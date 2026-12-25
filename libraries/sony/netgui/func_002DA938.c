// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DA938.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA938.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/m2c.h"
M2C_UNK sceNetcnfifInit();
#include "sdk/libnetcnfif.h"
#include "sdk/sif.h"
extern sceSifClientData netcnfif_driver; /* the driver's connection record, filled in by sceNetcnfifSetup */
M2C_UNK sce_call_rpc(sceSifClientData *, M2C_UNK *, M2C_UNK);
extern char buf[];        /* the request area (NetcnfifRequest) */


/* Tells the network settings driver to let go of the memory it was given to work in (sceNetcnfifAllocWorkarea).
   Called by sceNetcnfifTerm.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/func_002DA938.c func_002DA938
void sceNetcnfifFreeWorkarea(void) {
    sceNetcnfifInit();
    sce_call_rpc(&netcnfif_driver, ((void *)buf), NETCNFIF_REQ_FREE_WORKAREA);
}
