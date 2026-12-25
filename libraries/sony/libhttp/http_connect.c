// cc: ee-gcc2.9-991111-01 -O2 -G0 -mlong32 -fno-strength-reduce -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > http_connect.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): asking a proxy for a tunnel (CONNECT), and opening a client's
   connection on a thread of its own while this one waits, with a kernel alarm for the connect timeout. Written from
   the original code: open-bn's Linux build does this with threads and signals.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include <stdio.h>
#include <string.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/socket.h>
#include "http/scehttp_2.h"
#include "nethttp/libhttp_gp.h"
#include "nethttp/libhttp_kernel.h"

int CreateThread(struct ThreadParam *param);
int StartThread(int id, void *arg);
int TerminateThread(int id);
int DeleteThread(int id);
int CreateSema(struct SemaParam *param);
int WaitSema(int id);
int DeleteSema(int id);
unsigned long TimerUSec2BusClock(unsigned int sec, unsigned int usec);
int SetTimerAlarm(unsigned long clocks, int (*handler)(), void *arg);
int ReleaseTimerAlarm(int id);
int sceNetGlueShutdown(int sock, int how);
void sceNetGlueThreadTerminate(int id);
char *readline(struct sceHTTPClient *conn, int *len);
void open_thread(struct sceHTTPClient *conn);
int calarm_handler(); /* the connect timeout's alarm handler */
extern char D_0071A438[]; /* "%d" */
extern char D_0071A440[]; /* "CONNECT " */
extern char D_0071A450[]; /* ":" */
extern char D_0071A458[]; /* " HTTP/1.0\r\n\r\n" */
extern char D_0071A468[]; /* "HTTP" */
extern char D_0071A470[]; /* "200 " */
extern char D_0071A480[]; /* "libhttp open" */
extern char D_0071A490[]; /* "libhttp c_wait0" */
extern char D_0071A4A0[]; /* "libhttp c_wait1" */

/* Asks a proxy (a go-between computer some networks require) to open a secure channel to the real server, by sending
   it a CONNECT request and reading its answer. open_connection calls it for an "https" address when the player's
   network settings name a proxy. In: `conn`, the connection. Out: 0 when the proxy said "200" (OK), -1
   otherwise, with the connection closed.
   @bug: also returns 0 when reading the headers after the status line fails.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int connect_proxy(struct sceHTTPClient *conn) {
    char port[16];
    int len;
    char *line = 0;
    char *request;
    char *p;
    int n;
    struct sceHTTPParsedURI *uri = conn->uri;

    /* Step 1. Build the CONNECT request with the server's name and port, and send it. A short send counts as a
       failure. */
    sprintf(port, D_0071A438, (unsigned short)uri->port);
    request = sceHTTPLibVStrcat(0, D_0071A440, uri->host, D_0071A450, port, D_0071A458, 0);
    if (request == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        goto release;
    }
    len = strlen(request);
    n = sceHTTPLibSend(conn, request, len, -1, 0);
    xfree(request);
    if (n < 0) {
        goto release;
    }
    if (n != len) {
        if (conn->client_error == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_IO);
        }
        goto release;
    }
    /* Step 2. Read the first line of the answer. It must start with "HTTP" (capitals or not; no slash is tested) and
       carry the status 200. */
    line = readline(conn, &len);
    if (line == 0) {
        goto close;
    }
    if (sceHTTPLibStrcasesub(line, D_0071A468) != 0) {
        goto bad_response;
    }
    p = strchr(line, ' ');
    if (p == 0) {
        goto bad_response;
    }
    if (strncmp(p + 1, D_0071A470, 4) != 0) {
        goto bad_response;
    }
    /* Step 3. Read and throw away the rest of the answer's header lines, up to the empty line. */
    xfree(line);
    do {
        line = readline(conn, &len);
        if (line == 0) {
            return 0;
        }
        xfree(line);
    } while (len > 0);
    return 0;
/* A bad answer or a failed send: note the error, free the line, and close the network connection. */
bad_response:
    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_RESPONSE);
release:
    if (line != 0) {
        xfree(line);
    }
close:
    conn->sock_state = 5;
    sceNetGlueShutdown(conn->sock, 2);
    sceNetGlueThreadTerminate(0);
    conn->sock_state = 1;
    conn->sock = -1;
    return -1;
}

int sceNetGlueThreadInit(int id);
unsigned int sceNetGlueInetAddr(const char *cp);
struct hostent *sceNetGlueGethostbyname(const char *name);
int *__sceNetGlueErrnoLoc(void);
int *__sceNetGlueHErrnoLoc(void);
unsigned short sceNetGlueHtons(unsigned short v);
int sceNetGlueSocket(int family, int type, int protocol);
int sceNetGlueConnect(int s, struct sockaddr_in *name, int len);
int sceHTTPSOpen(struct sceHTTPClient *conn);
extern char D_0071A478[]; /* "HTTPS" */

