// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > SSL_SESSION_get_master_key_length.c */
/* NETHTTP.BIN: small getters of SSL-C's digests and sessions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md. */

#include <stdio.h>
#include "nethttp/sslc-2.1.0/ssl/ssl.h"

/* Gives the length in bytes of a session's master secret, the shared secret both sides worked out when they connected.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check. */
// src: DW4 src/cri/adxb.c ADXB_GetBlkSmpl
int SSL_SESSION_get_master_key_length(SSL_SESSION *s) {
    return s->master_key_length;
}

/* Gives the size of the blocks a fingerprint method works in, in bytes.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check. */
// src: DW4 src/cri/adxb.c ADXB_GetLpEndOfst
int EVP_MD_block_size(EVP_MD *md) {
    return md->block_size;
}

/* Gives the kind of key a fingerprint method is signed with.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online. */
// src: DW4 src/cri/adxb.c ADXB_GetStat
int EVP_MD_pkey_type(EVP_MD *md) {
    return md->pkey_type;
}

/* Gives the certificate (the other side's signed proof of who it is) shown in a session.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check. */
// src: DW4 src/cri/adxb.c ADXB_GetDecDtLen
X509 *SSL_SESSION_get_peer_certificate(SSL_SESSION *s) {
    return s->peer;
}

/* Gives the length of the fingerprint a method makes, in bytes (16 for MD5, 20 for SHA-1). The random-byte maker uses
   it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check. */
// src: DW4 src/cri/adxb.c ADXB_GetAdxpd
int EVP_MD_size(EVP_MD *md) {
    return md->md_size;
}
