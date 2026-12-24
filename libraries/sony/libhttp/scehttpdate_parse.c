// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > scehttpdate_parse.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpdate.c).
   HTTP dates: parsing the RFC 1123, RFC 850 and asctime forms into seconds, and formatting a time as RFC 1123.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define g_days_in_month ndays
#define g_monthName monstr
#define g_wdayName wdaystr
#define http_make_time maketime
#define http_parse_2digits digit2
#define http_parse_4digits digit4
#define http_parse_month month3
#define http_parse_weekday wkday
#define http_parse_weekday_long weekday
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"

extern char g_days_in_month[2][12];

extern const char *g_wdayName[7];

extern const char *g_monthName[12];

int http_parse_weekday(const char *str);

int http_parse_weekday_long(const char *str, int len);

int http_parse_month(const char *str);

int http_parse_2digits(const char *p);

int http_parse_4digits(const char *p);

long long http_make_time(int year, int month, int day, int hour, int min, int sec);

/* Parses "Wdy, DD Mon YYYY HH:MM:SS GMT" (RFC 1123), or the RFC 850 form
   with the full weekday name and '-' between the date fields. Returns 0, or
   -1 on error. */
const char D_0071A700[] = " GMT";

/* Turns a date written the way web headers write it ("Sun, 06 Nov 1994 08:49:37 GMT") into a count of seconds. The
   library uses it for the expiry dates of pages and cookies. In: `str`, `len`, the text; `out`, where to put the
   seconds. Out: 0, or -1 when the text is not a date of that form.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpdate.c http_parse_date_fmt2
long long rfc_date2time(const char *str, int len, long long *out) {
    const char *end;
    char sep1, sep2;
    int day, month, year, hour, min, sec, leap;

    /* Step 1. A weekday's name, short or long, then a comma and a space. */
    end = sceHTTPLibSkipToken((char *)str);
    if ((end - str == 3 ? http_parse_weekday(str) : http_parse_weekday_long(str, end - str)) < 0) {
        goto bad;
    }
    len -= end - str;
    if (len < 26) {
        goto bad;
    }
    str = end;
    if (*str++ != ',') {
        goto bad;
    }
    sep1 = *str++;
    if (sep1 != ' ') {
        goto bad;
    }
    /* Step 2. The day, then a space or a dash; the month's name; the same separator; the four-digit year, 1970 or
       later. */
    day = http_parse_2digits(str);
    if (day <= 0) {
        goto bad;
    }
    str += 2;
    if (*str != sep1 && *str != '-') {
    bad: /* match: the shared failure sits here */
        return -1;
    }
    sep2 = *str++;
    month = http_parse_month(str);
    if (month <= 0) {
        goto bad;
    }
    if (month >= 13) {
        goto bad;
    }
    str += 3;
    if (*str++ != sep2) {
        goto bad;
    }
    year = http_parse_4digits(str);
    if (year < 1970) {
        goto bad;
    }
    str += 4;
    if (*str++ != ' ') {
        goto bad;
    }
    /* Step 3. The time: hour (0 to 23), minute and second (0 to 59), with colons between. " GMT" must follow. */
    hour = http_parse_2digits(str);
    if (hour < 0) {
        goto bad;
    }
    if (hour >= 24) {
        goto bad;
    }
    str += 2;
    sep2 = *str++;
    if (sep2 != ':') {
        goto bad;
    }
    min = http_parse_2digits(str);
    if (min < 0) {
        goto bad;
    }
    if (min >= 60) {
        goto bad;
    }
    str += 2;
    if (*str++ != sep2) {
        goto bad;
    }
    sec = http_parse_2digits(str);
    if (sec < 0) {
        goto bad;
    }
    if (sec >= 60) {
        goto bad;
    }
    if (sceHTTPLibStrsub(str + 2, D_0071A700 /* " GMT" */) != 0) {
        goto bad;
    }
    /* Step 4. Is the year a leap year? Then the day must exist in that month. */
    if (year % 4 != 0) {
        goto notleap;
    }
    if (year % 100 != 0) {
        goto isleap;
    }
    if (year % 400 != 0) {
        goto notleap;
    }
isleap:
    leap = 1;
    goto gotleap;
notleap:
    leap = 0;
gotleap:
    if (g_days_in_month[leap][month - 1] < day) {
        goto bad;
    }
    /* Step 5. Turn it all into seconds. */
    *out = http_make_time(year, month, day, hour, min, sec);
    return 0;
}

