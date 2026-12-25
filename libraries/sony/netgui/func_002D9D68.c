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
extern char netcnfif_driver[];
#include "sdk/libnetcnfif.h"
extern NetcnfifRequest buf;


/* Starts the helper job (a thread: a piece of the program that runs alongside the rest) that serves the network
   settings driver's memory card requests, and tells the driver about it. The settings screens call it before loading
   or saving connection settings.
   In: `steps`, the record of the open, read and close steps the job uses (see sce_create_callback_thread); `stack`,
   `stackSize`, the job's stack memory (its own scratch memory) and that memory's size; `priority`, the job's priority.
   Out: the job's number; -101 when no step record was given; -1 when the job could not be made; another negative
   number when the driver could not be told. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/sdk/netcnfif/sceNetcnfifCreateCallbackThread.c sceNetcnfifCreateCallbackThread
s32 sceNetcnfifCreateCallbackThread(s32 *steps, M2C_UNK stack, M2C_UNK stackSize, s32 priority) {
    s32 result;
    s32 job;
    s32 answer;

    /* Step 1. The step record must be given. */
    if (steps == NULL) {
        return -101;
    }
    /* Step 2. Make and start the helper job, at priority 1 for now. */
    job = sce_create_callback_thread(steps, stack, stackSize, 1);
    answer = -1;
    if (job >= 0) {
        /* Step 3. Put the step record's first word into the request area's `type` word (8 bytes in) and send request
           11 to the driver, waiting for its answer (mode 0); 0x1000 (4,096) bytes go each way. If that fails, remove
           the job again. */
        sceNetcnfifInit();
        buf.type = *steps;
        result = sceSifCallRpc(((void *)netcnfif_driver), NETCNFIF_REQ_START_CARD_SERVICE, 0U, &buf, 0x1000, &buf,
                               0x1000, NULL, NULL);
        if (result < 0) {
            sce_delete_callback_thread(job);
            return result;
        }
        /* Step 4. Set the job's priority. */
        ChangeThreadPriority(job, priority);
        answer = job;
        return answer;
    }
    return answer;
}
