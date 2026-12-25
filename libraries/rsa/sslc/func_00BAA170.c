// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA170.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BIO_new_socket: a socket BIO around a descriptor, with a close flag.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA170.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - control function, command: the one function of a channel or look-up that takes every other request, picked by a
     command number.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

s32 BIO_new(s32);

M2C_UNK BIO_int_ctrl(s32, M2C_UNK, s32, s32);

extern s32 *BIO_s_socket(void);

/* Makes a network channel around an open connection (its connection number, `socket`), with command 0x68 (use this
   connection); `closeFlag` says whether freeing the channel closes the connection. Out: the channel, or 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAA170.c func_00BAA170
s32 BIO_new_socket(s32 socket, s32 closeFlag) {
    s32 bio;

    bio = BIO_new(BIO_s_socket());
    if (bio == 0) {
        return 0;
    }
    BIO_int_ctrl(bio, 0x68, closeFlag, socket);
    return bio;
}
