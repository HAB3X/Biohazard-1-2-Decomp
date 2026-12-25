// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BC6BC8_1.c */
/* netdnas: signs a short message with an RSA private key. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

extern SslcPkCtx *func_006F7038(SslcRsa *rsa); /* rsa_get_pk_ctx */
extern SslcPkCrypt func_006EDDB8; /* PK_priv_enc */

/* Scrambles a short stretch of bytes with an RSA private key and the chosen filling: the way a signature is made, which
   anyone with the public key can check. RSA is a public-key scrambler: the public key, which anyone may hold, scrambles
   data or checks a signature; only the private key turns scrambled data back or makes a signature. The filling
   (padding) is the set of extra bytes the standard adds so the data fills a whole block; the caller picks which kind.
   Out: the number of bytes written, or 0 on failure. Probably SSL-C's RSA_private_encrypt (SSL-C is RSA's
   secure-connection library): its instructions are the same as the routine of that name in NETHTTP.BIN, the game's
   secure web program, where routines with the same instructions are told apart by their order, which is the same here.
   It keeps its address name because the game's symbol list already gives that name to the NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC6BC8.c func_00BC6BC8
s32 func_006F6C18(s32 length, u8 *input, u8 *output, SslcRsa *rsa, s32 padding) {
    s32 result = 0;
    u32 written;
    SslcPkCtx *key;
    void *options = padding == SSLC_RSA_SSLV23_PADDING ? (void *)SSLC_PK_SSLV23_PADDING : 0;

    key = func_006F7038(rsa);
    if (key && func_006EDDB8(key, output, &written, ~(u32)0, input, length, options) == 0) {
        result = written;
    }
    return result;
}
