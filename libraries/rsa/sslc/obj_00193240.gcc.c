// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_00193240.gcc.c */
/* NETHTTP.BIN: SSL-C's shutdown state of a connection.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00193240.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* a connection, as far as these reach it */
typedef struct {
    /* 0x00 */ char unk_00[0x2C];
    /* 0x2C */ int shutdown;
} SSL;

/* Sets a connection's closing marks: whether this side has sent, and whether it has received, the closing message.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193328
void SSL_set_shutdown(SSL *s, int mode) {
    s->shutdown = mode;
}

/* Gives a connection's closing marks.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193330
int SSL_get_shutdown(const SSL *s) {
    return s->shutdown;
}
