// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > bn_access.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: small big-number functions. Names from the game's symbol lists (MH1's
   symbols).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct {
    unsigned int *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;

/* 0x14 */
extern BIGNUM D_0071B420;

/* Gives the ready-made big number 1.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
BIGNUM *BN_value_one(void) {
    return &D_0071B420;
}
