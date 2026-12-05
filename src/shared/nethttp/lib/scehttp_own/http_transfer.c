// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: Sony's HTTP library (libhttp): one transfer on the connection's I/O thread. The caller hands the
   buffer over, wakes the thread and waits for it, with a kernel alarm for the timeout. */

typedef struct {
    char unk_0[0x20];
    int client_error; /* 0x20 */
    char unk_24[0x18];
    int abort_flag;   /* 0x3C */
    char unk_40[0x18];
    int thread_prio;  /* 0x58 */
    char unk_5C[0xE0];
    int sock;         /* 0x13C */
    void *io_buf;     /* 0x140 */
    int io_len;       /* 0x144 */
    int io_result;    /* 0x148 */
    int io_alarm;     /* 0x14C: the alarm's id */
    int recv_start;   /* 0x150: semaphores of the receive and send threads */
    int recv_done;    /* 0x154 */
    int send_start;   /* 0x158 */
    int send_done;    /* 0x15C */
    int io_flags;     /* 0x160: 4 timed out, 8 aborted, 0x40 failed */
    int io_timeout;   /* 0x164 */
} HttpIo;

#define HTTP_SET_ERR(c, e) do { (c)->client_error = (e); } while (0)

unsigned long TimerUSec2BusClock(unsigned int sec, unsigned int usec);
int SetTimerAlarm(unsigned long clocks, int (*handler)(), void *arg);
int GetThreadId(void);
int ChangeThreadPriority(int id, int priority);
int SignalSema(int id);
int WaitSema(int id);
int sceNetGlueAbort(int sock);
int func_006C5C58(); /* the receive alarm's handler */
int salarm_handler();

int sceHTTPLibRecv(HttpIo *conn, void *buf, int len, int timeout, int flags)
{
    int tid;
    int prio;

    if (conn->abort_flag != 0) {
        conn->io_flags |= 8;
        HTTP_SET_ERR(conn, -1011);
        return -1;
    }
    conn->io_buf = buf;
    conn->io_len = len;
    conn->io_flags = flags | (conn->io_flags & 0x10);
    if (timeout != -1) {
        conn->io_timeout = timeout;
        conn->io_alarm = SetTimerAlarm(TimerUSec2BusClock(timeout, 0), func_006C5C58, conn);
        if (conn->io_alarm == -1) {
            HTTP_SET_ERR(conn, -1001);
            return -1;
        }
    } else {
        conn->io_alarm = timeout;
    }
    tid = GetThreadId();
    prio = ChangeThreadPriority(tid, conn->thread_prio < 2 ? 1 : conn->thread_prio - 1);
    if (prio == -1) {
        HTTP_SET_ERR(conn, -1001);
        return -1;
    }
    SignalSema(conn->recv_start);
    WaitSema(conn->recv_done);
    ChangeThreadPriority(tid, prio);
    if (conn->io_flags & 0x40) {
        HTTP_SET_ERR(conn, -1016);
        return -1;
    }
    if (conn->abort_flag != 0) {
        conn->io_flags |= 8;
        HTTP_SET_ERR(conn, -1011);
        return -1;
    }
    if (conn->io_flags & 4) {
        sceNetGlueAbort(conn->sock);
        HTTP_SET_ERR(conn, -1005);
        return -1;
    }
    return conn->io_result;
}

int sceHTTPLibSend(HttpIo *conn, void *buf, int len, int timeout, int flags)
{
    int tid;
    int prio;

    if (conn->abort_flag != 0) {
        conn->io_flags |= 8;
        HTTP_SET_ERR(conn, -1011);
        return -1;
    }
    conn->io_buf = buf;
    conn->io_len = len;
    conn->io_flags = flags | (conn->io_flags & 0x10);
    if (timeout != -1) {
        conn->io_timeout = timeout;
        conn->io_alarm = SetTimerAlarm(TimerUSec2BusClock(timeout, 0), salarm_handler, conn);
        if (conn->io_alarm == -1) {
            HTTP_SET_ERR(conn, -1001);
            return -1;
        }
    } else {
        conn->io_alarm = timeout;
    }
    tid = GetThreadId();
    prio = ChangeThreadPriority(tid, conn->thread_prio < 2 ? 1 : conn->thread_prio - 1);
    if (prio == -1) {
        HTTP_SET_ERR(conn, -1001);
        return -1;
    }
    SignalSema(conn->send_start);
    WaitSema(conn->send_done);
    ChangeThreadPriority(tid, prio);
    if (conn->io_flags & 0x40) {
        HTTP_SET_ERR(conn, -1016);
        return -1;
    }
    if (conn->abort_flag != 0) {
        conn->io_flags |= 8;
        HTTP_SET_ERR(conn, -1011);
        return -1;
    }
    if (conn->io_flags & 4) {
        sceNetGlueAbort(conn->sock);
        HTTP_SET_ERR(conn, -1005);
        return -1;
    }
    return conn->io_result;
}
