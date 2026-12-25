// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > time_mi_import.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (time_mi_import.c). time_mi_import: the inverse of
   time_mi_export: reads a UTCTime (kind 1), a GeneralizedTime (2), "YYYY:MM:DD:hh:mm:ss" (6) or raw big-endian seconds
   (3) into the time of the scratch. The fields are read with a template of ten {value, width, separator} records.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define _ctype_ D_002193E8
#include <ctype.h>
#include <stdio.h>
#include "ssl/crypto/bn/bn_2.h"
#include "rcom/time_mi_2.h"

typedef struct {
    long value;
    long width;
    char sep;
} R_TimeField;

long str_to_ints();

/* Reads a row of numbers out of a text, each of a set width and with a set separator before it. RSA's published source
   calls it time_mi_scan. Out: how many were read.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/time_mi_import.c time_mi_scan
long str_to_ints(s, len, f, maxf)
char *s;
long len;
R_TimeField *f;
long maxf;
{
    long i;
    long pos;
    long n;
    char c;

    i = pos = 0;
    for (; i < maxf; i++) {
        if (pos >= len) {
            break;
        }
        if ((c = s[pos++]) == 0) {
            break;
        }
        if (!isdigit(c)) {
            if (f[i].sep != 0 && f[i].sep != c) {
                goto done;
            } else {
                f[i].sep = c;
                f[i].value = 0;
                n = 0;
            }
        } else {
            f[i].value = c - '0';
            n = 1;
        }
        while (n < f[i].width) {
            if (pos >= len || (c = s[pos++]) == 0 || !isdigit(c)) {
                goto done;
            }
            f[i].value = f[i].value * 10;
            f[i].value = f[i].value + (c - '0');
            n++;
        }
    }
done:
    return i;
}
