// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BD8D10.c */
/* netdnas: adds a session to the context's session cache, taking a reference; a session already cached is released
   instead. When the cache is over its limit, the oldest sessions are removed. Returns 1 when the session is new. The
   source path is ./ssl/ssl_sess.c. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8D10.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - control function, command: the one function of a channel or look-up that takes every other request, picked by a
     command number.
   - look-up table (hash table): a table that finds an entry fast through a number worked out from the entry (its
     look-up number).
   - session: one secure connection's agreed keys, kept so a later connection can reuse them.
   - @bug: a mistake in the original code, kept because the game has it.
   - lock: a mark that stops two jobs changing the same record at once.
   - open-bn: the published source of Sony's BB Navigator, which includes this library's source.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006F0730 func_006DFE68
#define func_006E61C0 func_006D58F8
#define func_00708B90 func_006F82C8
#define func_007091A8 func_006F88E0
#define func_006FDF00 func_006ED638
#define func_00708B00 func_006F8238
#define func_006F0700 func_006DFE38
#define D_007793C8 f2_D_0074F6C8
#endif

#include "ssl/netdnas_sslc.h"

typedef struct ssl_ctx_st SSL_CTX;

typedef struct ssl_session_st {
    unsigned char unk00[0x98]; /* 0x00 */
    int references;            /* 0x98 */
    unsigned char unk9C[0x3C]; /* 0x9C */
} SSL_SESSION;

struct ssl_ctx_st {
    unsigned char unk00[0x1C];          /* 0x00 */
    LHASH *sessions;                    /* 0x1C */
    unsigned char unk20[0xC];           /* 0x20 */
    SSL_SESSION *session_cache_tail;    /* 0x2C */
    unsigned char unk30[0x1C];          /* 0x30 */
    struct {
        int sess_connect;
        int sess_connect_renegotiate;
        int sess_connect_good;
        int sess_accept;
        int sess_accept_renegotiate;
        int sess_accept_good;
        int sess_miss;
        int sess_timeout;
        int sess_cache_full;
        int sess_hit;
        int sess_cb_hit;
    } stats;                            /* 0x4C: SSLeay's counters; only sess_cache_full (0x6C) is used here */
    unsigned char unk78[0x50];          /* 0x78 */
};

extern long func_006FDF00(SSL_CTX *ctx, int command, long larg, char *parg); /* likely SSL_CTX_ctrl */
extern void func_00708B90(SSL_SESSION *session);                             /* likely SSL_SESSION_free */
extern void func_007091A8(SSL_CTX *ctx, SSL_SESSION *session);               /* likely SSL_SESSION_list_add */
extern char D_007793C8[];                                                    /* "./ssl/../ssl/ssl_sess.c" */

/* The settings record's control function (func_006FDF00, SSL_CTX_ctrl) answers command 20 (0x14) with the number of
   saved sessions and command 43 (0x2B) with the most it may keep (SSLeay's numbers). */
/* @bug: if the store were over its limit with no oldest session on its list, nothing would change and the repeat
   would never end: the game would hang. */
/* Adds a session to the settings record's store of saved sessions, so a later connection can reuse it. It counts the
   session's new user and holds the settings records' lock throughout. An older session with the same identity is
   replaced and let go of. Otherwise the session also joins the age list, and the oldest sessions are dropped while
   the store holds more than its limit. Out: 1 when the session was new, 0 when it replaced an older one.
   Likely library name: SSL_CTX_add_session (the library's published source in open-bn does the same steps).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD8D10.c func_00BD8D10
int func_00708928(SSL_CTX *ctx, SSL_SESSION *c) {
    int ret = 0;
    SSL_SESSION *s;
    func_006F0730(&c->references, 1, 14, D_007793C8, 281);
    func_006F0700(1 | 8, 12, D_007793C8, 283);
    s = (SSL_SESSION *)func_006E61C0(ctx->sessions, (char *)c);
    if (s == NULL) {
        func_007091A8(ctx, c);
    }
    if (s != NULL) {
        func_00708B90(s);
        ret = 0;
    } else {
        ret = 1;
        if (func_006FDF00(ctx, 43, 0, NULL) > 0) {
            while (func_006FDF00(ctx, 20, 0, NULL) > func_006FDF00(ctx, 43, 0, NULL)) {
                if (!ctx->session_cache_tail) {
                    continue;
                }
                if (!func_00708B00(ctx, ctx->session_cache_tail)) {
                    break;
                } else {
                    ctx->stats.sess_cache_full++;
                }
            }
        }
    }
    func_006F0700(2 | 8, 12, D_007793C8, 319);
    return ret;
}
