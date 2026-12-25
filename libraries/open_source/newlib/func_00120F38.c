// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > func_00120F38.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_3.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   These are the C library's maths functions. A number with a decimal point is kept in 32 bits (a "float") or 64
   bits (a "double"): one sign bit (plus or minus), then an exponent (the power of two that scales the number), then
   the number's digits in binary. The code below reads those stored bits as a whole number to test or change them:
   in a float, 0x80000000 is the sign bit, 0x7f800000 the exponent and 0x007fffff the digits; a pattern such as
   0x3ee00000 is the stored form of one number (0.4375).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define Math_CosKernel __kernel_cosf
#define Math_RemPio2 __ieee754_rem_pio2f
#define Math_SinKernel __kernel_sinf

typedef union { double value; struct { unsigned int lsw; unsigned int msw; } parts; } ieee_double_shape_type;

#define EXTRACT_WORDS(ix0,ix1,d) do { ieee_double_shape_type ew_u; ew_u.value = (d); (ix0) = ew_u.parts.msw; (ix1) = ew_u.parts.lsw; } while (0)

extern const double D_00499BA8;

#define huge D_00499BA8
#include "libgcc/types_7.h"

/* Says whether a double-precision number is infinity. It does what the C library's isinf does. Out: 1 when it is, 0
   when not.
   Name: the C library's (newlib's, from Sun's fdlibm); Syphon Filter's decomp has the same code.
   The libgcc double sums (dp_bit.c) use it to spot infinity.
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_3.c isinf
int isinf(double x)  {
	int hx,lx;
	/* Worked out from the stored bits without any "if": infinity has every exponent bit set (0x7ff00000 in the top
	   word of a double) and no digits. Any digit in the low word sets one bit in the top word; then 0x7ff00000 less the
	   top word is 0 only for infinity, and the last line turns "0" into 1 and anything else into 0. */
	EXTRACT_WORDS(hx,lx,x);
	hx &= 0x7fffffff;
	hx |= (unsigned int)(lx|(-lx))>>31;
	hx = 0x7ff00000 - hx;
	return 1 - (int)((unsigned int)(hx|(-hx))>>31);
}

// src: SYPHON src/lib/libgcc/libgcc_3.c Double_IsNaN
/* Some functions below are written under one name and link under the C library's (the __asm__ part): Double_IsNaN is
   isnan, Libc_Atanf atanf, Libc_Cosf cosf, Libc_Fabsf fabsf, Libc_Floorf floorf. */
int Double_IsNaN(double x) __asm__("isnan");

/* Says whether a double-precision number is "not a number" (the C library's isnan). Out: 1 when it is, 0 when not.
   Name: the C library's (newlib's, from Sun's fdlibm); Syphon Filter's decomp has the same code.
   The libgcc double sums (dp_bit.c) use it to spot "not a number".
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
int Double_IsNaN(double x)  {
    int hx, lx;
    /* Worked out from the stored bits without any "if": "not a number" has every exponent bit set and some digits.
       Any digit in the low word sets one bit in the top word; 0x7ff00000 less the top word then goes below zero only
       for "not a number", and its sign bit (>> 31) is the answer. */
    EXTRACT_WORDS(hx, lx, x);
    hx &= 0x7fffffff;
    hx |= (unsigned int)(lx | (-lx)) >> 31;
    hx = 0x7ff00000 - hx;
    return (int)(((unsigned int)(hx)) >> 31);
}

extern const double D_00499BE0;

#undef huge /* the next function's own `huge` */
#define huge D_00499BE0

typedef union { float value; unsigned int word; } ieee_float_shape_type;

#define GET_FLOAT_WORD(i,d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)

extern const float atanhi[];

extern const float atanlo[];

extern const float aT[];

float Libc_Fabsf(float x) __asm__("fabsf");

extern float Libc_Fabsf(float x);

// src: SYPHON src/lib/libgcc/libgcc_3.c Libc_Atanf
float Libc_Atanf(float x) __asm__("atanf");

