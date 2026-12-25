// cc: ee-gcc2.9-991111 -O2
/* FILE 1 ONLY | libraries > sony > libvu0 > sceDevVu1PutTBit_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/libvu0/sceDevVu1PutTBit.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

typedef unsigned int u_int;

#define CFC2(value, reg) __asm__ volatile ("cfc2 %0, " reg : "=r" (value))
#define CTC2(value, reg) __asm__ volatile ("ctc2 %0, " reg : : "r" (value))
#define VU_FBRST "$vi28"

/* Switches the second vector unit's "T" debugging stop on or off. A program for the vector unit (VU1, the maths
   co-processor that prepares 3D shapes for drawing) can carry "D" and "T" marks on its instructions; with the
   matching stop on, VU1 halts there so a debugger can look. The switch is one on/off position in the switch word
   both vector units share (Sony calls that word VU_FBRST): the code reads the word, changes that one switch and
   writes the word back.
   In: `bit`, 1 for on, anything else for off.
   Name: from Sony's library names (Pro Evolution Soccer 6's decomp; Shadow of Rome's symbol list has the same name).
   No C or asm code in the game calls it. File 1 has one copy.
   Games: File 1 only.
   Versions: Japanese. */
// src: PES6 src/sdk/libvu0/sceDevVu1PutTBit.c sceDevVu1PutTBit
void sceDevVu1PutTBit(int bit)  {
    u_int fbrst;

    CFC2(fbrst, VU_FBRST);
    if (bit == 1) {
        fbrst |= 0x800;
    } else {
        fbrst &= ~0x800;
    }
    CTC2(fbrst, VU_FBRST);
}
