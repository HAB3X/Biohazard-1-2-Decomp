// cc: ee-gcc2.9-991111 -O2 -G0
/* RSA's SSL-C as linked into NETHTTP.BIN: more small functions (method dispatch, random-source hooks). Names
   from the game's symbol lists (MH1's symbols); the layouts below are only what these functions read. */

void iSignalSema(int sema);

typedef struct {
    unsigned char unk0[0x44];
    int sema;                   /* 0x44 */
    unsigned char unk48[0x50 - 0x48];
    int alarm;                  /* 0x50 */
    unsigned char unk54[0x160 - 0x54];
    int io_flags;               /* 0x160 */
} sceHTTPClient;

int calarm_handler(int id, unsigned short time, int a, sceHTTPClient *c) {
    c->alarm = -1;
    c->io_flags |= 4;
    iSignalSema(c->sema);
    return 0;
}
