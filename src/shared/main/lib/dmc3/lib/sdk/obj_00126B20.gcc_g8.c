// cc: ee-gcc2.96 -O2 -G8
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00126B20.gcc_g8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_01DFC7EC errno
#define func_0010E498 fstat
#define func_00126F88 Newlib_FstatR
extern char D_01DFC7EC[];

int func_0010E498();


// src: DMC3 src/lib/sdk/obj_00126B20.gcc_g8.c func_00126F88
int func_00126F88(p0, p1, p2) int p0; int p1; int p2; {
    char *v0;
    char *v1;
    int v2;
    int v3;
    v0 = (char *)p0;
    v1 = D_01DFC7EC;
    *(int *)(v1 + 0) = 0;
    v2 = func_0010E498(p1, p2);
    if (v2 == -1) {
        v3 = *(int *)(v1 + 0);
        if (v3 != 0) {
            *(int *)(v0 + 0) = v3;
        }
    }
    return v2;
}
