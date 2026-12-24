// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002D9D68.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002D9D68.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/m2c.h"

extern void sce_delete_callback_thread(s32);
extern int sceSifCallRpc(void *, int, unsigned int, void *, int, void *, int, void *, void *);
M2C_UNK ChangeThreadPriority(s32, s32);
M2C_UNK sceNetcnfifInit();
s32 sce_create_callback_thread(s32 *, M2C_UNK, M2C_UNK, s32);
extern char D_006B9780[];
extern char buf[];


/* Hands the network settings library a block of memory to work in, starts its helper job, and tells the driver on the
   second processor. The settings screens call it before loading or saving connection settings.
   In: `arg0`, the memory's size and place; `arg3`, a priority. Out: the helper job's number; -101 when no memory was
   given; another negative number on failure.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifCreateCallbackThread.c sceNetcnfifCreateCallbackThread
s32 sceNetcnfifCreateCallbackThread(s32 *arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v0;

    /* Step 1. Memory must be given. */
    if (arg0 == NULL) {
        return -0x65;
    }
    /* Step 2. Make the helper job. */
    temp_v0_2 = sce_create_callback_thread(arg0, arg1, arg2, 1);
    var_v0 = -1;
    if (temp_v0_2 >= 0) {
        /* Step 3. Tell the driver the memory's size. If that fails, remove the job again. */
        sceNetcnfifInit();
        { s32 *p = (s32 *)buf; s32 v = *arg0; p[2] = v; }
        temp_v0 = sceSifCallRpc(((void *)D_006B9780), 0xB, 0U, ((void *)buf), 0x1000, ((void *)buf), 0x1000, NULL, NULL);
        if (temp_v0 < 0) {
            sce_delete_callback_thread(temp_v0_2);
            return temp_v0;
        }
        /* Step 4. Set the job's priority. */
        ChangeThreadPriority(temp_v0_2, arg3);
        var_v0 = temp_v0_2;
        /* Duplicate return node #6. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