/* Turns a date written the older way some servers use ("Sun Nov 06 1994 08:49:37") into a count of seconds. It differs
   from rfc_date2time in the order of the parts: no comma, month before day, and no "GMT". In: `str`, `len`, the text;
   `out`, where to put the seconds. Out: 0, or -1 when the text is not a date of that form.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpdate.c http_parse_date_fmt1
long long asctime_date2time(const char *str, int len, long long *out) {
    const char *end;
    char sep, c;
    int day, month, year, hour, min, sec, leap;

    /* Step 1. A weekday's name, then a space. */
    end = sceHTTPLibSkipToken((char *)str);
    if ((end - str == 3 ? http_parse_weekday(str) : http_parse_weekday_long(str, end - str)) < 0) {
        goto bad;
    }
    len -= end - str;
    if (len < 21) {
        return -1;
    }
    str = end;
    sep = *str++;
    if (sep != ' ') {
        goto bad;
    }
    /* Step 2. The month's name, the day, the four-digit year (1970 or later), with spaces between. */
    month = http_parse_month(str);
    if (month <= 0) {
        goto bad;
    }
    if (month >= 13) {
        goto bad;
    }
    str += 3;
    c = *str++;
    if (c != sep) {
        goto bad;
    }
    sep = c;
    day = http_parse_2digits(str);
    if (day <= 0) {
        goto bad;
    }
    str += 2;
    c = *str++;
    if (c != sep) {
        goto bad;
    }
    sep = c;
    year = http_parse_4digits(str);
    if (year < 1970) {
        goto bad;
    }
    str += 4;
    if (*str++ != sep) {
        goto bad;
    }
    /* Step 3. The time: hour (0 to 23), minute and second (0 to 59), with colons between. */
    hour = http_parse_2digits(str);
    if (hour < 0) {
        goto bad;
    }
    if (hour >= 24) {
        goto bad;
    }
    str += 2;
    sep = *str++;
    if (sep != ':') {
        goto bad;
    }
    min = http_parse_2digits(str);
    if (min < 0) {
        goto bad;
    }
    if (min >= 60) {
        goto bad;
    }
    str += 2;
    if (*str++ != sep) {
        goto bad;
    }
    sec = http_parse_2digits(str);
    if (sec < 0) {
        goto bad;
    }
    if (sec >= 60) {
        goto bad;
    }
    /* Step 4. Is the year a leap year? Then the day must exist in that month. */
    if (year % 4 != 0) {
        goto notleap;
    }
    if (year % 100 != 0) {
        goto isleap;
    }
    if (year % 400 != 0) {
        goto notleap;
    }
isleap:
    leap = 1;
    goto gotleap;
notleap:
    leap = 0;
gotleap:
    if (g_days_in_month[leap][month - 1] < day) {
    bad: /* match: the shared failure sits here */
        return -1;
    }
    /* Step 5. Turn it all into seconds. */
    *out = http_make_time(year, month, day, hour, min, sec);
    return 0;
}

/* Formats t (seconds since the epoch, UTC) as an RFC 1123 date in a new
   32-byte buffer. */
const char D_0071A708[] = "%s, %02d %s %4d %02d:%02d:%02d GMT";

/* Turns a count of seconds since 1970 into a date written the way web headers write it ("Sun, 06 Nov 1994 08:49:37
   GMT"). Out: the text in newly got memory (the caller frees it), or 0 when memory ran out.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpdate.c sceHTTPLibTimeToDate
char *sceHTTPLibTimeToDate(long long when) {
    unsigned int t; /* match: the time is split up as 32-bit */
    char *buf;
    int sec, min, hour;
    int wday, years, yday, mon, leap;

    buf = xmalloc(32);
    if (buf == 0) {
        return 0;
    }

    /* Step 1. Split off the seconds, minutes and hours; what is left is whole days. */
    t = (int)when;
    sec = t % 60;
    t /= 60;
    min = t % 60;
    t /= 60;
    hour = t % 24;
    t /= 24;
    /* Step 2. The weekday (day 0 of 1970 was a Thursday). The year, counting a leap day every fourth year, and the day
       within the year. */
    wday = (t + 4) % 7;
    years = t / 365;
    if (years * 365 + (years + 1) / 4 > t) {
        years--;
    }
    yday = t - (years * 365 + (years + 1) / 4);

    /* Step 3. Walk through the months, taking each one's days off, to find the month and the day of the month. */
    leap = years % 4 == 2;
    mon = 0;
    yday -= g_days_in_month[leap][0];
    if (yday >= 0) {
        do {
            mon++;
            if (mon >= 12) {
                break;
            }
            yday -= g_days_in_month[leap][mon];
        } while (yday >= 0);
    }

    yday += g_days_in_month[leap][mon] + 1;
    /* Step 4. Write the text. */
    sprintf(buf, D_0071A708 /* "%s, %02d %s %4d %02d:%02d:%02d GMT" */, g_wdayName[wday], yday, g_monthName[mon],
            years + 1970, hour, min, sec);
    buf[29] = 0;
    return buf;
}
