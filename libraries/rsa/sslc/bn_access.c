// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > bn_access.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: small big-number functions. Names from the game's symbol lists (MH1's
   symbols). */

typedef struct {
    unsigned int *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;

/* 0x14 */
extern BIGNUM D_0071B420;

/* one
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
BIGNUM *BN_value_one(void) {
    return &D_0071B420;
}
