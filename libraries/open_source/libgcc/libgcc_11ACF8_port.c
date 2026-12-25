// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > libgcc_11ACF8_port.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libgcc/libgcc_11ACF8.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef int SItype;

typedef unsigned int USItype;

typedef long DItype;

typedef unsigned long UDItype;

#undef __BITS4 /* merge_units */
#undef __ll_B /* merge_units */
#undef __ll_lowpart /* merge_units */
#undef __ll_highpart /* merge_units */
#undef umul_ppmm /* merge_units */
#undef sub_ddmmss /* merge_units */
#undef __udiv_qrnnd_c /* merge_units */
#undef count_leading_zeros /* merge_units */

__asm__(".set nomove");

typedef double DFtype;

#define WORD_SIZE (sizeof (SItype) * 8)
#define HIGH_HALFWORD_COEFF (((UDItype) 1) << (WORD_SIZE / 2))
#define HIGH_WORD_COEFF (((UDItype) 1) << WORD_SIZE)

// src: SYPHON src/lib/libgcc/libgcc_11ACF8.c Libgcc_Floatdidf
DFtype Libgcc_Floatdidf(DItype u) __asm__("__floatdidf");

/* Turns an 8-byte whole number into a double (a decimal number stored in 8 bytes). The compiler (the program that
   turns our C into machine code) puts a call to it wherever C code does that; the game never calls it by name.
   Name: from Syphon Filter's decomp; libgcc's own name for it is __floatdidf.
   Games: Both games.
   Versions: Japanese. */
DFtype Libgcc_Floatdidf(DItype u)  {
  DFtype d;

  /* Convert the high half, scale it up by 2 to the power 32 (in two steps of 65,536), and add the low half. */
  d = (SItype) (u >> WORD_SIZE);
  d *= HIGH_HALFWORD_COEFF;
  d *= HIGH_HALFWORD_COEFF;
  d += (USItype) (u & (HIGH_WORD_COEFF - 1));

  return d;
}
