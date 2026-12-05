// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: drops one reference to an RSA key object and frees it with its owned parts when none is left. The source
   path is ./pubkey/rsa/rsa_pk.c. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC6730.c. */
#include "netdnas_sslc.h"

struct sslc_rsa_st {
    unsigned char unk00[4]; /* 0x00 */
    void *unk04;            /* 0x04: likely eitems */
    unsigned char unk08[4]; /* 0x08 */
    void *unk0C;            /* 0x0C: likely pk_ctx */
    int references;         /* 0x10 */
    unsigned char unk14[4]; /* 0x14 */
    void *unk18;            /* 0x18: likely extra_buf */
};

extern void func_006EDD20(void *context); /* likely PK_CTX_free */
extern void func_006EFD58(void *items);   /* likely R_EITEMS_free */
extern char D_00777618[]; /* "./pubkey/rsa/../../pubkey/rsa/rsa_pk.c" */

/* likely: RSA_free (high; rsa_pk.c line 0xDB under the RSA lock, as RSA_free in ref/sslc-2.1.0 (open-bn's
   reconstruction), and func_006FD3A0 frees its temporary RSA keys with it) */
// src: PES6 src/overlays/https/func_00BC6730.c func_00BC6730
void func_006F66E8(SslcRsa *rsa) {
    if (rsa != NULL) {
        if (func_006F0730(&rsa->references, -1, 9, D_00777618, 0xDB) <= 0) {
            if (rsa->unk0C != 0) {
                func_006EDD20(rsa->unk0C);
            }
            if (rsa->unk04 != 0) {
                func_006EFD58(rsa->unk04);
            }
            if (rsa->unk18 != NULL) {
                func_006F0A40(rsa->unk18);
            }
            func_006F0A40(rsa);
        }
    }
}
