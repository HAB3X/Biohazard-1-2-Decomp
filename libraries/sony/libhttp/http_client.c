// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -fno-strength-reduce -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > http_client.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): making a client, moving a body in blocks with progress reports,
   doing a request (on a thread of its own when the client asks for that) and reading one line of a response.
   open-bn's Linux build differs here, so these are written from the original code.
   Games: File 1 JP/US + File 2 only. Versions: Japanese. */
#include "http/scehttp_2.h"
#include "nethttp/libhttp_gp.h"
#include "nethttp/libhttp_kernel.h"

int CreateThread(struct ThreadParam *param);
int StartThread(int id, void *arg);
int TerminateThread(int id);
int DeleteThread(int id);
int sceNetGlueThreadInit(int mode);
int sceWrite(int fd, const void *buf, int len);
int sceHTTPLibLaunchThreads(struct sceHTTPClient *conn, int stack, int prio);
int cleanup_response(struct sceHTTPClient *conn, int keep);
int prepare_headers(struct sceHTTPClient *conn, unsigned int *added);
void delete_auto_headers(struct sceHTTPClient *conn, unsigned int added);
void lap_start(struct sceHTTPClient *conn);
int laptime(struct sceHTTPClient *conn);
char *assemble_request(struct sceHTTPClient *conn);
int send_request(struct sceHTTPClient *conn, const char *buf);
int send_body(struct sceHTTPClient *conn, const void *buf, int len);
int read_response(struct sceHTTPClient *conn);
int check_state(struct sceHTTPClient *conn);

/* stack size and priority, once for each of a client's three kinds of thread (sceHTTPSetDefaultThreadValue) */
extern int sceHTTPLibIDV[6];
extern char D_0071A2C8[]; /* the request thread's name */

/* The progress callback runs with the global pointer saved with it. */
#define CALL_PROGRESS(conn, bytes) \
    { \
        GET_GP(gp); \
        SET_GP((conn)->progress_gp); \
        (conn)->progress_cb((conn), (bytes), (conn)->progress_arg); \
        SET_GP(gp); \
    }

/* The request callback runs with the global pointer saved with it. */
#define CALL_REQUEST(conn, result) \
    { \
        GET_GP(gp); \
        SET_GP((conn)->request_gp); \
        (conn)->request_cb((conn), (result), (conn)->request_cb_arg); \
        SET_GP(gp); \
    }

/* Makes a new web connection record with the default settings and its two helper jobs. The lobby's web pages call it
   before each request. Out: the record, or 0 when memory ran out or the jobs could not be made.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
struct sceHTTPClient *sceHTTPCreate(void) {
    /* Step 1. Get cleared memory for the record. */
    struct sceHTTPClient *conn = xcalloc(1, sizeof(struct sceHTTPClient));

    if (conn == 0) {
        return 0;
    }
    /* Step 2. The defaults: no size limit on the reply, blocks of 1,024 bytes, the standard headers switched on, no
       time limits, no connection yet, the GET method. */
    conn->max_body = 0xFFFFFFFF;
    conn->block_size = 1024;
    conn->std_headers = 15;
    conn->http11 = 0;
    conn->connect_timeout = -1;
    conn->timeout = -1;
    conn->transfer_timeout = -1;
    conn->sock = -1;
    conn->out_fd = -1;
    conn->method = 1;
    conn->state = 1;
    /* Step 3. The helper jobs' sizes and priorities, from the library's settings. Then make them; on failure free the
       record. */
    conn->thread_stack = sceHTTPLibIDV[2];
    conn->thread_prio = sceHTTPLibIDV[1];
    conn->request_id = -1;
    conn->open_stack_size = sceHTTPLibIDV[4];
    conn->open_prio = sceHTTPLibIDV[5];
    conn->open_thread = -1;
    if (sceHTTPLibLaunchThreads(conn, sceHTTPLibIDV[0], sceHTTPLibIDV[1]) < 0) {
        xfree(conn);
        return 0;
    }
    /* Step 4. Received pages are written with the file library's write unless the game says otherwise. The caller's
       data base register is saved for that call. Then the default SSL settings. */
    conn->write_fn = (http_write_fn)sceWrite; /* sceWrite takes three arguments and leaves write_arg */
    GET_GP(conn->write_gp);
    sceHTTPSSetDefaultOption(conn);
    return conn;
}

