// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpauth.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpauth.c).
   The web library's login helpers: the sums a "digest" login sends (RFC 2617, the web's standard for it), the lists
   that hold a server's login demands, and reading a site's realm (the name of the protected area).
   Words: MD5 is a standard sum that turns any data into a 16-byte "fingerprint"; hexadecimal is counting in sixteens,
   with 0-9 then a-f, so each byte is written as two digits.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define MD5Init md5Init
#define digestMethod D_00715178
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"
#include "http/httpmd5.h"
#include "http/scebase64.h"

/* Writes a 16-byte MD5 fingerprint as 32 hexadecimal digits in small letters, the form web logins send. No end mark is
   added. In: `in`, the bytes; `out`, where to write.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c http_hex32
void cvthex(const unsigned char *in, char *out) {
    unsigned int i;

    for (i = 0; i < 16; i++) {
        unsigned int v;

        v = in[i] >> 4;
        out[i * 2] = v < 10 ? v + '0' : v + ('a' - 10);
        v = in[i] & 0xf;
        out[i * 2 + 1] = v < 10 ? v + '0' : v + ('a' - 10);
    }
}

extern const char *digestMethod[8];

/* clang-format on */

extern char D_0071A730[];

/* Works out the first half of a "digest" login answer: the MD5 fingerprint of the user name, the site's realm and the
   password, joined by colons. This is how the password is proved to the server without being sent.
   In: `au`, the login details; `out`, where to write the 32 hexadecimal digits. Out: 0, or -1 when a detail is
   missing.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c digest_ha1
int digest_skey(struct sceHTTPDigest *au, char *out) {
    MD5_CTX ctx;
    unsigned char digest[16];

    /* Step 1. The user name, the password and the realm must all be there. */
    if (au == 0) {
        goto bad;
    }
    if (out == 0) {
        goto bad;
    }
    if (au->username == 0) {
        goto bad;
    }
    if (au->password == 0) {
        goto bad;
    }
    if (au->realm == 0) {
        goto bad;
    }
    /* Step 2. Fingerprint "name:realm:password". */
    MD5Init(&ctx);
    MD5Update(&ctx, au->username, strlen(au->username));
    MD5Update(&ctx, D_0071A730 /* ":" */, 1);
    MD5Update(&ctx, au->realm, strlen(au->realm));
    MD5Update(&ctx, D_0071A730 /* ":" */, 1);
    MD5Update(&ctx, au->password, strlen(au->password));
    MD5Final(digest, &ctx);
    /* Step 3. One variant of the scheme fingerprints that result again, with the server's and the client's one-time
       values. */
    /* algorithm 2 is "MD5-sess" (1 is plain "MD5"). */
    if (au->algorithm == 2) {
        if (au->nonce == 0) {
            goto bad;
        }
        if (au->cnonce == 0) {
        bad:
            return -1;
        }
        MD5Init(&ctx);
        MD5Update(&ctx, digest, 16);
        MD5Update(&ctx, D_0071A730 /* ":" */, 1);
        MD5Update(&ctx, au->nonce, strlen(au->nonce));
        MD5Update(&ctx, D_0071A730 /* ":" */, 1);
        MD5Update(&ctx, au->cnonce, strlen(au->cnonce));
        MD5Final(digest, &ctx);
    }
    /* Step 4. Write the result as hexadecimal digits. */
    cvthex(digest, out);
    return 0;
}

