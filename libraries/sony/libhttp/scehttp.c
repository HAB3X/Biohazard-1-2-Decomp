// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttp.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c). HTTP client library: connections, request building and
   sending, response parsing (status line, headers, Keep-Alive, Content-Length and chunked bodies), redirects, and the
   library tables and settings.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define _ctype_ D_002193E8
#include <ctype.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "http/scehttp_2.h"
#include "nethttp/libhttp_gp.h"

/* the kernel's semaphore parameters (include/kernel.h, which ee-gcc can't take) */
struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

int CreateSema(struct SemaParam *param);

int DeleteSema(int id);

extern int sceHTTPLibIDV[6];

extern int sceHTTPLibCListSema;

extern char D_0071A2E0[];

int sceHTTPLibInitIO(void);

int sceHTTPLibTerminateIO(void);

int sceHTTPLibTerminateMemory(void);

void sceHTTPLibReleaseDateTimer(void);

int sceHTTPLibAbortIO(struct sceHTTPClient *conn);

/* A mark for each of the 256 character codes: 1 for a space, tab or separator (such as : ; , ( ) < > @ = ?), 2 for a
   character allowed in a header name (a header is one "name: value" line of a web message's opening part). */
unsigned char cattr[256] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x02, 0x01, 0x02, 0x02, 0x02, 0x02, 0x02, 0x01, 0x01, 0x02, 0x02, 0x01, 0x02, 0x02, 0x01,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x01, 0x01, 0x01, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x01, 0x02, 0x01, 0x02, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

long laptime(struct sceHTTPClient *conn);

/* Says whether a text is a proper web header name: not empty, and made only of the characters allowed in one.
   process_header asks it for each header line of a reply. Out: 1 when it is.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_is_token
int istoken(const char *p) {
    char c;

    if (p == 0) {
        return 0;
    }
    c = *p;
    if (c == 0) {
        return 0;
    }
    /* Every character must carry the "allowed in a name" mark (2) in the cattr table above. */
    while (c != 0) {
        if (!(cattr[c] & 2)) {
            return 0;
        }
        p++;
        c = *p;
    }
    return 1;
}

/* Moves past a word in a web header: steps over the characters allowed in a header word and stops at the first that is
   not. In: `p`, the text. Out: where it stopped.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c sceHTTPLibSkipToken
char *sceHTTPLibSkipToken(char *p) {
    char c;

    if (p == 0) {
        return 0;
    }
    c = *p;
    while (c != 0) {
        if (!(cattr[c] & 2)) {
            return p;
        }
        p++;
        c = *p;
    }
    return p;
}

/* Moves past spaces and tabs. In: `p`, the text. Out: the first character that is neither.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c sceHTTPLibSkipWS
char *sceHTTPLibSkipWS(char *p) {
    char *q = p;
    int c;
    int isws;

    for (;;) {
        c = *q;
        if (c == 0) {
            break;
        }
        isws = (c == ' ' || c == '\t');
        if (!isws) {
            break;
        }
        q++;
    }
    return q;
}

extern char D_0071A060[];

extern char D_0071A070[];

extern char D_0071A088[];

extern char D_0071A0A0[];

extern char D_0071A0C8[];

extern char D_0071A0E0[];

extern char D_0071A0F0[];

extern char D_0071A120[];

extern char D_0071A158[];

/* Removes from a request the headers the library added by itself, so that the next request starts clean. transaction
   calls it after each request. In: `conn`; `mask`, one on-off value (bit) for each header that prepare_headers added:
   0x01 Host, 0x02 Accept, 0x04 Accept-Charset, 0x08 Pragma with Cache-Control, 0x10 User-Agent, 0x20 Content-Type,
   0x40 Content-Length, 0x80 Accept-Encoding.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_del_std_headers
void delete_auto_headers(struct sceHTTPClient *conn, unsigned int mask) {
    if (mask & 0x01) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A060 /* "HOST" */);
    }
    if (mask & 0x02) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A070 /* "Accept" */);
    }
    if (mask & 0x04) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A0A0 /* "Accept-Charset" */);
    }
    if (mask & 0x80) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A088 /* "Accept-Encoding" */);
    }
    if (mask & 0x08) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A0C8 /* "Pragma" */);
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A0E0 /* "Cache-Control" */);
    }
    if (mask & 0x10) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A0F0 /* "User-Agent" */);
    }
    if (mask & 0x20) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A120 /* "Content-Type" */);
    }
    if (mask & 0x40) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A158 /* "Content-Length" */);
    }
}

