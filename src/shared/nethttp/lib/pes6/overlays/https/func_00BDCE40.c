// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_get_pubkey.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCE40.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/x509_obj.h"

s32 X509_PUBKEY_get(s32);

// src: PES6 src/overlays/https/func_00BDCE40.c func_00BDCE40
s32 X509_get_pubkey(void *arg0) {
    void *temp_a0;

    if ((arg0 == NULL) || (temp_a0 = ((SslcX509 *)arg0)->cert_info, (temp_a0 == NULL))) {
        return 0;
    }
    return X509_PUBKEY_get(((SslcCertInfo *)temp_a0)->key);
}
