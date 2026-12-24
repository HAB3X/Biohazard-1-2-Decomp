// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpauth_parse.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpauth.c).
   Reading authentication replies: the challenges of WWW-Authenticate and Proxy-Authenticate, and the check of the
   server's Authentication-Info.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define digest_ha1 digest_skey
#define http_append_auth addlist
#define http_md5_hex digest_entity
#define http_parse_digest_body parse
#define http_parse_realm parseb
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"
#include "http/httpmd5.h"
#include "http/scebase64.h"
#define HTTP_SET_ERR(c, e) do { (c)->client_error = (e); } while (0)

int digest_ha1(struct sceHTTPDigest *au, char *out);

int http_md5_hex(const void *data, unsigned int len, char *out);

int digest_response(struct sceHTTPDigest *au, char *ha1, char *ha2, char *out, int flags);

struct sceHTTPAuthList *http_append_auth(struct sceHTTPAuthList *list, const struct sceHTTPAuth *data);

int http_parse_realm(char *str, char **out);

int http_parse_digest_body(char *p, char **realm_out, char **nonce_out, char **opaque_out, void ***domain_out,
                           int *stale_out, int *algorithm_out, int *qop_out);

/* Returns a list with the Basic and Digest challenges of the
   WWW-Authenticate and Proxy-Authenticate headers of resp, or 0. */
extern char D_0071A858[];

extern char D_0071A870[];

extern char D_0071A888[];

extern char D_0071A890[];

/* Reads the login requests in a server's reply (the WWW-Authenticate and Proxy-Authenticate headers) into a list, one
   entry for each. The lobby would use the list to decide how to log in. In: `resp`, the reply. Out: the list (0 when
   the reply asks for no login), or 0 on a header it cannot read.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

    if (resp == 0) {
        return 0;
    }
    h = resp->headers;
    if (h == 0) {
        goto done;
    }

    /* Look at each header of the reply. */
    while (h != 0) {
        if (sceHTTPLibStrcasecmp(h->name, D_0071A858 /* "WWW-Authenticate" */) == 0 ||
            sceHTTPLibStrcasecmp(h->name, D_0071A870 /* "Proxy-Authenticate" */) == 0) {
            proxy = sceHTTPLibStrcasecmp(h->name, D_0071A870 /* "Proxy-Authenticate" */) == 0;
            /* A "Basic" request carries only the realm. */
            if (sceHTTPLibStrcasesub(h->value, D_0071A888 /* "Basic" */) == 0) {
                memset(&auth, 0, sizeof(auth));
                auth.type = 0;
                auth.proxy = proxy;
                if (http_parse_realm(h->value + 5, &auth.realm) != 0) {
                    goto fail;
                }
                newlist = http_append_auth((struct sceHTTPAuthList *)list, &auth);
                if (newlist == 0) {
                    goto fail;
                }
                list = newlist;
            /* A "Digest" request carries the realm, the one-time value and the other details. */
            } else if (sceHTTPLibStrcasesub(h->value, D_0071A890 /* "Digest" */) == 0) {
                if (http_parse_digest_body(h->value + 6, &realm, &nonce, &opaque, &domain, &stale, &algorithm, &qop) !=
                    0) {
                    goto fail;
                }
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
                if (newlist == 0) {
                    goto fail;
                }
                list = newlist;
            }
        }
        h = h->next;
    }
done:
    return list;
/* A failure frees the list built so far. */
fail:
    if (list != 0) {
        sceHTTPFreeAuthList(list);
    }
    return 0;
}

extern char D_0071A940[];       /* "Authentication-Info" */
extern char D_0071A958[];       /* "Proxy-Authenticate-Info" */

int parsei(char *p, char **nextnonce_out, char **rspauth_out, char **cnonce_out, int *nc_out, int *qop_out);

/* Reads what a server sent back after a login (the first Authentication-Info header, or the proxy's version of it)
   into a record. In: `resp`, the reply. Out: the record, or 0 when there is none or it cannot be read.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c sceHTTPParseAuthInfo
struct sceHTTPAuthInfo *sceHTTPParseAuthInfo(struct sceHTTPResponse *resp) {
    struct sceHTTPAuthInfo *info = 0;
    struct sceHTTPHeaderList *h;
    char *nextnonce;
    char *rspauth;
    char *cnonce;
    int nc;
    int qop;

    if (resp == 0) {
        return 0;
    }
    h = resp->headers;
    while (h != 0) {
        if (sceHTTPLibStrcasecmp(h->name, D_0071A940) == 0 || sceHTTPLibStrcasecmp(h->name, D_0071A958) == 0) {
            info = xcalloc(1, sizeof(struct sceHTTPAuthInfo));
            if (parsei(h->value, &nextnonce, &rspauth, &cnonce, &nc, &qop) != 0) {
                goto fail;
            }
            info->nc = nc;
            info->nextnonce = nextnonce;
            info->cnonce = cnonce;
            info->rspauth = rspauth;
            info->qop = qop;
            if (sceHTTPLibStrcasecmp(h->name, D_0071A958) == 0) {
                info->proxy = 1;
            } else {
                info->proxy = 0;
            }
            break;
        }
        h = h->next;
    }
    return info;
fail:
    if (info != 0) {
        xfree(info);
    }
    return 0;
}

/* Checks the rspauth computed by the server against au. Returns 1 if it
   matches or there is nothing to check, 0 if it does not, -1 with
   client_error SCE_HTTP_ERR_INVALID on bad arguments. */
/* @bug: a null conn goes to the failure path, which stores the error through it. */
// src: OPENBN src/http/scehttpauth.c sceHTTPVerifyAuthInfo
#line 909

/* Checks the server's own proof, sent back after a "digest" login, that it too knows the password. In: `conn`; `info`,
   what the server sent back; `au`, the login details used; `flags`, bit 0 set to check the proof itself.
   Out: 1 when the reply is accepted; 0 when it is not; -1 when something needed is missing.
   @bug: a reply is rejected only when both of these differ:
   the nonce count (how many requests have used this login), and
   the client nonce (the one-time number this side made up).
   Either difference alone passes.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c sceHTTPVerifyAuthInfo
int sceHTTPVerifyAuthInfo(struct sceHTTPClient *conn, struct sceHTTPAuthInfo *info, struct sceHTTPDigest *au,
                          int flags) {
    char ha1[32];
    char ha2[32];
    char resp[33];

    if (conn == 0 || info == 0 || au == 0) {
        goto fail;
    }
    /* The server sent no protection details: nothing to check against, so not accepted. */
    if ((info->qop & 3) == 0) {
        return 0;
    }
    /* The request count and the client's one-time value should be the ones that were sent (see the bug note). */
    if (info->nc != au->nc && strcmp(info->cnonce, au->cnonce) != 0) {
        return 0;
    }
    /* Not asked to check the proof: accept. */
    if ((flags & 1) == 0) {
        return 1;
    }
    /* The body-vouching form cannot be checked when the body went to a file or was not kept: accept. */
    if (info->qop == 2 && (conn->out_fd != -1 || au->entity == 0)) {
        return 1;
    }
    /* Work out what the proof should be, and compare. */
    digest_ha1(au, ha1);
    if (info->qop == 2) {
        http_md5_hex(au->entity, au->entity_len, ha2);
    }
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