/* Works out the arc tangent: the angle whose slope is the given number (the C library's atanf). In: `x`. Out: the
   angle in radians, between minus and plus a quarter turn.
   Name: the C library's (newlib's, from Sun's fdlibm); Syphon Filter's decomp has the same code.
   The game's angle helper (mathf.c) and the arc tangent and arc cosine routines (libgcc_2.c) call it.
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
float Libc_Atanf(float x)  {
	const float one   = 1.0, huge   = 1.0e30;
	float w,s1,s2,z;
	int ix,hx,id;

	/* Step 1. Read the stored bits. */
	GET_FLOAT_WORD(hx,x);
	ix = hx&0x7fffffff;
	/* A huge number (2 to the power 34 or more, 0x50800000): the answer is a quarter turn, with the number's sign. */
	if(ix>=0x50800000) {
	    if(hx>0) return  atanhi[3]+atanlo[3];
	    else     return -atanhi[3]-atanlo[3];
	/* A small number (under 0.4375, 0x3ee00000) needs no reduction; a tiny one (under 2 to the power -29,
	   0x31000000) is its own answer. */
	} if (ix < 0x3ee00000) {
	    if (ix < 0x31000000) {
		if(huge+x>one) return x;
	    }
	    id = -1;
	} else {
	/* Step 2. Otherwise bring the number down to a small one ("reduce"): the range is cut into four bands (up to 0.6875
	   (0x3f300000), up to 1.1875 (0x3f980000), up to 2.4375 (0x401c0000), and above), and in each the number is
	   changed to a small one whose arc tangent differs from the answer by a known angle. */
	x = Libc_Fabsf(x);
	if (ix < 0x3f980000) {
	    if (ix < 0x3f300000) {
		id = 0; x = ((float)2.0*x-one)/((float)2.0+x);
	    } else {
		id = 1; x  = (x-one)/(x+one);
	    }
	} else {
	    if (ix < 0x401c0000) {
		id = 2; x  = (x-(float)1.5)/(one+(float)1.5*x);
	    } else {
		id = 3; x  = -(float)1.0/x;
	    }
	}}
	/* Step 3. A series in the small number. */
	z = x*x;
	w = z*z;
	s1 = z*(aT[0]+w*(aT[2]+w*(aT[4]+w*(aT[6]+w*(aT[8]+w*aT[10])))));
	s2 = w*(aT[1]+w*(aT[3]+w*(aT[5]+w*(aT[7]+w*aT[9]))));
	/* Step 4. Add the band's known angle (held in two pieces for accuracy) and put the sign back. */
	if (id<0) return x - x*(s1+s2);
	else {
	    z = atanhi[id] - ((x*(s1+s2) - atanlo[id]) - x);
	    return (hx<0)? -z:z;
	}
}

#define SET_FLOAT_WORD(d,i) do { ieee_float_shape_type sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)
#define FLT_UWORD_IS_ZERO(x) ((x)<0x00800000L)
#undef huge /* the next function's own `huge` */
#define huge 1.0e30f

