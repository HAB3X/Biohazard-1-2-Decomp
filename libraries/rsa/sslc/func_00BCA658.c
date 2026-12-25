// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCA658.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl3_send_finished: builds the FINISHED handshake message from both digests (once, in state a) and sends it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA658.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); SSL, TLS,
   handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and certificates is the
   handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct SSL SSL;

typedef struct {
    unsigned char reserved00[0xf8];
    void *finish_dgst1, *finish_dgst2;
} SSL3_STATE;

typedef struct {
    char reserved00[0x14];
    int (*final_finish_mac)(SSL *, void *, void *, unsigned char *, int, unsigned char *);
} SSL3_ENC_METHOD;

typedef struct {
    char reserved00[0x54];
    SSL3_ENC_METHOD *ssl3_enc;
} SSL_METHOD;

typedef struct {
    int length;
    char *data;
} BUF_MEM;

extern struct SSL {
    char reserved00[8];
    SSL_METHOD *method;
    char reserved0c[0x24];
    int state;
    char reserved34[8];
    BUF_MEM *init_buf;
    int init_num, init_off;
    char reserved48[0xc];
    SSL3_STATE *s3;
};

extern int ssl3_do_write(SSL *, int);

/* SSL 3: sends this side's closing message of the opening exchange. It carries a fingerprint of the whole exchange,
   so each side can tell nobody tampered with it.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCA658.c func_00BCA658
int ssl3_send_finished(SSL *s, int a, int b, unsigned char *sender, int slen) {
    unsigned char *p;
    unsigned char *d;
    int i;
    unsigned long l;
    if (s->state == a) {
        d = (unsigned char *)s->init_buf->data;
        p = &d[4];
        i = s->method->ssl3_enc->final_finish_mac(s, s->s3->finish_dgst1, s->s3->finish_dgst2, sender, slen, p);
        if (!i) {
            return -1;
        }
        p += i;
        l = i;
        *(d++) = 20;
        (d[0] = (unsigned char)((l >> 16) & 0xff), d[1] = (unsigned char)((l >> 8) & 0xff),
         d[2] = (unsigned char)(l & 0xff)),
            d += 3;
        s->init_num = ((int)l) + 4;
        s->init_off = 0;
        s->state = b;
    }
    return ssl3_do_write(s, 22);
}
