// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > http_threads.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp), its I/O threads on the PS2: one receives and one sends while the
   caller waits on a semaphore, with a kernel alarm for the timeout. Written from the original code.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/scehttp_2.h"
#include "nethttp/libhttp_kernel.h"

int CreateSema(struct SemaParam *param);
int WaitSema(int id);
int SignalSema(int id);
int ReferSemaStatus(int id, struct SemaParam *status);
int iReferSemaStatus(int id, struct SemaParam *status);
int iSignalSema(int id);
int ReleaseTimerAlarm(int id);
void TimerBusClock2USec(unsigned long long clock, unsigned int *sec, unsigned int *usec);
int CreateThread(struct ThreadParam *param);
int StartThread(int id, void *arg);
int TerminateThread(int id);
int DeleteThread(int id);
int sceNetGlueThreadInit(int mode);
int http_open(struct sceHTTPClient *conn);
/* match: the socket calls return 64 bits (the original sign-extends the low word) */
long long sceNetGlueRecv(int sock, void *buf, int len, int flags);
long long sceNetGlueSend(int sock, const void *buf, int len, int flags);
int *__sceNetGlueErrnoLoc(void);
int sceHTTPLibCleanUpThreads(struct sceHTTPClient *conn);
extern char D_0071A480[]; /* "libhttp open" */
extern char D_0071A4B0[]; /* "libhttp io_rwait" */
extern char D_0071A4C8[]; /* "libhttp io_rdone" */
extern char D_0071A4E0[]; /* "libhttp io_swait" */
extern char D_0071A4F8[]; /* "libhttp io_sdone" */
extern char D_0071A510[]; /* "libhttp recieve" */
extern char D_0071A520[]; /* "libhttp send" */
void run_http_send_worker(struct sceHTTPClient *conn);

/* Receives bytes on a web connection, through the secure layer when the connection has one. In: `conn`; `buf`, `len`,
   where to put them and how many; `once`, set to make a single receive and return whatever came. Out: the bytes
   received; a negative number on failure (the connection's error numbers are then set).
   The connection's receive helper job (run_http_receive_worker) calls it each time it is woken.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int recv_stream(struct sceHTTPClient *conn, char *buf, int len, int once) {
    int left = len;
    int n;

    /* Keep receiving until the count is reached, the server closes the connection, or (with `once`) after the first
       receive. */
    while (left > 0) {
        if (conn->ssl != 0) {
            n = sceHTTPSRecv(conn, buf, left);
        } else {
            n = sceNetGlueRecv(conn->sock, buf, left, 0);
        }
        if (n < 0) {
            if (conn->client_error == 0) {
                HTTP_SET_ERROR(conn, -1003); /* SCE_HTTP_ERR_IO: a send or receive failed */
            }
            conn->socket_error = *__sceNetGlueErrnoLoc();
        }
        if (once) {
            return n;
        }
        if (n < 0) {
            return n;
        }
        if (n == 0) {
            break;
        }
        left -= n;
        buf += n;
    }
    return len - left;
}

/* Sends bytes on a web connection, through the secure layer when the connection has one. In: `conn`; `buf`, `len`, the
   bytes; `once`, set to make a single send and return however many went. Out: the bytes sent; 0 or a negative number
   on failure.
   The connection's send helper job (run_http_send_worker) calls it each time it is woken.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int send_stream(struct sceHTTPClient *conn, const char *buf, int len, int once) {
    int left = len;
    int n;

    /* Keep sending until all have gone, a send fails, or (with `once`) after the first send. */
    while (left > 0) {
        if (conn->ssl != 0) {
            n = sceHTTPSSend(conn, buf, left);
        } else {
            n = sceNetGlueSend(conn->sock, buf, left, 0);
        }
        if (n < 0) {
            if (conn->client_error == 0) {
                HTTP_SET_ERROR(conn, -1003); /* SCE_HTTP_ERR_IO: a send or receive failed */
            }
            conn->socket_error = *__sceNetGlueErrnoLoc();
        }
        if (once) {
            return n;
        }
        if (n <= 0) {
            return n;
        }
        left -= n;
        buf += n;
    }
    return len - left;
}

