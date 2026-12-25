// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DB028.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DB028.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#define printf scePrintf
#include "http/m2c.h"

extern int sceSifCallRpc(void *, int, unsigned int, void *, int, void *, int, void *, void *);
M2C_UNK printf(M2C_UNK *, s32);
s32 sce_create_sema();
extern char D_005FE5F0[]; /* "[fatal error] c_sema in netcnfif(type=%d)\n": the lock could not be made */
extern char sce_cbfunc[];


/* Sends one request to the network settings driver without waiting for the answer; every sceNetcnfif request goes
   through it. In: `arg0`, the connection (netcnfif_driver); `arg1`, the request area; `arg2`, the request's number
   (include/sdk/libnetcnfif.h). Out: 0 when sent, a negative number on failure.
   Called by sceNetcnfifGetAddr, sceNetcnfifDeleteAll, sceNetcnfifAddEntry, sceNetcnfifGetList and others.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sce_call_rpc.c sce_call_rpc
s32 sce_call_rpc(void *arg0, void *arg1, s32 arg2) {
    s32 temp_v0;

    /* Step 1. Take the lock. The lock is freed when the answer arrives. */
    temp_v0 = sce_create_sema();
    if (temp_v0 < 0) {
        printf(((void *)D_005FE5F0), arg2);
        return temp_v0;
    }
    /* Step 2. Send the request without waiting (mode 1): 0x1000 (4,096) bytes go each way, from and into the request
       area. When the answer is in, sce_cbfunc runs and opens the lock. */
    return sceSifCallRpc(arg0, arg2, 1U, arg1, 0x1000, arg1, 0x1000, sce_cbfunc, (void *) temp_v0);
}
