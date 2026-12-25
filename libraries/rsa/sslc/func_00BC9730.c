// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC9730.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   get_server_finished: reads SSL 2's SERVER-FINISHED (or a certificate request) and records or checks the session
   identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC9730.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   callback: a function handed over to be run later, when something happens; SSL, TLS, handshake: the agreed way two
   computers set up a scrambled link; the opening exchange of keys and certificates is the handshake. SSL 2, SSL 3 and
   TLS 1 are its versions; session: the keys agreed with one server, kept so the next link can reuse them; error report
   a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the function, c the fault,
   and a fault of 2048 or more is one passed up from another part (2048 plus that part's number). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct SSL SSL;

typedef void (*InfoCallback)(SSL *, int, int);

typedef struct {
    char reserved00[0x7c];
    InfoCallback info;
} SSL_CTX;

typedef struct {
    int length;
    char *data;
} BUF_MEM;

typedef struct {
    char reserved00[0x44];
    int session_id_length;
    unsigned char session_id[32];
} SSL_SESSION;

extern struct SSL {
    char reserved00[0x30];
    int state;
    char reserved34[8];
    BUF_MEM *init_buf;
    int init_num;
    char reserved44[0x18];
    int hit;
    char reserved60[0x50];
    SSL_SESSION *session;
    char reservedb4[0xc];
    InfoCallback info;
    char reservedc4[0x18];
    SSL_CTX *ctx;
    char reservede0[0x20];
    unsigned long options;
};

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int memcmp_call(const void *, const void *, unsigned int) __asm__("memcmp");

extern int ssl2_read(SSL *, char *, int), ssl2_part_read(SSL *, int, int);

extern void ERR_put_error(int, int, int, char *, int), ssl2_return_error(SSL *, int);

extern void *memcpy(void *, const void *, unsigned int);

extern int memcmp_call(const void *, const void *, unsigned int);

/* SSL 2: reads one message type byte, which must be the server's closing message (6) or a request for our
   certificate (7), and after a 6 the server's 16-byte session number. Out: 1 when done, a value of 0 or less while more
   data is needed or on an error.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC9730.c func_00BC9730
int get_server_finished(SSL *s) {
    unsigned char *buf;
    unsigned char *p;
    int i;
    buf = (unsigned char *)s->init_buf->data;
    p = buf;
    /* First part (state 0x1070): read the one type byte. A short read is passed to ssl2_part_read, which answers for a
       wait or a fault. */
    if (s->state == (0x70 | 0x1000)) {
        i = ssl2_read(s, (char *)(&buf[s->init_num]), 1 - s->init_num);
        if (i < (1 - s->init_num)) {
            return ssl2_part_read(s, 108, i);
        }
        s->init_num = i;
        /* Type 7: the server asks for our certificate. Tell the info callback (when one is set) that the connection
           goes on (0x1001), move to sending the certificate (state 0x1050) and give 1. */
        if ((*p) == 7) {
            InfoCallback cb;
            s->state = 0x1091;
            if (s->info) {
                cb = s->info;
            } else if (s->ctx->info) {
                cb = s->ctx->info;
            } else {
                cb = 0;
            }
            if (cb) {
                cb(s, 0x1001, 1);
            }
            s->state = 0x50 | 0x1000;
            return 1;
        } else if ((*p) != 6) {
            /* Neither 6 (the server's closing message) nor 7: type 0 is an error message from the server; any other
               type gets an error sent back. Both are faults (-1). */
            if (p[0] != 0) {
                ssl2_return_error(s, 0x0000);
                /* Error report 20/108/212 (SSL): a message of the wrong kind arrived. */
                ERR_put_error(20, 108, 212, (void *)0, 0);
            } else {
                /* Error report 20/108/200 (SSL): the server sent an error message. */
                ERR_put_error(20, 108, 200, (void *)0, 0);
            }
            return -1;
        }
        /* Type 6: go on to the session number (state 3 here; any state but 0x1070 resumes at the next read). */
        s->state = 0x03;
        s->init_num = 0;
    }
    /* Read the 16-byte session number, waiting for all of it. */
    i = ssl2_read(s, (char *)(&buf[s->init_num]), 16 - s->init_num);
    if (i < (16 - s->init_num)) {
        return ssl2_part_read(s, 108, i);
    }
    /* A new session keeps the number. A session taken up again must have the same number, unless option bit 0x1 says
       not to check. */
    if (!s->hit) {
        s->session->session_id_length = 16;
        memcpy(s->session->session_id, p, 16);
    } else {
        if (!(s->options & 0x00000001L)) {
            if (memcmp_call(buf, s->session->session_id, (unsigned int)s->session->session_id_length) != 0) {
                ssl2_return_error(s, 0x0000);
                /* Error report 20/108/231 (SSL): the server's session number differs from the one asked for. */
                ERR_put_error(20, 108, 231, (void *)0, 0);
                return -1;
            }
        }
    }
    return 1;
}