/* The whole life of a web connection's "receive" helper job. sceHTTPLibLaunchThreads starts it when the connection is
   made, and sceHTTPLibRecv wakes it for each receive. Each time it is woken it receives the data asked for, stores the
   result, and wakes the asker. Running the receive here lets the asking job give up when a time limit passes. It never
   returns. In: `conn`, the connection.
   The marks in the connection's sock_flags, one on-off value (bit) each: 1 make a single receive or send; 2 the
   helper has finished; 4 the time limit passed; 8 the game broke the transfer off; 0x10 the connection could not be
   opened; 0x40 the helper could not use the network.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void run_http_receive_worker(struct sceHTTPClient *conn) {
    struct SemaParam status;
    int failed;

    /* Make this job known to the network layer. If that fails, every receive is reported as failed. */
    failed = sceNetGlueThreadInit(0);
    for (;;) {
        /* Step 1. Sleep until a receive is asked for. */
        WaitSema(conn->io_rwait);
        /* Step 2. Do it and store the result. */
        if (failed) {
            conn->io_result = 0;
            conn->sock_flags |= 0x40;
        } else {
            conn->io_result = recv_stream(conn, conn->io_buf, conn->io_len, conn->sock_flags & 1);
        }
        /* Step 3. Cancel the time limit, mark the receive as done, and wake the asker if it is waiting. */
        if (conn->io_alarm != -1) {
            ReleaseTimerAlarm(conn->io_alarm);
        }
        conn->sock_flags |= 2;
        ReferSemaStatus(conn->io_rdone, &status);
        if (status.numWaitThreads > 0) {
            SignalSema(conn->io_rdone);
        }
    }
}

/* The whole life of a web connection's "send" helper job. sceHTTPLibLaunchThreads starts it when the connection is
   made, and sceHTTPLibSend wakes it for each send. Each time it is woken it sends the data asked for, stores the
   result, and wakes the asker. It never returns. In: `conn`, the connection. The sock_flags marks it sets (2 finished,
   0x40 no network) are listed above run_http_receive_worker.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void run_http_send_worker(struct sceHTTPClient *conn) {
    struct SemaParam status;
    int failed;

    /* Make this job known to the network layer. If that fails, every send is reported as failed. */
    failed = sceNetGlueThreadInit(0);
    for (;;) {
        /* Step 1. Sleep until a send is asked for. */
        WaitSema(conn->io_swait);
        /* Step 2. Do it and store the result. */
        if (failed) {
            conn->io_result = 0;
            conn->sock_flags |= 0x40;
        } else {
            conn->io_result = send_stream(conn, conn->io_buf, conn->io_len, conn->sock_flags & 1);
        }
        /* Step 3. Cancel the time limit, mark the send as done, and wake the asker if it is waiting. */
        if (conn->io_alarm != -1) {
            ReleaseTimerAlarm(conn->io_alarm);
        }
        conn->sock_flags |= 2;
        ReferSemaStatus(conn->io_sdone, &status);
        if (status.numWaitThreads > 0) {
            SignalSema(conn->io_sdone);
        }
    }
}

/* Runs when the time limit on a receive passes: sceHTTPLibRecv sets the alarm that calls it. Adds the seconds waited
   to the connection's timer, marks the receive as timed out (the value 4 in its sock_flags; the marks are listed above
   run_http_receive_worker), and wakes the asker. Out: 0, so the alarm does not ring again.
   Name: worked out from what it does (first given by a fan's label list). Sony's own name is likely ralarm_handler, as
   its send twin is salarm_handler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int http_receive_timeout_callback(int id, unsigned long long scheduled, unsigned long long actual, struct sceHTTPClient *conn) {
    struct SemaParam status;
    unsigned int sec;
    unsigned int usec;

    TimerBusClock2USec(actual, &sec, &usec);
    conn->start_time += sec;
    conn->io_alarm = -1;
    conn->sock_flags |= 4;
    iReferSemaStatus(conn->io_rdone, &status);
    if (status.numWaitThreads > 0) {
        iSignalSema(conn->io_rdone);
    }
    return 0;
}

/* Runs when the time limit on a send passes: sceHTTPLibSend sets the alarm that calls it. Adds the seconds waited to
   the connection's timer, marks the send as timed out (the value 4 in its sock_flags, the same mark as a receive's),
   and wakes the asker. Out: 0, so the alarm does not ring again.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int salarm_handler(int id, unsigned long long scheduled, unsigned long long actual, struct sceHTTPClient *conn) {
    struct SemaParam status;
    unsigned int sec;
    unsigned int usec;

    TimerBusClock2USec(actual, &sec, &usec);
    conn->start_time += sec;
    conn->io_alarm = -1;
    conn->sock_flags |= 4;
    iReferSemaStatus(conn->io_sdone, &status);
    if (status.numWaitThreads > 0) {
        iSignalSema(conn->io_sdone);
    }
    return 0;
}

/* Makes a web connection's two helper jobs (one that receives, one that sends) and the four locks they work with. A
   lock (semaphore) is a marker a job can wait on until another job signals it. sceHTTPCreate calls it for each new
   connection, and sceHTTPLibRestartThreads when the jobs' settings change. In:
   `conn`; `size`, the memory for each job; `priority`. Out: 0, or -1 when anything could not be made (what was made is
   removed again).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPLibLaunchThreads(struct sceHTTPClient *conn, int size, int priority) {
    struct SemaParam sema;
    struct ThreadParam thread;
    struct ThreadParam *tp = &thread;
    int id;

    /* Step 1. Four locks: for each direction, one the helper sleeps on and one the asker sleeps on. */
    sema.option = (unsigned int)D_0071A4B0;
    sema.initCount = 0;
    sema.maxCount = 0;
    conn->io_rwait = CreateSema(&sema);
    sema.option = (unsigned int)D_0071A4C8;
    conn->io_rdone = CreateSema(&sema);
    sema.option = (unsigned int)D_0071A4E0;
    conn->io_swait = CreateSema(&sema);
    sema.option = (unsigned int)D_0071A4F8;
    conn->io_sdone = CreateSema(&sema);
    if (conn->io_rwait == -1 || conn->io_rdone == -1 || conn->io_swait == -1 || conn->io_sdone == -1) {
        goto fail;
    }
    /* Step 2. Memory for each job. */
    if ((conn->recv_stack = xmalloc(size)) == 0) {
        goto fail;
    }
    if ((conn->send_stack = xmalloc(size)) == 0) {
        goto fail;
    }
    /* Step 3. Describe, make and start the receive job; then the send job. */
    tp->entry = run_http_receive_worker;
    tp->stack = (void *)(((int)conn->recv_stack + 15) & ~15);
    tp->stackSize = size - 16;
    tp->option = (unsigned int)D_0071A510;
    tp->gpReg = 0;
    tp->initPriority = priority;
    if ((conn->recv_thread = id = CreateThread(tp)) == -1) {
        goto fail;
    }
    if (StartThread(id, conn) == -1) {
        goto fail;
    }
    tp->entry = run_http_send_worker;
    tp->stack = (void *)(((int)conn->send_stack + 15) & ~15);
    tp->stackSize = size - 16;
    tp->initPriority = priority;
    tp->option = (unsigned int)D_0071A520;
    tp->gpReg = 0;
    if ((conn->send_thread = id = CreateThread(tp)) == -1) {
        goto fail;
    }
    if (StartThread(id, conn) == -1) {
        goto fail;
    }
    return 0;
