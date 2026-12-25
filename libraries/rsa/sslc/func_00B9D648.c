// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9D648.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_d2i_fp.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9D648.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - control function, command: the one function of a channel or look-up that takes every other request, picked by a
     command number.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

s32 ASN1_d2i_bio(s32, s32, s32, s32);

s32 BIO_new(s32);

M2C_UNK BIO_free(s32);

M2C_UNK BIO_ctrl(s32, M2C_UNK, M2C_UNK, s32);

extern s32 *BIO_s_file(void);

M2C_UNK ERR_put_error(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

/* Reads a whole packed record (such as a certificate) from an open file: it makes a file channel, gives it the file
   with command 0x6A (use this open file), and lets ASN1_d2i_bio do the reading with the given unpacking function.
   Out: the unpacked record, or 0 (an error noted when the channel cannot be made).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9D648.c func_00B9D648
s32 ASN1_d2i_fp(s32 newItem, s32 decode, s32 fp, s32 item) {
    s32 result;
    s32 bio;

    bio = BIO_new(BIO_s_file());
    if (bio == 0) {
        ERR_put_error(0xD, 0x69, 0x807, 0, 0);
        return 0;
    }
    BIO_ctrl(bio, 0x6A, 0, fp);
    result = ASN1_d2i_bio(newItem, decode, bio, item);
    BIO_free(bio);
    return result;
}
