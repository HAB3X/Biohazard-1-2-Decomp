// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > https_access.c */
/* Source: decompiled for this project from the game's code, on open-bn's sceHTTPClient layout; no donor code.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */
/* NETHTTP.BIN: Sony's HTTPS layer (libhttps over SSL-C): small accessors. The names are the game's symbol lists'
   (Monster Hunter's symbols). */
#include "http/scehttp_2.h"

/* Sets a connection's secure (SSL) settings to the library's defaults. Out: 0.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int sceHTTPSSetDefaultOption(struct sceHTTPClient *conn) {
    conn->ssl_flags = 0x1D;
    return 0;
}

/* Clears a connection's stored SSL error. Out: 0.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int sceHTTPSClearErrnum(struct sceHTTPClient *conn) {
    conn->ssl_errnum = 0;
    return 0;
}

/* Gives a connection's stored SSL error number.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int sceHTTPGetSSLError(struct sceHTTPClient *conn) {
    return conn->ssl_errnum;
}

/* Does nothing. It is where a debugging trace was switched off in the released library.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
void flowpoint_output(void) {
}
