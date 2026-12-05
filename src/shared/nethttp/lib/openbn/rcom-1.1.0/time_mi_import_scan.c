// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (time_mi_import.c). */
/*
 * time_mi_import: the inverse of time_mi_export: reads a UTCTime (kind 1), a GeneralizedTime (2),
 * "YYYY:MM:DD:hh:mm:ss" (6) or raw big-endian seconds (3) into the time of the scratch. The fields
 * are read with a template of ten {value, width, separator} records.
 */

#include <ctype.h>

#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/bn/bn.h"

#include "nethttp/rcom-1.1.0/time_mi.h"

typedef struct
    {
    int value;
    int width;
    char sep;
    } R_TimeField;

int time_mi_scan();

int time_mi_scan();
