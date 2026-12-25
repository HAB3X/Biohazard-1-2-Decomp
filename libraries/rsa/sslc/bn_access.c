// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > bn_access.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: small big-number functions. Names from the game's symbol lists (MH1's
   symbols).
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct {
    unsigned int *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;

/* The big number 1, a 20-byte (0x14) record; the address name is all the tree has. */
extern BIGNUM D_0071B420;

/* Gives the ready-made big number 1.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
BIGNUM *BN_value_one(void) {
    return &D_0071B420;
}