/* Sends the body of a web request a block at a time, reporting progress to the game after each full block of an
   upload. In: `conn`, the connection; `buf`, `len`, the body. Out: the bytes sent; 0 or a negative number when a send
   failed; -1 when the time limit passed.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
int hashed_send(struct sceHTTPClient *conn, const char *buf, int len) {
    int left;
    unsigned int next;
    int n;
    int timeout;
    void *gp;

    /* Step 1. Nothing sent yet. For an upload with a progress function, report 0. */
    conn->sent = 0;
    if (conn->progress_cb != 0 && conn->method == SCE_HTTP_METHOD_PUT) {
        CALL_PROGRESS(conn, 0)
    }
    next = conn->block_size;
    /* Step 2. For each block: work out the time left (none left is a time-out), then send. */
    for (left = len; left > 0;) {
        if (conn->transfer_timeout != -1) {
            timeout = conn->transfer_timeout - laptime(conn);
            if (timeout <= 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_TIMEOUT);
                return -1;
            }
        } else {
            timeout = -1;
        }
        n = sceHTTPLibSend(conn, buf, conn->block_size < left ? conn->block_size : left, timeout, 0);
        if (n <= 0) {
            return n;
        }
        /* Step 3. Count what went, and report progress for each full block passed. */
        left -= n;
        buf += n;
        conn->sent += n;
        while (conn->sent >= next) {
            if (conn->progress_cb != 0 && conn->method == SCE_HTTP_METHOD_PUT) {
                int bytes = conn->sent < next + conn->block_size ? conn->sent : next;

                CALL_PROGRESS(conn, bytes)
            }
            next += conn->block_size;
        }
    }
    return len - left;
}

/* Carries out one web request from start to finish: builds it, sends it with any body, and reads the server's reply.
   If the reply asks for it (a redirect or a login), it goes round again.
   In: `conn`, the connection. Out: 0 when a reply was read, -1 on failure.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
int transaction(struct sceHTTPClient *conn) {
    unsigned int added;
    char *request;
    int result;
    void *gp;

    /* Step 1. Clear the old reply. A request running on its own job must be known to the network layer first. */
    cleanup_response(conn, 0);
    if (conn->request_async != 0 && sceNetGlueThreadInit(0) != 0) {
        HTTP_SET_ERROR(conn, -1016);
        return -1;
    }
    /* Step 2. Add the headers every request needs. */
    prepare_headers(conn, &added);
retry:
    /* Step 3. Start the timer, build the request text and send it. */
    lap_start(conn);
    request = assemble_request(conn);
    if (request == 0) {
        goto fail;
    }
    if (send_request(conn, request) != 0) {
        goto error;
    }
    xfree(request);
    request = 0;
    /* Step 4. For a POST or PUT, send the body. */
    if ((conn->method == SCE_HTTP_METHOD_POST || conn->method == SCE_HTTP_METHOD_PUT) && conn->post_len > 0
        && conn->post_data != 0) {
        if (send_body(conn, conn->post_data, conn->post_len) != 0) {
            goto error;
        }
    }
    /* Step 5. Read the reply. */
    if (read_response(conn) != 0) {
        goto error;
    }
    /* Step 6. Does the reply ask for the request to be made again? If so, go back to step 3. */
    result = check_state(conn);
    if (result == 1) {
        goto retry;
    }
    goto done;
/* A failure frees the request text and gives -1. */
error:
    if (request != 0) {
        xfree(request);
    }
fail:
    result = -1;
done:
    /* Step 7. Take out the headers added in step 2. For a request on its own job, store the result, call the game's
       "finished" function and mark the connection free. */
    delete_auto_headers(conn, added);
    if (conn->request_async != 0) {
        conn->request_result = result;
        if (conn->request_cb != 0) {
            CALL_REQUEST(conn, result)
        }
        conn->redirect_flag = 0;
        conn->abort_flag = 0;
        conn->request_busy = 0;
    }
    return result;
}

