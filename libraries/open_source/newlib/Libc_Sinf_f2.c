// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > Libc_Sinf_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_4.c.
   The functions below compile to the same bytes as Outbreak's, under the game's own names (sinf, log, sqrt).
   Syphon Filter's decomp names them Libc_Sinf, Math_Acos, Libc_Asinf; those names did not fit the code.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */


typedef union { float value; unsigned int word; } ieee_float_shape_type;

#define GET_FLOAT_WORD(i,d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)

extern float __kernel_sinf(float x, float y, int iy);

extern float __kernel_cosf(float x, float y);

extern int __ieee754_rem_pio2f(float x, float* y);

/* Works out the sine of an angle in radians (the C library's sinf). The online lobby's web browser uses it with cosf
   to move its pointer the way you tilt the analog stick. In: `x`. Out: the sine.
   Name: the C library's own name, the symbol it is linked under; Syphon Filter's decomp has the same bytes as
   Libc_Sinf.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_4.c Libc_Sinf (the same bytes as this function, under the donor's name)
float sinf(float x)  {
    float y[2];
    float z = 0.0f;
    int n, ix;
    GET_FLOAT_WORD(ix, x);
    ix &= 0x7fffffff;
    /* A small angle goes straight to the sine series. */
    if (ix <= 0x3f490fd8) return __kernel_sinf(x, z, 0);
    /* Otherwise take off whole quarter turns. The number taken off says which series to use and with which sign: sine,
       cosine, minus sine, minus cosine. */
    n = __ieee754_rem_pio2f(x, y);
    switch (n & 3) {
    case 0: return __kernel_sinf(y[0], y[1], 1);
    case 1: return __kernel_cosf(y[0], y[1]);
    case 2: return -__kernel_sinf(y[0], y[1], 1);
    default: return -__kernel_cosf(y[0], y[1]);
    }
}


double __ieee754_log(double x);
double __ieee754_sqrt(double x);

/* The C library's log: the natural logarithm of `x` (the power e must be raised to, to make `x`). It hands the work
   to __ieee754_log (e_log.c).
   Name: the C library's own name, the symbol it is linked under (Syphon Filter's decomp has the same bytes under
   another name, Math_Acos). The CRI movie player's sound speed setting (SFADXT_SetSpeed) uses it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_4.c Math_Acos (the same bytes as this function, under the donor's name)
double log(double x)  {
    return __ieee754_log(x);
}

/* The C library's sqrt: the square root of `x`. It hands the work to __ieee754_sqrt (e_sqrt.c).
   Name: the C library's own name, the symbol it is linked under (Syphon Filter's decomp has the same bytes under
   another name, Libc_Asinf). The pad code uses it to find how far an analog stick is pushed
   (compute_stick_angle_and_magnitude).
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_4.c Libc_Asinf (the same bytes as this function, under the donor's name)
double sqrt(double x)  {
    return __ieee754_sqrt(x);
}
