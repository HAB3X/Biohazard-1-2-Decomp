// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: Sony's HTTP library (libhttp): sceHTTPLibCleanUpThreads.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C09FD0.c. */

/* the donor headers' and sources' names for these */
#define func_00C09FD0 sceHTTPLibCleanUpThreads
#define func_00C0B7D0 xfree
#include "pes6/https/client_state.h"

extern s32 sceNetGlueThreadTerminate(s32 thread);

extern s32 TerminateThread(s32 thread), DeleteThread(s32 thread), DeleteSema(s32 semaphore);

// src: PES6 src/overlays/https/func_00C09FD0.c func_00C09FD0
s32 func_00C09FD0(HttpClient *client) {
    if (client->worker[1] != -1) {
        sceNetGlueThreadTerminate(client->worker[1]);
        TerminateThread(client->worker[1]);
        DeleteThread(client->worker[1]);
        func_00C0B7D0(client->stack[1]);
    }
    client->worker[1] = -1;
    if (client->worker[0] != -1) {
        sceNetGlueThreadTerminate(client->worker[0]);
        TerminateThread(client->worker[0]);
        DeleteThread(client->worker[0]);
        func_00C0B7D0(client->stack[0]);
    }
    client->worker[0] = -1;
    if (client->semaphore[0] != -1) {
        DeleteSema(client->semaphore[0]);
    }
    client->semaphore[0] = -1;
    if (client->semaphore[1] != -1) {
        DeleteSema(client->semaphore[1]);
    }
    client->semaphore[1] = -1;
    if (client->semaphore[2] != -1) {
        DeleteSema(client->semaphore[2]);
    }
    client->semaphore[2] = -1;
    if (client->semaphore[3] != -1) {
        DeleteSema(client->semaphore[3]);
    }
    /* The PAL cleanup writes slot 2 a second time. */
    client->semaphore[2] = -1;
    return 0;
}
