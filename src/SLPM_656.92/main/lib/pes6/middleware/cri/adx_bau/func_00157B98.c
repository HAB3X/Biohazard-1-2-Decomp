// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX AU decoder functions. */
#define D_00377004 skg_init_count
#define D_003C7438 skg_prim_tbl
#define func_00157B58 increment_adxb_key_module_reference_word_without_setup

extern const short D_003C7438[1024];
extern int D_00377004;
extern int func_00157B58(void);

// src: PES6 src/middleware/cri/adx_bau/func_00157B98.c func_00157B98
int SKG_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1,
                  unsigned short *k2) {
    int i;
    short a;
    short b;
    short c;
    if (D_00377004 == 0) {
        func_00157B58();
    }
    *k0 = 0;
    *k1 = 0;
    *k2 = 0;
    if ((str == 0) && (len <= 0)) {
        return 0;
    }
    a = D_003C7438[256];
    for (i = 0; i < len; i++) {
        a = D_003C7438[(a * D_003C7438[128 + str[i]]) % 1024];
    }

    b = D_003C7438[512];
    for (i = 0; i < len; i++) {
        b = D_003C7438[(b * D_003C7438[128 + str[i]]) % 1024];
    }

    c = D_003C7438[768];
    for (i = 0; i < len; i++) {
        c = D_003C7438[(c * D_003C7438[128 + str[i]]) % 1024];
    }

    *k0 = a;
    *k1 = b;
    *k2 = c;
    return 0;
}