/* Writes the MD5 fingerprint of a block of data as 32 hexadecimal digits. A digest login can use it to vouch for the
   request's body. In: `data`, `len`, the data; `out`, where to write. Out: 0, or -1 when the data or the place to
   write is missing.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c http_md5_hex
int digest_entity(const void *data, unsigned int len, char *out) {
    MD5_CTX ctx;
    unsigned char digest[16];

    if (data == 0 || out == 0) {
        return -1;
    }
    MD5Init(&ctx);
    MD5Update(&ctx, data, len);
    MD5Final(digest, &ctx);
    cvthex(digest, out);
    return 0;
}

extern char D_0071A730[];

extern char D_0071A7A8[];

extern char D_0071A7B8[];

extern char D_0071A7C0[];

/* Works out the final answer of a "digest" login: one MD5 fingerprint that ties together the password's fingerprint,
   the server's one-time value and the request being made. The server makes the same sum and lets the request through
   when the two agree.
   In: `au`, the login details; `ha1`, the first half (from digest_skey); `ha2`, the body's fingerprint, for the
   variant that vouches for the body; `out`, where to write the 32 digits; `flags`, non-zero to leave the method's name
   out. Out: 0, or -1 when a detail is missing.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c digest_response
int digest_response(struct sceHTTPDigest *au, char *ha1, char *ha2, char *out, int flags) {
    MD5_CTX ctx;
    unsigned char digest[16];
    unsigned char resp[16];
    char hexa2[32];
    char ncbuf[9];
    const char *qop;

    /* Step 1. Check the details are there and the method is one of the eight known. */
    if (au == 0) {
        goto bad;
    }
    if (ha1 == 0) {
        goto bad;
    }
    if (out == 0) {
        goto bad;
    }
    if (au->uri == 0) {
        goto bad;
    }
    if (au->nonce == 0) {
        goto bad;
    }
    if (au->method >= 8) {
        goto bad;
    }
    /* Step 2. Fingerprint the request: "METHOD:address", with the body's fingerprint added for that variant. */
    MD5Init(&ctx);
    if (flags == 0) {
        MD5Update(&ctx, digestMethod[au->method], strlen(digestMethod[au->method]));
    }
    MD5Update(&ctx, D_0071A730 /* ":" */, 1);
    MD5Update(&ctx, au->uri, strlen(au->uri));
    if (au->qop == 2) {
        if (ha2 == 0) {
            return -1;
        }
        MD5Update(&ctx, D_0071A730 /* ":" */, 1);
        MD5Update(&ctx, ha2, 32);
    }
    MD5Final(digest, &ctx);
    cvthex(digest, hexa2);
    /* Step 3. Fingerprint the whole: the first half, the server's one-time value, then (when the server asked for the
       stronger form) the request count, the client's one-time value and the form's name, and last the request's
       fingerprint from step 2. */
    MD5Init(&ctx);
    MD5Update(&ctx, ha1, 32);
    MD5Update(&ctx, D_0071A730 /* ":" */, 1);
    MD5Update(&ctx, au->nonce, strlen(au->nonce));
    MD5Update(&ctx, D_0071A730 /* ":" */, 1);
    if (au->qop != 0) {
        if (au->cnonce == 0) {
        bad:
            return -1;
        }
        /* qop (what the login vouches for): 0 none, 1 "auth" (the request), 2 "auth-int" (the request and its body).
           The request count goes in as eight hexadecimal digits ("%08x"). */
        qop = au->qop == 2 ? D_0071A7A8 /* "auth-int" */ : D_0071A7B8 /* "auth" */;
        sprintf(ncbuf, D_0071A7C0 /* "%08x" */, au->nc);
        MD5Update(&ctx, ncbuf, 8);
        MD5Update(&ctx, D_0071A730 /* ":" */, 1);
        MD5Update(&ctx, au->cnonce, strlen(au->cnonce));
        MD5Update(&ctx, D_0071A730 /* ":" */, 1);
        MD5Update(&ctx, qop, strlen(qop));
        MD5Update(&ctx, D_0071A730 /* ":" */, 1);
    }
    MD5Update(&ctx, hexa2, 32);
    /* Step 4. Write the result as hexadecimal digits. */
    MD5Final(resp, &ctx);
    cvthex(resp, out);
    return 0;
}

/* Adds a copy of one set of login details to the end of a list. In: `list`, the list (0 to start one); `data`, the
   details. Out: the new entry, or 0 when memory ran out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c http_append_auth
struct sceHTTPAuthList *addlist(struct sceHTTPAuthList *list, const struct sceHTTPAuth *data) {
    struct sceHTTPAuthList *n;

    /* 72 bytes: one list entry (the links to the next and previous entries, and the login demand). */
    n = (struct sceHTTPAuthList *)xcalloc(1, 72);
    if (n == 0) {
        return 0;
    }
    n->auth = *data;
    while (list != 0 && list->next != 0) {
        list = list->next;
    }
    n->prev = list;
    if (list != 0) {
        list->next = n;
    }
    return n;
}

