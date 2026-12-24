// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00145A80.gcc_f1.c */
/* The maths library: atan2f.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

float __ieee754_atan2f(float y, float x);

/* Works out the angle of the direction (x, y), as atan2f does. In: `y`, `x`. Out: the angle in radians, from -pi to
   pi (__ieee754_atan2f does the work).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38 (the same bytes as this function, under the donor's name)
float atan2f(float y, float x) {
    return __ieee754_atan2f(y, x);
}
