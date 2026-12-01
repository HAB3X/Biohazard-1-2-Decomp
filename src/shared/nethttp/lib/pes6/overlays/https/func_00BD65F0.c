// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD65F0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BD65F0 SHA1_Final

typedef struct SHAstate_st {
    unsigned long h0;
    unsigned long h1;
    unsigned long h2;
    unsigned long h3;
    unsigned long h4;
    unsigned long Nl;
    unsigned long Nh;
    unsigned long data[16];
    int num;
    void (*block)(struct SHAstate_st *, unsigned long *, int);
} SHA_CTX;


// src: PES6 src/overlays/https/func_00BD65F0.c func_00BD65F0
void func_00BD65F0(unsigned char *md, SHA_CTX *c) {
    register int i;
    register int j;
    register unsigned long l;
    register unsigned long *p;
    extern unsigned char D_00719348[4];
    unsigned char *cp = D_00719348;
    p = c->data;
    j = c->num;
    i = j >> 2;
    l = p[i];
    {
        switch (j & 0x03) {
        case 0:
            l = ((unsigned long)(*(cp++))) << 24;

        case 1:
            l |= ((unsigned long)(*(cp++))) << 16;

        case 2:
            l |= ((unsigned long)(*(cp++))) << 8;

        case 3:
            l |= (unsigned long)(*(cp++));
        }
    }

    p[i] = l;
    i++;
    if (c->num >= 56) {
        for (; i < 16; i++)
            p[i] = 0;

        c->block(c, p, 64);
        i = 0;
    }
    for (; i < (16 - 2); i++)
        p[i] = 0;

    p[16 - 2] = c->Nh;
    p[16 - 1] = c->Nl;
    c->block(c, p, 64);
    cp = md;
    l = c->h0;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    l = c->h1;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    l = c->h2;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    l = c->h3;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    l = c->h4;
    *(cp++) = (unsigned char)((l >> 24) & 0xff), *(cp++) = (unsigned char)((l >> 16) & 0xff),
    *(cp++) = (unsigned char)((l >> 8) & 0xff), *(cp++) = (unsigned char)(l & 0xff);
    c->num = 0;
}