/* Adds one item to a list that ends with a 0 entry. It asks for the list's memory again on every add, sized to the next
   power of two (2, 4, 8 ... entries) that holds the items and the end mark. parse calls it for each detail of a
   server's login request. In: `list` (0 to start one); `item`. Out: the list, which may have moved, or 0 when memory
   ran out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c http_ptr_array_add
void **addvec(void **list, void *item) {
    void **p;
    void **nl;
    int n;
    int need;
    int cap;

    /* A new list: room for the item and the end mark. */
    if (list == 0) {
        /* Room for two items (4 bytes each): this one and the end mark. */
        list = (void **)xmalloc(8);
        if (list == 0) {
            return 0;
        }
        list[0] = item;
        list[1] = 0;
    } else {
        /* Count the items; double the room (2, 4, 8 ... items of 4 bytes) until the new item and the end mark fit;
           add them. */
        n = 0;
        if (*list != 0) {
            p = list;
            do {
                p++;
                n++;
            } while (*p != 0);
        }
        need = n + 1;
        cap = 2;
        while (need >= cap) {
            cap <<= 1;
        }
        nl = (void **)xrealloc(list, cap * 4);
        if (nl == 0) {
            return 0;
        }
        list = nl;
        list[n] = item;
        list[n + 1] = 0;
    }
    return list;
}

void freevec(void *data);

extern char D_0071A7C8[];

/* Picks the realm (the name of the protected area, shown in a login prompt) out of the server's request for a login.
   The text must read: realm="some name". In: `str`, the text; `out`, where to put a copy of the name. Out: 0, or -1
   when the text does not have that form.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c parseb
int parseb(char *str, char **out) {
    char *end;
    char *tok;
    char *p;
    char *q;
    char c;
    int quote;
    char *val;

    if (str == 0) {
        goto bad;
    }
    if (*str == 0) {
        goto bad;
    }
    goto body;
bad:
    return -1;
body:
    /* Step 1. The first word must be "realm". */
    end = str + strlen(str);
    str = sceHTTPLibSkipWS(str);
    tok = sceHTTPLibSkipToken(str);
    if (tok == str) {
        return -1;
    }
    if (tok == 0) {
        return -1;
    }

    c = *tok;
    *tok = 0;
    if (sceHTTPLibStrcasecmp(str, D_0071A7C8 /* "realm" */) != 0) {
        return -1;
    }
    *tok = c;

    /* Step 2. An equals sign and an opening quote must follow. */
    p = sceHTTPLibSkipWS(tok);
    if (*p != '=') {
        return -1;
    }
    p = sceHTTPLibSkipWS(p + 1);
    if (*p++ != '"') {
        return -1;
    }

    /* Step 3. The name runs to the last quote in the text. */
    quote = '"';
    q = end;
    if (q >= p) {
        do {
            if (*q == quote) {
                tok = q;
                goto found;
            }
            q--;
        } while (q >= p);
    }
    tok = 0;
found:
    if (tok == 0) {
        goto bad;
    }

    /* Step 4. Copy it out. */
    val = sceHTTPLibStrnsave(p, tok - p);
    if (val == 0) {
        goto bad;
    }
    *out = val;
    return 0;
}

extern char D_0071A7D0[];

extern char D_0071A7D8[];

extern char D_0071A7E0[];

extern char D_0071A7E8[];

extern char D_0071A7F0[];

extern char D_0071A7F8[];

extern char D_0071A808[];

extern char D_0071A810[];

extern char D_0071A820[];

extern char D_0071A828[];

