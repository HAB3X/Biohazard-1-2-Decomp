// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > SSL_SESSION_get_master_key_length.c */
/* NETHTTP.BIN: small getters of SSL-C's digests and sessions.
   The bytes are those of CRI accessors; the layouts are only what these read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct {
    /* 0x00 */ int type;
    /* 0x04 */ int pkey_type;
    /* 0x08 */ int md_size;
    /* 0x0C */ char unk_0C[0x28];
    /* 0x34 */ int block_size;
} EVP_MD;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ int master_key_length;
    /* 0x14 */ char unk_14[0x80];
    /* 0x94 */ void *peer;
} SSL_SESSION;

/* Gives the length in bytes of a session's master secret, the shared secret both sides worked out when they connected.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxb.c ADXB_GetBlkSmpl
int SSL_SESSION_get_master_key_length(const SSL_SESSION *s) {
    return s->master_key_length;
}

/* Gives the size of the blocks a fingerprint method works in, in bytes.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxb.c ADXB_GetLpEndOfst
int EVP_MD_block_size(const EVP_MD *md) {
    return md->block_size;
}

/* Gives the kind of key a fingerprint method is signed with.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxb.c ADXB_GetStat
int EVP_MD_pkey_type(const EVP_MD *md) {
    return md->pkey_type;
}

/* Gives the certificate (the other side's signed proof of who it is) shown in a session.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxb.c ADXB_GetDecDtLen
void *SSL_SESSION_get_peer_certificate(const SSL_SESSION *s) {
    return s->peer;
}

/* Gives the length of the fingerprint a method makes, in bytes (16 for MD5, 20 for SHA-1). The random-byte maker uses
   it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxb.c ADXB_GetAdxpd
int EVP_MD_size(const EVP_MD *md) {
    return md->md_size;
}
