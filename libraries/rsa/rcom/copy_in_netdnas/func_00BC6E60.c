// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BC6E60.c */
/* netdnas: reads a packed RSA private key into a key record. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

extern s32 func_006EF9A8(void *eitems, const u8 *data, long length, u64 *consumed); /* PK_decode_rsa_private_key */
extern s32 func_006F01C8(void *eitems, s32 option);                                  /* R_EITEMS_compact */
extern SslcRsa *func_006F6780(void); /* RSA_new */

/* Reads a packed RSA private key from the caller's bytes into an RSA key record, making the record when the caller
   gives none, then tidies the record's list of values. It works out how many bytes it used but leaves the caller's read
   position where it was (OpenSSL's routine of this name moves it on). When reading fails, a record made here is freed.
   Out: the record (also stored in the caller's place), or 0 on failure. Probably SSL-C's d2i_RSAPrivateKey (SSL-C is
   RSA's secure-connection library): its instructions are the same as the routine of that name in NETHTTP.BIN, the
   game's secure web program. It keeps its address name because the game's symbol list already gives that name to the
   NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC6E60.c func_00BC6E60
SslcRsa *func_006F6E18(SslcRsa **owner, u8 **input, long length) {
    u64 consumed;
    SslcRsa *rsa = 0;

    if (owner) {
        rsa = *owner;
    }
    if (!rsa) {
        rsa = func_006F6780();
        if (!rsa) {
            goto done;
        }
    }
    if (func_006EF9A8(rsa->unk04, *input, length, &consumed) || func_006F01C8(rsa->unk04, 0)) {
        if (!owner || *owner != rsa) {
            func_006F66E8(rsa);
        }
        rsa = 0;
    }
done:
    if (rsa && owner) {
        *owner = rsa;
    }
    return rsa;
}