/* Finds the last place a character appears in a stretch of text, searching backwards. In: `s`, `e`, the stretch's
   first and last character; `c`, the character. Out: where it is, or 0.
   Name: from open-bn, the published source of Sony's BB Navigator, which has the same function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c http_rfind
static __inline__ char *http_rfind(char *s, char *e, int c) {
    for (; e >= s; e--) {
        if (*e == c) {
            return e;
        }
    }
    return 0;
}

/* Reads the details of a server's request for a "digest" login. They come as a list of name=value items with commas
   between. Only the first of each name counts.
   In: `p`, the text; then where to put each detail. Out: 0 when read, -1 when the text does not have the right form or
   memory ran out (everything copied so far is freed).
   Step map: 1 start empty; 2 for each item, pick out its name; 3 read the value by name; 4 next item; 5 hand back the
   results.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c http_parse_digest_body (with the PS2 library's order of the first zeroings)
int parse(char *p, char **realm_out, char **nonce_out, char **opaque_out, void ***domain_out, int *stale_out,
          int *algorithm_out, int *qop_out) {
    char *q, *semi, *t;
    char c;
    int qop;
    char *end;
    char *realm, *nonce, *opaque;
    void **domain;
    int stale, algorithm;
    char *v;

    /* Step 1. Nothing found yet. */
    if (p == 0 || *p == 0) {
        return -1;
    }
    opaque = 0;
    nonce = 0;
    qop = 0;
    realm = 0;
    domain = 0;
    algorithm = 0;
    stale = 0;
    end = p + strlen(p);
    /* Step 2. Pick out the item's name and note where the next item starts. */
    while (*p != 0) {
        p = sceHTTPLibSkipWS(p);
        q = sceHTTPLibSkipToken(p);
        if (q == p || q == 0) {
            goto fail;
        }
        c = *q;
        *q = 0;
        t = strchr(q + 1, ',');
        semi = t ? t : end;
        /* Step 3. "realm": the protected area's name, in quotes. */
        if (sceHTTPLibStrcasecmp(p, D_0071A7C8 /* "realm" */) == 0 && realm == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            q = http_rfind(p, semi, '"');
            if (q == 0) {
                goto fail;
            }
            if ((realm = sceHTTPLibStrnsave(p, q - p)) != 0) {
                goto next;
            }
            goto fail;
        /* "nonce": the server's one-time value, in quotes. */
        } else if (sceHTTPLibStrcasecmp(p, D_0071A7D0 /* "nonce" */) == 0 && nonce == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            q = http_rfind(p, semi, '"');
            if (q == 0) {
                goto fail;
            }
            if ((nonce = sceHTTPLibStrnsave(p, q - p)) != 0) {
                goto next;
            }
            goto fail;
        /* "opaque": a value to send back unchanged, in quotes. */
        } else if (sceHTTPLibStrcasecmp(p, D_0071A7D8 /* "opaque" */) == 0 && opaque == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            q = http_rfind(p, semi, '"');
            if (q == 0) {
                goto fail;
            }
            if ((opaque = sceHTTPLibStrnsave(p, q - p)) != 0) {
                goto next;
            }
            goto fail;
        /* "stale": true (the last one-time value was too old; try again with this one) or false. */
        } else if (sceHTTPLibStrcasecmp(p, D_0071A7E0 /* "stale" */) == 0 && stale == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            q = sceHTTPLibSkipToken(p);
            if (q == p || q == 0) {
                goto fail;
            }
            c = *q;
            *q = 0;
            if (sceHTTPLibStrcasecmp(p, D_0071A7E8 /* "true" */) == 0) {
                stale = 1;
            } else if (sceHTTPLibStrcasecmp(p, D_0071A7F0 /* "false" */) == 0) {
                stale = 2;
            } else {
                stale = 0;
            }
            *q = c;
        /* "algorithm": MD5, or MD5-sess (the variant with a second fingerprint). */
        } else if (sceHTTPLibStrcasecmp(p, D_0071A7F8 /* "algorithm" */) == 0 && algorithm == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            q = sceHTTPLibSkipToken(p);
            if (q == p || q == 0) {
                goto fail;
            }
            c = *q;
            *q = 0;
            if (sceHTTPLibStrcasecmp(p, D_0071A808 /* "MD5" */) == 0) {
                algorithm = 1;
            } else if (sceHTTPLibStrcasecmp(p, D_0071A810 /* "MD5-sess" */) == 0) {
                algorithm = 2;
            } else {
                algorithm = 0;
            }
            *q = c;
        /* "qop": the forms of protection the server offers, in quotes with commas between: "auth" and "auth-int"
           (which also vouches for the body). */
        } else if (sceHTTPLibStrcasecmp(p, D_0071A820 /* "qop" */) == 0 && qop == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            do {
                q = sceHTTPLibSkipToken(p);
                if (q == p || q == 0) {
                    goto fail;
                }
                c = *q;
                *q = 0;
                if (sceHTTPLibStrcasecmp(p, D_0071A7B8 /* "auth" */) == 0) {
                    qop |= 1;
                } else if (sceHTTPLibStrcasecmp(p, D_0071A7A8 /* "auth-int" */) == 0) {
                    qop |= 2;
                }
                *q = c;
                q = sceHTTPLibSkipWS(q);
                p = sceHTTPLibSkipWS(q + 1);
            } while (*q == ',');
            if (*q != '"') {
                goto fail;
            }
            t = strchr(q + 1, ',');
            semi = t ? t : end;
        /* "domain": the addresses the login covers, in quotes with spaces between. Each is copied into a list. */
        } else if (sceHTTPLibStrcasecmp(p, D_0071A828 /* "domain" */) == 0 && domain == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            do {
                void **nd;
                char *e;

                e = sceHTTPLibSkipToken(p);
                while (*e == '/' || *e == '@') {
                    e = sceHTTPLibSkipToken(e + 1);
                }
                if (e == p) {
                    v = 0;
                } else {
                    if (e == 0) {
                        goto fail;
                    }
                    if ((v = sceHTTPLibStrnsave(p, e - p)) == 0) {
                        goto fail;
                    }
                }
                nd = addvec(domain, v);
                if (nd == 0) {
                    goto fail;
                }
                domain = nd;
                p = sceHTTPLibSkipWS(e);
            } while (*p != '"');
        }
/* Step 4. Move to the next item. */
next:
        p = semi + (*semi == ',');
    }
    /* Step 5. Hand back what was found. */
    *realm_out = realm;
    *nonce_out = nonce;
    *opaque_out = opaque;
    *domain_out = domain;
    *stale_out = stale;
    *algorithm_out = algorithm;
    *qop_out = qop;
    return 0;

