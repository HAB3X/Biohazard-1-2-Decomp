// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: Sony's HTTP library (libhttp): sceHTTPLibCleanUp.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0A5B0.c. */

/* the donor headers' and sources' names for these */
#define func_00C09FD0 sceHTTPLibCleanUpThreads
#define func_00C0A5B0 sceHTTPLibCleanUp
#include "pes6/https/client_state.h"

extern s32 sceHTTPClose(HttpClient *client);

// src: PES6 src/overlays/https/func_00C0A5B0.c func_00C0A5B0
s32 func_00C0A5B0(HttpClient *client) {
    func_00C09FD0(client);
    if (client->socket != -1 || client->firstThread != -1 || client->secondThread != -1) {
        sceHTTPClose(client);
    }
    return 0;
}
