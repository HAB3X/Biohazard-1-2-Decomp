// cc: ee-gcc2.9-991111 -O2
/* FILE 1 ONLY | libraries > sony > libdma > func_00102678_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/libdma/func_00102678.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

int classify_VU0_status(void);
void vcallmsr_at_address(unsigned short addr);
unsigned short read_low16_VU_control_vi26(void);

/* Lets the first vector unit (VU0, the maths co-processor) carry on after it stopped at a break. A debugging aid. Out:
   1 when it was stopped and has been started again, 0 when it was not stopped.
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
        vcallmsr_at_address(read_low16_VU_control_vi26());
        break;
    }
    return resumed;
}