/* A failure frees everything copied so far. */
fail:
    if (realm != 0) {
        xfree(realm);
    }
    if (nonce != 0) {
        xfree(nonce);
    }
    if (opaque != 0) {
        xfree(opaque);
    }
    if (domain != 0) {
        freevec(domain);
    }
    return -1;
}

extern char D_0071A830[];
extern char D_0071A840[];
extern char D_0071A848[];
extern char D_0071A850[];

/* Gives the value, 0 to 15, of a hexadecimal digit written with small letters, or -1 when the character is not one.
   Name: from open-bn, the published source of Sony's BB Navigator, which has the same function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static __inline__ int http_hexval(unsigned char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}


/* Reads the details a server sends back after a successful "digest" login (the Authentication-Info header). They come
   as name=value items with commas between.
   In: `p`, the text; then where to put each detail. Out: 0 when read, -1 when the text does not have the right form or
   memory ran out (everything copied so far is freed).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c http_parse_authinfo_value
int parsei(char *p, char **nextnonce_out, char **rspauth_out, char **cnonce_out, int *nc_out, int *qop_out) {
    char *q, *semi, *t;
    char *hex;
    char c;
    char *end;
    char *rspauth, *cnonce, *nextnonce;
    int qop;
    int nc;
    int i, d;

    /* Step 1. Nothing found yet. */
    if (p == 0 || *p == 0) {
        return -1;
    }
    rspauth = 0;
    cnonce = 0;
    nextnonce = 0;
    qop = 0;
    nc = 0;
    end = p + strlen(p);
    /* Step 2. For each item, pick out its name and note where the next item starts. */
    while (*p != 0) {
        p = sceHTTPLibSkipWS(p);
        q = sceHTTPLibSkipToken(p);
        if (q == p || q == 0) {
            goto fail;
        }
        c = *q;
        *q = 0;
        t = strchr(q + 1, ',');
        semi = t ? t : end;
        /* "nextnonce": the one-time value to use for the next request, in quotes. */
        if (sceHTTPLibStrcasecmp(p, D_0071A830 /* "nextnonce" */) == 0 && nextnonce == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            q = http_rfind(p, semi, '"');
            if (q == 0) {
                goto fail;
            }
            if ((nextnonce = sceHTTPLibStrnsave(p, q - p)) != 0) {
                goto next;
            }
            goto fail;
        /* "cnonce": the client's one-time value, sent back, in quotes. */
        } else if (sceHTTPLibStrcasecmp(p, D_0071A840 /* "cnonce" */) == 0 && cnonce == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            q = http_rfind(p, semi, '"');
            if (q == 0) {
                goto fail;
            }
            if ((cnonce = sceHTTPLibStrnsave(p, q - p)) != 0) {
                goto next;
            }
            goto fail;
        /* "rspauth": the server's own proof that it knows the password, in quotes. */
        } else if (sceHTTPLibStrcasecmp(p, D_0071A848 /* "rspauth" */) == 0 && rspauth == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            q = http_rfind(p, semi, '"');
            if (q == 0) {
                goto fail;
            }
            if ((rspauth = sceHTTPLibStrnsave(p, q - p)) != 0) {
                goto next;
            }
            goto fail;
        /* "qop": the form of protection used, "auth" or "auth-int". */
        } else if (sceHTTPLibStrcasecmp(p, D_0071A820 /* "qop" */) == 0 && qop == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            q = sceHTTPLibSkipToken(p);
            if (q == p || q == 0) {
                goto fail;
            }
            c = *q;
            *q = 0;
            if (sceHTTPLibStrcasecmp(p, D_0071A7B8 /* "auth" */) == 0) {
                qop = 1;
            } else if (sceHTTPLibStrcasecmp(p, D_0071A7A8 /* "auth-int" */) == 0) {
                qop = 2;
            } else {
                qop = 0;
            }
            *q = c;
        /* "nc": the request count, as exactly eight hexadecimal digits. */
        } else if (sceHTTPLibStrcasecmp(p, D_0071A850 /* "nc" */) == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            /* Find the eight digits after the "=". `hex` marks where they start.
               match: (for programmers) the digits get their own pointer, `hex`; only that rebuilds the game's code. */
            hex = sceHTTPLibSkipWS(p + 1);
            q = sceHTTPLibSkipToken(hex);
            if (q == 0 || q - hex != 8) {
                goto fail;
            }
            c = *q;
            *q = 0;
            for (i = 0, nc = 0; i < 8; i++) {
                d = http_hexval(hex[i]);
                if (d < 0) {
                    goto fail;
                }
                nc = nc * 16 + d;
            }
            *q = c;
        }
/* Step 3. Move to the next item. */
next:
        p = semi + (*semi == ',');
    }
    /* Step 4. Hand back what was found. */
    *nextnonce_out = nextnonce;
    *cnonce_out = cnonce;
    *rspauth_out = rspauth;
    *nc_out = nc;
    *qop_out = qop;
    return 0;

