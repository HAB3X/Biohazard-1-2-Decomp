// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > libgcc_2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_2.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define Libc_Atanf atanf
#define SoftFloat_PackDouble __pack_d
#include "libgcc/types_7.h"

typedef unsigned long fractype;

typedef unsigned int halffractype;

typedef double DFtype;

typedef enum { CLASS_SNAN, CLASS_QNAN, CLASS_ZERO, CLASS_NUMBER, CLASS_INFINITY } fp_class_type;

typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union { fractype ll; halffractype l[2]; } fraction;
} fp_number_type;

extern DFtype SoftFloat_PackDouble(fp_number_type* src);

#if 0 /* merge_units */
#endif /* merge_units */
#undef SoftFloat_DoubleCompare /* merge_units */

// src: SYPHON src/lib/libgcc/libgcc_2.c SoftFloat_IntToDouble
DFtype SoftFloat_IntToDouble(int arg_a) __asm__("litodp");

/* Turns a 4-byte whole number into a double (a decimal number stored in 8 bytes). The compiler (the program that
   turns our C into machine code) puts a call to it wherever C code does that; the game never calls it by name.
   Name: from Syphon Filter's decomp; it is linked under the name litodp, and libgcc's source calls it __floatsidf.
   Games: Both games.
   Versions: Japanese. */
DFtype SoftFloat_IntToDouble(int arg_a)  {
    fp_number_type in;
    in.class = CLASS_NUMBER;
    in.sign = arg_a < 0;
    /* Zero is its own case. */
    if (!arg_a) {
        in.class = CLASS_ZERO;
    } else {
        /* Otherwise take the size without the sign. The most negative number has no positive twin, so it is returned
           as a fixed value. */
        in.normal_exp = 60;
        if (in.sign) {
            if (arg_a == (-0x7fffffff - 1)) {
                return (DFtype)(-0x7fffffff - 1);
            }
            in.fraction.ll = (-arg_a);
        } else
            in.fraction.ll = arg_a;
        /* Shift the digits up until the top digit is filled, lowering the exponent to keep the value the same. */
        while (in.fraction.ll < ((fractype)1 << 60)) {
            in.fraction.ll <<= 1;
            in.normal_exp -= 1;
        }
    }
    return SoftFloat_PackDouble(&in);
}

typedef union { float value; unsigned int word; } ieee_float_shape_type;

#define GET_FLOAT_WORD(i,d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD(d,i) do { ieee_float_shape_type sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)

extern float Math_Sqrtf(float x);

/* Works out the arc cosine: the angle whose cosine is the given number. newlib's __ieee754_acosf. In: `x`, from -1 to
   1. Out: the angle in radians, from 0 to half a turn (pi); "not a number" when `x` is outside that range. The C
   library's acosf calls it; the game's flArcCos uses that.
   Name: newlib's own name for this code; Syphon Filter's decomp has the same bytes under the name Math_AcosKernel.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_2.c Math_AcosKernel (the same bytes as this function, under the donor's name)
float __ieee754_acosf(float x)  {
	const float
	one =  1.0000000000e+00,
	pi =  3.1415925026e+00,
	pio2_hi =  1.5707962513e+00,
	pio2_lo =  7.5497894159e-08,
	pS0 =  1.6666667163e-01,
	pS1 = -3.2556581497e-01,
	pS2 =  2.0121252537e-01,
	pS3 = -4.0055535734e-02,
	pS4 =  7.9153501429e-04,
	pS5 =  3.4793309169e-05,
	qS1 = -2.4033949375e+00,
	qS2 =  2.0209457874e+00,
	qS3 = -6.8828397989e-01,
	qS4 =  7.7038154006e-02;
	float z,p,q,r,w,s,c,df;
	int hx,ix;
	GET_FLOAT_WORD(hx,x);
	ix = hx&0x7fffffff;
	/* Exactly 1 (0x3f800000 as a stored float) gives 0; exactly -1 gives half a turn; beyond either has no answer. */
	if(ix==0x3f800000) {
	    if(hx>0) return 0.0;
	    else return pi+(float)2.0*pio2_lo;
	} else if(ix>0x3f800000) {
	    return (x-x)/(x-x);
	}
	/* Under one half in size (0x3f000000 is 0.5): a quarter turn less a series in `x`. A tiny `x` (up to 0x23000000,
	   about 7 times 10 to the power -18) gives a quarter turn exactly. */
	if(ix<0x3f000000) {
	    if(ix<=0x23000000) return pio2_hi+pio2_lo;
	    z = x*x;
	    p = z*(pS0+z*(pS1+z*(pS2+z*(pS3+z*(pS4+z*pS5)))));
	    q = one+z*(qS1+z*(qS2+z*(qS3+z*qS4)));
	    r = p/q;
	    return pio2_hi - (x - (pio2_lo-x*r));
	/* From -1 to -0.5: half a turn less twice a series worked from the square root of (1 + x) / 2. */
	} else  if (hx<0) {
	    z = (one+x)*(float)0.5;
	    p = z*(pS0+z*(pS1+z*(pS2+z*(pS3+z*(pS4+z*pS5)))));
	    q = one+z*(qS1+z*(qS2+z*(qS3+z*qS4)));
	    s = Math_Sqrtf(z);
	    r = p/q;
	    w = r*s-pio2_lo;
	    return pi - (float)2.0*(s+w);
	/* From 0.5 to 1: twice a series worked from the square root of (1 - x) / 2, with the root split in two pieces for
	   accuracy. */
	} else {
	    int idf;
	    z = (one-x)*(float)0.5;
	    s = Math_Sqrtf(z);
	    df = s;
	    GET_FLOAT_WORD(idf,df);
	    SET_FLOAT_WORD(df,idf&0xfffff000);
	    c  = (z-df*df)/(s+df);
	    p = z*(pS0+z*(pS1+z*(pS2+z*(pS3+z*(pS4+z*pS5)))));
	    q = one+z*(qS1+z*(qS2+z*(qS3+z*qS4)));
	    r = p/q;
	    w = r*s+c;
	    return (float)2.0*(df+w);
	}
}

