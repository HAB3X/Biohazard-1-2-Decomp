// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: R_mtime_import. */

/* the donor headers' and sources' names for these */
#define func_00BDBF58 time_mi_import
#include "pes6/https/platform_time.h"

// src: PES6 src/overlays/https/func_00BC0CC8.c func_00BC0CC8
s32 R_mtime_import(const void *data, s32 length, s32 format, HttpsTime *out) {
    HttpsPlatformTime value;
    s32 status;

    if (!out) {
        return 0x2721;
    }
    status = func_00BDBF58(&value, format, data, length);
    *out = value.time;
    return status;
}