/* A failure frees everything copied so far. */
fail:
    if (nextnonce != 0) {
        xfree(nextnonce);
    }
    if (cnonce != 0) {
        xfree(cnonce);
    }
    if (rspauth != 0) {
        xfree(rspauth);
    }
    return -1;
}

/* Frees a list of login requests received from a server, with every text each one holds. Out: 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c sceHTTPFreeAuthList
int sceHTTPFreeAuthList(struct sceHTTPAuthList *node) {
    struct sceHTTPAuthList *next;

    while (node != 0) {
        next = node->next;
        if (node->auth.realm) {
            xfree(node->auth.realm);
        }
        if (node->auth.nonce) {
            xfree(node->auth.nonce);
        }
        if (node->auth.opaque) {
            xfree(node->auth.opaque);
        }
        if (node->auth.domain) {
            freevec(node->auth.domain);
        }
        xfree(node);
        node = next;
    }
    return 0;
}

/* Frees the record of what a server sent back after a login, with the texts it holds. Out: 0, or -1 when no record is
   given.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpauth.c sceHTTPFreeAuthInfo
int sceHTTPFreeAuthInfo(struct sceHTTPAuthInfo *p) {
    if (p == 0) {
        return -1;
    }
    if (p->nextnonce) {
        xfree(p->nextnonce);
    }
    if (p->cnonce) {
        xfree(p->cnonce);
    }
    if (p->rspauth) {
        xfree(p->rspauth);
    }
    xfree(p);
    return 0;
}