/* Opens the network connection for a web request: finds the server's number from its name, connects to it, and for an
   "https" address sets up the secure layer. The player sees this as the pause before a lobby page starts to load.
   In: `conn`, the connection. Out: 0 when connected, -1 on failure; the connection's error number says why.
   It runs on its own helper job (open_thread), started by http_open.
   Name: Sony's, from Monster Hunter's symbol list; open-bn's source calls the same steps http_do_open.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpio.c http_do_open, moved onto the net glue (the game's code)
int open_connection(struct sceHTTPClient *conn) {
    struct sockaddr_in sin;
    struct sceHTTPParsedURI *uri;
    struct hostent *hp;
    char *host;
    unsigned int addr;
    int s;
    int i;
    int err;

    /* Step 1. There must be an address. Connect to the proxy when one is set, otherwise to the server itself. */
    if (conn == 0 || conn->uri == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }
    uri = conn->proxy_uri ? conn->proxy_uri : conn->uri;
    conn->sock_flags = 0;
    if (uri == 0 || (host = uri->host) == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }
    /* Step 2. Stop if the game has cancelled. Make this job known to the network layer. */
    if (conn->abort_flag != 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_ABORTED);
        return -1;
    }
    if (sceNetGlueThreadInit(0) != 0) {
        HTTP_SET_ERROR(conn, -1016); /* the net glue thread could not start */
        return -1;
    }
    /* Step 3. Find the server's number. A name already written as a number is used as it is; otherwise it is looked up
       on the network. A failed look-up ends here. */
    addr = sceNetGlueInetAddr(host);
    if (addr != (unsigned int)-1) {
        sin.sin_family = AF_INET;
        sin.sin_addr.s_addr = addr;
    } else {
        conn->sock_state = 2;
        hp = sceNetGlueGethostbyname(host);
        if (hp == 0) {
            conn->sock_state = 1;
            conn->socket_error = *__sceNetGlueErrnoLoc();
            conn->resolve_error = *__sceNetGlueHErrnoLoc();
            if (conn->abort_flag != 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_ABORTED);
            } else {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_RESOLVE);
            }
            return -1;
        }
        conn->sock_state = 1;
        sin.sin_family = hp->h_addrtype;
        memcpy(&sin.sin_addr, *hp->h_addr_list, hp->h_length);
    }
    if (conn->abort_flag != 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_ABORTED);
        return -1;
    }
    /* Step 4. Make a socket (the network's end of one connection) and connect, trying up to five times when the server
       refuses. */
    sin.sin_port = sceNetGlueHtons(uri->port);
    for (i = 0; i < 5; i++) {
        s = sceNetGlueSocket(AF_INET, SOCK_STREAM, 0);
        if (s < 0) {
            conn->socket_error = *__sceNetGlueErrnoLoc();
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_SOCKET);
            return -1;
        }
        conn->sock = s;
        if (conn->abort_flag != 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_ABORTED);
            return -1;
        }
        /* Connected. For an "https" address: ask the proxy for a channel if there is one, then set up the secure
           layer. */
        if (sceNetGlueConnect(s, &sin, sizeof(sin)) == 0) {
            if (conn->abort_flag != 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_ABORTED);
                return -1;
            }
            if (sceHTTPLibStrcasecmp(conn->uri->scheme, D_0071A478) == 0) {
                if (conn->proxy_uri != 0 && connect_proxy(conn) < 0) {
                    goto out;
                }
                if (sceHTTPSOpen(conn) < 0) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_SSL);
                    goto out;
                }
            }
            return 0;
        }
        /* Not connected: close the socket and note the network's error. Only "connection refused" (the network's
           error number 111) is worth another try. */
        conn->sock_state = 5;
        sceNetGlueShutdown(s, 2);
        sceNetGlueThreadTerminate(0);
        err = *__sceNetGlueErrnoLoc();
        conn->sock_state = 1;
        conn->sock = -1;
        conn->socket_error = err;
        if (err != 111) {
            break;
        }
    }
    /* match: stored without HTTP_SET_ERROR (the macro's loop would leave a nop here) */
    /* Step 5. All tries failed, or the secure set-up did: note the error (a cancel takes priority) and close the
       socket. */
    conn->client_error = SCE_HTTP_ERR_CONNECT;
out:
    if (conn->abort_flag != 0) {
        conn->client_error = SCE_HTTP_ERR_ABORTED;
    }
    s = conn->sock;
    if (s != -1) {
        conn->sock_state = 5;
        sceNetGlueShutdown(s, 2);
        conn->sock = -1;
        conn->sock_state = 1;
    }
    return -1;
}

