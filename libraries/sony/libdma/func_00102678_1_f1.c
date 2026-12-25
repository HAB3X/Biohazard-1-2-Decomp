// cc: ee-gcc2.9-991111 -O2
/* FILE 1 ONLY | libraries > sony > libdma > func_00102678_1_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/libdma/func_00102678.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

int sceDevVu1Sync(void);
void sceDevVu1Exec(unsigned short addr);
unsigned short read_VU_resume_address(void);

/* Lets VU1 carry on after it stopped at a "D" (debug) or "T" (trace) stop mark in its program, or a forced stop. VU1 is
   the second of the console's two small maths processors (vector units); it works out what is drawn. A debugging aid
   from Sony's library: no code in the game calls it. Out: 1 when it was stopped and has been started again, 0 when it
   was not stopped.
   Name: worked out from what it does (first given by a fan's label list): it starts the unit again when its status is
   1, 2 or 3.
   Games: File 1 only.
   Versions: Japanese. */
// src: PES6 src/sdk/libdma/func_00102678.c func_00102678
int resume_VU1_on_status_1_to_3(void) {
    int resumed = 0;

    /* Stopped in one of the three ways: start it again from where it stopped. */
    switch (sceDevVu1Sync()) {
    case 1:
    case 2:
    case 3:
        resumed = 1;
        sceDevVu1Exec(read_VU_resume_address());
        break;
    }
    return resumed;
}
