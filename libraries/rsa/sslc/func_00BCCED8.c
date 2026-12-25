// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCCED8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl3_read: reads application data, trying once more as a handshake when the first attempt was interrupted by
   renegotiation.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCCED8.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern int *__errno(void);

extern unsigned long ERR_get_error(void);

typedef struct ssl_st {
    unsigned char reserved_00[28];
    int in_handshake;
    unsigned char reserved_20[52];
    struct ssl3_ctx_st *s3;
    unsigned char reserved_58[112];
} SSL;

typedef struct ssl3_ctx_st {
    unsigned char reserved_00[276];
    int renegotiate;
    unsigned char reserved_118[8];
    int in_read_app_data;
    unsigned char reserved_124[572];
} SSL3_CTX;

extern int ssl3_read_bytes(SSL *s, int type, char *buf, int len);

extern int ssl3_renegotiate_check(SSL *s);

/* Reads application data from an SSL 3 or TLS connection. Out: the bytes read; 0 or less when nothing came or on an
   error.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by ssl3_peek.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCCED8.c func_00BCCED8
int ssl3_read(SSL *s, char *buf, int len) {
    int ret;
    *__errno() = 0;
    if (s->s3->renegotiate) {
        ssl3_renegotiate_check(s);
    }
    s->s3->in_read_app_data = 1;
    ret = ssl3_read_bytes(s, 23, buf, len);
    if ((ret == (-1)) && (s->s3->in_read_app_data == 0)) {
        ERR_get_error();
        s->s3->in_read_app_data = 0;
        s->in_handshake++;
        ret = ssl3_read_bytes(s, 23, buf, len);
        s->in_handshake--;
    } else {
        s->s3->in_read_app_data = 0;
    }
    return ret;
}
