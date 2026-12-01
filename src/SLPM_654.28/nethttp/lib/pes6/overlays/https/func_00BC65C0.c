// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC65C0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC65C0 SSL_enable_RSA
#define func_00BC7140 RSA_set_sign_cb
#define func_00BC7150 RSA_set_ASN1_OCTET_sign_cb
#define func_00BC7160 RSA_set_verify_cb
#define func_00BC7170 RSA_set_ASN1_OCTET_verify_cb
#define func_00BD56E8 rsa_sign_ASN1_OCTET_STRING_cb
#define func_00BD5818 rsa_verify_ASN1_OCTET_STRING_cb
#define func_00BD6E38 rsa_sign_cb
#define func_00BD6FD0 rsa_verify_cb
#include "pes6/https/signature_methods.h"
extern s32 func_00BD6E38(s32, const u8 *, u32, u8 *, u32 *, void *);
extern void func_00BC7140(PalSignMethod);
extern s32 func_00BD6FD0(s32, const u8 *, u32, const u8 *, u32, void *);
extern void func_00BC7160(PalVerifyMethod);
extern s32 func_00BD56E8(s32, const u8 *, u32, u8 *, u32 *, void *);
extern void func_00BC7150(PalSignMethod);
extern s32 func_00BD5818(s32, const u8 *, u32, const u8 *, u32, void *);
extern void func_00BC7170(PalVerifyMethod);

// src: PES6 src/overlays/https/func_00BC65C0.c func_00BC65C0
s32 func_00BC65C0(void) {
    func_00BC7140(func_00BD6E38);
    func_00BC7160(func_00BD6FD0);
    func_00BC7150(func_00BD56E8);
    func_00BC7170(func_00BD5818);
    return 1;
}