/* A failure removes everything and sets the connection's error. */
fail:
    sceHTTPLibCleanUpThreads(conn);
    HTTP_SET_ERROR(conn, -1001); /* SCE_HTTP_ERR_THREAD: a job or lock could not be made */
    return -1;
}

/* Opens a web connection to the server in the connection's address. The lobby's web browser calls it before each
   request, in its "open the connection" state (http_test_04, cp_http.c).
   It either waits until the connection is open, or does the opening on a job of its own and returns at once.
   In: `conn`. Out: 0 when open (or started), -1 on failure.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPOpen(struct sceHTTPClient *conn) {
    struct ThreadParam thread;
    /* The value -1 ("no job"), kept in one place. match: (for programmers) written as a plain -1, the code comes out
       one register longer. */
    int none;

    /* Step 1. Refuse while a request is running. */
    if (conn->request_busy != 0) {
        HTTP_SET_ERROR(conn, -1013); /* SCE_HTTP_ERR_BUSY: a request is already under way */
        return -1;
    }
    /* Step 2 (wait form). Open here and return the result. */
    if (conn->open_async == 0) {
        return http_open(conn);
    }
    /* Step 2 (own-job form). Tidy up the job of an earlier open, get memory for a new one, make it and start it. */
    none = -1;
    if (conn->open_thread != none) {
        TerminateThread(conn->open_thread);
        DeleteThread(conn->open_thread);
        xfree(conn->open_stack);
        conn->open_thread = none;
    }
    /* match: (for programmers) here and below the error is stored directly, not through HTTP_SET_ERROR, as only that
       rebuilds the game's code. */
    conn->open_stack = xmalloc(conn->open_stack_size);
    if (conn->open_stack == 0) {
        conn->client_error = -1002; /* SCE_HTTP_ERR_NOMEM: out of memory */
        goto check;
    }
    thread.entry = http_open;
    thread.stack = (void *)(((int)conn->open_stack + 15) & ~15);
    thread.stackSize = conn->open_stack_size - 16;
    thread.initPriority = conn->open_prio;
    thread.gpReg = 0;
    thread.option = (unsigned int)D_0071A480;
    conn->open_thread = CreateThread(&thread);
    if (conn->open_thread == none) {
        conn->client_error = -1001; /* SCE_HTTP_ERR_THREAD: the job could not be made or started */
        goto release;
    }
    conn->request_busy = 1;
    if (StartThread(conn->open_thread, conn) != none) {
        return 0;
    }
    /* The job would not start: remove it and free its memory. */
    conn->request_busy = 0;
    conn->client_error = -1001; /* SCE_HTTP_ERR_THREAD: the job could not be made or started */
    TerminateThread(conn->open_thread);
    DeleteThread(conn->open_thread);
    conn->open_thread = none;
release:
    xfree(conn->open_stack);
/* A cancel that arrived meanwhile is cleared, so the connection can be used again. */
check:
    if (conn->client_error == -1011) { /* SCE_HTTP_ERR_ABORTED */
        conn->abort_flag = 0;
        conn->request_busy = 0;
    }
    return -1;
}
