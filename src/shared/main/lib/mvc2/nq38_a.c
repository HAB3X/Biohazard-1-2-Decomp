// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission): src/nq38_a.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_004BAB70 D_00223AC0
#define D_004BAB80 D_00223AD0
#define D_004C21F0 D_00239F04
#define func_0011FFA0 strlen
#define func_00122340 vsprintf
#define func_003DCBB0 flFileWrite
#define func_003DCC70 flFileAppend
typedef unsigned char u8;
typedef signed int s32;
extern s32 D_004C21F0;
extern char D_004BAB70[], D_004BAB80[];

// src: MVC2 src/nq38_a.c func_003ED0D0
s32 flLogOut(char *fmt, ...) {
    extern s32 func_00122340(char *, const char *, char *);
    extern s32 func_0011FFA0(char *);
    extern s32 func_003DCBB0(char *, const void *, s32);
    extern s32 func_003DCC70(const char *, const void *, s32);
    char buf[0x800];
    char *ap;
    char *p;
    ap = ((char *)__builtin_next_arg(fmt) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8));
    func_00122340(buf, fmt, ap);
    p = buf + func_0011FFA0(buf);
    p[0] = 13;
    p[1] = 10;
    p[2] = 0;
    if (D_004C21F0 != 0) {
        func_003DCBB0(D_004BAB70, D_004BAB80, func_0011FFA0(D_004BAB80));
        D_004C21F0 = 0;
    }
    func_003DCC70(D_004BAB70, buf, func_0011FFA0(buf));
    return 1;
}
