// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > http_misc.c */
/* Source: decompiled for this project from the game's code, on open-bn's sceHTTPClient layout; no donor code.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): cleaning up a response, a client's last errors, and releasing the
   library's alarm and semaphore. The names are the game's symbol lists' (Monster Hunter's symbols). */
#include "http/scehttp_2.h"

int cleanup_response(struct sceHTTPClient *conn, int keep);
int ReleaseTimerAlarm(int id);
int DeleteSema(int sema);
void lock_terminate(void);
extern int date_timer; /* the alarm sceHTTPLibGetTime sets, -1 without one */
extern int memlock;    /* the semaphore of libhttp's allocator, -1 without one */

/* Frees the server's reply held in a web connection: its headers and its body. The lobby's web browser calls it when
   it has used a reply (http_test_08), and sceHTTPDestroy when a connection ends. In: `conn`. Out: the result of the
   clean-up.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPCleanUpResponse(struct sceHTTPClient *conn) {
    return cleanup_response(conn, 1);
}

/* Gives the network's error number from a connection's last network call, or -1 when no connection is given.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPGetSocketError(struct sceHTTPClient *conn) {
    if (conn == 0) {
        return -1;
    }
    return conn->socket_error;
}

/* Gives the error number from the last look-up of a server's name, or -1 when no connection is given.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPGetResolveError(struct sceHTTPClient *conn) {
    if (conn == 0) {
        return -1;
    }
    return conn->resolve_error;
}

/* Cancels the half-second alarm that sceHTTPLibGetTime uses, if it is set. sceHTTPTerminate calls it when the web
   library shuts down.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void sceHTTPLibReleaseDateTimer(void) {
    if (date_timer != -1) {
        ReleaseTimerAlarm(date_timer);
    }
}

/* Shuts down the web library's own memory pool (the block of memory it hands out piece by piece) by deleting its
   lock. sceHTTPLibTerminateMemory calls it when the web library shuts down. Out: 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int lmalloc_terminate(void) {
    lock_terminate();
    return 0;
}

/* Deletes the lock that keeps the web library's memory pool to one user at a time, if it was made. lmalloc_terminate
   calls it when the web library shuts down.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void lock_terminate(void) {
    if (memlock != -1) {
        DeleteSema(memlock);
    }
}
