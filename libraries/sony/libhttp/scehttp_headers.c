// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttp_headers.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c).
   Request preparation: adds the standard headers a request lacks (recording which in a mask), drops a stale
   Keep-Alive header, and reads the response's Content-Length.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <ctype.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "http/scehttp_2.h"

struct sceHTTPHeaderList *search(struct sceHTTPHeaderList *list, const char *name);

extern char D_0071A060[];

extern char D_0071A068[];

extern char D_0071A070[];

extern char D_0071A078[];

extern char D_0071A088[];

extern char D_0071A098[];

extern char D_0071A0A0[];

extern char D_0071A0B0[];

extern char D_0071A0C8[];

extern char D_0071A0D0[];

extern char D_0071A0E0[];

extern char D_0071A0F0[];

extern char D_0071A100[];

extern char D_0071A118[];

extern char D_0071A120[];

extern char D_0071A130[];

extern char D_0071A158[];

extern char D_0071A168[];

extern char D_0071A170[];

extern char D_0071A180[];

/* Adds the headers every request needs when the game has not set them itself. Each header added is noted in `mask`, so
   it can be taken out again after the request (see delete_auto_headers).
   In: `conn`; `mask`, where to note what was added. Out: 0, or -1 when memory ran out.
   The connection's std_headers setting picks the optional headers, one bit each (15, the first four, unless the game
   changes it): 0x01 Accept, 0x02 Accept-Charset, 0x04 User-Agent, 0x08 Accept-Encoding; 0x10 spells the server's
   name header "Host" in place of "HOST". The bits noted in `mask`: 0x01 Host, 0x02 Accept, 0x04 Accept-Charset,
   0x08 Pragma and Cache-Control, 0x10 User-Agent, 0x20 Content-Type, 0x40 Content-Length, 0x80 Accept-Encoding.
   Every web request the library sends passes through here.
   Name: Sony's, from Monster Hunter's symbol list (open-bn's source calls it http_save_std_headers).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_save_std_headers
#line 252

int prepare_headers(struct sceHTTPClient *conn, unsigned int *mask) {
    struct sceHTTPHeaderList *node;
    char *ua;
    char *p;
    char buf[16];

    *mask = 0;

    /* Host: the server's name. Always added (std_headers bit 0x10 picks the spelling). */
    if (search(conn->headers, D_0071A060 /* "HOST" */) == 0) {
        node = sceHTTPAddHeaderList(conn->headers,
                                    (conn->std_headers & 0x10) ? D_0071A068 /* "Host" */ : D_0071A060 /* "HOST" */,
                                    conn->uri->host);
        if (node == 0) {
            return -1;
        }
        if (conn->headers == 0) {
            conn->headers = node;
        }
        *mask |= 0x01;
    }
    /* Accept: which kinds of content are wanted. D_0071A078 holds "any kind, at the lowest priority" (the text is
       star, slash, star, then ";q=0.01"). std_headers bit 0x01. */
    if (conn->std_headers & 0x01) {
        if (search(conn->headers, D_0071A070 /* "Accept" */) == 0) {
            node = sceHTTPAddHeaderList(conn->headers, D_0071A070 /* "Accept" */, D_0071A078);
            if (node == 0) {
                return -1;
            }
            if (conn->headers == 0) {
                conn->headers = node;
            }
            *mask |= 0x02;
        }
    }
    /* Accept-Encoding (how the reply may be packed), left empty. std_headers bit 0x08. */
    if (conn->std_headers & 0x08) {
        if (search(conn->headers, D_0071A088 /* "Accept-Encoding" */) == 0) {
            node = sceHTTPAddHeaderList(conn->headers, D_0071A088 /* "Accept-Encoding" */, D_0071A098 /* "" */);
            if (node == 0) {
                return -1;
            }
            if (conn->headers == 0) {
                conn->headers = node;
            }
            *mask |= 0x80;
        }
    }
    /* Accept-Charset (which letter sets the reply may use). std_headers bit 0x02. */
    if (conn->std_headers & 0x02) {
        if (search(conn->headers, D_0071A0A0 /* "Accept-Charset" */) == 0) {
            node = sceHTTPAddHeaderList(conn->headers, D_0071A0A0 /* "Accept-Charset" */,
                                        D_0071A0B0 /* "iso-8859-1;q=0.01" */);
            if (node == 0) {
                return -1;
            }
            if (conn->headers == 0) {
                conn->headers = node;
            }
            *mask |= 0x04;
        }
    }
    /* When following a redirect: Pragma and Cache-Control, both "no-cache", so a fresh copy is fetched. */
    if (conn->redirect_flag != 0) {
        node = sceHTTPAddHeaderList(conn->headers, D_0071A0C8 /* "Pragma" */, D_0071A0D0 /* "no-cache" */);
        if (node == 0) {
            return -1;
        }
        if (conn->headers == 0) {
            conn->headers = node;
        }
        node = sceHTTPAddHeaderList(conn->headers, D_0071A0E0 /* "Cache-Control" */, D_0071A0D0 /* "no-cache" */);
        if (node == 0) {
            return -1;
        }
        if (conn->headers == 0) {
            conn->headers = node;
        }
        *mask |= 0x08;
    }
    /* User-Agent: the name the game set, or the library's own name and version. std_headers bit 0x04. */
    if (conn->std_headers & 0x04) {
        if (search(conn->headers, D_0071A0F0 /* "User-Agent" */) == 0) {
            p = conn->user_agent;
            if (p != 0) {
                p = sceHTTPLibSkipWS(p);
                if (*p != 0) {
                    p = sceHTTPLibStrsave(p);
                    if (p == 0) {
                        return -1;
                    }
                    ua = p;
                    goto got_ua;
                }
            }
            ua = sceHTTPLibVStrcat(0, D_0071A100 /* "unknown (sceHTTPSLib-" */, sceHTTPLibVersion, D_0071A118 /* ")" */,
                                   0);
        got_ua:
            if (ua == 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                return -1;
            }
            node = sceHTTPAddHeaderList(conn->headers, D_0071A0F0 /* "User-Agent" */, ua);
            xfree(ua);
            if (node == 0) {
                return -1;
            }
            if (conn->headers == 0) {
                conn->headers = node;
            }
            *mask |= 0x10;
        }
    }
    /* For a POST or PUT with a body: Content-Type (for form data) and Content-Length (the body's size). */
    if (conn->method == SCE_HTTP_METHOD_POST || conn->method == SCE_HTTP_METHOD_PUT) {
        if ((conn->post_len > 0 && conn->post_data != 0) || conn->post_len == 0) {
            if (search(conn->headers, D_0071A120 /* "Content-Type" */) == 0) {
                if (conn->post_flags & 0x01) {
                    node = sceHTTPAddHeaderList(conn->headers, D_0071A120 /* "Content-Type" */,
                                                D_0071A130 /* "application/x-www-form-urlencoded" */);
                    if (node == 0) {
                        return -1;
                    }
                    if (conn->headers == 0) {
                        conn->headers = node;
                    }
                    *mask |= 0x20;
                }
            }
            if (search(conn->headers, D_0071A158 /* "Content-Length" */) == 0) {
                memset(buf, 0, 16);
                sprintf(buf, D_0071A168 /* "%d" */, conn->post_len);
                node = sceHTTPAddHeaderList(conn->headers, D_0071A158 /* "Content-Length" */, buf);
                if (node == 0) {
                    return -1;
                }
                if (conn->headers == 0) {
                    conn->headers = node;
                }
                *mask |= 0x40;
            }
        }
    }
    /* Last, for an HTTP/1.0 request (the older form of the web's rules) sent through a proxy (a go-between server):
       take out a "Connection: Keep-Alive" header. It is cut out of the header chain (the entries before and after it
       are joined up) and freed. */
    if (conn->proxy_uri == 0) {
        return 0;
    }
    if (conn->http11 != 0) {
        return 0;
    }
    node = search(conn->headers, D_0071A170 /* "Connection" */);
    if (node == 0) {
        return 0;
    }
    if (sceHTTPLibStrcasecmp(node->value, D_0071A180 /* "Keep-Alive" */) != 0) {
        return 0;
    }
    if (node->prev != 0) {
        node->prev->next = node->next;
    } else {
        /* It was the first header: the chain now starts at the next one.
           match: a note for programmers: written as a store through a plain pointer, because the ordinary assignment
           makes the compiler read node->next a second time. */
        *(void **)&conn->headers = node->next;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    node->prev = 0;
    node->next = 0;
    sceHTTPFreeHeaderList(node);
    return 0;
}


extern char D_0071A158[];

/* Finds the "Content-Length" header in the server's reply and reads the number in it: the size of the body that
   follows. In: `conn`. Out: the size in bytes, or -1 when there is no such header or it is not a plain number. A header
   (one "name: value" line at the top of a reply) counts when its name only starts with "Content-Length", as Sony's
   Strcasesub test does. The library reads it before it takes in a reply's body.
   Name: Sony's, from Monster Hunter's symbol list (open-bn's source calls it http_find_content_length).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c http_find_content_length
long long get_content_length(struct sceHTTPClient *conn) {
    struct sceHTTPHeaderList *node;
    const char *p;
    const char *end;
    long long val;

    node = conn->response.headers;
    while (node != 0) {
        if (sceHTTPLibStrcasesub(node->name, D_0071A158 /* "Content-Length" */) == 0) {
            p = sceHTTPLibSkipWS(node->value);
            val = sceHTTPLibStrtodi(p, &end);
            if (end == p || *end != 0) {
                return -1;
            }
            return val;
        }
        node = node ? node->next : 0;
    }
    return -1;
}
