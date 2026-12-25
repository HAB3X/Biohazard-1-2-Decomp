// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_001419B0.gcc.c */
/* NETHTTP.BIN: small getters of SSL-C's connections and certificate verification.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001419B0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* a connection, as far as these reach it */
typedef struct {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ int rwstate;
    /* 0x1C */ char unk_1C[0x10];
    /* 0x2C */ int shutdown;
    /* 0x30 */ int state;
    /* 0x34 */ char unk_34[0x98];
    /* 0xCC */ void (*app_data_cb)();
} SSL;

/* a certificate verification's state, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x28];
    /* 0x28 */ void *current_cert;
} X509_STORE_CTX;

/* Says what a connection is waiting for: nothing, to read, to write, or a certificate look-up.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by SSL_get_error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A28
int SSL_want(const SSL *s) {
    return s->rwstate;
}

/* Gives the certificate the chain check is looking at.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); SSLCERT_normal_setup passes it on
   to be called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A48
void *X509_STORE_CTX_get_current_cert(const X509_STORE_CTX *ctx) {
    return ctx->current_cert;
}

/* Gives the step of the opening exchange a connection has reached.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by SSL_accept,
   SSL_connect, SSL_do_handshake and others.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A68
int SSL_state(const SSL *s) {
    return s->state;
}

/* Gives the program's own function stored on a connection.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A78
void *SSL_get_app_data_cb(const SSL *s) {
    return s->app_data_cb;
}
