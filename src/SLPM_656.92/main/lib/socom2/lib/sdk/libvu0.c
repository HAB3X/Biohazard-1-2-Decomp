// cc: ee-gcc2.9-991111 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libvu0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef float sceVu0FVECTOR[4] __attribute__((aligned (16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned (16)));
typedef int sceVu0IVECTOR[4] __attribute__((aligned (16)));

void sceVu0ApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1);

void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2);

void sceVu0OuterProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);

float sceVu0InnerProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1);

void sceVu0Normalize(sceVu0FVECTOR v0, sceVu0FVECTOR v1);

void sceVu0TransposeMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);

void sceVu0InversMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);

void sceVu0DivVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float q);

void sceVu0DivVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float q);

void sceVu0InterVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, float r);

void sceVu0AddVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);

void sceVu0SubVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);

void sceVu0MulVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);

void sceVu0ScaleVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float s);

void sceVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv);

void sceVu0CopyVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1);

void sceVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);

void sceVu0FTOI4Vector(sceVu0IVECTOR v0, sceVu0FVECTOR v1);

void sceVu0FTOI0Vector(sceVu0IVECTOR v0, sceVu0FVECTOR v1);

void sceVu0ITOF4Vector(sceVu0FVECTOR v0, sceVu0IVECTOR v1);

void sceVu0ITOF0Vector(sceVu0FVECTOR v0, sceVu0IVECTOR v1);

void sceVu0UnitMatrix(sceVu0FMATRIX m0);

void _sceVu0ecossin(float t);

void sceVu0RotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz);

void sceVu0RotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx);

void sceVu0RotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry);

// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0RotMatrix
void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot) {
	sceVu0RotMatrixZ(m0, m1, rot[2]);
	sceVu0RotMatrixY(m0, m0, rot[1]);
	sceVu0RotMatrixX(m0, m0, rot[0]);
}

void sceVu0ClampVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float min, float max);

void sceVu0CameraMatrix(sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd);

// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0NormalLightMatrix
void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2) {
	float mul;
	sceVu0FVECTOR t;

	mul = -1.0;
	sceVu0ScaleVector(t, l0, mul);
	sceVu0Normalize(m[0], t);
	sceVu0ScaleVector(t, l1, mul);
	sceVu0Normalize(m[1], t);
	sceVu0ScaleVector(t, l2, mul);
	sceVu0Normalize(m[2], t);

	m[3][0] = m[3][1] = m[3][2] = 0.0f;
	m[3][3] = 1.0f;

	sceVu0TransposeMatrix(m, m);
}

// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0LightColorMatrix
void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2, sceVu0FVECTOR a) {
	sceVu0CopyVector(m[0], c0);
	sceVu0CopyVector(m[1], c1);
	sceVu0CopyVector(m[2], c2);
	sceVu0CopyVector(m[3], a);
}

void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy,
	float zmin, float zmax, float nearz, float farz);

void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, float a, float b, float c, int mode);

void sceVu0RotTransPersN(sceVu0IVECTOR *v0, sceVu0FMATRIX m0, sceVu0FVECTOR *v1, int n, int mode);

void sceVu0RotTransPers(sceVu0IVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1, int mode);

void sceVu0CopyVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1);

void sceVu0InterVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, float r);

void sceVu0ScaleVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float s);

int sceVu0ClipScreen(sceVu0FVECTOR v0);

int sceVu0ClipScreen3(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);

int sceVu0ClipAll(sceVu0FVECTOR minv, sceVu0FVECTOR maxv, sceVu0FMATRIX ms, sceVu0FVECTOR *vm, int n);

void sceVpu0Reset(void);

