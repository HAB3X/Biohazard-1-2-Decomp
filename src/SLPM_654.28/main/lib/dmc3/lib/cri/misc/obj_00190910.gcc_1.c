// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190910.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00180180 sfd_ReportError
#define func_00190950 SFUO_AddWrite
int func_00190928();

int func_00190930();

int func_00190938();

int func_00190940();

int func_00190948();

void func_00180180();


// src: DMC3 src/lib/cri/misc/obj_00190910.gcc.c func_00190950
void func_00190950(p0) int p0; {
    func_00180180(p0, 0xff000601);
}
