// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_1.c */
/* CRI ADX keys of the encoder (ADXKEY): starting and ending, errors, and making keys.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a scrambled sound needs its key
   text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define ADXKEY_CallErrFunc invoke_optional_ADX_encoder_module_callback_with_value
#define ADXKEY_EntryErrFunc set_optional_ADX_encoder_module_callback_and_context
#define ADXKEY_GetDefKey derive_default_ADX_encoder_key_triple_from_six_cri_mw_bytes
#define CRI_MW D_0021CA18
#define adxkey_err_func D_001FACCC
#define adxkey_err_obj D_001FACD0
#ifdef VERSION_F2   /* File 2's names for these */
#define skg_tbl skg_prim_tbl
#endif
#include "cri/skg.h"

extern int adxkey_init_cnt;
extern void (*adxkey_err_func)(void *obj, const char *msg);
extern void *adxkey_err_obj;
extern const char CRI_MW[];    /* "CRI-MW" */

/* Stores the function the key part reports errors to, and a value handed to it. Out: 0.
   Games: Both games; File 1 also has its own copy in adxenc_0_ADXKEY_EntryErrFunc_f1.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXKEY_EntryErrFunc
int ADXKEY_EntryErrFunc(void (*func)(void *obj, const char *msg), void *obj) {
    adxkey_err_func = func;
    adxkey_err_obj = obj;
    return 0;
}

/* Hands a message from the key part to the error function the game stored, if there is one. Out: 0.
   Games: Both games; File 1 also has its own copy in adxenc_0_ADXKEY_CallErrFunc_f1.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXKEY_CallErrFunc
int ADXKEY_CallErrFunc(const char *msg) {
    if (adxkey_err_func != 0) {
        adxkey_err_func(adxkey_err_obj, msg);
    }
    return 0;
}

/* Counts one more user of the key part. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXKEY_Init
int ADXKEY_Init(void) {
    adxkey_init_cnt += 1;
    return 0;
}

/* Counts one user of the key part out. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXKEY_Finish
int ADXKEY_Finish(void) {
    adxkey_init_cnt -= 1;
    return 0;
}

/* Makes the three key numbers for scrambled ADX sound from a text (a password the game's makers chose). Each number
   starts from its own place in a table and is stepped through the table once for each character of the text. In:
   `str`, `len`, the text; `k0`, `k1`, `k2`, where to put the key. Out: 0. No text gives a key of zeros.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXKEY_GenerateKey
int ADXKEY_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2) {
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
    /* @bug: refuses only a missing text whose length is also 0 or less; with either fault alone it goes on. */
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

/* Gives the key used for scrambled sounds when the game set none: the one made from the text "CRI-MW". Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXKEY_GetDefKey
int ADXKEY_GetDefKey(unsigned short *k0, unsigned short *k1, unsigned short *k2) {
    if (adxkey_init_cnt == 0) {
        ADXKEY_Init();
    }
    ADXKEY_GenerateKey(CRI_MW, 6, k0, k1, k2);
    return 0;
}

/* Steps a key number on for the next block: multiplies it by one number and adds another. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXKEY_GetNextKey
int ADXKEY_GetNextKey(unsigned short *x, unsigned short *mul, unsigned short *add) {
    *x = *x * *mul + *add;
    return 0;
}
