// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00176C80.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00176D48 MWSFSFX_Init
#define func_00176D70 mwsfsfx_SfxErrCbFn
#define func_00176D88 MWSFSFX_Finish
#define func_001798E8 MWSFSVM_Error
#define func_00180560 SFD_SetElementOutSj
#define func_00192D50 SFX_Init
#define func_00192E20 SFX_Finish
#define func_00192E78 SFX_SetErrFn
void func_0018CF18();

void func_00176C80();

void func_00180560();


// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00160828
void func_00160828(p0) char *p0; {
    func_00180560(*(int *)(p0 + 64));
}

void func_0018D168();

int func_00176D20();

void func_00176D70();

void func_00192D50();

void func_00192E78();


// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00176D48
void func_00176D48() {
    func_00192D50();
    func_00192E78((char *)func_00176D70, 0);
}

void func_001798E8();


// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00176D70
void func_00176D70(p0, p1) int p0; int p1; {
    func_001798E8(p1);
}

void func_00192E20();


// src: DMC3 src/lib/sdk/obj_00176C80.gcc.c func_00176D88
void func_00176D88() {
    func_00192E20();
}
