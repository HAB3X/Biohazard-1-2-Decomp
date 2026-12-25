// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > netgui > func_002DAC08.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DAC08.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/types_5.h"
extern u8 gsd[]; /* the card service's record */
extern u8 gqd[]; /* its waiting line */
void sceSifRemoveRpc(void *, void *);
void sceSifRemoveRpcQueue(void *);
void TerminateThread(s32);
void DeleteThread(s32);

/* Removes the card service (sce_callback_function): withdraws the service the driver calls, removes its waiting line
   for calls, then stops and deletes the job. sceNetcnfifDeleteCallbackThread calls it. In: `a`, the job's number.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sce_delete_callback_thread.c sce_delete_callback_thread
void sce_delete_callback_thread(s32 a) {
    sceSifRemoveRpc(gsd, gqd);   /* withdraw the service */
    sceSifRemoveRpcQueue(gqd);   /* remove its waiting line */
    TerminateThread(a);          /* stop the job */
    DeleteThread(a);             /* and delete it */
}
