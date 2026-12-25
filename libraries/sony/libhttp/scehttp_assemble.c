// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttp_assemble.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c). The request line and headers of a client's request as one
   string. Through a proxy, except for HTTPS, the absolute URI is sent.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/scehttp_2.h"

struct HttpMethod {
    int id;
    const char *name;
    int flag;
};

extern struct HttpMethod D_00714E40[15]; /* the request methods */
extern const char crlf[3];
const char D_0071A190[] = "HTTPS";
const char D_0071A198[] = "?";
const char D_0071A1A0[] = " ";
const char D_0071A1A8[] = "HTTPS/";
const char D_0071A1B0[] = "HTTP/";
const char D_0071A1B8[] = "1.1";
const char D_0071A1C0[] = "1.0";
const char D_0071A1C8[] = ": ";

/* Builds the text of a web request: the first line (method, address, protocol version), then one line for each header,
   then an empty line. In: `conn`, the connection. Out: the text (the caller frees it), or 0 with the connection's
   error set. transaction (http_client.c) calls it before it sends each request.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttp.c assemble_request
char *assemble_request(struct sceHTTPClient *conn) {
    char *p;
    char *q;
    char *path;
    char *t;
    struct sceHTTPHeaderList *h;

    /* Step 1. The method's name (GET, POST and so on) from the table of 15 methods (numbers 0 to 14).
       @bug (a mistake in Sony's code, kept because the game has it): the test lets number 15 through, one past the
       table's end. */
    if (conn->method < 0 || conn->method >= 16) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return 0;
    }
    p = sceHTTPLibStrsave(D_00714E40[conn->method].name);
    if (p == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        return 0;
    }
    /* Step 2. The address. For an HTTPS address (a secure one), or straight to the server: only the path, with "?"
       and the query when there is one. Through a proxy (a go-between server): the whole address. */
    if (sceHTTPLibStrcasecmp(conn->uri->scheme, D_0071A190 /* "HTTPS" */) == 0 || conn->proxy_uri == 0) {
        t = sceHTTPLibStrsave(conn->uri->path);
        if (t == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
            return 0;
        }
        path = t;
        if (conn->uri->query != 0) {
            t = sceHTTPLibVStrcat(t, D_0071A198 /* "?" */, conn->uri->query, 0);
            if (t == 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                return 0;
            }
            path = t;
        }
    } else {
        path = sceHTTPUnparseURI(conn->uri);
    }
    /* Step 3. The first line: method, address, "HTTP" or "HTTPS", version 1.1 or 1.0, line end. */
    /* The texts: D_0071A1A0 " ", D_0071A1A8 "HTTPS/", D_0071A1B0 "HTTP/", D_0071A1B8 "1.1", D_0071A1C0 "1.0";
       crlf is the line end. */
    q = sceHTTPLibVStrcat(p, D_0071A1A0, path, D_0071A1A0, conn->https == 1 ? D_0071A1A8 : D_0071A1B0,
        conn->http11 == 1 ? D_0071A1B8 : D_0071A1C0, crlf, 0);
    if (q == 0) {
        goto free_all;
    }
    p = q;
    /* Step 4. One "Name: value" line for each header. */
    for (h = conn->headers; h != 0; h = h->next) {
        q = sceHTTPLibVStrcat(p, h->name, D_0071A1C8 /* ": " */, h->value, crlf, 0);
        if (q == 0) {
            goto free_all;
        }
        p = q;
    }
    /* Step 5. The empty line that ends the headers. */
    q = sceHTTPLibStrcatsave(p, crlf);
    if (q == 0) {
        goto free_all;
    }
    p = q;
    xfree(path);
    return p;
/* Out of memory: free the pieces and note the error. */
free_all:
    xfree(p);
    xfree(path);
    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
    return 0;
}
