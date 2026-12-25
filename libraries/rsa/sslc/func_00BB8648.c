// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB8648.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   OBJ_create_objects: registers objects from lines of "oid shortname long name" read from a BIO, returning how many.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8648.c.
   Words: BIO: SSL-C's stand-in for a file or a network line, so code reads and writes without caring which; object
   number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate field. Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define _ctype_ D_002193E8
#include "http/ssleay_091b_types.h"
#ifdef VERSION_F2

/* File 2 names only _ctype_ + 1, the address the code reaches (D_002193E9, File 1's name for it) */
extern const char D_002193E9[];

#define _ctype_ (D_002193E9 - 1)
#else

extern const char _ctype_[];

#endif

extern int BIO_gets(BIO *bp, char *buf, int size);

extern int OBJ_create(char *oid, char *sn, char *ln);

/* Reads lines of "numbers short-name long-name" from a data channel and adds each as a method name. Out: how many
   were added.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Nothing in the game calls it; it came with
   the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB8648.c func_00BB8648
int OBJ_create_objects(BIO *in) {
    char buf[512];
    int i;
    int num = 0;
    char *o;
    char *s;
    char *l = (void *)0;
    /* Read one line at a time (at most 512 characters); stop at the end of the data. */
    for (;;) {
        s = (o = (void *)0);
        i = BIO_gets(in, buf, 512);
        if (i <= 0) {
            return num;
        }
        /* Cut off the line end. A line must start with a letter or a digit (the _ctype_ table sorts characters);
           anything else ends the reading. */
        buf[i - 1] = '\0';
        if (!((_ctype_ + 1)[(unsigned)buf[0]] & ((01 | 02) | 04))) {
            return num;
        }
        /* The first word is the dotted numbers (digits and dots). */
        o = (s = buf);
        while (((_ctype_ + 1)[(unsigned)(*s)] & 04) || ((*s) == '.')) {
            s++;
        }

        /* After spaces, the second word is the short name; after more spaces, the rest is the long name. Either may be
           missing. */
        if ((*s) != '\0') {
            *(s++) = '\0';
            while ((_ctype_ + 1)[(unsigned)(*s)] & 010) {
                s++;
            }

            if ((*s) == '\0') {
                s = (void *)0;
            } else {
                l = s;
                while (((*l) != '\0') && (!((_ctype_ + 1)[(unsigned)(*l)] & 010))) {
                    l++;
                }

                if ((*l) != '\0') {
                    *(l++) = '\0';
                    while ((_ctype_ + 1)[(unsigned)(*l)] & 010) {
                        l++;
                    }

                    if ((*l) == '\0') {
                        l = (void *)0;
                    }
                } else {
                    l = (void *)0;
                }
            }
        } else {
            s = (void *)0;
        }
        /* Add the name; stop at the first that cannot be added. */
        if ((o == 0) || ((*o) == '\0')) {
            return num;
        }
        if (!OBJ_create(o, s, l)) {
            return num;
        }
        num++;
    }
}
