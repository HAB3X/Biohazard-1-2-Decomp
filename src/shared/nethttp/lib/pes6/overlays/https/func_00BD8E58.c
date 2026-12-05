// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_CTX_remove_session.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8E58.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/session.h"

M2C_UNK R_lock_ctrl(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

s32 ssl_ctx_remove_session_nolock(s32, void *);

extern char D_0071F558[];

// src: PES6 src/overlays/https/func_00BD8E58.c func_00BD8E58
s32 SSL_CTX_remove_session(s32 arg0, void *arg1) {
    s32 var_s1;

    if ((arg1 != NULL) && (((SslcSession *)arg1)->session_id_length != 0)) {
        R_lock_ctrl(9, 0xC, ((void *)D_0071F558), 0x14B);
        var_s1 = ssl_ctx_remove_session_nolock(arg0, arg1);
        R_lock_ctrl(0xA, 0xC, ((void *)D_0071F558), 0x14D);
    } else {
        var_s1 = 0;
    }
    return var_s1;
}