/* Sends the text of a web request (its first line and headers) to the server, within what is left of the connection's
   time limit (in seconds). transaction calls it for each request. In: `conn`; `buf`, the text. Out: 0 when all of it
   went, -1 on error or time-out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_send_string
#line 476

int send_request(struct sceHTTPClient *conn, const char *buf) {
    int len = strlen(buf);
    int remaining;
    int r;

    /* Step 1. Work out the time left. None: it is a time-out. */
    if (conn->timeout != -1) {
        remaining = conn->timeout - laptime(conn);
        if (remaining <= 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_TIMEOUT);
            return -1;
        }
    } else {
        remaining = -1;
    }
    /* Step 2. Send. Anything less than the whole text is an error. */
    r = sceHTTPLibSend(conn, buf, len, remaining, 0);
    if (r < 0) {
        return r;
    }
    if (r == len) {
        return 0;
    }
    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_IO);
    return -1;
}

int hashed_send(struct sceHTTPClient *conn, const void *buf, int len);

/* Sends the body of a web request, such as a filled-in login form, to the server. In: `conn`; `buf`, `len`, the body.
   Out: 0 when all of it went, -1 on error or time-out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_send_block
#line 555

int send_body(struct sceHTTPClient *conn, const void *buf, int len) {
    int remaining;
    int r;

    /* With a block size set, send block by block (with progress reports). Otherwise send in one go within the time
       left. */
    if (conn->block_size != -1) {
        r = hashed_send(conn, buf, len);
    } else {
        if (conn->transfer_timeout != -1) {
            remaining = conn->transfer_timeout - laptime(conn);
            if (remaining <= 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_TIMEOUT);
                return -1;
            }
        } else {
            remaining = -1;
        }
        conn->sent = 0;
        r = sceHTTPLibSend(conn, buf, len, remaining, 0);
        if (r > 0) {
            conn->sent = r;
        }
    }
    /* Anything less than the whole body is an error. */
    if (r < 0) {
        return r;
    }
    if (r == len) {
        return 0;
    }
    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_IO);
    return -1;
}

extern char D_0071A190[];

extern char D_0071A1D0[];

extern char D_0071A1E8[];

/* Takes in one line of the server's reply. read_headers calls it for each line. The first line gives the protocol
   version (HTTP/1.0 or HTTP/1.1, the edition of the web's rules the server follows) and the status number (200 for
   "OK", 404 for "not found"); each later line is a "name: value" header.
   In: `conn`; `line`, `len`, the line; `status_line`, 1 for the first line. Out: 0 when taken in; a negative number
   for a line that does not have the right form, or when memory ran out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_parse_resp_line
#line 647

int process_header(struct sceHTTPClient *conn, char *line, unsigned int len, int status_line) {
    char *buf;
    const char *fmt;
    char *p;
    char *q;
    int blank;
    int major;
    int minor;
    int status;
    char *value;
    struct sceHTTPHeaderList *node;

    /* The first line: read the two version numbers, the status number and the words after it. A line that starts
       "HTTPS" is read in the same way and noted. */
    if (status_line) {
        fmt = D_0071A1D0 /* "HTTP/%d.%d %d %s" */;
        buf = xmalloc(len);
        if (sceHTTPLibStrcasesub(line, D_0071A190 /* "HTTPS" */) == 0) {
            conn->response.https = 1;
            fmt = D_0071A1E8 /* "HTTPS/%d.%d %d %s" */;
        }
        if (buf == 0) {
            goto no_mem;
        }
        if (sscanf(line, fmt, &major, &minor, &status, buf) != 4) {
            xfree(buf);
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            return -2;
        no_mem:
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
            return -2;
        }
        conn->response.version_major = major;
        conn->response.version_minor = minor;
        conn->response.status_code = status;
        conn->response.reason = buf;
        return 0;
    }

    /* A header line: split it at the colon. The name must be a proper header name; spaces after the colon are
       skipped. @bug: the loop below is there to drop spaces before the colon, but it starts on the colon itself
       (already 0) and stops at once, so a name followed by spaces fails the name check and the reply is refused. */
    p = strchr(line, ':');
    if (p == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }
    *p = 0;
    q = p;
    while (line < q) {
        blank = (*q == ' ' || *q == '\t');
        if (!blank) {
            break;
        }
        *q = 0;
        q--;
    }
    if (!istoken(line)) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }
    value = sceHTTPLibSkipWS(p + 1);
    /* Add the header to the reply's list. */
    node = sceHTTPAddHeaderList(conn->response.headers, line, value);
    if (node == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        return -1;
    }
    if (conn->response.headers == 0) {
        conn->response.headers = node;
    }
    return 0;
}

extern const char crlf[3];
int io_interrupted(struct sceHTTPClient *conn);
int getline(char **pbuf, int len, const char *data, int datalen, int *consumed, int cont);

