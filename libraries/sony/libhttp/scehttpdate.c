// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpdate.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpdate.c).
   HTTP date helpers: fixed-width digit fields and the seconds since 1970 of a UTC date.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define _ctype_ D_002193E8
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"

/* Reads two digits as a number (for the day, hour, minute or second in a date). Out: the number, or -1 when either is
   not a digit.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Reads four digits as a number (for the year in a date). Out: the number, or -1 when any of the four is not a digit.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Turns a date and time into a count of seconds since the start of 1970, the form the library keeps times in. In:
   year, month (1 to 12), day, hour, minute, second. Out: the seconds.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpdate.c http_make_time
long long maketime(int year, int month, int day, int hour, int min, int sec) {
    long long days;

    /* Count the year as starting in March, so that the leap day falls at its end and the sum below stays simple. */
    month -= 2;
    if (month <= 0) {
        month += 12;
        year--;
    }
    /* Days since a fixed starting point: leap days by the calendar's rule (every 4th year, but not every 100th, yet
       every 400th), the days of the months so far, the day, and 365 for each year. The subtraction moves the starting
       point to 1970. */
    days = year / 4 - year / 100 + year / 400 + 367 * month / 12 + day;
    days += 365 * year;
    days -= 719499;
    /* Days to hours to minutes to seconds. */
    return ((days * 24 + hour) * 60 + min) * 60 + sec;
}
