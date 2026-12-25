// cc: ee-gcc2.9-991111a -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpauth_setdigest.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpauth.c).
   sceHTTPSetDigestAuth: builds the Digest Authorization or Proxy-Authorization header and adds it to the request.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define digestAlg D_00715198
#define digestQop D_007151A0
#include <stdio.h>
#include <string.h>
#include "nethttp/http/scehttp.h"
#include "http/httpmd5.h"
#include "http/scebase64.h"
#define HTTP_SET_ERR(c, e) do { HTTP_SET_ERROR(c, e); } while (0)

int digest_skey(struct sceHTTPDigest *au, char *out);

int digest_entity(const void *data, unsigned int len, char *out);

int digest_response(struct sceHTTPDigest *au, char *ha1, char *ha2, char *out, int flags);

extern const char *digestAlg[2];

extern const char *digestQop[2];

extern char D_0071A740[];

extern char D_0071A758[];

extern char D_0071A7C0[];

extern char D_0071A898[];

extern char D_0071A8B0[];

extern char D_0071A8B8[];

extern char D_0071A8C8[];

extern char D_0071A8D8[];

extern char D_0071A8E0[];

extern char D_0071A8F0[];

extern char D_0071A8F8[];

extern char D_0071A900[];

extern char D_0071A908[];

extern char D_0071A918[];

extern char D_0071A928[];

extern char D_0071A938[];

/* Adds a "digest" login to a request. It works out the answer from the user name, the password and the server's
   one-time value, and writes it with the other details into an Authorization header. The password itself is never
   sent.
   In: `conn`; `au`, the login details; `proxy`, non-zero when the login is for a proxy. Out: 0, or -1 when a detail is
   missing or memory ran out. A proxy is a go-between server that may ask for its own login. Only a test routine
   (cp_http.c's http_test_08) calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c sceHTTPSetDigestAuth
#line 765

int sceHTTPSetDigestAuth(struct sceHTTPClient *conn, struct sceHTTPDigest *au, int proxy) {
    char *str;
    char *tmp;
    struct sceHTTPHeaderList *hdr;
    char ha1[32];
    char ha2[32];
    char resp[33];
    char ncbuf[9];

    /* Step 1. The name, realm, password, one-time value and address must be there, and the two choices (the form of
       protection, qop, and the algorithm) must be 0, 1 or 2. */
    if (au->username == 0 || au->realm == 0 || au->password == 0 || au->nonce == 0 || au->uri == 0) {
        HTTP_SET_ERR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }
    if (au->qop >= 3 || au->algorithm >= 3) {
        HTTP_SET_ERR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }

    /* Step 2. Start the header text: Digest username, realm, nonce, uri. */
    str = sceHTTPLibVStrcat(0, D_0071A898 /* "Digest username=\"" */, au->username, D_0071A8B0 /* "\"," */,
                            D_0071A8B8 /* " realm=\"" */, au->realm, D_0071A8B0 /* "\"," */,
                            D_0071A8C8 /* " nonce=\"" */, au->nonce, D_0071A8B0 /* "\"," */, D_0071A8D8 /* " uri=\"" */,
                            au->uri, D_0071A8B0 /* "\"," */, 0L);
    if (str == 0) {
        HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
        return -1;
    }

    /* Step 3. Add each optional detail that is set: the algorithm, the form of protection, the request count as eight
       hexadecimal digits, the client's one-time value, and the server's value to send back unchanged. */
    if (au->algorithm != 0) {
        tmp = sceHTTPLibVStrcat(str, D_0071A8E0 /* " algorithm=" */, digestAlg[au->algorithm - 1], D_0071A8F0 /* "," */,
                                0);
        if (tmp == 0) {
            HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
            goto freeret;
        }
        str = tmp;
    }
    if (au->qop != 0) {
        tmp = sceHTTPLibVStrcat(str, D_0071A8F8 /* " qop=" */, digestQop[au->qop - 1], D_0071A8F0 /* "," */, 0);
        if (tmp == 0) {
            HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
            goto freeret;
        }
        str = tmp;
    }
    if (au->nc > 0) {
        sprintf(ncbuf, D_0071A7C0 /* "%08x" */, au->nc);
        ncbuf[8] = 0;
        tmp = sceHTTPLibVStrcat(str, D_0071A900 /* " nc=" */, ncbuf, D_0071A8F0 /* "," */, 0);
        if (tmp == 0) {
            HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
            goto freeret;
        }
        str = tmp;
    }
    if (au->cnonce != 0) {
        tmp = sceHTTPLibVStrcat(str, D_0071A908 /* " cnonce=\"" */, au->cnonce, D_0071A8B0 /* "\"," */, 0);
        if (tmp == 0) {
            HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
            goto freeret;
        }
        str = tmp;
    }
    if (au->opaque != 0) {
        tmp = sceHTTPLibVStrcat(str, D_0071A918 /* " opaque=\"" */, au->opaque, D_0071A8B0 /* "\"," */, 0);
        if (tmp == 0) {
            HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
            goto freeret;
        }
        str = tmp;
    }

    /* Step 4. Work out the answer: the password half, the body's fingerprint when the form vouches for the body, then
       the final fingerprint. */
    digest_skey(au, ha1);
    if (au->qop == 2) {
        digest_entity(au->entity, au->entity_len, ha2);
    }
    if (digest_response(au, ha1, ha2, resp, 0) != 0) {
        HTTP_SET_ERR(conn, SCE_HTTP_ERR_INVALID);
        goto freeret;
    }
    resp[32] = 0;
    /* Step 5. Add the answer, and add the header to the request under the name for a server or for a proxy. */
    tmp = sceHTTPLibVStrcat(str, D_0071A928 /* " response=\"" */, resp, D_0071A938 /* "\"" */, 0);
    if (tmp == 0) {
        HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
        goto freeret;
    }
    str = tmp;
    if (proxy != 0) {
        hdr = sceHTTPAddHeaderList(0, D_0071A740 /* "Proxy-Authorization" */, str);
    } else {
        hdr = sceHTTPAddHeaderList(0, D_0071A758 /* "Authorization" */, str);
    }
    xfree(tmp);
    if (hdr == 0) {
        return -1;
    }
    conn->headers = sceHTTPLibCatHeaderList(conn->headers, hdr);
    return 0;
/* A failure frees the text built so far. */
freeret:
    if (str != 0) {
        xfree(str);
    }
    return -1;
}
