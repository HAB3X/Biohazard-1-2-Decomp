// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifFreeWorkarea.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/main/func_0027CFB0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "libgcc/types_7.h"

#include "sdk/libnetcnfif.h"
extern NetcnfifRequest buf;
#include "sdk/sif.h"
extern sceSifClientData netcnfif_driver; /* the driver's connection record, filled in by sceNetcnfifSetup */
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(void*, void*, int);

/* Tells the network settings driver to let go of the memory it was given to work in (sceNetcnfifAllocWorkarea).
   The online menus call it when they are done with the saved settings. Out: the request's result.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/main/func_0027CFB0.c sceNetcnfifFreeWorkarea
int sceNetcnfifFreeWorkarea(void) {
    sceNetcnfifInit();
    return sce_call_rpc(&netcnfif_driver, &buf, NETCNFIF_REQ_FREE_WORKAREA);
}
