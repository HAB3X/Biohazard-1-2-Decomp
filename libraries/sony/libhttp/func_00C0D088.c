// cc: ee-gcc2.9-991111 -Os -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C0D088.c */
/* NETHTTP.BIN: Sony's HTTPS layer (libhttps) over SSL-C.
   sceHTTPSSend: sends over TLS; a failure records error -2002.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0D088.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/client_state.h"

extern s32 SSL_write(struct ssl_st *ssl, char *buffer, s32 length);

extern u32 ERR_get_error(void);

extern int scePrintf(const char *format, ...);

extern const char D_0071AC70[];

/* Sends data over a secure (SSL, "https") connection; the data is scrambled (encrypted) on the way out. send_stream
   calls it for every send on a secure connection. In: `client`, the connection; `buffer`, `length`, the data. Out: how
   many bytes went, or a negative number on failure. A failure prints the SSL library's error number for developers
   and sets the connection's SSL error to -2002, the library's number for a failed secure send or receive.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00C0D088.c func_00C0D088
s32 sceHTTPSSend(HttpClient *client, char *buffer, s32 length) {
    s32 result = SSL_write(client->ssl, buffer, length);
    if (result < 0) {
        scePrintf(D_0071AC70, ERR_get_error());
        client->sslError = -2002;
    }
    return result;
}
