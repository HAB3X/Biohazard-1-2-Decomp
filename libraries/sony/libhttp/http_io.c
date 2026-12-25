// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > http_io.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp), the PS2 side of its I/O: a thread per connection does the socket
   calls while the caller waits on a semaphore, with a kernel alarm for the timeout. open-bn's Linux build does
   this with threads and signals, so these are written from the original code.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/scehttp_2.h"

int TerminateThread(int id);

int DeleteThread(int id);

void sceNetGlueShutdown(int sock, int how);

void sceNetGlueThreadTerminate(int id);

void sceNetGlueAbortResolver(int id);

int sceHTTPLibAbortIO(struct sceHTTPClient *conn);

int sceHTTPSClose(struct sceHTTPClient *conn);

int sceHTTPLibCleanUpThreads(struct sceHTTPClient *conn);

int sceHTTPLibLaunchThreads(struct sceHTTPClient *conn, int stack, int prio);

/* Stops a web connection's helper jobs and starts fresh ones, as needed when their size or priority is changed.
   sceHTTPSetOption calls it when the game changes those settings. Only
   allowed while no request is under way. In: `conn`. Out: the result of starting them, or -1 when a request is
   running.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPLibRestartThreads(struct sceHTTPClient *conn) {
    if (conn->request_busy != 0) {
        HTTP_SET_ERROR(conn, -1013); /* SCE_HTTP_ERR_BUSY: a request is under way */
        return -1;
    }
    sceHTTPLibCleanUpThreads(conn);
    return sceHTTPLibLaunchThreads(conn, conn->thread_stack, conn->thread_prio);
}

/* Cancels a web request. The lobby calls it when the player backs out while a page is loading. In: `conn`, the
   connection. Out: 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPAbort(struct sceHTTPClient *conn) {
    /* Already cancelled: nothing more to do. */
    if (conn->abort_flag != 0) {
        return 0;
    }
    /* Raise the "cancelled" mark. If a request job is running, break off its send or receive, and its server-name
       look-up if that is what it is doing. */
    conn->abort_flag = 1;
    if (conn->request_id != -1) {
        sceHTTPLibAbortIO(conn);
        if (conn->sock_state == 2) {
            sceNetGlueAbortResolver(conn->request_id);
        }
    }
    return 0;
}

/* Closes a web connection: the secure layer, the network connection, and the jobs of the last request and the last
   open. The lobby's web browser calls it when a page has been read (http_test_07) or after an error (http_test_11).
   In: `conn`. Out: 0, or -1 when no connection was given or a request is still running.
   @bug: when given no connection (0), it still writes the error into that missing record.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPClose(struct sceHTTPClient *conn) {
    if (conn == 0) {
        HTTP_SET_ERROR(conn, -1004); /* SCE_HTTP_ERR_INVALID: no connection given */
        return -1;
    }
    /* Step 1. Refuse while a request is running. */
    if (conn->request_busy != 0) {
        HTTP_SET_ERROR(conn, -1013); /* SCE_HTTP_ERR_BUSY: a request is under way */
        return -1;
    }
    /* Step 2. Close the secure layer and then the network connection. */
    conn->sock_flags = 0;
    conn->sock_state = 5;
    sceHTTPSClose(conn);
    if (conn->sock != -1) {
        sceNetGlueShutdown(conn->sock, 2);
        sceNetGlueThreadTerminate(0);
    }
    conn->sock_state = 1;
    conn->sock = -1;
    /* Step 3. Stop and delete the request job and free its memory. */
    if (conn->request_id != -1) {
        sceNetGlueThreadTerminate(conn->request_id);
        TerminateThread(conn->request_id);
        DeleteThread(conn->request_id);
        xfree(conn->request_stack);
        conn->request_id = -1;
        conn->redirect_flag = 0;
    }
    /* Step 4. The same for the job that opened the connection. */
    if (conn->open_thread != -1) {
        sceNetGlueThreadTerminate(conn->open_thread);
        TerminateThread(conn->open_thread);
        DeleteThread(conn->open_thread);
        xfree(conn->open_stack);
        conn->open_thread = -1;
    }
    /* Step 5. Clear the "cancelled" and "busy" marks. */
    conn->abort_flag = 0;
    conn->request_busy = 0;
    return 0;
}
