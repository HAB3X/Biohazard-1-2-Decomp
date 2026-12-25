// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > dp_bit_scan.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/libgcc/dp_bit.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/dp_bit.h"
#include "libgcc/softfloat.h"

void __unpack_d(FLO_union_type *src, fp_number_type *dst);

int __fpcmp_parts_d(fp_number_type *a, fp_number_type *b);

/* Compares two doubles (decimal numbers stored in 8 bytes). Out: -1, 0 or 1 for less, equal or greater; 1 when
   either is "not a number". The compiler (the program that turns our C into machine code) puts a call to it wherever
   C code compares two doubles (less than, greater than, equal); the game never calls it by name.
   Name: libgcc's own name, as Digimon World 4's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/dp_bit.c dpcmp
SItype dpcmp(FLO_type arg_a, FLO_type arg_b)  {
    fp_number_type a;
    fp_number_type b;

    __unpack_d((FLO_union_type *)&arg_a, &a);
    __unpack_d((FLO_union_type *)&arg_b, &b);
    return __fpcmp_parts_d(&a, &b);
}
