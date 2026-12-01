// cc: ee-gcc2.9-991111 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00189E30.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00189F48 sk_pop_free
#define func_00189F70 sk_clear
#define func_0018C458 sk_free
void func_00189F70();

void func_0018C458();


// src: DMC3 src/lib/cri/misc/obj_00189E30.gcc.c func_00189F48
void func_00189F48(p0) int p0; {
    func_00189F70();
    func_0018C458(p0);
}

void func_0018F868();

void func_00189F70();

void func_0018A158();

void func_0018A200();

void func_0018A288();

void func_0018A128();

int func_0018D040();

void func_0018A200();
