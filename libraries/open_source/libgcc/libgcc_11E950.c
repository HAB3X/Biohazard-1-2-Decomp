// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > libgcc_11E950.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_11E950.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/types_7.h"

typedef union { float value; unsigned int word; } ieee_float_shape_type;

#define GET_FLOAT_WORD(i,d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD(d,i) do { ieee_float_shape_type sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)

/* Works out a square root of a float (a decimal number stored in 4 bytes), one binary digit (bit) at a time in
   whole-number arithmetic. In: `x`. Out: its square root; 0 and numbers below the smallest ordinary float come back
   unchanged; a negative `x` gives "not a number". The C library's sqrtf calls it, and so does the
   arc cosine (__ieee754_acosf, in libgcc_2.c).
   Name: from Syphon Filter's decomp; newlib's own name for it is __ieee754_sqrtf.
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

	/* 0x7fffffff keeps every bit but the sign. Below 0x00800000, the smallest ordinary float (about 1.2 times 10 to
	   the power -38), the number comes back as it is; a negative number gives "not a number" (0 divided by 0). */
	if(hx < 0x00800000L) return x;
	if(ix<0) return (x-x)/(x-x);

	/* Step 2. Take out the exponent and halve it (the root of 2 to the power 2n is 2 to the power n). An odd exponent
	   doubles the digits first. */
	m = (ix>>23);
	/* newlib's tidy-up of numbers below the smallest ordinary float, switched off here: those already returned above. */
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
	/* Step 5. Put the root's digits and the halved exponent back together. 0x3f000000 puts back half the amount (127)
	   added to a stored exponent. */
	ix = (q>>1)+0x3f000000L;
	ix += (m <<23);
	SET_FLOAT_WORD(z,ix);
	return z;
}
