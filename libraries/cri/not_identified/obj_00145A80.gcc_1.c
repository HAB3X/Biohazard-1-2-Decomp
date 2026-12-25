// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00145A80.gcc_1.c */
/* The maths library: sqrtf.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

float Math_Sqrtf(float x);

/* Works out the square root of a number (Math_Sqrtf does the work). The game uses it to measure lengths and distances
   (plvecCalcLength, flPS2SinCosFast), and the ADX sound library when it works out its filter (ADX_GetCoefficient). In:
   `x`. Out: its square root.
   Name: from Capcom Fighting Evolution's symbol list (the C library's standard name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38 (the same bytes as this function, under the donor's name)
float sqrtf(float x) {
    return Math_Sqrtf(x);
}
