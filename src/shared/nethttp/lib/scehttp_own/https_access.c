// cc: ee-gcc2.9-991111 -O2 -G0
/* Sony's HTTPS layer (libhttps over SSL-C): small accessors. Names from the game's symbol lists (MH1's symbols);
   offsets read from the original code. */

typedef struct {
    unsigned char unk0[0x168];
    int ssl_error;              /* 0x168 */
    unsigned char unk16C[0x174 - 0x16C];
    int option;                 /* 0x174 */
} sceHTTPSClient;

int sceHTTPSSetDefaultOption(sceHTTPSClient *c) {
    c->option = 0x1D;
    return 0;
}

int sceHTTPSClearErrnum(sceHTTPSClient *c) {
    c->ssl_error = 0;
    return 0;
}

int sceHTTPGetSSLError(sceHTTPSClient *c) {
    return c->ssl_error;
}

void flowpoint_output(void) {
}