/* Reads the first line and all the header lines of the server's reply, receiving more data from the network whenever
   it runs out. read_response calls it first for each reply. A line that starts with a space carries on the header
   before it.
   In: `conn`; `buf`, `bufsize`, the receive area; `avail`, how much unread data it already holds; `pdata`, `pline`,
   `plinelen`, where to report what is left over after the headers; `status_line`, 1 when the first line has not been
   read yet. Out: the size of the last receive, or -1 on failure.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_read_header_lines
int read_headers(struct sceHTTPClient *conn, char *buf, int bufsize, int avail, char **pdata, char **pline,
                 int *plinelen, int status_line) {
    char *line;
    char *data;
    char *nv;
    struct sceHTTPHeaderList *node;
    struct sceHTTPHeaderList *p;
    int consumed;
    int cont;
    int rc;
    char cr;
    int len;
    int n;
    int r;
    int tmo;
    int blank;

    len = 0;
    n = avail;
    cont = 0;
    rc = 0;
    line = 0;
    cr = crlf[0];

    /* Step 1. If no unread data is left, receive more, within the time left. No more data coming ends the loop. */
    for (;;) {
        if (avail == 0) {
            data = buf;
            if (conn->timeout != -1) {
                tmo = conn->timeout - laptime(conn);
                if (tmo <= 0) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_TIMEOUT);
                    goto free_line;
                }
            } else {
                tmo = -1;
            }
            n = sceHTTPLibRecv(conn, buf, bufsize, tmo, 1);
            if (n <= 0) {
                break;
            }
            avail = n;
        } else {
            data = *pdata;
        }
        /* Step 2. Take whole lines out of the data one at a time. */
        while ((r = getline(&line, len, data, avail, &consumed, cont)) == 1) {
            len += consumed;
            if (status_line != 0) {
                goto parse;
            }
            /* A line that starts with a space or tab is joined onto the last header's value. */
            blank = (line[0] == ' ' || line[0] == '\t');
            if (!blank) {
                goto parse;
            }
            p = conn->response.headers;
            if (p == 0) {
                node = 0;
            } else {
                while (p->next != 0) {
                    p = p->next;
                }
                node = p;
            }
            if (node != 0) {
                nv = sceHTTPLibStrcatsave(node->value, line);
                if (nv == 0) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                    goto free_line;
                }
                node->value = nv;
            }
            goto after;
        /* Any other line is a new header (or the first line): take it in. */
        parse:
            rc = process_header(conn, line, len, status_line);
        after:
            if (rc < 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
                goto free_line;
            }
            status_line = 0;
            xfree(line);
            line = 0;
            len = 0;
            data += consumed;
            avail -= consumed;
        }
        /* Step 3. An empty line ends the headers. */
        if (r == 2) {
            xfree(line);
            line = 0;
            data += consumed;
            break;
        }
        /* The line reader (getline, which takes one line out of the data) answers 1 for a whole line, 2 for the empty
           line, 3 for a line cut off by the end of the data. Any other answer is a lack of memory. A cut-off line:
           keep the piece and receive more. */
        if (r != 3) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
            goto free_line;
        }
        avail = 0;
        cont = (buf[n - 1] == cr);
        len += consumed;
    }
    /* Step 4. No status number was ever read: the reply is not a web reply. */
    if (conn->response.status_code == 0) {
        if (io_interrupted(conn) == 0 && conn->client_error == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        }
        goto free_line;
    }
    /* Step 5. Report where the reply's body starts. */
    *pdata = data;
    *pline = line;
    *plinelen = len;
    return n;
free_line:
    if (line != 0) {
        xfree(line);
    }
    *pdata = data;
    *pline = 0;
    *plinelen = 0;
    return -1;
}

extern char D_0071A260[];

extern char D_0071A268[];

/* Reads the server's "Keep-Alive" header, which says how long it will hold the connection open (`timeout`, in seconds)
   and for how many more requests (`max`). In: `value`, the header's text, such as "timeout=5, max=100"; `out_timeout`,
   `out_max`, where to put the two numbers (0 for one that is not given). Out: 0 when read, -1 when the text does not
   have the right form.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_parse_keepalive
int parse_keep_alive(char *value, int *out_timeout, int *out_max) {
    char *tok;
    char *end;
    char *next;
    char save;
    int max;
    int timeout;

    /* Step 1. An empty header is an error. */
    if (value == 0) {
        goto bad;
    }
    if (*value == 0) {
        goto bad;
    }
    max = 0;
    timeout = 0;
    end = value + strlen(value);
    /* Step 2. For each item between commas: pick out its name, and note where the next item starts. */
    while (*value != 0) {
        value = sceHTTPLibSkipWS(value);
        tok = sceHTTPLibSkipToken(value);
        if (tok == value) {
            goto bad;
        }
        if (tok == 0) {
            goto bad;
        }
        save = *tok;
        *tok = 0;
        next = strchr(tok + 1, ',');
        if (next == 0) {
            next = end;
        }
        /* "timeout": an equals sign must follow, then digits only. */
        if (sceHTTPLibStrcasecmp(value, D_0071A260 /* "timeout" */) == 0 && timeout == 0) {
            *tok = save;
            value = sceHTTPLibSkipWS(tok);
            if (*value != '=') {
                goto bad;
            }
            value = sceHTTPLibSkipWS(value + 1);
            tok = sceHTTPLibSkipToken(value);
            if (tok == 0) {
                goto bad;
            }
            save = *tok;
            *tok = 0;
            while (isdigit(*value)) {
                timeout = timeout * 10 + *value++ - '0';
            }
            if (*value != 0) {
                goto bad;
            }
            *tok = save;
        /* "max": the same. */
        } else if (sceHTTPLibStrcasecmp(value, D_0071A268 /* "max" */) == 0 && max == 0) {
            *tok = save;
            value = sceHTTPLibSkipWS(tok);
            if (*value != '=') {
                goto bad;
            }
            value = sceHTTPLibSkipWS(value + 1);
            tok = sceHTTPLibSkipToken(value);
            if (tok == 0) {
                goto bad;
            }
            save = *tok;
            *tok = 0;
            while (isdigit(*value)) {
                max = max * 10 + *value++ - '0';
            }
            if (*value != 0) {
                goto bad;
            }
            *tok = save;
        }
        /* Step 3. Move to the next item. */
        value = next + (*next == ',');
    }
    *out_timeout = timeout;
    *out_max = max;
    return 0;
