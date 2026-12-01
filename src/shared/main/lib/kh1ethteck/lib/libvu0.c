// cc: ee-gcc2.9-991111 -O2 -G0
/* From Kingdom Hearts' decomp (ethteck/kh1, used with the owner's permission): src/lib/libvu0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#include "kh1ethteck/common.h"
#include "kh1ethteck/sdk/ee/libvu0.h"
#include "kh1ethteck/sdk/ee/eeregs.h"

void sceVu0ApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1);


void sceVu0OuterProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);

f32 sceVu0InnerProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1);

void sceVu0Normalize(sceVu0FVECTOR v0, sceVu0FVECTOR v1);


void sceVu0InversMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);

void sceVu0DivVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, f32 q);

void sceVu0DivVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, f32 q);

void sceVu0InterVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, f32 t);

void sceVu0AddVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);

void sceVu0SubVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);

void sceVu0MulVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2);

void sceVu0ScaleVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, f32 t);

void sceVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv);



void sceVu0FTOI4Vector(sceVu0IVECTOR v0, sceVu0FVECTOR v1);

void sceVu0FTOI0Vector(sceVu0IVECTOR v0, sceVu0FVECTOR v1);

void sceVu0ITOF4Vector(sceVu0FVECTOR v0, sceVu0IVECTOR v1);

void sceVu0ITOF0Vector(sceVu0FVECTOR v0, sceVu0IVECTOR v1);

void sceVu0UnitMatrix(sceVu0FMATRIX m0);


// src: KH1ETHTECK src/lib/libvu0.c _sceVu0ecossin
void _sceVu0ecossin(f32 t) {
    __asm__ __volatile__("          \n\
	la          $8,S5432       		\n\
	lqc2        vf05,0x0($8)        \n\
	vmr32.w     vf06,vf06           \n\
	vaddx.x     vf04,vf00,vf06      \n\
	vmul.x      vf06,vf06,vf06      \n\
	vmulx.yzw   vf04,vf04,vf00      \n\
	vmulw.xyzw  vf08,vf05,vf06      \n\
	vsub.xyzw   vf05,vf00,vf00      \n\
	vmulx.xyzw  vf08,vf08,vf06      \n\
	vmulx.xyz   vf08,vf08,vf06      \n\
	vaddw.x     vf04,vf04,vf08      \n\
	vmulx.xy    vf08,vf08,vf06      \n\
	vaddz.x     vf04,vf04,vf08      \n\
	vmulx.x     vf08,vf08,vf06      \n\
	vaddy.x     vf04,vf04,vf08      \n\
	vaddx.x     vf04,vf04,vf08      \n\
	vaddx.xy    vf04,vf05,vf04      \n\
	vmul.x      vf07,vf04,vf04      \n\
	vsubx.w     vf07,vf00,vf07      \n\
	vsqrt       Q,vf07w             \n\
	vwaitq                          \n\
	vaddq.x     vf07,vf00,Q         \n\
	bne	        $7,$0,.L_ecossin_01   \n\
	vaddx.x     vf04,vf05,vf07      \n\
	b	        .L_ecossin_02         \n\
.L_ecossin_01:                        \n\
	vsubx.x     vf04,vf05,vf07      \n\
.L_ecossin_02:                        \n\
	": : :"$7","$8");
}




void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot);

void sceVu0ClampVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, f32 min, f32 max);

void sceVu0CameraMatrix(sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd);

void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2);

void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2, sceVu0FVECTOR a);




void sceVu0RotTransPers(sceVu0IVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1, s32 mode);

void sceVu0CopyVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1);

void sceVu0InterVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, f32 r);

void sceVu0ScaleVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, f32 s);




extern u32 init_vif_regs[8];


