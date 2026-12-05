// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: BER_ITEM_set_all.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA15D0.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/ber.h"

extern void BER_ITEM_set_header(void *, s32, s32, s32);

extern void BER_ITEM_set_data(void *, s32, s32);

// src: PES6 src/overlays/https/func_00BA15D0.c func_00BA15D0
void BER_ITEM_set_all(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    BER_ITEM_set_header((void *)arg0, arg1, arg2, arg5);
    BER_ITEM_set_data((void *)arg0, arg3, arg4);
    ((SslcBerItem *)arg0)->flags = (u8)(((SslcBerItem *)arg0)->flags | arg6);
}
