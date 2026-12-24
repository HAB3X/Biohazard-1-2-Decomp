// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > func_00102678_f2.c */
/* Sony's device library (libdev): letting VU0 go on.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/sdk/libdma/func_00102678.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define Vu0_GetStat classify_VU0_status
#define Vu0_Start vcallmsr_at_address
#define Vu0_GetPc read_low16_VU_control_vi26

int Vu0_GetStat(void);
void Vu0_Start(unsigned short addr);
unsigned short Vu0_GetPc(void);

/* Lets the first vector unit (VU0, the maths co-processor) carry on after it stopped at a break. A debugging aid. Out:
   1 when it was stopped and has been started again, 0 when it was not stopped.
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
