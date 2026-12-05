// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: the HTTPS libraries. */
#define func_00BDB780 time_mi_export
#include "pes6/https/platform_time.h"

// src: PES6 src/overlays/https/func_00BC0D28.c func_00BC0D28
s32 R_mtime_export(const HttpsTime *time, s32 format, void *data, s32 length) {
    HttpsPlatformTime value;
    s32 written;

    if (!time)
        return 0x2721;
    value.time = *time;
    return func_00BDB780(&value, format, data, &written, length);
}
