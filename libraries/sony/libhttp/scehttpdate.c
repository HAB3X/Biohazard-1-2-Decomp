// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpdate.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpdate.c).
   HTTP date helpers: fixed-width digit fields and the seconds since 1970 of a UTC date.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

/* the donor headers' and sources' names for these */
#define _ctype_ D_002193E8
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"

/* Parse a fixed-width decimal field of 2 or 4 digits; -1 if a byte is not
   a digit.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: OPENBN src/http/scehttpdate.c http_parse_2digits
int digit2(const char *p) {
    if (!isdigit(p[0])) {
        goto bad;
    }
    if (!isdigit(p[1])) {
        goto bad;
    }
    return (p[0] - '0') * 10 + (p[1] - '0');
bad:
    return -1;
}

/* Reads four digits as a number (for the year in a date). Out: the number, or -1 when any of the four is not a
   digit.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: OPENBN src/http/scehttpdate.c http_parse_4digits
int digit4(const char *p) {
    if (!isdigit(p[0])) {
        goto bad;
    }
    if (!isdigit(p[1])) {
        goto bad;
    }
    if (!isdigit(p[2])) {
        goto bad;
    }
    if (!isdigit(p[3])) {
        goto bad;
    }
    return (p[0] - '0') * 1000 + (p[1] - '0') * 100 + (p[2] - '0') * 10 + (p[3] - '0');
bad:
    return -1;
}

/* Returns the seconds since 1970-01-01 of a UTC date, computed from the
   day count of the proleptic Gregorian calendar.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: OPENBN src/http/scehttpdate.c http_make_time
long long maketime(int year, int month, int day, int hour, int min, int sec) {
    long long days;

    month -= 2;
    if (month <= 0) {
        month += 12;
        year--;
    }
    days = year / 4 - year / 100 + year / 400 + 367 * month / 12 + day;
    days += 365 * year;
    days -= 719499;
    return ((days * 24 + hour) * 60 + min) * 60 + sec;
}
