// cc: ee-gcc2.9-991111 -O2
/* FILE 1 ONLY | libraries > sony > libdma > func_00102678_1_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/libdma/func_00102678.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define func_00102748 sceDevVu1Sync
#define func_00102788 sceDevVu1Exec
#define func_00102798 read_VU_resume_address

int func_00102748(void);
void func_00102788(unsigned short addr);
unsigned short func_00102798(void);

/* Lets the second vector unit (VU1, the co-processor that prepares 3D shapes for drawing) carry on after it stopped at
   a break. A debugging aid. Out: 1 when it was stopped and has been started again, 0 when it was not stopped.
   Games: File 1 only.
   Versions: Japanese. */
// src: PES6 src/sdk/libdma/func_00102678.c func_00102678
int resume_VU1_on_status_1_to_3(void) {
    int resumed = 0;

    /* Stopped in one of the three ways: start it again from where it stopped. */
    switch (func_00102748()) {
    case 1:
    case 2:
    case 3:
        resumed = 1;
        func_00102788(func_00102798());
        break;
    }
    return resumed;
}
