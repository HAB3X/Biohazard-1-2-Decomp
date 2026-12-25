// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00157B98_f2.c */
/* CRI SKG: making the key of protected ADX data from a text.
   Words used here: a scrambled sound needs its key text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern const short skg_prim_tbl[1024];
extern int skg_init_count;

extern int SKG_Init(void);

/* Makes the three key numbers for scrambled ADX sound (sound stored mixed up as a guard against copying) from a text, a
   password the game's makers chose. Each number starts from its own place in a table of 1,024 prime numbers and is
   stepped through the table once for each character of the text. In: `str`, the text; `len`, its length in characters;
   `k0`, `k1`, `k2`, where to put the key. Out: 0. A text of length 0 gives the table's three starting numbers; only a
   missing text whose length is also 0 or less gives zeros. The unpacker calls it when a key text is set
   (ADXB_SetExtString) and when it reads a scrambled sound's header (adxb_get_key).
   Name: from Monster Hunter's symbol table (CRI's own name).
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
    /* A mistake in CRI's code: this refuses only a missing text whose length is also 0 or less. A missing text
       with a length above 0 goes on and reads from memory address 0; a text of length 0 skips the three steps
       below and gives the table's starting numbers. */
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