float Libc_Fabsf__as_fabsf(float x) __asm__("fabsf");

extern float Libc_Fabsf__as_fabsf(float x);

extern float Libc_Atanf(float x);

/* Works out the angle of the direction (x, y), over the full circle. The game uses it to find which way something
   faces, or the bearing from one thing to another. In: `y`, `x`. Out: the angle in radians, from minus half a turn to
   half a turn. The C library's atan2f calls it.
   Name: newlib's own name for this code; Syphon Filter's decomp has the same bytes under the name Math_Atan2Kernel.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_2.c Math_Atan2Kernel (the same bytes as this function, under the donor's name)
float __ieee754_atan2f(float y, float x)  {
	const float
	tiny  = 1.0e-30,
	pi_o_2  = 1.5707963705e+00,
	pi      = 3.1415925026e+00,
	pi_lo   = 1.5099578832e-07;
	float z;
	int k,m,hx,hy,ix,iy;

	/* Step 1. Read both numbers as their stored binary digits (bits), and the same without the sign. */
	GET_FLOAT_WORD(hx,x);
	ix = hx&0x7fffffff;
	GET_FLOAT_WORD(hy,y);
	iy = hy&0x7fffffff;
	/* When `x` is exactly 1 the plain arc tangent of `y` is the answer. */
	if(hx==0x3f800000) return Libc_Atanf(y);
	/* Step 2. Note the two signs: together they say which quarter of the circle the direction lies in. */
	m = ((hy>>31)&1)|((hx>>30)&2);

	/* Step 3. `y` is zero (below 0x00800000, the smallest ordinary float): the direction lies along the x axis,
	   forwards (0) or backwards (half a turn). */
	if(iy < 0x00800000L) {
	    switch(m) {
		case 0:
		case 1: return y;
		case 2: return  pi+tiny;
		case 3: return -pi-tiny;
	    }
	}
	/* `x` is zero: straight up or straight down, a quarter turn. */
	if(ix < 0x00800000L) return (hy<0)?  -pi_o_2-tiny: pi_o_2+tiny;

	/* Step 4. The arc tangent of the size of y / x. `k` is how many powers of two apart the two numbers are (the
	   difference of their exponents, which sit 23 bits up); a ratio too huge or too tiny to divide safely gets a fixed
	   answer. */
	k = (iy-ix)>>23;
	if(k > 60) z=pi_o_2+(float)0.5*pi_lo;
	else if(hx<0&&k<-60) z=0.0;
	else z=Libc_Atanf(Libc_Fabsf__as_fabsf(y/x));
	/* Step 5. Move the angle into the right quarter by the two signs. */
	switch (m) {
	    case 0: return       z  ;
	    case 1: {
	    	      unsigned int zh;
		      GET_FLOAT_WORD(zh,z);
		      SET_FLOAT_WORD(z,zh ^ 0x80000000);
		    }
		    return       z  ;
	    case 2: return  pi-(z-pi_lo);
	    default:
	    	    return  (z-pi_lo)-pi;
	}
}
