// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > http_access.c */
/* Source: decompiled for this project from the game's code, on open-bn's sceHTTPClient layout; no donor code.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): small accessors of a client. The names are the game's symbol lists'
   (Monster Hunter's symbols). */
#include "http/scehttp_2.h"

/* Resets a web connection's timer to zero. The timer measures how long a request has taken, for timeouts.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
void lap_start(struct sceHTTPClient *conn) {
    conn->start_time = 0;
}

/* Gives a web connection's timer value.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int laptime(struct sceHTTPClient *conn) {
    return conn->start_time;
}

/* An alarm ended the transfer, or it was aborted.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int io_interrupted(struct sceHTTPClient *conn) {
    return conn->sock_flags & 0xC;
}

/* Says whether the connection's last send or receive was broken off on purpose. Out: non-zero when it was.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int io_aborted(struct sceHTTPClient *conn) {
    return conn->sock_flags & 0x8;
}

/* Gives the server's reply held in a web connection (status, headers, body).
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
struct sceHTTPResponse *sceHTTPGetResponse(struct sceHTTPClient *conn) {
    return &conn->response;
}

/* Gives the web library's own error number for a connection's last request (timeout, no memory and so on).
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int sceHTTPGetClientError(struct sceHTTPClient *conn) {
    return conn->client_error;
}

/* Gives the size in bytes of the body of the server's reply, as the reply's headers stated it.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
long long sceHTTPGetContentLength(struct sceHTTPClient *conn) {
    return conn->response.content_length;
}
