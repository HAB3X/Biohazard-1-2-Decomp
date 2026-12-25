// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__search_svdata.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

/* Finds a service the main processor offers, by its number. In: `sid`, the number; `state`, the link's record. Out:
   the service, or 0 when there is none.
   _request_bind calls it when the second processor asks to connect.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c _search_svdata
sceSifServeData *_search_svdata(unsigned int sid, sceSifRpcState *state)  {
    sceSifQueueData *queue;
    sceSifServeData *serve;

    /* Look along every waiting line, and along every service on each line, for the matching number. */
    for (queue = state->active_queue; queue != 0; queue = queue->next) {
        for (serve = queue->link; serve != 0; serve = serve->link) {
            if (serve->command == sid) {
                return serve;
            }
        }
    }
    return 0;
}
