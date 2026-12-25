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
#include "sdk/libnetcnfif.h"
extern char dic_name[]; /* the service's own memory, where each request from the driver arrives */
extern char gsd[];      /* the service's record (Sony's "server data") */
extern char gqd[];      /* the waiting line the requests queue in (Sony's "queue data") */
extern char sce_callback[];


/* The whole life of the card service, the job sce_create_callback_thread starts: it offers the network settings
   driver a service to call when it needs a memory card file opened, read or closed (sce_callback answers each
   call), then waits for and answers those calls for ever. "Service" here: a numbered door on the main processor that
   the second processor (the IOP) can knock on.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sce_callback_function.c sce_callback_function
void sce_callback_function(void) {
    /* Get the request link ready, make this job's waiting line, offer the service under the driver's number, then
       answer calls for ever. */
    sceSifInitRpc(0);
    sceSifSetRpcQueue(((void *)gqd), GetThreadId());
    sceSifRegisterRpc(((void *)gsd), NETCNFIF_SERVICE, sce_callback, ((void *)dic_name), 0, 0, ((void *)gqd));
    sceSifRpcLoop(((void *)gqd));
}
