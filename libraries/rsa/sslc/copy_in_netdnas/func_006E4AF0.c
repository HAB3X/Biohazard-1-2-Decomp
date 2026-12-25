// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_006E4AF0.c */
/* netdnas: SSL-C's accessors for a digest method's types. Syphon Filter's decomp matched the same bytes under names
   from its own library; those names do not fit this code.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

/* Gives a fingerprint method's number. SSL-C's EVP_MD_type: the disc check's list of names it shares with the secure
   web program (netdnas.lib.txt) gives EVP_MD_type this address. That list already holds the name, so the C keeps the
   address name.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/medius/medius_41.c GetPlayerCountInSet
int func_006E4AF0(EVP_MD *md) {
    return md->type;
}

/* Gives the kind of key a fingerprint method is signed with. SSL-C's EVP_MD_pkey_type: the disc check's list of names
   it shares with the secure web program (netdnas.lib.txt) gives EVP_MD_pkey_type this address. That list already holds
   the name, so the C keeps the address name.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/medius/medius_41.c GetResourceLimit
int func_006E4AF8(EVP_MD *md) {
    return md->pkey_type;
}
