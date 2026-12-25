// cc: ee-gcc2.9-991111 -O2
/* FILE 1 ONLY | libraries > sony > libdma > func_00102678_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/libdma/func_00102678.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

int classify_VU0_status(void);
void sceDevVu0Exec(unsigned short addr);
unsigned short sceDevVu0GetTpc(void);

/* Lets VU0 carry on after it stopped at a "D" (debug) or "T" (trace) stop mark in its program, or a forced stop. VU0 is
   the first of the console's two small maths processors (vector units). A debugging aid from Sony's library: no code in
   the game calls it. Out: 1 when it was stopped and has been started again, 0 when it was not stopped.
   Name: worked out from what it does (first given by a fan's label list): it starts the unit again when its status is
   1, 2 or 3.
   Games: File 1 only.
   Versions: Japanese. */
// src: PES6 src/sdk/libdma/func_00102678.c func_00102678
int resume_VU0_on_status_1_to_3(void) {
    int resumed = 0;

    /* Stopped in one of the three ways: start it again from where it stopped. */
    switch (classify_VU0_status()) {
    case 1:
    case 2:
    case 3:
        resumed = 1;
        sceDevVu0Exec(sceDevVu0GetTpc());
        break;
    }
    return resumed;
}
