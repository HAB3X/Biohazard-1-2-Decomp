// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > func_00102678_f2.c */
/* Sony's device library (libdev): letting VU0 go on.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/sdk/libdma/func_00102678.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define Vu0_GetStat classify_VU0_status
#define Vu0_Start sceDevVu0Exec
#define Vu0_GetPc sceDevVu0GetTpc

int Vu0_GetStat(void);
void Vu0_Start(unsigned short addr);
unsigned short Vu0_GetPc(void);

/* Lets VU0 carry on after it stopped at a "D" (debug) or "T" (trace) stop mark in its program, or a forced stop. VU0 is
   the first of the console's two small maths processors (vector units). A debugging aid from Sony's library: no code in
   the game calls it. Out: 1 when it was stopped and has been started again, 0 when it was not stopped. File 2's tree
   has this code twice: func_00102678_3_f2.c holds a second copy of it, built with other compiler settings.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/sdk/libdma/func_00102678.c func_00102678
int func_00101EB0(void) {
    int resumed = 0;

    /* Stopped in one of the three ways: start it again from where it stopped. */
    switch (Vu0_GetStat()) {
    case 1:
    case 2:
    case 3:
        resumed = 1;
        Vu0_Start(Vu0_GetPc());
        break;
    }
    return resumed;
}
