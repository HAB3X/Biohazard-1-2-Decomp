// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_subject_name_cmp.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCB58.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/x509_obj.h"

extern s32 X509_NAME_cmp(s32, s32);

// src: PES6 src/overlays/https/func_00BDCB58.c func_00BDCB58
s32 X509_subject_name_cmp(void *arg0, void *arg1) {
    return X509_NAME_cmp(((SslcX509 *)arg0)->cert_info->subject, ((SslcX509 *)arg1)->cert_info->subject);
}
