// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD8D10.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8D10.c.
   Words: session: the keys agreed with one server, kept so the next link can reuse them; reference count: how many
   parts of the program still use a record; it is freed when that reaches 0; LHASH: SSL-C's hash table, which grows and
   shrinks as entries come and go. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern char D_0071F558[];

typedef struct lhash_st LHASH;

extern char *lh_insert(LHASH *lh, char *data);

extern void R_lock_ctrl(int mode, int type, char *file, int line);

extern int R_locked_add(int *pointer, int amount, int type, char *file, int line);

typedef struct ssl_ctx_st SSL_CTX;

typedef struct ssl_session_st {
    unsigned char reserved_00[152];
    int references;
    unsigned char reserved_9c[60];
} SSL_SESSION;

extern struct ssl_ctx_st {
    unsigned char reserved_00[28];
    struct lhash_st *sessions;
    unsigned char reserved_20[12];
    struct ssl_session_st *session_cache_tail;
    unsigned char reserved_30[28];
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
    } stats;
    unsigned char reserved_78[80];
};

extern long SSL_CTX_ctrl(SSL_CTX *ctx, int cmd, long larg, char *parg);

extern int ssl_ctx_remove_session_nolock(SSL_CTX *ctx, SSL_SESSION *c);

extern void SSL_SESSION_free(SSL_SESSION *ss);

extern void SSL_SESSION_list_add(SSL_CTX *ctx, SSL_SESSION *s);

/* Adds a session to the settings record's store of saved sessions, so a later connection can pick it up. An older
   session with the same identity is replaced, and the oldest are dropped when the store is over its limit. Out: 1
   when added.
   @bug: while the cache is over its size and session_cache_tail is null, the loop never ends.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD8D10.c func_00BD8D10
int SSL_CTX_add_session(SSL_CTX *ctx, SSL_SESSION *c) {
    int ret = 0;
    SSL_SESSION *s;
    /* Count one more user of the session (the store holds it now), and lock the settings record (lock number 12) while
       the store changes. The file name and lines go to the lock's own checks. */
    R_locked_add(&c->references, 1, 14, D_0071F558, 281);
    R_lock_ctrl(1 | 8, 12, D_0071F558, 283);
    /* File the session by its number. A new one also goes to the front of the most-recent list. */
    s = (SSL_SESSION *)lh_insert(ctx->sessions, (char *)c);
    if (s == ((void *)0)) {
        SSL_SESSION_list_add(ctx, c);
    }
    /* It replaced an older one with the same number: let go of the old one; the answer is 0. */
    if (s != ((void *)0)) {
        SSL_SESSION_free(s);
        ret = 0;
    } else {
        ret = 1;
        /* When the store has a size limit (command 43 reads it), drop the oldest sessions (the tail of the list) while
           the count (command 20) is over it (the bug in the opening is here). */
        if (SSL_CTX_ctrl(ctx, 43, 0, (void *)0) > 0) {
            while (SSL_CTX_ctrl(ctx, 20, 0, (void *)0) > SSL_CTX_ctrl(ctx, 43, 0, (void *)0)) {
                if (!ctx->session_cache_tail) {
                    continue;
                }
                if (!ssl_ctx_remove_session_nolock(ctx, ctx->session_cache_tail)) {
                    break;
                } else {
                    ctx->stats.sess_cache_full++;
                }
            }
        }
    }
    /* Unlock the settings record. */
    R_lock_ctrl(2 | 8, 12, D_0071F558, 319);
    return ret;
}
