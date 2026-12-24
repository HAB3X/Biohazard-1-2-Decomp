// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > func_00120F38.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_3.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define Math_CosKernel __kernel_cosf
#define Math_RemPio2 __ieee754_rem_pio2f
#define Math_SinKernel __kernel_sinf
#define func_00120F38 isinf
#define func_00121648 copysignf

typedef union { double value; struct { unsigned int lsw; unsigned int msw; } parts; } ieee_double_shape_type;

#define EXTRACT_WORDS(ix0,ix1,d) do { ieee_double_shape_type ew_u; ew_u.value = (d); (ix0) = ew_u.parts.msw; (ix1) = ew_u.parts.lsw; } while (0)

extern const double D_00499BA8;

#define huge D_00499BA8
#include "libgcc/types_7.h"

/* Says whether a double-precision number is infinity. It does what the C library's isinf does. Out: 1 when it is, 0
   when not.
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_3.c func_00120F38
int func_00120F38(double x)  {
	int hx,lx;
	/* Worked out from the stored bits with no branches: infinity has the highest exponent and no digits. */
	EXTRACT_WORDS(hx,lx,x);
	hx &= 0x7fffffff;
	hx |= (unsigned int)(lx|(-lx))>>31;
	hx = 0x7ff00000 - hx;
	return 1 - (int)((unsigned int)(hx|(-hx))>>31);
}

/* merge_units: end func_00120F38 */

/* merge_units: begin func_00120F80 */
// src: SYPHON src/lib/libgcc/libgcc_3.c Double_IsNaN
int Double_IsNaN(double x) __asm__("isnan");

/* Says whether a double-precision number is "not a number" (the C library's isnan). Out: 1 when it is, 0 when not.
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
int Double_IsNaN(double x)  {
    int hx, lx;
    /* Worked out from the stored bits with no branches: "not a number" has the highest exponent and some digits set. */
    EXTRACT_WORDS(hx, lx, x);
    hx &= 0x7fffffff;
    hx |= (unsigned int)(lx | (-lx)) >> 31;
    hx = 0x7ff00000 - hx;
    return (int)(((unsigned int)(hx)) >> 31);
}

extern const double D_00499BE0;

#undef huge /* merge_units */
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
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
float Libc_Atanf(float x)  {
	const float one   = 1.0, huge   = 1.0e30;
	float w,s1,s2,z;
	int ix,hx,id;

	/* Step 1. Read the stored bits. */
	GET_FLOAT_WORD(hx,x);
	ix = hx&0x7fffffff;
	/* A huge number: the answer is a quarter turn, with the number's sign. */
	if(ix>=0x50800000) {
	    if(hx>0) return  atanhi[3]+atanlo[3];
	    else     return -atanhi[3]-atanlo[3];
	/* A small number needs no reduction; a tiny one is its own answer. */
	} if (ix < 0x3ee00000) {
	    if (ix < 0x31000000) {
		if(huge+x>one) return x;
	    }
	    id = -1;
	} else {
	/* Step 2. Otherwise reduce: the range is cut into four bands, and in each the number is changed to a small one whose
	   arc tangent differs from the answer by a known angle. */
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
#undef huge /* merge_units */
#define huge 1.0e30f

/* merge_units: end func_00121570 */

/* merge_units: begin func_00121648 */

/* Gives the first number with the sign of the second. It does what the C library's copysignf does. In: `x`, `y`.
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_3.c func_00121648
float func_00121648(float x, float y)  {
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
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
float Libc_Cosf(float x)  {
    float y[2], z = 0.0f;
    int n, ix;
    do { ieee_float_shape_type gf_u; gf_u.value = (x); (ix) = gf_u.word; } while (0);
    ix &= 0x7fffffff;
    /* A small angle goes straight to the cosine series. */
    if (ix <= 0x3f490fd8) return Math_CosKernel(x, z);
    else if (!1) return x - x;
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

/* merge_units: end libgcc_121688 */

/* merge_units: begin func_00121760 */

/* Gives a single-precision number without its sign (the C library's fabsf), by clearing the sign bit in its stored
   form.
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_3.c Libc_Fabsf
float Libc_Fabsf(float x)  {
	unsigned int ix;
	GET_FLOAT_WORD(ix,x);
	SET_FLOAT_WORD(x,ix&0x7fffffff);
	return x;
}

/* merge_units: end func_00121760 */

/* merge_units: begin func_00121788 */
// src: SYPHON src/lib/libgcc/libgcc_3.c Libc_Floorf
float Libc_Floorf(float x) __asm__("floorf");

/* Rounds a single-precision decimal number down to the whole number at or below it (the C library's floorf).
   Games: Both games; File 2 also has its own copy in func_00120F38_f2.c.
   Versions: Japanese. */
float Libc_Floorf(float x)  {
    int i0, j0;
    unsigned int i, ix;
    /* Step 1. Read the stored bits and the exponent. */
    GET_FLOAT_WORD(i0, x);
    ix = (i0 & 0x7fffffff);
    j0 = (ix >> 23) - 0x7f;
    if (j0 < 23) {
        /* Under 1 in size: the answer is 0, or -1 for a negative number. */
        if (j0 < 0) {
            if (huge + x > (float)0.0) {
                if (i0 >= 0) { i0 = 0; }
                else if (!FLT_UWORD_IS_ZERO(ix)) { i0 = 0xbf800000; }
            }
        /* Otherwise find the bits after the decimal point. None set: already whole. Some set: clear them, stepping a
           negative number down first. */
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