bad:
    return -1;
}

/* The progress callback runs with the global pointer saved with it. */
#define CALL_PROGRESS(conn, bytes) \
    { \
        GET_GP(gp); \
        SET_GP((conn)->progress_gp); \
        (conn)->progress_cb((conn), (bytes), (conn)->progress_arg); \
        SET_GP(gp); \
    }

/* Tells the game how much of the reply has arrived, once for each block boundary the total has passed. The lobby can
   use it to draw a loading bar. Uploads report their own progress elsewhere. In: `conn`; `pnext`, the next boundary to
   report, moved on here.
   Name: from open-bn, the published source of Sony's BB Navigator, which has the same function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_notify_progress (with the global pointer switch of the PS2 library)
static __inline__ void http_notify_progress(struct sceHTTPClient *conn, long long *pnext) {
    struct sceHTTPResponse *y = &conn->response;
    long long next = *pnext;
    void *gp;

    if (conn->block_size != -1) {
        while (y->length >= next) {
            if (conn->progress_cb != 0 && conn->method != SCE_HTTP_METHOD_PUT) {
                long long done;

                if (y->length < next + conn->block_size) {
                    done = y->length;
                } else {
                    done = next;
                }
                CALL_PROGRESS(conn, done)
            }
            next += conn->block_size;
        }
        *pnext = next;
    }
}

/* Receives part of the body of the server's reply, a block at a time, within the time limit, reporting progress to the
   game after each block. read_response calls it for the body. In: `conn`; `buf`, `len`, where to put the data and
   how much; `flags`, 1 to take whatever one receive brings, 0 to wait for the full amount; `pnext`, the next progress
   boundary. Out: the bytes received (fewer when the server closed the connection or time ran out), or a negative
   number on error.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_recv_progress
int hashed_recv(struct sceHTTPClient *conn, void *buf, int len, int flags, long long *pnext) {
    struct sceHTTPResponse *x = &conn->response;
    int remaining = len;
    int timeout;
    int n;
    int r;

    for (;;) {
        if (remaining <= 0) {
            break;
        }
        /* Step 1. Work out the time left. None: mark the reply as timed out and stop. */
        if (conn->transfer_timeout != -1) {
            timeout = conn->transfer_timeout - laptime(conn);
            if (timeout <= 0) {
                x->timed_out = 1;
                break;
            }
        } else {
            timeout = -1;
        }
        /* Step 2. Receive one block, or what is left if that is less. */
        n = remaining;
        if (conn->block_size != -1) {
            n = conn->block_size < remaining ? conn->block_size : remaining;
        }
        r = sceHTTPLibRecv(conn, buf, n, timeout, flags);
        if (r < 0) {
            return r;
        }
        if (r == 0) {
            break;
        }
        /* Step 3. Count it and report progress. */
        remaining -= r;
        buf = (char *)buf + r;
        x->length += r;
        http_notify_progress(conn, pnext);
    }
    return len - remaining;
}

extern char D_0071A170[];
extern char D_0071A180[];
extern char D_0071A270[];
extern char D_0071A278[];
extern char D_0071A288[];
extern char D_0071A2A0[];
extern const char crlf[3];
int read_headers(struct sceHTTPClient *conn, char *buf, int bufsize, int avail, char **pdata, char **pline,
                 int *plinelen, int status_line);
int io_interrupted(struct sceHTTPClient *conn);
int io_aborted(struct sceHTTPClient *conn);
void lap_start(struct sceHTTPClient *conn);
int must_without_content(struct sceHTTPClient *conn);
long long get_content_length(struct sceHTTPClient *conn);
struct sceHTTPHeaderList *search(struct sceHTTPHeaderList *list, const char *name);
int parse_keep_alive(char *value, int *out_timeout, int *out_max);
int getline(char **pbuf, int len, const char *data, int datalen, int *consumed, int cont);
long long sceHTTPLibGetTime(void);

