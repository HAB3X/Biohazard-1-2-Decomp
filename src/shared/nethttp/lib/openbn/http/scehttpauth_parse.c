// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpauth.c). */
#define digest_ha1 digest_skey
#define http_append_auth addlist
#define http_md5_hex digest_entity
#define http_parse_digest_body parse
#define http_parse_realm parseb
/*
 * HTTP authentication: Basic and Digest (RFC 2617) Authorization headers,
 * parsing of the WWW-Authenticate and Authentication-Info headers, and
 * verification of the server's rspauth.
 */
/* Appends an "Authorization: Basic <base64(user:pass)>" header (or
   Proxy-Authorization) to the request headers. Returns 0, or -1 with
   client_error SCE_HTTP_ERR_INVALID (':' in user) or SCE_HTTP_ERR_NOMEM (no memory). */

#include <stdio.h>
#include <string.h>

#include "openbn/http/scehttp.h"
#include "openbn/http/httpmd5.h"
#include "openbn/http/scebase64.h"

#define HTTP_SET_ERR(c, e) do { (c)->client_error = (e); } while (0)

int digest_ha1(struct sceHTTPDigest *au, char *out);

int http_md5_hex(const void *data, unsigned int len, char *out);

int digest_response(struct sceHTTPDigest *au, char *ha1, char *ha2, char *out, int flags);

struct sceHTTPAuthList *http_append_auth(struct sceHTTPAuthList *list, const struct sceHTTPAuth *data);

int http_parse_realm(char *str, char **out);

int http_parse_digest_body(char *p, char **realm_out, char **nonce_out, char **opaque_out, void ***domain_out,
    int *stale_out, int *algorithm_out, int *qop_out);

#define HTTP_SKIP_EQ(p, q, c) do { \
    *(q) = (c); \
    (p) = sceHTTPLibSkipWS(q); \
    if (*(p) != '=') \
        goto fail; \
    (p) = sceHTTPLibSkipWS((p) + 1); \
} while (0)

/* Returns a list with the Basic and Digest challenges of the
   WWW-Authenticate and Proxy-Authenticate headers of resp, or 0. */
extern char D_0071A858[];
extern char D_0071A870[];
extern char D_0071A888[];
extern char D_0071A890[];
// src: OPENBN src/http/scehttpauth.c sceHTTPParseAuth
struct sceHTTPAuthList *sceHTTPParseAuth(struct sceHTTPResponse *resp) {
    void *list = 0;
    void *newlist;
    struct sceHTTPHeaderList *h;
    struct sceHTTPAuth auth;
    int proxy;
    char *realm;
    char *nonce;
    char *opaque;
    void **domain;
    int stale;
    int algorithm;
    int qop;

    if (resp == 0)
        return 0;
    h = resp->headers;
    if (h == 0)
        goto done;

    while (h != 0) {
        if (sceHTTPLibStrcasecmp(h->name, D_0071A858 /* "WWW-Authenticate" */) == 0
            || sceHTTPLibStrcasecmp(h->name, D_0071A870 /* "Proxy-Authenticate" */) == 0) {
            proxy = sceHTTPLibStrcasecmp(h->name, D_0071A870 /* "Proxy-Authenticate" */) == 0;
            if (sceHTTPLibStrcasesub(h->value, D_0071A888 /* "Basic" */) == 0) {
                memset(&auth, 0, sizeof(auth));
                auth.type = 0;
                auth.proxy = proxy;
                if (http_parse_realm(h->value + 5, &auth.realm) != 0)
                    goto fail;
                newlist = http_append_auth((struct sceHTTPAuthList *)list, &auth);
                if (newlist == 0)
                    goto fail;
                list = newlist;
            } else if (sceHTTPLibStrcasesub(h->value, D_0071A890 /* "Digest" */) == 0) {
                if (http_parse_digest_body(h->value + 6, &realm, &nonce, &opaque, &domain, &stale,
                        &algorithm, &qop)
                    != 0)
                    goto fail;
                auth.type = 1;
                auth.realm = realm;
                auth.nonce = nonce;
                auth.opaque = opaque;
                auth.domain = domain;
                auth.stale = stale;
                auth.algorithm = algorithm;
                auth.qop = qop;
                auth.proxy = proxy;
                newlist = http_append_auth((struct sceHTTPAuthList *)list, &auth);
                if (newlist == 0)
                    goto fail;
                list = newlist;
            }
        }
        h = h->next;
    }
done:
    return list;
fail:
    if (list != 0)
        sceHTTPFreeAuthList(list);
    return 0;
}

/* Checks the rspauth computed by the server against au. Returns 1 if it
   matches or there is nothing to check, 0 if it does not, -1 with
   client_error SCE_HTTP_ERR_INVALID on bad arguments. */
// src: OPENBN src/http/scehttpauth.c sceHTTPVerifyAuthInfo
#line 909
int sceHTTPVerifyAuthInfo(struct sceHTTPClient *conn, struct sceHTTPAuthInfo *info, struct sceHTTPDigest *au, int flags) {
    char ha1[32];
    char ha2[32];
    char resp[33];

    if (conn == 0 || info == 0 || au == 0)
        goto fail;
    if ((info->qop & 3) == 0)
        return 0;
    if (info->nc != au->nc && strcmp(info->cnonce, au->cnonce) != 0)
        return 0;
    if ((flags & 1) == 0)
        return 1;
    if (info->qop == 2 && (conn->out_fd != -1 || au->entity == 0))
        return 1;
    digest_ha1(au, ha1);
    if (info->qop == 2)
        http_md5_hex(au->entity, au->entity_len, ha2);
    if (digest_response(au, ha1, ha2, resp, 1) != 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        goto fail;
    }
    resp[32] = 0;
    return strcmp(info->rspauth, resp) == 0;
fail:
    HTTP_SET_ERR(conn, SCE_HTTP_ERR_INVALID);
    return -1;
}
