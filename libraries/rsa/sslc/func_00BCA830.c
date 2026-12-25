// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCA830.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl3_send_change_cipher_spec: builds the one-byte change cipher spec record (once, in state a) and sends it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA830.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); SSL, TLS, handshake: the agreed
   way two computers set up a scrambled link; the opening exchange of keys and certificates is the handshake. SSL 2, SSL
   3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct buf_mem_st {
    unsigned char reserved_00[4];
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;

typedef struct ssl_st {
    unsigned char reserved_00[48];
    int state;
    unsigned char reserved_34[8];
    BUF_MEM *init_buf;
    int init_num;
    int init_off;
    unsigned char reserved_48[128];
} SSL;

extern int ssl3_do_write(SSL *s, int type);

/* SSL 3: sends the one-byte message that says "from here on I use the keys we agreed".
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCA830.c func_00BCA830
int ssl3_send_change_cipher_spec(SSL *s, int a, int b) {
    unsigned char *p;
    if (s->state == a) {
        p = (unsigned char *)s->init_buf->data;
        *p = 1;
        s->init_num = 1;
        s->init_off = 0;
        s->state = b;
    }
    return ssl3_do_write(s, 20);
}
