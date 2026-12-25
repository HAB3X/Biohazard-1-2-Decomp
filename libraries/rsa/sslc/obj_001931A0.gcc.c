// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_001931A0.gcc.c */
/* NETHTTP.BIN: SSL-C's BIO callback and its argument.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001931A0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* a BIO, as far as these reach it */
typedef struct {
    /* 0x00 */ void *method;
    /* 0x04 */ long (*callback)();
    /* 0x08 */ char *cb_arg;
} BIO;

/* Sets the watcher function a data channel tells about each read, write and command.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by sceHTTPSOpen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/misc/obj_001931A0.gcc.c func_001931A0
void BIO_set_cb(BIO *bio, long (*cb)()) {
    bio->callback = cb;
}

/* Gives a data channel's watcher function.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/misc/obj_001931A0.gcc.c func_001931A8
void *BIO_get_cb(BIO *bio) {
    return bio->callback;
}

/* Sets the value handed to a data channel's watcher function.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/misc/obj_001931A0.gcc.c func_001931B0
void BIO_set_cb_arg(BIO *bio, char *arg) {
    bio->cb_arg = arg;
}

/* Gives the value handed to a data channel's watcher function.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/misc/obj_001931A0.gcc.c func_001931B8
char *BIO_get_cb_arg(BIO *bio) {
    return bio->cb_arg;
}
