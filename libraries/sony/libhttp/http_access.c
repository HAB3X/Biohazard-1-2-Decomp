// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > http_access.c */
/* Source: decompiled for this project from the game's code, on open-bn's sceHTTPClient layout; no donor code.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): small accessors of a client. The names are the game's symbol lists'
   (Monster Hunter's symbols). */
#include "http/scehttp_2.h"

/* Sets a web connection's timer to zero. The timer counts the seconds a request has taken, for its time limits; the
   time-limit alarms add the seconds waited. transaction and read_response start it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void lap_start(struct sceHTTPClient *conn) {
    conn->start_time = 0;
}

/* Gives a web connection's timer reading, in seconds. Each send and receive asks it to work out the time left.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int laptime(struct sceHTTPClient *conn) {
    return conn->start_time;
}

/* Says whether the connection's last send or receive was ended early: by its time limit (sock_flags mark 4) or broken
   off by the game (mark 8); 0xC tests both. read_headers and read_response ask it. Out: non-zero when it was.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int io_interrupted(struct sceHTTPClient *conn) {
    return conn->sock_flags & 0xC;
}

/* Says whether the connection's last send or receive was broken off by the game (sock_flags mark 8). read_response
   asks it. Out: non-zero when it was.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int io_aborted(struct sceHTTPClient *conn) {
    return conn->sock_flags & 0x8;
}

/* Gives the server's reply held in a web connection: its status, headers and body.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
struct sceHTTPResponse *sceHTTPGetResponse(struct sceHTTPClient *conn) {
    return &conn->response;
}

/* Gives the web library's own error number for a connection's last request: time limit passed, out of memory and so
   on.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int sceHTTPGetClientError(struct sceHTTPClient *conn) {
    return conn->client_error;
}

/* Gives the size in bytes of the body of the server's reply, as the reply's headers stated it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
long long sceHTTPGetContentLength(struct sceHTTPClient *conn) {
    return conn->response.content_length;
}
