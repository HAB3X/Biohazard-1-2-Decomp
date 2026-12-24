// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BBF920_2.c */
/* netdnas: decodes a DER private key (PKCS #1) into an item list.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

/* the one-shot operations as these calls pass them; the context argument is 0 */
extern s32 func_006EA090(void *context, void *operation, void *items, const void *data, long length, u64 *consumed);
extern void *func_006F7198(void); /* OP_rsa_pkcs1_private_key_decode */

/* Unpacks an RSA private key from the plain RSA layout. Out: 0, or an error.
   likely: PK_decode_rsa_private_key (high; byte-identical siblings in nethttp, told apart by their order and
   spacing, which are the same here; name held: already a symbol of the game)
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBF920.c func_00BBF920
s32 func_006EF9A8(void *eitems, const u8 *data, long length, u64 *consumed) {
    return func_006EA090(0, func_006F7198(), eitems, data, length, consumed);
}
