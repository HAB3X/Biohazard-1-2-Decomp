// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libkernl > copy in netwk > func_001A7420.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libkernel/func_001A7420.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#define func_001A7420 sceNetcnfifConvAuthname
#define func_001AFFDC strchr
int func_001B0730__as_strncmp(const char *, const char *, unsigned) __asm__("strncmp");
void func_001AD7F0__as_bzero(char *, int) __asm__("bzero");
extern int func_001B0730__as_strncmp(const char *, const char *, unsigned);
extern void func_001AD7F0__as_bzero(char *, int);
extern char *func_001AFFDC(const char *, int);
extern char D_005FE168[];

/* Copies a name for the network settings screens. A name that starts with a set 7-letter prefix and has five dots in
   it is cut down to the part between its second and third dots; any other name is copied whole.
   In: `src`, the name; `dst`, `size`, where to put it and how much room there is. Out: 0, or -101 when either is
   missing.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/ntgui2eu/sdk/libkernel/func_001A7420.c func_001A7420
int func_001A7420(const char *src, char *dst, int size) {
    int special = 0;
    int i = 0;
    const char *p;
    int cmp;
    /* Step 1. Clear the destination and check both were given. */
    func_001AD7F0__as_bzero(dst, size);
    if (!src)
        return -101;
    if (!dst)
        return -101;
    /* Step 2. Does the name start with the prefix? If so, count its dots; five dots mark the special form. */
    cmp = func_001B0730__as_strncmp(src, D_005FE168, 7);
    if (cmp == 0) {
        size--;
        p = src;
        for (;;) {
            p = func_001AFFDC(p, '.');
            if (!p)
                break;
            p++;
            i++;
        }
        special = i == 5;
    } else {
        size--;
    }
    /* Step 3 (special form). Skip past the first two dots and copy up to the next dot. */
    if (special) {
        p = func_001AFFDC(src, '.');
        p++;
        p = func_001AFFDC(p, '.');
        p++;
        for (i = 0; i < size && p[i] && p[i] != '.'; i++)
            dst[i] = p[i];
        dst[i] = 0;
    /* Step 3 (any other name). Copy it whole, as far as there is room. */
    } else {
        for (i = 0; i < size && src[i]; i++)
            dst[i] = src[i];
        dst[i] = 0;
    }
    return 0;
}
