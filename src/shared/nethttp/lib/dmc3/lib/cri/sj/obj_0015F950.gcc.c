// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sj/obj_0015F950.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0015FC70 X509_STORE_CTX_get_error_depth
#define func_0015FC78 X509_STORE_CTX_get_error
void func_0015E7E8();

void func_0015E800();

int func_0015FB80();

int func_0015FB18();

int func_0015FC68();


// src: DMC3 src/lib/cri/sj/obj_0015F950.gcc.c func_0015FC70
int func_0015FC70(p0) char *p0; {
    return *(int *)(p0 + 32);
}


// src: DMC3 src/lib/cri/sj/obj_0015F950.gcc.c func_0015FC78
int func_0015FC78(p0) char *p0; {
    return *(int *)(p0 + 36);
}

void func_0015FC80();

int MWSFD_GetFlowLimit();
