// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: Sony's HTTP library (libhttp), its I/O threads on the PS2: one receives and one sends while the
   caller waits on a semaphore, with a kernel alarm for the timeout. Written from the original code. */
#include "openbn/http/scehttp.h"

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

struct ThreadParam {
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
};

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
void func_006C5BA8(struct sceHTTPClient *conn);

/* Receives len bytes, through SSL when the connection uses it; with once, a single receive. Returns the bytes
   received, or the failing call's result. */
int recv_stream(struct sceHTTPClient *conn, char *buf, int len, int once) {
    int left = len;
    int n;

    while (left > 0) {
        if (conn->ssl != 0) {
            n = sceHTTPSRecv(conn, buf, left);
        } else {
            n = sceNetGlueRecv(conn->sock, buf, left, 0);
        }
        if (n < 0) {
            if (conn->client_error == 0) {
                HTTP_SET_ERROR(conn, -1003);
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

/* Sends len bytes as recv_stream receives them. */
int send_stream(struct sceHTTPClient *conn, const char *buf, int len, int once) {
    int left = len;
    int n;

    while (left > 0) {
        if (conn->ssl != 0) {
            n = sceHTTPSSend(conn, buf, left);
        } else {
            n = sceNetGlueSend(conn->sock, buf, left, 0);
        }
        if (n < 0) {
            if (conn->client_error == 0) {
                HTTP_SET_ERROR(conn, -1003);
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

/* The receive thread ("libhttp recieve"). */
void func_006C5AF8(struct sceHTTPClient *conn) {
    struct SemaParam status;
    int failed;

    failed = sceNetGlueThreadInit(0);
    for (;;) {
        WaitSema(conn->io_rwait);
        if (failed) {
            conn->io_result = 0;
            conn->sock_flags |= 0x40;
        } else {
            conn->io_result = recv_stream(conn, conn->io_buf, conn->io_len, conn->sock_flags & 1);
        }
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

/* The send thread ("libhttp send"). */
void func_006C5BA8(struct sceHTTPClient *conn) {
    struct SemaParam status;
    int failed;

    failed = sceNetGlueThreadInit(0);
    for (;;) {
        WaitSema(conn->io_swait);
        if (failed) {
            conn->io_result = 0;
            conn->sock_flags |= 0x40;
        } else {
            conn->io_result = send_stream(conn, conn->io_buf, conn->io_len, conn->sock_flags & 1);
        }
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

/* The alarm that ends a receive that takes too long. */
/* likely: ralarm_handler (medium; the send's twin is salarm_handler and the connect's calarm_handler) */
int func_006C5C58(int id, unsigned long long scheduled, unsigned long long actual, struct sceHTTPClient *conn) {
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

/* The alarm that ends a send that takes too long. */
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

/* Makes the connection's four semaphores and its receive and send threads, with stacks of size bytes each. */
int sceHTTPLibLaunchThreads(struct sceHTTPClient *conn, int size, int priority) {
    struct SemaParam sema;
    struct ThreadParam thread;
    struct ThreadParam *tp = &thread;
    int id;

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
    if ((conn->recv_stack = xmalloc(size)) == 0) {
        goto fail;
    }
    if ((conn->send_stack = xmalloc(size)) == 0) {
        goto fail;
    }
    tp->entry = func_006C5AF8;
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
    tp->entry = func_006C5BA8;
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
fail:
    sceHTTPLibCleanUpThreads(conn);
    HTTP_SET_ERROR(conn, -1001);
    return -1;
}

/* Opens the connection: at once, or on a thread of its own when unk_B0 is set. */
#ifdef NON_MATCHING /* after StartThread fails the compiler stores its result as the thread id's -1 and keeps a third saved
                         register; the original compares with and stores the -1 it already holds. A 64-bit or unsigned
                         comparison frees the register but loads the -1 again */
int sceHTTPOpen(struct sceHTTPClient *conn) {
    struct ThreadParam thread;
    int id;

    if (conn->request_busy != 0) {
        HTTP_SET_ERROR(conn, -1013);
        goto fail;
    }
    if (conn->unk_B0 == 0) {
        return http_open(conn);
    }
    if (conn->unk9C != -1) {
        TerminateThread(conn->unk9C);
        DeleteThread(conn->unk9C);
        xfree(conn->unkA0);
        conn->unk9C = -1;
    }
    if ((conn->unkA0 = xmalloc(conn->thread_stack2)) == 0) {
        HTTP_SET_ERROR(conn, -1002);
        goto check;
    }
    thread.entry = http_open;
    thread.stack = (void *)(((int)conn->unkA0 + 15) & ~15);
    thread.stackSize = conn->thread_stack2 - 16;
    thread.initPriority = conn->thread_prio2;
    thread.option = (unsigned int)D_0071A480;
    thread.gpReg = 0;
    id = CreateThread(&thread);
    conn->unk9C = id;
    if (id == -1) {
        HTTP_SET_ERROR(conn, -1001);
        goto release;
    }
    conn->request_busy = 1;
    if (StartThread(id, conn) != -1) {
        return 0;
    }
    conn->request_busy = 0;
    HTTP_SET_ERROR(conn, -1001);
    TerminateThread(conn->unk9C);
    DeleteThread(conn->unk9C);
    conn->unk9C = -1;
release:
    xfree(conn->unkA0);
check:
    if (conn->client_error == -1011) {
        conn->request_busy = 0;
        conn->abort_flag = 0;
    }
fail:
    return -1;
}
#endif
