// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libvu0 > libvu0.c */
/* From Kingdom Hearts' decomp (ethteck/kh1, used with the owner's permission): src/lib/libvu0.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_8.h"
#include "sdk/libvu0.h"
#include "sdk/eeregs_3.h"

/* Works out the sine and cosine of an angle on the maths co-processor (VU0, a helper chip that does four sums at
   once), with a short sum of powers that is accurate enough for drawing. Only the library's own rotation functions
   (sceVu0RotMatrixX, Y and Z) call it, and only sceVu0RotMatrix calls those, which nothing in the game calls. They
   leave their input in the co-processor's number slots, and the answers stay there for them, which is why it is all
   written in the processor's own instructions.
   Name: from Sony's library names (Kingdom Hearts' decomp).
   In: nothing through `t`, which the code never reads. The caller leaves a quarter turn (pi/2) minus the angle's size
   in one number slot, and whether the angle is below zero in one of the main processor's working slots.
   Out: the angle's sine and cosine, left in another number slot.
   Steps: (1) load the four fixed numbers of the sum; (2) call the input a and work out a times a; (3) build a, a
   cubed, and a to the powers 5, 7 and 9, each times its fixed number, and add them up: that sum is the sine of a,
   which is the cosine of the angle; (4) copy it to the cosine's place; (5) the sine's size is the square root of 1
   minus the cosine squared; (6) give it the angle's sign.
   Games: Both games.
   Versions: Japanese. */
// src: KH1ETHTECK src/lib/libvu0.c _sceVu0ecossin
void _sceVu0ecossin(f32 t)  {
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
