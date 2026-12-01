// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD7300.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3FE90 ssl_cipher_methods
#define D_00C3FEB0 ssl_digest_methods
#define D_00C40480 init_ciphers
#define func_00BB4AD0 EVP_OBJ_get_cipherbyname
#define func_00BB4AF0 EVP_OBJ_get_digestbyname
#define func_00BD7300 load_ciphers
#include "pes6/m2c.h"

s32 func_00BB4AD0(M2C_UNK *);
s32 func_00BB4AF0(M2C_UNK *);
extern char D_00C3FE90[];
extern char D_00C3FEB0[];
extern s32 D_00C40480;
extern char D_0071F348[];
extern char D_0071F350[];
extern char D_0071F378[];
extern char D_0071F400[];
extern char D_0071F408[];
extern char D_0071F418[];
extern char D_0071F420[];


// src: PES6 src/overlays/https/func_00BD7300.c func_00BD7300
void func_00BD7300(void) {
    D_00C40480 = 0;
    M2C_FIELD(((void *)D_00C3FE90), s32 *, 0) = func_00BB4AD0(((void *)D_0071F400));
    M2C_FIELD(((void *)D_00C3FE90), s32 *, 4) = func_00BB4AD0(((void *)D_0071F408));
    M2C_FIELD(((void *)D_00C3FE90), s32 *, 8) = func_00BB4AD0(((void *)D_0071F378));
    M2C_FIELD(((void *)D_00C3FE90), s32 *, 0xC) = func_00BB4AD0(((void *)D_0071F418));
    M2C_FIELD(((void *)D_00C3FE90), s32 *, 0x10) = func_00BB4AD0(((void *)D_0071F420));
    M2C_FIELD(((void *)D_00C3FEB0), s32 *, 0) = func_00BB4AF0(((void *)D_0071F350));
    M2C_FIELD(((void *)D_00C3FEB0), s32 *, 4) = func_00BB4AF0(((void *)D_0071F348));
}
