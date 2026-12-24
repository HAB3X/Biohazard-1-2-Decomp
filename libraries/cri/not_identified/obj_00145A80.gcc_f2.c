// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > obj_00145A80.gcc_f2.c */
/* The maths library: atan2f.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define func_00145DA8 __ieee754_atan2f
#define func_00145E38 atan2f

float func_00145DA8(float y, float x);

/* Passes its value straight on to func_00145DA8 and returns the answer: in this copy, a square root.
   Games: File 2 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38
float func_00145E38(float y, float x) {
    return func_00145DA8(y, x);
}
