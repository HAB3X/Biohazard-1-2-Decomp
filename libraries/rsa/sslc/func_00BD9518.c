// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD9518.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_SESSION_list_remove: unlinks a session from the context's cache list, whose end links point at the context's
   head and tail fields.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9518.c.
   Words: session: the keys agreed with one server, kept so the next link can reuse them. Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct ssl_session_st {
    unsigned char reserved_00[196];
    struct ssl_session_st *prev;
    struct ssl_session_st *next;
} SSL_SESSION;

typedef struct ssl_ctx_st {
    unsigned char reserved_00[40];
    struct ssl_session_st *session_cache_head;
    struct ssl_session_st *session_cache_tail;
    unsigned char reserved_30[144];
} SSL_CTX;

/* Takes a session out of the store's chain of sessions in order of age.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by SSL_SESSION_list_add and SSL_SESSION_new.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD9518.c func_00BD9518
void SSL_SESSION_list_remove(SSL_CTX *ctx, SSL_SESSION *s) {
    if ((s->next == ((void *)0)) || (s->prev == ((void *)0))) {
        return;
    }
    if (s->next == ((SSL_SESSION *)(&ctx->session_cache_tail))) {
        if (s->prev == ((SSL_SESSION *)(&ctx->session_cache_head))) {
            ctx->session_cache_head = (void *)0;
            ctx->session_cache_tail = (void *)0;
        } else {
            ctx->session_cache_tail = s->prev;
            s->prev->next = (SSL_SESSION *)(&ctx->session_cache_tail);
        }
    } else {
        if (s->prev == ((SSL_SESSION *)(&ctx->session_cache_head))) {
            ctx->session_cache_head = s->next;
            s->next->prev = (SSL_SESSION *)(&ctx->session_cache_head);
        } else {
            s->next->prev = s->prev;
            s->prev->next = s->next;
        }
    }
    s->prev = (s->next = (void *)0);
}
