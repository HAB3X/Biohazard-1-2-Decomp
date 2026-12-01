// cc: ee-gcc2.9-991111-01 -O2 -G0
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

void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot);

void sceVu0ClampVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float min, float max);

void sceVu0CameraMatrix(sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd);

void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2);

void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2, sceVu0FVECTOR a);

// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0ViewScreenMatrix
void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy,
	float zmin, float zmax, float nearz, float farz) {
	float az, cz;
	sceVu0FMATRIX mt;

	cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
	az = farz * nearz * (-zmin + zmax) / (-nearz + farz);

	sceVu0UnitMatrix(m);
	m[0][0] = scrz;
	m[1][1] = scrz;
	m[2][2] = 0.0f;
	m[3][3] = 0.0f;
	m[3][2] = 1.0f;
	m[2][3] = 1.0f;

	sceVu0UnitMatrix(mt);
	mt[0][0] = ax;
	mt[1][1] = ay;
	mt[2][2] = az;
	mt[3][0] = cx;
	mt[3][1] = cy;
	mt[3][2] = cz;

	sceVu0MulMatrix(m, mt, m);
}

// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0DropShadowMatrix
void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, float a, float b, float c, int mode) {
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

void sceVu0RotTransPersN(sceVu0IVECTOR *v0, sceVu0FMATRIX m0, sceVu0FVECTOR *v1, int n, int mode);

void sceVu0RotTransPers(sceVu0IVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1, int mode);

void sceVu0CopyVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1);

void sceVu0InterVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, float r);

void sceVu0ScaleVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float s);

int sceVu0ClipScreen(sceVu0FVECTOR v0);

int sceVu0ClipScreen3(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);

int sceVu0ClipAll(sceVu0FVECTOR minv, sceVu0FVECTOR maxv, sceVu0FMATRIX ms, sceVu0FVECTOR *vm, int n);

void sceVpu0Reset(void);

