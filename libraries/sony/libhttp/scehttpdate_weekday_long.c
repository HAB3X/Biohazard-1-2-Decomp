// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpdate_weekday_long.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpdate.c).
   weekday: the day number of a full weekday name, as RFC 850 dates write it.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"

/* The weekday names without their first letters ("onday", "uesday" ...), kept in the game's data. The first letter is
   tested on its own, so only the rest is compared. */
extern char D_0071A618[];

extern char D_0071A620[];

extern char D_0071A628[];

extern char D_0071A630[];

extern char D_0071A640[];

extern char D_0071A648[];

extern char D_0071A650[];

/* Turns a weekday's full English name ("Sunday", "Monday" ...) into a number. Some servers write dates with the full
   name. In: `str`, `len`, the name and its length. Out: 0 for Sunday to 6 for Saturday, or -1 when it is not a
   weekday's name. asctime_date2time and rfc_date2time (scehttpdate_parse.c) call it when they read a server's date.
   Sony's name is weekday; open-bn's source calls it http_parse_weekday_long.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpdate.c http_parse_weekday_long
int weekday(const char *str, int len) {
    switch (str[0]) {
    case 'M':
        if (len != 6) {
            goto bad;
        }
        if (strncmp(str + 1, D_0071A618 /* "onday" */, 5) != 0) {
            goto bad;
        }
        return 1;
    case 'T':
        if (len == 7 && strncmp(str + 1, D_0071A620 /* "uesday" */, 6) == 0) {
            return 2;
        }
        if (len != 8) {
            goto bad;
        }
        if (strncmp(str + 1, D_0071A628 /* "hursday" */, 7) != 0) {
            goto bad;
        }
        return 4;
    case 'W':
        if (len != 9) {
            goto bad;
        }
        if (strncmp(str + 1, D_0071A630 /* "ednesday" */, 8) != 0) {
            goto bad;
        }
        return 3;
    case 'F':
        if (len != 6) {
            goto bad;
        }
        if (strncmp(str + 1, D_0071A640 /* "riday" */, 5) != 0) {
            goto bad;
        }
        return 5;
    case 'S':
        if (len == 6 && strncmp(str + 1, D_0071A648 /* "unday" */, 5) == 0) {
            return 0;
        }
        if (len != 8) {
            goto bad;
        }
        if (strncmp(str + 1, D_0071A650 /* "aturday" */, 7) != 0) {
            goto bad;
        }
        return 6;
    }
bad:
    return -1;
}