/* The PS2 library calls write_fn and chunk_cb with their saved global pointer. */
#define WRITE_FN(conn, fd, buf, len) \
    ({ \
        void *gp; \
        int r_; \
        const void *b_ = (buf); \
        http_write_fn f_ = (conn)->write_fn; \
        GET_GP(gp); \
        SET_GP((conn)->write_gp); \
        r_ = f_((fd), b_, (len), (conn)->write_arg); \
        SET_GP(gp); \
        r_; \
    })
#define CHUNK_CB(conn, data, len) \
    { \
        void *gp; \
        GET_GP(gp); \
        SET_GP((conn)->chunk_gp); \
        (conn)->chunk_cb((conn), (data), (len), (conn)->chunk_arg); \
        SET_GP(gp); \
    }

/* Says whether a character is a hexadecimal digit (counting in sixteens: 0-9, then A-F or a-f for 10 to 15).
   Name: from open-bn, the published source of Sony's BB Navigator, which has the same function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static __inline__ int http_is_xdigit(unsigned char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f');
}

/* Gives the value, 0 to 15, of a hexadecimal digit, or -1 when the character is not one.
   Name: from open-bn, the published source of Sony's BB Navigator, which has the same function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static __inline__ int http_xdigit_val(unsigned char c) {
    int v;

    if (c >= '0' && c <= '9') {
        v = c - '0';
    } else if (c >= 'A' && c <= 'F') {
        v = c - 'A' + 10;
    } else if (c >= 'a' && c <= 'f') {
        v = c - 'a' + 10;
    } else {
        v = -1;
    }
    return v;
}
/* Reads the server's whole reply to a web request: the first line and headers, then the body. The body goes into
   memory, or straight to a file or to the game's own function when the game asked for that. This is the stretch the
   player sees as a lobby page loading.
   A body comes in one of three forms: a stated length; "chunked", in pieces that each begin with their own length; or
   no length at all, ending when the server closes the connection.
   In: `conn`, the connection. Out: 0 when the reply was read, -1 on error, time-out or cancel.
   transaction calls it after each request is sent.
   Step map:
   1 set up; 2 headers; 3 how long the server keeps the connection;
   4 is there a body; 5 which form; 6 a body of stated or unknown length;
   7 a chunked body; 8 the rest of an unchunked body; 9 finish.
   Code note (for programmers): the two read_headers failures clean up and return in place instead of jumping to
   `fail`; only that spelling rebuilds the game's code (proof in api-run/rewrite/reports/nm-3.md and fb-net.md).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_read_response
int read_response(struct sceHTTPClient *conn) {
    char *data;
    char *line;
    int linelen;
    int ka_timeout;
    int ka_max;
    long long next;
    int consumed;
    char *buf;
    char *body;
    struct sceHTTPResponse *resp;
    int bufsize;
    unsigned int body_len;
    long long clen;
    int chunked;
    int fd;
    long long remaining;
    struct sceHTTPHeaderList *h;
    unsigned int alloc;
    unsigned int size;
    unsigned int space;
    char *chunk;
    char *nb;
    char *p;
    int avail;
    int rc;
    int rc2;
    int cont;
    int tmo;

    /* Step 1. Get a receive area: the connection's block size, at least 512 bytes and at most 32,768. */
    next = 0;
    chunked = 0;
    bufsize = conn->block_size > 511 ? conn->block_size : 512;
    resp = &conn->response;
    if (bufsize > 0x8000) {
        bufsize = 0x8000;
    }
    fd = conn->out_fd;
    buf = (char *)xmalloc(bufsize);
    if (buf == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        return -1;
    }
    /* Step 2. Read the first line and the headers. A cancel or time-out during them ends here. */
    rc = read_headers(conn, buf, bufsize, 0, &data, &line, &linelen, 1);
    if (rc < 0) {
        xfree(buf);
        sceHTTPCleanUpResponse(conn);
        return -1;
    }
    if (io_interrupted(conn)) {
        if (line != 0) {
            xfree(line);
        }
        xfree(buf);
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_ABORTED);
        return -1;
    }
    /* Data left over in a form the headers reader could not use is kept as the body. */
    if (line != 0) {
        remaining = 0;
        body = line;
        body_len = linelen;
        clen = remaining;
        goto done;
    }
    /* Step 3. Stamp the reply with the time. Then see how long the server will keep the connection: "close" marks it
       to be closed; "keep-alive" reads the server's limits. With no word, it stays open without limit only when both
       the game's setting and the server's reply are HTTP/1.1 (conn->http11 is 1, version 1.1). */
    resp->date = sceHTTPLibGetTime();
    conn->ka_timeout = 0;
    conn->ka_max = 0;
    h = search(resp->headers, D_0071A170 /* "Connection" */);
    if (h != 0) {
        if (sceHTTPLibStrcasecmp(h->value, D_0071A270 /* "close" */) == 0) {
            conn->sock_flags |= 0x10;
        } else if (sceHTTPLibStrcasecmp(h->value, D_0071A278 /* "keep-alive" */) == 0) {
            h = search(resp->headers, D_0071A180 /* "Keep-Alive" */);
            if (h == 0) {
                goto ka_default;
            }
            if (parse_keep_alive(h->value, &ka_timeout, &ka_max) == 0) {
                conn->ka_timeout = ka_timeout;
                conn->ka_max = ka_max;
            }
        }
    } else if (conn->http11 == 1 && resp->version_major == 1 && resp->version_minor == 1) {
ka_default:
        conn->ka_timeout = -1;
        conn->ka_max = -1;
    }
    /* Step 4. Some replies have no body: the answer to a HEAD request, certain status numbers, and a stated length of
       0. */
    if (conn->method == SCE_HTTP_METHOD_HEAD) {
        goto out;
    }
    if (must_without_content(conn)) {
        goto out;
    }
    clen = get_content_length(conn);
    if (clen == 0) {
        goto out;
    }
