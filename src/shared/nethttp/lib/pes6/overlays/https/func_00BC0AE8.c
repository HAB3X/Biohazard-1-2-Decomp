// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: the HTTPS libraries. */
#define func_00BDCAE8 time_mi_time
#include "pes6/https/platform_time.h"

// src: PES6 src/overlays/https/func_00BC0AE8.c func_00BC0AE8
HttpsTime *R_mtime(HttpsTime *out) {
    HttpsPlatformTime now;

    if (out) {
        if (func_00BDCAE8(&now) == 0) {
            *out = now.time;
            return out;
        }
    }
    return 0;
}
