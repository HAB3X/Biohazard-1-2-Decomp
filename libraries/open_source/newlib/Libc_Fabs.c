// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > Libc_Fabs.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libgcc/libgcc_3.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


__asm__(".set nomove");

/* the original was assembled without delay-slot filling */
typedef union { double value; struct { unsigned int lsw; unsigned int msw; } parts; } ieee_double_shape_type;

// src: SYPHON src/lib/libgcc/libgcc_3.c Libc_Fabs
double Libc_Fabs(double x) __asm__("fabs");

/* Gives a number without its sign (the C library's fabs), by clearing the sign bit in the number's stored form.
   Name: from Syphon Filter's decomp; the C library's name is fabs. Who calls it: no C in the tree yet; parts of the
   game still in assembly may.
   Games: Both games.
   Versions: Japanese. */
double Libc_Fabs(double x)  {
    unsigned int high;
    do { ieee_double_shape_type gh_u; gh_u.value = (x); (high) = gh_u.parts.msw; } while (0);
    do { ieee_double_shape_type sh_u; sh_u.value = (x); sh_u.parts.msw = (high & 0x7fffffff); (x) = sh_u.value; } while (0);
    return x;
}

__asm__(".set nomove");

/* the original was assembled without delay-slot filling */
#define EXTRACT_WORDS(ix0,ix1,d) do { ieee_double_shape_type ew_u; ew_u.value = (d); (ix0) = ew_u.parts.msw; (ix1) = ew_u.parts.lsw; } while (0)
#define INSERT_WORDS(d,ix0,ix1) do { ieee_double_shape_type iw_u; iw_u.parts.msw = (ix0); iw_u.parts.lsw = (ix1); (d) = iw_u.value; } while (0)

extern const double D_0021AF30;

#define huge D_0021AF30

// src: SYPHON src/lib/libgcc/libgcc_3.c Libc_Floor
double Libc_Floor(double x) __asm__("floor");

/* Rounds a decimal number down to the whole number at or below it (the C library's floor): 2.7 gives 2, -2.3 gives
   -3. It works on the number's stored binary digits (bits): it finds how many lie after the point and clears them.
   A negative number with a fraction is first made one bigger in size (one further below zero), so that clearing the
   fraction steps it down, not up. The stored form keeps the exponent in 11 bits (0x7ff picks them out) with 1023
   (0x3ff) added.
   Name: from Syphon Filter's decomp; the C library's name is floor. Who calls it: no C in the tree yet; parts of the
   game still in assembly may.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_3.c Libc_Floor
double Libc_Floor(double x)  {
	int i0,i1,j0;
	unsigned int i,j;
	/* Step 1. Take the stored number apart and read its exponent. */
	EXTRACT_WORDS(i0,i1,x);
	j0 = ((i0>>20)&0x7ff)-0x3ff;
	/* Case A. The fraction bits reach into the high half. Under 1 in size: the answer is 0, or -1 for a negative number. */
	if(j0<20) {
	    if(j0<0) {
		if(x+huge>0.0) {
		    if(i0>=0) {i0=i1=0;}
		    else if(((i0&0x7fffffff)|i1)!=0)
			{ i0=0xbff00000;i1=0;}
		}
	    /* 1 or more: already whole? Otherwise clear the fraction bits, stepping a negative number down first. */
	    } else {
		i = (0x000fffff)>>j0;
		if(((i0&i)|i1)==0) return x;
		if(x+huge>0.0) {
		    if(i0<0) i0 += (0x00100000)>>j0;
		    i0 &= (~i); i1=0;
		}
	    }
	/* Case B. Too big to have any fraction bits: already whole. */
	} else if (j0>51) {
	    /* 0x400 is the exponent of infinity and "not a number": hand it back (x + x keeps it as it is). */
	    if(j0==0x400) return x+x;
	    else return x;
	/* Case C. The fraction bits lie only in the low half: the same, with a carry into the high half when needed. */
	} else {
	    i = ((unsigned int)(0xffffffff))>>(j0-20);
	    if((i1&i)==0) return x;
	    if(x+huge>0.0) {
		if(i0<0) {
		    if(j0==20) i0+=1;
		    else {
			j = i1+(1<<(52-j0));
			if(j<i1) i0 +=1 ;
			i1=j;
		    }
		}
		i1 &= (~i);
	    }
	}
	/* Step 2. Put the number back together. */
	INSERT_WORDS(x,i0,i1);
	return x;
}

#include "libgcc/types_7.h"

__asm__(".set nomove");

extern const double D_00499BE0;

#undef huge /* merge_units */
#define huge D_00499BE0

__asm__(".set nomove");

#undef huge /* merge_units */
#define huge 1.0e30f
