// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C09670.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   open_thread: the connect thread: opens the connection, records the result and signals the two waiting semaphores.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C09670.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef struct {
    u8 reserved00[0x44];
    s32 readySemaphore;
    s32 doneSemaphore;
    u8 reserved4C[0x28];
    s32 state;
    u8 reserved78[0xd0];
    s32 requestId;
} NetworkRequest;

extern s32 SignalSema(s32);

extern s32 open_connection(void);

/* The whole life of the helper job that opens a network connection, so the game is not held up while it connects. In:
   `record`, the request. When the connection is open, or has failed, it stores the result and wakes the job that
   asked.
   http_open starts it as a helper job of its own.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00C09670.c func_00C09670
void open_thread(NetworkRequest *record) {
    s32 id;
    /* Open the connection. Then mark the opening finished (state 0), keep its result, and signal both of the
       record's locks, "ready" and "done", so the job waiting on either wakes. */
    id = open_connection();
    record->state = 0;
    record->requestId = id;
    SignalSema(record->readySemaphore);
    SignalSema(record->doneSemaphore);
}
