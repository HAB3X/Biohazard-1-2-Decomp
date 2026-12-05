// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE3280.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/x509_obj.h"

M2C_UNK ASN1_STRING_free(s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(void *);

M2C_UNK X509_ALGOR_free(s32);

M2C_UNK X509_CINF_free(s32);

extern char D_0071FAF0[];

// src: PES6 src/overlays/https/func_00BE3280.c func_00BE3280
void X509_free(void *arg0) {
    void *temp_a0;

    if (arg0 != NULL) {
        if (R_locked_add(arg0 + 0x14, -1, 3, ((void *)D_0071FAF0), 0x6B) <= 0) {
            X509_CINF_free((s32)((SslcX509 *)arg0)->cert_info);
            X509_ALGOR_free(((SslcX509 *)arg0)->sig_alg);
            ASN1_STRING_free(((SslcX509 *)arg0)->signature);
            temp_a0 = ((SslcX509 *)arg0)->unk_18;
            if (temp_a0 != NULL) {
                R_free(temp_a0);
            }
            R_free(arg0);
        }
    }
}
