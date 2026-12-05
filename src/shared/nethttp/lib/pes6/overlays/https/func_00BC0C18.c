// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: R_mtime_cmp. */

/* the donor headers' and sources' names for these */
#define func_001C48E8 memset
#define func_00BDB6B8 time_mi_cmp
#include "pes6/https/platform_time.h"

// src: PES6 src/overlays/https/func_00BC0C18.c func_00BC0C18
s32 R_mtime_cmp(const HttpsTime *first, const HttpsTime *second) {
    HttpsPlatformTime a, b;
    s32 comparison;

    func_001C48E8(&a, 0, sizeof(a));
    func_001C48E8(&b, 0, sizeof(b));
    if (first) {
        a.time = *first;
    }
    if (second) {
        b.time = *second;
    }
    func_00BDB6B8(&a, &b, &comparison);
    return comparison;
}
