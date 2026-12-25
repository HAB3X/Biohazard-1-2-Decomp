// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > func_00102678_4_f2.c */
/* Sony's device library (libdev): letting VU1 go on.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/sdk/libdma/func_00102678.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define Vu1_GetStat sceDevVu1Sync
#define Vu1_Start sceDevVu1Exec
#define Vu1_GetPc read_VU_resume_address

int Vu1_GetStat(void);
void Vu1_Start(unsigned short addr);
unsigned short Vu1_GetPc(void);

/* Lets VU1 carry on after it stopped at a "D" (debug) or "T" (trace) stop mark in its program, or a forced stop. VU1 is
   the second of the console's two small maths processors (vector units); it works out what is drawn. A debugging aid
   from Sony's library: no code in the game calls it. Out: 1 when it was stopped and has been started again, 0 when it
   was not stopped. File 2's tree has this code twice: func_00102678_2_f2.c holds a second copy of it, built with other
   compiler settings.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/sdk/libdma/func_00102678.c func_00102678
int func_001023E8(void) {
    int resumed = 0;

    /* Stopped in one of the three ways: start it again from where it stopped. */
    switch (Vu1_GetStat()) {
    case 1:
    case 2:
    case 3:
        resumed = 1;
        Vu1_Start(Vu1_GetPc());
        break;
    }
    return resumed;
}
