// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB6B8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAB6B8 sslcert_do_d2i_PublicKey
#define func_00BACE68 SSLCERT_PKEY_free
#define func_00BACF40 SSLCERT_PKEY_reference_inc
#define func_00BE2220 d2i_X509_PUBKEY
#define func_00BE2470 X509_PUBKEY_free
#define func_00BE2708 X509_PUBKEY_get
#include "pes6/rcom_certificate.h"

extern X509_PUBKEY *func_00BE2220(X509_PUBKEY **key, u8 **input, long length);
extern EVP_PKEY *func_00BE2708(X509_PUBKEY *key);
extern void func_00BACE68(EVP_PKEY *key);
extern void func_00BACF40(EVP_PKEY *key);
extern void func_00BE2470(X509_PUBKEY *key);


// src: PES6 src/overlays/https/func_00BAB6B8.c func_00BAB6B8
EVP_PKEY *func_00BAB6B8(s32 type, EVP_PKEY **out, u8 **input, long length) {
    X509_PUBKEY *encoded;
    EVP_PKEY *key;
    encoded = func_00BE2220(0, input, length);
    if (!encoded)
        return 0;
    key = func_00BE2708(encoded);
    if (out && key) {
        if (*out)
            func_00BACE68(*out);
        *out = key;
        func_00BACF40(key);
    }
    func_00BE2470(encoded);
    return key;
}
