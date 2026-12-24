// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00157B98_f2.c */
/* CRI SKG: making the key of protected ADX data from a text.
   Words used here: a scrambled sound needs its key text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SKG_Init increment_adxb_key_module_reference_word_without_setup

extern const short skg_prim_tbl[1024];
extern int skg_init_count;

extern int SKG_Init(void);

/* Makes the three key numbers for scrambled sound from a text. Each number starts from its own place in a table of
   1,024 prime numbers and is stepped through the table once for each character of the text. In: `str`, `len`, the
   text; `k0`, `k1`, `k2`, where to put the key. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/middleware/cri/adx_bau/func_00157B98.c func_00157B98 (the same bytes as this function, under the donor's name)
int SKG_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2) {
    int i;
    short a;
    short b;
    short c;
    if (skg_init_count == 0) {
        SKG_Init();
    }
    *k0 = 0;
    *k1 = 0;
    *k2 = 0;
    /* @bug: refuses only a missing text whose length is also 0 or less; with either fault alone it goes on. */
    if ((str == 0) && (len <= 0)) {
        return 0;
    }
    a = skg_prim_tbl[256];
    for (i = 0; i < len; i++) {
        a = skg_prim_tbl[(a * skg_prim_tbl[128 + str[i]]) % 1024];
    }

    b = skg_prim_tbl[512];
    for (i = 0; i < len; i++) {
        b = skg_prim_tbl[(b * skg_prim_tbl[128 + str[i]]) % 1024];
    }

    c = skg_prim_tbl[768];
    for (i = 0; i < len; i++) {
        c = skg_prim_tbl[(c * skg_prim_tbl[128 + str[i]]) % 1024];
    }

    *k0 = a;
    *k1 = b;
    *k2 = c;
    return 0;
}
