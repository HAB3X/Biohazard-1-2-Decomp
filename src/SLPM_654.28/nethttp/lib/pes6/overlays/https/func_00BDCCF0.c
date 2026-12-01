// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCCF0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9FA40 i2d_X509_NAME
#define func_00BB7608 MD5
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#define func_00BDCCF0 X509_NAME_hash

typedef unsigned int size_t;
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
extern unsigned char *func_00BB7608(unsigned char *d, unsigned long n, unsigned char *md);
typedef struct X509_name_st X509_NAME;
extern int func_00B9FA40(X509_NAME *a, unsigned char **pp);


// src: PES6 src/overlays/https/func_00BDCCF0.c func_00BDCCF0
unsigned long func_00BDCCF0(X509_NAME *x) {
    unsigned long ret = 0;
    unsigned char md[16];
    unsigned char str[256];
    unsigned char *p;
    unsigned char *pp;
    int i;
    i = func_00B9FA40(x, 0);
    if (i > ((int)(sizeof(str))))
        p = func_00BC0A38(i);
    else
        p = str;
    pp = p;
    func_00B9FA40(x, &pp);
    func_00BB7608((unsigned char *)p, i, &md[0]);
    if (p != str)
        func_00BC0A88((char *)p);
    ret = (((((unsigned long)md[0]) | (((unsigned long)md[1]) << 8L)) |
            (((unsigned long)md[2]) << 16L)) |
           (((unsigned long)md[3]) << 24L)) &
          0xffffffffL;
    return ret;
}
