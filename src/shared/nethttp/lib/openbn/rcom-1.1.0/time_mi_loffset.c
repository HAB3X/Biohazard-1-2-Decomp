// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (time_mi.c). */
/*
 * The machine-independent time of RCOM: time_mi_loffset and time_mi_cmp. The functions work on a
 * 20-byte scratch: an 8-byte header and the 12-byte time (R_TimeMiPayload).
 */
/* dstScratch = src + (seconds, nsec), src being srcScratch + 8 or crypto_epoch when srcScratch is 0;
 * the nanoseconds carry into the seconds as in a timespec normalized to [0, 1e9). The sign of nsec
 * is inverted when src->secHi is negative. */

#include "nethttp/rcom-1.1.0/time_mi.h"

// src: OPENBN ref/rcom-1.1.0/time_mi.c time_mi_loffset
int time_mi_loffset(void *dstScratch, void *srcScratch, int nsec, int seconds) {
    int ret;
    int carry;
    int srcSec;
    int nsDelta;
    int secDelta;
    R_TimeMiPayload *dst;
    R_TimeMiPayload *src;
    struct R_TimeGlobal *global;

    ret = 0;
    carry = 0;
    global = get_common_global();

    if (dstScratch == 0) {
        ret = R_ERROR_NULL_ARG;
    } else {
        dst = &((R_TimeMiScratch *)dstScratch)->time;

        if (srcScratch == 0) {
            src = &global->epoch;
        } else {
            src = &((R_TimeMiScratch *)srcScratch)->time;
        }

        nsDelta = nsec;
        secDelta = seconds;

        if (src->secHi < 0) {
            nsDelta = -nsDelta;
        }

        if (nsDelta < 0 && (unsigned int)(-nsDelta) > (unsigned int)src->nsec) {
            secDelta = secDelta - 1;
            dst->nsec = (src->nsec + 1000000000) + nsDelta;
        } else {
            dst->nsec = src->nsec + nsDelta;
            if ((unsigned int)999999999 < (unsigned int)dst->nsec) {
                secDelta = secDelta + 1;
                dst->nsec = dst->nsec + (-1000000000);
            }
        }

        srcSec = src->secLo;
        dst->secLo = src->secLo + secDelta;

        if (secDelta > 0 && (unsigned int)dst->secLo < (unsigned int)srcSec) {
            carry = 1;
        } else if (secDelta < 0 && (unsigned int)dst->secLo > (unsigned int)srcSec) {
            carry = -1;
        }

        dst->secHi = src->secHi + carry;
    }
    return ret;
}
