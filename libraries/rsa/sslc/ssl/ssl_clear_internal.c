// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > ssl_clear_internal.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_clear.c). SSL_clear and ssl_clear_internal: SSL_clear is a
   wrapper of ssl_clear_internal in SSL-C.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/objects/objects.h"
#include "nethttp/sslc-2.1.0/crypto/lhash/lhash.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"

/* The work of resetting a connection so it can be used again. It drops the session (the saved keys of an earlier
   link) only when that session was left half-done; clears errors, counters and closing marks; empties the message
   area. Then, when `flag` is 0 and there is no session (or this side is a server), it sets the connection's version
   table (its table of functions) back to the default one; otherwise it has the current version reset its own state.
   Out: 1, or 0 with an error noted.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by SSL_accept, SSL_clear,
   SSL_connect and SSL_new.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_clear.c ssl_clear_internal
#line 17

int ssl_clear_internal(s, flag)
SSL *s;
int flag;
{
    int state;

    if (s->method == NULL) {
#line 162 /* the line number is part of the binary */
        SSLerr(SSL_F_SSL_CLEAR, SSL_R_NO_METHOD_SPECIFIED); /* error note: ssl_clear, "no method specified" */
        return (0);
    }

    /* Drop the session only when it was left half-done. */
    if (ssl_clear_bad_session(s)) {
        SSL_SESSION_free(s->session);
        s->session = NULL;
    }

    s->error = 0;
    s->hit = 0;
    s->shutdown = 0;

    state = s->state;
    s->type = 0;

    s->state = (s->new_session) ? (SSL_ST_BEFORE | SSL_ST_ACCEPT) : (SSL_ST_BEFORE | SSL_ST_CONNECT);
    s->version = s->method->version;
    s->client_version = s->version;
    s->rwstate = SSL_NOTHING;
    s->rstate = SSL_ST_READ_HEADER;
    s->read_ahead = s->ctx->default_read_ahead;

    if (s->init_buf != NULL) {
        BUF_MEM_free(s->init_buf);
        s->init_buf = NULL;
    }

    ssl_clear_cipher_ctx(s);
    s->first_packet = 0;

    /* `flag` 0 with no session (or as a server): go back to the default version table; else reset this version. */
    if (!flag && ((s->session == NULL) || (s->handshake_func == SSL_accept))) {
        if (!SSL_set_ssl_method(s, s->ctx->method)) {
            return (0);
        }
    } else {
        s->method->ssl_clear(s);
    }
    return (1);
}
