// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libvu0 > sceDevVu1PutDBit_f2.c */
/* Sony's device library (libdev): whether VU1 stops on the D bit.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/sdk/libvu0/sceDevVu1PutDBit.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define CFC2(value, reg) __asm__ volatile ("cfc2 %0, " reg : "=r" (value))
#define CTC2(value, reg) __asm__ volatile ("ctc2 %0, " reg : : "r" (value))
#define VU_FBRST "$vi28"

typedef unsigned int u_int;

/* Switches the second vector unit's "D" debugging stop on or off. A program for the vector unit (VU1, the maths
   co-processor that prepares 3D shapes for drawing) can carry "D" and "T" marks on its instructions; with the
   matching stop on, VU1 halts there so a debugger can look. The switch is one on/off position in the switch word
   both vector units share (Sony calls that word VU_FBRST): the code reads the word, changes that one switch and
   writes the word back.
   In: `bit`, 1 for on, anything else for off.
   Name: from Sony's library names (Pro Evolution Soccer 6's decomp; Shadow of Rome's symbol list has the same name).
   No C or asm code in the game calls it. The tree holds a second File 2 copy, sceDevVu1PutDBit_2_f2.c.
   Games: File 2 only.
   Versions: Japanese. */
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
