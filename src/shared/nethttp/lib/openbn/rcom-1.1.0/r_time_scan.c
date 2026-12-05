// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_time.c). The time object of RCOM (R_time_*): 12
   opaque bytes whose functions an application installs (R_time_set_*_func). Each entry point calls the installed
   function, or returns 0 when there is none. R_time_from_int and R_time_to_int convert an int through a 4-byte
   big-endian buffer and format 3. */

/* the donor headers' and sources' names for these */
#define R_time_import mpvhook_IsDecodable
#include "openbn/rcom-1.1.0/r_com.h"

// src: OPENBN ref/rcom-1.1.0/r_time.c R_time_from_int
int R_time_from_int(void *timeObj, int value) {
    unsigned long buf;
    unsigned char *p;

    p = (unsigned char *)&value;
    buf = ((unsigned long)(*(p++))) << 24;
    buf |= ((unsigned long)(*(p++))) << 16;
    buf |= ((unsigned long)(*(p++))) << 8;
    buf |= ((unsigned long)(*(p++)));
    return R_time_import(&buf, 4, R_TIME_FMT_SECONDS, timeObj);
}
