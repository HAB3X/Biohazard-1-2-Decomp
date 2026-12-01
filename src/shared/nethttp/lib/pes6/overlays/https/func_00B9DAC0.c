// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9DAC0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9DAC0 ASN1_dup
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free

typedef unsigned int size_t;
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);


// src: PES6 src/overlays/https/func_00B9DAC0.c func_00B9DAC0
char *func_00B9DAC0(int (*i2d)(), char *(*d2i)(), char *x) {
    unsigned char *b;
    unsigned char *p;
    long i;
    char *ret;
    if (x == ((void *)0))
        return (void *)0;
    i = (long)i2d(x, (void *)0);
    b = (unsigned char *)func_00BC0A38(((unsigned int)i) + 10);
    if (b == ((void *)0)) {
        func_00BB3380(13, 106, 1 | 32, (void *)0, 0);
        return (void *)0;
    }
    p = b;
    i = i2d(x, &p);
    p = b;
    ret = d2i((void *)0, &p, i);
    func_00BC0A88((char *)((char *)b));
    return ret;
}
