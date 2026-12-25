// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BC6F30.c */
/* netdnas: packs an RSA public key into bytes. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

extern s32 func_006EF8D8(void *eitems, u8 *output, u64 *written, u64 capacity); /* PK_encode_rsa_public_key */

/* Packs an RSA public key as bytes. It first works out the length; when the caller gives an output place, it writes the
   bytes there, but leaves the caller's write position where it was (OpenSSL's routine of this name moves it on). Out:
   the length in bytes, or -1 on failure. Probably SSL-C's i2d_RSAPublicKey (SSL-C is RSA's secure-connection library):
   its instructions are the same as the routine of that name in NETHTTP.BIN, the game's secure web program. It keeps its
   address name because the game's symbol list already gives that name to the NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC6F30.c func_00BC6F30
s32 func_006F6EE8(SslcRsa *rsa, u8 **output) {
    u64 written;
    s32 length = -1;

    if (!func_006EF8D8(rsa->unk04, 0, &written, 0)) {
        length = (s32)written;
        if (output && func_006EF8D8(rsa->unk04, *output, &written, written)) {
            length = -1;
        }
    }
    return length;
}
