// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifGetAddr_f2.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_0027CF38.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "sdk/libnetcnfif.h"
extern NetcnfifRequest buf;
extern char D_006B9780[]; /* the driver's connection record, filled in by sceNetcnfifSetup */
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(int, int, int);

/* Asks the network settings driver where in its own memory it keeps its copy of the loaded settings. Out: the
   request's result; the place itself is collected with sceNetcnfifGetResult.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_0027CF38.c sceNetcnfifGetAddr
int sceNetcnfifGetAddr(void) {
    int tmp2;

    sceNetcnfifInit();
    tmp2 = sce_call_rpc((int)D_006B9780, (int)&buf, NETCNFIF_REQ_GET_ADDR);
    return tmp2;
}