/* Opens a web connection with a time limit. sceHTTPOpen calls it, or runs it as a job of its own. The connecting
   itself runs on a helper job, so this job can give up when the limit passes or the game cancels.
   In: `conn`, the connection. Out: 0 when connected, -1 on failure, time-out or cancel.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int http_open(struct sceHTTPClient *conn) {
    struct ThreadParam thread;
    struct SemaParam sema;
    struct SemaParam *param = &sema; /* match: (for programmers) filled through a pointer, as only that rebuilds the
                                        game's code */
    int result = -1;
    int alarm;
    void *gp;

    /* Step 1. Tidy up the job of an earlier request. */
    if (conn->request_id != -1) {
        TerminateThread(conn->request_id);
        DeleteThread(conn->request_id);
        xfree(conn->request_stack);
        conn->request_id = -1;
    }
    /* Step 2. Get memory for the helper job, describe it and make it. */
    conn->request_stack = xmalloc(conn->thread_stack);
    if (conn->request_stack == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        goto done;
    }
    thread.entry = open_thread;
    thread.stack = (void *)(((int)conn->request_stack + 15) & ~15);
    thread.stackSize = conn->thread_stack - 16;
    thread.initPriority = conn->thread_prio;
    thread.gpReg = 0;
    thread.option = (unsigned int)D_0071A480;
    conn->request_id = CreateThread(&thread);
    if (conn->request_id == -1) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_THREAD);
        goto free_stack;
    }
    /* Step 3. Make two locks: one freed when the connecting has a result, one when the helper job has finished. */
    conn->sock_flags = 0;
    param->initCount = 0;
    param->option = (unsigned int)D_0071A490;
    param->maxCount = 0;
    conn->connect_sema = CreateSema(param);
    if (conn->connect_sema == -1) {
        goto free_stack;
    }
    param->option = (unsigned int)D_0071A4A0;
    conn->connect_done_sema = CreateSema(param);
    if (conn->connect_done_sema == -1) {
        goto delete_sema0;
    }
    /* Step 4. Start the helper job. */
    conn->request_busy = 1;
    if (StartThread(conn->request_id, conn) == -1) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_THREAD);
        conn->request_busy = 0;
        goto delete_sema1;
    }
    /* Step 5. Set an alarm for the time limit, if there is one. */
    if (conn->connect_timeout != -1) {
        conn->connect_alarm_secs = conn->connect_timeout;
        conn->connect_alarm = SetTimerAlarm(TimerUSec2BusClock(conn->connect_timeout, 0), calarm_handler, conn);
        if (conn->connect_alarm == -1) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_THREAD);
            goto kill;
        }
    } else {
        conn->connect_alarm = -1;
    }
    /* Step 6. Sleep until there is a result or the alarm rings. Cancel the alarm. */
    WaitSema(conn->connect_sema);
    result = conn->io_result;
    if (conn->connect_alarm != -1) {
        ReleaseTimerAlarm(conn->connect_alarm);
    }
    /* Step 7. The alarm rang first: cancel the connecting, wait for the helper to finish, and call it a time-out. */
    if (conn->sock_flags & 4) {
        sceHTTPAbort(conn);
        WaitSema(conn->connect_done_sema);
        /* match: here and below stored without HTTP_SET_ERROR, so that the jumps' delay slots take the stores */
        conn->client_error = SCE_HTTP_ERR_TIMEOUT;
        goto failed;
    }
    /* Otherwise wait for the helper to finish. A cancel by the game is a failure too. */
    WaitSema(conn->connect_done_sema);
    if (conn->abort_flag != 0) {
        conn->client_error = SCE_HTTP_ERR_ABORTED;
    failed:
        result = -1;
    }
    /* Step 8. Remove the helper job, the two locks and the job's memory. */
    sceNetGlueThreadTerminate(conn->request_id);
kill:
    TerminateThread(conn->request_id);
    DeleteThread(conn->request_id);
    conn->request_id = -1;
delete_sema1:
    DeleteSema(conn->connect_done_sema);
    conn->connect_done_sema = -1;
delete_sema0:
    DeleteSema(conn->connect_sema);
    conn->connect_sema = -1;
free_stack:
    xfree(conn->request_stack);
/* Step 9. Clear the marks, and tell the game's "opened" function the result if it asked to be told. */
done:
    conn->abort_flag = 0;
    conn->sock_flags = 0;
    if (conn->open_async != 0 && conn->open_cb != 0) {
        GET_GP(gp);
        SET_GP(conn->open_gp);
        conn->open_cb(conn, result, conn->open_cb_arg);
        SET_GP(gp);
    }
    return result;
}
