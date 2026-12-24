// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > libgcc_11E950.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_11E950.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/types_7.h"

typedef union { float value; unsigned int word; } ieee_float_shape_type;

#define GET_FLOAT_WORD(i,d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD(d,i) do { ieee_float_shape_type sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)

/* merge_units: end func_0011E950 */

/* merge_units: begin func_0011ED00 */

/* Works out a square root, digit by digit in whole-number arithmetic. newlib's __ieee754_sqrtf. In: `x`. Out: its
   square root; a very small `x` comes back unchanged; a negative `x` gives "not a number".
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_11E950.c Math_Sqrtf
float Math_Sqrtf(float x)  {
	const float one = 1.0, tiny = 1.0e-30;
	float z;
	unsigned int r,hx;
	int ix,s,q,m,t,i;

	/* Step 1. Read the number's stored bits. */
	GET_FLOAT_WORD(ix,x);
	hx = ix&0x7fffffff;

	if(hx < 0x00800000L) return x;
	if(ix<0) return (x-x)/(x-x);

	/* Step 2. Take out the exponent and halve it (the root of 2 to the power 2n is 2 to the power n). An odd exponent
	   doubles the digits first. */
	m = (ix>>23);
	if(0) {
	    for(i=0;(ix&0x00800000L)==0;i++) ix<<=1;
	    m -= i-1;
	}
	m -= 127;
	ix = (ix&0x007fffffL)|0x00800000L;
	if(m&1)
	    ix += ix;
	m >>= 1;

	/* Step 3. Find the root of the digits one bit at a time, from the top: try setting the bit, and keep it if the square
	   still fits. */
	ix += ix;
	q = s = 0;
	r = 0x01000000L;

	while(r!=0) {
	    t = s+r;
	    if(t<=ix) {
		s    = t+r;
		ix  -= t;
		q   += r;
	    }
	    ix += ix;
	    r>>=1;
	}

	/* Step 4. Round to the nearest value, following the processor's rounding setting. */
	if(ix!=0) {
	    z = one-tiny;
	    if (z>=one) {
	        z = one+tiny;
		if (z>one)
		    q += 2;
		else
		    q += (q&1);
	    }
	}
	/* Step 5. Put the root's digits and the halved exponent back together. */
	ix = (q>>1)+0x3f000000L;
	ix += (m <<23);
	SET_FLOAT_WORD(z,ix);
	return z;
}
