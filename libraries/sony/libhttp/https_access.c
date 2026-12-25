// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > https_access.c */
/* Source: decompiled for this project from the game's code, on open-bn's sceHTTPClient layout; no donor code.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* NETHTTP.BIN: Sony's HTTPS layer (libhttps over SSL-C): small accessors. The names are the game's symbol lists'
   (Monster Hunter's symbols). */
#include "http/scehttp_2.h"

/* Sets a connection's secure (SSL) switches to the library's defaults. sceHTTPCreate calls it for each new
   connection. The default 0x1D switches on, one on-off value (bit) each: 0x01 check the server's certificate, 0x04
   check that it names this server, 0x08 and 0x10 check its dates. 0x40, print the certificates for developers, stays
   off. Out: 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPSSetDefaultOption(struct sceHTTPClient *conn) {
    conn->ssl_flags = 0x1D;
    return 0;
}

/* Clears a connection's stored SSL error. sceHTTPRequest calls it before each request. Out: 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPSClearErrnum(struct sceHTTPClient *conn) {
    conn->ssl_errnum = 0;
    return 0;
}

/* Gives a connection's stored SSL error number. The lobby reads it to tell the player why a secure page would not
   load.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPGetSSLError(struct sceHTTPClient *conn) {
    return conn->ssl_errnum;
}

/* Does nothing. It is where a developers' trace was switched off in the released library: ssl_info_cb and ssl_alert_cb
   still call it with one character for each event.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void flowpoint_output(void) {
}
