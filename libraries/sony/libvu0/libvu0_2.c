// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libvu0 > libvu0_2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libvu0.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef float sceVu0FVECTOR[4] __attribute__((aligned (16)));

typedef float sceVu0FMATRIX[4][4] __attribute__((aligned (16)));

void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2);

void sceVu0UnitMatrix(sceVu0FMATRIX m0);

/* Builds the matrix that turns a position as the camera sees it into a position on the TV screen, with nearer things
   bigger. (A matrix is a grid of 16 numbers, four rows of four, that moves, turns or scales positions.) No C or asm
   code in the game calls it.
   In: `m`, the matrix to fill; `scrz`, the distance from the eye to the screen; `ax`, `ay`, the picture's shape; `cx`,
   `cy`, the screen's centre; `zmin`, `zmax`, the range of depth values (the numbers the graphics chip stores to know
   which thing is in front); `nearz`, `farz`, the nearest and farthest distance drawn.
   Name: from Sony's library names (SOCOM II's decomp).
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0ViewScreenMatrix
void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy,
	float zmin, float zmax, float nearz, float farz)  {
	float az, cz;
	sceVu0FMATRIX mt;

	/* Step 1. Work out the two numbers that spread distances from `nearz` to `farz` over the depth range. */
	cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
	az = farz * nearz * (-zmin + zmax) / (-nearz + farz);

	/* Step 2. The part that makes far things smaller: x and y are multiplied by the screen distance; the point's
	   distance z is copied into its fourth number, w, which the later divide by distance uses; and z's own answer
	   becomes the point's old w. */
	sceVu0UnitMatrix(m);
	m[0][0] = scrz;
	m[1][1] = scrz;
	m[2][2] = 0.0f;
	m[3][3] = 0.0f;
	m[3][2] = 1.0f;
	m[2][3] = 1.0f;

	/* Step 3. The screen part: stretch to the picture's shape and move to the screen's centre. */
	sceVu0UnitMatrix(mt);
	mt[0][0] = ax;
	mt[1][1] = ay;
	mt[2][2] = az;
	mt[3][0] = cx;
	mt[3][1] = cy;
	mt[3][2] = cz;

	/* Step 4. Combine the two. */
	sceVu0MulMatrix(m, mt, m);
}

/* Builds the matrix that flattens a shape onto a flat surface as its shadow.
   In: `m`, the matrix to fill; `lp`, the light; `a`, `b`, `c`, the direction the surface faces; `mode`, 0 for a
   far-away light whose rays are parallel (`lp` is their direction), anything else for a light at a point (`lp` is its
   position).
   Name: from Sony's library names (SOCOM II's decomp).
   The game uses it while it draws shadows (compute_shadow_normals and draw_drop_shadow call it).
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0DropShadowMatrix
void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, float a, float b, float c, int mode)  {
	/* How the sixteen numbers work: a point times the matrix lands where the light's ray through it meets the surface.
	   Each column of the grid makes one number of the shadow point (its x, then y, z and w) out of the point's four
	   numbers; every number in the grid is worked out from the light's x, y, z and the surface's a, b, c, with one or
	   two shared scale numbers worked out first.
	   A light at a point: every ray starts at the light, so the flattening depends on where each point is. */
	if (mode) {
		float x = lp[0], y = lp[1], z = lp[2];
		float e = 1.0f - (a * x + b * y + c * z);

		m[0][0] = a * x + e;
		m[1][0] = b * x;
		m[2][0] = c * x;
		m[3][0] = -x;
		m[0][1] = a * y;
		m[1][1] = b * y + e;
		m[2][1] = c * y;
		m[3][1] = -y;
		m[0][2] = a * z;
		m[1][2] = b * z;
		m[2][2] = c * z + e;
		m[3][2] = -z;
		m[0][3] = a;
		m[1][3] = b;
		m[2][3] = c;
		m[3][3] = e - 1.0f;
	/* A far-away light: every point slides along the same direction until it meets the surface. */
	} else {
		float x = lp[0], y = lp[1], z = lp[2];
		float d = a * x + b * y + c * z;
		float e = -1.0f / d;

		m[0][0] = e * (a * x - d);
		m[1][0] = e * (b * x);
		m[2][0] = e * (c * x);
		m[3][0] = e * -x;
		m[0][1] = e * (a * y);
		m[1][1] = e * (b * y - d);
		m[2][1] = e * (c * y);
		m[3][1] = e * -y;
		m[0][2] = e * (a * z);
		m[1][2] = e * (b * z);
		m[2][2] = e * (c * z - d);
		m[3][2] = e * -z;
		m[0][3] = 0.0f;
		m[1][3] = 0.0f;
		m[2][3] = 0.0f;
		m[3][3] = e * -d;
	}
}

/* Copies the first three numbers (x, y, z) of a position or direction, leaving the fourth alone. In: `dst`, to; `src`,
   from.
   Games: Both games.
   Versions: Japanese. */
void sceVu0CopyVectorXYZ(float *dst, const float *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
