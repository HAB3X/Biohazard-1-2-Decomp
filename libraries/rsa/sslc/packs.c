/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > packs.c */
/* NETHTTP.BIN: SSL-C's EVP_CIPHER_nid, built byte for byte like Monster Hunter 2's Pack_Count (the first word of what
   it is given).
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/packs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* a cipher method, as far as this reaches it */
typedef struct {
    /* 0x00 */ int nid;
} EVP_CIPHER;

/* Gives a scrambling method's number.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by EVP_OBJ_add_cipher.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x003362E0
// src: MH1-SYM dnas_net 0x00A2AD28
int EVP_CIPHER_nid(const EVP_CIPHER *cipher) {
    return cipher->nid;
}
