// cc: ee-gcc2.9-991111 -O2 -G0
/* Sony's HTTP library (libhttp, as linked into NETHTTP.BIN): small accessors of a client. Names from the game's
   symbol lists (MH1's symbols); offsets read from the original code. */

typedef struct {
    unsigned char unk0[0x14];
    int lap;                    /* 0x14 */
} sceHTTPTimer;

typedef struct {
    unsigned char unk0[0x20];
    int client_error;           /* 0x020 */
    unsigned char unk24[0xE0 - 0x24];
    unsigned char response[0x118 - 0xE0];  /* 0x0E0 */
    long content_length;        /* 0x118 */
    unsigned char unk120[0x160 - 0x120];
    int io_flags;               /* 0x160: 8 aborted, 4 interrupted */
} sceHTTPClient;

void lap_start(sceHTTPTimer *t) {
    t->lap = 0;
}

int laptime(sceHTTPTimer *t) {
    return t->lap;
}

int io_interrupted(sceHTTPClient *c) {
    return c->io_flags & 0xC;
}

int io_aborted(sceHTTPClient *c) {
    return c->io_flags & 0x8;
}

void *sceHTTPGetResponse(sceHTTPClient *c) {
    return c->response;
}

int sceHTTPGetClientError(sceHTTPClient *c) {
    return c->client_error;
}

long sceHTTPGetContentLength(sceHTTPClient *c) {
    return c->content_length;
}
