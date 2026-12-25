// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpuri.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpuri.c). URI parsing, rebuilding, cloning and resolution of a
   relative URI.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define _ctype_ D_002193E8
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "http/scehttp_2.h"

const char D_0071A2F8[] = "//";

const char D_0071A300[] = "https";

const char D_0071A308[] = "/";

/* Splits a web address such as "http://user:password@host:8080/path?query" into its parts. The lobby's web pages call
   it on each address before making a request.
   (A web address has a scheme such as "http", a host (the server's name), a port (its door number), a path to the
   page, and a query: the "?..." part with extra values.)
   In: `uri`, the address; `flags`, switches: 0x40 to keep the query and 0x20 to keep the path. Out: a record of the
   parts (free it with sceHTTPFreeURI), or 0 when the address does not have that form or memory ran out.
   Name: from Monster Hunter's decomp.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpuri.c sceHTTPParseURI
struct sceHTTPParsedURI *sceHTTPParseURI(const char *uri, int flags) {
    struct sceHTTPParsedURI *out;
    const char *p;
    const char *a;
    const char *b;
    const char *e;
    int port;

    /* Step 1. Get a cleared record. */
    out = xcalloc(1, sizeof(struct sceHTTPParsedURI));
    if (out == 0) {
        return 0;
    }

    /* Step 2. The scheme: everything before "://". */
    p = uri;
    a = strchr(p, ':');
    if (a == 0) {
        goto fail;
    }
    if (strncmp(a + 1, D_0071A2F8 /* "//" */, 2) != 0) {
        goto fail;
    }
    out->scheme = sceHTTPLibStrnsave(p, a - p);
    if (out->scheme == 0) {
        goto fail;
    }

    /* Step 3. An "@" marks a user name before it, with a password after a colon if there is one. */
    p = a + 3;
    b = strchr(p, '@');
    if (b != 0) {
        e = b;
        a = strchr(p, ':');
        if (a != 0 && a < b) {
            if (p == a) {
                if (a + 1 == b) {
                    goto after_user;
                }
                goto fail;
            } else {
                if (a + 1 != b) {
                    out->password = sceHTTPLibStrnsave(a + 1, b - a - 1);
                    if (out->password == 0) {
                        goto fail;
                    }
                }
                b = a;
            }
        }
        out->user = sceHTTPLibStrnsave(p, b - p);
        if (out->user == 0) {
            goto fail;
        }
    after_user:
        p = e + 1;
    }

    /* Step 4. The port defaults to 443 for "https" and 80 otherwise. */
    if (out->scheme != 0 && sceHTTPLibStrcasecmp(out->scheme, D_0071A300 /* "https" */) == 0) {
        out->port = 443;
    } else {
        out->port = 80;
    }

    /* Step 5. The host runs to the next "/" or the end. A colon in it is followed by the port, in digits only. */
    b = strchr(p, '/');
    if (b == 0) {
        b = p + strlen(p);
    }
    a = strchr(p, ':');
    e = b;
    if (a != 0 && a < b) {
        e = a;
        a = a + 1;
        port = 0;
        while (a < b) {
            if (!isdigit(*a)) {
                goto fail;
            }
            port *= 10;
            port += *a - '0';
            a++;
        }
        out->port = port;
    }
    out->host = sceHTTPLibStrnsave(p, e - p);
    if (out->host == 0) {
        goto fail;
    }

    /* Step 6. A "?" in what follows starts the query. */
    if (*b != '/') {
        goto no_query;
    }
    a = strchr(b, '?');
    if (a == 0) {
        goto no_query;
    }
    if ((flags & 0x40) != 0) {
        out->query = sceHTTPLibStrsave(a + 1);
    }
    goto have_end;
no_query:
    a = b + strlen(b);
have_end:
    /* Step 7. The path is what lies between the host and the query; "/" when there is none. */
    if ((flags & 0x20) != 0) {
        if (*b != '/') {
            out->path = sceHTTPLibStrsave(D_0071A308 /* "/" */);
        } else {
            out->path = sceHTTPLibStrnsave(b, a - b);
        }
        if (out->path == 0) {
            goto fail;
        }
    }
    return out;
/* A failure frees the record. */
fail:
    sceHTTPFreeURI(out);
    return 0;
}

/* Rebuilds the URI string: scheme "://" user [":" password] "@" host ":"
 * port path ["?" query]. The port is written only with a host. Returns 0 on
 * failure. */
const char D_0071A310[] = "://";

const char D_0071A318[] = ":";

const char D_0071A320[] = "@";

const char D_0071A328[] = "%d";

const char D_0071A330[] = "?";

