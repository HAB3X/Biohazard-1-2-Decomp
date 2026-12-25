// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpauth_basic.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpauth.c).
   sceHTTPSetBasicAuth: adds a Basic Authorization or Proxy-Authorization header.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"
#include "http/httpmd5.h"
#include "http/scebase64.h"
#define HTTP_SET_ERR(c, e) do { (c)->client_error = (e); } while (0)

const char D_0071A730[] = ":";

const char D_0071A738[] = "Basic ";

const char D_0071A740[] = "Proxy-Authorization";

const char D_0071A758[] = "Authorization";

/* Adds a "basic" login to a request: the user name and password joined by a colon and written in base64 (a way of
   writing any bytes with 64 plain letters, digits and signs), in an Authorization header (the line of a request that
   carries a login). In: `conn`; `user`, `pass`; `proxy`, non-zero when the login is for a proxy and not the
   server. Out: 0, or -1 when the name holds a colon or memory ran out. Only a test routine (cp_http.c's http_test_08)
   calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c sceHTTPSetBasicAuth
#line 20

int sceHTTPSetBasicAuth(struct sceHTTPClient *conn, char *user, char *pass, int proxy) {
    char *plain;
    char *buf;
    int len;
    struct sceHTTPHeaderList *hdr;

    /* Step 1. A colon in the name would make the join ambiguous: refuse. */
    if (strchr(user, ':') != 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }

    /* Step 2. Join "name:password". */
    plain = sceHTTPLibVStrcat(0, user, D_0071A730 /* ":" */, pass, 0);
    if (plain == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        return -1;
    }

    /* Step 3. Get room for "Basic " and the base64 text, and write both. Base64 writes four characters for every three
       bytes, so (len + 2) / 3 groups of 4; the 7 is the 6 letters of "Basic " and the 0 that ends the text. */
    len = strlen(plain);
    buf = xmalloc(((len + 2) / 3) * 4 + 7);
    if (buf == 0) {
        HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
        xfree(plain);
        return -1;
    }

    memcpy(buf, D_0071A738 /* "Basic " */, 6);
    buf[sceBASE64Encoder(plain, buf + 6, len) + 6] = 0;
    xfree(plain);

    /* Step 4. Add the header to the request, under the name for a server or for a proxy. */
    if (proxy != 0) {
        hdr = sceHTTPAddHeaderList(0, D_0071A740 /* "Proxy-Authorization" */, buf);
    } else {
        hdr = sceHTTPAddHeaderList(0, D_0071A758 /* "Authorization" */, buf);
    }
    xfree(buf);
    if (hdr == 0) {
        return -1;
    }
    conn->headers = sceHTTPLibCatHeaderList(conn->headers, hdr);
    return 0;
}
