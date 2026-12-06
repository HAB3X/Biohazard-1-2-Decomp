// cc: ee-gcc2.96 -O2 -G8
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001265F0.gcc_g8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001268D8 SignalSema
#define func_001268F8 signal_shared_libmc2_work_dispatch_semaphore_candidate

extern char D_0026DDC4[];

void func_001268D8();


// src: DMC3 src/lib/sdk/obj_001265F0.gcc_g8.c func_001268F8
void func_001268F8() {
    func_001268D8(*(int *)D_0026DDC4);
}
