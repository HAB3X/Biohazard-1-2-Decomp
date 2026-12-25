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
#include "sdk/libnetcnfif.h"
#include "sdk/sif.h"
extern sceSifClientData netcnfif_driver; /* the driver's connection record, filled in by sceNetcnfifSetup */
extern char buf[];        /* the request area (NetcnfifRequest) */


/* Gives the network settings driver memory to work in, before the online menus read the saved settings
   (sceNetcnfifFreeWorkarea takes it back). In: `arg0`, the number the driver is sent: the memory's size.
   Called by load_netcnf_modules.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifAllocWorkarea.c sceNetcnfifAllocWorkarea
void sceNetcnfifAllocWorkarea(s32 arg0) {
    s32 *entry;
    int value;
    int *entry2;
    int *entry3;
    /* Wipe the request area, then put the number in its first word. The roundabout copy through `value` and the
       three pointers (places in memory) is how the game's code does it: it changes nothing. */
    sceNetcnfifInit();
    entry2 = &value;
    value = arg0;
    entry3 = entry2;
    *(entry = (s32 *)buf) = *entry3;
    ;
    sce_call_rpc(&netcnfif_driver, (void *)buf, NETCNFIF_REQ_ALLOC_WORKAREA);
}