/* Step 5. A "Transfer-Encoding: chunked" header says the body comes in pieces.
   @bug: a Transfer-Encoding header with any other value jumps back to te:, which looks the same header up again from
   the start, finds it again, and so on for ever: the game freezes on such a reply. */
te:
    h = search(resp->headers, D_0071A288 /* "Transfer-Encoding" */);
    if (h != 0) {
        if (sceHTTPLibStrcasecmp(h->value, D_0071A2A0 /* "chunked" */) != 0) {
            goto te;
        }
        chunked = 1;
        clen = 0;
    }
    /* When the body goes to a file, a stated length over the game's size limit is refused. (A body kept in memory
       is not checked here.) */
    if (fd != -1 && clen > (unsigned int)conn->max_body) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        goto fail;
    }
    /* Start the timer for the body and report progress of 0. */
    lap_start(conn);
    body_len = 0;
    resp->content_length = chunked == 0 ? clen : -1;
    resp->length = body_len;
    http_notify_progress(conn, &next);
    body = 0;
    /* The receive area may already hold the start of the body, which arrived with the headers. */
    alloc = clen > 0 ? clen : bufsize;
    avail = rc - (data - buf);
    /* Step 6. Not chunked. Get memory for the body, unless it goes to a file. */
    if (chunked == 0) {
        if (fd == -1) {
            body = (char *)xmalloc(alloc);
            if (body == 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                goto fail;
            }
        } else {
            body = 0;
        }
        /* The whole body already arrived with the headers: store it and finish. */
        if (clen > 0 && avail >= clen) {
            body_len = clen;
            if (fd != -1) {
                if (body_len != WRITE_FN(conn, fd, data, clen)) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_WRITE);
                    goto fail;
                }
            } else {
                memcpy(body, data, clen);
            }
            remaining = clen - avail;
            goto done;
        }
        /* Part of it arrived: store that part. */
        if (avail > 0) {
            body_len = avail;
            resp->length = body_len;
            http_notify_progress(conn, &next);
            if (fd != -1) {
                if (avail != WRITE_FN(conn, fd, data, avail)) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_WRITE);
                    goto fail;
                }
            } else {
                memcpy(body, data, avail);
            }
        }
        /* Work out how much is still to come: the stated length, or up to the size limit, or unknown (-1). */
        if (conn->max_body != -1) {
            remaining = clen > 0 ? clen : (unsigned int)conn->max_body;
            remaining -= avail;
        } else if (clen > 0) {
            remaining = clen - avail;
        } else {
            remaining = -1;
        }
    } else {
        /* Step 7. Chunked. For each piece, first read the line that gives its size, receiving more data whenever the
           line is cut off. */
        remaining = 0;
next_chunk:
        line = 0;
        cont = 0;
        linelen = 0;
        for (;;) {
            if (avail > 0) {
                rc2 = getline(&line, linelen, data, avail, &consumed, cont);
                if (rc2 == 1) {
                    linelen += consumed;
                    data += consumed;
                    break;
                }
                if (rc2 == 2) {
                    goto line_fail;
                }
                if (rc2 != 3) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                    goto fail;
                }
                cont = data[avail] == crlf[0];
                linelen += consumed;
            }
            data = buf;
            if (conn->timeout != -1) {
                tmo = conn->timeout - laptime(conn);
                if (tmo <= 0) {
                    if (line != 0) {
                        xfree(line);
                    }
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_TIMEOUT);
                    goto fail;
                }
            } else {
                tmo = -1;
            }
            rc = sceHTTPLibRecv(conn, buf, bufsize, tmo, 1);
            avail = rc;
            if (rc <= 0) {
                if (line != 0) {
                    xfree(line);
                }
                goto fail;
            }
        }
        avail -= consumed;
        /* The size is a hexadecimal number; anything after a ";" is ignored. */
        p = strchr(line, ';');
        if (p != 0) {
            *p = 0;
        }
        p = sceHTTPLibSkipWS(line);
        /* A size of 0 ends the body. Trailing header lines may follow: read them. */
        if (*p == '0') {
            xfree(line);
            rc = read_headers(conn, buf, bufsize, avail, &data, &line, &linelen, 0);
            if (rc < 0) {
                xfree(buf);
                sceHTTPCleanUpResponse(conn);
                return -1;
            }
            if (io_interrupted(conn)) {
                if (line != 0) {
                    xfree(line);
                }
                xfree(buf);
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_ABORTED);
                return -1;
            }
            line = 0;
            goto done;
        }
        size = 0;
        while (http_is_xdigit(*p)) {
            size = size * 16 + http_xdigit_val(*p++);
        }
        xfree(line);
        line = 0;
        if (size == 0) {
            resp->timed_out = 1;
            goto done;
        }
        /* A piece that would take the body over the size limit stops the reading. */
        if ((unsigned int)conn->max_body < body_len + size && conn->max_body != -1) {
            goto too_big;
        }
        /* Get the piece: from the data in hand, or by receiving the rest of it. */
        chunk = (char *)xmalloc(size + 2);
        if (chunk == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
            goto fail;
        }
        if (avail < size + 2) {
            if (avail > 0) {
                memcpy(chunk, data, avail);
            }
            rc = hashed_recv(conn, chunk + avail, size + 2 - avail, 0, &next);
            if (resp->timed_out) {
                goto done;
            }
            avail = 0;
            data = buf;
            if (rc <= 0) {
                xfree(chunk);
                if (io_interrupted(conn)) {
too_big:
                    resp->timed_out = 1;
                }
                goto done;
            }
        } else {
            avail -= size + 2;
            memcpy(chunk, data, size + 2);
            data += size + 2;
        }
        /* Hand the piece to the game's function if it set one; otherwise add it to the body in memory, or write it to
           the file. Then go on to the next piece. */
        if (conn->chunk_cb != 0) {
            CHUNK_CB(conn, chunk, size)
            goto next_chunk;
        }
        if (fd == -1) {
            if (body_len == 0) {
                body = (char *)xmalloc(size);
            } else {
                nb = (char *)xrealloc(body, body_len + size);
                if (nb == 0) {
                    resp->timed_out = 1;
                    goto done;
                }
                body = nb;
            }
            memcpy(body + body_len, chunk, size);
            body_len += size;
            resp->length = body_len;
            http_notify_progress(conn, &next);
        } else {
            if (size != WRITE_FN(conn, fd, chunk, size)) {
                xfree(chunk);
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_WRITE);
                goto fail;
            }
            body_len += size;
            resp->length = body_len;
            http_notify_progress(conn, &next);
        }
        xfree(chunk);
        goto next_chunk;
    }
    /* Step 8. Not chunked: receive until the stated length is reached or the server closes the connection. */
    while (remaining > 0 || remaining == -1) {
        space = remaining != -1 && remaining < bufsize - avail ? remaining : bufsize - avail;
        rc = hashed_recv(conn, buf, space, 1, &next);
        if (resp->timed_out) {
            break;
        }
        avail = 0;
        if (rc <= 0) {
            break;
        }
        /* The body's memory is full. With a stated length, store what fits and stop. Without one, double the memory. */
        if (alloc < body_len + rc) {
            space = alloc - body_len;
            if (clen > 0) {
                if (fd != -1) {
                    if (space != WRITE_FN(conn, fd, buf, space)) {
                        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_WRITE);
                        goto fail;
                    }
                } else {
                    memcpy(body + body_len, buf, space);
                }
                if (remaining != -1) {
                    remaining -= rc;
                }
                break;
            }
            alloc *= 2;
            if (fd == -1) {
                nb = (char *)xrealloc(body, alloc);
                if (nb == 0) {
                    memcpy(body + body_len, buf, space);
                    if (remaining != -1) {
                        remaining -= rc;
                    }
                    break;
                }
                body = nb;
            }
        }
        /* Store what arrived (file or memory), count it and report progress. */
        if (fd != -1) {
            if (rc != WRITE_FN(conn, fd, buf, rc)) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_WRITE);
                goto fail;
            }
        } else {
            memcpy(body + body_len, buf, rc);
        }
        body_len += rc;
        resp->length = body_len;
        http_notify_progress(conn, &next);
        if (remaining != -1) {
            remaining -= rc;
        }
    }
    /* A cancel or time-out is noted. */
    if (io_interrupted(conn)) {
        resp->timed_out = 1;
    }
