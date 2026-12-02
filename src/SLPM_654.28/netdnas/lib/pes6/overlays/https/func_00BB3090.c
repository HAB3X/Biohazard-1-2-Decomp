// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3090.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_00C3D480 D_00756058

extern unsigned char D_00C3D480[128];

// src: PES6 src/overlays/https/func_00BB3090.c func_00BB3090
int func_006E3558(unsigned char *t, unsigned char *f, int n) {
    int i;
    int ret = 0;
    int a;
    int b;
    int c;
    int d;
    unsigned long l;
    while ((D_00C3D480[(*f) & 0x7f] == 0xE0) && (n > 0)) {
        f++;
        n--;
    }

    while ((n > 3) && ((D_00C3D480[f[n - 1] & 0x7f] | 0x13) == 0xF3))
        n--;

    if ((n % 4) != 0)
        return -1;
    for (i = 0; i < n; i += 4) {
        a = D_00C3D480[(*(f++)) & 0x7f];
        b = D_00C3D480[(*(f++)) & 0x7f];
        c = D_00C3D480[(*(f++)) & 0x7f];
        d = D_00C3D480[(*(f++)) & 0x7f];
        if ((((a & 0x80) || (b & 0x80)) || (c & 0x80)) || (d & 0x80))
            return -1;
        l = (((((unsigned long)a) << 18L) | (((unsigned long)b) << 12L)) |
             (((unsigned long)c) << 6L)) |
            ((unsigned long)d);
        *(t++) = ((unsigned char)(l >> 16L)) & 0xff;
        *(t++) = ((unsigned char)(l >> 8L)) & 0xff;
        *(t++) = ((unsigned char)l) & 0xff;
        ret += 3;
    }

    return ret;
}
