// cc: ee-gcc2.9-991111+as210 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C09670.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   open_thread: the connect thread: opens the connection, records the result and signals the two waiting semaphores.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C09670.c.
   The words these comments use are explained in libraries/README.md. */

#include "http/types_5.h"
#include "http/scehttp_2.h"


extern s32 SignalSema(s32);

extern s32 open_connection(void);

/* The whole life of the helper job that opens a network connection, so the game is not held up while it connects. In:
   `record`, the request. When the connection is open, or has failed, it stores the result and wakes the job that
   asked.
   http_open starts it as a helper job of its own.
   Name: Sony's, from Monster Hunter's symbol list. */
// src: PES6 src/overlays/https/func_00C09670.c func_00C09670
void open_thread(struct sceHTTPClient *record) {
    s32 result;
    /* Open the connection. Then mark the opening finished (request_busy 0), keep its result, and signal both of the
       record's locks, "ready" and "done", so the job waiting on either wakes. */
    result = open_connection();
    record->request_busy = 0;
    record->io_result = result;
    SignalSema(record->connect_sema);
    SignalSema(record->connect_done_sema);
}