/* Step 9. A body shorter than its stated length is an error. */
done:
    if (clen > 0 && remaining > 0 && rc >= 0 && resp->timed_out == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_LENGTH);
        rc = -1;
    }
    if (remaining < -1) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_LENGTH);
        rc = -1;
    }
    /* Hand the body to the reply record and make the last progress report. */
    resp->body = body;
    resp->length = body_len;
    http_notify_progress(conn, &next);
out:
    /* Free the receive area. A reply marked as timed out returns the right error: cancelled or timed out. */
    xfree(buf);
    if (resp->timed_out) {
        if (io_aborted(conn)) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_ABORTED);
        } else {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_TIMEOUT);
        }
        return -1;
    }
    return rc < 0 ? -1 : 0;
/* A failure frees everything read so far. */
line_fail:
    xfree(line);
fail:
    xfree(buf);
    sceHTTPCleanUpResponse(conn);
    return -1;
}

/* Sets the memory size (in bytes) and the priority that every new web connection's helper jobs will get. No code in
   the game calls it; it comes with the library. In: `stack_size`; `prio`, 1 to 127 (lower numbers run first). Out:
   0, or -1 for a priority out of range.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c sceHTTPSetDefaultThreadValue
int sceHTTPSetDefaultThreadValue(int stack_size, int prio) {
    if ((unsigned int)(prio - 1) >= 127) {
        return -1;
    }
    /* The table holds three pairs, one for each kind of helper job; all three get the same values. */
    sceHTTPLibIDV[0] = stack_size;
    sceHTTPLibIDV[1] = prio;
    sceHTTPLibIDV[2] = stack_size;
    sceHTTPLibIDV[3] = prio;
    sceHTTPLibIDV[4] = stack_size;
    sceHTTPLibIDV[5] = prio;
    return 0;
}