/* Gives the first number with the sign of the second. It does what the C library's copysignf does. In: `x`, `y`.
   Name: the C library's (newlib's, from Sun's fdlibm); Syphon Filter's decomp has the same code.
   Who calls it: no C in the tree yet; parts of the game still in assembly may.
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_3.c copysignf
float copysignf(float x, float y)  {
	unsigned int ix,iy;
	GET_FLOAT_WORD(ix,x);
	GET_FLOAT_WORD(iy,y);
	SET_FLOAT_WORD(x,(ix&0x7fffffff)|(iy&0x80000000));
	return x;
}

extern float Math_CosKernel(float x, float y);

extern float Math_SinKernel(float x, float y, int iy);

extern int Math_RemPio2(float x, float* y);

// src: SYPHON src/lib/libgcc/libgcc_3.c Libc_Cosf
float Libc_Cosf(float x) __asm__("cosf");

/* Works out the cosine of an angle in radians (the C library's cosf). In: `x`. Out: the cosine.
   Name: the C library's (newlib's, from Sun's fdlibm); Syphon Filter's decomp has the same code.
   The web browser's page code (back_forward_and_reload.c) and CRI's sound code (ADX_GetCoefficient.c) use cosf.
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
float Libc_Cosf(float x)  {
    float y[2], z = 0.0f;
    int n, ix;
    do { ieee_float_shape_type gf_u; gf_u.value = (x); (ix) = gf_u.word; } while (0);
    ix &= 0x7fffffff;
    /* A small angle (up to about a quarter of pi, 0.785 radians: 0x3f490fd8) goes straight to the cosine series. */
    if (ix <= 0x3f490fd8) return Math_CosKernel(x, z);
    else if (!1) return x - x; /* fdlibm's "infinity or not a number" test; newlib built this way writes it as !1
                                  (never true), so this line never runs */
    else {
        /* Otherwise take off whole quarter turns. The number taken off says which series to use and with which sign. */
        n = Math_RemPio2(x, y);
        switch (n & 3) {
        case 0: return Math_CosKernel(y[0], y[1]);
        case 1: return -Math_SinKernel(y[0], y[1], 1);
        case 2: return -Math_CosKernel(y[0], y[1]);
        default: return Math_SinKernel(y[0], y[1], 1);
        }
    }
}

/* Gives a single-precision number without its sign (the C library's fabsf), by clearing the sign bit (the top bit,
   0x80000000, which says plus or minus) in its stored form.
   Name: the C library's (newlib's, from Sun's fdlibm); Syphon Filter's decomp has the same code.
   The angle routines (Math_RemPio2, __ieee754_atan2f) call it.
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_3.c Libc_Fabsf
float Libc_Fabsf(float x)  {
	unsigned int ix;
	GET_FLOAT_WORD(ix,x);
	SET_FLOAT_WORD(x,ix&0x7fffffff);
	return x;
}

// src: SYPHON src/lib/libgcc/libgcc_3.c Libc_Floorf
float Libc_Floorf(float x) __asm__("floorf");

/* Rounds a single-precision decimal number down to the whole number at or below it (the C library's floorf).
   Name: the C library's (newlib's, from Sun's fdlibm); Syphon Filter's decomp has the same code.
   The game's maths helpers (mathf.c) call it.
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
float Libc_Floorf(float x)  {
    int i0, j0;
    unsigned int i, ix;
    /* Step 1. Read the stored bits and the exponent: the power of two, from the 8 exponent bits less 127 (0x7f). */
    GET_FLOAT_WORD(i0, x);
    ix = (i0 & 0x7fffffff);
    j0 = (ix >> 23) - 0x7f;
    if (j0 < 23) {
        /* Under 1 in size: the answer is 0, or -1 (stored as 0xbf800000) for a negative number. The `huge + x > 0`
           test is always true; fdlibm uses it only to set the processor's note that an answer was rounded. */
        if (j0 < 0) {
            if (huge + x > (float)0.0) {
                if (i0 >= 0) { i0 = 0; }
                else if (!FLT_UWORD_IS_ZERO(ix)) { i0 = 0xbf800000; }
            }
        /* Otherwise find the digit bits after the decimal point (0x007fffff moved down by the exponent). None set:
           already whole. Some set: clear them, stepping a negative number down by one whole first (0x00800000 moved
           down by the exponent is one). */
        } else {
            i = (0x007fffff) >> j0;
            if ((i0 & i) == 0) return x;
            if (huge + x > (float)0.0) {
                if (i0 < 0) i0 += (0x00800000) >> j0;
                i0 &= (~i);
            }
        }
    /* Too big to have a fraction: already whole. */
    } else {
        return x;
    }
    SET_FLOAT_WORD(x, i0);
    return x;
}
