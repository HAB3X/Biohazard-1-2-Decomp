// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7608.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB6DC0 MD5_Init
#define func_00BB6E10 MD5_Update
#define func_00BB7350 MD5_Final
#define func_00BB7608 MD5

extern unsigned char D_00720710[16];
typedef unsigned int size_t;
extern void *memset(void *, int, size_t);
typedef struct MD5state_st {
    unsigned int A;
    unsigned int B;
    unsigned int C;
    unsigned int D;
    unsigned int Nl;
    unsigned int Nh;
    unsigned int data[16];
    int num;
} MD5_CTX;
extern void func_00BB6DC0(MD5_CTX *c);
extern void func_00BB6E10(MD5_CTX *c, unsigned char *data, unsigned int len);
extern void func_00BB7350(unsigned char *md, MD5_CTX *c);


// src: PES6 src/overlays/https/func_00BB7608.c func_00BB7608
unsigned char *func_00BB7608(unsigned char *d, unsigned int n, unsigned char *md) {
    MD5_CTX c;
    if (md == 0)
        md = D_00720710;
    func_00BB6DC0(&c);
    func_00BB6E10(&c, d, n);
    func_00BB7350(md, &c);
    memset(&c, 0, sizeof(c));
    return md;
}
