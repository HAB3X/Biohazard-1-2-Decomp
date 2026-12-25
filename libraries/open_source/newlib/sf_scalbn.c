// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > sf_scalbn.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/sf_scalbn.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libc/ieee_words.h"
#include "libc/math_2.h"

#define OVERFLOW_INT 50000
#define two25 ((float)3.355443200e+07)
#define twom25 ((float)2.9802322388e-08)
#define huge ((float)1.0e+30)
#define tiny ((float)1.0e-30)


/* Multiplies a decimal number by 2 to the power `n` by changing its stored exponent directly, which is exact and fast
   (the C library's scalbnf). In: `x`, `n`. Out: the result; infinity when it is too big to hold, zero when too small.
   Name: the C library's own name, as Digimon World 4's decomp has it. A maths helper of the game (func_001A8738.c)
   calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/sf_scalbn.c scalbnf
float scalbnf (float x, int n) {
	__int32_t  k,ix;
	__uint32_t hx;

	/* Step 1. Read the stored bits and the exponent. Zero, infinity and "not a number" come back as they are. */
	GET_FLOAT_WORD(ix,x);
	hx = ix&0x7fffffff;
        k = hx>>23;		
	if (FLT_UWORD_IS_ZERO(hx))
	    return x;
        if (!FLT_UWORD_IS_FINITE(hx))
	    return x+x;		
        /* Step 2. A very small number is scaled up by 2 to the power 25 first, and the 25 remembered. */
        if (FLT_UWORD_IS_SUBNORMAL(hx)) {
	    x *= two25;
	    GET_FLOAT_WORD(ix,x);
	    k = ((ix&0x7f800000)>>23) - 25; 
            if (n< -50000) return tiny*x; 	
        }
        /* Step 3. Add `n` to the exponent. Too big: overflow to infinity. In range: store it. */
        k = k+n; 
        if (k > FLT_LARGEST_EXP) return huge*copysignf(huge,x); 
        if (k > 0) 				
	    {SET_FLOAT_WORD(x,(ix&0x807fffff)|(k<<23)); return x;}
        /* Step 4. Too small even for the smallest numbers: zero; but when `n` itself is huge (the sum above ran past
           the largest whole number and came out negative), infinity. Otherwise store it 25 higher and multiply back
           down, which rounds properly. */
        if (k < FLT_SMALLEST_EXP) {
            if (n > OVERFLOW_INT) 	
		return huge*copysignf(huge,x);	
	    else return tiny*copysignf(tiny,x);	
        }
        k += 25;				
	SET_FLOAT_WORD(x,(ix&0x807fffff)|(k<<23));
        return x*twom25;
}
