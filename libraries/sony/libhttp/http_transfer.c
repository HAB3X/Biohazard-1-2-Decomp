// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > http_transfer.c */
/* Source: decompiled for this project from the game's code, on open-bn's sceHTTPClient layout; no donor code.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): one transfer on the connection's I/O thread. The caller hands the buffer
   over, wakes the thread and waits for it, with a kernel alarm for the timeout. Both return the thread's result, or -1
   with the client's error set. */
#include "http/scehttp_2.h"

unsigned long TimerUSec2BusClock(unsigned int sec, unsigned int usec);
int SetTimerAlarm(unsigned long clocks, int (*handler)(), void *arg);
int GetThreadId(void);
int ChangeThreadPriority(int id, int priority);
int SignalSema(int id);
int WaitSema(int id);
int sceNetGlueAbort(int sock);
int http_receive_timeout_callback(); /* the receive alarm's handler (http_threads.c) */
int salarm_handler();

/* Receives data on a web connection with a time limit. The receive itself runs on the connection's helper job; this
   wakes the helper, sets an alarm, and sleeps until the data is in or the alarm rings.
   In: `conn`; `buf`, `len`, where to put the data and how much at most; `timeout`, the limit in seconds (-1 for none);
   `flags`, 1 to take whatever one receive brings, 0 to wait for the full amount. Out: how many bytes came, or -1 on
   error, time-out or cancel.
   Every receive of a reply goes through here (read_headers, read_response, hashed_recv, readline).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPLibRecv(struct sceHTTPClient *conn, void *buf, unsigned int len, int timeout, int flags) {
    int tid;
    int prio;

    /* Step 1. Already cancelled: refuse. */
    if (conn->abort_flag != 0) {
        conn->sock_flags |= 8;
        HTTP_SET_ERROR(conn, -1011); /* SCE_HTTP_ERR_ABORTED: the game cancelled */
        return -1;
    }
    /* Step 2. Leave the request for the helper. */
    conn->io_buf = buf;
    conn->io_len = len;
    conn->sock_flags = flags | (conn->sock_flags & 0x10);
    /* Step 3. Set the alarm for the time limit, if there is one. */
    if (timeout != -1) {
        conn->io_timeout = timeout;
        conn->io_alarm = SetTimerAlarm(TimerUSec2BusClock(timeout, 0), http_receive_timeout_callback, conn);
        if (conn->io_alarm == -1) {
            HTTP_SET_ERROR(conn, -1001); /* SCE_HTTP_ERR_THREAD: a helper job could not be made */
            return -1;
        }
    } else {
        conn->io_alarm = timeout;
    }
    /* Step 4. Raise this job just above the helper's priority, so it is the first to hear the result. Wake the helper
       and sleep until it is done or the alarm rings. Put the priority back. */
    tid = GetThreadId();
    prio = ChangeThreadPriority(tid, conn->thread_prio < 2 ? 1 : conn->thread_prio - 1);
    if (prio == -1) {
        HTTP_SET_ERROR(conn, -1001); /* SCE_HTTP_ERR_THREAD: a helper job could not be made */
        return -1;
    }
    SignalSema(conn->io_rwait);
    WaitSema(conn->io_rdone);
    ChangeThreadPriority(tid, prio);
    /* Step 5. Sort out what happened: the helper could not use the network; the game cancelled; the alarm rang (the
       receive is then broken off); or the receive finished. */
    if (conn->sock_flags & 0x40) {
        HTTP_SET_ERROR(conn, -1016); /* the network layer could not take the job (no name in the library) */
        return -1;
    }
    if (conn->abort_flag != 0) {
        conn->sock_flags |= 8;
        HTTP_SET_ERROR(conn, -1011); /* SCE_HTTP_ERR_ABORTED: the game cancelled */
        return -1;
    }
    if (conn->sock_flags & 4) {
        sceNetGlueAbort(conn->sock);
        HTTP_SET_ERROR(conn, -1005); /* SCE_HTTP_ERR_TIMEOUT: the time limit passed */
        return -1;
    }
    return conn->io_result;
}

/* Sends data on a web connection with a time limit, in the same way sceHTTPLibRecv receives. In: `conn`; `buf`, `len`,
   the data; `timeout`, the limit in seconds (-1 for none); `flags`, 1 for a single send, 0 to send it all. Out: how
   many bytes went, or -1 on error, time-out or cancel.
   Every send of a request goes through here (send_request, send_body, hashed_send, connect_proxy).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPLibSend(struct sceHTTPClient *conn, const void *buf, unsigned int len, int timeout, int flags) {
    int tid;
    int prio;

    /* Step 1. Already cancelled: refuse. */
    if (conn->abort_flag != 0) {
        conn->sock_flags |= 8;
        HTTP_SET_ERROR(conn, -1011); /* SCE_HTTP_ERR_ABORTED: the game cancelled */
        return -1;
    }
    /* Step 2. Leave the request for the helper. */
    conn->io_buf = (void *)buf;
    conn->io_len = len;
    conn->sock_flags = flags | (conn->sock_flags & 0x10);
    /* Step 3. Set the alarm for the time limit, if there is one. */
    if (timeout != -1) {
        conn->io_timeout = timeout;
        conn->io_alarm = SetTimerAlarm(TimerUSec2BusClock(timeout, 0), salarm_handler, conn);
        if (conn->io_alarm == -1) {
            HTTP_SET_ERROR(conn, -1001); /* SCE_HTTP_ERR_THREAD: a helper job could not be made */
            return -1;
        }
    } else {
        conn->io_alarm = timeout;
    }
    /* Step 4. Raise this job just above the helper's priority, wake the helper and sleep until it is done or the alarm
       rings. Put the priority back. */
    tid = GetThreadId();
    prio = ChangeThreadPriority(tid, conn->thread_prio < 2 ? 1 : conn->thread_prio - 1);
    if (prio == -1) {
        HTTP_SET_ERROR(conn, -1001); /* SCE_HTTP_ERR_THREAD: a helper job could not be made */
        return -1;
    }
    SignalSema(conn->io_swait);
    WaitSema(conn->io_sdone);
    ChangeThreadPriority(tid, prio);
    /* Step 5. Sort out what happened: the helper could not use the network; the game cancelled; the alarm rang (the
       send is then broken off); or the send finished. */
    if (conn->sock_flags & 0x40) {
        HTTP_SET_ERROR(conn, -1016); /* the network layer could not take the job (no name in the library) */
        return -1;
    }
    if (conn->abort_flag != 0) {
        conn->sock_flags |= 8;
        HTTP_SET_ERROR(conn, -1011); /* SCE_HTTP_ERR_ABORTED: the game cancelled */
        return -1;
    }
    if (conn->sock_flags & 4) {
        sceNetGlueAbort(conn->sock);
        HTTP_SET_ERROR(conn, -1005); /* SCE_HTTP_ERR_TIMEOUT: the time limit passed */
        return -1;
    }
    return conn->io_result;
}
