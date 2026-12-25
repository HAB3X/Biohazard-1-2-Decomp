// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCD0D8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl3_renegotiate_check: starts a requested renegotiation once no data is waiting in either direction.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD0D8.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct {
    char reserved00[0x8c];
    int readLeft;
    char reserved90[0x14];
    int writeLeft;
    char reserveda8[0x6c];
    int renegotiate, total_renegotiations, num_renegotiations;
} SSL3_STATE;

typedef struct {
    char reserved00[0x30];
    int state;
    char reserved34[0x20];
    SSL3_STATE *s3;
} SSL;

extern int SSL_state(SSL *);

/* Starts the fresh key agreement that was asked for, once nothing is waiting to be read or written. Out: 1 when it
   started.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by ssl3_read.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCD0D8.c func_00BCD0D8
int ssl3_renegotiate_check(SSL *s) {
    int ret = 0;
    if (s->s3->renegotiate) {
        if (((s->s3->readLeft == 0) && (s->s3->writeLeft == 0)) && (!(SSL_state(s) & (0x1000 | 0x2000)))) {
            s->state = 0x04 | (0x1000 | 0x2000);
            s->s3->renegotiate = 0;
            s->s3->num_renegotiations++;
            s->s3->total_renegotiations++;
            ret = 1;
        }
    }
    return ret;
}
