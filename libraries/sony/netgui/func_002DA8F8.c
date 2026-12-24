// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DA8F8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA8F8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/types_5.h"

extern s32 sceNetcnfifInit(void);
s32 sce_call_rpc(s32 *, s32 *, s32);
extern char D_006B9780[];
extern char buf[];


/* Sends the network settings driver one number as request 0x65. In: `arg0`, the number.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifAllocWorkarea.c sceNetcnfifAllocWorkarea
void sceNetcnfifAllocWorkarea(s32 arg0) {
    s32 *entry;
    int value;
    int *entry2;
    int *entry3;
    sceNetcnfifInit();
    entry2 = &value;
    value = arg0;
    entry3 = entry2;
    *(entry = (s32 *)buf) = *entry3;
    ;
    sce_call_rpc((void *)D_006B9780, (void *)buf, 0x65);
}
