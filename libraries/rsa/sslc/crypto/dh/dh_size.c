// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > dh > dh_size.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (dh_size.c).
   DH_size: the length of the prime in bytes, not counting a leading zero.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - Diffie-Hellman (DH): a way for two sides to agree a shared secret number over an open line.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "rcom/r_eitems.h"
#include "ssl/crypto/dh/dh.h"

/* Gives the length in bytes of a Diffie-Hellman key's prime (the large number the sums are done against), which is
   also the length of its shared secrets. A leading zero byte, which packed numbers carry to show they are not
   negative, is not counted. Out: the length; 0 when the record has no prime.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/dh/dh_size.c DH_size
int DH_size(DH *dh) {
    R_EITEM *item;
    int result = 0;

    if (R_EITEMS_find_item(dh->eitems, 18, 1, 0, &item, 0) == 0) {
        result = item->length;
        if (result > 0) {
            if (item->data[0] == 0) {
                result -= 1;
            }
        }
    }
    return result;
}
