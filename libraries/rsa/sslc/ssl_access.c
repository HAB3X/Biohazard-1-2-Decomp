// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl_access.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: the SSL / SSL_CTX / SSL_SESSION accessors and the protocol methods'
   small entries. Names from the game's symbol lists (MH1's symbols); the layouts below are only what these
   functions read.
   The words these comments use are explained in libraries/README.md. */

typedef struct ssl_ctx_st SSL_CTX;

typedef struct {
    unsigned char unk0[0xB0];
    void *session;              /* 0xB0 */
    int verify_mode;            /* 0xB4 */
    int verify_depth;           /* 0xB8 */
    int (*verify_cb)();         /* 0xBC */
    void (*info_cb)();          /* 0xC0 */
    void (*alert_info_cb)();    /* 0xC4 */
    char *alert_info_arg;       /* 0xC8 */
    unsigned char unkCC[0xDC - 0xCC];
    SSL_CTX *ctx;               /* 0xDC */
    unsigned char unkE0[0xE8 - 0xE0];
    long verify_result;         /* 0xE8 */
} SSL;

typedef struct {
    unsigned char unk0[0x14];
    unsigned char master_key[0x44 - 0x14];  /* 0x14 */
    int session_id_length;      /* 0x44 */
} SSL_SESSION;

extern char D_00719950[];

/* Gives the number of SSL 2 cipher choices the library knows: 8.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by ssl23_num_ciphers; the
   library reaches it through a table of functions. */
int ssl2_num_ciphers(void) {
    return 8;
}

/* Gives a connection's certificate-checking mode (whether the other side must show a certificate).
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it. */
int SSL_get_verify_mode(SSL *s) {
    return s->verify_mode;
}

/* Gives how long a chain of certificates a connection accepts.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by sslcert_do_verify_cb. */
int SSL_get_verify_depth(SSL *s) {
    return s->verify_depth;
}

/* Sets a connection's certificate-checking mode and the program's function that may overrule each step of the check.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it. */
void SSL_set_verify(SSL *s, int mode, int (*cb)()) {
    s->verify_mode = mode;
    s->verify_cb = cb;
}

/* Sets how long a chain of certificates a connection accepts.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it. */
void SSL_set_verify_depth(SSL *s, int depth) {
    s->verify_depth = depth;
}

/* Gives the settings record a connection was made from.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it. */
SSL_CTX *SSL_get_SSL_CTX(SSL *s) {
    return s->ctx;
}

/* Sets the function a connection tells about each step of its opening exchange.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by sceHTTPSOpen. */
void SSL_set_info_cb(SSL *s, void (*cb)()) {
    s->info_cb = cb;
}

/* Sets the function a connection tells about each alert, and the value handed to it.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by sceHTTPSOpen. */
void SSL_set_alert_info_cb(SSL *s, void (*cb)(), char *arg) {
    s->alert_info_cb = cb;
    s->alert_info_arg = arg;
}

/* Sets the stored result of a connection's certificate check.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it. */
void SSL_set_verify_result(SSL *s, long r) {
    s->verify_result = r;
}

/* Gives the result of a connection's certificate check: 0 when the chain held, otherwise the reason it failed.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it. */
long SSL_get_verify_result(SSL *s) {
    return s->verify_result;
}

/* Loading the texts of the library's error messages: this build leaves them out, so it does nothing.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by https_init_common. */
void SSL_load_error_strings(void) {
}

/* Gives a connection's session.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it. */
void *SSL_get_session(SSL *s) {
    return s->session;
}

/* Gives where a session keeps its master secret.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it. */
unsigned char *SSL_SESSION_get_master_key(SSL_SESSION *s) {
    return s->master_key;
}

/* Gives the length of a session's identity number.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it. */
int SSL_SESSION_get_session_id_length(SSL_SESSION *s) {
    return s->session_id_length;
}

/* Gives the secure-connection layer's block of shared settings (the one copy, D_00719950, that holds the installed
   tables and the SSL 3 scrambling steps the version tables are filled in from).
    Used by the game's secure (HTTPS) online link and the DNAS check (Sony's
   online disc check); called by SSL_CTX_free, SSL_CTX_new, SSL_free and others. */
void *get_sslc_global(void) {
    return D_00719950;
}

/* A do-nothing function for places that need one: gives back the value it is given.
    Used by the game's secure (HTTPS) online link and the DNAS check (Sony's
   online disc check); X509_verify_cert and internal_verify pass it on to be called. */
void *null_cb(void *x) {
    return x;
}
