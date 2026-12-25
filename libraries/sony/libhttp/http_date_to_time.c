// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > http_date_to_time.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpdate.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

int asctime_date2time(const char *str, int len, long long *out);

long long rfc_date2time(const char *str, int len, long long *out);

/* Turns a date from a web header into a count of seconds. Two ways of writing dates are accepted, told apart by
   whether a space follows the three letters of the weekday: the C library's asctime form ("Sun Nov  6 08:49:37 1994")
   and the web's RFC form ("Sun, 06 Nov 1994 08:49:37 GMT"). No code in the game calls it; it comes with the library.
   In: `str`, `len`, the text; `out`, where to put the seconds. Out: 0, or -1 when the text is not a date.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/http/scehttpdate.c sceHTTPLibDateToTime
int sceHTTPLibDateToTime(const char *str, int len, long long *out) {
    long long r;

    if (len < 3) {
        return -1;
    }
    if (str[3] == ' ') {
        r = asctime_date2time(str, len, out);
    } else {
        r = rfc_date2time(str, len, out);
    }
    return r; /* match: the two parsers are declared with different results */
}
