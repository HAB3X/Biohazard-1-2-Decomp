// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0018BA60.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0017D080 SFBUF_SetSupplySj
#define func_00180180 sfd_ReportError
#define func_001803A0 SFLIB_CheckHn
#define func_0018BC38 SFD_SetSupplySj
void func_0017D080();

void func_00180180();

int func_001803A0();


// src: DMC3 src/lib/cri/misc/obj_0018BA60.gcc.c func_0018BC38
void func_0018BC38(p0, p1) int p0; int p1; {
    int v0;
    int v1;
    int v2;
    int v3;
    int tmp0;
    v0 = p0;
    v1 = p1;
    tmp0 = func_001803A0();
    v2 = 0xff000000;
    v3 = 0;
    if (tmp0 != 0) {
        func_00180180(v3, (v2 | 313));
        return;
    } else {
        func_0017D080(v0, v1);
        return;
    }
}
