// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > rsa > rsa_obj.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_obj.c).
   RSA_new, RSA_set_default_meth, RSA_get and RSA_size: SSL-C's RSA object, whose values live in an R_EITEMS list.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - @bug: a mistake in the original code, kept because the game has it.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The code keeps the address names (func_...) of the decomp it came from; each line below turns one into the
   library's own name. */
#define rsa_default_meth_hook D_00718718
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/rsa/rsa_2.h"
#include "rcom/rsa_int.h"

extern PK_METH *(*rsa_default_meth_hook)(void);

/* Makes an empty RSA key record with the default function table, which it asks the installed supplier for (see
   RSA_set_default_meth). Out: the record, or 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj.c RSA_new
RSA *RSA_new(void) {
    return RSA_new_meth((*rsa_default_meth_hook)());
}

/* Installs the supplier: the function RSA_new calls to get the default RSA function table.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj.c RSA_set_default_meth
void RSA_set_default_meth(PK_METH *(*fn)(void)) {
    rsa_default_meth_hook = fn;
}

/* Functions that read a key's list of named values (values kept under a kind and a part number). */
/* Fetches one part of an RSA key from the record's list of named values: the modulus (the large number all of the
   key's sums are done against), one of its exponents (the powers the sums raise to), one of its primes (the two
   numbers that multiply to give the modulus), and so on. `data` and `len` get the part, or nothing.
   @bug: it gives 0, "found", also when the part is missing.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj.c RSA_get
int RSA_get(RSA *r, int component, unsigned char **data, int *len) {
    int result = 0;
    R_EITEM *item;

    result = R_EITEMS_find_item(r->eitems, 16, component, 0, &item, 0);
    if (item != 0) {
        if (data != 0) {
            *data = item->data;
        }
        if (len != 0) {
            *len = item->length;
        }
        return 0;
    } else {
        if (data != 0) {
            *data = 0;
        }
        if (len != 0) {
            *len = 0;
        }
        return 0;
    }
}

/* Gives the length in bytes of an RSA key's modulus (the large number all of the key's sums are done against), which
   is the size of everything the key signs or scrambles. A leading zero byte, which packed numbers carry to show they
   are not negative, is not counted. Out: the length; 0 when the key has none.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj.c RSA_size
int RSA_size(RSA *r) {
    int result = 0;
    R_EITEM *item = 0;
    int index = 0;

    R_EITEMS_find_item(r->eitems, 16, 16, &index, &item, 0);
    if (item != 0) {
        result = item->length;
        if (item->data[0] == 0) {
            result -= 1;
        }
    }
    return result;
}
