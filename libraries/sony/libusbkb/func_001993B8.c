// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libusbkb > func_001993B8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_001993B8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* A matrix: 4 rows of 4 numbers, 16 bytes a row. */
typedef float Vu0Matrix[4][4];

void sceVu0RotMatrixZ(Vu0Matrix out, Vu0Matrix in, float angle);
void sceVu0RotMatrixY(Vu0Matrix out, Vu0Matrix in, float angle);
void sceVu0RotMatrixX(Vu0Matrix out, Vu0Matrix in, float angle);

/* Turns a matrix (a 4-by-4 table of numbers that says how to turn and place a 3D object) by three angles, one about
   each axis: first about Z, then Y, then X, in radians as Sony's maths library takes them (a full turn is 2 pi,
   about 6.28). No C file calls it; it sits in this folder only because the donor kept it beside the keyboard files.
   In: `out`,
   where the answer goes; `in`, the matrix to turn; `rot`, the three angles (X, Y, Z). Out: nothing; the answer is in
   `out`. Name: from Monster Hunter's symbol table; the body is libvu0's.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceVu0RotMatrix.c sceVu0RotMatrix
void sceVu0RotMatrix(Vu0Matrix out, Vu0Matrix in, float *rot) {
    /* Turn about Z into `out`, then turn `out` again about Y and about X. */
    sceVu0RotMatrixZ(out, in, rot[2]);
    sceVu0RotMatrixY(out, out, rot[1]);
    sceVu0RotMatrixX(out, out, rot[0]);
}
