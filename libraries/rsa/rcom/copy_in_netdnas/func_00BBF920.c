// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BBF920.c */
/* netdnas: packs an RSA public key. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

/* the one-shot operations as these calls pass them; the context argument is 0 */
extern s32 func_006EA180(void *context, void *operation, void *items, void *output, u64 *written, u64 capacity);
extern void *func_006F71B8(void); /* OP_rsa_pkcs1_public_key_encode */

/* Packs an RSA public key (its modulus and public exponent) as bytes in the standard RSA layout (PKCS #1). RSA is a
   public-key scrambler: the public key, which anyone may hold, scrambles data or checks a signature, and only the
   private key turns it back or signs. A key is two very large numbers: the modulus (the number all its sums wrap around
   at, like a clock wraps at 12) and the exponent (the power the data is raised to). With no output space it gives only
   the length. Out: 0 when it worked, else an error number. Probably SSL-C's PK_encode_rsa_public_key (SSL-C is RSA's
   secure-connection library): its instructions are the same as the routine of that name in NETHTTP.BIN, the game's
   secure web program, where routines with the same instructions are told apart by their order, which is the same here.
   It keeps its address name because the game's symbol list already gives that name to the NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBF920.c func_00BBF920
s32 func_006EF8D8(void *eitems, u8 *output, u64 *written, u64 capacity) {
    return func_006EA180(0, func_006F71B8(), eitems, output, written, capacity);
}