/* Starts the client's request: on a new thread running transaction when request_async is set (returns 0), at once
   otherwise (returns transaction's result). -1 on failure.
   @bug: with a null conn, the error is stored through it.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
/* Starts a web request. The lobby's web pages (login, news, rankings) call it once the connection is open and the
   request is set up. It either runs the request on a job of its own and returns at once, or runs it here and returns
   when the reply is in.
   In: `conn`, the connection. Out: 0 when started (or done), -1 on failure; sceHTTPGetClientError says why.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
int sceHTTPRequest(struct sceHTTPClient *conn) {
    struct ThreadParam thread;
    int result;
    void *gp;

    /* Step 1. There must be an open connection. */
    if (conn == 0 || conn->sock == -1) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }
    if (conn->sock_flags & 0x10) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_CONNECT);
        return -1;
    }
    /* match: stored without HTTP_SET_ERROR, whose loop note keeps the -1 above from being used below */
    /* Step 2. Clear the old errors. */
    conn->client_error = 0;
    sceHTTPSClearErrnum(conn);
    /* Step 3. Tidy up the job of an earlier request. If that request is still running, refuse. */
    if (conn->request_id != -1) {
        if (conn->request_busy != 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_BUSY);
            return -1;
        }
        TerminateThread(conn->request_id);
        DeleteThread(conn->request_id);
        xfree(conn->request_stack);
        conn->request_id = -1;
    }
    /* Step 4 (own-job form). Get memory for the job, describe it and make it, then start it with the connection. Any
       failure frees what was made. */
    if (conn->request_async != 0) {
        /* match: result holds the -1 the thread id is compared with and reset to; written as literals, the compiler
           takes StartThread's result for it after the failure test */
        result = -1;
        conn->request_stack = xmalloc(conn->thread_stack);
        if (conn->request_stack == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
            goto fail;
        }
        thread.entry = transaction;
        thread.stack = (void *)(((int)conn->request_stack + 15) & ~15);
        thread.stackSize = conn->thread_stack - 16;
        thread.initPriority = conn->thread_prio;
        thread.gpReg = 0;
        thread.option = (unsigned int)D_0071A2C8;
        conn->request_id = CreateThread(&thread);
        if (conn->request_id == result) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_THREAD);
            goto release;
        }
        if (StartThread(conn->request_id, conn) != result) {
            conn->request_busy = 1;
            return 0;
        }
        /* match: stored without HTTP_SET_ERROR, so that the store fills the next call's delay slot */
        conn->client_error = SCE_HTTP_ERR_THREAD;
        TerminateThread(conn->request_id);
        DeleteThread(conn->request_id);
        conn->request_id = result;
    release:
        xfree(conn->request_stack);
    fail:
        conn->redirect_flag = 0;
        conn->abort_flag = 0;
        return -1;
    }
    /* Step 4 (wait form). Run the request here, call the game's "finished" function, and return the result. */
    result = transaction(conn);
    if (conn->request_cb != 0) {
        CALL_REQUEST(conn, result)
    }
    conn->redirect_flag = 0;
    return result;
}

/* Receives a response line a byte at a time into a buffer that doubles as needed, without its CR and LF. Returns the
   buffer (the caller frees it) with its length in *len, or null.
   @bug: after the buffer grows, p still points into the old one.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
/* Receives one line of the server's reply, a byte at a time, up to the line end. The memory for the line doubles
   whenever it fills. In: `conn`, the connection; `len`, where to put the line's length. Out: the line without its
   line-end characters (the caller frees it), or 0 on failure.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
char *readline(struct sceHTTPClient *conn, int *len) {
    int size = 128;
    char *line;
    char *p;
    int n;
    int r;

    /* Step 1. Start with room for 128 characters. */
    line = xmalloc(128);
    if (line == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        goto fail;
    }
    n = 0;
    p = line;
    /* Step 2. Receive one byte. Nothing, or an error: note why (unless a reason is already set) and give up. */
    for (;;) {
        r = sceHTTPLibRecv(conn, p, 1, -1, 1);
        if (r <= 0) {
            if (conn->client_error == 0) {
                if (r < 0) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_IO);
                } else {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_RESPONSE);
                }
            }
            goto fail;
        }
        /* Step 3. A line feed ends the line; a carriage return before it is dropped too. */
        if (*p == '\n') {
            *p = 0;
            if (n > 0 && *(p - 1) == '\r') {
                *(p - 1) = 0;
                n--;
            }
            goto done;
        }
        /* Step 4. Any other byte is kept. When the room is used up, double it. */
        n++;
        p++;
        if (n >= size) {
            char *grown;

            size <<= 1;
            grown = xrealloc(line, size);
            if (grown == 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                goto fail;
            }
            line = grown;
        }
    }
done:
    *len = n;
    return line;
fail:
    xfree(line);
    *len = 0;
    return 0;
}