/* Joins the parts of a web address back into one text: scheme, "://", user and password, host, port, path, "?" and
   query. In: `uri`, the parts. Out: the text in newly got memory (the caller frees it), or 0 when memory ran out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpuri.c sceHTTPUnparseURI
char *sceHTTPUnparseURI(struct sceHTTPParsedURI *uri) {
    char *result = 0;
    char *tmp;
    char portbuf[16];

    /* The scheme and "://". */
    if (uri->scheme != 0) {
        tmp = sceHTTPLibStrcatsave(0, uri->scheme);
        if (tmp == 0) {
            goto fail;
        }
        result = tmp;
        tmp = sceHTTPLibStrcatsave(result, D_0071A310 /* "://" */);
        if (tmp == 0) {
            goto fail;
        }
        result = tmp;
    }

    /* The user name, with ":password" when there is one, then "@". */
    if (uri->user != 0) {
        tmp = sceHTTPLibStrcatsave(result, uri->user);
        if (tmp == 0) {
            goto fail;
        }
        result = tmp;
        if (uri->password != 0) {
            tmp = sceHTTPLibStrcatsave(result, D_0071A318 /* ":" */);
            if (tmp == 0) {
                goto fail;
            }
            result = tmp;
            tmp = sceHTTPLibStrcatsave(result, uri->password);
            if (tmp == 0) {
                goto fail;
            }
            result = tmp;
        }
        tmp = sceHTTPLibStrcatsave(result, D_0071A320 /* "@" */);
        if (tmp == 0) {
            goto fail;
        }
        result = tmp;
    }

    /* The host, then ":" and the port number. The port is always written. */
    if (uri->host != 0) {
        tmp = sceHTTPLibStrcatsave(result, uri->host);
        if (tmp == 0) {
            goto fail;
        }
        result = tmp;
        tmp = sceHTTPLibStrcatsave(result, D_0071A318 /* ":" */);
        if (tmp == 0) {
            goto fail;
        }
        result = tmp;
        memset(portbuf, 0, 16);
        sprintf(portbuf, D_0071A328 /* "%d" */, uri->port);
        tmp = sceHTTPLibStrcatsave(result, portbuf);
        if (tmp == 0) {
            goto fail;
        }
        result = tmp;
    }

    /* The path. */
    if (uri->path != 0) {
        tmp = sceHTTPLibStrcatsave(result, uri->path);
        if (tmp == 0) {
            goto fail;
        }
        result = tmp;
    }

    /* "?" and the query. */
    if (uri->query != 0) {
        tmp = sceHTTPLibVStrcat(result, D_0071A330 /* "?" */, uri->query, 0);
        if (tmp == 0) {
            goto fail;
        }
        result = tmp;
    }

    return result;

/* Out of memory: free what was built. */
fail:
    if (result != 0) {
        xfree(result);
    }
    return 0;
}

/*
 * Resolves uri against base: an absolute uri is copied; otherwise the scheme
 * and host come from base, and the path is uri itself if it starts with '/',
 * else uri appended to the directory of the path of base.
 */
const char D_0071A338[] = "http";

/* Turns a link found on a page into a full address. A link that is already full is copied. Otherwise it is combined
   with the address of the page it was found on: a link starting with "/" replaces that page's whole path; any other
   link replaces only the last part of it.
   In: `uri`, the link; `base`, the page's address. Out: the full address in newly got memory, or 0 on failure.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpuri.c sceHTTPFindAbsoluteURI
char *sceHTTPFindAbsoluteURI(char *uri, char *base) {
    struct sceHTTPParsedURI u;
    void *bu;
    struct sceHTTPParsedURI *ru;
    char *p;
    char *s;
    char *t;

    /* Step 1. Already a full address: copy it. */
    bu = (void *)sceHTTPIsAbsoluteURI(uri);
    if (bu != 0) {
        return sceHTTPLibStrsave(uri);
    }

    /* Step 2. Split the page's address into its parts. */
    if (base == 0) {
        return 0;
    }
    if (base[0] == 0) {
        return 0;
    }

    /* 32: keep the path (and not the query). */
    ru = sceHTTPParseURI(base, 32);
    if (ru == 0) {
        return 0;
    }

    /* @bug: this copies from bu, which is always 0 here (step 1 returned otherwise), so it reads the first bytes of
       memory (address 0) into `u`. The scheme, host and path are written over below; any other part of `u` keeps
       whatever was at address 0. */
    memcpy(&u, bu, sizeof(u));

    /* Step 3. Take the scheme ("http" when there is none) and the host from the page. */
    u.scheme = ru->scheme;
    if (u.scheme == 0) {
        u.scheme = D_0071A338 /* "http" */;
    }

    u.host = ru->host;
    if (u.host == 0) {
        goto fail;
    }

    /* Step 4. The path: the link itself when it starts with "/"; otherwise the page's path up to its last "/", with
       the link added. */
    if (uri != 0 && uri[0] == '/') {
        u.path = sceHTTPLibStrsave(uri);
    } else {
        p = ru->path;
        if (p != 0 && p[0] != '/') {
            goto fail;
        }
        s = sceHTTPLibStrsave(p);
        if (s == 0) {
            goto fail;
        }
        t = strrchr(s, '/');
        t[1] = 0;
        u.path = sceHTTPLibStrcatsave(s, uri);
        if (u.path == 0) {
            xfree(s);
            goto fail;
        }
    }

    /* Step 5. Join the parts into one text and free the working copies. */
    s = sceHTTPUnparseURI(&u);
    sceHTTPFreeURI(ru);
    xfree(u.path);
    return s;
fail:
    sceHTTPFreeURI(ru);
    return 0;
}
