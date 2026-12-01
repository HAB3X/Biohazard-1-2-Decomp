// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0850.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00105B30 getpid
#define func_00BC0850 R_thread_id

typedef int pid_t;
extern pid_t func_00105B30(void);
extern unsigned long (*D_00718608)(void);

// src: PES6 src/overlays/https/func_00BC0850.c func_00BC0850
unsigned long func_00BC0850(void) {
    unsigned long ret = 0;
    if (D_00718608 == 0) {
        ret = (unsigned long)func_00105B30();
    } else
        ret = D_00718608();
    return ret;
}
