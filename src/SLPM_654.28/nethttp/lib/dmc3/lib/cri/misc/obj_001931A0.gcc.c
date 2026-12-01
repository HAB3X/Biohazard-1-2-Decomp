// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001931A0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001931A0 BIO_set_cb
#define func_001931A8 BIO_get_cb
#define func_001931B0 BIO_set_cb_arg
#define func_001931B8 BIO_get_cb_arg

// src: DMC3 src/lib/cri/misc/obj_001931A0.gcc.c func_001931A0
void func_001931A0(p0, p1) char *p0; int p1; {
    *(int *)(p0 + 4) = p1;
}


// src: DMC3 src/lib/cri/misc/obj_001931A0.gcc.c func_001931A8
int func_001931A8(p0) char *p0; {
    return *(int *)(p0 + 4);
}


// src: DMC3 src/lib/cri/misc/obj_001931A0.gcc.c func_001931B0
void func_001931B0(p0, p1) char *p0; int p1; {
    *(int *)(p0 + 8) = p1;
}


// src: DMC3 src/lib/cri/misc/obj_001931A0.gcc.c func_001931B8
int func_001931B8(p0) char *p0; {
    return *(int *)(p0 + 8);
}
