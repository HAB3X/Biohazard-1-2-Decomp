// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > libgcc_11FBF8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_11FBF8.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/types_7.h"

typedef union { float value; unsigned int word; } ieee_float_shape_type;

#define GET_FLOAT_WORD(i,d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD(d,i) do { ieee_float_shape_type sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)

// src: SYPHON src/lib/libgcc/libgcc_11FBF8.c Math_CosKernel
float Math_CosKernel(float x, float y) __asm__("__kernel_cosf");

/* Works out the cosine of a small angle (within an eighth of a turn) from a short sum: fixed numbers times the angle
   squared, to the fourth, and so on (the series). In: `x`, the angle in radians; `y`, its small correction. Out: the
   cosine. The C library's cosf and sinf call it after Math_RemPio2 has made the angle small.
   Name: from Syphon Filter's decomp; newlib's own name for it is __kernel_cosf.
   Games: Both games.
   Versions: Japanese. */
float Math_CosKernel(float x, float y)  {
	const float
	one =  1.0000000000e+00,
	C1  =  4.1666667908e-02,
	C2  = -1.3888889225e-03,
	C3  =  2.4801587642e-05,
	C4  = -2.7557314297e-07,
	C5  =  2.0875723372e-09,
	C6  = -1.1359647598e-11;
	float a,hz,z,r,qx;
	int ix;
	GET_FLOAT_WORD(ix,x);
	ix &= 0x7fffffff;
	/* A tiny angle (under 0x32000000, about 7 times 10 to the power -9 radians): the cosine is 1. */
	if(ix<0x32000000) {
	    if(((int)x)==0) return one;
	}
	/* The series, in the angle squared. */
	z  = x*x;
	r  = z*(C1+z*(C2+z*(C3+z*(C4+z*(C5+z*C6)))));
	/* Put the result together in the order that loses the fewest digits: one way under 0.3 radians (0x3e99999a),
	   another above, with a fixed 0.28125 above 0.78125 radians (0x3f480000). */
	if(ix < 0x3e99999a)
	    return one - ((float)0.5*z - (z*r - x*y));
	else {
	    if(ix > 0x3f480000) {
		qx = (float)0.28125;
	    } else {
	        SET_FLOAT_WORD(qx,ix-0x01000000);
	    }
	    hz = (float)0.5*z-qx;
	    a  = one-qx;
	    return a - (hz - (z*r-x*y));
	}
}

// src: SYPHON src/lib/libgcc/libgcc_11FBF8.c Math_SinKernel
float Math_SinKernel(float x, float y, int iy) __asm__("__kernel_sinf");

/* Works out the sine of a small angle (within an eighth of a turn) from a short sum: fixed numbers times the angle,
   its cube, its fifth power and so on (the series). In: `x`, the angle in radians; `y`, its small correction; `iy`, 0
   when there is no correction. Out: the sine. The C library's cosf and sinf call it after Math_RemPio2.
   Name: from Syphon Filter's decomp; newlib's own name for it is __kernel_sinf.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_11FBF8.c Math_SinKernel
float Math_SinKernel(float x, float y, int iy)  {
	const float
half =  5.0000000000e-01,
S1  = -1.6666667163e-01,
S2  =  8.3333337680e-03,
S3  = -1.9841270114e-04,
S4  =  2.7557314297e-06,
S5  = -2.5050759689e-08,
S6  =  1.5896910177e-10;
	float z,r,v;
	int ix;
	GET_FLOAT_WORD(ix,x);
	ix &= 0x7fffffff;
	/* A tiny angle: the sine is the angle itself. */
	if(ix<0x32000000)
	   {if((int)x==0) return x;}
	/* The series, in the angle squared. The correction, when there is one, is folded in so no digits are lost. */
	z	=  x*x;
	v	=  z*x;
	r	=  S2+z*(S3+z*(S4+z*(S5+z*S6)));
	if(iy==0) return x+v*(S1+z*r);
	else      return x-((z*(half*y-v*r)-y)-v*S1);
}
