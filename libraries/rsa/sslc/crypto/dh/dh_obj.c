// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > dh > dh_obj.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (dh_obj.c). DH_set, DH_get, DH_generate_key, DH_compute_key and
   DH_params_dup of SSL-C: the DH object keeps its key in an R_EITEMS list and works through a PK_CTX.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - Diffie-Hellman (DH): a way for two sides to agree a shared secret number over an open line.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/dh/dh.h"

/* Stores one part of a Diffie-Hellman key (`component`: 1 the prime, 2 the base, 3 the private number, 4 the public
   number) in the record's list of named values (values kept under a kind and a part number). Out: the list's answer:
   0 when stored, else an error number.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/dh/dh_obj.c DH_set
int DH_set(DH *dh, int component, unsigned char *data, int len) {
    int ret;

    ret = R_EITEMS_add(dh->eitems, 18, component, 2, (int)data, len, 18);
    return ret;
}

/* Fetches one part of a Diffie-Hellman key (see DH_set for the part numbers) from the record's list of named values.
   When the list lacks it, it asks the key work area once, stores what that gives in the list and looks again. Out: 0
   when found (with `data` and `len` set to the part), 1 when not (with both set to nothing).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/dh/dh_obj.c DH_get
int DH_get(DH *dh, int component, unsigned char **data, int *len) {
    int result = 1;
    R_EITEM *item = 0;
    int found;
    R_EITEM local;

retry:
    found = R_EITEMS_find_item(dh->eitems, 18, component, 0, &item, 0);
    if (found == 0) {
        if (data != 0) {
            *data = item->data;
        }
        if (len != 0) {
            *len = item->length;
        }
        return 0;
    } else {
        if (dh->pk_ctx != 0 && result != 0) {
            R_EITEM_init(&local);
            result = 0;
            if (PK_get_eitem(dh->pk_ctx, &local, (void *)component, 0) != 0) {
                goto tail;
            }

            if (local.length == 0) {
                R_EITEM_free(&local);
                goto tail;
            }

            if (R_EITEMS_add(dh->eitems, 18, component, 2, (int)local.data, local.length, 18) != 0) {
                R_EITEM_free(&local);
                goto tail;
            }
            R_EITEM_free(&local);
            goto retry;
        }

    tail:
        if (data != 0) {
            *data = 0;
        }
        if (len != 0) {
            *len = 0;
        }
        return 1;
    }
}

/* Works out the shared secret from this side's Diffie-Hellman key and the other side's public number (`pub`), into
   `key` (room for `max_len` bytes). The first time, it hands the record's method and values to the key work area and
   sets mark 0x100 so that is not done again. Out: the secret's length in bytes, or 0 on failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/dh/dh_obj.c DH_compute_key
int DH_compute_key(unsigned char *key, int *out_len, unsigned int max_len, unsigned char *pub, unsigned int pub_len,
                   DH *dh) {
    int result;
    int secret_len;

    if ((dh->flags & 0x100) == 0) {
        dh->flags = dh->flags | 0x100;
        PK_CTX_set(dh->pk_ctx, dh->meth, dh->eitems, 0, 0);
    }

    result = PK_phase2(dh->pk_ctx, key, &secret_len, max_len, pub, pub_len, 0);
    if (out_len != 0) {
        *out_len = secret_len;
    }
    return (result == 0) ? secret_len : 0;
}

/* Makes a copy of a Diffie-Hellman record with only the numbers both sides share (the prime and the base): it copies
   every value, then drops parts 3 and 4 (the private and the public number). Out: the copy, or 0 on failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/dh/dh_obj.c DH_params_dup
DH *DH_params_dup(DH *dh) {
    DH *ret = 0;

    ret = DH_new_meth(dh->meth);
    if (ret == 0) {
        goto err;
    }

    if (!R_EITEMS_dup(ret->eitems, dh->eitems, 18)) {
        goto err;
    }

    R_EITEMS_delete(ret->eitems, 18, 3, 0);
    R_EITEMS_delete(ret->eitems, 18, 4, 0);
    return ret;

err:
    if (ret != 0) {
        DH_free(ret);
    }
    return 0;
}
