// cc: ee-gcc2.9-991111 -Os -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0D088.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3560 ERR_get_error
#define func_00BCDD40 SSL_write
#define func_00C0D088 sceHTTPSSend
#define printf scePrintf
#include "pes6/https/client_state.h"
extern s32 func_00BCDD40(struct ssl_st *ssl, char *buffer, s32 length);
extern u32 func_00BB3560(void);
extern int printf(const char *format, ...);
extern const char D_0071AC70[];

/* SSL_write() failed. err = 0x%x\n */
// src: PES6 src/overlays/https/func_00C0D088.c func_00C0D088
s32 func_00C0D088(HttpClient *client, char *buffer, s32 length) {
    s32 result = func_00BCDD40(client->ssl, buffer, length);
    if (result < 0) {
        printf(D_0071AC70, func_00BB3560());
        client->sslError = -2002;
    }
    return result;
}
