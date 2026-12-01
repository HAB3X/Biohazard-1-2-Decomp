// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD1C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB1E40 SSL_enable_DH
#define func_00BB2580 SSL_enable_DSA
#define func_00BB2690 EVP_des_ede3_cbc
#define func_00BB2808 EVP_des_cbc
#define func_00BB2878 EVP_rc2_cbc
#define func_00BB2A60 EVP_rc4
#define func_00BB4980 EVP_OBJ_add_cipher
#define func_00BB49E8 EVP_OBJ_add_digest
#define func_00BB4B58 EVP_OBJ_add_digest_alias
#define func_00BB68E8 EVP_dss1
#define func_00BB68F8 EVP_md2
#define func_00BB6908 EVP_md5
#define func_00BB6938 EVP_sha1
#define func_00BC65C0 SSL_enable_RSA
#define func_00BCD1C8 SSL_library_evp_setup
#define func_00BCF2B0 SSL_feature_set
#include "pes6/m2c.h"

extern s32 func_00BB1E40(void);
extern void func_00BB2580(void);
extern s32 *func_00BB2690(void);
extern s32 *func_00BB2808(void);
extern s32 *func_00BB2878(void);
extern s32 *func_00BB2A60(void);
M2C_UNK func_00BB4980(s32);
M2C_UNK func_00BB49E8(s32);
M2C_UNK func_00BB4B58(M2C_UNK *, M2C_UNK *);
extern s32 *func_00BB68E8(void);
extern s32 *func_00BB68F8(void);
extern s32 *func_00BB6908(void);
extern s32 *func_00BB6938(void);
extern void func_00BC65C0(void);
M2C_UNK func_00BCF2B0(M2C_UNK);
extern char D_0071DEE0[];
extern char D_0071DEE8[];
extern char D_0071DEF8[];
extern char D_0071DF08[];
extern char D_0071DF10[];


// src: PES6 src/overlays/https/func_00BCD1C8.c func_00BCD1C8
s32 func_00BCD1C8(void) {
    func_00BB4980(func_00BB2808());
    func_00BB4980(func_00BB2690());
    func_00BB4980(func_00BB2A60());
    func_00BB4980(func_00BB2878());
    func_00BB49E8(func_00BB68F8());
    func_00BB49E8(func_00BB6908());
    func_00BB4B58(((void *)D_0071DEE0), ((void *)D_0071DEE8));
    func_00BB4B58(((void *)D_0071DEE0), ((void *)D_0071DEF8));
    func_00BB49E8(func_00BB6938());
    func_00BB4B58(((void *)D_0071DF08), ((void *)D_0071DF10));
    func_00BB49E8(func_00BB68E8());
    func_00BB2580();
    func_00BCF2B0(2);
    func_00BB1E40();
    func_00BCF2B0(1);
    func_00BC65C0();
    return 1;
}
