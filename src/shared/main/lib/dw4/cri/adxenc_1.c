// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define ADXKEY_CallErrFunc invoke_optional_ADX_encoder_module_callback_with_value
#define ADXKEY_EntryErrFunc set_optional_ADX_encoder_module_callback_and_context
#define ADXKEY_GetDefKey derive_default_ADX_encoder_key_triple_from_six_cri_mw_bytes
#define CRI_MW D_0021CA18
#define adxkey_err_func D_001FACCC
#define adxkey_err_obj D_001FACD0
#ifdef VERSION_F2   /* File 2's names for these */
#define skg_tbl skg_prim_tbl
#endif
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxenc.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/skg.h"

extern int adxkey_init_cnt;

extern void (*adxkey_err_func)(void *obj, const char *msg);

extern void *adxkey_err_obj;

extern const char CRI_MW[];

// src: DW4 src/cri/adxenc.c ADXKEY_EntryErrFunc
int ADXKEY_EntryErrFunc(void (*func)(void *obj, const char *msg), void *obj)  {
    adxkey_err_func = func;
    adxkey_err_obj = obj;
    return 0;
}

// src: DW4 src/cri/adxenc.c ADXKEY_CallErrFunc
int ADXKEY_CallErrFunc(const char *msg)  {
    if (adxkey_err_func != 0) {
        adxkey_err_func(adxkey_err_obj, msg);
    }
    return 0;
}

// src: DW4 src/cri/adxenc.c ADXKEY_Init
int ADXKEY_Init(void)  {
    adxkey_init_cnt += 1;
    return 0;
}

// src: DW4 src/cri/adxenc.c ADXKEY_Finish
int ADXKEY_Finish(void)  {
    adxkey_init_cnt -= 1;
    return 0;
}

// src: DW4 src/cri/adxenc.c ADXKEY_GenerateKey
int ADXKEY_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2)  {
    int i;
    short a;
    short b;
    short c;

    if (adxkey_init_cnt == 0) {
        ADXKEY_Init();
    }
    *k0 = 0;
    *k1 = 0;
    *k2 = 0;
    if (str == 0 && len <= 0) {
        return 0;
    }
    a = skg_tbl[256];
    for (i = 0; i < len; i++) {
        a = skg_tbl[a * skg_tbl[128 + str[i]] % 1024];
    }
    b = skg_tbl[512];
    for (i = 0; i < len; i++) {
        b = skg_tbl[b * skg_tbl[128 + str[i]] % 1024];
    }
    c = skg_tbl[768];
    for (i = 0; i < len; i++) {
        c = skg_tbl[c * skg_tbl[128 + str[i]] % 1024];
    }
    *k0 = a;
    *k1 = b;
    *k2 = c;
    return 0;
}

// src: DW4 src/cri/adxenc.c ADXKEY_GetDefKey
int ADXKEY_GetDefKey(unsigned short *k0, unsigned short *k1, unsigned short *k2)  {
    if (adxkey_init_cnt == 0) {
        ADXKEY_Init();
    }
    ADXKEY_GenerateKey(CRI_MW, 6, k0, k1, k2);
    return 0;
}

// src: DW4 src/cri/adxenc.c ADXKEY_GetNextKey
int ADXKEY_GetNextKey(unsigned short *x, unsigned short *mul, unsigned short *add)  {
    *x = *x * *mul + *add;
    return 0;
}