/* Cancels a request that was started on a job of its own. No code in the game calls it (the lobby's web browser
   uses sceHTTPAbort). In: `conn`. Out: 0, or -1 when the connection is set to wait for its requests.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c sceHTTPAbortRequest
int sceHTTPAbortRequest(struct sceHTTPClient *conn) {
    if (conn->request_async == 0) {
        /* -1004: the error for a connection that does not run its requests on a job of their own. */
        HTTP_SET_ERROR(conn, -1004); /* SCE_HTTP_ERR_INVALID */
        return -1;
    }
    /* Raise the "cancelled" mark and break off the send or receive in progress. */
    conn->abort_flag = 1;
    if (conn->request_id != -1) {
        sceHTTPLibAbortIO(conn);
    }
    return 0;
}

/* Says how many bytes have moved so far, for a progress display: bytes sent for an upload (PUT), bytes of the reply
   received otherwise.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c sceHTTPGetTransferedBytes
long long sceHTTPGetTransferedBytes(struct sceHTTPClient *conn) {
    if (conn->method == SCE_HTTP_METHOD_PUT) {
        return conn->sent;
    }
    return conn->response.length;
}

/* Says how many bytes of a POST request's body (a form being sent) have gone so far, for a progress display. No code
   in the game calls it; it comes with the library. Out: the count, or 4294967295 when the request is not a POST. The
   code writes -1 there, but the count has no minus sign, so -1 comes back as the largest count it can hold
   (0xFFFFFFFF).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c sceHTTPGetPostedBytes
long long sceHTTPGetPostedBytes(struct sceHTTPClient *conn) {
    if (conn->method == SCE_HTTP_METHOD_POST) {
        return conn->sent;
    }
    return (unsigned int)-1;
}

/* Starts the web library. The game calls it once before the lobby's first web request. Out: 0, or -1 on failure.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPInit(void) {
    struct SemaParam sema;

    /* Make the lock that guards the library's list of connections: free, one holder at a time. */
    sema.initCount = 1;
    sema.maxCount = 1;
    sema.option = (unsigned int)D_0071A2E0; /* the lock's label, "libhttp list semaphore" */
    sceHTTPLibCListSema = CreateSema(&sema);
    if (sceHTTPLibCListSema == -1) {
        return -1;
    }
    /* Start the network layer. */
    return sceHTTPLibInitIO() ? -1 : 0;
}

/* Shuts the whole web library down: cancels its clock alarm, deletes its lock, and closes its network and memory
   layers. The game calls it when it leaves the online lobby (HttpTaskCleanup, lb_z07.c). Out: 0, or -1 when deleting
   the lock or closing a layer fails (the alarm's answer is not checked).
   Name: from Monster Hunter's decomp.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPTerminate(void) {
    sceHTTPLibReleaseDateTimer();
    if (DeleteSema(sceHTTPLibCListSema) < 0) {
        return -1;
    }
    if (sceHTTPLibTerminateIO()) {
        return -1;
    }
    return sceHTTPLibTerminateMemory() ? -1 : 0;
}
