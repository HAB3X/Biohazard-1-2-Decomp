// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_00157780.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0052BCB8 dvg_ci_dbg_out_lv
#define func_001578F8 dvCiSetOutputDebugLevel
#define func_00157948 sfd_ReportError
#define func_00157A10 SFMEM_Create
#define func_00157A18 sfmps_ErrFn
extern char D_00592EB8[];

void func_00156EF0();

int func_00157868();

int func_001578A0();

int func_001578A8();

extern char D_0052BCB8[];


// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_001578F8
void func_001578F8(p0) int p0; {
    *(int *)D_0052BCB8 = p0;
}

int func_00157908();

extern char D_0052AFBC[];

void func_00157918();

int func_00157938();


// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A10
int func_00157A10() {
    return 0;
}

void func_00157948();


// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A18
void func_00157A18() {
    func_00157948();
}
