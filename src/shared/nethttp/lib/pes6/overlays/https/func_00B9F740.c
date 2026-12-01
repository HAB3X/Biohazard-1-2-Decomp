// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F740.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F740 asn1_add_error
#define func_00BB3A18 ERR_add_error_data

extern int sprintf(char *, const char *, ...);
extern void func_00BB3A18(int num, ...);


extern char D_0071B2F8[];
extern char D_0071B300[];
extern char D_0071B308[];
extern char D_0071B318[];
// src: PES6 src/overlays/https/func_00B9F740.c func_00B9F740
void func_00B9F740(unsigned char *address, int offset) {
    char buf1[16];
    char buf2[16];
    sprintf(buf1, D_0071B2F8 /* "%lu" */, (unsigned long)address);
    sprintf(buf2, D_0071B300 /* "%d" */, offset);
    func_00BB3A18(4, D_0071B308 /* "address=" */, buf1, D_0071B318 /* " offset=" */, buf2);
}
