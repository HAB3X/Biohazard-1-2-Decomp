// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD0878.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl2_part_read: after a short SSL 2 read, reports an error message the peer sent, and keeps the bytes received so
   far.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD0878.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions; error report a/b/c: a note kept in a list for
   a developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more is
   one passed up from another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "http/types_5.h"

typedef struct {
    s32 length;
    char *data;
    s32 capacity;
} SSLBuffer;

typedef struct {
    u8 reserved00[0x3c];
    SSLBuffer *init_buf;
    s32 init_num;
} SSL;

extern int ssl_mt_error(int error);

/* SSL 2: notes that a read stopped part-way; when what came is an error message from the other side, notes that
   error. Out: the count when negative, otherwise 0.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by get_server_finished.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD0878.c func_00BD0878
int ssl2_part_read(SSL *s, unsigned long function, int count) {
    unsigned char *data;
    int error;
    /* At the start of a message, at least 3 bytes in, and the first byte 0: the server sent an SSL 2 error message. Its
       next two bytes are the error code; report it under the caller's function number, turned into an SSL fault by
       ssl_mt_error. */
    if (s->init_num == 0 && count >= 3) {
        data = (unsigned char *)s->init_buf->data;
        if (data[0] == 0) {
            error = (data[1] << 8) | data[2];
            ERR_put_error(20, (int)function, ssl_mt_error(error), 0, 0);
        }
    }
    /* A failed read passes its answer on; otherwise count the bytes got so far and give 0 (not finished yet). */
    if (count < 0) {
        return count;
    }
    s->init_num += count;
    return 0;
}
