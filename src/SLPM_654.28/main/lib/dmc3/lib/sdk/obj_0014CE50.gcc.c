// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014CE50.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0014CE70 ADXSJE_SetLpStartOfst
void func_0014CE50();

void func_0014CE58();

void func_0014CE60();

void func_0014CE68();


// src: DMC3 src/lib/sdk/obj_0014CE50.gcc.c func_0014CE70
void func_0014CE70(p0, p1) char *p0; int p1; {
    *(int *)(p0 + 116) = p1;
}

void func_0014CE78();

void func_0014CE80();

int func_0014CE88();

int func_0014CEB0();
