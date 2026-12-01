// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/libvu0/sceDevVu1PutDBit.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define sceDevVu1PutDBit func_00102438

typedef unsigned int u_int;
typedef unsigned short u_short;

#define CFC2(value, reg) __asm__ volatile ("cfc2 %0, " reg : "=r" (value))
#define CTC2(value, reg) __asm__ volatile ("ctc2 %0, " reg : : "r" (value))

#define VU_FBRST "$vi28"
#define VU_CMSAR1 "$vi31"

// src: PES6 src/sdk/libvu0/sceDevVu1PutDBit.c sceDevVu1PutDBit
void sceDevVu1PutDBit(int bit) {
    u_int fbrst;

    CFC2(fbrst, VU_FBRST);
    if (bit == 1) {
        fbrst |= 0x400;
    } else {
        fbrst &= ~0x400;
    }
    CTC2(fbrst, VU_FBRST);
}
