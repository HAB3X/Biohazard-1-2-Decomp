// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DB028.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DB028.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */
#define func_002DAF48 sce_cbfunc
#define func_002DAF70 sce_create_sema
#define func_002DB028 sce_call_rpc
#define printf scePrintf
#include "http/m2c.h"

extern int sceSifCallRpc(void *, int, unsigned int, void *, int, void *, int, void *, void *);
M2C_UNK printf(M2C_UNK *, s32);
s32 func_002DAF70();
extern char D_005FE5F0[];
extern char func_002DAF48[];


/* Sends one request to the network settings driver on the IOP, without waiting for the answer. It takes the lock
   first; the lock is freed when the answer arrives. In: `arg0`, the link to the driver; `arg1`, the message block;
   `arg2`, the request's number. Out: 0 when sent, below 0 on failure.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: PES6 src/sdk/netcnfif/func_002DB028.c func_002DB028
s32 func_002DB028(void *arg0, void *arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = func_002DAF70();
    if (temp_v0 < 0) {
        printf(((void *)D_005FE5F0), arg2);
        return temp_v0;
    }
    return sceSifCallRpc(arg0, arg2, 1U, arg1, 0x1000, arg1, 0x1000, func_002DAF48, (void *) temp_v0);
}
