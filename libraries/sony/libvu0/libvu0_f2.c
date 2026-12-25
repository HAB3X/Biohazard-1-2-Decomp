// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libvu0 > libvu0_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libvu0.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef float sceVu0FVECTOR[4] __attribute__((aligned (16)));

typedef float sceVu0FMATRIX[4][4] __attribute__((aligned (16)));

void sceVu0Normalize(sceVu0FVECTOR v0, sceVu0FVECTOR v1);

void sceVu0TransposeMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);

void sceVu0ScaleVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float s);

void sceVu0CopyVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1);

void sceVu0RotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz);

void sceVu0RotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx);

void sceVu0RotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry);

/* Turns a matrix by three angles, one about each axis. The game uses it to face a model in a direction. In: `m0`, the
   result; `m1`, the matrix to turn; `rot`, the three angles in radians.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0RotMatrix
void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot)  {
	/* Turn about the z axis, then y, then x. */
	sceVu0RotMatrixZ(m0, m1, rot[2]);
	sceVu0RotMatrixY(m0, m0, rot[1]);
	sceVu0RotMatrixX(m0, m0, rot[0]);
}

/* Builds the matrix that holds the directions of up to three lights, ready for working out how brightly each surface
   of a model is lit. In: `m`, the matrix to fill; `l0`, `l1`, `l2`, the directions the three lights shine in.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0NormalLightMatrix
void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2)  {
	float mul;
	sceVu0FVECTOR t;

	/* Step 1. Turn each direction round so it points toward its light, and make it one unit long. */
	mul = -1.0;
	sceVu0ScaleVector(t, l0, mul);
	sceVu0Normalize(m[0], t);
	sceVu0ScaleVector(t, l1, mul);
	sceVu0Normalize(m[1], t);
	sceVu0ScaleVector(t, l2, mul);
	sceVu0Normalize(m[2], t);

	/* Step 2. Fill the fourth row with the standard "no change" values. */
	m[3][0] = m[3][1] = m[3][2] = 0.0f;
	m[3][3] = 1.0f;

	/* Step 3. Swap rows and columns, the form the lighting sums need. */
	sceVu0TransposeMatrix(m, m);
}

/* Builds the matrix that holds the colours of three lights and of the room's general light, one per row. In: `m`, the
   matrix to fill; `c0`, `c1`, `c2`, the three light colours; `a`, the general ("ambient") colour.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0LightColorMatrix
void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2, sceVu0FVECTOR a)  {
	sceVu0CopyVector(m[0], c0);
	sceVu0CopyVector(m[1], c1);
	sceVu0CopyVector(m[2], c2);
	sceVu0CopyVector(m[3], a);
}
