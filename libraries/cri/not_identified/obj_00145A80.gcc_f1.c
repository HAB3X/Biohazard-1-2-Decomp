// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00145A80.gcc_f1.c */
/* The maths library: atan2f.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

float __ieee754_atan2f(float y, float x);

/* Works out the angle of the direction (x, y) (__ieee754_atan2f does the work). The game's own angle function,
   flArcTan2, uses it, for example to work out which way something faces. In: `y`, `x`. Out: the angle in radians (a way
   of measuring angles: a full turn is two pi, about 6.28), from -pi to pi (half a turn either way).
   Name: from Monster Hunter's symbol list (the C library's standard name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38 (the same bytes as this function, under the donor's name)
float atan2f(float y, float x) {
    return __ieee754_atan2f(y, x);
}
