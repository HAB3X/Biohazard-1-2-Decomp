// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/libdma/func_00102678.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define func_00102678 func_00101EB0
#define func_00102748 classify_VU0_status_bits_in_priority_two_four_eight_one_candidate
#define func_00102788 write_low16_VU0_micro_address_and_issue_vcallmsr_candidate
#define func_00102798 read_low16_VU_control_vi26

int func_00102748(void);
void func_00102788(unsigned short addr);
unsigned short func_00102798(void);

// src: PES6 src/sdk/libdma/func_00102678.c func_00102678
int func_00102678(void) {
    int resumed = 0;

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
